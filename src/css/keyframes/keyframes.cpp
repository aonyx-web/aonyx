/** @brief Implementation of @keyframes serialization. */

#include <aonyx/css/keyframes.hpp>

#include <format>
#include <sstream>

namespace aonyx
{
namespace css
{
std::string keyframe::to_string() const
{
    return std::format("{} {{ {} }}", selector, plist);
}

std::string keyframes_rule::to_string() const
{
    std::ostringstream oss;
    oss << std::format("@keyframes {} {{", name);
    for (const auto& frame : frames)
        oss << frame.to_string();
    oss << '}';
    return oss.str();
}
} // namespace css
} // namespace aonyx
