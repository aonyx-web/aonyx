/** @brief CSS property: grid-auto-columns
 *
 * grid-auto-columns CSS property.
 */
#pragma once

#include <format>
#include <string>
#include <string_view>

#include <aonyx/css/props/constants/global_values.hpp>
#include <aonyx/css/props/types/property.hpp>

namespace aonyx
{
namespace css
{
namespace props
{
namespace property
{
struct grid_auto_columns : types::property_base<"grid-auto-columns">, constants::global_values<grid_auto_columns>
{
    using super_property = types::property_base<"grid-auto-columns">;

    grid_auto_columns() = delete;
    grid_auto_columns(const std::string_view s) : super_property(std::string(s))
    {
    }
    grid_auto_columns(std::string_view v1, std::string_view v2) : super_property(std::format("{} {}", v1, v2))
    {
    }
    grid_auto_columns(std::string_view v1, std::string_view v2, std::string_view v3)
        : super_property(std::format("{} {} {}", v1, v2, v3))
    {
    }
    inline static constexpr types::property_constant auto_{key, "auto"};
    inline static constexpr types::property_constant min_content{key, "min-content"};
    inline static constexpr types::property_constant max_content{key, "max-content"};
};
} // namespace property
} // namespace props
} // namespace css
} // namespace aonyx
