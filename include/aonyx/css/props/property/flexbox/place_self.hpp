/** @brief CSS property: place-self
 *
 * place-self CSS property.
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
struct place_self : types::property_base<"place-self">, constants::global_values<place_self>
{
    using super_property = types::property_base<"place-self">;

    place_self() = delete;
    place_self(const std::string_view s) : super_property(std::string(s))
    {
    }
    place_self(std::string_view align, std::string_view justify) : super_property(std::format("{} {}", align, justify))
    {
    }
    inline static constexpr types::property_constant auto_{key, "auto"};
    inline static constexpr types::property_constant normal{key, "normal"};
    inline static constexpr types::property_constant stretch{key, "stretch"};
    inline static constexpr types::property_constant center{key, "center"};
    inline static constexpr types::property_constant start{key, "start"};
    inline static constexpr types::property_constant end{key, "end"};
    inline static constexpr types::property_constant flex_start{key, "flex-start"};
    inline static constexpr types::property_constant flex_end{key, "flex-end"};
    inline static constexpr types::property_constant self_start{key, "self-start"};
    inline static constexpr types::property_constant self_end{key, "self-end"};
    inline static constexpr types::property_constant baseline{key, "baseline"};
    inline static constexpr types::property_constant first_baseline{key, "first baseline"};
    inline static constexpr types::property_constant last_baseline{key, "last baseline"};
};
} // namespace property
} // namespace props
} // namespace css
} // namespace aonyx
