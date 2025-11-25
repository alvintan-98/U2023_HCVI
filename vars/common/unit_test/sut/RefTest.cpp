// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <Unison.h>		// global definitions 

#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>

#include <templates/Traits.h>
#include <boost/utility/enable_if.hpp>
// ***************************************************************************** 

template<class T> std::string GetTypeName()
{
    std::string name = __PRETTY_FUNCTION__;
    size_t pos = name.find('=');
    return name.substr(pos+2,name.length() - (pos+3));
}

// For debugging purposes:
#define PFN()
//#define PFN() std::cout << __PRETTY_FUNCTION__ << std::endl;

enum RegEnum
{
    RE_OFF,
    RE_LOW,
    RE_MEDIUM,
    RE_REGULAR,
    RE_HIGH,
    RE_KABOOM
};

// Template to support RegEnum Enum external types
template<SV_CONFIG CFG,SV_TYPE TYPE>
struct ext_type
{
    typedef typename sv_traits::template types<TYPE,CFG>::external_type EXT;
};
template<> struct ext_type<SV_SCALAR_S,SV_ENUM>
{
    typedef EnumS<RegEnum> EXT;
};
template<> struct ext_type<SV_SCALAR_M,SV_ENUM>
{
    typedef EnumM<RegEnum> EXT;
};
template<> struct ext_type<SV_ARRAY_S1D,SV_ENUM>
{
    typedef EnumS1D<RegEnum> EXT;
};
template<> struct ext_type<SV_ARRAY_M1D,SV_ENUM>
{
    typedef EnumM1D<RegEnum> EXT;
};
template<> struct ext_type<SV_ARRAY_S2D,SV_ENUM>
{
    typedef EnumS2D<RegEnum> EXT;
};
template<> struct ext_type<SV_ARRAY_M2D,SV_ENUM>
{
    typedef EnumM2D<RegEnum> EXT;
};
template<> struct ext_type<SV_LIST_S,SV_ENUM>
{
    typedef EnumSL<RegEnum> EXT;
};
template<> struct ext_type<SV_LIST_M,SV_ENUM>
{
    typedef EnumML<RegEnum> EXT;
};

// Template to support RegEnum Enum reference types
template<SV_CONFIG CFG, SV_TYPE TYPE>
struct RefType
{
    typedef sv_traits::types<TYPE,CFG> TYPES;
    typedef typename TYPES::reference_type REF;
};

template<> struct RefType<SV_SCALAR_S,SV_ENUM>
{
    typedef EnumSRef<RegEnum> REF;
};
template<> struct RefType<SV_SCALAR_M,SV_ENUM>
{
    typedef EnumMRef<RegEnum> REF;
};
template<> struct RefType<SV_ARRAY_S1D,SV_ENUM>
{
    typedef EnumS1DRef<RegEnum> REF;
};
template<> struct RefType<SV_ARRAY_S2D,SV_ENUM>
{
    typedef EnumS2DRef<RegEnum> REF;
};
template<> struct RefType<SV_ARRAY_S3D,SV_ENUM>
{
    typedef EnumS3DRef<RegEnum> REF;
};
template<> struct RefType<SV_ARRAY_M1D,SV_ENUM>
{
    typedef EnumM1DRef<RegEnum> REF;
};
template<> struct RefType<SV_ARRAY_M2D,SV_ENUM>
{
    typedef EnumM2DRef<RegEnum> REF;
};
template<> struct RefType<SV_ARRAY_M3D,SV_ENUM>
{
    typedef EnumM3DRef<RegEnum> REF;
};
template<> struct RefType<SV_LIST_S,SV_ENUM>
{
    typedef EnumSLRef<RegEnum> REF;
};
template<> struct RefType<SV_LIST_M,SV_ENUM>
{
    typedef EnumMLRef<RegEnum> REF;
};


struct Factory
{
    template<SV_CONFIG CFG, SV_TYPE TYPE>
    struct can_create
    {
        enum
        {
            value = (((CFG > SV_CONFIG_NONE && CFG < SV_MAX_CONFIG) && 
                      (TYPE > SV_TYPE_NONE && TYPE < SV_MAX_TYPE)) &&
                     !(TYPE == SV_ARRAY_OF || TYPE == SV_PIN)) &&
                    sv_traits::types<TYPE,CFG>::valid_external_type
        };
    };
    template<class T>
    struct can_create_t
    {
        typedef sv_traits::external_types<T> EXT;
        enum
        {
            value = can_create<EXT::CFG,EXT::TYPE>::value
        };
    };

    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    (sv_traits::external_types<T>::CFG == SV_SCALAR_M || sv_traits::external_types<T>::CFG == SV_SCALAR_S) &&
    sv_traits::external_types<T>::TYPE != SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T> EXT;
        typedef typename sv_traits::types<EXT::TYPE,SV_SCALAR_M>::data_type DT;
        return T(DT());
    }

    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    ((sv_traits::external_types<T>::CFG == SV_ARRAY_S1D || sv_traits::external_types<T>::CFG == SV_ARRAY_M1D) ||
     (sv_traits::external_types<T>::CFG == SV_LIST_S || sv_traits::external_types<T>::CFG == SV_LIST_M)) &&
    sv_traits::external_types<T>::TYPE != SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T> EXT;
        typedef typename sv_traits::types<EXT::TYPE,SV_SCALAR_M>::data_type DT;
        return T(1,DT());
    }

    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    (sv_traits::external_types<T>::CFG == SV_ARRAY_S2D || sv_traits::external_types<T>::CFG == SV_ARRAY_M2D) &&
    sv_traits::external_types<T>::TYPE != SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T> EXT;
        typedef typename sv_traits::types<EXT::TYPE,SV_SCALAR_M>::data_type DT;
        return T(1,1,DT());
    }

    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    (sv_traits::external_types<T>::CFG == SV_ARRAY_S3D || sv_traits::external_types<T>::CFG == SV_ARRAY_M3D) &&
    sv_traits::external_types<T>::TYPE != SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T> EXT;
        typedef typename sv_traits::types<EXT::TYPE,SV_SCALAR_M>::data_type DT;
        return T(1,1,1,DT());
    }




    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    (sv_traits::external_types<T>::CFG == SV_SCALAR_M || sv_traits::external_types<T>::CFG == SV_SCALAR_S) &&
    sv_traits::external_types<T>::TYPE == SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T>::types::data_type DT;
        return T(typeid(RegEnum),DT());
    }

    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    ((sv_traits::external_types<T>::CFG == SV_ARRAY_S1D || sv_traits::external_types<T>::CFG == SV_ARRAY_M1D) ||
     (sv_traits::external_types<T>::CFG == SV_LIST_S || sv_traits::external_types<T>::CFG == SV_LIST_M)) &&
    sv_traits::external_types<T>::TYPE == SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T>::types::data_type DT;
        return T(typeid(RegEnum),1,DT());
    }

    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    (sv_traits::external_types<T>::CFG == SV_ARRAY_S2D || sv_traits::external_types<T>::CFG == SV_ARRAY_M2D) &&
    sv_traits::external_types<T>::TYPE == SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T>::types::data_type DT;
        return T(typeid(RegEnum),1,1,DT());
    }

    template<class T>
    static typename boost::enable_if_c<can_create_t<T>::value &&
    (sv_traits::external_types<T>::CFG == SV_ARRAY_S3D || sv_traits::external_types<T>::CFG == SV_ARRAY_M3D) &&
    sv_traits::external_types<T>::TYPE == SV_ENUM,
    T>::type
    create()
    {
        typedef typename sv_traits::external_types<T>::types::data_type DT;
        return T(typeid(RegEnum),1,1,1,DT());
    }
};


