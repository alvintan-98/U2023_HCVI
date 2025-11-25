BOOST_AUTO_TEST_SUITE(MethodTest1)
typedef boost::mpl::joint_view<sm1d_test_types,sl_test_types> slsm1d_test_types;
BOOST_AUTO_TEST_CASE_TEMPLATE( GetSizeAll1D, T, slsm1d_test_types )
{
    T var(5);

    BOOST_REQUIRE_EQUAL(5,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(3));
}
BOOST_AUTO_TEST_CASE_TEMPLATE( GetSizeML, T, ml_test_types )
{
    T var(5);

    BOOST_REQUIRE(var.GetSize() == 5);

    IntM sizes;

    for(UTL::SITE site : GetLoadedSites())
    {
        var[site].Resize((int)site,0);
        sizes[site] = (int)site;
    }
    BOOST_REQUIRE(var.GetSize() == sizes);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( GetSizeSM2D, T, sm2d_test_types )
{
    T var(5,4);

    BOOST_REQUIRE_EQUAL(20,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(4,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(3));
}

BOOST_AUTO_TEST_CASE_TEMPLATE( GetSizeSM3D, T, sm3d_test_types )
{
    T var(5,4,3);

    BOOST_REQUIRE_EQUAL(60,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(4,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(3));
}

BOOST_AUTO_TEST_CASE_TEMPLATE( LoadedSitesAssign, T, multisite_test_types )
{
    T var1(GenerateData<T>::val());
    T var2(GenerateData<T>::val());
    T var3(GenerateData<T>::val());
    var1 = 1;
    var2 = 2;
    var3 = 3;

    {
        UT_SitesContext ctx(UTL::SITE_1);
        var1.LoadedSitesAssign(var2);
    }
    
    BOOST_REQUIRE(var1 == 2);

    ClearScalarValue(var3);

    {
        UT_SitesContext ctx(list_of(UTL::SITE_1)(UTL::SITE_2));
        var1.LoadedSitesAssign(var3);
    }
    BOOST_REQUIRE(var1 == 3);
}

typedef boost::mpl::joint_view<s1d_test_types,sl_test_types> sls1d_test_types;
BOOST_AUTO_TEST_CASE_TEMPLATE( Iterators1D, T, sls1d_test_types )
{
    T var(5);
    T const& cvar = var;
    {
        auto it = var.Begin();

        decltype(it) it2;
        it2 = var.Begin();
    }
    {
        auto it = cvar.Begin();

        decltype(it) it2;
        it2 = cvar.Begin();
    }
}

BOOST_AUTO_TEST_CASE_TEMPLATE( Iterators2D, T, s2d_test_types )
{
    T var(5,5);
    T const& cvar = var;
    {
        auto it = var.Begin();

        decltype(it) it2;
        it2 = var.Begin();
    }
    {
        auto it = cvar.Begin();

        decltype(it) it2;
        it2 = cvar.Begin();
    }
}

BOOST_AUTO_TEST_CASE_TEMPLATE( Iterators3D, T, s3d_test_types )
{
    T var(5,5,5);
    T const& cvar = var;
    {
        auto it = var.Begin();

        decltype(it) it2;
        it2 = var.Begin();
    }
    {
        auto it = cvar.Begin();

        decltype(it) it2;
        it2 = cvar.Begin();
    }
}


BOOST_AUTO_TEST_SUITE_END()

