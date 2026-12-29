/** @brief Implementation of the HTTP router with path-trie dispatch. */

#include <algorithm>
#include <array>
#include <utility>

#include <aonyx/http/server/router.hpp>

namespace aonyx
{
namespace http
{
namespace
{
std::vector<std::string> split_path(std::string_view path)
{
    using namespace std::literals;
    std::vector<std::string> segments;
    bool first = true;
    for (auto sv : path | std::views::split("/"sv))
    {
        if (first)
        {
            first = false;
            continue;
        }
        segments.emplace_back(sv.begin(), sv.end());
    }
    if (segments.empty())
        segments.emplace_back();
    return segments;
}

bool is_wildcard_segment(std::string_view segment)
{
    return segment.size() >= 2 && segment.front() == '{' && segment.back() == '}';
}

std::string_view method_name(method m)
{
    switch (m)
    {
        case method::get:
            return "GET";
        case method::head:
            return "HEAD";
        case method::post:
            return "POST";
        case method::put:
            return "PUT";
        case method::patch:
            return "PATCH";
        case method::delete_:
            return "DELETE";
        case method::options:
            return "OPTIONS";
        default:
            return "";
    }
}

void set_error(response& res, int status, std::string_view body)
{
    res.status = status;
    res.body = body;
    res.headers.set("Content-Type", "text/plain; charset=utf-8");
}
} // namespace

void router::use(middleware_t mw)
{
    middlewares_.push_back({"", std::move(mw)});
}

void router::use(const std::string_view prefix, middleware_t mw)
{
    middlewares_.push_back({std::string(prefix), std::move(mw)});
}

bool router::matches_prefix(std::string_view path, std::string_view prefix)
{
    if (prefix.empty())
        return true;
    if (path == prefix)
        return true;
    if (not path.starts_with(prefix))
        return false;
    return path.size() > prefix.size() && path[prefix.size()] == '/';
}

void router::serve_static(const std::string_view prefix, const std::string& root_dir, serve_static_options opts)
{
    use(prefix, make_serve_static(std::string(prefix), root_dir, std::move(opts)));
}

/** @brief Dispatch an incoming request through middleware chain.
 *
 * Exceptions thrown by middleware or handlers are converted to a 500
 * response here, so they never escape into the server's I/O threads.
 * Calling next() more than once is ignored after the first call.
 */
void router::dispatch(const request& req, response& res) const
{
    try
    {
        dispatch_inner(req, res);
    }
    catch (...)
    {
        set_error(res, 500, "500 Internal Server Error");
    }
    if (req.method == method::head)
    {
        if (!res.headers.contains("Content-Length"))
            res.headers.set("Content-Length", std::to_string(res.body.size()));
        res.body.clear();
    }
}

void router::dispatch_inner(const request& req, response& res) const
{
    if (req.method == method::unknown)
    {
        set_error(res, 405, "405 Method Not Allowed");
        return;
    }

    if (req.path.starts_with("/_aonyx/"))
    {
        handle_system_route(req, res);
        return;
    }

    std::vector<middleware_t> matched;
    for (const auto& entry : middlewares_)
    {
        if (matches_prefix(req.path, entry.prefix))
        {
            matched.push_back(entry.handler);
        }
    }

    util::inner_handler_params_t params;
    auto route_handler = dispatch_trie(req.method).find(req.path, params);
    if (!route_handler && req.method == method::head)
    {
        // HEAD falls back to the GET handler; dispatch() drops the body.
        route_handler = get_trie_.find(req.path, params);
    }

    std::function<void()> final_handler;
    if (route_handler)
    {
        final_handler = [&]() { route_handler(req, res, params); };
    }
    else
    {
        final_handler = [&]()
        {
            // Distinguish "path exists under another method" (405) and
            // automatic OPTIONS from a plain 404.
            std::string allow;
            constexpr std::array<method, 7> methods = {
                method::get, method::head, method::post, method::put, method::patch, method::delete_, method::options
            };
            for (auto m : methods)
            {
                util::inner_handler_params_t ignored;
                bool exists = dispatch_trie(m).find(req.path, ignored) != nullptr;
                if (!exists && m == method::head)
                    exists = get_trie_.find(req.path, ignored) != nullptr;
                if (exists)
                {
                    if (!allow.empty())
                        allow += ", ";
                    allow += method_name(m);
                }
            }
            if (req.method == method::options && !allow.empty())
            {
                res.status = 204;
                res.body.clear();
                res.headers.set("Allow", allow);
                return;
            }
            if (!allow.empty())
            {
                set_error(res, 405, "405 Method Not Allowed");
                res.headers.set("Allow", allow);
                return;
            }
            set_error(res, 404, "404 Not Found");
        };
    }

    std::size_t index = 0;
    bool final_called = false;
    std::function<void()> next;
    next = [&]()
    {
        if (index < matched.size())
        {
            matched[index++](req, res, next);
        }
        else if (!final_called)
        {
            final_called = true;
            final_handler();
        }
    };

    next();
}

/** @brief Register a handler at the given path in the trie. */
void router::route_trie::add(const std::string_view path, util::inner_handler_t&& handler)
{
    auto node = root_;
    for (const auto& segment : split_path(path))
    {
        bool wildcard = is_wildcard_segment(segment);
        auto result = std::find_if(
            node->children.begin(),
            node->children.end(),
            [&](const std::shared_ptr<node_t>& child)
            {
                if (wildcard)
                    return child->is_wildcard;
                return !child->is_wildcard && child->segment == segment;
            }
        );
        if (result == node->children.end())
        {
            auto new_node = std::make_shared<node_t>();
            new_node->segment = segment;
            new_node->is_wildcard = wildcard;
            node->children.push_back(new_node);
            node = new_node;
        }
        else
        {
            node = *result;
        }
    }
    node->handler = std::forward<util::inner_handler_t>(handler);
}

/** @brief Look up a path in the trie and extract wildcard parameters.
 *
 * Fixed segments are preferred, but the search backtracks into the
 * wildcard branch when the fixed branch does not lead to a handler.
 */
util::inner_handler_t router::route_trie::find(const std::string_view path, util::inner_handler_params_t& params) const
{
    params.clear();
    return find_from(root_, split_path(path), 0, params);
}

util::inner_handler_t router::route_trie::find_from(
    const std::shared_ptr<node_t>& node,
    const std::vector<std::string>& segments,
    std::size_t index,
    util::inner_handler_params_t& params
)
{
    if (index == segments.size())
        return node->handler;

    const auto& segment = segments[index];

    auto fixed = std::find_if(
        node->children.begin(),
        node->children.end(),
        [&](const std::shared_ptr<node_t>& child) { return !child->is_wildcard && child->segment == segment; }
    );
    if (fixed != node->children.end())
    {
        if (auto handler = find_from(*fixed, segments, index + 1, params))
            return handler;
    }

    auto wildcard = std::find_if(
        node->children.begin(),
        node->children.end(),
        [](const std::shared_ptr<node_t>& child) { return child->is_wildcard; }
    );
    if (wildcard != node->children.end() && !segment.empty())
    {
        params.push_back(segment);
        if (auto handler = find_from(*wildcard, segments, index + 1, params))
            return handler;
        params.pop_back();
    }

    return {};
}

const router::route_trie& router::dispatch_trie(method method) const
{
    switch (method)
    {
        case method::get:
            return get_trie_;
        case method::head:
            return head_trie_;
        case method::post:
            return post_trie_;
        case method::put:
            return put_trie_;
        case method::patch:
            return patch_trie_;
        case method::delete_:
            return delete_trie_;
        case method::options:
            return options_trie_;
        default:
            return unknown_trie_;
    }
}

router::route_trie& router::dispatch_trie(method method)
{
    switch (method)
    {
        case method::get:
            return get_trie_;
        case method::head:
            return head_trie_;
        case method::post:
            return post_trie_;
        case method::put:
            return put_trie_;
        case method::patch:
            return patch_trie_;
        case method::delete_:
            return delete_trie_;
        case method::options:
            return options_trie_;
        default:
            return unknown_trie_;
    }
}

void router::handle_system_route(const request& req, response& res) const
{
    if (req.path == "/_aonyx/health")
    {
        res.json("{\"status\": \"ok\"}");
    }
    else
    {
        res.json("{\"error\": \"system route not found\"}", 404);
    }
}

} // namespace http
} // namespace aonyx
