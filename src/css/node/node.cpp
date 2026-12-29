/** @brief Implementation of css_node serialization. */

#include <aonyx/css/media.hpp>
#include <aonyx/css/node.hpp>

namespace aonyx
{
namespace css
{
std::string to_string(const css_node& node)
{
    return std::visit(
        [](const auto& n) -> std::string
        {
            if constexpr (std::is_same_v<std::decay_t<decltype(n)>, std::shared_ptr<media_rule>>)
                return n->to_string();
            else
                return n.to_string();
        },
        node
    );
}
} // namespace css
} // namespace aonyx
