// Include valgrind.h so we can skip the test below if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"

BOOST_AUTO_TEST_SUITE(BugsTest)

#ifndef __x86_64__
// This test doesn't work with 64-bit because it succeeds in allocating the block of max int...
BOOST_AUTO_TEST_CASE( SPR144340 )
{
    // Trying to create a huge FloatS1D arrow will throw a bad_alloc
    // exception from new(). However, this does not happen when running
    // with valgrind. It just reports an error. So if we are running
    // with valgrind, then lets just ignore the testcase.

    if (RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"))
        return;

    using namespace std;
    bool caught = false;
    try
    {
        FloatS1D s1d(std::numeric_limits<int>::max());
    }
    catch(const std::bad_alloc & ex)
    {
        caught = true;
    }
    BOOST_REQUIRE(caught);
}
#endif

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR146880_1D, T, m1d_test_types )
{
    T var(2,0);
    var.Resize(0);
    T var2 = var;

    // Resize would cause error without fix:
    var.Resize(10);
}
BOOST_AUTO_TEST_CASE_TEMPLATE( SPR146880_2D, T, m2d_test_types )
{
    T var(2,2,0);
    var.Resize(0,0);
    T var2 = var;

    // Resize would cause error without fix:
    var.Resize(10,10);
}
BOOST_AUTO_TEST_CASE_TEMPLATE( SPR146880_3D, T, m3d_test_types )
{
    T var(2,2,2,0);
    var.Resize(0,0,0);
    T var2 = var;

    // Resize would cause error without fix:
    var.Resize(10,10,10);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR143894, T, ml_test_types )
{

    typedef BOOST_TYPEOF_TPL(T()[0]) m_type;

    {
        T var;
        var += m_type();
    }


    {
        UT_SitesContext ctx(UTL::SITE_1);
        T var;
        var += m_type();
    }


    {
        T var;
        var += m_type();
    }
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR147029_1D, T, m1d_test_types )
{
    {
        T var(2,0);
    }
    T var(2,0);
    var.Resize(0);
    T var2 = var;

    // Resize would cause error without fix:
    var.Resize(10);
}
BOOST_AUTO_TEST_CASE_TEMPLATE( SPR147029_2D, T, m2d_test_types )
{
    {
        T var(2,2,0);
    }
    T var(2,2,0);
    var.Resize(0,0);
    T var2 = var;

    // Resize would cause error without fix:
    var.Resize(10,10);
}
BOOST_AUTO_TEST_CASE_TEMPLATE( SPR147029_3D, T, m3d_test_types )
{
    {
        T var(2,2,2,0);
    }
    T var(2,2,2,0);
    var.Resize(0,0,0);
    T var2 = var;

    // Resize would cause error without fix:
    var.Resize(10,10,10);
}

BOOST_AUTO_TEST_CASE(SPR146799)
{
    IntM1D m1d(1,1);

    m1d[SITE_1][0] = 2;
    m1d.Resize(UTL::SV_CONTENT_KEEP, 1);

    BOOST_REQUIRE(m1d.GetDataConfig() != UTL::SV_SCALAR_S);
}

BOOST_AUTO_TEST_CASE(SPR146834)
{
    UnsignedM1D m1d(1);
    m1d.Slice(0,0) |= 5;

    const UnsignedM1D & m1dr = m1d;

    BOOST_REQUIRE_EQUAL(m1d, m1dr[0]);
    BOOST_REQUIRE_EQUAL(m1d, m1dr[SITE_1]);
    BOOST_REQUIRE_EQUAL(m1d, m1dr[SITE_1][0]);

    UnsignedM2D m2d(1,1);
    m2d.Slice(0,0) |= 5;

    const UnsignedM2D & m2dr = m2d;

    BOOST_REQUIRE_EQUAL(m2d, m2dr[SITE_1]);
    BOOST_REQUIRE_EQUAL(m2d, m2dr[SITE_1][0][0]);

    UnsignedM3D m3d(1,1,1);
    m3d.Slice(0,0) |= 5;

    const UnsignedM3D & m3dr = m3d;

    BOOST_REQUIRE_EQUAL(m3d, m3dr[SITE_1]);
    BOOST_REQUIRE_EQUAL(m3d, m3dr[SITE_1][0][0][0]);
}