template<SV_CONFIG CFG, SV_TYPE TYPE, template<SV_CONFIG,SV_TYPE> class CB, bool _V = Factory::can_create<CFG,TYPE>::value>
struct DoGenericSVTest
{
    static void Execute()
    {
        DoGenericSVTest<CFG,(SV_TYPE)((int)TYPE-1),CB>::Execute();
    }
};

template<SV_CONFIG CFG, SV_TYPE TYPE, template<SV_CONFIG,SV_TYPE> class CB>
struct DoGenericSVTest<CFG,TYPE,CB,true>
{
    static void Execute()
    {
        CB<CFG,TYPE>::Execute(); DoGenericSVTest<CFG,(SV_TYPE)((int)TYPE-1),CB>::Execute();
    }
};

// Set up the loop templates

// Stop if at end
template<SV_TYPE TYPE, template<SV_CONFIG,SV_TYPE> class CB> struct DoGenericSVTest<SV_CONFIG_NONE,TYPE,CB,false>
{
    static void Execute()
    {
    }
};
// Skip max
template<template<SV_CONFIG,SV_TYPE> class CB> struct DoGenericSVTest<SV_MAX_CONFIG,SV_MAX_TYPE,CB,false>
{
    static void Execute()
    {
        DoGenericSVTest<(SV_CONFIG)((int)SV_MAX_CONFIG-1),(SV_TYPE)((int)SV_MAX_TYPE-1),CB>::Execute();
    }
};
// Go to next CFG if finished with types
template<SV_CONFIG CFG, template<SV_CONFIG,SV_TYPE> class CB> struct DoGenericSVTest<CFG,SV_TYPE_NONE,CB,false>
{
    static void Execute()
    {
        DoGenericSVTest<(SV_CONFIG)((int)CFG-1),(SV_TYPE)((int)SV_MAX_TYPE-1),CB>::Execute();
    }
};



template<SV_CONFIG CFG,SV_TYPE TYPE>
struct AddTest
{
    typedef sv_traits::types<TYPE,CFG> TYPES;
    typedef typename TYPES::external_type EXT;
    typedef typename RefType<CFG,TYPE>::REF REF;
    static void Execute()
    {
        IMPORT_UT_CONTEXT();
        EXT v1(Factory::create<EXT>());
        REF r1(v1);

        r1 = v1 + v1;
        CHECK_EQUAL(r1,v1);
        CHECK_EQUAL(v1,r1);
        v1 = r1 + r1;
        CHECK_EQUAL(r1,v1);
        CHECK_EQUAL(v1,r1);
    }
};
template<SV_CONFIG CFG> struct AddTest<CFG,SV_BOOL>
{
    static void Execute()
    {
    }
};
template<SV_CONFIG CFG> struct AddTest<CFG,SV_OBJECT>
{
    static void Execute()
    {
    }
};
template<SV_CONFIG CFG> struct AddTest<CFG,SV_ENUM>
{
    static void Execute()
    {
    }
};

template<SV_CONFIG CFG,SV_TYPE TYPE>
struct RefCallback
{
    typedef sv_traits::types<TYPE,CFG> TYPES;
    typedef typename TYPES::external_type EXT;
    typedef typename RefType<CFG,TYPE>::REF REF;

    static void Execute()
    {
        IMPORT_UT_CONTEXT();

        EXT v1(UTL_VOID);
        REF r1(v1);
        EXT v2(UTL_VOID);
        CHECK_EQUAL(v1,r1);
        CHECK_EQUAL(v1,v2);
        CHECK_EQUAL(r1,v2);

        AddTest<CFG,TYPE>::Execute();
    }
};


TEST(Create)
{
    DoGenericSVTest<SV_MAX_CONFIG,SV_MAX_TYPE,RefCallback>::Execute();
}


TEST(RefTest1)
{
    {
        IntS i1 = UTL_VOID;
        FloatS f1 = UTL_VOID;
        
        BasicVar b1 = i1;
        BasicVar b2 = f1;
        
        CHECK(b1 != b2); // currently passes
    }
    {
        IntS i1 = UTL_VOID;
        BasicVar b1 = i1;
        
        CHECK_EQUAL(i1,b1); // Fails
    }
    {
        IntS v1 = 0;
        IntSRef r1 = v1;
        r1 = UTL_VOID;
        IntS v2 = UTL_VOID;
        CHECK(v1 == r1);
        CHECK(r1 == v1);

        CHECK(v1 == v2);
        CHECK(v2 == v1);

        CHECK(v2 == r1);
        CHECK(r1 == v2);

        BasicVar b1 = v1;
        BasicVar b2 = r1;
        BasicVar b3 = v2;

        CHECK(b3 == v2);

        CHECK(b1 == b2);
        CHECK(b1 == b3);
        CHECK(b2 == b1);
        CHECK(b2 == b3);
        CHECK(b3 == b1);
        CHECK(b3 == b2);
    }
    {
        IntS var = 0;
        IntSRef ref(var);
        IntS var2 = UTL_VOID;

        var = var2;
        //std::cout << var << " " << ref << std::endl;

        CHECK(var == UTL_VOID);
        CHECK(ref == UTL_VOID); 
    }
    {
        IntS var = 1;
        IntSRef ref(var);

        ref = var + var;

        CHECK ( var == ref );

        var = ref + ref;

        CHECK ( var == ref );

    }
    {
        IntS s1;
        CHECK_EQUAL(0,s1);
        CHECK(s1.Valid());
        s1 = UTL_VOID;
        CHECK_EQUAL(UTL_VOID,s1);
        CHECK(!s1.Valid());
        s1 = 5;
        CHECK(s1.Valid());
        CHECK_EQUAL(5,s1);
    }
    {
        IntS a = UTL_VOID;
        IntS b = a;

        CHECK(b == a);
        IntSRef c(a);

        CHECK(b == a);
    }
    {
        IntS s1;
        IntSRef r1 = s1;
        CHECK_EQUAL(0,s1);
        CHECK_EQUAL(0,r1);
        CHECK(s1.Valid() && r1.Valid());
        s1 = UTL_VOID;
        CHECK_EQUAL(UTL_VOID,s1);
        CHECK_EQUAL(UTL_VOID,r1);
        CHECK_EQUAL(s1,r1);
        CHECK(!s1.Valid() && !r1.Valid());
        s1 = 5;
        CHECK(s1.Valid() && r1.Valid());
        CHECK_EQUAL(5,s1);
        CHECK_EQUAL(5,r1);
    }
    {
        IntSL s1;
        CHECK_EQUAL(0,s1.GetSize());
        CHECK(s1.Valid());
        s1 = UTL_VOID;
        CHECK(!s1.Valid());
        CHECK_EQUAL(UTL_VOID,s1);
        s1.PushBack(5);
        CHECK(s1.Valid());
        CHECK_EQUAL(1,s1.GetSize());
    }
    {
        IntSL s1;
        IntSLRef r1 = s1;
        CHECK_EQUAL(0,s1.GetSize());
        CHECK_EQUAL(0,r1.GetSize());
        CHECK(s1.Valid() && r1.Valid());
        s1 = UTL_VOID;
        CHECK(!s1.Valid() && !r1.Valid());
        CHECK_EQUAL(UTL_VOID,s1);
        CHECK_EQUAL(UTL_VOID,r1);
        s1.PushBack(5);
        CHECK(s1.Valid() && r1.Valid());
        CHECK_EQUAL(1,s1.GetSize());
        CHECK_EQUAL(1,r1.GetSize());
    }
}


