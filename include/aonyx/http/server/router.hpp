/**
 * @brief HTTP request router.
 *
 * Maps URL patterns to handler functions for each HTTP method
 * using a prefix-trie (radix tree) data structure.
 */

#pragma once

#include <aonyx/http/handler/handler.hpp>
#include <aonyx/http/request.hpp>
#include <aonyx/http/response.hpp>
#include <aonyx/http/server/middleware.hpp>
#include <aonyx/http/server/serve_static.hpp>
#include <functional>
#include <memory>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#define AONYX_PARAM(req, res) const aonyx::http::request &req, aonyx::http::response &res

namespace aonyx
{
namespace http
{
/**
 * @brief Trie-based HTTP request router.
 *
 * Supports GET, HEAD, POST, PUT, PATCH, DELETE, and OPTIONS method
 * routing. A path segment written as {} or {name} is a wildcard
 * parameter; parameters are passed to the handler in order.
 */
class router
{
public:
    /**
     * @brief Register a handler for GET requests on the given path.
     * @tparam Args Handler argument types.
     * @param path URL path pattern (e.g., "/api/users/:id").
     * @param handler Callable invoked when the path is matched.
     */
    template <class... Args>
    void get(const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler);
    /**
     * @brief Register a handler for POST requests on the given path.
     * @tparam Args Handler argument types.
     * @param path URL path pattern.
     * @param handler Callable invoked when the path is matched.
     */
    template <class... Args>
    void post(const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler);
    /**
     * @brief Register a handler for PUT requests on the given path.
     * @tparam Args Handler argument types.
     * @param path URL path pattern.
     * @param handler Callable invoked when the path is matched.
     */
    template <class... Args>
    void put(const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler);
    /**
     * @brief Register a handler for DELETE requests on the given path.
     * @tparam Args Handler argument types.
     * @param path URL path pattern.
     * @param handler Callable invoked when the path is matched.
     */
    template <class... Args>
    void delete_(const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler);
    /** @brief Register a handler for HEAD requests. Without one, HEAD
     *  falls back to the GET handler and the body is discarded. */
    template <class... Args>
    void head(const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler);
    /** @brief Register a handler for PATCH requests on the given path. */
    template <class... Args>
    void patch(const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler);
    /** @brief Register a handler for OPTIONS requests. Without one, an
     *  automatic 204 response with an Allow header is returned. */
    template <class... Args>
    void options(const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler);

    void use(middleware_t mw);
    void use(const std::string_view prefix, middleware_t mw);

    void serve_static(const std::string_view prefix, const std::string& root_dir, serve_static_options opts = {});

    /**
     * @brief Route an incoming request to its registered handler.
     * @param req The incoming HTTP request.
     * @param res The response object to be populated by the handler.
     */
    void dispatch(const request& req, response& res) const;

private:
    void dispatch_inner(const request& req, response& res) const;
    void handle_system_route(const request& req, response& res) const;

    class route_trie
    {
    public:
        struct node_t
        {
            std::string segment;
            bool is_wildcard = false;

            std::vector<std::shared_ptr<node_t>> children;

            util::inner_handler_t handler;
        };

        route_trie() : root_(std::make_shared<node_t>())
        {
        }
        ~route_trie() = default;

        void add(const std::string_view path, util::inner_handler_t&& handler);
        util::inner_handler_t find(const std::string_view path, util::inner_handler_params_t& params) const;

    private:
        static util::inner_handler_t find_from(
            const std::shared_ptr<node_t>& node,
            const std::vector<std::string>& segments,
            std::size_t index,
            util::inner_handler_params_t& params
        );

    private:
        std::shared_ptr<node_t> root_;
    };

    template <class... Args>
    void register_method(
        http::method method, const std::string_view path, util::handler_t<std::type_identity_t<Args>...>&& handler
    );

    const route_trie& dispatch_trie(method method) const;
    route_trie& dispatch_trie(method method);

    struct middleware_entry
    {
        std::string prefix;
        middleware_t handler;
    };

    static bool matches_prefix(std::string_view path, std::string_view prefix);

    route_trie get_trie_;
    route_trie head_trie_;
    route_trie post_trie_;
    route_trie put_trie_;
    route_trie patch_trie_;
    route_trie delete_trie_;
    route_trie options_trie_;
    route_trie unknown_trie_;

    std::vector<middleware_entry> middlewares_;
};
} // namespace http
} // namespace aonyx

#include <aonyx/http/server/details/router.ipp>
