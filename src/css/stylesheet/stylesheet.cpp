/** @brief Implementation of CSS stylesheet management. */

#include <aonyx/css/stylesheet.hpp>

#include <sstream>

namespace aonyx
{
namespace css
{
/** @brief Serialize the full stylesheet to a string.
 *  @return Concatenated string of all CSS nodes. */
std::string stylesheet::to_string() const
{
    std::ostringstream oss;
    for (const auto& node : nodes)
        oss << css::to_string(node);
    return oss.str();
}
} // namespace css
} // namespace aonyx
