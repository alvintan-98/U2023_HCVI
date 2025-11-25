#include <VarMacros.h>
#include <limits>

BOOST_AUTO_TEST_SUITE(GetTextTest)


template<class T>
struct TestText
{
    static void eval()
    {
        T val = UTL_VOID;
        BOOST_REQUIRE_EQUAL("UTL_VOID",val.GetText());
        std::stringstream strm;
        strm << val;
        BOOST_REQUIRE_EQUAL("UTL_VOID",strm.str());
    }
};

#define TEST_CAST(name) \
    TestText<name>::eval();

#define OA_TYPE_IMPL(display, type) \
    TEST_CAST(display);

BOOST_AUTO_TEST_CASE( ObjectTest )
{
    TEST_CAST(Object);
    OA_TYPES_MACRO()
}

#undef OA_TYPE_IMPL
#undef TEST_CAST

BOOST_AUTO_TEST_CASE( SiteTest )
{
    {
        Sites sites = SITE_1 + SITE_4 + SITE_10 + SITE_200;
        BOOST_REQUIRE_EQUAL("SITE_1,SITE_4,SITE_10,SITE_200",sites.GetText());
        std::stringstream strm;
        strm << sites;
        BOOST_REQUIRE_EQUAL("SITE_1,SITE_4,SITE_10,SITE_200",strm.str());
    }

    {
        Sites sites;
        BOOST_REQUIRE_EQUAL("NO_SITES",sites.GetText());
        std::stringstream strm;
        strm << sites;
        BOOST_REQUIRE_EQUAL("NO_SITES",strm.str());
    }
}

BOOST_AUTO_TEST_SUITE_END()

