#include <type_traits>

BOOST_AUTO_TEST_SUITE(SliceTest)

typedef boost::mpl::joint_view<sm1d_test_types,boost::mpl::joint_view<sm2d_test_types,sm3d_test_types> > slice_test_types;

BOOST_AUTO_TEST_CASE_TEMPLATE( Slices, T, slice_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(GenerateData<T>::val(5,4,3)); var = (type)0;

    SetValue<T> setVal(var);

    for(int it = 0; it < 5; ++it)
        setVal(it,(type)it);

    T var2 = var;

    var.Slice(0,3) = var.Slice(1,4);

    for(int it = 0; it < 4; ++it)
        BOOST_REQUIRE_EQUAL(var[it],(type)(it+1));
    BOOST_REQUIRE_EQUAL(var[4],(type)4);

    var2.Slice(1,4) = var2.Slice(0,3);

    for(int it = 1; it < 5; ++it)
        BOOST_REQUIRE_EQUAL(var2[it],(type)(it-1));
    BOOST_REQUIRE_EQUAL(var2[0],(type)0);

    T var3(GenerateData<T>::val(11,2,2)); var = (type)0;

    var3.Slice(1,9) = (type)5;
    var3.Slice(1,9).Slice(1,7) = (type)4;
    var3.Slice(1,9).Slice(1,7).Slice(1,5) = (type)3;
    var3.Slice(1,9).Slice(1,7).Slice(1,5).Slice(1,3) = (type)2;
    var3.Slice(1,9).Slice(1,7).Slice(1,5).Slice(1,3).Slice(1,1) = (type)1;
    for(int it = 0; it < 5; ++it)
    {
        BOOST_REQUIRE_EQUAL(var3[it+1],(type)(5 - it));
        BOOST_REQUIRE_EQUAL(var3[it+5],(type)(it+1));
    }
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SliceRef, T, slice_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    typedef typename ref_type<T>::type ref_type;
    const UTL::SV_CONFIG cfg = traits::config<T>::value;

    {
        type val = 42;
        T var(GenerateData<T>::val());
        var = val;
        ref_type ref = var;
    
        BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());
        BOOST_REQUIRE_EQUAL(val,var.GetScalarValue());
    
        val = 24; ref = 24;
    
        BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());
        BOOST_REQUIRE_EQUAL(val,var.GetScalarValue());
    }

    {
        type val = 42;
        T var(GenerateData<T>::val(4,4,4)); var = val;
    
        BOOST_REQUIRE_EQUAL(UTL::SV_SCALAR_S,var.GetDataConfig());
        BOOST_REQUIRE_EQUAL(val,var.GetScalarValue());

        ref_type ref = var.Slice(0,1);

        const T & cvar = var;
        const ref_type & cref = ref;
    
        // After a slice, there is no way to verify that the variable will
        // still be scalar value - especially with a recursive slice
        // So the code clears the flag
        BOOST_REQUIRE_EQUAL(cfg,var.GetDataConfig());
    
        val = 24; ref = 24;
        BOOST_REQUIRE_EQUAL(cfg,var.GetDataConfig());

        for(int it = 0; it < 2; ++it)
        {
            BOOST_REQUIRE_EQUAL(cref[it],val);
            BOOST_REQUIRE_EQUAL(cvar[it],val);
        }
        for(int it = 2; it < 4; ++it)
            BOOST_REQUIRE_EQUAL(cvar[it],(type)42);
    }
}

BOOST_AUTO_TEST_CASE(SPR190259_SlicePointers)
{
    IntS1D s1d(10, 1);
    for(size_t it = 0; it < 10; ++it)
    {
        s1d[it] = it;
    }
    const int * start, * end;
    s1d.GetPointers(start, end);

    const int * sliceStart, * sliceEnd;
    s1d.Slice(2,7).GetPointers(sliceStart, sliceEnd);

    BOOST_REQUIRE(sliceStart == start + 2);
    BOOST_REQUIRE(sliceEnd == end - 2);

    auto * it = sliceStart;
    for(int v = 2; it != sliceEnd; ++it, ++v)
    {
        BOOST_TEST(*it == v);
    }
}

BOOST_AUTO_TEST_SUITE_END()

