/** @brief @keyframes rules: keyframe blocks and the keyframes() factory. */
#pragma once

#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <aonyx/css/property_list.hpp>
#include <aonyx/util/numerical.hpp>

namespace aonyx
{
namespace css
{
/** @brief One keyframe block, e.g. `50% { opacity:0.5; }`. */
class keyframe
{
public:
    keyframe(std::string_view selector, property_list plist) : selector(selector), plist(std::move(plist))
    {
    }

    std::string to_string() const;

private:
    std::string selector;
    property_list plist;
};

/** @brief A keyframe at a percentage offset, e.g. frame(50_per, props). */
inline keyframe frame(util::numerical offset, property_list plist)
{
    return keyframe(offset.to_string(), std::move(plist));
}

/** @brief The `from` keyframe (equivalent to 0%). */
inline keyframe from(property_list plist)
{
    return keyframe("from", std::move(plist));
}

/** @brief The `to` keyframe (equivalent to 100%). */
inline keyframe to(property_list plist)
{
    return keyframe("to", std::move(plist));
}

/** @brief An @keyframes rule with a name and ordered keyframe blocks. */
class keyframes_rule
{
public:
    keyframes_rule(std::string_view name, std::vector<keyframe> frames) : name(name), frames(std::move(frames))
    {
    }

    std::string to_string() const;

private:
    std::string name;
    std::vector<keyframe> frames;
};

/** @brief Create an @keyframes rule from keyframe blocks. */
template <typename... Frames>
keyframes_rule keyframes(std::string_view name, Frames... frames)
{
    return keyframes_rule(name, std::vector<keyframe>{std::move(frames)...});
}
} // namespace css
} // namespace aonyx
