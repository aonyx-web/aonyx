/** @brief Implementation of @media serialization. */

#include <aonyx/css/media.hpp>

#include <format>
#include <sstream>

namespace aonyx
{
namespace css
{
std::string media_rule::to_string() const
{
    std::ostringstream oss;
    oss << std::format("@media {} {{", query.to_string());
    for (const auto& child : children)
        oss << css::to_string(child);
    oss << '}';
    return oss.str();
}
} // namespace css
} // namespace aonyx
