BOOST_AUTO_TEST_SUITE(AssignmentTest)

IntM globalM(0);
IntM1D globalM1D(2,0);
IntM2D globalM2D(2,2,0);
IntML globalML(2,0);

BOOST_AUTO_TEST_CASE_TEMPLATE( Scalar, T, sm_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    typedef typename ref_type<T>::type ref_type;
    T var(42),var2(43),var3(41),var4(42),var5(42);
    ref_type ref = var;

    var = 24;
    BOOST_REQUIRE_EQUAL((type)24,var.GetScalarValue());
    BOOST_REQUIRE_EQUAL(var,(type)24);

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
    BOOST_REQUIRE_EQUAL(var2.GetScalarValue(),var.GetScalarValue());
    BOOST_REQUIRE_EQUAL((type)43,var.GetScalarValue());

    ClearScalarValue(var2);
    
    var = 5;
    BOOST_REQUIRE_EQUAL((type)5,var.GetScalarValue());

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( All1D, T, all1d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    typedef typename ref_type<T>::type ref_type;
    T var(5,42), var2(5,43), var3(5,41), var4(5,42), var5(5,42);
    ref_type ref = var;

    var = 24;
    BOOST_REQUIRE_EQUAL((type)24,var.GetScalarValue());
    BOOST_REQUIRE_EQUAL(var,(type)24);

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
    BOOST_REQUIRE_EQUAL(var2.GetScalarValue(),var.GetScalarValue());
    BOOST_REQUIRE_EQUAL((type)43,var.GetScalarValue());

    ClearScalarValue(var2);
    
    var = 5;
    BOOST_REQUIRE_EQUAL((type)5,var.GetScalarValue());

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM2D, T, sm2d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    typedef typename ref_type<T>::type ref_type;
    T var(5,4,42), var2(5,4,43), var3(5,4,41), var4(5,4,42), var5(5,4,42);
    ref_type ref = var;

    var = 24;
    BOOST_REQUIRE_EQUAL((type)24,var.GetScalarValue());
    BOOST_REQUIRE_EQUAL(var,(type)24);

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
    BOOST_REQUIRE_EQUAL(var2.GetScalarValue(),var.GetScalarValue());
    BOOST_REQUIRE_EQUAL((type)43,var.GetScalarValue());

    ClearScalarValue(var2);
    
    var = 5;
    BOOST_REQUIRE_EQUAL((type)5,var.GetScalarValue());

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM3D, T, sm3d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    typedef typename ref_type<T>::type ref_type;
    T var(5,4,3,42), var2(5,4,3,43), var3(5,4,3,41), var4(5,4,3,42), var5(5,4,3,42);
    ref_type ref = var;

    var = 24;
    BOOST_REQUIRE_EQUAL((type)24,var.GetScalarValue());
    BOOST_REQUIRE_EQUAL(var,(type)24);

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
    BOOST_REQUIRE_EQUAL(var2.GetScalarValue(),var.GetScalarValue());
    BOOST_REQUIRE_EQUAL((type)43,var.GetScalarValue());

    ClearScalarValue(var2);
    
    var = 5;
    BOOST_REQUIRE_EQUAL((type)5,var.GetScalarValue());

    var = var2;
    BOOST_REQUIRE_EQUAL(var,var2);
}

BOOST_AUTO_TEST_CASE( SPR136026 )
{
    FloatM1D m1d(5,10);
    FloatS s(42);

    m1d += s;
    BOOST_REQUIRE_EQUAL(m1d, 52);

    ClearScalarValue(m1d);
    m1d -= s;

    BOOST_REQUIRE_EQUAL(m1d, 10);
}

BOOST_AUTO_TEST_CASE( SPR155999 )
{
    BoolM1D m1d (1,false);
    BoolM m = true;
    m1d = m;

    BOOST_REQUIRE_EQUAL(m1d, true);
}

BOOST_AUTO_TEST_SUITE_END()
