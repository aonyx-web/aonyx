/** @brief @media rules and the mq:: media-query builders. */
#pragma once

#include <format>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <aonyx/css/node.hpp>
#include <aonyx/util/numerical.hpp>

namespace aonyx
{
namespace css
{
/** @brief A media query, built with the mq:: helpers or from a raw string.
 *
 * Queries compose with && (and), || (or) and ! (not).
 */
class media_query
{
public:
    media_query(std::string_view query) : query(query)
    {
    }
    media_query(const char* query) : query(query)
    {
    }

    const std::string& to_string() const
    {
        return query;
    }

    friend media_query operator&&(const media_query& a, const media_query& b)
    {
        return media_query(std::format("{} and {}", a.query, b.query));
    }
    friend media_query operator||(const media_query& a, const media_query& b)
    {
        return media_query(std::format("{}, {}", a.query, b.query));
    }
    friend media_query operator!(const media_query& a)
    {
        return media_query(std::format("not {}", a.query));
    }

private:
    std::string query;
};

namespace mq
{
inline media_query feature(std::string_view name, std::string_view value)
{
    return media_query(std::format("({}: {})", name, value));
}
inline media_query min_width(util::numerical v)
{
    return feature("min-width", v.to_string());
}
inline media_query max_width(util::numerical v)
{
    return feature("max-width", v.to_string());
}
inline media_query min_height(util::numerical v)
{
    return feature("min-height", v.to_string());
}
inline media_query max_height(util::numerical v)
{
    return feature("max-height", v.to_string());
}
inline media_query orientation(std::string_view v)
{
    return feature("orientation", v);
}
inline media_query prefers_color_scheme(std::string_view v)
{
    return feature("prefers-color-scheme", v);
}
inline media_query hover(std::string_view v)
{
    return feature("hover", v);
}
inline media_query pointer(std::string_view v)
{
    return feature("pointer", v);
}

inline const media_query all{"all"};
inline const media_query screen{"screen"};
inline const media_query print{"print"};
inline const media_query dark = prefers_color_scheme("dark");
inline const media_query light = prefers_color_scheme("light");
inline const media_query portrait = orientation("portrait");
inline const media_query landscape = orientation("landscape");
} // namespace mq

/** @brief An @media rule: a query plus nested css_nodes. */
class media_rule
{
public:
    media_rule(media_query query, std::vector<css_node> children)
        : query(std::move(query)), children(std::move(children))
    {
    }

    std::string to_string() const;

private:
    media_query query;
    std::vector<css_node> children;
};

/** @brief Convert a rule / keyframes_rule / media_rule into a css_node. */
inline css_node to_node(rule r)
{
    return css_node(std::move(r));
}
inline css_node to_node(keyframes_rule r)
{
    return css_node(std::move(r));
}
inline css_node to_node(media_rule r)
{
    return css_node(std::make_shared<media_rule>(std::move(r)));
}
inline css_node to_node(css_node n)
{
    return n;
}
/** @brief Create an @media rule. Children may be rules, @keyframes,
 * or nested @media rules. A raw string query is also accepted. */
template <typename... Children>
media_rule media(media_query query, Children... children)
{
    std::vector<css_node> nodes;
    (nodes.emplace_back(to_node(std::move(children))), ...);
    return media_rule(std::move(query), std::move(nodes));
}

} // namespace css
} // namespace aonyx
