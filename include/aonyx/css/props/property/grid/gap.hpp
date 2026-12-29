/** @brief CSS property: gap
 *
 * gap CSS property.
 */
#pragma once

#include <format>
#include <string>
#include <string_view>

#include <aonyx/css/props/constants/global_values.hpp>
#include <aonyx/css/props/types/property.hpp>
#include <aonyx/util/numerical.hpp>

namespace aonyx
{
namespace css
{
namespace props
{
namespace property
{
struct gap : types::property_base<"gap">, constants::global_values<gap>
{
    using super_property = types::property_base<"gap">;

    gap() = delete;
    gap(const std::string_view s) : super_property(std::string(s))
    {
    }
    gap(std::string_view row, std::string_view column) : super_property(std::format("{} {}", row, column))
    {
    }
    gap(util::numerical n) : super_property(n.to_string())
    {
    }
    gap(util::numerical row, util::numerical column) : super_property(std::format("{} {}", row, column))
    {
    }
};
} // namespace property
} // namespace props
} // namespace css
} // namespace aonyx
