// CSS unit literals and calc() arithmetic.
//
// Build target: example_css_literals (links only aonyx::css).
// Prints the generated stylesheet to stdout.

#include <aonyx/css.hpp>
#include <iostream>

namespace css = aonyx::css;
namespace props = css::props;

int main()
{
    // Bring the unit suffixes into scope: 10_px, 1.5_rem, 100_per, 0.2_s, ...
    using namespace aonyx::css::literals;

    auto card = css::make_property_list(
        // Lengths and percentages as literals instead of strings.
        props::property::width(100_per - 2_rem), // calc(100% - 2rem)
        props::property::max_width(60_ch),
        props::property::margin(0_px, 1_rem),
        props::property::padding(1.5_rem),
        props::property::border_radius(16_px),
        props::property::font_size(1.25_rem),
        // Arithmetic between literals produces calc() expressions.
        props::property::gap(1_rem + 4_px),             // calc(1rem + 4px)
        props::property::height((100_svh - 4_rem) / 2), // calc((100svh - 4rem) / 2)
        // Time literals.
        props::property::transition_duration(0.2_s)
    );

    auto badge = css::make_property_list(
        props::property::width(2.5_em),
        props::property::height(2.5_em),
        props::property::margin_top(-0.5_rem),
        props::property::transition_duration(200_ms)
    );

    auto stylesheet = css::make_stylesheet(
        css::rule(".card", card),
        css::rule(".badge", badge),
        // @media with a query built from a unit literal.
        css::media(
            css::mq::max_width(768_px), css::rule(".card", css::make_property_list(props::property::padding(1_rem)))
        ),
        css::media(
            css::mq::dark, css::rule("body", css::make_property_list(props::property::background_color("#121212")))
        ),
        // @keyframes with percentage-literal offsets.
        css::keyframes(
            "fade-in",
            css::from(css::make_property_list(props::property::opacity("0"))),
            css::to(css::make_property_list(props::property::opacity("1")))
        )
    );

    std::cout << stylesheet.to_string() << '\n';
    return 0;
}
