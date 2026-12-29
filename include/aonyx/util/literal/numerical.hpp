/** @brief User-defined literals for CSS numerical values with units.
 *
 * Bring them into scope explicitly, e.g.
 * `using namespace aonyx::css::literals;`, then write `10_px`,
 * `1.5_rem`, `100_per`, `0.2_s`. Note that `_s` and `_ms` can clash
 * with the std::string and std::chrono literals if those namespaces
 * are also imported.
 */
#pragma once

#include <aonyx/util/numerical.hpp>

namespace aonyx
{
namespace util
{
namespace literal
{
#define AONYX_DEFINE_UNIT_LITERAL(suffix, unit)                                                                        \
    inline numerical operator""_##suffix(unsigned long long int n)                                                     \
    {                                                                                                                  \
        return numerical{n, unit};                                                                                     \
    }                                                                                                                  \
    inline numerical operator""_##suffix(long double a)                                                                \
    {                                                                                                                  \
        return numerical{a, unit};                                                                                     \
    }

// length
AONYX_DEFINE_UNIT_LITERAL(px, "px")
AONYX_DEFINE_UNIT_LITERAL(rem, "rem")
AONYX_DEFINE_UNIT_LITERAL(em, "em")
AONYX_DEFINE_UNIT_LITERAL(ex, "ex")
AONYX_DEFINE_UNIT_LITERAL(ch, "ch")
AONYX_DEFINE_UNIT_LITERAL(cap, "cap")
AONYX_DEFINE_UNIT_LITERAL(ic, "ic")
AONYX_DEFINE_UNIT_LITERAL(lh, "lh")
AONYX_DEFINE_UNIT_LITERAL(rlh, "rlh")
AONYX_DEFINE_UNIT_LITERAL(vw, "vw")
AONYX_DEFINE_UNIT_LITERAL(vh, "vh")
AONYX_DEFINE_UNIT_LITERAL(vmin, "vmin")
AONYX_DEFINE_UNIT_LITERAL(vmax, "vmax")
AONYX_DEFINE_UNIT_LITERAL(svw, "svw")
AONYX_DEFINE_UNIT_LITERAL(svh, "svh")
AONYX_DEFINE_UNIT_LITERAL(lvw, "lvw")
AONYX_DEFINE_UNIT_LITERAL(lvh, "lvh")
AONYX_DEFINE_UNIT_LITERAL(dvw, "dvw")
AONYX_DEFINE_UNIT_LITERAL(dvh, "dvh")
AONYX_DEFINE_UNIT_LITERAL(cm, "cm")
AONYX_DEFINE_UNIT_LITERAL(mm, "mm")
AONYX_DEFINE_UNIT_LITERAL(q, "q")
AONYX_DEFINE_UNIT_LITERAL(in, "in")
AONYX_DEFINE_UNIT_LITERAL(pt, "pt")
AONYX_DEFINE_UNIT_LITERAL(pc, "pc")

// percentage
AONYX_DEFINE_UNIT_LITERAL(per, "%")
AONYX_DEFINE_UNIT_LITERAL(percent, "%")

// time
AONYX_DEFINE_UNIT_LITERAL(s, "s")
AONYX_DEFINE_UNIT_LITERAL(ms, "ms")

// angle
AONYX_DEFINE_UNIT_LITERAL(deg, "deg")
AONYX_DEFINE_UNIT_LITERAL(grad, "grad")
AONYX_DEFINE_UNIT_LITERAL(rad, "rad")
AONYX_DEFINE_UNIT_LITERAL(turn, "turn")

// frequency
AONYX_DEFINE_UNIT_LITERAL(hz, "Hz")
AONYX_DEFINE_UNIT_LITERAL(khz, "kHz")

// resolution
AONYX_DEFINE_UNIT_LITERAL(dpi, "dpi")
AONYX_DEFINE_UNIT_LITERAL(dpcm, "dpcm")
AONYX_DEFINE_UNIT_LITERAL(dppx, "dppx")

// flex
AONYX_DEFINE_UNIT_LITERAL(fr, "fr")

#undef AONYX_DEFINE_UNIT_LITERAL
} // namespace literal
} // namespace util
} // namespace aonyx
