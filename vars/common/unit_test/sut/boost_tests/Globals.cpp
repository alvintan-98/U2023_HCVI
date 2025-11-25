BOOST_AUTO_TEST_SUITE(GlobalsTest)

BOOST_AUTO_TEST_CASE_TEMPLATE( Globals, T, all_test_types )
{
    const UTL::SV_TYPE TYPE = traits::type<T>::value;
    const UTL::SV_CONFIG CFG = traits::config<T>::value;
    typedef typename traits::primitive<TYPE>::type type;
    typedef typename traits::global<TYPE,CFG>::type global_type;
    typedef typename traits::global<TYPE,CFG>::arrayof_type global_arr_type;
    typedef typename traits::sv<TYPE,CFG>::arrayof_type arrayof_type;

    std::string name = GetTypeName<T>();
    boost::erase_first(name,"UTL::");
    
    static global_type g1((name + "1").c_str());
    static global_type g2((name + "2").c_str(), GenerateData<T>::val(2,2,2) = (type)20);
    static global_type g3((name + "3").c_str(), g2);

    BOOST_REQUIRE(g1.Value().Valid());
    BOOST_REQUIRE(g2.Value().Valid());
    BOOST_REQUIRE(g3.Value().Valid());

    BOOST_REQUIRE_EQUAL(g1.Value(), GenerateData<T>::val(0,0,0));
    BOOST_REQUIRE_EQUAL((T&)g2, (type)20);
    BOOST_REQUIRE_EQUAL(g3.Value(), (type)20);

    g1 = g3;
    BOOST_REQUIRE_EQUAL(g1.Value(), (type)20);

    g1.Value() = (type)30;
    BOOST_REQUIRE_EQUAL(g1.Value(), (type)30);
    BOOST_REQUIRE_EQUAL(g3.Value(), (type)20);

    // Arrayof

    static global_arr_type ag1((name + "1A").c_str());
    static global_arr_type ag2((name + "2A").c_str(), arrayof_type(2, GenerateData<T>::val(2,2,2) = (type)20));
    static global_arr_type ag3((name + "3A").c_str(),ag2);

    BOOST_REQUIRE(ag1.Value().Valid());
    BOOST_REQUIRE(ag2.Value().Valid());
    BOOST_REQUIRE(ag3.Value().Valid());

    BOOST_REQUIRE_EQUAL(ag1.Value().GetSize(),0);
    BOOST_REQUIRE_EQUAL(((arrayof_type&)ag2)[0], (type)20);
    BOOST_REQUIRE_EQUAL(ag3.Value()[0], (type)20);

    ag1 = ag3;
    BOOST_REQUIRE_EQUAL(ag1.Value()[0], (type)20);

    ag1.Value()[0] = 30;
    BOOST_REQUIRE_EQUAL(ag1.Value()[0], (type)30);
    BOOST_REQUIRE_EQUAL(ag3.Value()[0], (type)20);
}

BOOST_AUTO_TEST_SUITE_END()

