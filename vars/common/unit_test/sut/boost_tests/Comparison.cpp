BOOST_AUTO_TEST_SUITE(ComparisonTest)

BOOST_AUTO_TEST_CASE_TEMPLATE( All, T, all_test_types )
{
    T var(GenerateData<T>::val());
    T var2(GenerateData<T>::val());
    T var3(GenerateData<T>::val());
    T var4(GenerateData<T>::val());
    T var5(GenerateData<T>::val());

    var = 42;
    var2 = 43;
    var3 = 41;
    var4 = 42;
    var5 = 42;

    BOOST_REQUIRE(var == 42);
    BOOST_REQUIRE(var != 43);
    BOOST_REQUIRE(!(var == 43));
    BOOST_REQUIRE(!(var != 42));
    BOOST_REQUIRE(var >= 42);
    BOOST_REQUIRE(var <= 42);
    BOOST_REQUIRE(var < 43);
    BOOST_REQUIRE(var > 41);

    BOOST_REQUIRE(var == var);
    BOOST_REQUIRE(var == var4);
    BOOST_REQUIRE(var != var2);
    BOOST_REQUIRE(!(var == var2));
    BOOST_REQUIRE(!(var != var));
    BOOST_REQUIRE(!(var != var4));
    BOOST_REQUIRE(var >= var);
    BOOST_REQUIRE(var <= var);
    BOOST_REQUIRE(var < var2);
    BOOST_REQUIRE(var > var3);

    ClearScalarValue(var);

    BOOST_REQUIRE(var == 42);
    BOOST_REQUIRE(var != 43);
    BOOST_REQUIRE(!(var == 43));
    BOOST_REQUIRE(!(var != 42));
    BOOST_REQUIRE(var >= 42);
    BOOST_REQUIRE(var <= 42);
    BOOST_REQUIRE(var < 43);
    BOOST_REQUIRE(var > 41);

    BOOST_REQUIRE(var == var);
    BOOST_REQUIRE(var == var4);
    BOOST_REQUIRE(var != var2);
    BOOST_REQUIRE(!(var == var2));
    BOOST_REQUIRE(!(var != var));
    BOOST_REQUIRE(!(var != var4));
    BOOST_REQUIRE(var >= var);
    BOOST_REQUIRE(var >= var4);
    BOOST_REQUIRE(var <= var);
    BOOST_REQUIRE(var <= var4);
    BOOST_REQUIRE(var < var2);
    BOOST_REQUIRE(var > var3);

    ClearScalarValue(var2);
    ClearScalarValue(var3);
    ClearScalarValue(var4);

    BOOST_REQUIRE(var == var);
    BOOST_REQUIRE(var == var4);
    BOOST_REQUIRE(var != var2);
    BOOST_REQUIRE(!(var == var2));
    BOOST_REQUIRE(!(var != var));
    BOOST_REQUIRE(!(var != var4));
    BOOST_REQUIRE(var >= var);
    BOOST_REQUIRE(var >= var4);
    BOOST_REQUIRE(var <= var);
    BOOST_REQUIRE(var <= var4);
    BOOST_REQUIRE(var < var2);
    BOOST_REQUIRE(var > var3);

    BOOST_REQUIRE(var5 == var);
    BOOST_REQUIRE(var5 == var4);
    BOOST_REQUIRE(var5 != var2);
    BOOST_REQUIRE(!(var5 == var2));
    BOOST_REQUIRE(!(var5 != var));
    BOOST_REQUIRE(!(var5 != var4));
    BOOST_REQUIRE(var5 >= var);
    BOOST_REQUIRE(var5 >= var4);
    BOOST_REQUIRE(var5 <= var);
    BOOST_REQUIRE(var5 <= var4);
    BOOST_REQUIRE(var5 < var2);
    BOOST_REQUIRE(var5 > var3);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( Multisite, T, multisite_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var1(GenerateData<T>::val());
    T var2(GenerateData<T>::val());
    T var3(GenerateData<T>::val());
    T var4(GenerateData<T>::val());
    T var5(GenerateData<T>::val());
    for(UTL::SITE site : GetLoadedSites())
    {
        var1[site] = (type)site + 10;
        var2[site] = (type)site + 20;
        var3[site] = (type)site;
        var4[site] = (type)site + 10;
        var5[site] = (type)site + 10;
    }

    BOOST_REQUIRE(var1 == var1);
    BOOST_REQUIRE(var1 == var4);
    BOOST_REQUIRE(var1 != var2);
    BOOST_REQUIRE(!(var1 == var2));
    BOOST_REQUIRE(!(var1 != var1));
    BOOST_REQUIRE(!(var1 != var4));
    BOOST_REQUIRE(var1 >= var1);
    BOOST_REQUIRE(var1 <= var1);
    BOOST_REQUIRE(var1 < var2);
    BOOST_REQUIRE(var1 > var3);

    ClearScalarValue(var1);

    BOOST_REQUIRE(var1 == var1);
    BOOST_REQUIRE(var1 == var4);
    BOOST_REQUIRE(var1 != var2);
    BOOST_REQUIRE(!(var1 == var2));
    BOOST_REQUIRE(!(var1 != var1));
    BOOST_REQUIRE(!(var1 != var4));
    BOOST_REQUIRE(var1 >= var1);
    BOOST_REQUIRE(var1 >= var4);
    BOOST_REQUIRE(var1 <= var1);
    BOOST_REQUIRE(var1 <= var4);
    BOOST_REQUIRE(var1 < var2);
    BOOST_REQUIRE(var1 > var3);

    ClearScalarValue(var2);
    ClearScalarValue(var3);
    ClearScalarValue(var4);

    BOOST_REQUIRE(var1 == var1);
    BOOST_REQUIRE(var1 == var4);
    BOOST_REQUIRE(var1 != var2);
    BOOST_REQUIRE(!(var1 == var2));
    BOOST_REQUIRE(!(var1 != var1));
    BOOST_REQUIRE(!(var1 != var4));
    BOOST_REQUIRE(var1 >= var1);
    BOOST_REQUIRE(var1 >= var4);
    BOOST_REQUIRE(var1 <= var1);
    BOOST_REQUIRE(var1 <= var4);
    BOOST_REQUIRE(var1 < var2);
    BOOST_REQUIRE(var1 > var3);

    BOOST_REQUIRE(var5 == var1);
    BOOST_REQUIRE(var5 == var4);
    BOOST_REQUIRE(var5 != var2);
    BOOST_REQUIRE(!(var5 == var2));
    BOOST_REQUIRE(!(var5 != var1));
    BOOST_REQUIRE(!(var5 != var4));
    BOOST_REQUIRE(var5 >= var1);
    BOOST_REQUIRE(var5 >= var4);
    BOOST_REQUIRE(var5 <= var1);
    BOOST_REQUIRE(var5 <= var4);
    BOOST_REQUIRE(var5 < var2);
    BOOST_REQUIRE(var5 > var3);
}


typedef boost::mpl::joint_view<boost::mpl::joint_view<sm1d_test_types,sm2d_test_types>,m_test_types> all1d2dandm_test_types;
BOOST_AUTO_TEST_CASE_TEMPLATE( AllButSSL, T, all1d2dandm_test_types )
{
    T var1(GenerateData<T>::val());
    T var2(GenerateData<T>::val());
    T var3(GenerateData<T>::val());
    T var4(GenerateData<T>::val());
    T var5(GenerateData<T>::val());

    var1 = 42;
    var2 = 43;
    var3 = 41;
    var4 = 42;
    var5 = 42;
    /*
    std::cout << var1.Equal(42) << std::endl;
    std::cout << var1.NotEqual(42) << std::endl;
    std::cout << var1.Greater(42) << std::endl;
    std::cout << var1.GreaterOrEqual(42) << std::endl;
    std::cout << var1.Less(42) << std::endl;
    std::cout << var1.LessOrEqual(42) << std::endl;*/
}

BOOST_AUTO_TEST_CASE( Test )
{
    IntS s(1);
    IntM m(2);
    IntS1D s1d(1,3);
    IntM1D m1d(1,4);
    IntS2D s2d(1,1,5);
    IntM2D m2d(1,1,6);

    m2d.Equal(m2d);
    m2d.Equal(s2d);
    m2d.Equal(m);
    m2d.Equal(1);

    s2d.Equal(s2d);
    s2d.Equal(1);
}

BOOST_AUTO_TEST_SUITE_END()


