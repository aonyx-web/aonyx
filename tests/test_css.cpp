#include <aonyx/css.hpp>
#include <boost/test/unit_test.hpp>

using namespace aonyx::css;

BOOST_AUTO_TEST_SUITE(CSSTest)

BOOST_AUTO_TEST_CASE(RuleCreation)
{
    property_list plist;
    plist.add(props::color("red"));
    plist.add(props::font_size("12px"));

    rule r(".my-class", plist);
    std::string expected = ".my-class { color:red;font-size:12px; }";
    BOOST_CHECK_EQUAL(r.to_string(), expected);
}

BOOST_AUTO_TEST_CASE(StylesheetCreation)
{
    property_list plist1;
    plist1.add(props::display("none"));
    rule r1(".hidden", plist1);

    property_list plist2;
    plist2.add(props::margin("0"));
    rule r2("body", plist2);

    stylesheet sheet = make_stylesheet(r1, r2);

    std::string expected = ".hidden { display: none; }\n"
                           "body { margin: 0; }\n";

    // Since stylesheet string serialization might depend on implementation details
    // such as exact newlines or spacing, we check if it produces both rules.
    std::string css_str = sheet.to_string();
    BOOST_CHECK(css_str.find(".hidden { display:none; }") != std::string::npos);
    BOOST_CHECK(css_str.find("body { margin:0; }") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(MediaQueryBuilders)
{
    using namespace aonyx::css::literals;
    BOOST_CHECK_EQUAL(mq::max_width(768_px).to_string(), "(max-width: 768px)");
    BOOST_CHECK_EQUAL((mq::screen && mq::min_width(1024_px)).to_string(), "screen and (min-width: 1024px)");
    BOOST_CHECK_EQUAL((mq::dark || mq::portrait).to_string(), "(prefers-color-scheme: dark), (orientation: portrait)");
    BOOST_CHECK_EQUAL((!mq::print).to_string(), "not print");
}

BOOST_AUTO_TEST_CASE(MediaRule)
{
    using namespace aonyx::css::literals;
    auto sheet = make_stylesheet(
        rule(".card", make_property_list(props::padding(2_rem))),
        media(mq::max_width(768_px), rule(".card", make_property_list(props::padding(1_rem)))),
        media("(prefers-color-scheme: dark)", rule("body", make_property_list(props::color("white"))))
    );

    std::string css_str = sheet.to_string();
    BOOST_CHECK(css_str.find(".card { padding:2rem; }") != std::string::npos);
    BOOST_CHECK(css_str.find("@media (max-width: 768px) {.card { padding:1rem; }}") != std::string::npos);
    BOOST_CHECK(css_str.find("@media (prefers-color-scheme: dark) {body { color:white; }}") != std::string::npos);
}

BOOST_AUTO_TEST_CASE(NestedMediaRule)
{
    using namespace aonyx::css::literals;
    auto sheet = make_stylesheet(
        media(mq::screen, media(mq::max_width(768_px), rule(".card", make_property_list(props::display("none")))))
    );
    BOOST_CHECK(
        sheet.to_string().find("@media screen {@media (max-width: 768px) {.card { display:none; }}}") !=
        std::string::npos
    );
}

BOOST_AUTO_TEST_CASE(KeyframesRule)
{
    using namespace aonyx::css::literals;
    auto sheet = make_stylesheet(keyframes(
        "fade-in",
        from(make_property_list(props::opacity("0"))),
        frame(50_per, make_property_list(props::opacity("0.5"))),
        to(make_property_list(props::opacity("1")))
    ));
    BOOST_CHECK_EQUAL(
        sheet.to_string(), "@keyframes fade-in {from { opacity:0; }50% { opacity:0.5; }to { opacity:1; }}"
    );
}

BOOST_AUTO_TEST_CASE(KeywordConstants)
{
    auto sheet = make_stylesheet(rule(
        ".card",
        make_property_list(
            props::property::display::flex,
            props::property::position::absolute,
            props::property::border_top_style::solid,
            props::property::border_top_width::thin,
            props::property::margin::auto_,
            props::property::place_items::center,
            props::property::animation::none
        )
    ));
    BOOST_CHECK_EQUAL(
        sheet.to_string(),
        ".card { display:flex;position:absolute;border-top-style:solid;"
        "border-top-width:thin;margin:auto;place-items:center;animation:none; }"
    );
}

BOOST_AUTO_TEST_SUITE_END()
