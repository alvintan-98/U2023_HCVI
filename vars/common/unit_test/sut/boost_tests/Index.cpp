BOOST_AUTO_TEST_SUITE(IndexTest)

BOOST_AUTO_TEST_CASE_TEMPLATE( SingleSite1D, T, singlesite1d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,0);

    for(int it = 0; it < 5; ++it)
        var[it] = (type)it;

    for(int it = 0; it < 5; ++it)
        BOOST_REQUIRE_EQUAL((type)it,var[it]);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( S2D, T, s2d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(3,4,0);

    for(int it = 0; it < 3; ++it)
        for(int jt = 0; jt < 4; ++jt)
            var[it][jt] = (type)(it*4 + jt);

    for(int it = 0; it < 3; ++it)
        for(int jt = 0; jt < 4; ++jt)
            BOOST_REQUIRE_EQUAL((type)(it*4 + jt),var[it][jt]);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( S3D, T, s3d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(3,4,5,0);

    for(int it = 0; it < 3; ++it)
        for(int jt = 0; jt < 4; ++jt)
            for(int kt = 0; kt < 5; ++kt)
                var[it][jt][kt] = (type)(it*4 + jt*5 + kt);

    for(int it = 0; it < 3; ++it)
        for(int jt = 0; jt < 4; ++jt)
            for(int kt = 0; kt < 5; ++kt)
                BOOST_REQUIRE_EQUAL((type)(it*4 + jt*5 + kt),var[it][jt][kt]);
}

BOOST_AUTO_TEST_SUITE_END()
