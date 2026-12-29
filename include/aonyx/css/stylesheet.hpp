/** @brief Defines the stylesheet class and the make_stylesheet() convenience function. */

#pragma once

#include <string>
#include <utility>
#include <vector>

#include <aonyx/css/media.hpp>
#include <aonyx/css/node.hpp>

namespace aonyx
{
namespace css
{
/**
 * @brief A CSS stylesheet: an ordered collection of css_nodes
 * (rules, @media blocks and @keyframes).
 */
class stylesheet
{
public:
    /** @brief Append a rule, @media block or @keyframes to the stylesheet. */
    template <typename Node>
    void add(Node node)
    {
        nodes.push_back(to_node(std::move(node)));
    }

    /**
     * @brief Serialize the stylesheet to a CSS string.
     * @return A string containing all nodes in order.
     */
    std::string to_string() const;

private:
    std::vector<css_node> nodes;
};

/**
 * @brief Create a stylesheet from rules, @media blocks and @keyframes,
 * in any mixture and order.
 */
template <typename... Ts>
stylesheet make_stylesheet(Ts... nodes)
{
    stylesheet result{};
    (result.add(std::move(nodes)), ...);
    return result;
}
} // namespace css
} // namespace aonyx