TEST(VoidTest)
{
    {
        IntM v1(5);
        v1[SITE_1] = UTL_VOID;

        CHECK_EQUAL(UTL_VOID,v1[SITE_1]);
    }
    {
        IntM1D m1d(10,0);
        m1d = 5;
        CHECK_EQUAL(5,m1d);
        m1d = UTL_VOID;
        m1d = 5;
        CHECK_EQUAL(UTL_VOID,m1d);
        m1d.Resize(10,5);
        CHECK_EQUAL(5,m1d);
        m1d[SITE_1] = UTL_VOID;
        CHECK_EQUAL(UTL_VOID,m1d[SITE_1]);
        CHECK_EQUAL(5,m1d[SITE_2]);
        m1d.Resize(10,5,SV_CONTENT_KEEP);
        CHECK_EQUAL(5,m1d);
        m1d[SITE_1] = UTL_VOID;
        CHECK_EQUAL(UTL_VOID,m1d[SITE_1]);
        CHECK_EQUAL(5,m1d[SITE_2]);
        CHECK_EQUAL(10,m1d.GetSize());
        CHECK_EQUAL(0,m1d[SITE_1].GetSize());
        CHECK_EQUAL(10,m1d[SITE_2].GetSize());
        m1d[SITE_1] = 5;
        CHECK_EQUAL(5,m1d);
        CHECK_EQUAL(10,m1d.GetSize());
        CHECK_EQUAL(10,m1d[SITE_1].GetSize());
        CHECK_EQUAL(10,m1d[SITE_2].GetSize());
    }
}

TEST(RefTest)
{
    {
        IntM v1(5);
        IntSRef r1 = v1[SITE_1];
        IntMRef r2 = v1;
        v1[SITE_1] = 4;
        CHECK_EQUAL(4,v1[SITE_1]);
        CHECK_EQUAL(4,r1);
        CHECK_EQUAL(v1,r2);
        CHECK_EQUAL(r2,v1);
    }
    {
        IntS v1(5);
        IntS v2(UTL_VOID);
        IntSRef r1(v1);
        IntSRef r2 = r1;
        const IntSRef r3 = v1;

        IntSRef r4 = v2;
        CHECK_EQUAL(UTL_VOID,r4);
        CHECK_EQUAL(UTL_VOID,v2);
        r4 = 10;
        CHECK_EQUAL(10,r4);
        CHECK_EQUAL(10,v2);


        CHECK_EQUAL(v1,r1);
        CHECK_EQUAL(r1,v1);

        CHECK_EQUAL(5,v1);
        CHECK_EQUAL(5,r1);
        ++r1;
        CHECK_EQUAL(6,v1);

        ++r2;

        CHECK_EQUAL(7,v1);
        CHECK_EQUAL(7,(int)r1);
        CHECK_EQUAL(7,(int)r2);
        CHECK_EQUAL(7,(int)r3);

        r2 = 5;

        CHECK_EQUAL(5,v1);
        CHECK_EQUAL(5,(int)r1);
        CHECK_EQUAL(5,(int)r2);
        CHECK_EQUAL(5,(int)r3);

        int x = r1;
        CHECK_EQUAL(x,5);
        CHECK(x == r1);
        CHECK(r1 == x);

        CHECK(r1 == v1);
        CHECK(v1 == r1);

        v1 = UTL_VOID;

        CHECK(!r1.Valid());
        CHECK(!r2.Valid());
        CHECK(!r3.Valid());

        v1 = 10;

        CHECK(r1.Valid());
        CHECK(r2.Valid());
        CHECK(r3.Valid());

        CHECK(v1 == r1);
        CHECK(r1 == v1);
    }
    {
        IntS1D v1(10,0);

        IntS1DRef r1(v1);
        IntS1DRef r2 = r1;
        const IntS1DRef r3 = v1;

        CHECK_EQUAL(0,r1[0]);
        CHECK_EQUAL(10,r1.GetSize());
        r2[0] = 42;
        CHECK_EQUAL(42,v1[0]);
        CHECK_EQUAL(42,r1[0]);
        CHECK_EQUAL(42,r2[0]);
        CHECK_EQUAL(42,r3[0]);

        const IntS1D v2(r1);
        IntS1D v3(r1);

        r1[0] = 10;
        CHECK_EQUAL(10,v1[0]);
        CHECK_EQUAL(42,v2[0]);
        CHECK_EQUAL(42,v3[0]);

    }
    {
        IntS1D v1(UTL_VOID);
        IntS1DRef r1(v1);

        CHECK_EQUAL(UTL_VOID,v1);
        CHECK_EQUAL(UTL_VOID,r1);

        r1.Resize(10,0);

        CHECK_EQUAL(0,v1);
        CHECK_EQUAL(0,r1);
        CHECK_EQUAL(10,v1.GetSize());
        CHECK_EQUAL(10,r1.GetSize());
    }
    {
        IntS2D v1(2,2,0);
        v1[0][0] = 42;

        CHECK_EQUAL(42,v1[0][0]);

        IntS1DRef r1 = v1[1];
        r1 = 42;
        CHECK_EQUAL(v1[1],r1);
        CHECK_EQUAL(r1,v1[1]);
        CHECK_EQUAL(42,v1[1]);
        CHECK_EQUAL(42,v1[1][0]);
        CHECK_EQUAL(42,r1);
        CHECK_EQUAL(42,r1[0]);
    }



    {
        UnsignedS v1(5);
        UnsignedS v2(UTL_VOID);
        UnsignedSRef r1(v1);
        UnsignedSRef r2 = r1;
        const UnsignedSRef r3 = v1;

        // Expected error:
        //UnsignedSRef r4 = v2;
        //r4 = 10;
        //CHECK_EQUAL(10,r4);


        CHECK_EQUAL(v1,r1);
        CHECK_EQUAL(r1,v1);

        CHECK_EQUAL(5,v1);
        CHECK_EQUAL(5,r1);
        ++r1;
        CHECK_EQUAL(6,v1);

        ++r2;

        CHECK_EQUAL(7,v1);
        CHECK_EQUAL(7,(int)r1);
        CHECK_EQUAL(7,(int)r2);
        CHECK_EQUAL(7,(int)r3);

        r2 = 5;

        CHECK_EQUAL(5,v1);
        CHECK_EQUAL(5,(int)r1);
        CHECK_EQUAL(5,(int)r2);
        CHECK_EQUAL(5,(int)r3);

        int x = r1;
        CHECK_EQUAL(x,5);
        CHECK(x == r1);
        CHECK(r1 == x);

        CHECK(r1 == v1);
        CHECK(v1 == r1);

        v1 = UTL_VOID;

        CHECK(!r1.Valid());
        CHECK(!r2.Valid());
        CHECK(!r3.Valid());

        v1 = 10;

        CHECK(r1.Valid());
        CHECK(r2.Valid());
        CHECK(r3.Valid());

        CHECK(v1 == r1);
        CHECK(r1 == v1);
    }
    {
        UnsignedS1D v1(10,0);

        UnsignedS1DRef r1(v1);
        UnsignedS1DRef r2 = r1;
        const UnsignedS1DRef r3 = v1;

        CHECK_EQUAL(0,r1[0]);
        CHECK_EQUAL(10,r1.GetSize());
        r2[0] = 42;
        CHECK_EQUAL(42,v1[0]);
        CHECK_EQUAL(42,r1[0]);
        CHECK_EQUAL(42,r2[0]);
        CHECK_EQUAL(42,r3[0]);

        const UnsignedS1D v2(r1);
        UnsignedS1D v3(r1);

        r1[0] = 10;
        CHECK_EQUAL(10,v1[0]);
        CHECK_EQUAL(42,v2[0]);
        CHECK_EQUAL(42,v3[0]);
    }



    {
        FloatS v1(5);
        FloatS v2(UTL_VOID);
        FloatSRef r1(v1);
        FloatSRef r2 = r1;
        const FloatSRef r3 = v1;

        // Expected error:
        //FloatSRef r4 = v2;
        //r4 = 10;
        //CHECK_EQUAL(10,r4);


        CHECK_EQUAL(v1,r1);
        CHECK_EQUAL(r1,v1);

        CHECK_EQUAL(5,v1);
        CHECK_EQUAL(5,r1);
        ++r1;
        CHECK_EQUAL(6,v1);

        ++r2;

        CHECK_EQUAL(7,v1);
        CHECK_EQUAL(7,(int)r1);
        CHECK_EQUAL(7,(int)r2);
        CHECK_EQUAL(7,(int)r3);

        r2 = 5;

        CHECK_EQUAL(5,v1);
        CHECK_EQUAL(5,(int)r1);
        CHECK_EQUAL(5,(int)r2);
        CHECK_EQUAL(5,(int)r3);

        int x = r1;
        CHECK_EQUAL(x,5);
        CHECK(x == r1);
        CHECK(r1 == x);

        CHECK(r1 == v1);
        CHECK(v1 == r1);

        v1 = UTL_VOID;

        CHECK(!r1.Valid());
        CHECK(!r2.Valid());
        CHECK(!r3.Valid());

        v1 = 10;

        CHECK(r1.Valid());
        CHECK(r2.Valid());
        CHECK(r3.Valid());

        CHECK(v1 == r1);
        CHECK(r1 == v1);
    }
    {
        FloatS1D v1(10,0);

        FloatS1DRef r1(v1);
        FloatS1DRef r2 = r1;
        const FloatS1DRef r3 = v1;

        CHECK_EQUAL(0,r1[0]);
        CHECK_EQUAL(10,r1.GetSize());
        r2[0] = 42;
        CHECK_EQUAL(42,v1[0]);
        CHECK_EQUAL(42,r1[0]);
        CHECK_EQUAL(42,r2[0]);
        CHECK_EQUAL(42,r3[0]);

        const FloatS1D v2(r1);
        FloatS1D v3(r1);

        r1[0] = 10;
        CHECK_EQUAL(10,v1[0]);
        CHECK_EQUAL(42,v2[0]);
        CHECK_EQUAL(42,v3[0]);
    }
}

