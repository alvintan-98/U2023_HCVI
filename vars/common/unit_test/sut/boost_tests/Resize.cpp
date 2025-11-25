BOOST_AUTO_TEST_SUITE(ResizeTest)

BOOST_AUTO_TEST_CASE_TEMPLATE( All1D, T, all1d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    const UTL::SV_CONFIG cfg = traits::config<T>::value;
    type val = (type)0;
    T var(1,val);

    BOOST_REQUIRE_EQUAL(var.GetSize(0),1);
    BOOST_REQUIRE_EQUAL(var.GetSize(1),1);
    BOOST_REQUIRE_EQUAL(var.GetSize(2),0);
    BOOST_REQUIRE_EQUAL(var.GetSize(3),0);

    var.Resize(2,val);

    BOOST_REQUIRE_EQUAL(var.GetSize(0),2);
    BOOST_REQUIRE_EQUAL(var.GetSize(1),2);
    BOOST_REQUIRE_EQUAL(var.GetSize(2),0);
    BOOST_REQUIRE_EQUAL(var.GetSize(3),0);

    BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());
    BOOST_REQUIRE_EQUAL(val,var.GetScalarValue());

    var.Resize(3,val + 1, UTL::SV_CONTENT_KEEP);

    BOOST_REQUIRE_EQUAL(var.GetSize(0),3);
    BOOST_REQUIRE_EQUAL(var.GetSize(1),3);
    BOOST_REQUIRE_EQUAL(var.GetSize(2),0);
    BOOST_REQUIRE_EQUAL(var.GetSize(3),0);

    BOOST_REQUIRE_EQUAL(cfg,var.GetDataConfig());

    //BOOST_REQUIRE_THROW(var.GetScalarValue(),SVException);

    var.Resize(5,val + 6, UTL::SV_CONTENT_LOSE);

    BOOST_REQUIRE_EQUAL(var.GetSize(0),5);
    BOOST_REQUIRE_EQUAL(var.GetSize(1),5);
    BOOST_REQUIRE_EQUAL(var.GetSize(2),0);
    BOOST_REQUIRE_EQUAL(var.GetSize(3),0);

    BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());
}

BOOST_AUTO_TEST_CASE_TEMPLATE( All2D, T, all2d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    const UTL::SV_CONFIG cfg = traits::config<T>::value;
    type val = (type)0;
    T var(1,2,val);

    BOOST_REQUIRE_EQUAL(2,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(1,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(3));

    var.Resize(2,3,val);

    BOOST_REQUIRE_EQUAL(6,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(3));

    BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());
    BOOST_REQUIRE_EQUAL(val,var.GetScalarValue());

    var.Resize(3,4,val + 1, UTL::SV_CONTENT_KEEP);

    BOOST_REQUIRE_EQUAL(12,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(4,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(3));

    BOOST_REQUIRE_EQUAL(cfg,var.GetDataConfig());

    //BOOST_REQUIRE_THROW(var.GetScalarValue(),SVException);

    var.Resize(5,3,val + 6, UTL::SV_CONTENT_LOSE);

    BOOST_REQUIRE_EQUAL(15,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(3));

    BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());

    var.ResizeDimension(1, 5);
    var.ResizeDimension(2, 3);
    BOOST_REQUIRE_EQUAL(15,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(0,var.GetSize(3));
}

BOOST_AUTO_TEST_CASE_TEMPLATE( All3D, T, all3d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    const UTL::SV_CONFIG cfg = traits::config<T>::value;
    type val = (type)0;
    T var(1,2,3,val);

    BOOST_REQUIRE_EQUAL(6,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(1,var.GetSize(3));

    var.Resize(2,3,4,val);

    BOOST_REQUIRE_EQUAL(24,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(4,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(3));

    BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());
    BOOST_REQUIRE_EQUAL(val,var.GetScalarValue());

    var.Resize(3,4,5,val + 1, UTL::SV_CONTENT_KEEP);

    BOOST_REQUIRE_EQUAL(60,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(4,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(3));

    BOOST_REQUIRE_EQUAL(cfg,var.GetDataConfig());

    //BOOST_REQUIRE_THROW(var.GetScalarValue(),SVException);

    var.Resize(5,3,2,val + 6, UTL::SV_CONTENT_LOSE);

    BOOST_REQUIRE_EQUAL(30,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(3));

    BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());

    var.ResizeDimension(1, 5);
    var.ResizeDimension(2, 3);
    var.ResizeDimension(3, 2);
    BOOST_REQUIRE_EQUAL(30,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(5,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(3));
}

BOOST_AUTO_TEST_CASE_TEMPLATE( All3DVals, T, all3d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    
    type val = (type)0;
    T var(1,2,3,val);

    BOOST_REQUIRE_EQUAL(6,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(1,var.GetSize(3));

    var.Resize(2,3,4,val);
    for(int it = 0; it < var.GetSize(3); ++it)
    {
        for(int jt = 0; jt < var.GetSize(2); ++jt)
        {
            for(int kt = 0; kt < var.GetSize(1); ++kt)
            {
                BOOST_REQUIRE_EQUAL(val,var[it][jt][kt]);
            }
        }
    }

    BOOST_REQUIRE_EQUAL(24,var.GetSize(0));
    BOOST_REQUIRE_EQUAL(4,var.GetSize(1));
    BOOST_REQUIRE_EQUAL(3,var.GetSize(2));
    BOOST_REQUIRE_EQUAL(2,var.GetSize(3));

    var.Resize(3,4,5,val + 1, UTL::SV_CONTENT_KEEP);
    for(int it = 0; it < var.GetSize(3); ++it)
    {
        for(int jt = 0; jt < var.GetSize(2); ++jt)
        {
            for(int kt = 0; kt < var.GetSize(1); ++kt)
            {
                if(it < 2 && jt < 3 && kt < 4)
                    BOOST_REQUIRE_EQUAL(val,var[it][jt][kt]);
                else
                    BOOST_REQUIRE_EQUAL(val+1,var[it][jt][kt]);
            }
        }
    }
}

BOOST_AUTO_TEST_SUITE_END()

