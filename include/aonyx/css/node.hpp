/** @brief css_node: the variant of everything a stylesheet can contain. */
#pragma once

#include <memory>
#include <variant>

#include <aonyx/css/keyframes.hpp>
#include <aonyx/css/rule.hpp>

namespace aonyx
{
namespace css
{
class media_rule;

/** @brief One top-level (or nested) item of a stylesheet.
 *
 * media_rule is held through shared_ptr so that @media blocks can
 * nest. Future at-rules (@supports, @font-face, ...) join this
 * variant as additional alternatives.
 */
using css_node = std::variant<rule, keyframes_rule, std::shared_ptr<media_rule>>;

/** @brief Serialize any css_node to a CSS string. */
std::string to_string(const css_node& node);
} // namespace css
} // namespace aonyx