TEST(ActiveSites)
{
    Sites tmp = ActiveSites;
    //RunTime.SetActiveSites(SITE_1);
    //cout << ActiveSites << endl;
    FloatM v1(0.5);
    v1.SetUnits("A");
    //RunTime.SetActiveSites(tmp);
    // This test no longer works as ActiveSites can not be modified as of SPR130501
    //CHECK(!v1[SITE_2].Valid()); 
    v1[SITE_2] = 5;
    CHECK_EQUAL("A",v1[SITE_2].GetUnits());
    CHECK_CLOSE(5,v1[SITE_2],.1);


    IntM m3 = 1;
    IntM m1 = 5;
    IntM m2 = m1;
    //RunTime.SetActiveSites(SITE_1);
    m2[SITE_1] = 2;
    m3 = m1;
    //RunTime.SetActiveSites(tmp);
    CHECK_EQUAL(5,m2[SITE_2]);
//    cout << m3 << endl;
}

enum Color
{
    RED, GREEN, BLUE
};

const int Size = 4;

//-----------------------------------------------------------------------------
// The various tests.
//-----------------------------------------------------------------------------

template <typename T, typename TREF>
void Assignment(const T one)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var(one);
    T var2 = var;
    TREF ref = var;
    TREF ref2 = ref;

    CHECK_EQUAL(var, one);
    CHECK_EQUAL(var, ref);
    CHECK_EQUAL(var, ref2);
    CHECK_EQUAL(var, var2);
    CHECK_EQUAL(var2, ref);
    CHECK_EQUAL(var2, ref2);

    var = UTL_VOID;
    CHECK_EQUAL(var, ref);
    CHECK_EQUAL(var, ref2);
    CHECK(var2 != ref);
    CHECK(var2 != ref2);
    CHECK(ref  == UTL_VOID);
    CHECK(ref2 == UTL_VOID);
    CHECK_EQUAL(var2, one);

    var = one;
    CHECK_EQUAL(var, one);
    CHECK_EQUAL(var, ref);
    CHECK_EQUAL(var, ref2);
    CHECK_EQUAL(var, var2);
    CHECK_EQUAL(var2, ref);
    CHECK_EQUAL(var2, ref2);

    var2 = UTL_VOID;
    CHECK_EQUAL(var, one);
    CHECK_EQUAL(var, ref);
    CHECK_EQUAL(var, ref2);
    CHECK(var2 != var);
    CHECK(var2 != ref);
    CHECK(var2 != ref2);
    CHECK(var2 == UTL_VOID);
}


template <typename T, typename TREF>
void Plus(const T zero, const T one)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var);
    CHECK_EQUAL(var, ref);

    ref = one;
    CHECK_EQUAL(var, ref);
    ref = ref + ref;
    CHECK_EQUAL(var, ref);
    ref = ref + var;
    CHECK_EQUAL(var, ref);
    ref = var + ref;
    CHECK_EQUAL(var, ref);
    ref = var + var;
    CHECK_EQUAL(var, ref);
    var = ref + ref;
    CHECK_EQUAL(var, ref);
    var = ref + var;
    CHECK_EQUAL(var, ref);
    var = var + ref;
    CHECK_EQUAL(var, ref);
    var = var + var;
    CHECK_EQUAL(var, ref);

    // Compare with the same calculation done without references.

    T var2 = zero;
    for ( int i = 0; i < 256; ++i )
        var2 = var2 + one;

    CHECK_EQUAL(var2, var);
    CHECK_EQUAL(var2, ref);

    // Now try some invalid things.

    var  = one;
    var2 = UTL_VOID;

    var = ref + var2;
    CHECK(var == UTL_VOID);
    CHECK(ref == UTL_VOID);

    var = var2 + ref;
    CHECK(var == UTL_VOID);
    CHECK(ref == UTL_VOID);

    var = one;
    ref = ref + var2;
    CHECK(var == UTL_VOID);
    CHECK(ref == UTL_VOID);

    ref = var2 + ref;
    CHECK(var == UTL_VOID);
    CHECK(ref == UTL_VOID);
}


