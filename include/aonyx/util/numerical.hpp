/** @brief String-based numerical representation supporting CSS unit suffixes and calc() arithmetic. */
#pragma once

#include <format>
#include <string>
#include <string_view>

namespace aonyx
{
namespace util
{
/** @brief Represents a CSS numerical value (e.g. "10px") or a calc() expression.
 *
 * Arithmetic between numerical values produces a CSS calc() expression,
 * so `100_per - 2_rem` renders as `calc(100% - 2rem)`. Nested
 * expressions are flattened into a single calc().
 */
class numerical
{
public:
    numerical() = default;
    constexpr numerical(const numerical& n) = default;
    constexpr numerical(numerical&& n) = default;
    /** @brief Construct from an int. */
    constexpr numerical(int n) : data(std::to_string(n))
    {
    }
    /** @brief Construct from a double (shortest round-trip formatting). */
    numerical(double a) : data(std::format("{}", a))
    {
    }
    /** @brief Construct from an unsigned long long with a unit suffix (e.g. "px", "rem"). */
    numerical(unsigned long long int n, const std::string_view suffix) : data(std::format("{}{}", n, suffix))
    {
    }
    /** @brief Construct from a long double with a unit suffix. */
    numerical(long double a, const std::string_view suffix) : data(std::format("{}{}", a, suffix))
    {
    }

    /** @brief Add two values, producing a calc() expression. */
    numerical operator+(const numerical& other) const
    {
        return expression(std::format("{} + {}", operand(), other.operand()));
    }
    /** @brief Subtract two values, producing a calc() expression. */
    numerical operator-(const numerical& other) const
    {
        return expression(std::format("{} - {}", operand(), other.operand()));
    }
    /** @brief Multiply two values, producing a calc() expression. */
    numerical operator*(const numerical& other) const
    {
        return expression(std::format("{} * {}", operand(), other.operand()));
    }
    /** @brief Divide two values, producing a calc() expression. */
    numerical operator/(const numerical& other) const
    {
        return expression(std::format("{} / {}", operand(), other.operand()));
    }
    /** @brief Multiply by a scalar, producing a calc() expression. */
    numerical operator*(double scalar) const
    {
        return expression(std::format("{} * {}", operand(), scalar));
    }
    /** @brief Divide by a scalar, producing a calc() expression. */
    numerical operator/(double scalar) const
    {
        return expression(std::format("{} / {}", operand(), scalar));
    }
    /** @brief Multiply a scalar by a value, producing a calc() expression. */
    friend numerical operator*(double scalar, const numerical& value)
    {
        return expression(std::format("{} * {}", scalar, value.operand()));
    }
    /** @brief Unary plus (identity). */
    numerical operator+() const
    {
        return *this;
    }
    /** @brief Unary minus (negation). */
    numerical operator-() const
    {
        if (data.empty())
            return *this;
        if (is_expression)
            return expression(std::format("-1 * {}", operand()));
        if (data.starts_with('-'))
            return numerical{std::string_view(data).substr(1)};
        return numerical{'-' + data};
    }

    /** @brief Return the underlying string representation. */
    constexpr std::string to_string() const noexcept
    {
        return data;
    }

    /** @brief Check whether the value is positive (does not start with '-'). */
    bool is_positive() const noexcept
    {
        return !data.starts_with('-');
    }

private:
    std::string data;
    bool is_expression = false;

    constexpr numerical(const std::string_view d) : data(d)
    {
    }
    numerical(std::string d, bool expression) : data(std::move(d)), is_expression(expression)
    {
    }

    /** @brief The value as an operand: expressions are parenthesized
     * so operator precedence survives flattening into one calc(). */
    std::string operand() const
    {
        if (is_expression)
            return std::format("({})", std::string_view(data).substr(5, data.size() - 6));
        return data;
    }

    static numerical expression(std::string inner)
    {
        return numerical{std::format("calc({})", inner), true};
    }
};
} // namespace util
} // namespace aonyx

template <>
struct std::formatter<aonyx::util::numerical> : std::formatter<std::string>
{
    auto format(const aonyx::util::numerical& n, std::format_context& ctx) const
    {
        return std::formatter<std::string>::format(n.to_string(), ctx);
    }
};
