/** @brief CSS property: margin-inline-start
 *
 * margin-inline-start CSS property.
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
struct margin_inline_start : types::property_base<"margin-inline-start">, constants::global_values<margin_inline_start>
{
    using super_property = types::property_base<"margin-inline-start">;

    margin_inline_start() = delete;
    margin_inline_start(const std::string_view s) : super_property(std::string(s))
    {
    }
    margin_inline_start(util::numerical s) : super_property(s.to_string())
    {
    }
    inline static constexpr types::property_constant auto_{key, "auto"};
};
} // namespace property
} // namespace props
} // namespace css
} // namespace aonyx
