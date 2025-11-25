template<class T, class P>
#include <iostream>
void MStestScalar()
{
    T value_x; value_x[SITE_1] = 10;
    P value_y; value_y = 2;
    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);

    P value_z1 = value_x[SITE_1] * value_y;
    BOOST_CHECK(value_z1.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z1 == 20);

    P value_z2 = value_x[SITE_1] / value_y;
    BOOST_CHECK(value_z2.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z2 == 5);

    P value_z3 = value_x[SITE_1] + value_y;
    BOOST_CHECK(value_z3.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z3 == 12);

    P value_z4 = value_x[SITE_1] - value_y;
    BOOST_CHECK(value_z4.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z4 == 8);

    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);
}

template<class T, class P>
void SMtestScalar()
{
    T value_x; value_x = 10;
    P value_y; value_y[SITE_1] = 2;
    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

    P value_z1 = value_x * value_y[SITE_1];
    BOOST_CHECK(value_z1.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z1 == 20);

    P value_z2 = value_x / value_y[SITE_1];
    BOOST_CHECK(value_z2.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z2 == 5);

    P value_z3 = value_x + value_y[SITE_1];
    BOOST_CHECK(value_z3.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z3 == 12);

    P value_z4 = value_x - value_y[SITE_1];
    BOOST_CHECK(value_z4.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z4 == 8);

    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

}

template<class T, class P>
void voidTest()
{
    T value_numL; value_numL = 10;
    P value_void; value_void = UTL_VOID;
    T value_z = 0;
    P value_numR; value_numR = 10;

    value_z = UTL_VOID;
    value_z = value_z + value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z = value_z * value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z = value_z - value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z = value_z / value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    BOOST_CHECK((value_numL/value_void) == UTL_VOID);
    value_z = value_numL/value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z1 = value_numL/value_void;
    BOOST_CHECK(value_z1 == UTL_VOID);

    BOOST_CHECK((value_numR*value_void) == UTL_VOID);
    value_z = value_numL*value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z2 = value_numL*value_void;
    BOOST_CHECK(value_z2 == UTL_VOID);

    BOOST_CHECK((value_numL-value_void) == UTL_VOID);
    value_z = value_numL-value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z3 = value_numL-value_void;
    BOOST_CHECK(value_z3 == UTL_VOID);

    BOOST_CHECK((value_numL+value_void) == UTL_VOID);
    value_z = value_numL+value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z4 = value_numL+value_void;
    BOOST_CHECK(value_z4 == UTL_VOID);

    value_z = 0;
    value_z += value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z += value_numR;
    BOOST_CHECK(value_z == UTL_VOID); 

    value_z = 0;
    value_z *= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z *= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = 0;
    value_z -= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z -= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = 0;
    value_z /= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z /= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
}

template<class T, class P>
void voidTestBasic()
{
    T value_numL; value_numL = 10;
    T value_z = 0;
    P value_numR; value_numR = 10;

    value_z = UTL_VOID;
    value_z = value_z + value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z = value_z * value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z = value_z - value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z = value_z / value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z += value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z *= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z -= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z /= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
}


template<class T, class P>
void voidModBitTest()
{
    T value_numL; value_numL = 10;
    P value_void; value_void = UTL_VOID;
    T value_z = 0;
    P value_numR; value_numR = 10;

    value_z = UTL_VOID;
    value_z = value_z % value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z << value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z >> value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z & value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z | value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z ^ value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    BOOST_CHECK((value_numL % value_void) == UTL_VOID);
    value_z = value_numL % value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z1 = value_numL % value_void;
    BOOST_CHECK(value_z1 == UTL_VOID);

    BOOST_CHECK((value_numL >> value_void) == UTL_VOID);
    value_z = value_numL >> value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z2 = value_numL >>value_void;
    BOOST_CHECK(value_z2 == UTL_VOID);

    BOOST_CHECK((value_numL << value_void) == UTL_VOID);
    value_z = value_numL << value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z3 = value_numL << value_void;
    BOOST_CHECK(value_z3 == UTL_VOID);

    BOOST_CHECK((value_numL & value_void) == UTL_VOID);
    value_z = value_numL & value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z4 = value_numL & value_void;
    BOOST_CHECK(value_z4 == UTL_VOID);

    BOOST_CHECK((value_numL | value_void) == UTL_VOID);
    value_z = value_numL | value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z5 = value_numL | value_void;
    BOOST_CHECK(value_z5 == UTL_VOID);

    BOOST_CHECK((value_numL ^ value_void) == UTL_VOID);
    value_z = value_numL ^ value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    T value_z6 = value_numL ^ value_void;
    BOOST_CHECK(value_z6 == UTL_VOID);


    value_z = 0;
    value_z %= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z %= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = 0;
    value_z <<= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z <<= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = 0;
    value_z >>= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z >>= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    voidTest<T,P>();

    value_z = 0;
    value_z &= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z &= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = 0;
    value_z |= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z |= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = 0;
    value_z ^= value_void;
    BOOST_CHECK(value_z == UTL_VOID);
    value_z = UTL_VOID;
    value_z ^= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    voidTest<T,P>();
}

