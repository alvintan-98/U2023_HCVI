#include <VarMacros.h>
#include <limits>

BOOST_AUTO_TEST_SUITE(UTL_VOIDTest)


// This test ensures all SV types have conversion operators in MagicVar
//
// If this test fails, update the MagicVar class and MagicVar.cpp file to have the new ObjectAccess types.
// 
// TestCast enforces this by returning T&, disallowing the MagicVar constructor.

template<class T>
struct TestCast
{
    static T & eval()
    {
        return UTL_VOID;
    }
};

#define TEST_CAST(name) \
    BOOST_REQUIRE_EQUAL(&UTL_VOID,reinterpret_cast<MagicVar*>(&TestCast<name>::eval()));
    
#define SV_TYPE_IMPL(display, pre, post, type, cfg) \
    TEST_CAST(pre ## post) \
    TEST_CAST(ArrayOf ## pre ## post)

BOOST_AUTO_TEST_CASE( SVTest )
{
    TEST_CAST(BasicVar);
    TEST_CAST(ArrayOfBasicVar);
    SV_TYPES_MACRO_WITH_PIN()
}

#define OA_TYPE_IMPL(display, type) \
    TEST_CAST(display);

BOOST_AUTO_TEST_CASE( OATest )
{
    TEST_CAST(Object);
    OA_TYPES_MACRO()
}

template<class T>
struct TestVoid
{
    static void eval()
    {
        T val = UTL_VOID;
        BOOST_REQUIRE(!val.Valid());
        BOOST_REQUIRE_EQUAL(val, UTL_VOID);
        T val2 = val;
        BOOST_REQUIRE(!val2.Valid());
        BOOST_REQUIRE_EQUAL(val2, UTL_VOID);
        BOOST_REQUIRE_EQUAL(val, val2);
        val2 = val;
        BOOST_REQUIRE(!val2.Valid());
        BOOST_REQUIRE_EQUAL(val2, UTL_VOID);
        BOOST_REQUIRE_EQUAL(val, val2);
        val2 = UTL_VOID;
        BOOST_REQUIRE(!val2.Valid());
        BOOST_REQUIRE_EQUAL(val2, UTL_VOID);
        BOOST_REQUIRE_EQUAL(val, val2);
    }
};

#undef TEST_CAST
#define TEST_CAST(name) \
    TestVoid<name>::eval();

BOOST_AUTO_TEST_CASE( ConstructTest )
{
    TEST_CAST(Object);
    OA_TYPES_MACRO()
    SV_TYPES_MACRO_WITH_PIN()
}

#undef SV_TYPE_IMPL
#undef OA_TYPE_IMPL
#undef TEST_CAST

BOOST_AUTO_TEST_CASE( SPR135729 )
{
    BOOST_REQUIRE_EQUAL(IntS(UTL_VOID).operator int(),              std::numeric_limits<int>::min());
    BOOST_REQUIRE_EQUAL(UnsignedS(UTL_VOID).operator unsigned(),    std::numeric_limits<unsigned>::max());
    BOOST_REQUIRE_EQUAL(FloatS(UTL_VOID).operator double(),         std::numeric_limits<float>::max());
}

BOOST_AUTO_TEST_SUITE_END()
