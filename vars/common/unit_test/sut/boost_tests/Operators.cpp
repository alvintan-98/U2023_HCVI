BOOST_AUTO_TEST_SUITE(OperatorsTest)

BOOST_AUTO_TEST_CASE_TEMPLATE( Scalar, T, sm_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(0);

    type val = 0;
    
    val += 10; var += 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SScalar, T, s_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5);

    type val = var;

    BOOST_REQUIRE_EQUAL((type)5,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( MScalar, T, m_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(0);
    ClearScalarValue(var);

    type val = 0;

    val += 10; var += 10; BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

typedef boost::mpl::filter_view<sm_test_types,boost::mpl::not_< IsFloatingPoint<boost::mpl::_> > > sm_test_types_nf;

BOOST_AUTO_TEST_CASE_TEMPLATE( ScalarNotFloating, T, sm_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(15);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

typedef boost::mpl::filter_view<m_test_types,boost::mpl::not_< IsFloatingPoint<boost::mpl::_> > > m_test_types_nf;

BOOST_AUTO_TEST_CASE_TEMPLATE( MScalarNotFloating, T, m_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(15);
    ClearScalarValue(var);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL_PERSITE(val,var,.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM1D, T, sm1d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,0);

    type val = 0;

    val += 10; var += 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM1DNotScalar, T, sm1d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,0);
    ClearScalarValue(var);

    type val = 0;

    val += 10; var += 10; BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL(var,val);
}

typedef boost::mpl::filter_view<sm1d_test_types,boost::mpl::not_< IsFloatingPoint<boost::mpl::_> > > sm1d_test_types_nf;

BOOST_AUTO_TEST_CASE_TEMPLATE( SM1DNotFloating, T, sm1d_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,15);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM1DNotFloatingNotScalar, T, sm1d_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,15);
    ClearScalarValue(var);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM2D, T, sm2d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,0);

    type val = 0;

    val += 10; var += 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM2DNotScalar, T, sm2d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,0);
    ClearScalarValue(var);

    type val = 0;

    val += 10; var += 10; BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL(var,val);
}

typedef boost::mpl::filter_view<sm2d_test_types,boost::mpl::not_< IsFloatingPoint<boost::mpl::_> > > sm2d_test_types_nf;

BOOST_AUTO_TEST_CASE_TEMPLATE( SM2DNotFloating, T, sm2d_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,15);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM2DNotFloatingNotScalar, T, sm2d_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,15);
    ClearScalarValue(var);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM3D, T, sm3d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,3,0);

    type val = 0;

    val += 10; var += 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM3DNotScalar, T, sm3d_test_types )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,3,0);
    ClearScalarValue(var);

    type val = 0;

    val += 10; var += 10; BOOST_REQUIRE_EQUAL(var,val);
    val -= 4;  var -= 4;  BOOST_REQUIRE_EQUAL(var,val);
    val /= 3;  var /= 3;  BOOST_REQUIRE_EQUAL(var,val);
    val *= 6;  var *= 6;  BOOST_REQUIRE_EQUAL(var,val);
}

typedef boost::mpl::filter_view<sm3d_test_types,boost::mpl::not_< IsFloatingPoint<boost::mpl::_> > > sm3d_test_types_nf;

BOOST_AUTO_TEST_CASE_TEMPLATE( SM3DNotFloating, T, sm3d_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,3,15);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL(val,var.GetScalarValue()); BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_CASE_TEMPLATE( SM3DNotFloatingNotScalar, T, sm3d_test_types_nf )
{
    typedef typename traits::primitive<traits::type<T>::value>::type type;
    T var(5,4,3,15);
    ClearScalarValue(var);

    type val = 15;

    val %= 10; var %= 10; BOOST_REQUIRE_EQUAL(var,val);
    val <<= 2; var <<= 2; BOOST_REQUIRE_EQUAL(var,val);
    val >>= 2; var >>= 2; BOOST_REQUIRE_EQUAL(var,val);
    val |= 3; var |= 3;   BOOST_REQUIRE_EQUAL(var,val);
    val &= 2; var &= 2;   BOOST_REQUIRE_EQUAL(var,val);
    val ^= 5; var ^= 5;   BOOST_REQUIRE_EQUAL(var,val);
}

BOOST_AUTO_TEST_SUITE_END()