template<class T, class P>
void voidModBitTestBasic()
{
    T value_numL; value_numL = 10;
    T value_z = 0;
    P value_numR; value_numR = 10;

    value_z = UTL_VOID;
    value_z = value_z % value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z << value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z >> value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z & value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z = value_z | value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z %= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z <<= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z >>= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z &= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    value_z = UTL_VOID;
    value_z |= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);
    
    value_z = UTL_VOID;
    value_z ^= value_numR;
    BOOST_CHECK(value_z == UTL_VOID);

    voidTestBasic<T,P>();
}

template<class T, class P>
void SStestScalar()
{
    T value_x; value_x = 10;
    P value_y; value_y = 2;
    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);

    P value_z1 = value_x * value_y;
    BOOST_CHECK(value_z1.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z1 == 20);

    P value_z2 = value_x / value_y;
    BOOST_CHECK(value_z2.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z2 == 5);

    P value_z3 = value_x + value_y;
    BOOST_CHECK(value_z3.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z3 == 12);

    P value_z4 = value_x - value_y;
    BOOST_CHECK(value_z4.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z4 == 8);

    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);

}

template<class T, class P>
void MMtestScalar()
{
    T value_x; value_x[SITE_1] = 10;
    P value_y; value_y[SITE_1] = 2;
    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

    P value_z1 = value_x[SITE_1] * value_y[SITE_1];
    BOOST_CHECK(value_z1.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z1 == 20);

    P value_z2 = value_x[SITE_1] / value_y[SITE_1];
    BOOST_CHECK(value_z2.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z2 == 5);

    P value_z3 = value_x[SITE_1] + value_y[SITE_1];
    BOOST_CHECK(value_z3.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z3 == 12);

    P value_z4 = value_x[SITE_1] - value_y[SITE_1];
    BOOST_CHECK(value_z4.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z4 == 8);

    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

}


template<class T, class P>
void MStestScalarMod()
{
    T value_x; value_x[SITE_1] = 10;
    P value_y; value_y = 2;
    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);

    P value_z; value_z = value_x[SITE_1] % value_y;
    BOOST_CHECK(value_z.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z == 0);

    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);

    MStestScalar<T,P>();
}

template<class T, class P>
void SMtestScalarMod()
{
    T value_x; value_x = 10;
    P value_y; value_y[SITE_1]  = 2;
    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

    P value_z; value_z = value_x % value_y[SITE_1] ;
    BOOST_CHECK(value_z.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z == 0);

    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

    SMtestScalar<T,P>();
}

template<class T, class P>
void SStestScalarMod()
{
    T value_x; value_x = 10;
    P value_y; value_y = 2;
    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);

    P value_z; value_z = value_x % value_y;
    BOOST_CHECK(value_z.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z == 0);

    BOOST_CHECK(value_y.GetDataConfig() == SV_SCALAR_S);

    SStestScalar<T,P>();
}

template<class T, class P>
void MMtestScalarMod()
{
    T value_x; value_x[SITE_1] = 10;
    P value_y; value_y[SITE_1] = 2;
    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

    P value_z; value_z = value_x[SITE_1] % value_y[SITE_1];
    BOOST_CHECK(value_z.GetDataConfig() == SV_SCALAR_S);
    BOOST_CHECK(value_z == 0);

    BOOST_CHECK(value_y.GetDataConfig() != SV_SCALAR_S);

    MMtestScalar<T,P>();
}