template <typename T, typename TREF>
void ExclusiveOr(const T zero, const T one)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var(one);
    TREF ref(var);
    CHECK_EQUAL(var, ref);

    ref = ref ^ ref;
    CHECK_EQUAL(ref, zero);
    CHECK_EQUAL(var, zero);

    ref = ref ^ one;
    CHECK_EQUAL(ref, one);
    CHECK_EQUAL(var, one);

    ref = one ^ ref;
    CHECK_EQUAL(ref, zero);
    CHECK_EQUAL(var, zero);

    ref = one ^ zero;
    CHECK_EQUAL(ref, one);
    CHECK_EQUAL(var, one);

    var = ref ^ ref;
    CHECK_EQUAL(ref, zero);
    CHECK_EQUAL(var, zero);

    var = ref ^ one;
    CHECK_EQUAL(ref, one);
    CHECK_EQUAL(var, one);

    var = one ^ ref;
    CHECK_EQUAL(ref, zero);
    CHECK_EQUAL(var, zero);

    var = one ^ zero;
    CHECK_EQUAL(ref, one);
    CHECK_EQUAL(var, one);

    var = var ^ var;
    CHECK_EQUAL(ref, zero);
    CHECK_EQUAL(var, zero);
}

template<class T, class Q>
void CHECK_S1D_ELEMENT(const T & var, int index, const Q & element)
{
    IMPORT_UT_CONTEXT();
    for ( int i = 0; i < var.GetSize(); ++i )
    {
        if ( i == index )
            CHECK_EQUAL(element,var[i]);
        else
            CHECK(var[i] != element);
    }
}


template <typename T, typename TREF, typename TVALUE>
void ArrayS1D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var);
    CHECK_EQUAL(var, ref);

    var[1] = element;
    CHECK_EQUAL(var, ref);
    CHECK_S1D_ELEMENT(var, 1, element);
    CHECK_S1D_ELEMENT(ref, 1, element);

    var = zero;
    ref[1] = element;
    CHECK_EQUAL(var, ref);
    CHECK_S1D_ELEMENT(var, 1, element);
    CHECK_S1D_ELEMENT(ref, 1, element);

    ref.Resize(Size*2);
    CHECK_EQUAL(Size*2, var.GetSize());
    CHECK_EQUAL(Size*2, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_S1D_ELEMENT(var, 1, element);
    CHECK_S1D_ELEMENT(ref, 1, element);

    var.Resize(Size*3);
    CHECK_EQUAL(Size*3, var.GetSize());
    CHECK_EQUAL(Size*3, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_S1D_ELEMENT(var, 1, element);
    CHECK_S1D_ELEMENT(ref, 1, element);
}

template<class T, class Q>
void CHECK_M1D_ELEMENT(const T & var, int index, const Q & element)
{
    IMPORT_UT_CONTEXT();
    for ( int i = 0; i < var.GetSize(); ++i )
    {
        if ( i == index )
            CHECK_EQUAL(element,var[SITE_1][i]);
        else
            CHECK(var[SITE_1][i] != element);
    }
}


template <typename T, typename TREF, typename TVALUE>
void ArrayM1D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var);
    CHECK_EQUAL(var, ref);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        var[(*si1)][1] = element;
    CHECK_EQUAL(var, ref);
    CHECK_M1D_ELEMENT(var, 1, element);
    CHECK_M1D_ELEMENT(ref, 1, element);

    var = zero;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        ref[(*si1)][1] = element;
    CHECK_EQUAL(var, ref);
    CHECK_M1D_ELEMENT(var, 1, element);
    CHECK_M1D_ELEMENT(ref, 1, element);

    ref.Resize(Size*2);
    CHECK_EQUAL(Size*2, var.GetSize());
    CHECK_EQUAL(Size*2, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_M1D_ELEMENT(var, 1, element);
    CHECK_M1D_ELEMENT(ref, 1, element);

    var.Resize(Size*3);
    CHECK_EQUAL(Size*3, var.GetSize());
    CHECK_EQUAL(Size*3, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_M1D_ELEMENT(var, 1, element);
    CHECK_M1D_ELEMENT(ref, 1, element);
}

template<class T, class Q>
void CHECK_S2D_ELEMENT(const T & var, int outer_index, int inner_index, const Q & element)
{
    IMPORT_UT_CONTEXT();
    for ( int outer = 0; outer < var.GetSize(2); ++outer )
    {
        for ( int inner = 0; inner < var.GetSize(1); ++inner )
        {
            if ( (outer == outer_index) && (inner == inner_index) )
                CHECK_EQUAL(element,var[outer][inner]);
            else
                CHECK(var[outer][inner] != element);
        }
    }
}


template <typename T, typename TREF, typename TVALUE>
void ArrayS2D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var);
    CHECK_EQUAL(var, ref);

    var[1][1] = element;
    CHECK_EQUAL(var, ref);
    CHECK_S2D_ELEMENT(var, 1, 1, element);
    CHECK_S2D_ELEMENT(ref, 1, 1, element);

    var = zero;
    ref[1][1] = element;
    CHECK_EQUAL(var, ref);
    CHECK_S2D_ELEMENT(var, 1, 1, element);
    CHECK_S2D_ELEMENT(ref, 1, 1, element);

    ref.Resize(Size*2, Size);
    CHECK_EQUAL(Size*2*Size, var.GetSize());
    CHECK_EQUAL(Size*2*Size, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_S2D_ELEMENT(var, 1, 1, element);
    CHECK_S2D_ELEMENT(ref, 1, 1, element);

    var.Resize(Size*3, Size);
    CHECK_EQUAL(Size*3*Size, var.GetSize());
    CHECK_EQUAL(Size*3*Size, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_S2D_ELEMENT(var, 1, 1, element);
    CHECK_S2D_ELEMENT(ref, 1, 1, element);
}

template<class T, class Q>
void CHECK_M2D_ELEMENT(const T & var, int index_i, int index_j, const Q & element)
{
    IMPORT_UT_CONTEXT();
    for ( int i = 0; i < var.GetSize(2); ++i )
    {
        for ( int j = 0; j < var.GetSize(1); ++j )
        {
            if ( (i == index_i) && (j == index_j) )
                CHECK_EQUAL(element,var[SITE_1][i][j]);
            else
                CHECK(var[SITE_1][i][j] != element);
        }
    }
}


template <typename T, typename TREF, typename TVALUE>
void ArrayM2D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var);
    CHECK_EQUAL(var, ref);

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        var[(*si1)][1][1] = element;
    CHECK_M2D_ELEMENT(var, 1, 1, element);
    CHECK_M2D_ELEMENT(ref, 1, 1, element);

    var = zero;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        ref[(*si1)][1][1] = element;
    CHECK_M2D_ELEMENT(var, 1, 1, element);
    CHECK_M2D_ELEMENT(ref, 1, 1, element);

    ref.Resize(Size*2, Size);
    CHECK_EQUAL(Size*2*Size, var.GetSize());
    CHECK_EQUAL(Size*2*Size, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_M2D_ELEMENT(var, 1, 1, element);
    CHECK_M2D_ELEMENT(ref, 1, 1, element);

    var.Resize(Size*3, Size);
    CHECK_EQUAL(Size*3*Size, var.GetSize());
    CHECK_EQUAL(Size*3*Size, ref.GetSize());
    CHECK_EQUAL(var, ref);
    CHECK_M2D_ELEMENT(var, 1, 1, element);
    CHECK_M2D_ELEMENT(ref, 1, 1, element);
}


