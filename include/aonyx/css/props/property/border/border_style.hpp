/** @brief CSS property: border-style
 *
 * border-style CSS property.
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
struct border_style : types::property_base<"border-style">, constants::global_values<border_style>
{
    using super_property = types::property_base<"border-style">;

    border_style() = delete;
    border_style(const std::string_view s) : super_property(std::string(s))
    {
    }
    border_style(std::string_view vertical, std::string_view horizontal)
        : super_property(std::format("{} {}", vertical, horizontal))
    {
    }
    border_style(std::string_view top, std::string_view horizontal, std::string_view bottom)
        : super_property(std::format("{} {} {}", top, horizontal, bottom))
    {
    }
    border_style(std::string_view top, std::string_view right, std::string_view bottom, std::string_view left)
        : super_property(std::format("{} {} {} {}", top, right, bottom, left))
    {
    }
    inline static constexpr types::property_constant none{key, "none"};
    inline static constexpr types::property_constant hidden{key, "hidden"};
    inline static constexpr types::property_constant dotted{key, "dotted"};
    inline static constexpr types::property_constant dashed{key, "dashed"};
    inline static constexpr types::property_constant solid{key, "solid"};
    inline static constexpr types::property_constant double_{key, "double"};
    inline static constexpr types::property_constant groove{key, "groove"};
    inline static constexpr types::property_constant ridge{key, "ridge"};
    inline static constexpr types::property_constant inset{key, "inset"};
    inline static constexpr types::property_constant outset{key, "outset"};
};
} // namespace property
} // namespace props
} // namespace css
} // namespace aonyx