BOOST_AUTO_TEST_SUITE(ScalarOpTest)
BOOST_AUTO_TEST_CASE( Test1 )
{
//MS
    MStestScalar<FloatM,FloatM>();
    MStestScalar<FloatM,FloatS>();    

    MStestScalar<FloatM,UnsignedM>();
    MStestScalar<FloatM,UnsignedS>();

    MStestScalar<FloatM,IntM>();
    MStestScalar<FloatM,IntS>();

    MStestScalar<IntM,FloatM>();
    MStestScalar<IntM,FloatM>();

    MStestScalarMod<IntM,UnsignedM>();
    MStestScalar<IntM,UnsignedS>();

    MStestScalarMod<IntM,IntM>();
    MStestScalar<IntM,IntS>();

    MStestScalar<UnsignedM,FloatM>();
    MStestScalar<UnsignedM,FloatS>();

    MStestScalarMod<UnsignedM,UnsignedM>();
    MStestScalar<UnsignedM,UnsignedS>();


    MStestScalarMod<UnsignedM,IntM>();
    MStestScalar<UnsignedM,IntS>();

//SM
    SMtestScalar<FloatM,FloatM>();
    SMtestScalar<FloatS,FloatM>();    

    //SMtestScalar<FloatM,UnsignedM>();
    //SMtestScalar<FloatS,UnsignedM>();

    //SMtestScalar<FloatM,IntM>();
    //SMtestScalar<FloatS,IntM>();

    SMtestScalar<IntM,FloatM>();
    SMtestScalar<IntS,FloatM>();

    SMtestScalarMod<IntM,UnsignedM>();
    //SMtestScalarMod<IntS,UnsignedM>();

    SMtestScalarMod<IntM,IntM>();
    SMtestScalarMod<IntS,IntM>();

    SMtestScalar<UnsignedM,FloatM>();
    SMtestScalar<UnsignedS,FloatM>();

    SMtestScalarMod<UnsignedM,UnsignedM>();
    SMtestScalarMod<UnsignedS,UnsignedM>();

    SMtestScalarMod<UnsignedM,IntM>();
    SMtestScalarMod<UnsignedS,IntM>();

//SS
    SStestScalar<FloatS,FloatM>();
    SStestScalar<FloatM,FloatM>();
    SStestScalar<FloatS,FloatS>();

    SStestScalar<FloatS,UnsignedM>();
    SStestScalar<FloatM,UnsignedM>();
    SStestScalar<FloatS,UnsignedS>();

    SStestScalar<FloatS,IntM>();
    MStestScalar<FloatM,IntM>();
    SStestScalar<FloatS,IntS>();

    SStestScalar<IntS,FloatM>();
    SStestScalar<IntM,FloatM>();
    SStestScalar<IntS,FloatS>();

    SStestScalarMod<IntS,UnsignedM>();
    SStestScalarMod<IntM,UnsignedM>();
    SStestScalarMod<IntS,UnsignedS>();

    SStestScalarMod<IntS,IntM>();
    SStestScalarMod<IntM,IntM>();
    SStestScalarMod<IntS,IntS>();

    SStestScalar<UnsignedS,FloatM>();
    SStestScalar<UnsignedM,FloatM>();
    SStestScalar<UnsignedS,FloatS>();

    SStestScalarMod<UnsignedS,UnsignedM>();
    SStestScalarMod<UnsignedM,UnsignedM>();
    SStestScalarMod<UnsignedS,UnsignedS>();

    SStestScalarMod<UnsignedS,IntM>();
    SStestScalarMod<UnsignedM,IntM>();
    SStestScalarMod<UnsignedS,IntS>();

    SStestScalarMod<int,IntM>();
    SStestScalarMod<unsigned,IntM>();
    SStestScalar<double,IntM>();

    SStestScalarMod<int,IntS>();
    SStestScalarMod<unsigned,IntS>();
    SStestScalar<double,IntS>();

    SStestScalarMod<int,UnsignedM>();
    SStestScalarMod<unsigned,UnsignedM>();
    SStestScalar<double,UnsignedM>();

    SStestScalarMod<int,UnsignedS>();
    SStestScalarMod<unsigned,UnsignedS>();
    SStestScalar<double,UnsignedS>();

    SStestScalar<int,FloatM>();
    SStestScalar<unsigned,FloatM>();
    SStestScalar<double,FloatM>();

    SStestScalar<int,FloatS>();
    SStestScalar<unsigned,FloatS>();
    SStestScalar<double,FloatS>(); 
//MM
    MMtestScalar<FloatM,FloatM>();

    //MMtestScalar<FloatM,UnsignedM>();

    //MMtestScalar<FloatM,IntM>();

    MMtestScalar<IntM,FloatM>();

    //MMtestScalarMod<IntM,UnsignedM>();

    MMtestScalarMod<IntM,IntM>();

    MMtestScalar<UnsignedM,FloatM>();

    MMtestScalarMod<UnsignedM,UnsignedM>();

    MMtestScalarMod<UnsignedM,IntM>();

//Void Test
    voidModBitTest<UnsignedM,UnsignedM>();
    voidModBitTest<UnsignedS,UnsignedS>();
    voidModBitTest<UnsignedM,UnsignedS>();

    voidModBitTest<IntM,IntM>();
    voidModBitTest<IntS,IntS>();
    voidModBitTest<IntM,IntS>();

    voidTest<FloatM,FloatM>();
    voidTest<FloatS,FloatS>();
    voidTest<FloatM,FloatS>();

    
    voidModBitTest<UnsignedS,IntS>();
    voidModBitTest<IntS,UnsignedS>();
    //voidTest<FloatS,IntS>(); ambiguous overload
    //voidTest<IntS,FloatS>(); ambiguous overload
    voidTest<FloatS,UnsignedS>();
    //voidTest<UnsignedS,FloatS>(); ambiguous overload

    voidModBitTest<UnsignedM,IntM>();
    voidModBitTest<IntM,UnsignedM>();
    voidTest<FloatM,IntM>();
    voidTest<FloatM,UnsignedM>();
    voidTest<UnsignedM,FloatM>();
    voidTest<IntM,FloatM>();
    //voidTest<UnsignedS,FloatS>(); error: ambiguous overload
    //voidTest<IntS,FloatS>(); error: ambiguous overload
    
    voidModBitTestBasic<IntS,int>();
    voidModBitTestBasic<IntM,int>();
    voidModBitTestBasic<UnsignedS,unsigned>();
    voidModBitTestBasic<UnsignedM,unsigned>();
    voidTestBasic<FloatS,double>();
    voidTestBasic<FloatM,double>();
}
BOOST_AUTO_TEST_SUITE_END()