// Delete this when everything works.

#define PRINT_S1D(var)	\
	std::cout << "Size " << var.GetSize() << std::endl;	\
	for (int i = 0; i < var.GetSize(); ++i)	\
		std::cout << var[i] << " ";	\
	std::cout << std::endl;

#define PRINT_M1D(var)	\
	std::cout << "Size " << var.GetSize() << std::endl;	\
	for (int i = 0; i < var.GetSize(); ++i)	\
		std::cout << var[SITE_1][i] << " ";	\
	std::cout << std::endl;

#define PRINT_S2D(var)	\
	std::cout << "Size " << var.GetSize(2) << "x" << var.GetSize(1) << std::endl;	\
	for (int i = 0; i < var.GetSize(2); ++i)	\
		std::cout << var[i] << " ";	\
	std::cout << std::endl;

#define PRINT_M2D(var)	\
	std::cout << "Size " << var.GetSize(2) << "x" << var.GetSize(1) << std::endl;	\
	for (int i = 0; i < var.GetSize(2); ++i)	\
		std::cout << var[SITE_1][i] << " ";	\
	std::cout << std::endl;


template <typename T, typename TREF, typename TVALUE>
void SliceS1D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var.Slice(1, 2));
    ref[0] = element;

    CHECK_S1D_ELEMENT(var, 1, element);
    CHECK_S1D_ELEMENT(ref, 0, element);

    T var2 = ref;
    var = zero;
    var[2] = element;

    CHECK_S1D_ELEMENT(var, 2, element);
    CHECK_S1D_ELEMENT(ref, 1, element);
    CHECK_S1D_ELEMENT(var2, 0, element);
}


template <typename T, typename TREF, typename TVALUE>
void SliceM1D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var.Slice(1, 2));
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        ref[(*si1)][0] = element;

    CHECK_M1D_ELEMENT(var, 1, element);
    CHECK_M1D_ELEMENT(ref, 0, element);

    T var2 = ref;
    var = zero;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        var[(*si1)][2] = element;

    CHECK_M1D_ELEMENT(var, 2, element);
    CHECK_M1D_ELEMENT(ref, 1, element);
    CHECK_M1D_ELEMENT(var2, 0, element);
}


template <typename T, typename TREF, typename TVALUE>
void SliceS2D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var.Slice(1, 2));
    ref[0][0] = element;

    CHECK_S2D_ELEMENT(var, 1, 0, element);
    CHECK_S2D_ELEMENT(ref, 0, 0, element);

    T var2 = ref;
    var = zero;
    var[2][2] = element;

    CHECK_S2D_ELEMENT(var, 2, 2, element);
    CHECK_S2D_ELEMENT(ref, 1, 2, element);
    CHECK_S2D_ELEMENT(var2, 0, 0, element);
}


template <typename T, typename TREF, typename TVALUE>
void SliceM2D(const T zero, const TVALUE element)
{
    IMPORT_UT_CONTEXT();
    PFN();

    T var = zero;
    TREF ref(var.Slice(1, 2));

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        ref[(*si1)][0][0] = element;

    CHECK_S2D_ELEMENT(var, 1, 0, element);
    CHECK_S2D_ELEMENT(ref, 0, 0, element);

    T var2 = ref;
    var = zero;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        var[(*si1)][2][2] = element;

    CHECK_S2D_ELEMENT(var, 2, 2, element);
    CHECK_S2D_ELEMENT(ref, 1, 2, element);
    CHECK_S2D_ELEMENT(var2, 0, 0, element);
}


//-----------------------------------------------------------------------------
// The testing code.
//-----------------------------------------------------------------------------

TEST(Assignment)
{
    Assignment<BoolS,   BoolSRef>  (BoolS(true));
    Assignment<BoolM,   BoolMRef>  (BoolM(true));
    Assignment<BoolS1D, BoolS1DRef>(BoolS1D(Size, true));
    Assignment<BoolM1D, BoolM1DRef>(BoolM1D(Size, true));
    Assignment<BoolS2D, BoolS2DRef>(BoolS2D(Size, Size, true));
    Assignment<BoolM2D, BoolM2DRef>(BoolM2D(Size, Size, true));

    Assignment<IntS,   IntSRef>  (IntS(1));
    Assignment<IntM,   IntMRef>  (IntM(1));
    Assignment<IntS1D, IntS1DRef>(IntS1D(Size, 1));
    Assignment<IntM1D, IntM1DRef>(IntM1D(Size, 1));
    Assignment<IntS2D, IntS2DRef>(IntS2D(Size, Size, 1));
    Assignment<IntM2D, IntM2DRef>(IntM2D(Size, Size, 1));

    Assignment<UnsignedS,   UnsignedSRef>  (UnsignedS(1));
    Assignment<UnsignedM,   UnsignedMRef>  (UnsignedM(1));
    Assignment<UnsignedS1D, UnsignedS1DRef>(UnsignedS1D(Size, 1));
    Assignment<UnsignedM1D, UnsignedM1DRef>(UnsignedM1D(Size, 1));
    Assignment<UnsignedS2D, UnsignedS2DRef>(UnsignedS2D(Size, Size, 1));
    Assignment<UnsignedM2D, UnsignedM2DRef>(UnsignedM2D(Size, Size, 1));

    Assignment<FloatS,   FloatSRef>  (FloatS(1));
    Assignment<FloatM,   FloatMRef>  (FloatM(1));
    Assignment<FloatS1D, FloatS1DRef>(FloatS1D(Size, 1));
    Assignment<FloatM1D, FloatM1DRef>(FloatM1D(Size, 1));
    Assignment<FloatS2D, FloatS2DRef>(FloatS2D(Size, Size, 1));
    Assignment<FloatM2D, FloatM2DRef>(FloatM2D(Size, Size, 1));

    Assignment<StringS,   StringSRef>  (StringS("one"));
    Assignment<StringM,   StringMRef>  (StringM("one"));
    Assignment<StringS1D, StringS1DRef>(StringS1D(Size, "one"));
    Assignment<StringM1D, StringM1DRef>(StringM1D(Size, "one"));
    Assignment<StringS2D, StringS2DRef>(StringS2D(Size, Size, "one"));
    Assignment<StringM2D, StringM2DRef>(StringM2D(Size, Size, "one"));

    Assignment<EnumS<Color>,   EnumSRef<Color> >  (EnumS<Color>(GREEN));
    Assignment<EnumM<Color>,   EnumMRef<Color> >  (EnumM<Color>(GREEN));
    Assignment<EnumS1D<Color>, EnumS1DRef<Color> >(EnumS1D<Color>(Size, GREEN));
    Assignment<EnumM1D<Color>, EnumM1DRef<Color> >(EnumM1D<Color>(Size, GREEN));
    Assignment<EnumS2D<Color>, EnumS2DRef<Color> >(EnumS2D<Color>(Size, Size, GREEN));
    Assignment<EnumM2D<Color>, EnumM2DRef<Color> >(EnumM2D<Color>(Size, Size, GREEN));
}


