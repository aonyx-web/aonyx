#include <aonyx/css/literals.hpp>
#include <aonyx/util/literal/numerical.hpp>
#include <boost/test/unit_test.hpp>

using namespace aonyx::util;
using namespace aonyx::css::literals;

BOOST_AUTO_TEST_SUITE(UtilLiteralTest)

BOOST_AUTO_TEST_CASE(LengthLiterals)
{
    BOOST_CHECK_EQUAL((10_px).to_string(), "10px");
    BOOST_CHECK_EQUAL((1.5_px).to_string(), "1.5px");
    BOOST_CHECK_EQUAL((20_rem).to_string(), "20rem");
    BOOST_CHECK_EQUAL((2.5_rem).to_string(), "2.5rem");
    BOOST_CHECK_EQUAL((30_em).to_string(), "30em");
    BOOST_CHECK_EQUAL((3.5_em).to_string(), "3.5em");
    BOOST_CHECK_EQUAL((60_ch).to_string(), "60ch");
    BOOST_CHECK_EQUAL((100_vw).to_string(), "100vw");
    BOOST_CHECK_EQUAL((100_svh).to_string(), "100svh");
    BOOST_CHECK_EQUAL((2.54_cm).to_string(), "2.54cm");
    BOOST_CHECK_EQUAL((1_in).to_string(), "1in");
    BOOST_CHECK_EQUAL((12_pt).to_string(), "12pt");
}

BOOST_AUTO_TEST_CASE(PercentageLiterals)
{
    BOOST_CHECK_EQUAL((100_per).to_string(), "100%");
    BOOST_CHECK_EQUAL((50.5_per).to_string(), "50.5%");
    BOOST_CHECK_EQUAL((100_percent).to_string(), "100%");
}

BOOST_AUTO_TEST_CASE(TimeAngleAndOtherLiterals)
{
    BOOST_CHECK_EQUAL((0.2_s).to_string(), "0.2s");
    BOOST_CHECK_EQUAL((200_ms).to_string(), "200ms");
    BOOST_CHECK_EQUAL((45_deg).to_string(), "45deg");
    BOOST_CHECK_EQUAL((0.5_turn).to_string(), "0.5turn");
    BOOST_CHECK_EQUAL((60_hz).to_string(), "60Hz");
    BOOST_CHECK_EQUAL((2_dppx).to_string(), "2dppx");
    BOOST_CHECK_EQUAL((1_fr).to_string(), "1fr");
}

BOOST_AUTO_TEST_CASE(NegativeLiteral)
{
    BOOST_CHECK_EQUAL((-10_px).to_string(), "-10px");
    BOOST_CHECK_EQUAL((-(-10_px)).to_string(), "10px");
}

BOOST_AUTO_TEST_CASE(CalcArithmetic)
{
    BOOST_CHECK_EQUAL((100_per - 2_rem).to_string(), "calc(100% - 2rem)");
    BOOST_CHECK_EQUAL((10_px + 5_px).to_string(), "calc(10px + 5px)");
    // Nested expressions flatten into a single calc().
    BOOST_CHECK_EQUAL(((100_per - 2_rem) / 2).to_string(), "calc((100% - 2rem) / 2)");
    BOOST_CHECK_EQUAL((2 * 10_px).to_string(), "calc(2 * 10px)");
    BOOST_CHECK_EQUAL((10_px * 2).to_string(), "calc(10px * 2)");
    BOOST_CHECK_EQUAL((-(10_px + 5_rem)).to_string(), "calc(-1 * (10px + 5rem))");
}

BOOST_AUTO_TEST_SUITE_END()
