#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MAIN                                                                                                                        
#include <boost/test/unit_test.hpp>
#include <cstdlib>

BOOST_AUTO_TEST_SUITE(FEATURE_LSIT_TEST)

BOOST_AUTO_TEST_CASE(Test1)
{
    BOOST_REQUIRE_EQUAL(system("$CUSTOMER_DIR/bin/licenseFeatureList -f /vobs/lc-comp/cosmos/licensing/feature_list_tool/unit_test/unit_test.bin"), 0);
}

BOOST_AUTO_TEST_SUITE_END()