TEST(Plus)
{
    Plus<IntS,   IntSRef>  (IntS(0),         IntS(1));
    Plus<IntM,   IntMRef>  (IntM(0),         IntM(1));
    Plus<IntS1D, IntS1DRef>(IntS1D(Size, 0),    IntS1D(Size, 1));
    Plus<IntM1D, IntM1DRef>(IntM1D(Size, 0),    IntM1D(Size, 1));
    Plus<IntS2D, IntS2DRef>(IntS2D(Size, Size, 0), IntS2D(Size, Size, 1));
    Plus<IntM2D, IntM2DRef>(IntM2D(Size, Size, 0), IntM2D(Size, Size, 1));

    Plus<UnsignedS,   UnsignedSRef>  (UnsignedS(0),         UnsignedS(1));
    Plus<UnsignedM,   UnsignedMRef>  (UnsignedM(0),         UnsignedM(1));
    Plus<UnsignedS1D, UnsignedS1DRef>(UnsignedS1D(Size, 0),    UnsignedS1D(Size, 1));
    Plus<UnsignedM1D, UnsignedM1DRef>(UnsignedM1D(Size, 0),    UnsignedM1D(Size, 1));
    Plus<UnsignedS2D, UnsignedS2DRef>(UnsignedS2D(Size, Size, 0), UnsignedS2D(Size, Size, 1));
    Plus<UnsignedM2D, UnsignedM2DRef>(UnsignedM2D(Size, Size, 0), UnsignedM2D(Size, Size, 1));

    Plus<FloatS,   FloatSRef>  (FloatS(0),         FloatS(1));
    Plus<FloatM,   FloatMRef>  (FloatM(0),         FloatM(1));
    Plus<FloatS1D, FloatS1DRef>(FloatS1D(Size, 0),    FloatS1D(Size, 1));
    Plus<FloatM1D, FloatM1DRef>(FloatM1D(Size, 0),    FloatM1D(Size, 1));
    Plus<FloatS2D, FloatS2DRef>(FloatS2D(Size, Size, 0), FloatS2D(Size, Size, 1));
    Plus<FloatM2D, FloatM2DRef>(FloatM2D(Size, Size, 0), FloatM2D(Size, Size, 1));

    Plus<StringS,   StringSRef>  (StringS(0),         StringS("one"));
    Plus<StringM,   StringMRef>  (StringM(0),         StringM("one"));
    Plus<StringS1D, StringS1DRef>(StringS1D(Size, 0),    StringS1D(Size, "one"));
    Plus<StringM1D, StringM1DRef>(StringM1D(Size, 0),    StringM1D(Size, "one"));
    Plus<StringS2D, StringS2DRef>(StringS2D(Size, Size, 0), StringS2D(Size, Size, "one"));
    Plus<StringM2D, StringM2DRef>(StringM2D(Size, Size, 0), StringM2D(Size, Size, "one"));
}


TEST(ExclusiveOr)
{
    ExclusiveOr<BoolS,   BoolSRef>  (BoolS(false),         BoolS(true));
    ExclusiveOr<BoolM,   BoolMRef>  (BoolM(false),         BoolM(true));
    ExclusiveOr<BoolS1D, BoolS1DRef>(BoolS1D(Size, false),    BoolS1D(Size, true));
    ExclusiveOr<BoolM1D, BoolM1DRef>(BoolM1D(Size, false),    BoolM1D(Size, true));
    ExclusiveOr<BoolS2D, BoolS2DRef>(BoolS2D(Size, Size, false), BoolS2D(Size, Size, true));
    ExclusiveOr<BoolM2D, BoolM2DRef>(BoolM2D(Size, Size, false), BoolM2D(Size, Size, true));

    ExclusiveOr<IntS,   IntSRef>  (IntS(0),         IntS(1));
    ExclusiveOr<IntM,   IntMRef>  (IntM(0),         IntM(1));
    ExclusiveOr<IntS1D, IntS1DRef>(IntS1D(Size, 0),    IntS1D(Size, 1));
    ExclusiveOr<IntM1D, IntM1DRef>(IntM1D(Size, 0),    IntM1D(Size, 1));
    ExclusiveOr<IntS2D, IntS2DRef>(IntS2D(Size, Size, 0), IntS2D(Size, Size, 1));
    ExclusiveOr<IntM2D, IntM2DRef>(IntM2D(Size, Size, 0), IntM2D(Size, Size, 1));

    ExclusiveOr<UnsignedS,   UnsignedSRef>  (UnsignedS(0),         UnsignedS(1));
    ExclusiveOr<UnsignedM,   UnsignedMRef>  (UnsignedM(0),         UnsignedM(1));
    ExclusiveOr<UnsignedS1D, UnsignedS1DRef>(UnsignedS1D(Size, 0),    UnsignedS1D(Size, 1));
    ExclusiveOr<UnsignedM1D, UnsignedM1DRef>(UnsignedM1D(Size, 0),    UnsignedM1D(Size, 1));
    ExclusiveOr<UnsignedS2D, UnsignedS2DRef>(UnsignedS2D(Size, Size, 0), UnsignedS2D(Size, Size, 1));
    ExclusiveOr<UnsignedM2D, UnsignedM2DRef>(UnsignedM2D(Size, Size, 0), UnsignedM2D(Size, Size, 1));

    ExclusiveOr<EnumS<Color>,   EnumSRef<Color> >  (EnumS<Color>(RED),         EnumS<Color>(GREEN));
    ExclusiveOr<EnumM<Color>,   EnumMRef<Color> >  (EnumM<Color>(RED),         EnumM<Color>(GREEN));
    ExclusiveOr<EnumS1D<Color>, EnumS1DRef<Color> >(EnumS1D<Color>(Size, RED),    EnumS1D<Color>(Size, GREEN));
    ExclusiveOr<EnumM1D<Color>, EnumM1DRef<Color> >(EnumM1D<Color>(Size, RED),    EnumM1D<Color>(Size, GREEN));
    ExclusiveOr<EnumS2D<Color>, EnumS2DRef<Color> >(EnumS2D<Color>(Size, Size, RED), EnumS2D<Color>(Size, Size, GREEN));
    ExclusiveOr<EnumM2D<Color>, EnumM2DRef<Color> >(EnumM2D<Color>(Size, Size, RED), EnumM2D<Color>(Size, Size, GREEN));
}


