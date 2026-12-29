/** @brief Static file serving middleware. */

#include <aonyx/http/mime_types.hpp>
#include <aonyx/http/request.hpp>
#include <aonyx/http/response.hpp>
#include <aonyx/http/server/serve_static.hpp>
#include <filesystem>
#include <fstream>

namespace aonyx::http
{
namespace
{
bool is_within(const std::filesystem::path& root, const std::filesystem::path& candidate)
{
    auto root_it = root.begin();
    auto cand_it = candidate.begin();
    for (; root_it != root.end(); ++root_it, ++cand_it)
    {
        if (cand_it == candidate.end() || *root_it != *cand_it)
            return false;
    }
    return true;
}
} // namespace

middleware_t make_serve_static(const std::string& prefix, const std::string& root_dir, serve_static_options opts)
{
    return [prefix, root_dir, opts = std::move(opts)](const request& req, response& res, next_t next)
    {
        namespace fs = std::filesystem;

        if (req.method != method::get && req.method != method::head)
        {
            next();
            return;
        }

        std::string_view rel = req.path;
        if (!rel.starts_with(prefix))
        {
            next();
            return;
        }
        rel.remove_prefix(prefix.size());
        while (!rel.empty() && rel.front() == '/')
            rel.remove_prefix(1);

        fs::path rel_path(rel);
        if (rel_path.empty() || rel.ends_with('/'))
            rel_path /= opts.index;

        if (!opts.dotfiles)
        {
            for (const auto& part : rel_path)
            {
                auto name = part.string();
                if (name.size() > 1 && name.front() == '.')
                {
                    next();
                    return;
                }
                if (name == "..")
                {
                    next();
                    return;
                }
            }
        }

        std::error_code ec;
        fs::path root = fs::canonical(root_dir, ec);
        if (ec)
        {
            next();
            return;
        }

        // canonical() resolves symlinks, so a link inside the root that
        // points outside it is rejected by the containment check below.
        fs::path full = fs::canonical(root / rel_path, ec);
        if (ec)
        {
            next();
            return;
        }
        if (fs::is_directory(full, ec))
        {
            full = fs::canonical(full / opts.index, ec);
            if (ec)
            {
                next();
                return;
            }
        }
        if (!is_within(root, full) || !fs::is_regular_file(full, ec))
        {
            next();
            return;
        }

        std::ifstream file(full, std::ios::binary);
        if (!file)
        {
            next();
            return;
        }

        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

        std::string ext = full.extension().string();
        if (!ext.empty() && ext.front() == '.')
            ext = ext.substr(1);

        res.status = 200;
        res.body = std::move(content);
        res.headers.set("Content-Type", std::string(mime_type(ext)));
        if (!opts.cache_control.empty())
            res.headers.set("Cache-Control", opts.cache_control);
    };
}
} // namespace aonyx::http