namespace {
    enum MyEnum
    {
        BugOne
    };
}
BOOST_AUTO_TEST_CASE(SPR156827)
{
    // Bug in EnumS in hdr and ext data
    EnumM<MyEnum> m1(BugOne),m2;
    std::stringstream strm1,strm2;
    strm1 << m2[SITE_1];
    m2[SITE_1] = UTL_VOID;
    m2 = m1;
    strm2 << m2[SITE_1];

    BOOST_REQUIRE_EQUAL(strm1.str(), strm2.str());
}

BOOST_AUTO_TEST_CASE( SPR157631 )
{

    int arr[] = {1,2,3,4,5,6,7,8,9,10};
    IntS1D s1d(arr);
    IntM1D m1d(s1d);

    IntM1D copy(m1d.Slice(2,6));

    IntM1D m1d2, m1d3;
    m1d2 = copy.Slice(2,3);
    m1d3 = m1d2;
    std::cout << m1d2 << std::endl;
    std::cout << m1d3 << std::endl;
    m1d2.Resize(2, SV_CONTENT_KEEP);
    std::cout << m1d2 << std::endl;
    std::cout << m1d3 << std::endl;
    BOOST_REQUIRE_EQUAL(m1d2,m1d3);


}

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR175171_1D, T, m1d_test_types )
{
    T negative(1,100);
    negative[SITE_1][0] = 1;
    negative.Resize(-1);
    // Print would cause error without fix:
    negative.Print();

    T zero(1,100);
    zero[SITE_1][0] = 1;
    zero.Resize(0);
    //Print would cause error without fix:
    zero.Print();
    BOOST_REQUIRE_EQUAL(negative, zero);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR175171_2D, T, m2d_test_types )
{
    {
        T negative(1,2,100);
        negative[SITE_1][0][1] = 1;
        negative.Resize(-1,2);
        // Print would cause error without fix:
        negative.Print();
        
        T zero(1,2,100);
        zero[SITE_1][0][1] = 1;
        zero.Resize(0,2);
        // Print would cause error without fix:
        zero.Print();

        BOOST_REQUIRE_EQUAL(negative, zero);
    }
    {
        T negative(1,2,100);
        negative[SITE_1][0][1] = 1;
        negative.Resize(1,-2);
        // Print would cause error without fix:
        negative.Print();

        T zero(1,2,100);
        zero[SITE_1][0][1] = 1;
        zero.Resize(1,0);
        // Print would cause error without fix:
        zero.Print();

        BOOST_REQUIRE_EQUAL(negative, zero);
    }
}


BOOST_AUTO_TEST_CASE_TEMPLATE( SPR175171_3D, T, m3d_test_types )
{
    {
        T negative(1,2,3,100);
        negative[SITE_1][0][1][2] = 1;
        negative.Resize(-1,2,3);
        // Print would cause error without fix:
        negative.Print();

        T zero(1,2,3,100);
        zero[SITE_1][0][1][2] = 1;
        zero.Resize(0,2,3);
        // Print would cause error without fix:
        zero.Print();

        BOOST_REQUIRE_EQUAL(negative, zero);
    }
    {
        T negative(1,2,3,100);
        negative[SITE_1][0][1][2] = 1;
        negative.Resize(1,-2,3);
        // Print would cause error without fix:
        negative.Print();

        T zero(1,2,3,100);
        zero[SITE_1][0][1][2] = 1;
        zero.Resize(1,0,3);
        // Print would cause error without fix:
        zero.Print();

        BOOST_REQUIRE_EQUAL(negative, zero);
    }
    {
        T negative(1,2,3,100);
        negative[SITE_1][0][1][2] = 1;
        negative.Resize(1,2,-3);
        // Print would cause error without fix:
        negative.Print();

        T zero(1,2,3,100);
        zero[SITE_1][0][1][2] = 1;
        zero.Resize(1,2,0);
        // Print would cause error without fix:
        zero.Print();

        BOOST_REQUIRE_EQUAL(negative, zero);
    }
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR187559_1D, T, m1d_test_types )
{
    using DT = typename T::type;
    DT arr[4] {};
    T m(arr);
    m = arr;
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR187559_2D, T, m2d_test_types )
{
    using DT = typename T::type;
    DT arr[2][3] {};
    T m(arr);
    m = arr;
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SPR187559_3D, T, m3d_test_types )
{
    using DT = typename T::type;
    DT arr[2][3][4] {};
    T m(arr);
    m = arr;
}


BOOST_AUTO_TEST_SUITE_END()