TEST(Array)
{
    ArrayS1D<BoolS1D, BoolS1DRef, BoolS>(BoolS1D(Size, false),    BoolS(true));
    ArrayM1D<BoolM1D, BoolM1DRef, BoolS>(BoolM1D(Size, false),    BoolS(true));
    ArrayS2D<BoolS2D, BoolS2DRef, BoolS>(BoolS2D(Size, Size, false), BoolS(true));
    ArrayM2D<BoolM2D, BoolM2DRef, BoolS>(BoolM2D(Size, Size, false), BoolS(true));

    ArrayS1D<IntS1D, IntS1DRef, IntS>(IntS1D(Size, 0),    IntS(1));
    ArrayM1D<IntM1D, IntM1DRef, IntS>(IntM1D(Size, 0),    IntS(1));
    ArrayS2D<IntS2D, IntS2DRef, IntS>(IntS2D(Size, Size, 0), IntS(1));
    ArrayM2D<IntM2D, IntM2DRef, IntS>(IntM2D(Size, Size, 0), IntS(1));

    ArrayS1D<UnsignedS1D, UnsignedS1DRef, UnsignedS>(UnsignedS1D(Size, 0),    UnsignedS(1));
    ArrayM1D<UnsignedM1D, UnsignedM1DRef, UnsignedS>(UnsignedM1D(Size, 0),    UnsignedS(1));
    ArrayS2D<UnsignedS2D, UnsignedS2DRef, UnsignedS>(UnsignedS2D(Size, Size, 0), UnsignedS(1));
    ArrayM2D<UnsignedM2D, UnsignedM2DRef, UnsignedS>(UnsignedM2D(Size, Size, 0), UnsignedS(1));

    ArrayS1D<FloatS1D, FloatS1DRef, FloatS>(FloatS1D(Size, 0),    FloatS(1));
    ArrayM1D<FloatM1D, FloatM1DRef, FloatS>(FloatM1D(Size, 0),    FloatS(1));
    ArrayS2D<FloatS2D, FloatS2DRef, FloatS>(FloatS2D(Size, Size, 0), FloatS(1));
    ArrayM2D<FloatM2D, FloatM2DRef, FloatS>(FloatM2D(Size, Size, 0), FloatS(1));

    ArrayS1D<StringS1D, StringS1DRef, StringS>(StringS1D(Size, 0),    StringS("one"));
    ArrayM1D<StringM1D, StringM1DRef, StringS>(StringM1D(Size, 0),    StringS("one"));
    ArrayS2D<StringS2D, StringS2DRef, StringS>(StringS2D(Size, Size, 0), StringS("one"));
    ArrayM2D<StringM2D, StringM2DRef, StringS>(StringM2D(Size, Size, 0), StringS("one"));

    ArrayS1D<EnumS1D<Color>, EnumS1DRef<Color>, EnumS<Color> >(EnumS1D<Color>(Size, RED),    EnumS<Color>(GREEN));
    ArrayM1D<EnumM1D<Color>, EnumM1DRef<Color>, EnumS<Color> >(EnumM1D<Color>(Size, RED),    EnumS<Color>(GREEN));
    ArrayS2D<EnumS2D<Color>, EnumS2DRef<Color>, EnumS<Color> >(EnumS2D<Color>(Size, Size, RED), EnumS<Color>(GREEN));
    ArrayM2D<EnumM2D<Color>, EnumM2DRef<Color>, EnumS<Color> >(EnumM2D<Color>(Size, Size, RED), EnumS<Color>(GREEN));
}


TEST(Slice)
{
    SliceS1D<BoolS1D, BoolS1DRef, BoolS>(BoolS1D(Size, false),    BoolS(true));
    SliceM1D<BoolM1D, BoolM1DRef, BoolS>(BoolM1D(Size, false),    BoolS(true));
    SliceS2D<BoolS2D, BoolS2DRef, BoolS>(BoolS2D(Size, Size, false), BoolS(true));
    SliceM2D<BoolM2D, BoolM2DRef, BoolS>(BoolM2D(Size, Size, false), BoolS(true));

    SliceS1D<IntS1D, IntS1DRef, IntS>(IntS1D(Size, 0),    IntS(1));
    SliceM1D<IntM1D, IntM1DRef, IntS>(IntM1D(Size, 0),    IntS(1));
    SliceS2D<IntS2D, IntS2DRef, IntS>(IntS2D(Size, Size, 0), IntS(1));
    SliceM2D<IntM2D, IntM2DRef, IntS>(IntM2D(Size, Size, 0), IntS(1));

    SliceS1D<UnsignedS1D, UnsignedS1DRef, UnsignedS>(UnsignedS1D(Size, 0),    UnsignedS(1));
    SliceM1D<UnsignedM1D, UnsignedM1DRef, UnsignedS>(UnsignedM1D(Size, 0),    UnsignedS(1));
    SliceS2D<UnsignedS2D, UnsignedS2DRef, UnsignedS>(UnsignedS2D(Size, Size, 0), UnsignedS(1));
    SliceM2D<UnsignedM2D, UnsignedM2DRef, UnsignedS>(UnsignedM2D(Size, Size, 0), UnsignedS(1));

    SliceS1D<FloatS1D, FloatS1DRef, FloatS>(FloatS1D(Size, 0),    FloatS(1));
    SliceM1D<FloatM1D, FloatM1DRef, FloatS>(FloatM1D(Size, 0),    FloatS(1));
    SliceS2D<FloatS2D, FloatS2DRef, FloatS>(FloatS2D(Size, Size, 0), FloatS(1));
    SliceM2D<FloatM2D, FloatM2DRef, FloatS>(FloatM2D(Size, Size, 0), FloatS(1));

    SliceS1D<StringS1D, StringS1DRef, StringS>(StringS1D(Size, 0),    StringS("one"));
    SliceM1D<StringM1D, StringM1DRef, StringS>(StringM1D(Size, 0),    StringS("one"));
    SliceS2D<StringS2D, StringS2DRef, StringS>(StringS2D(Size, Size, 0), StringS("one"));
    SliceM2D<StringM2D, StringM2DRef, StringS>(StringM2D(Size, Size, 0), StringS("one"));

    SliceS1D<EnumS1D<Color>, EnumS1DRef<Color>, EnumS<Color> >(EnumS1D<Color>(Size, RED),    EnumS<Color>(GREEN));
    SliceM1D<EnumM1D<Color>, EnumM1DRef<Color>, EnumS<Color> >(EnumM1D<Color>(Size, RED),    EnumS<Color>(GREEN));
    SliceS2D<EnumS2D<Color>, EnumS2DRef<Color>, EnumS<Color> >(EnumS2D<Color>(Size, Size, RED), EnumS<Color>(GREEN));
    SliceM2D<EnumM2D<Color>, EnumM2DRef<Color>, EnumS<Color> >(EnumM2D<Color>(Size, Size, RED), EnumS<Color>(GREEN));
}

// ***************************************************************************** 

#include <dev/UTLDriverManager.h>
bool PreSetup(void)
{
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
    //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL )
    {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

    return true;
}

// ***************************************************************************** 

bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);

    //    IntSPerf(ST);
    //    IntMPerf(ST);

    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupSites);

