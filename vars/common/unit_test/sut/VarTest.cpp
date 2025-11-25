// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <TestProg.hxx>

#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>


#include "VarInternals.h"
#include "MtStack.h"

// ***************************************************************************** 
#include <sys/time.h>

using namespace std;

typedef EnumS2D<TM_RESULT> TMResultS2D;
typedef EnumM2D<TM_RESULT> TMResultM2D;
typedef EnumS3D<TM_RESULT> TMResultS3D;
typedef EnumM3D<TM_RESULT> TMResultM3D;


double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

template<class T> std::string GetTypeName()
{
    std::string name = __PRETTY_FUNCTION__;
    size_t pos = name.find('=');
    return name.substr(pos+2,name.length() - (pos+3));
}

enum RegEnum {
    RE_OFF,
    RE_LOW,
    RE_MEDIUM,
    RE_REGULAR,
    RE_HIGH,
    RE_KABOOM
};

typedef EnumM<RegEnum>   RegEnumM;
typedef EnumM1D<RegEnum> RegEnumM1D;
typedef EnumM2D<RegEnum> RegEnumM2D;
typedef EnumML<RegEnum> RegEnumML;
typedef EnumS<RegEnum>   RegEnumS;
typedef EnumS1D<RegEnum> RegEnumS1D;
typedef EnumS2D<RegEnum> RegEnumS2D;
typedef EnumSL<RegEnum> RegEnumSL;

enum NumEnum
{
    N_ONE = 1,
    N_TWO,
    N_THREE,
    N_FOUR,
    N_FIVE,
    N_SIX,
    N_SEVEN,
    N_EIGHT,
    N_NINE,
    N_TEN
};

// SPR142206
TEST(VOID_VALUE)
{
    FloatS s1;
    s1 = UTL_VOID_VALUE;
    CHECK(s1 == UTL_VOID_VALUE);
}

// SPR139981
TEST(M2DIndexCopy)
{
    UnsignedM2D m2d(1,1);
    m2d[SITE_1][0][0] = 0;
    UnsignedM1D m1d(1);
    m1d[SITE_1][0] = 0;

    m1d = m2d[0];

    m1d[SITE_1][0] = 42;

    CHECK_EQUAL(0,m2d[SITE_1][0][0]);
}

TEST(ScalarValueConversion)
{
    // Int to Float

    {
        IntM m1 = 5;
        FloatM m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        IntM1D m1(2,5);
        FloatM1D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        IntM2D m1(2,2,5);
        FloatM2D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        IntML m1(2,5);
        FloatML m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        IntS1D s1(2,5);
        FloatS1D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,s2.GetScalarValue(),0.001);
    }
    {
        IntS2D s1(2,2,5);
        FloatS2D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,s2.GetScalarValue(),0.001);
    }
    {
        IntSL s1(2,5);
        FloatSL s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,s2.GetScalarValue(),0.001);
    }

    // Int to Unsigned

    {
        IntM m1 = 5;
        UnsignedM m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        IntM1D m1(2,5);
        UnsignedM1D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        IntM2D m1(2,2,5);
        UnsignedM2D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        IntML m1(2,5);
        UnsignedML m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        IntS1D s1(2,5);
        UnsignedS1D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        IntS2D s1(2,2,5);
        UnsignedS2D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        IntSL s1(2,5);
        UnsignedSL s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }

    // Float to Int

    {
        FloatM m1 = 5;
        IntM m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatM1D m1(2,5);
        IntM1D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatM2D m1(2,2,5);
        IntM2D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatML m1(2,5);
        IntML m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatS1D s1(2,5);
        IntS1D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        FloatS2D s1(2,2,5);
        IntS2D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        FloatSL s1(2,5);
        IntSL s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }

    // Float to Unsigned

    {
        FloatM m1 = 5;
        UnsignedM m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatM1D m1(2,5);
        UnsignedM1D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatM2D m1(2,2,5);
        UnsignedM2D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatML m1(2,5);
        UnsignedML m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        FloatS1D s1(2,5);
        UnsignedS1D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        FloatS2D s1(2,2,5);
        UnsignedS2D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        FloatSL s1(2,5);
        UnsignedSL s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }

    // Unsigned to Float

    {
        UnsignedM m1 = 5;
        FloatM m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        UnsignedM1D m1(2,5);
        FloatM1D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        UnsignedM2D m1(2,2,5);
        FloatM2D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        UnsignedML m1(2,5);
        FloatML m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,m2.GetScalarValue(),0.001);
    }
    {
        UnsignedS1D s1(2,5);
        FloatS1D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,s2.GetScalarValue(),0.001);
    }
    {
        UnsignedS2D s1(2,2,5);
        FloatS2D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,s2.GetScalarValue(),0.001);
    }
    {
        UnsignedSL s1(2,5);
        FloatSL s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_CLOSE(5,s2.GetScalarValue(),0.001);
    }

    // Unsigned to Int

    {
        UnsignedM m1 = 5;
        IntM m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        UnsignedM1D m1(2,5);
        IntM1D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        UnsignedM2D m1(2,2,5);
        IntM2D m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        UnsignedML m1(2,5);
        IntML m2 = m1;
        CHECK(m2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,m2.GetScalarValue());
    }
    {
        UnsignedS1D s1(2,5);
        IntS1D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        UnsignedS2D s1(2,2,5);
        IntS2D s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }
    {
        UnsignedSL s1(2,5);
        IntSL s2 = s1;
        CHECK(s2.GetDataConfig() == UTL::SV_SCALAR_S);
        CHECK_EQUAL(5,s2.GetScalarValue());
    }

}

// ***************************************************************************** 
//  Site test

TEST(SliceMultisite)
{
    {
        FloatM1D ary1(10,1), ary2(100,2);
        ary1.Slice(2,4) = ary2.Slice(6,8);

        CHECK_EQUAL(ary1[2],ary2[6]);
        CHECK_EQUAL(ary1[3],ary2[7]);
        CHECK_EQUAL(ary1[4],ary2[8]);
    }
    {
        IntM1D m1(4,0), m2(2, 42);
    
        IntM1DRef r1 = m1.Slice(1,2);
    
        r1 = m2;
    
        CHECK_EQUAL(r1,m2);
        CHECK_EQUAL(42,m1[1]);
        CHECK_EQUAL(42,m1[2]);
    }
    {
        IntM2D m1(4,2,0), m2(2,2, 42);
    
        IntM2DRef r1 = m1.Slice(1,2);
    
        r1 = m2;
    
        CHECK_EQUAL(r1,m2);
        CHECK_EQUAL(42,m1[1]);
        CHECK_EQUAL(42,m1[2]);
    }

    {
        IntM2D m1(4,2,0), m2(1,2, 42);

        IntM2DRef r1 = m1.Slice(UnsignedM(0),UnsignedM(0));

        r1 = m2;

        CHECK_EQUAL(r1,m2);
        CHECK_EQUAL(42,m1[0]);
    }

    {
        IntM1D m1(4,0), m2(1, 42);

        IntM1DRef r1 = m1.Slice(UnsignedM(0),UnsignedM(0));

        r1 = m2;

        CHECK_EQUAL(r1,m2);
        CHECK_EQUAL(42,m1[0]);
    }
}

bool converstion(const FloatM &test)
{
    if (test[SITE_1] != 5) return false;
    if (test[SITE_2] != 5) return false;
    return true;
}

TEST(MultisiteActiveSites)
{
    EV_CURTP->AddOverallLoadedSite(1);
    EV_CURTP->AddOverallLoadedSite(2);

    utl_Sites * activeSites = utl_Sites::GetActiveSites();
    
    RunTime.SetActiveSites(SITE_1 + SITE_2);
    CHECK( activeSites && activeSites->IsEqualToLoadedSites() );
    Sites backupSites(ActiveSites);
    /*{
        const UnsignedM val = 5;
        RunTime.SetActiveSites(Sites(SITE_1));
        CHECK(converstion(val));
        RunTime.SetActiveSites(backupSites);
    }*/
    {
        BoolM b1(false);
        BoolM b2(true);

        BoolM b3(b1);
        RunTime.SetActiveSites(Sites(SITE_1));
        b3 = b2;
        RunTime.SetActiveSites(backupSites);
        CHECK(b3[SITE_1] == true);
        CHECK(b3[SITE_2] == false);
    }
    {
        RunTime.SetActiveSites(Sites(SITE_1));
        UnsignedM m1(5), m2;
        m1[SITE_1] = 5;
        UnsignedM m3(m2);
        m2 = m1;
    
        CHECK_EQUAL(5,m1);
        CHECK_EQUAL(5,m2);
        CHECK_EQUAL(0,m3);
        RunTime.SetActiveSites(backupSites);
    }
    {
        FloatM m1 = 0.0;
        FloatM m2;
        m2[SITE_1] = 1.0;
        m2[SITE_2] = 2.0;
    
        m1 = m2;
        CHECK_EQUAL(m1,m2);
        m1 = 0.0;
    
        RunTime.SetActiveSites(Sites(SITE_1));
        CHECK( activeSites && !activeSites->IsEqualToLoadedSites() );
    
        m1 = m2;

        RunTime.SetActiveSites(backupSites);

        CHECK_CLOSE(m2[SITE_1],m1[SITE_1],0.001);
        CHECK_CLOSE(0.0,m1[SITE_2],0.001);

        m1 = 0.0;
    
        RunTime.SetActiveSites(Sites(SITE_2));
        CHECK( activeSites && !activeSites->IsEqualToLoadedSites() );
    
        m1 = m2;

        RunTime.SetActiveSites(backupSites);

        CHECK_CLOSE(m2[SITE_2],m1[SITE_2],0.001);
        CHECK_CLOSE(0.0,m1[SITE_1],0.001);

        m1 = 0.0;
    
        RunTime.SetActiveSites(SITE_1 + SITE_2);
        CHECK( activeSites && activeSites->IsEqualToLoadedSites() );
    
        m1 = m2;

        RunTime.SetActiveSites(backupSites);

        CHECK_EQUAL(m1,m2);
        m1 = 0.0;
    
        CHECK( activeSites && activeSites->IsEqualToLoadedSites() );
    
    }

    RunTime.SetActiveSites(backupSites);

    {
        FloatM m1 = 0.0;
        FloatS s1 = 2.0;
    
        m1 = s1;
        CHECK_EQUAL(s1,m1);
        m1 = 0.0;
    
        RunTime.SetActiveSites(Sites(SITE_1));
        CHECK( activeSites && !activeSites->IsEqualToLoadedSites() );
    
        m1 = s1;

        RunTime.SetActiveSites(backupSites);

        CHECK_CLOSE(s1,m1[SITE_1],0.001);
        CHECK_CLOSE(0.0,m1[SITE_2],0.001);
    
        m1 = 0.0;
    
        RunTime.SetActiveSites(Sites(SITE_2));
        CHECK( activeSites && !activeSites->IsEqualToLoadedSites() );
    
        m1 = s1;

        RunTime.SetActiveSites(backupSites);

        CHECK_CLOSE(s1,m1[SITE_2],0.001);
        CHECK_CLOSE(0.0,m1[SITE_1],0.001);

        m1 = 0.0;
    
        RunTime.SetActiveSites(SITE_1 + SITE_2);
        CHECK( activeSites && activeSites->IsEqualToLoadedSites() );
    
        m1 = s1;

        RunTime.SetActiveSites(backupSites);
        
        UnsignedM1D um1;
        CHECK_EQUAL(SV_ARRAY_M1D, um1.GetDataConfig());
        UnsignedM1D um2(0, 0);
        CHECK_EQUAL(SV_ARRAY_M1D, um2.GetDataConfig());
        UnsignedM1D um3;
        UnsignedM1D um4(0, 3);
        UnsignedM1D um5;
        UnsignedM1D um6;
        um6.Resize(0, 0, UTL::SV_CONTENT_LOSE);
// std::cout << "um6 DataConfig = " << um6.GetDataConfig() << std::endl;

        RunTime.SetActiveSites(Sites(SITE_2));
        um1 = um2;
        um3 = um4;
        um5 = um6;
        

        RunTime.SetActiveSites(backupSites);

        CHECK_EQUAL(s1,m1);
    
        m1 = 0.0;
    
        CHECK( activeSites && activeSites->IsEqualToLoadedSites() );
    
    }

    RunTime.SetActiveSites(backupSites);

    {
        RunTime.SetActiveSites(SITE_1);
        FloatM m1(1.0);

        CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());

        
    }

    RunTime.SetActiveSites(backupSites);

    {
        FloatM2D m2d(1,10,4.2);
        m2d[SITE_1][0][0] = 2.4;
        m2d[SITE_2][0][0] = 4.8;
        FloatM1D m1d(10);

        RunTime.SetActiveSites(SITE_1);
        m1d = m2d[0];
        RunTime.SetActiveSites(SITE_2);
        m1d = m2d[0];
        RunTime.SetActiveSites(backupSites);

        CHECK_CLOSE(2.4, m1d[SITE_1][0],0.001);
        CHECK_CLOSE(4.8, m1d[SITE_2][0],0.001);
    }

    RunTime.SetActiveSites(backupSites);

    CHECK( activeSites && activeSites->IsEqualToLoadedSites() );

    {
        {
            IntM1D m1d1(2,2);
            IntM1D m1d2(4,0);
            for(int it = 0; it < 4; ++it)
            {
                m1d2[SITE_1][it] = it;
                m1d2[SITE_2][it] = it*2;
            }
    
            IntM m1(1),m2(1);
            m1[SITE_1] = 0;
            m2[SITE_1] = 1;
            m1[SITE_2] = 1;
            m2[SITE_2] = 3;
    
            RunTime.SetActiveSites(Sites(SITE_1));
    
            IntM1D m1ds = m1d2.Slice(m1,m2);
    
            m1d1 = m1ds;
    
            RunTime.SetActiveSites(SITE_1 + SITE_2);
    
            CHECK_EQUAL(m1d1[SITE_1],m1ds[SITE_1]);
            CHECK(m1ds[SITE_2] == UTL_VOID);
        }
        {
            IntM2D m2d1(2,2,2);
            IntM2D m2d2(4,2,0);
            for(int it = 0; it < 4; ++it)
            {
                m2d2[SITE_1][it] = it;
                m2d2[SITE_2][it] = it*2;
            }
    
            IntM m1(1),m2(1);
            m1[SITE_1] = 0;
            m2[SITE_1] = 1;
            m1[SITE_2] = 1;
            m2[SITE_2] = 3;
    
            RunTime.SetActiveSites(Sites(SITE_1));
    
            IntM2D m2ds = m2d2.Slice(m1,m2);
    
            m2d1 = m2ds;
    
            RunTime.SetActiveSites(SITE_1 + SITE_2);
    
            CHECK_EQUAL(m2d1[SITE_1],m2ds[SITE_1]);
            CHECK(m2ds[SITE_2] == UTL_VOID);
        }
    }
    RunTime.SetActiveSites(backupSites);
}

// ***************************************************************************** 
namespace UTL_SV_Helpers {	// These are not declared in ExternalVarSupport.h because it is too high in the include stack, above where TM_RESULT is declared (intentionally).
				// since these variations are internal and used only in the datalog subsystem, I left them undeclared in include files.
    extern int GetPointersForSite(const UTL::BasicVar &bv, const UTL::SITE &site, const UTL::TM_RESULT *& start, const UTL::TM_RESULT *& end);
    extern int GetPointersForSite(UTL::BasicVar &bv, const UTL::SITE &site, UTL::TM_RESULT *& start, UTL::TM_RESULT *& end);
    extern std::vector<UTL::TM_RESULT> GetSiteData(const UTL::TMResultM &val);
    extern int GetPointersForActive(const UTL::BasicVar &bv, std::vector<const UTL::TM_RESULT *> &pointers);
    extern int GetPointersForActive(UTL::BasicVar &bv, std::vector<UTL::TM_RESULT *> &pointers);
};

static int utl_GetNumCopies(const BasicVar &var, bool doprint = false)
{
    const utl_StdHdr &hd = reinterpret_cast<const utl_StdHdr&>(var);
    const utl_BasicVar *ptr = hd.RD.GetPtr();
    if (ptr != NULL) {
        if (doprint) fprintf(stdout, "utl_GetNumCopies (%p %p) - NumCopys = %d\n", &var, ptr, ptr -> GetNumCopys());
        return ptr -> GetNumCopys();
    }
    return 0;
}

static int utl_GetNumCopies(const BasicVar &var, const SITE &site, bool doprint = false)
{
    const utl_StdHdr &hd = reinterpret_cast<const utl_StdHdr&>(var);
    const utl_BasicVar *ptr = hd.RD.GetPtr();
    if (ptr != NULL) {
        const UTL::BasicVar *svar = ptr -> GetSlaveVar(site);
        if (svar != nullptr) {
            const utl_StdHdr *shdr = utl_BackDoor::GetHeader(*svar);
            if (shdr != nullptr) {
                 const utl_BasicVar *sptr = shdr -> RD.GetPtr();
                 if (doprint) fprintf(stdout, "utl_GetNumCopies (%p %p) - NumCopys = %d\n", svar, sptr, ptr -> GetNumCopys());
                 return sptr -> GetNumCopys();
            }
        }
    }
    return 0;
}

TEST(ExternalSupport)
{
    {
        BasicVar bv = IntS(42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntS());
    }
    {
        BasicVar bv = IntM(42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntM());
    }
    {
        BasicVar bv = IntS1D(10,42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntS1D());
    }
    {
        BasicVar bv = IntM1D(10,42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntM1D());
    }
    {
        BasicVar bv = IntS2D(10,10,42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntS2D());
    }
    {
        BasicVar bv = IntM2D(10,10,42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntM2D());
    }
    {
        BasicVar bv = IntSL(10,42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntSL());
    }
    {
        BasicVar bv = IntML(10,42);
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == IntML());
    }
    {
        BasicVar bv = PinML(); bv.Clear();
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK(bv == PinML());
    }

    {
        FloatS s1(42);
        s1.SetUnits("V");
        s1.SetPrecision(1);
        s1.SetUnitRange(1.0);

        CHECK_EQUAL("V",s1.GetUnits());
        CHECK_CLOSE(1.0,s1.GetUnitRange(),0.01);
        CHECK_EQUAL(1,s1.GetPrecision());

        BasicVar bv = s1;
        UTL_SV_Helpers::SetupBasicVar(bv);
        FloatS s2 = bv.GetFloatS();

        CHECK_CLOSE(0,s2,0.01);
        CHECK_EQUAL("V",s2.GetUnits());
        CHECK_CLOSE(1.0,s2.GetUnitRange(),0.01);
        CHECK_EQUAL(1,s2.GetPrecision());
    }

    {
        FloatS1D s1(10,42);
        s1.SetUnits("V");
        s1.SetPrecision(1);
        s1.SetUnitRange(1.0);

        CHECK_CLOSE(42,s1,0.01);
        CHECK_EQUAL(10,s1.GetSize());
        CHECK_EQUAL("V",s1.GetUnits());
        CHECK_CLOSE(1.0,s1.GetUnitRange(),0.01);
        CHECK_EQUAL(1,s1.GetPrecision());

        BasicVar bv = s1;
        UTL_SV_Helpers::SetupBasicVar(bv);
        FloatS1D s2 = bv.GetFloatS1D();

        CHECK_CLOSE(0,s2,0.01);
        CHECK_EQUAL(0,s2.GetSize());
        CHECK_EQUAL("V",s2.GetUnits());
        CHECK_CLOSE(1.0,s2.GetUnitRange(),0.01);
        CHECK_EQUAL(1,s2.GetPrecision());
    }

    {
        BasicVar bv = BasicEnumS();
        UTL_SV_Helpers::SetupBasicVar(bv);
        CHECK_EQUAL(UTL_VOID,bv);
    }

    {
        BasicVar bv = BasicEnumS();
        UTL_SV_Helpers::SetupBasicVar(bv,&typeid(RegEnum));
        RegEnumS re = bv.GetEnumS();
        CHECK(re.Valid());
    }

    {
        BasicVar bv;
        utl_StdHdr & hd = reinterpret_cast<utl_StdHdr&>(bv);
        hd.RD.Type = SV_INT;
        hd.RD.Cfg = SV_ARRAY_S1D;

        UTL_SV_Helpers::SetupBasicVar(bv);

        CHECK_EQUAL(IntS1D(),bv);

        CHECK(hd.RD.GetPtr() != NULL);
    }

    {
        FloatM varM(2.0);
        varM[SITE_2] = 1.0;
        std::vector<double> arrM = UTL_SV_Helpers::GetSiteData(varM);
        CHECK_EQUAL(ActiveSites.GetLargestSite() + 1, arrM.size());
        if (arrM.size() > 1) {
            CHECK(arrM[NO_SITES] == UTL_VOID_VALUE);
            CHECK_CLOSE(2.0, arrM[SITE_1], 1e-12);
            CHECK_CLOSE(1.0, arrM[SITE_2], 1e-12);
        }

        FloatM1D varM1D(4, 1.0);
        varM1D.SetValue(1, 2.0);
        varM1D.SetValue(2, 3.0);
        varM1D.SetValue(3, 4.0);
        FloatM1D varM1D_cp = varM1D;		// cause a copy
        CHECK_EQUAL(2, utl_GetNumCopies(varM1D));
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D));
        CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
        SiteIter s1;
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            const double *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, start, end));
            if (start != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_CLOSE(1.0 * (ii + 1), start[ii], 1e-12);
            }
     
            double *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
            if (ncstart != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_CLOSE(1.0 * (ii + 1), start[ii], 1e-12);
            }
        }

        int num_active = ActiveSites.GetNumSites();
        const FloatM1D varM1D_c(4);
        FloatM1D varM1D_nc(4);
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D_nc));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));
            const double *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_c, *s1, start, end));
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));

            double *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_nc, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D_nc, *s1));
        }
        // const GetPointersForActive
        std::vector<const double *> pointers_c;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1D_c, pointers_c));
        CHECK_EQUAL(num_active + 1, pointers_c.size());		// indexed by site number so expect extra index for NO_SITES
        if (pointers_c.size() > num_active) {
            const double *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK(pointers_c[*s1] != nullptr);
                if (pointers_c[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_c[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_c[*s1]);
                }
            }
        }
        // non-const GetPointersForActive
        FloatM1D varM1DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        varM1DI.Resize(4, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM1DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        }
        std::vector<double *> pointers_nc_I;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            double *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        FloatM1D varM1DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
        varM1DO.Resize(4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        std::vector<double *> pointers_nc_O;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            double *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM1DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DO, *s1));

        // non-const GetPointersForActive
        FloatM2D varM2DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        varM2DI.Resize(2, 4, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM2DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            double *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        FloatM2D varM2DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
        varM2DO.Resize(2, 4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            double *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM2DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DO, *s1));

        // non-const GetPointersForActive
        FloatM3D varM3DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        varM3DI.Resize(2, 2, 2, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM3DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            double *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        FloatM3D varM3DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
        varM3DO.Resize(2, 2, 2, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            double *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM3DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DO, *s1));

        // Check needed done for a single configuration
        varM1DO = UTL_VOID;
        CHECK_EQUAL(false, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO, true));
        CHECK_EQUAL(false, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO));
        FloatM varMx;
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varMx, true));
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varMx, false));
        FloatS varSx;
        CHECK_EQUAL(false, UTL_SV_Helpers::SetupMultisiteVariable(varSx, true));
        CHECK_EQUAL(false, UTL_SV_Helpers::SetupMultisiteVariable(varSx, false));
    }

    {
        IntM varM(2);
        varM[SITE_2] = 1;
        std::vector<int> arrM = UTL_SV_Helpers::GetSiteData(varM);
        CHECK_EQUAL(ActiveSites.GetLargestSite() + 1, arrM.size());
        if (arrM.size() > 1) {
            CHECK(arrM[NO_SITES] == UTL_VOID_VALUE);
            CHECK_EQUAL(2, arrM[SITE_1]);
            CHECK_EQUAL(1, arrM[SITE_2]);
        }

        IntM1D varM1D(4, 1);
        varM1D.SetValue(1, 2);
        varM1D.SetValue(2, 3);
        varM1D.SetValue(3, 4);
        IntM1D varM1D_2 = varM1D;		// cause a copy
        CHECK_EQUAL(2, utl_GetNumCopies(varM1D));
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D));
        CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
        SiteIter s1;
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            const int *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, start, end));
            if (start != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_EQUAL(ii + 1, start[ii]);
            }
     
            int *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
            if (ncstart != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_EQUAL(ii + 1, start[ii]);
            }
        }

        int num_active = ActiveSites.GetNumSites();
        const IntM1D varM1D_c(4);
        IntM1D varM1D_nc(4);
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D_nc));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));
            const int *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_c, *s1, start, end));
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));

            int *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_nc, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D_nc, *s1));
        }
        // const GetPointersForActive
        std::vector<const int *> pointers_c;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1D_c, pointers_c));
        CHECK_EQUAL(num_active + 1, pointers_c.size());		// indexed by site number so expect extra index for NO_SITES
        if (pointers_c.size() > num_active) {
            const int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK(pointers_c[*s1] != nullptr);
                if (pointers_c[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_c[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_c[*s1]);
                }
            }
        }

        // non-const GetPointersForActive
        IntM1D varM1DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        varM1DI.Resize(4, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM1DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        }
        std::vector<int *> pointers_nc_I;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        IntM1D varM1DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
        varM1DO.Resize(4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        std::vector<int *> pointers_nc_O;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM1DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DO, *s1));

        // non-const GetPointersForActive
        IntM2D varM2DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        varM2DI.Resize(2, 4, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM2DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        IntM2D varM2DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
        varM2DO.Resize(2, 4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM2DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DO, *s1));

        // non-const GetPointersForActive
        IntM3D varM3DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        varM3DI.Resize(2, 2, 2, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM3DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        IntM3D varM3DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
        varM3DO.Resize(2, 2, 2, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM3DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DO, *s1));

    }

    {
        UnsignedM varM(2);
        varM[SITE_2] = 1;
        std::vector<unsigned int> arrM = UTL_SV_Helpers::GetSiteData(varM);
        CHECK_EQUAL(ActiveSites.GetLargestSite() + 1, arrM.size());
        if (arrM.size() > 1) {
            CHECK(arrM[NO_SITES] == UTL_VOID_VALUE);
            CHECK_EQUAL(2, arrM[SITE_1]);
            CHECK_EQUAL(1, arrM[SITE_2]);
        }

        UnsignedM1D varM1D(4, 1);
        varM1D.SetValue(1, 2);
        varM1D.SetValue(2, 3);
        varM1D.SetValue(3, 4);
        UnsignedM1D varM1D_2 = varM1D;		// cause a copy
        CHECK_EQUAL(2, utl_GetNumCopies(varM1D));
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D));
        CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
        SiteIter s1;
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            const unsigned int *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, start, end));
            if (start != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_EQUAL(ii + 1, start[ii]);
            }
     
            unsigned int *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
            if (ncstart != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_EQUAL(ii + 1, start[ii]);
            }
        }

        int num_active = ActiveSites.GetNumSites();
        const UnsignedM1D varM1D_c(4);
        UnsignedM1D varM1D_nc(4);
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D_nc));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));
            const unsigned int *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_c, *s1, start, end));
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));

            unsigned int *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_nc, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D_nc, *s1));
        }
        // const GetPointersForActive
        std::vector<const unsigned int *> pointers_c;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1D_c, pointers_c));
        CHECK_EQUAL(num_active + 1, pointers_c.size());		// indexed by site number so expect extra index for NO_SITES
        if (pointers_c.size() > num_active) {
            const unsigned int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK(pointers_c[*s1] != nullptr);
                if (pointers_c[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_c[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_c[*s1]);
                }
            }
        }
        // non-const GetPointersForActive
        UnsignedM1D varM1DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        varM1DI.Resize(4, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM1DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        }
        std::vector<unsigned int *> pointers_nc_I;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            unsigned int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        UnsignedM1D varM1DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
        varM1DO.Resize(4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        std::vector<unsigned int *> pointers_nc_O;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            unsigned int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM1DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DO, *s1));

        // non-const GetPointersForActive
        UnsignedM2D varM2DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        varM2DI.Resize(2, 4, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM2DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            unsigned int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        UnsignedM2D varM2DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
        varM2DO.Resize(2, 4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            unsigned int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM2DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DO, *s1));

        // non-const GetPointersForActive
        UnsignedM3D varM3DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        varM3DI.Resize(2, 2, 2, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM3DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            unsigned int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        UnsignedM3D varM3DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
        varM3DO.Resize(2, 2, 2, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            unsigned int *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM3DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DO, *s1));

    }

    {
        TMResultM varM(TM_PASS);
        varM[SITE_2] = TM_FAIL;
        std::vector<TM_RESULT> arrM = UTL_SV_Helpers::GetSiteData(varM);
        CHECK_EQUAL(ActiveSites.GetLargestSite() + 1, arrM.size());
        if (arrM.size() > 1) {
            CHECK(arrM[NO_SITES] == TM_NOTEST);
            CHECK_EQUAL(TM_PASS, arrM[SITE_1]);
            CHECK_EQUAL(TM_FAIL, arrM[SITE_2]);
        }

        TMResultM1D varM1D(4, TM_PASS);
        varM1D.SetValue(1, TM_FAIL);
        varM1D.SetValue(2, TM_NOTEST);
        varM1D.SetValue(3, TM_PARAM_FAIL);
        TMResultM1D varM1D_2 = varM1D;		// cause a copy
        CHECK_EQUAL(2, utl_GetNumCopies(varM1D));
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D));
        CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
        SiteIter s1;
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            const TM_RESULT *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, start, end));
            if (start != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_EQUAL(TM_RESULT(ii), start[ii]);
            }
     
            TM_RESULT *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D));
            if (ncstart != nullptr) {
                for (int ii = 0; ii < 4; ii++)
                    CHECK_EQUAL(TM_RESULT(ii), start[ii]);
            }
        }

        int num_active = ActiveSites.GetNumSites();
        const TMResultM1D varM1D_c(4);
        TMResultM1D varM1D_nc(4);
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1D_nc));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));
            const TM_RESULT *start = nullptr, *end = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_c, *s1, start, end));
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1D_c, *s1));

            TM_RESULT *ncstart = nullptr, *ncend = nullptr;
            CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForSite(varM1D_nc, *s1, ncstart, ncend));
            CHECK_EQUAL(1, utl_GetNumCopies(varM1D_nc, *s1));
        }
        // const GetPointersForActive
        std::vector<const TM_RESULT *> pointers_c;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1D_c, pointers_c));
        CHECK_EQUAL(num_active + 1, pointers_c.size());		// indexed by site number so expect extra index for NO_SITES
        if (pointers_c.size() > num_active) {
            const TM_RESULT *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK(pointers_c[*s1] != nullptr);
                if (pointers_c[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_c[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_c[*s1]);
                }
            }
        }
        // non-const GetPointersForActive
        TMResultM1D varM1DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        varM1DI.Resize(4, SV_CONTENT_LOSE);			// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM1DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
        }
        std::vector<TM_RESULT *> pointers_nc_I;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            TM_RESULT *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        TMResultM1D varM1DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
        varM1DO.Resize(4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        std::vector<TM_RESULT *> pointers_nc_O;
        CHECK_EQUAL(4, UTL_SV_Helpers::GetPointersForActive(varM1DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            TM_RESULT *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM1DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM1DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM1DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM1DO, *s1));

        // non-const GetPointersForActive
        TMResultM2D varM2DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        varM2DI.Resize(2, 4, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM2DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            TM_RESULT *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        TMResultM2D varM2DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
        varM2DO.Resize(2, 4, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM2DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            TM_RESULT *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM2DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM2DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM2DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM2DO, *s1));

        // non-const GetPointersForActive
        TMResultM3D varM3DI;		// Input variable, want siteless behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DI, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        varM3DI.Resize(2, 2, 2, SV_CONTENT_LOSE);		// SV_CONTENT_LOSE force input configuration
        CHECK_EQUAL(1, utl_GetNumCopies(varM3DI));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
        }
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DI, pointers_nc_I));
        CHECK_EQUAL(num_active + 1, pointers_nc_I.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_I.size() > num_active) {
            TM_RESULT *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DI, *s1));
                CHECK(pointers_nc_I[*s1] != nullptr);
                if (pointers_nc_I[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_I[*s1];
                    else
                        CHECK_EQUAL(ref, pointers_nc_I[*s1]);
                }
            }
        }

        TMResultM3D varM3DO;		// Output variable, want multisite behavior
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
        varM3DO.Resize(2, 2, 2, SV_CONTENT_LOSE_NO_INIT);	// SV_CONTENT_LOSE_NO_INIT forces output configuration
        CHECK_EQUAL(8, UTL_SV_Helpers::GetPointersForActive(varM3DO, pointers_nc_O));
        CHECK_EQUAL(num_active + 1, pointers_nc_O.size());	// indexed by site number so expect extra index for NO_SITE
        if (pointers_nc_O.size() > num_active) {
            TM_RESULT *ref = nullptr;
            for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                CHECK_EQUAL(1, utl_GetNumCopies(varM3DO, *s1));
                CHECK(pointers_nc_O[*s1] != nullptr);
                if (pointers_nc_O[*s1] != nullptr) {
                    if (ref == nullptr)
                        ref = pointers_nc_O[*s1];
                    else
                        CHECK(ref != pointers_nc_O[*s1]);
                }
            }
        }
        // Force varM3DO to input configuration
        CHECK_EQUAL(true, UTL_SV_Helpers::SetupMultisiteVariable(varM3DO, true));
        for (s1 = ActiveSites.Begin(); !s1.End(); ++s1)
            CHECK_EQUAL(num_active, utl_GetNumCopies(varM3DO, *s1));

    }

}

FloatM MyAddFunc (FloatM a, FloatM b)
{
  return a+b;
}

template<class M, class S>
void VoidTest ()
{
    IMPORT_UT_CONTEXT();
    S s1(UTL_VOID);
    CHECK_EQUAL(false,s1.Valid());
    CHECK_EQUAL(UTL_VOID,s1);
    M m1(s1);
    CHECK_EQUAL(false,m1.Valid());
    CHECK_EQUAL(UTL_VOID,m1);
}
template<class T>
void PrintArr(const T & v)
{
    int dim2 = v.GetSize(2), dim1 = v.GetSize(1);
    cout << "S2D[" << dim2 << "][" << dim1 << "]:" << endl;
    for(int x = 0; x < dim2; ++x)
    {
        for(int y = 0; y < dim1; ++y)
        {
            cout << v[x][y] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

TEST(Resize)
{
    IntS2D s2d(2,2,1);

    for(int x = 0; x < s2d.GetSize(2); ++x)
        for(int y = 0; y < s2d.GetSize(1); ++y)
            s2d[x][y] = x*2+y + 1;

    {
        IntS2D s2d1(s2d);
        int checkArr[][2] = {{1,2},{3,4},{9,9}};
        IntS2D checkS2D = checkArr;
        s2d1.Resize(3,2,9,SV_CONTENT_KEEP);
        CHECK_EQUAL(checkS2D,s2d1);
    }

    {
        IntS2D s2d1(s2d);
        int checkArr[][3] = {{1,2,9},{3,4,9}};
        IntS2D checkS2D = checkArr;
        s2d1.Resize(2,3,9,SV_CONTENT_KEEP);
        CHECK_EQUAL(checkS2D,s2d1);
    }

    {
        IntS2D s2d1(s2d);
        int checkArr[][4] = {{1,2,9,9},{3,4,9,9},{9,9,9,9},{9,9,9,9}};
        IntS2D checkS2D = checkArr;
        s2d1.Resize(4,4,9,SV_CONTENT_KEEP);
        CHECK_EQUAL(checkS2D,s2d1);
    }
}

TEST(VOID)
{
    VoidTest<FloatM,FloatS>();
    VoidTest<FloatM1D,FloatS1D>();
    VoidTest<FloatM2D,FloatS2D>();
    VoidTest<FloatML,FloatSL>();

    VoidTest<IntM,IntS>();
    VoidTest<IntM1D,IntS1D>();
    VoidTest<IntM2D,IntS2D>();
    VoidTest<IntML,IntSL>();

    VoidTest<UnsignedM,UnsignedS>();
    VoidTest<UnsignedM1D,UnsignedS1D>();
    VoidTest<UnsignedM2D,UnsignedS2D>();
    VoidTest<UnsignedML,UnsignedSL>();

    VoidTest<StringM,StringS>();
    VoidTest<StringM1D,StringS1D>();
    VoidTest<StringM2D,StringS2D>();
    VoidTest<StringML,StringSL>();

    VoidTest<BoolM,BoolS>();
    VoidTest<BoolM1D,BoolS1D>();
    VoidTest<BoolM2D,BoolS2D>();

    VoidTest<EnumM<RegEnum>,EnumS<RegEnum> >();
    VoidTest<EnumM1D<RegEnum>,EnumS1D<RegEnum> >();
    VoidTest<EnumM2D<RegEnum>,EnumS2D<RegEnum> >();
    VoidTest<EnumML<RegEnum>,EnumSL<RegEnum> >();

    {
        FloatM1D m1d(10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m1d);
        FloatM2D m2d(10,10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m2d);
    }

    {
        IntM1D m1d(10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m1d);
        IntM2D m2d(10,10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m2d);
    }

    {
        UnsignedM1D m1d(10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m1d);
        UnsignedM2D m2d(10,10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m2d);
    }

    {
        StringM1D m1d(10,(StringS)UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m1d);
        StringM2D m2d(10,10,(StringS)UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m2d);
    }

    {
        BoolM1D m1d(10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m1d);
        BoolM2D m2d(10,10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m2d);
    }

    {
        EnumM1D<RegEnum> m1d(10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m1d);
        EnumM2D<RegEnum> m2d(10,10,UTL_VOID);
        CHECK_EQUAL(UTL_VOID,m2d);
    }

    {
        IntM m(UTL_VOID);
        IntM1D m1d(1, m);
        CHECK(!m1d.Valid());
        CHECK_EQUAL(UTL_VOID,m1d);
        IntM2D m2d(1, 1, m);
        CHECK(!m2d.Valid());
        CHECK_EQUAL(UTL_VOID,m2d);
    }

    {
        //IntM m;
        //m[SITE_1] = UTL_VOID;
        //CHECK(!m[SITE_1].Valid());
    }

    {
        IntM m(42);
        IntM1D m1d(1, m);
        CHECK(m1d.Valid());
        CHECK_EQUAL(42,m1d);
        IntM2D m2d(1, 1, m);
        CHECK(m2d.Valid());
        CHECK_EQUAL(42,m2d);
    }

    CHECK_EQUAL(UTL_VOID,IntS(UTL_VOID) + IntS(0));
    CHECK_EQUAL(UTL_VOID,IntS(0) + IntS(UTL_VOID));
    CHECK_EQUAL(UTL_VOID,MyAddFunc(UTL_VOID,1.0));
    CHECK_EQUAL(UTL_VOID,MyAddFunc(1.0,UTL_VOID));
    CHECK_EQUAL(2.0,MyAddFunc(1.0,1.0));
}

TEST(Splice)
{
    int arr[] = {1,2,3,4};
    int arr2[] = {1,1,2,4};
    int arr3[] = {2,3,3,4};

    IntS1D s1d(arr);
    CHECK_EQUAL(arr,s1d);

    s1d.Slice(1,2) = s1d.Slice(0,1);

    CHECK_EQUAL(arr2,s1d);

    s1d = arr;

    s1d.Slice(0,1) = s1d.Slice(1,2);

    CHECK_EQUAL(arr3,s1d);
}

TEST(Size)
{
    // These should output no errors
    IntM im1(10);
    IntM1D im1d1(0, 10);
    IntM1D im1d2(0, im1);
    IntM2D im2d1(0, 0, 10);
    IntM2D im2d2(0, 0, im1);
}

TEST(BasicVarTests)
{
    BasicVar v1;
    CHECK(v1.Valid() == false);
    BasicVar v2;
    CHECK(v2.Valid() == false);

    {
        BasicVar bv(UTL_VOID);
        FloatM1D m1d;
        BasicVar bv2 = m1d;
        bv2.LockType();
        bv2 = bv;
        CHECK(!bv2.Valid());
        CHECK_EQUAL(SV_FLOAT,bv2.GetType());
        CHECK_EQUAL(SV_ARRAY_M1D,bv2.GetConfig());
        bv2 = m1d;
        CHECK(bv2.Valid());
    }

    {
        IntS temp(30);
        v1 = temp;
        CHECK(v1.Valid());
        CHECK(temp.GetTypeLock() == true);
        CHECK(v1.GetTypeLock() == false);
        FloatS temp2(v1.GetFloatS());
        CHECK_EQUAL(SV_INT, v1.GetType());
        CHECK(temp2.Valid());
        CHECK(temp2 != UTL_VOID);
        CHECK(temp2.GetTypeLock() == true);
        
        FloatM m1(4.2);
        v1 = m1;
        CHECK_EQUAL(SV_FLOAT, v1.GetType());
        temp = v1.GetIntS();
        CHECK(temp.Valid() == false);
        CHECK(temp == UTL_VOID);
        CHECK(temp.GetTypeLock() == true);
    }

    {
        IntS i1 = 10;
        IntS i2 = 20;
        BasicVar v1 = i2;
        CHECK(v1.GetTypeLock() == false);
        i1 = v1.GetIntS();
        CHECK(i1.GetTypeLock() == true);

        i1.UnlockType();
        CHECK(i1.GetTypeLock() == true);
    }

    v1 = IntS(30);
    CHECK(v1.Valid());
    UnsignedS uv1 = v1.GetUnsignedS();
    CHECK(uv1.Valid());
    IntS iv1 = v1.GetIntS();
    CHECK(iv1.Valid());
    CHECK(iv1 == 30);
    iv1 += 10;
    CHECK(iv1 == 40);

    v2 = v1;
    CHECK(v2.Valid() == true);
    IntS iv2 = v2.GetIntS();
    CHECK(iv2 == 30);
    ++iv2;
    CHECK(iv2 == 31);
    CHECK(iv1 == 40);

    uv1 = 12;
    v1 = uv1;
    iv1 = 12;
    v2 = iv1;
    CHECK((v1 == v2) == false);
    CHECK(v1 != v2);
    iv2 = 13;
    v1 = iv2;
    CHECK((v1 == v2) == false);
    CHECK(v1 != v2);
    iv2 = 12;
    v1 = iv2;
    CHECK((v1 != v2) == false);
    CHECK(v1 == v2);
}

// ***************************************************************************** 
static bool stackFailure = false;

static void CheckStack1(UTL_MT_StackS &SStack)
{
    const int *cistart = NULL, *cistop = NULL;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_SCALAR_S)
     || (SStack.GetConst()  != true))
        stackFailure = true;

    const IntS &si1 = SStack.PopConstIntS();
    if (si1 != (SStack.GetSite() == 1 ? 20 : 40))
        stackFailure = true;

    if ((SStack.GetType()   != SV_FLOAT)
     || (SStack.GetConfig() != SV_ARRAY_S1D)
     || (SStack.GetConst()  != true))
        stackFailure = true;

    const FloatS1D &sf1 = SStack.PopConstFloatS1D();
    if (sf1 != 1.232)
        stackFailure = true;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_ARRAY_S2D)
     || (SStack.GetConst()  != true))
        stackFailure = true;

    const IntS2D &si2 = SStack.PopConstIntS2D();
    if (si2 != (SStack.GetSite() == 1 ? 15 : 17))
        stackFailure = true;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_ARRAY_S2D)
     || (SStack.GetConst()  != true))
        stackFailure = true;

    if ((SStack.PopConstInt(cistart, cistop) != true)
     || (cistart == NULL)
     || (cistop == NULL))
        stackFailure = true;

    if (SStack.GetSite() == 1)
    {
        if ((*cistart != 15) || (*(cistop-1) != 15))
            stackFailure = true;
    }
    else
    {
        if ((*cistart != 17) || (*(cistop-1) != 17))
            stackFailure = true;
    }
}


static void CheckStack2(UTL_MT_StackS &SStack)
{
    double *fstart = NULL, *fstop = NULL;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_SCALAR_S)
     || (SStack.GetConst()  != false))
        stackFailure = true;

	IntS &si1 = SStack.PopIntS();
    if (si1 != (SStack.GetSite() == 1 ? 20 : 40))
        stackFailure = true;

    if ((SStack.GetType()   != SV_FLOAT)
     || (SStack.GetConfig() != SV_ARRAY_S1D)
     || (SStack.GetConst()  != false)
     || (SStack.PopFloat(fstart, fstop) != true)
     || (fstart == NULL)
     || (fstop == NULL)
     || (*fstart != 1.232)
	 || (*(fstop - 1) != 1.232))
        stackFailure = true;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_ARRAY_S2D)
     || (SStack.GetConst()  != false))
        stackFailure = true;

	IntS2D &si2 = SStack.PopIntS2D();
    if (si2 != (SStack.GetSite() == 1 ? 15 : 17))
        stackFailure = true;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_ARRAY_S2D)
     || (SStack.GetConst()  != false))
        stackFailure = true;

	IntS2D &si3 = SStack.PopIntS2D();
    if (si3 != (SStack.GetSite() == 1 ? 15 : 17))
        stackFailure = true;
}


static void CheckStack3(UTL_MT_StackS &SStack)
{
    const int *cistart = NULL, *cistop = NULL;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_SCALAR_S)
     || (SStack.GetConst()  != true))
        stackFailure = true;

	const IntS &si1 = SStack.PopConstIntS();

    if ((SStack.GetType()   != SV_FLOAT)
     || (SStack.GetConfig() != SV_ARRAY_S1D)
     || (SStack.GetConst()  != true))
        stackFailure = true;

	const FloatS1D &sf1 = SStack.PopConstFloatS1D();

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_ARRAY_S2D)
     || (SStack.GetConst()  != true))
        stackFailure = true;

	const IntS2D &si2 = SStack.PopConstIntS2D();

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_ARRAY_S2D)
     || (SStack.GetConst()  != true)
     || (SStack.PopConstInt(cistart, cistop) != true))
        stackFailure = true;

    if ((SStack.GetType()   != SV_INT)
     || (SStack.GetConfig() != SV_LIST_S)
     || (SStack.GetConst()  != true))
        stackFailure = true;

	const IntSL &sil1 = SStack.PopConstIntSL();
}


static const utl_BasicVar *GetInternal(const BasicVar &ot)
{
    return UTL_SV_Helpers::GetPointer(ot);
}


TEST(MTTests)
{
    IntM i1(20);
    i1[SITE_2] = 40;
    FloatS1D f1(8, 1.232);
    IntM2D i2(4, 8, 15);
    i2[SITE_2] = 17;
    IntM2D i3 = i2;
    CHECK(GetInternal(i3) == GetInternal(i2));

    UTL_MT_Stack sp1;
    sp1.Push(i1, true);
    sp1.Push(f1, true);
    sp1.Push(i2, true);
    sp1.Push(i3, true);
    UTL_MT_Execute(CheckStack1, sp1);

    CHECK(stackFailure == false);
    CHECK(GetInternal(i3) == GetInternal(i2));

    sp1.Push(i1);
    sp1.Push(f1);
    sp1.Push(i2);
    sp1.Push(i3);
    UTL_MT_Execute(CheckStack2, sp1);
    CHECK(stackFailure == false);

    IntML il1(20, 103);

    sp1.Push(i1, true);
    sp1.Push(f1, true);
    sp1.Push(i2, true);
    sp1.Push(i3, true);
    sp1.Push(il1, true);
    UTL_MT_Execute(CheckStack3, sp1);
    CHECK(stackFailure == false);
}


template<class SV, class M, class ST>
void TestMComparison(const SV & sv1, M m1, const ST & lt, const ST & eq, const ST & gt)
{
    IMPORT_UT_CONTEXT();

    CHECK((sv1 >= m1) == true);
    CHECK((sv1 <= m1) == true);
    CHECK((sv1 == m1) == true);
    CHECK((sv1 != m1) == false);
    CHECK((sv1 >  m1) == false);
    CHECK((sv1 <  m1) == false);
    CHECK((sv1.AnyEqual(m1))            == true);
    CHECK((sv1.AllNotEqual(m1))         == false);
    CHECK((sv1.AnyLess(m1))             == false);
    CHECK((sv1.AnyLessOrEqual(m1))      == true);
    CHECK((sv1.AnyGreater(m1))          == false);
    CHECK((sv1.AnyGreaterOrEqual(m1))   == true);

    sv1.Equal(m1);
    sv1.NotEqual(m1);
    sv1.Less(m1);
    sv1.LessOrEqual(m1);
    sv1.Greater(m1);
    sv1.GreaterOrEqual(m1);

    m1 = lt;

    CHECK((sv1 >= m1) == true);
    CHECK((sv1 <= m1) == false);
    CHECK((sv1 == m1) == false);
    CHECK((sv1 != m1) == true);
    CHECK((sv1 >  m1) == true);
    CHECK((sv1 <  m1) == false);
    CHECK((sv1.AnyEqual(m1))            == false);
    CHECK((sv1.AllNotEqual(m1))         == true);
    CHECK((sv1.AnyLess(m1))             == false);
    CHECK((sv1.AnyLessOrEqual(m1))      == false);
    CHECK((sv1.AnyGreater(m1))          == true);
    CHECK((sv1.AnyGreaterOrEqual(m1))   == true);

    sv1.Equal(m1);
    sv1.NotEqual(m1);
    sv1.Less(m1);
    sv1.LessOrEqual(m1);
    sv1.Greater(m1);
    sv1.GreaterOrEqual(m1);

    m1 = gt;

    CHECK((sv1 >= m1) == false);
    CHECK((sv1 <= m1) == true);
    CHECK((sv1 == m1) == false);
    CHECK((sv1 != m1) == true);
    CHECK((sv1 >  m1) == false);
    CHECK((sv1 <  m1) == true);
    CHECK((sv1.AnyEqual(m1))            == false);
    CHECK((sv1.AllNotEqual(m1))         == true);
    CHECK((sv1.AnyLess(m1))             == true);
    CHECK((sv1.AnyLessOrEqual(m1))      == true);
    CHECK((sv1.AnyGreater(m1))          == false);
    CHECK((sv1.AnyGreaterOrEqual(m1))   == false);

    sv1.Equal(m1);
    sv1.NotEqual(m1);
    sv1.Less(m1);
    sv1.LessOrEqual(m1);
    sv1.Greater(m1);
    sv1.GreaterOrEqual(m1);

    m1[SITE_1] = lt;
    m1[SITE_2] = eq;

    CHECK((sv1 >= m1) == true);
    CHECK((sv1 <= m1) == false);
    CHECK((sv1 == m1) == false);
    CHECK((sv1 != m1) == true);
    CHECK((sv1 >  m1) == false);
    CHECK((sv1 <  m1) == false);
    CHECK((sv1.AnyEqual(m1))            == true);
    CHECK((sv1.AllNotEqual(m1))         == false);
    CHECK((sv1.AnyLess(m1))             == false);
    CHECK((sv1.AnyLessOrEqual(m1))      == true);
    CHECK((sv1.AnyGreater(m1))          == true);
    CHECK((sv1.AnyGreaterOrEqual(m1))   == true);

    sv1.Equal(m1);
    sv1.NotEqual(m1);
    sv1.Less(m1);
    sv1.LessOrEqual(m1);
    sv1.Greater(m1);
    sv1.GreaterOrEqual(m1);

    m1[SITE_1] = eq;
    m1[SITE_2] = gt;

    CHECK((sv1 >= m1) == false);
    CHECK((sv1 <= m1) == true);
    CHECK((sv1 == m1) == false);
    CHECK((sv1 != m1) == true);
    CHECK((sv1 >  m1) == false);
    CHECK((sv1 <  m1) == false);
    CHECK((sv1.AnyEqual(m1))            == true);
    CHECK((sv1.AllNotEqual(m1))         == false);
    CHECK((sv1.AnyLess(m1))             == true);
    CHECK((sv1.AnyLessOrEqual(m1))      == true);
    CHECK((sv1.AnyGreater(m1))          == false);
    CHECK((sv1.AnyGreaterOrEqual(m1))   == true);

    sv1.Equal(m1);
    sv1.NotEqual(m1);
    sv1.Less(m1);
    sv1.LessOrEqual(m1);
    sv1.Greater(m1);
    sv1.GreaterOrEqual(m1);
}

template<class M1D, class M, class ST>
void TestM1DComparison(const ST & lt, const ST & eq, const ST & gt)
{
    IMPORT_UT_CONTEXT();

    M1D m1d1(10,eq);
    M   m1(eq);

    TestMComparison<M1D,M>(m1d1,m1,lt,eq,gt);
}

template<class M2D, class M, class ST>
void TestM2DComparison(const ST & lt, const ST & eq, const ST & gt)
{
    IMPORT_UT_CONTEXT();

    M2D m2d1(10,10,eq);
    M   m1(eq);

    TestMComparison<M2D,M>(m2d1,m1,lt,eq,gt);
}


template<class SV, class M, class ST>
void TestMComparisonEQ(const SV & sv1, M m1, const ST & eq, const ST & neq)
{
    IMPORT_UT_CONTEXT();

    CHECK((sv1 == m1) == true);
    CHECK((sv1 != m1) == false);
    CHECK((sv1.AnyEqual(m1))            == true);
    CHECK((sv1.AllNotEqual(m1))         == false);

    m1 = neq;

    CHECK((sv1 == m1) == false);
    CHECK((sv1 != m1) == true);
    CHECK((sv1.AnyEqual(m1))            == false);
    CHECK((sv1.AllNotEqual(m1))         == true);

    m1[SITE_1] = eq;

    CHECK((sv1 == m1) == false);
    CHECK((sv1 != m1) == true);
    CHECK((sv1.AnyEqual(m1))            == true);
    CHECK((sv1.AllNotEqual(m1))         == false);
}

TEST(MCompTest)
{
    TestM1DComparison<IntM1D,IntM,int>(32,42,64);
    TestM2DComparison<IntM2D,IntM,int>(32,42,64);

    TestM1DComparison<UnsignedM1D,UnsignedM,unsigned>(32,42,64);
    TestM2DComparison<UnsignedM2D,UnsignedM,unsigned>(32,42,64);

    TestM1DComparison<FloatM1D,FloatM,double>(32,42,64);
    TestM2DComparison<FloatM2D,FloatM,double>(32,42,64);

    TestM1DComparison<StringM1D,StringM,StringS>("a","b","c");
    TestM2DComparison<StringM2D,StringM,StringS>("a","b","c");

    TestM1DComparison<RegEnumM1D,RegEnumM,RegEnum>(RE_LOW,RE_MEDIUM,RE_HIGH);
    TestM2DComparison<RegEnumM2D,RegEnumM,RegEnum>(RE_LOW,RE_MEDIUM,RE_HIGH);

    BoolM1D bm1d(10,true);
    BoolM2D bm2d(10,10,true);
    BoolM bm1(true);

    TestMComparisonEQ<BoolM1D,BoolM,bool>(bm1d,bm1,true,false);
    TestMComparisonEQ<BoolM2D,BoolM,bool>(bm2d,bm1,true,false);
}

// ***************************************************************************** 

template<class M,class S>
void TestSingleValueSVs()
{
    IMPORT_UT_CONTEXT();
    M m1(5),m2(3);
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(5,m1.GetScalarValue());

    m1[SITE_1] = 4;
    CHECK_EQUAL(SV_SCALAR_M,m1.GetDataConfig());

    S s1 = 10;
    m1 = s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(10,m1.GetScalarValue());

    m1 += 5;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(15,m1.GetScalarValue());

    m1 -= m2;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(12,m1.GetScalarValue());

    m1 /= m2;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(4,m1.GetScalarValue());

    m1 = 9;

    m1 *= s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(90,m1.GetScalarValue());

    m1 += s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(100,m1.GetScalarValue());

    m1 /= s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(10,m1.GetScalarValue());

    m1 -= s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(0,m1.GetScalarValue());
}

TEST(SingleValue)
{
    TestSingleValueSVs<IntM,IntS>();
    TestSingleValueSVs<FloatM,FloatS>();
    TestSingleValueSVs<UnsignedM,UnsignedS>();

    BoolM m1(true),m2(false);
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,m2.GetDataConfig());
    CHECK_EQUAL(true,m1.GetScalarValue());
    CHECK_EQUAL(false,m2.GetScalarValue());

    m1[SITE_1] = true;
    CHECK_EQUAL(SV_SCALAR_M,m1.GetDataConfig());

    BoolS s1 = false;
    m1 = s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(false,m1.GetScalarValue());

    m1 |= true;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(true,m1.GetScalarValue());

    m1 |= s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(true,m1.GetScalarValue());

    m1 &= s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(false,m1.GetScalarValue());

    m1 ^= true;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(true,m1.GetScalarValue());

    m1 &= s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(false,m1.GetScalarValue());

    m1 = s1 = true;

    m1 ^= s1;
    CHECK_EQUAL(SV_SCALAR_S,m1.GetDataConfig());
    CHECK_EQUAL(false,m1.GetScalarValue());

    IntML iml1(10,12);
    CHECK_EQUAL(SV_SCALAR_S,iml1.GetDataConfig());
    CHECK_EQUAL(12,iml1.GetScalarValue());

    iml1[SITE_1] = 42;
    CHECK_EQUAL(SV_LIST_M,iml1.GetDataConfig());

    CHECK_EQUAL(SV_SCALAR_S,iml1[SITE_1].GetDataConfig());
    CHECK_EQUAL(42,iml1[SITE_1].GetScalarValue());

    IntSL isl1(10,12);
    CHECK_EQUAL(SV_SCALAR_S,isl1.GetDataConfig());
    CHECK_EQUAL(12,isl1.GetScalarValue());

    isl1[0] = 42;
    CHECK_EQUAL(SV_LIST_S,isl1.GetDataConfig());

    UnsignedML uml1(10,12);
    CHECK_EQUAL(SV_SCALAR_S,uml1.GetDataConfig());
    CHECK_EQUAL(12,uml1.GetScalarValue());

    uml1[SITE_1] = 42;
    CHECK_EQUAL(SV_LIST_M,uml1.GetDataConfig());

    CHECK_EQUAL(SV_SCALAR_S,uml1[SITE_1].GetDataConfig());
    CHECK_EQUAL(42,uml1[SITE_1].GetScalarValue());

    UnsignedSL usl1(10,12);
    CHECK_EQUAL(SV_SCALAR_S,usl1.GetDataConfig());
    CHECK_EQUAL(12,usl1.GetScalarValue());

    usl1[0] = 42;
    CHECK_EQUAL(SV_LIST_S,usl1.GetDataConfig());

    FloatML fml1(10,12);
    CHECK_EQUAL(SV_SCALAR_S,fml1.GetDataConfig());
    CHECK_EQUAL(12,fml1.GetScalarValue());

    fml1[SITE_1] = 42;
    CHECK_EQUAL(SV_LIST_M,fml1.GetDataConfig());

    CHECK_EQUAL(SV_SCALAR_S,fml1[SITE_1].GetDataConfig());
    CHECK_EQUAL(42,fml1[SITE_1].GetScalarValue());

    FloatSL fsl1(10,12);
    CHECK_EQUAL(SV_SCALAR_S,fsl1.GetDataConfig());
    CHECK_EQUAL(12,fsl1.GetScalarValue());

    fsl1[0] = 42;
    CHECK_EQUAL(SV_LIST_S,fsl1.GetDataConfig());


    IntM im1(42);
    IntM1D im1d1(10,im1);
    IntM2D im2d1(10,10,im1);
    CHECK_EQUAL(SV_SCALAR_S,im1.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,im1d1.GetDataConfig());
    CHECK_EQUAL(SV_SCALAR_S,im2d1.GetDataConfig());

}

// ***************************************************************************** 

TEST(SVOperatorTest)
{
    IntS IS = 5;
    IntM IM(5);
    UnsignedS US = 5;
    UnsignedM UM(5);
    FloatS FS = 5;
    FloatM FM(5);

    IntS IS_res;
    IntM IM_res;
    UnsignedS US_res;
    UnsignedM UM_res;
    FloatS FS_res;
    FloatM FM_res;
    
    IM_res = IM / IS;
    IM_res = IS / IM;
    
    FS_res = FS / IS;
    
    FM_res = IS / FS;
    FM_res = FS / IS;
    FM_res = IM / IS;
    FM_res = FM / IM;
    FM_res = FS / IM;
    FM_res = FM / FS;

    // INT/UNSIGNED OPS

    // int op IS
    IS_res = (int)5 + IS; CHECK_EQUAL(10,IS_res);
    IS_res = (int)5 - IS; CHECK_EQUAL(0 ,IS_res);
    IS_res = (int)5 * IS; CHECK_EQUAL(25,IS_res);
    IS_res = (int)5 / IS; CHECK_EQUAL(1 ,IS_res);

    // int op IM
    IM_res = (int)5 + IM; CHECK_EQUAL(10,IM_res);
    IM_res = (int)5 - IM; CHECK_EQUAL(0 ,IM_res);
    IM_res = (int)5 * IM; CHECK_EQUAL(25,IM_res);
    IM_res = (int)5 / IM; CHECK_EQUAL(1 ,IM_res);

    // int op US
    IS_res = (int)5 + US; CHECK_EQUAL(10,IS_res);
    IS_res = (int)5 - US; CHECK_EQUAL(0 ,IS_res);
    IS_res = (int)5 * US; CHECK_EQUAL(25,IS_res);
    IS_res = (int)5 / US; CHECK_EQUAL(1 ,IS_res);

    // int op UM
    IM_res = (int)5 + UM; CHECK_EQUAL(10,IM_res);
    IM_res = (int)5 - UM; CHECK_EQUAL(0 ,IM_res);
    IM_res = (int)5 * UM; CHECK_EQUAL(25,IM_res);
    IM_res = (int)5 / UM; CHECK_EQUAL(1 ,IM_res);

    // unsigned op IS
    IS_res = (unsigned)5 + IS; CHECK_EQUAL(10,IS_res);
    IS_res = (unsigned)5 - IS; CHECK_EQUAL(0 ,IS_res);
    IS_res = (unsigned)5 * IS; CHECK_EQUAL(25,IS_res);
    IS_res = (unsigned)5 / IS; CHECK_EQUAL(1 ,IS_res);

    // unsigned op IM
    IM_res = (unsigned)5 + IM; CHECK_EQUAL(10,IM_res);
    IM_res = (unsigned)5 - IM; CHECK_EQUAL(0 ,IM_res);
    IM_res = (unsigned)5 * IM; CHECK_EQUAL(25,IM_res);
    IM_res = (unsigned)5 / IM; CHECK_EQUAL(1 ,IM_res);

    // unsigned op US
    US_res = (unsigned)5 + US; CHECK_EQUAL(10,US_res);
    US_res = (unsigned)5 - US; CHECK_EQUAL(0 ,US_res);
    US_res = (unsigned)5 * US; CHECK_EQUAL(25,US_res);
    US_res = (unsigned)5 / US; CHECK_EQUAL(1 ,US_res);

    // unsigned op UM
    UM_res = (unsigned)5 + UM; CHECK_EQUAL(10,UM_res);
    UM_res = (unsigned)5 - UM; CHECK_EQUAL(0 ,UM_res);
    UM_res = (unsigned)5 * UM; CHECK_EQUAL(25,UM_res);
    UM_res = (unsigned)5 / UM; CHECK_EQUAL(1 ,UM_res);

    // IS op int
    IS_res = IS + (int)5; CHECK_EQUAL(10,IS_res);
    IS_res = IS - (int)5; CHECK_EQUAL(0 ,IS_res);
    IS_res = IS * (int)5; CHECK_EQUAL(25,IS_res);
    IS_res = IS / (int)5; CHECK_EQUAL(1 ,IS_res);
    IS_res = IS % (int)5; CHECK_EQUAL(0 ,IS_res);

    // IM op int
    IM_res = IM + (int)5; CHECK_EQUAL(10,IM_res);
    IM_res = IM - (int)5; CHECK_EQUAL(0 ,IM_res);
    IM_res = IM * (int)5; CHECK_EQUAL(25,IM_res);
    IM_res = IM / (int)5; CHECK_EQUAL(1 ,IM_res);
    IM_res = IM % (int)5; CHECK_EQUAL(0 ,IM_res);

    // IS op unsigned
    IS_res = IS + (unsigned)5; CHECK_EQUAL(10,IS_res);
    IS_res = IS - (unsigned)5; CHECK_EQUAL(0 ,IS_res);
    IS_res = IS * (unsigned)5; CHECK_EQUAL(25,IS_res);
    IS_res = IS / (unsigned)5; CHECK_EQUAL(1 ,IS_res);
    IS_res = IS % (unsigned)5; CHECK_EQUAL(0 ,IS_res);

    // US op int
    IS_res = US + (int)5; CHECK_EQUAL(10,IS_res);
    IS_res = US - (int)5; CHECK_EQUAL(0 ,IS_res);
    IS_res = US * (int)5; CHECK_EQUAL(25,IS_res);
    IS_res = US / (int)5; CHECK_EQUAL(1 ,IS_res);
    IS_res = US % (int)5; CHECK_EQUAL(0 ,IS_res);

    // UM op int
    IM_res = UM + (int)5; CHECK_EQUAL(10,IM_res);
    IM_res = UM - (int)5; CHECK_EQUAL(0 ,IM_res);
    IM_res = UM * (int)5; CHECK_EQUAL(25,IM_res);
    IM_res = UM / (int)5; CHECK_EQUAL(1 ,IM_res);
    IM_res = UM % (int)5; CHECK_EQUAL(0 ,IM_res);

    // US op unsigned
    US_res = US + (unsigned)5; CHECK_EQUAL(10,US_res);
    US_res = US - (unsigned)5; CHECK_EQUAL(0 ,US_res);
    US_res = US * (unsigned)5; CHECK_EQUAL(25,US_res);
    US_res = US / (unsigned)5; CHECK_EQUAL(1 ,US_res);
    US_res = US % (unsigned)5; CHECK_EQUAL(0 ,US_res);

    // UM op unsigned
    UM_res = UM + (unsigned)5; CHECK_EQUAL(10,UM_res);
    UM_res = UM - (unsigned)5; CHECK_EQUAL(0 ,UM_res);
    UM_res = UM * (unsigned)5; CHECK_EQUAL(25,UM_res);
    UM_res = UM / (unsigned)5; CHECK_EQUAL(1 ,UM_res);
    UM_res = UM % (unsigned)5; CHECK_EQUAL(0 ,UM_res);

    // IS op IM
    IM_res = IS + IM; CHECK_EQUAL(10,IM_res);
    IM_res = IS - IM; CHECK_EQUAL(0 ,IM_res);
    IM_res = IS * IM; CHECK_EQUAL(25,IM_res);
    IM_res = IS / IM; CHECK_EQUAL(1 ,IM_res);
    IM_res = IS % IM; CHECK_EQUAL(0 ,IM_res);

    // US op IS
    IS_res = US + IS; CHECK_EQUAL(10,IS_res);
    IS_res = US - IS; CHECK_EQUAL(0 ,IS_res);
    IS_res = US * IS; CHECK_EQUAL(25,IS_res);
    IS_res = US / IS; CHECK_EQUAL(1 ,IS_res);
    IS_res = US % IS; CHECK_EQUAL(0 ,IS_res);
    
    // IS op US
    IS_res = IS + US; CHECK_EQUAL(10,IS_res);
    IS_res = IS - US; CHECK_EQUAL(0 ,IS_res);
    IS_res = IS * US; CHECK_EQUAL(25,IS_res);
    IS_res = IS / US; CHECK_EQUAL(1 ,IS_res);
    IS_res = IS % US; CHECK_EQUAL(0 ,IS_res);

    // US op IM
    IM_res = US + IM; CHECK_EQUAL(10,IM_res);
    IM_res = US - IM; CHECK_EQUAL(0 ,IM_res);
    IM_res = US * IM; CHECK_EQUAL(25,IM_res);
    IM_res = US / IM; CHECK_EQUAL(1 ,IM_res);
    IM_res = US % IM; CHECK_EQUAL(0 ,IM_res);

    // IM op US
    IM_res = IM + US; CHECK_EQUAL(10,IM_res);
    IM_res = IM - US; CHECK_EQUAL(0 ,IM_res);
    IM_res = IM * US; CHECK_EQUAL(25,IM_res);
    IM_res = IM / US; CHECK_EQUAL(1 ,IM_res);
    IM_res = IM % US; CHECK_EQUAL(0 ,IM_res);

    // UM op IM
    IM_res = UM + IM; CHECK_EQUAL(10,IM_res);
    IM_res = UM - IM; CHECK_EQUAL(0 ,IM_res);
    IM_res = UM * IM; CHECK_EQUAL(25,IM_res);
    IM_res = UM / IM; CHECK_EQUAL(1 ,IM_res);
    IM_res = UM % IM; CHECK_EQUAL(0 ,IM_res);

    // IM op UM
    IM_res = IM + UM; CHECK_EQUAL(10,IM_res);
    IM_res = IM - UM; CHECK_EQUAL(0 ,IM_res);
    IM_res = IM * UM; CHECK_EQUAL(25,IM_res);
    IM_res = IM / UM; CHECK_EQUAL(1 ,IM_res);
    IM_res = IM % UM; CHECK_EQUAL(0 ,IM_res);

    // FLOAT OPS

    // double op FS
    FS_res = (double)5.0 + FS; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = (double)5.0 - FS; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = (double)5.0 * FS; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = (double)5.0 / FS; CHECK_CLOSE(1 ,FS_res, 0.001);

    // double op FM
    FM_res = (double)5.0 + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = (double)5.0 - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = (double)5.0 * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = (double)5.0 / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // double op IS
    FS_res = (double)5.0 + IS; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = (double)5.0 - IS; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = (double)5.0 * IS; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = (double)5.0 / IS; CHECK_CLOSE(1 ,FS_res, 0.001);

    // double op IM
    FM_res = (double)5.0 + IM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = (double)5.0 - IM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = (double)5.0 * IM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = (double)5.0 / IM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // double op US
    FS_res = (double)5.0 + US; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = (double)5.0 - US; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = (double)5.0 * US; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = (double)5.0 / US; CHECK_CLOSE(1 ,FS_res, 0.001);

    // double op UM
    FM_res = (double)5.0 + UM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = (double)5.0 - UM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = (double)5.0 * UM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = (double)5.0 / UM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // int op FS
    FS_res = (int)5 + FS; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = (int)5 - FS; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = (int)5 * FS; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = (int)5 / FS; CHECK_CLOSE(1 ,FS_res, 0.001);

    // int op FM
    FM_res = (int)5 + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = (int)5 - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = (int)5 * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = (int)5 / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // FS op int
    FS_res = FS + (int)5; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = FS - (int)5; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = FS * (int)5; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = FS / (int)5; CHECK_CLOSE(1 ,FS_res, 0.001);

    // FM op int
    FM_res = FM + (int)5; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FM - (int)5; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FM * (int)5; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FM / (int)5; CHECK_CLOSE(1 ,FM_res, 0.001);

    // unsigned op FS
    FS_res = (unsigned)5 + FS; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = (unsigned)5 - FS; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = (unsigned)5 * FS; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = (unsigned)5 / FS; CHECK_CLOSE(1 ,FS_res, 0.001);

    // unsigned op FM
    FM_res = (unsigned)5 + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = (unsigned)5 - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = (unsigned)5 * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = (unsigned)5 / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // FS op FM
    FM_res = FS + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FS - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FS * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FS / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // US op FM
    FM_res = US + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = US - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = US * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = US / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // FS op US
    FS_res = FS + US; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = FS - US; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = FS * US; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = FS / US; CHECK_CLOSE(1 ,FS_res, 0.001);

    // FS op UM
    FM_res = FS + UM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FS - UM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FS * UM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FS / UM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // IS op FS
    FS_res = IS + FS; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = IS - FS; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = IS * FS; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = IS / FS; CHECK_CLOSE(1 ,FS_res, 0.001);

    // FS op IS
    FS_res = FS + IS; CHECK_CLOSE(10,FS_res, 0.001);
    FS_res = FS - IS; CHECK_CLOSE(0 ,FS_res, 0.001);
    FS_res = FS * IS; CHECK_CLOSE(25,FS_res, 0.001);
    FS_res = FS / IS; CHECK_CLOSE(1 ,FS_res, 0.001);

    // FS op IM
    FM_res = FS + IM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FS - IM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FS * IM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FS / IM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // US op FM
    FM_res = US + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = US - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = US * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = US / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // FM op US
    FM_res = FM + US; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FM - US; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FM * US; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FM / US; CHECK_CLOSE(1 ,FM_res, 0.001);

    // IS op FM
    FM_res = IS + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = IS - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = IS * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = IS / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // FM op IS
    FM_res = FM + IS; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FM - IS; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FM * IS; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FM / IS; CHECK_CLOSE(1 ,FM_res, 0.001);

    // UM op FM
    FM_res = UM + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = UM - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = UM * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = UM / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // FM op UM
    FM_res = FM + UM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FM - UM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FM * UM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FM / UM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // IM op FM
    FM_res = IM + FM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = IM - FM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = IM * FM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = IM / FM; CHECK_CLOSE(1 ,FM_res, 0.001);

    // FM op IM
    FM_res = FM + IM; CHECK_CLOSE(10,FM_res, 0.001);
    FM_res = FM - IM; CHECK_CLOSE(0 ,FM_res, 0.001);
    FM_res = FM * IM; CHECK_CLOSE(25,FM_res, 0.001);
    FM_res = FM / IM; CHECK_CLOSE(1 ,FM_res, 0.001);
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 100;
    IntS1D s1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
        s1d1[ii] = ii;

    for(int ii = 0; ii < ARR_DIM1; ++ii)
        CHECK_EQUAL(ii,s1d1[ii]);

    for(int oi = 0; oi < 50; ++oi)
    {
        s1d1.SetOffset(oi);
        for(int ii = 0; ii < 50; ++ii)
            CHECK_EQUAL(oi+ii,s1d1[ii]);
    }

    IntS1D s1d2(0);
    CHECK_EQUAL(0, s1d2.GetOffset());
}
#endif

// ***************************************************************************** 

extern int *UTL_GetInternalMemory(IntS1D &var, int &num_elements);
extern const int *UTL_GetInternalMemory(const IntS1D &var, int &num_elements);
extern int *UTL_GetInternalMemory(IntS2D &var, int &num_elements);
extern const int *UTL_GetInternalMemory(const IntS2D &var, int &num_elements);
extern unsigned *UTL_GetInternalMemory(UnsignedS1D &var, int &num_elements);
extern const unsigned *UTL_GetInternalMemory(const UnsignedS1D &var, int &num_elements);
extern unsigned *UTL_GetInternalMemory(UnsignedS2D &var, int &num_elements);
extern const unsigned *UTL_GetInternalMemory(const UnsignedS2D &var, int &num_elements);
extern double *UTL_GetInternalMemory(FloatS1D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatS1D &var, int &num_elements);
extern double *UTL_GetInternalMemory(FloatS2D &var, int &num_elements);
extern const double *UTL_GetInternalMemory(const FloatS2D &var, int &num_elements);

TEST(SVBackDoorTests)
{
    IntS1D vi1d(20, 21);
    const IntS1D vic1d(30, 22);
    IntS2D vi2d(5, 4, 23);
    const IntS2D vic2d(5, 6, 24);

    int size = 0;
    int *vi1 = UTL_GetInternalMemory(vi1d, size);
    CHECK(vi1 != NULL);
    CHECK(size == 20);
    CHECK(vi1[0] == 21);
    const int *vic1 = UTL_GetInternalMemory(vic1d, size);
    CHECK(vic1 != NULL);
    CHECK(size == 30);
    CHECK(vic1[0] == 22);
    vi1 = UTL_GetInternalMemory(vi2d, size);
    CHECK(vi1 != NULL);
    CHECK(size == 20);
    CHECK(vi1[0] == 23);
    vic1 = UTL_GetInternalMemory(vic2d, size);
    CHECK(vic1 != NULL);
    CHECK(size == 30);
    CHECK(vic1[0] == 24);

    UnsignedS1D vu1d(20, 21);
    const UnsignedS1D vuc1d(30, 22);
    UnsignedS2D vu2d(5, 4, 23);
    const UnsignedS2D vuc2d(5, 6, 24);

    unsigned *vu1 = UTL_GetInternalMemory(vu1d, size);
    CHECK(vu1 != NULL);
    CHECK(size == 20);
    CHECK(vu1[0] == 21);
    const unsigned *vuc1 = UTL_GetInternalMemory(vuc1d, size);
    CHECK(vuc1 != NULL);
    CHECK(size == 30);
    CHECK(vuc1[0] == 22);
    vu1 = UTL_GetInternalMemory(vu2d, size);
    CHECK(vu1 != NULL);
    CHECK(size == 20);
    CHECK(vu1[0] == 23);
    vuc1 = UTL_GetInternalMemory(vuc2d, size);
    CHECK(vuc1 != NULL);
    CHECK(size == 30);
    CHECK(vuc1[0] == 24);

    FloatS1D vf1d(20, 21.0);
    const FloatS1D vfc1d(30, 22.0);
    FloatS2D vf2d(5, 4, 23.0);
    const FloatS2D vfc2d(5, 6, 24.0);

    double *vf1 = UTL_GetInternalMemory(vf1d, size);
    CHECK(vf1 != NULL);
    CHECK(size == 20.0);
    CHECK(vf1[0] == 21);
    const double *vfc1 = UTL_GetInternalMemory(vfc1d, size);
    CHECK(vfc1 != NULL);
    CHECK(size == 30);
    CHECK(vfc1[0] == 22.0);
    vf1 = UTL_GetInternalMemory(vf2d, size);
    CHECK(vf1 != NULL);
    CHECK(size == 20);
    CHECK(vf1[0] == 23.0);
    vfc1 = UTL_GetInternalMemory(vfc2d, size);
    CHECK(vfc1 != NULL);
    CHECK(size == 30);
    CHECK(vfc1[0] == 24.0);
}

// ***************************************************************************** 

// These tests are to make sure GetPointers methods on utl_BasicVar work


template<class T> struct FixEnumType { typedef T type; };

template<class T> struct FixEnumType<UTL::EnumS<T> > { typedef UTL::BasicEnumS type; };
template<class T> struct FixEnumType<UTL::EnumS1D<T> > { typedef UTL::BasicEnumS1D type; };
template<class T> struct FixEnumType<UTL::EnumS2D<T> > { typedef UTL::BasicEnumS2D type; };
template<class T> struct FixEnumType<UTL::EnumS3D<T> > { typedef UTL::BasicEnumS3D type; };
template<class T> struct FixEnumType<UTL::EnumSL<T> > { typedef UTL::BasicEnumSL type; };
template<class T> struct FixEnumType<UTL::EnumM<T> > { typedef UTL::BasicEnumM type; };
template<class T> struct FixEnumType<UTL::EnumM1D<T> > { typedef UTL::BasicEnumM1D type; };
template<class T> struct FixEnumType<UTL::EnumM2D<T> > { typedef UTL::BasicEnumM2D type; };
template<class T> struct FixEnumType<UTL::EnumM3D<T> > { typedef UTL::BasicEnumM3D type; };
template<class T> struct FixEnumType<UTL::EnumML<T> > { typedef UTL::BasicEnumML type; };

template<class T,class ST, bool NotNULL = true>
class CGPH // CheckGetPointersHelper
{
public:
    CGPH(T obj, ST val)
    {
        IMPORT_UT_CONTEXT();
        typedef typename FixEnumType<T>::type type;
        typedef sv_traits::external_types<type> types;
        typedef Common<types::TYPE, types::CFG> COMMON;
        BOOST_AUTO(ptr,COMMON::GetPtr((type&)obj));
        if (ptr)
        {
            size_t dataSize = 1;
            for(int it = 0; it < ptr->GetDimension(0); ++it)
                dataSize *= ptr->GetDimension(it+1);

            // Non-Const
            {
                ST * start, * stop;
                CHECK_EQUAL(NotNULL, ptr->GetPointers(start,stop));
                CHECK_EQUAL(NotNULL, start != NULL);
                CHECK_EQUAL(NotNULL, stop != NULL);
                if (NotNULL)
                {
                    size_t size = 0;
                    for(ST * it = start; it != stop; ++it, ++size)
                    {
                        CHECK_EQUAL(val,*it);
                    }
                    CHECK_EQUAL(dataSize,size);
                }
            }
            // Const
            {
                const ST * start, * stop;
                CHECK_EQUAL(NotNULL, ptr->GetPointers(start,stop));
                CHECK_EQUAL(NotNULL, start != NULL);
                CHECK_EQUAL(NotNULL, stop != NULL);
                if (NotNULL)
                {
                    size_t size = 0;
                    for(const ST * it = start; it != stop; ++it, ++size)
                    {
                        CHECK_EQUAL(val,*it);
                    }
                    CHECK_EQUAL(dataSize,size);
                }
            }
        }
        else
            CHECK(false);
    }
};

template<SV_TYPE VT> class CGPTH { public: CGPTH() {} };

#define DEF_CGPTH3(_VT,_ST,_VAL,_NOTNULL,_VS,_VS1D,_VS2D,_VSL) \
    template<> class CGPTH<_VT> { public: typedef _ST ST; CGPTH() { CGPH<_VS,ST,_NOTNULL>(_VS(_VAL),_VAL); CGPH<_VS1D,ST,_NOTNULL>(_VS1D(10,_VAL),_VAL); CGPH<_VS2D,ST,_NOTNULL>(_VS2D(10,10,_VAL),_VAL); CGPH<_VSL,ST,_NOTNULL>(_VSL(10,_VAL),_VAL); } }
#define DEF_CGPTH2(_VT,_ST,_VAL,_NOTNULL,_VS,_VS1D,_VS2D,_VSL) \
    template<> class CGPTH<_VT> { public: typedef _ST ST; CGPTH() { CGPH<_VS,ST,_NOTNULL>(_VS(_VAL),_VAL); CGPH<_VS1D,ST,_NOTNULL>(_VS1D(10,_VAL),_VAL); CGPH<_VS2D,ST,_NOTNULL>(_VS2D(10,10,_VAL),_VAL); } }

DEF_CGPTH3(SV_INT,   int,        42,      true, IntS,     IntS1D,     IntS2D,       IntSL);
DEF_CGPTH3(SV_UINT,  unsigned,   42,      true, UnsignedS,UnsignedS1D,UnsignedS2D,  UnsignedSL);
DEF_CGPTH3(SV_FLOAT, double,     4.2,     true, FloatS,   FloatS1D,   FloatS2D,     FloatSL);
DEF_CGPTH3(SV_ENUM,  int,        RE_LOW,  true, RegEnumS, RegEnumS1D, RegEnumS2D,   RegEnumSL);
DEF_CGPTH2(SV_BOOL,  bool,       true,    true, BoolS,    BoolS1D,    BoolS2D,      BoolSL);

// String is special, ST types change
template<> class CGPTH<SV_STRING> { public: CGPTH() { CGPH<StringS,std::string>(StringS("VOID"),"VOID"); CGPH<StringS1D,StringS>(StringS1D(10,"VOID"),"VOID"); CGPH<StringS2D,StringS>(StringS2D(10,10,"VOID"),"VOID"); } };

template<SV_TYPE VT> class CheckGetPointers { public: CheckGetPointers() { CGPTH<VT>(); } };


TEST(GetPointers)
{
    CheckGetPointers<SV_INT   >();
    CheckGetPointers<SV_UINT  >();
    CheckGetPointers<SV_FLOAT >();
    CheckGetPointers<SV_BOOL  >();
    CheckGetPointers<SV_STRING>();
    CheckGetPointers<SV_ENUM  >();

    IntSL isl(3,0);
    int *start,*stop;
    if (UTL_SV_Helpers::GetPointers(isl,start,stop))
    {
        int size = 0;
        for(const int * it = start; it != stop; ++it, ++size)
        {
            CHECK_EQUAL(0,*it);
        }
        CHECK_EQUAL(3,size);
    }
    else
    {
        cout << start << " " << stop << endl;
    }
}


template<class T,class ST>
class CEGPH // CheckExternalGetPointersHelper
{
public:
    CEGPH(T obj, ST val, ST newVal)
    {
        IMPORT_UT_CONTEXT();
        size_t dataSize = obj.GetSize();

        // Non-Const
        {
            ST * start, * stop;
            obj.GetPointers(start,stop);
            CHECK_EQUAL(true, start != NULL);
            CHECK_EQUAL(true, stop != NULL);
            size_t size = 0;
            for(ST * it = start; it != stop; ++it, ++size)
            {
                CHECK_EQUAL(val,*it);
                *it = newVal;
                CHECK_EQUAL(obj[size],newVal);
            }
            CHECK_EQUAL(dataSize,size);
        }
        // Const
        {
            const ST * start, * stop;
            obj.GetPointers(start,stop);
            CHECK_EQUAL(true, start != NULL);
            CHECK_EQUAL(true, stop != NULL);
            size_t size = 0;
            for(const ST * it = start; it != stop; ++it, ++size)
            {
                CHECK_EQUAL(newVal,*it);
            }
            CHECK_EQUAL(dataSize,size);
        }
    }
};

TEST(S1DExternalGetPointers)
{
    CEGPH<IntS1D,int>           is1d(IntS1D(10,42),42,12);
    CEGPH<UnsignedS1D,unsigned> us1d(UnsignedS1D(10,24),24,21);
    CEGPH<FloatS1D,double>      fs1d(FloatS1D(10,4.2),4.2,1.2);
    CEGPH<BoolS1D,bool>         bs1d(BoolS1D(10,false),false,true);
}

// ***************************************************************************** 

template<class S2D, class S1D>
void TestRefCount()
{
    IMPORT_UT_CONTEXT();
    S2D s2d(10,10);

    {
        CHECK_EQUAL(0, UTL_SV_Helpers::GetPointer(s2d)->GetNumRefs());
        S1D s1d = s2d[0];
    }

    CHECK_EQUAL(0, UTL_SV_Helpers::GetPointer(s2d)->GetNumRefs());

}

TEST(RefCountTest)
{
    TestRefCount<IntS2D,IntS1D>();
    TestRefCount<UnsignedS2D,UnsignedS1D>();
    TestRefCount<FloatS2D,FloatS1D>();
    TestRefCount<BoolS2D,BoolS1D>();
    TestRefCount<StringS2D,StringS1D>();
    TestRefCount<ObjectS2D,ObjectS1D>();
    TestRefCount<RegEnumS2D,RegEnumS1D>();
}

// *****************************************************************************

template<SV_CONFIG CFG, SV_TYPE TYPE>
class has_ext_type
{
    struct Fallback { int EXT_TYPE; }; // introduce member name "x"
    struct Derived : UTL_SV_EXT_TYPEDEF<TYPE,CFG>, Fallback { };

    template<typename C, C> struct ChT; 

    template<typename C> static char (&f(ChT<int Fallback::*, &C::EXT_TYPE>*))[1]; 
    template<typename C> static char (&f(...))[2]; 
public:
    static bool const value = sizeof(f<Derived>(0)) == 2;
};


template<SV_CONFIG CFG, SV_TYPE TYPE, template<SV_CONFIG,SV_TYPE> class CB, bool _V = has_ext_type<CFG,TYPE>::value>
struct DoGenericSVTest
{
    static void Execute() { DoGenericSVTest<CFG,(SV_TYPE)((int)TYPE-1),CB>::Execute(); }
};

template<SV_CONFIG CFG, SV_TYPE TYPE, template<SV_CONFIG,SV_TYPE> class CB>
struct DoGenericSVTest<CFG,TYPE,CB,true>
{
    static void Execute() { CB<CFG,TYPE>::Execute(); DoGenericSVTest<CFG,(SV_TYPE)((int)TYPE-1),CB>::Execute(); }
};

// Set up the loop templates

// Stop if at end
template<SV_TYPE TYPE, template<SV_CONFIG,SV_TYPE> class CB> struct DoGenericSVTest<SV_CONFIG_NONE,TYPE,CB,false> { static void Execute() { } };
// Skip max
template<template<SV_CONFIG,SV_TYPE> class CB> struct DoGenericSVTest<SV_MAX_CONFIG,SV_MAX_TYPE,CB,false> { static void Execute() { DoGenericSVTest<(SV_CONFIG)((int)SV_MAX_CONFIG-1),(SV_TYPE)((int)SV_MAX_TYPE-1),CB>::Execute(); } };
// Go to next CFG if finished with types
template<SV_CONFIG CFG, template<SV_CONFIG,SV_TYPE> class CB> struct DoGenericSVTest<CFG,SV_TYPE_NONE,CB,false> { static void Execute() { DoGenericSVTest<(SV_CONFIG)((int)CFG-1),(SV_TYPE)((int)SV_MAX_TYPE-1),CB>::Execute(); } };


// Custom callbacks:

template<SV_CONFIG CFG, SV_TYPE TYPE>
struct UTL_VOID_CallbackTest
{
    typedef UTL_SV_DATA_TYPE<TYPE,CFG> DATA_TYPE;
    typedef typename UTL_SV_EXT_TYPEDEF<TYPE,CFG>::EXT_TYPE EXT_TYPE;
    static void Execute()
    {
        IMPORT_UT_CONTEXT();
        EXT_TYPE v1, v2 = UTL_VOID;
        CHECK(v1.Valid());
        CHECK(!v2.Valid());
        v2 = DATA_TYPE::GetDefaultVal(); // Generates UTL_VOID error if not an M or S
        v2 = v1;
        CHECK(v2.Valid());
    }
};


TEST(UTL_VOID_TEST)
{
    cout << "-- 54 expected errors --" << endl;
    DoGenericSVTest<SV_MAX_CONFIG,SV_MAX_TYPE,UTL_VOID_CallbackTest>::Execute();
    cout << "------------------------" << endl;
}

// ***************************************************************************** 
// Below is a test to test all the Read-only iterators on SVs that are
// smart copies of normal SV where the iterator is made against a const version
// of the copy.
// This should force a full copy.
// ***************************************************************************** 

struct IteratorTest
{
    template<class Q> struct remove_const { typedef Q type; };
    template<class Q> struct remove_const<const Q> { typedef Q type; };

    template<class T>
    struct return_type
    {
        template<class Q>
        struct Instance
        {
            static Q instance();
        };
        typedef __typeof__(Instance<const T>::instance().Begin()) type;
        typedef typename remove_const<type>::type non_const_type;
    };

    template<class T, class VTYPE>
    static void run(T ot, VTYPE v1, VTYPE v2)
    {
        IMPORT_UT_CONTEXT();
        typedef typename return_type<T>::non_const_type it_type;
        struct Setup
        {
            static void Iter1(T & var, it_type & it)
            {
                it = var.Begin();
            }
            static void Iter2(const T & var, it_type & it)
            {
                it = var.Begin();
            }
        };
        {
            T var1(ot);
            var1 = v1;
            T var2(var1);
            it_type rit;
            Setup::Iter1(var2,rit);
            var1 = v2;
            CHECK_EQUAL(v2,var1);
            CHECK_EQUAL(v1,var2);
            CHECK_EQUAL(v1,*rit);
        }
        {
            T var1(ot);
            var1 = v1;
            T var2(var1);
            it_type rit;
            Setup::Iter2(var2,rit);
            var1 = v2;
            CHECK_EQUAL(v2,var1);
            CHECK_EQUAL(v1,var2);
            CHECK_EQUAL(v1,*rit);
        }
    }
};

template<class T>
class has_begin
{
    struct Fallback { int Begin; }; // introduce member name "x"
    struct Derived : public T, Fallback { };

    template<typename C, C> struct ChT; 

    template<typename C> static char (&f(ChT<int Fallback::*, &C::Begin>*))[1]; 
    template<typename C> static char (&f(...))[2]; 
public:
    static bool const value = sizeof(f<Derived>(0)) == 2;
};

enum DimensionType
{
    IsScalar,
    Is1D,
    Is2D,
    Is3D
};

template<SV_CONFIG CFG> struct GetDimType { };
template<> struct GetDimType<SV_SCALAR_S>  { static const DimensionType value = IsScalar; };
template<> struct GetDimType<SV_SCALAR_M>  { static const DimensionType value = IsScalar; };
template<> struct GetDimType<SV_LIST_S> { static const DimensionType value = Is1D; };
template<> struct GetDimType<SV_LIST_M> { static const DimensionType value = Is1D; };
template<> struct GetDimType<SV_ARRAY_S1D> { static const DimensionType value = Is1D; };
template<> struct GetDimType<SV_ARRAY_M1D> { static const DimensionType value = Is1D; };
template<> struct GetDimType<SV_ARRAY_S2D> { static const DimensionType value = Is2D; };
template<> struct GetDimType<SV_ARRAY_M2D> { static const DimensionType value = Is2D; };
template<> struct GetDimType<SV_ARRAY_S3D> { static const DimensionType value = Is3D; };
template<> struct GetDimType<SV_ARRAY_M3D> { static const DimensionType value = Is3D; };

template<SV_TYPE TYPE>
struct DefVals : public UTL_SV_DATA_TYPE<TYPE,SV_SCALAR_S>
{
    const static SV_CONFIG CFG = SV_SCALAR_S;
    typedef typename UTL_SV_EXT_TYPEDEF<TYPE,CFG>::EXT_TYPE type;
    typedef __typeof__(UTL_SV_DATA_TYPE<TYPE,CFG>::GetDefaultVal()) ret_type;

    static ret_type GetSecondaryVal()
    {
        return UTL_SV_DATA_TYPE<TYPE,CFG>::GetDefaultVal()+1;
    }
};

template<>
struct DefVals<SV_STRING> : public UTL_SV_DATA_TYPE<SV_STRING,SV_SCALAR_S>
{
    const static SV_TYPE TYPE = SV_STRING;
    const static SV_CONFIG CFG = SV_SCALAR_S;
    typedef UTL_SV_EXT_TYPEDEF<TYPE,CFG>::EXT_TYPE type;

    static const char * GetDefaultVal()
    {
        return "'1'";
    }
    static const char * GetSecondaryVal()
    {
        return "'2'";
    }
};

template<SV_CONFIG CFG, SV_TYPE TYPE>
struct SVTypeWrap : public DefVals<TYPE>
{
    typedef typename UTL_SV_EXT_TYPEDEF<TYPE,CFG>::EXT_TYPE type;
};

struct EnumDefVal
{
    static NumEnum GetDefaultVal()
    {
        return static_cast<NumEnum>(0);
    }
    static NumEnum GetSecondaryVal()
    {
        return static_cast<NumEnum>(1);
    }
};

template<> struct SVTypeWrap<SV_SCALAR_S,SV_ENUM> : EnumDefVal { typedef EnumS<NumEnum> type;  };
template<> struct SVTypeWrap<SV_SCALAR_M,SV_ENUM> : EnumDefVal { typedef EnumM<NumEnum> type; };
template<> struct SVTypeWrap<SV_LIST_S,SV_ENUM> : EnumDefVal { typedef EnumSL<NumEnum> type; };
template<> struct SVTypeWrap<SV_LIST_M,SV_ENUM> : EnumDefVal { typedef EnumML<NumEnum> type; };
template<> struct SVTypeWrap<SV_ARRAY_S1D,SV_ENUM> : EnumDefVal { typedef EnumS1D<NumEnum> type; };
template<> struct SVTypeWrap<SV_ARRAY_M1D,SV_ENUM> : EnumDefVal { typedef EnumM1D<NumEnum> type; };
template<> struct SVTypeWrap<SV_ARRAY_S2D,SV_ENUM> : EnumDefVal { typedef EnumS2D<NumEnum> type; };
template<> struct SVTypeWrap<SV_ARRAY_M2D,SV_ENUM> : EnumDefVal { typedef EnumM2D<NumEnum> type; };
template<> struct SVTypeWrap<SV_ARRAY_S3D,SV_ENUM> : EnumDefVal { typedef EnumS3D<NumEnum> type; };
template<> struct SVTypeWrap<SV_ARRAY_M3D,SV_ENUM> : EnumDefVal { typedef EnumM3D<NumEnum> type; };

template<SV_CONFIG CFG, SV_TYPE TYPE, DimensionType DIM = GetDimType<CFG>::value> struct GenerateSV { };

template<SV_CONFIG CFG, SV_TYPE TYPE> struct GenerateSV<CFG,TYPE,IsScalar>
{
    typedef SVTypeWrap<CFG,TYPE> wrap;
    typedef typename wrap::type type;
    static type instance()
    {
        return type(SVTypeWrap<CFG,TYPE>::GetDefaultVal());
    }
};
template<SV_CONFIG CFG, SV_TYPE TYPE> struct GenerateSV<CFG,TYPE,Is1D>
{
    typedef SVTypeWrap<CFG,TYPE> wrap;
    typedef typename wrap::type type;
    static type instance()
    {
        return type(1,wrap::GetDefaultVal());
    }
};
template<SV_CONFIG CFG, SV_TYPE TYPE> struct GenerateSV<CFG,TYPE,Is2D>
{
    typedef SVTypeWrap<CFG,TYPE> wrap;
    typedef typename wrap::type type;
    static type instance()
    {
        return type(1,1,wrap::GetDefaultVal());
    }
};
template<SV_CONFIG CFG, SV_TYPE TYPE> struct GenerateSV<CFG,TYPE,Is3D>
{
    typedef SVTypeWrap<CFG,TYPE> wrap;
    typedef typename wrap::type type;
    static type instance()
    {
        return type(1,1,1,wrap::GetDefaultVal());
    }
};

template<SV_CONFIG CFG, SV_TYPE TYPE>
struct IteratorTest_CallbackTest
{
    typedef GenerateSV<CFG,TYPE> gen_sv;
    typedef typename gen_sv::wrap wrap;
    typedef typename wrap::type type;

    template<class T, bool R = has_begin<T>::value && TYPE != SV_OBJECT>
    struct helper { static void run() {} };

    template<class T>
    struct helper<T,true>
    {
        typedef typename IteratorTest::return_type<T>::non_const_type it_type;
        static void run()
        {
            IMPORT_UT_CONTEXT();
            // cout << "Ran for " << GetTypeName<T>() << ": " << GetTypeName<it_type>() << endl;
            IteratorTest::run(gen_sv::instance(),wrap::GetDefaultVal(),wrap::GetSecondaryVal());
        }
    };

    static void Execute()
    {
        helper<type>::run();
    }
};

TEST(IterBugTest)
{
    DoGenericSVTest<SV_MAX_CONFIG,SV_MAX_TYPE,IteratorTest_CallbackTest>::Execute();
}


// ***************************************************************************** 
// Static C array tests
// ***************************************************************************** 

template<
    SV_TYPE TYPE,
    class S1D = typename UTL_SV_EXT_TYPEDEF<TYPE,SV_ARRAY_S1D>::EXT_TYPE,
    class S2D = typename UTL_SV_EXT_TYPEDEF<TYPE,SV_ARRAY_S2D>::EXT_TYPE,
    class M1D = typename UTL_SV_EXT_TYPEDEF<TYPE,SV_ARRAY_M1D>::EXT_TYPE,
    class M2D = typename UTL_SV_EXT_TYPEDEF<TYPE,SV_ARRAY_M2D>::EXT_TYPE
>
class CArray
{
public:
    template<class P, size_t DIM, size_t D1, size_t D2>
    static void DoTest(const P (&arr)[DIM],const P (&arr2d)[D1][D2])
    {
        IMPORT_UT_CONTEXT();
        S1D s1d = arr, s1d2;
        M1D m1d = arr, m1d2;
        S2D s2d = arr2d, s2d2;
        M2D m2d = arr2d, m2d2;
    
        s1d2 = arr;
        m1d2 = arr;
        s2d2 = arr2d;
        m2d2 = arr2d;
    
        CHECK_EQUAL(DIM,    s1d.GetSize());
        CHECK_EQUAL(DIM,    s1d2.GetSize());
        CHECK_EQUAL(D1*D2,  s2d.GetSize(0));
        CHECK_EQUAL(D2,     s2d.GetSize(1));
        CHECK_EQUAL(D1,     s2d.GetSize(2));
        CHECK_EQUAL(D1*D2,  s2d2.GetSize(0));
        CHECK_EQUAL(D2,     s2d2.GetSize(1));
        CHECK_EQUAL(D1,     s2d2.GetSize(2));
    
        CHECK_EQUAL(DIM,    m1d.GetSize());
        CHECK_EQUAL(DIM,    m1d2.GetSize());
        CHECK_EQUAL(D1*D2,  m2d.GetSize(0));
        CHECK_EQUAL(D2,     m2d.GetSize(1));
        CHECK_EQUAL(D1,     m2d.GetSize(2));
        CHECK_EQUAL(D1*D2,  m2d2.GetSize(0));
        CHECK_EQUAL(D2,     m2d2.GetSize(1));
        CHECK_EQUAL(D1,     m2d2.GetSize(2));
    
        for(int it = 0; it < DIM; ++it)
        {
            CHECK_EQUAL(arr[it],s1d[it]);
            CHECK_EQUAL(arr[it],m1d[it]);
    
            CHECK_EQUAL(arr[it],s1d2[it]);
            CHECK_EQUAL(arr[it],m1d2[it]);
        }
    
        for(int ij = 0; ij < D1; ++ij)
        {
            for(int ik = 0; ik < D2; ++ik)
            {
                CHECK_EQUAL(arr2d[ij][ik], s2d[ij][ik]);
                CHECK_EQUAL(arr2d[ij][ik], m2d[ij][ik]);
    
                CHECK_EQUAL(arr2d[ij][ik], s2d2[ij][ik]);
                CHECK_EQUAL(arr2d[ij][ik], m2d2[ij][ik]);
            }
        }
    }
};

template<>
class CArray<SV_ENUM,BasicEnumS1D,BasicEnumS2D,BasicEnumM1D,BasicEnumM2D>
{
public:
    template<class P, size_t DIM, size_t D1, size_t D2>
    static void DoTest(const P (&arr)[DIM],const P (&arr2d)[D1][D2])
    {
        CArray<SV_ENUM,EnumS1D<P>,EnumS2D<P>,EnumM1D<P>,EnumM2D<P> >::DoTest(arr,arr2d);
    }
};

TEST(StaticCArrays)
{
    {
        int arr[10] = {1,2,3,4,5,6,7,8,9,10};
        int arr2d[2][3] = {{1,2,3},{4,5,6}};
        CArray<SV_INT>::DoTest(arr,arr2d);
    }
    {
        unsigned arr[10] = {1,2,3,4,5,6,7,8,9,10};
        unsigned arr2d[2][3] = {{1,2,3},{4,5,6}};
        CArray<SV_UINT>::DoTest(arr,arr2d);
    }
    {
        double arr[10] = {1,2,3,4,5,6,7,8,9,10};
        double arr2d[2][3] = {{1,2,3},{4,5,6}};
        CArray<SV_FLOAT>::DoTest(arr,arr2d);
    }
    {
        bool arr[10] = {false,true,false,true,true,true,false,false,false,true};
        bool arr2d[2][3] = {{false,false,true},{true,false,true}};
        CArray<SV_BOOL>::DoTest(arr,arr2d);
    }
    {
        const char * arr[10] = {"1","2","3","4","5","6","7","8","9","10"};
        const char * arr2d[2][3] = {{"1","2","3"},{"4","5","6"}};
        CArray<SV_STRING>::DoTest(arr,arr2d);
    }
    {
        NumEnum arr[10] = {N_ONE,N_TWO,N_THREE,N_FOUR,N_FIVE,N_SIX,N_SEVEN,N_EIGHT,N_NINE,N_TEN};
        NumEnum arr2d[2][3] = {{N_ONE,N_TWO,N_THREE},{N_FOUR,N_FIVE,N_SIX}};
        CArray<SV_ENUM>::DoTest(arr,arr2d);
    }
}

template<SV_TYPE TYPE>
void SetValueTest()
{
    IMPORT_UT_CONTEXT();
    typedef sv_traits::types<TYPE,UTL::SV_ARRAY_M2D> M2D;
    typedef sv_traits::types<TYPE,UTL::SV_SCALAR_M> M;

    typedef typename M2D::external_type M2DE;
    typedef typename M::external_type ME;
    typedef typename M2D::data_type DT;

    DT def = DT();

    M2DE m2d(5,5, def);
    ME m;

    m[SITE_1] = (DT)0;
    m[SITE_2] = (DT)1;

    m2d.SetValue(2,3,m);
    m2d.SetValue(3,2,m);

    for(int i = 0; i < 5; ++i)
        for(int j = 0; j < 5; ++j)
        {
            if ((i == 2 && j == 3) || (i == 3 && j == 2))
                CHECK(m2d[i][j] == m);
            else
                CHECK(m2d[i][j] == def);
        }
}

TEST(SetValue)
{
    SetValueTest<SV_BOOL>();
    SetValueTest<SV_INT>();
    SetValueTest<SV_UINT>();
    SetValueTest<SV_FLOAT>();

    {
    
        RegEnum def = RegEnum();
    
        RegEnumM2D m2d(5,5, def);
        RegEnumM m;
    
        m[SITE_1] = (RegEnum)0;
        m[SITE_2] = (RegEnum)1;
    
        m2d.SetValue(2,3,m);
        m2d.SetValue(3,2,m);
    
        for(int i = 0; i < 5; ++i)
            for(int j = 0; j < 5; ++j)
            {
                if ((i == 2 && j == 3) || (i == 3 && j == 2))
                    CHECK(m2d[i][j] == m);
                else
                    CHECK(m2d[i][j] == def);
            }
    }

    {
    
        StringS def = StringS();
    
        StringM2D m2d(5,5, def);
        StringM m;
    
        m[SITE_1] = "0";
        m[SITE_2] = "1";
    
        m2d.SetValue(2,3,m);
        m2d.SetValue(3,2,m);
    
        for(int i = 0; i < 5; ++i)
            for(int j = 0; j < 5; ++j)
            {
                if ((i == 2 && j == 3) || (i == 3 && j == 2))
                    CHECK(m2d[i][j] == m);
                else
                    CHECK(m2d[i][j] == def);
            }
    }
}

// *****************************************************************************

// ***************************************************************************** 

bool TestRefOper(IntSRef var1)
{
    return var1.Valid();
}

bool TestOper(const IntS &var1, const IntS var2, IntS &var3, IntS var4)
{
    if (var1.Valid() && var2.Valid() && var3.Valid() && var4.Valid())
	return true;
    return false;
}

// *****************************************************************************

TEST(SVGlobals)
{

static GlobalIntS GIntS1("GIntS1");
static GlobalIntS GIntS2("GIntS2", IntS(20));
static GlobalIntS GIntS3("GIntS3", GIntS2);

    CHECK(GIntS1.Value() == IntS());
    CHECK((IntS &)GIntS2 == 20);
    CHECK(GIntS3.Value() == 20);
    GIntS1 = GIntS3;
    CHECK(GIntS1.Value() == 20);
    GIntS1.Value() = 30;
    CHECK(GIntS1.Value() == 30);
    CHECK(GIntS3.Value() == 20);

static GlobalIntM GIntM1("GIntM1");
static GlobalIntM GIntM2("GIntM2", IntM(20));
static GlobalIntM GIntM3("GIntM3", GIntM2);

    CHECK(GIntM1.Value() == IntM());
    CHECK((IntM &)GIntM2 == 20);
    CHECK(GIntM3.Value() == 20);
    GIntM1 = GIntM3;
    CHECK(GIntM1.Value() == 20);
    GIntM1.Value() = 30;
    CHECK(GIntM1.Value() == 30);
    CHECK(GIntM3.Value() == 20);

static GlobalIntS1D GIntS1D1("GIntS1D1");
static GlobalIntS1D GIntS1D2("GIntS1D2", IntS1D(4, 20));
static GlobalIntS1D GIntS1D3("GIntS1D3", GIntS1D2);

    CHECK(GIntS1D1.Value().GetSize() == 0);
    CHECK((IntS1D &)GIntS1D2 == 20);
    CHECK(GIntS1D3.Value() == 20);
    GIntS1D1 = GIntS1D3;
    CHECK(GIntS1D1.Value() == 20);
    GIntS1D1.Value() = 30;
    CHECK(GIntS1D1.Value() == 30);
    CHECK(GIntS1D3.Value() == 20);

static GlobalIntM1D GIntM1D1("GIntM1D1");
static GlobalIntM1D GIntM1D2("GIntM1D2", IntM1D(4, 20));
static GlobalIntM1D GIntM1D3("GIntM1D3", GIntM1D2);

    CHECK(GIntM1D1.Value().GetSize() == 0);
    CHECK((IntM1D &)GIntM1D2 == 20);
    CHECK(GIntM1D3.Value() == 20);
    GIntM1D1 = GIntM1D3;
    CHECK(GIntM1D1.Value() == 20);
    GIntM1D1.Value() = 30;
    CHECK(GIntM1D1.Value() == 30);
    CHECK(GIntM1D3.Value() == 20);

static GlobalIntS2D GIntS2D1("GIntS2D1");
static GlobalIntS2D GIntS2D2("GIntS2D2", IntS2D(2, 4, 20));
static GlobalIntS2D GIntS2D3("GIntS2D3", GIntS2D2);

    CHECK(GIntS2D1.Value().GetSize() == 0);
    CHECK((IntS2D &)GIntS2D2 == 20);
    CHECK(GIntS2D3.Value() == 20);
    GIntS2D1 = GIntS2D3;
    CHECK(GIntS2D1.Value() == 20);
    GIntS2D1.Value() = 30;
    CHECK(GIntS2D1.Value() == 30);
    CHECK(GIntS2D3.Value() == 20);

static GlobalIntM2D GIntM2D1("GIntM2D1");
static GlobalIntM2D GIntM2D2("GIntM2D2", IntM2D(2, 4, 20));
static GlobalIntM2D GIntM2D3("GIntM2D3", GIntM2D2);

    CHECK(GIntM2D1.Value().GetSize() == 0);
    CHECK((IntM2D &)GIntM2D2 == 20);
    CHECK(GIntM2D3.Value() == 20);
    GIntM2D1 = GIntM2D3;
    CHECK(GIntM2D1.Value() == 20);
    GIntM2D1.Value() = 30;
    CHECK(GIntM2D1.Value() == 30);
    CHECK(GIntM2D3.Value() == 20);

static GlobalIntSL GIntSL1("GIntSL1");
static GlobalIntSL GIntSL2("GIntSL2", IntSL(4, 20));
static GlobalIntSL GIntSL3("GIntSL3", GIntSL2);

    CHECK(GIntSL1.Value().GetSize() == 0);
    CHECK((IntSL &)GIntSL2 == 20);
    CHECK(GIntSL3.Value() == 20);
    GIntSL1 = GIntSL3;
    CHECK(GIntSL1.Value() == 20);
    GIntSL1.Value() = 30;
    CHECK(GIntSL1.Value() == 30);
    CHECK(GIntSL3.Value() == 20);

static GlobalIntML GIntML1("GIntML1");
static GlobalIntML GIntML2("GIntML2", IntML(4, 20));
static GlobalIntML GIntML3("GIntML3", GIntML2);

    CHECK(GIntML1.Value().GetSize() == 0);
    CHECK((IntML &)GIntML2 == 20);
    CHECK(GIntML3.Value() == 20);
    GIntML1 = GIntML3;
    CHECK(GIntML1.Value() == 20);
    GIntML1.Value() = 30;
    CHECK(GIntML1.Value() == 30);
    CHECK(GIntML3.Value() == 20);

static GlobalUnsignedS GUnsignedS1("GUnsignedS1");
static GlobalUnsignedS GUnsignedS2("GUnsignedS2", UnsignedS(20));
static GlobalUnsignedS GUnsignedS3("GUnsignedS3", GUnsignedS2);

    CHECK(GUnsignedS1.Value() == UnsignedS());
    CHECK((UnsignedS &)GUnsignedS2 == 20);
    CHECK(GUnsignedS3.Value() == 20);
    GUnsignedS1 = GUnsignedS3;
    CHECK(GUnsignedS1.Value() == 20);
    GUnsignedS1.Value() = 30;
    CHECK(GUnsignedS1.Value() == 30);
    CHECK(GUnsignedS3.Value() == 20);

static GlobalUnsignedM GUnsignedM1("GUnsignedM1");
static GlobalUnsignedM GUnsignedM2("GUnsignedM2", UnsignedM(20));
static GlobalUnsignedM GUnsignedM3("GUnsignedM3", GUnsignedM2);

    CHECK(GUnsignedM1.Value() == UnsignedM());
    CHECK((UnsignedM &)GUnsignedM2 == 20);
    CHECK(GUnsignedM3.Value() == 20);
    GUnsignedM1 = GUnsignedM3;
    CHECK(GUnsignedM1.Value() == 20);
    GUnsignedM1.Value() = 30;
    CHECK(GUnsignedM1.Value() == 30);
    CHECK(GUnsignedM3.Value() == 20);

static GlobalUnsignedS1D GUnsignedS1D1("GUnsignedS1D1");
static GlobalUnsignedS1D GUnsignedS1D2("GUnsignedS1D2", UnsignedS1D(4, 20));
static GlobalUnsignedS1D GUnsignedS1D3("GUnsignedS1D3", GUnsignedS1D2);

    CHECK(GUnsignedS1D1.Value().GetSize() == 0);
    CHECK((UnsignedS1D &)GUnsignedS1D2 == 20);
    CHECK(GUnsignedS1D3.Value() == 20);
    GUnsignedS1D1 = GUnsignedS1D3;
    CHECK(GUnsignedS1D1.Value() == 20);
    GUnsignedS1D1.Value() = 30;
    CHECK(GUnsignedS1D1.Value() == 30);
    CHECK(GUnsignedS1D3.Value() == 20);

static GlobalUnsignedM1D GUnsignedM1D1("GUnsignedM1D1");
static GlobalUnsignedM1D GUnsignedM1D2("GUnsignedM1D2", UnsignedM1D(4, 20));
static GlobalUnsignedM1D GUnsignedM1D3("GUnsignedM1D3", GUnsignedM1D2);

    CHECK(GUnsignedM1D1.Value().GetSize() == 0);
    CHECK((UnsignedM1D &)GUnsignedM1D2 == 20);
    CHECK(GUnsignedM1D3.Value() == 20);
    GUnsignedM1D1 = GUnsignedM1D3;
    CHECK(GUnsignedM1D1.Value() == 20);
    GUnsignedM1D1.Value() = 30;
    CHECK(GUnsignedM1D1.Value() == 30);
    CHECK(GUnsignedM1D3.Value() == 20);

static GlobalUnsignedS2D GUnsignedS2D1("GUnsignedS2D1");
static GlobalUnsignedS2D GUnsignedS2D2("GUnsignedS2D2", UnsignedS2D(2, 4, 20));
static GlobalUnsignedS2D GUnsignedS2D3("GUnsignedS2D3", GUnsignedS2D2);

    CHECK(GUnsignedS2D1.Value().GetSize() == 0);
    CHECK((UnsignedS2D &)GUnsignedS2D2 == 20);
    CHECK(GUnsignedS2D3.Value() == 20);
    GUnsignedS2D1 = GUnsignedS2D3;
    CHECK(GUnsignedS2D1.Value() == 20);
    GUnsignedS2D1.Value() = 30;
    CHECK(GUnsignedS2D1.Value() == 30);
    CHECK(GUnsignedS2D3.Value() == 20);

static GlobalUnsignedM2D GUnsignedM2D1("GUnsignedM2D1");
static GlobalUnsignedM2D GUnsignedM2D2("GUnsignedM2D2", UnsignedM2D(2, 4, 20));
static GlobalUnsignedM2D GUnsignedM2D3("GUnsignedM2D3", GUnsignedM2D2);

    CHECK(GUnsignedM2D1.Value().GetSize() == 0);
    CHECK((UnsignedM2D &)GUnsignedM2D2 == 20);
    CHECK(GUnsignedM2D3.Value() == 20);
    GUnsignedM2D1 = GUnsignedM2D3;
    CHECK(GUnsignedM2D1.Value() == 20);
    GUnsignedM2D1.Value() = 30;
    CHECK(GUnsignedM2D1.Value() == 30);
    CHECK(GUnsignedM2D3.Value() == 20);

static GlobalUnsignedSL GUnsignedSL1("GUnsignedSL1");
static GlobalUnsignedSL GUnsignedSL2("GUnsignedSL2", UnsignedSL(4, 20));
static GlobalUnsignedSL GUnsignedSL3("GUnsignedSL3", GUnsignedSL2);

    CHECK(GUnsignedSL1.Value().GetSize() == 0);
    CHECK((UnsignedSL &)GUnsignedSL2 == 20);
    CHECK(GUnsignedSL3.Value() == 20);
    GUnsignedSL1 = GUnsignedSL3;
    CHECK(GUnsignedSL1.Value() == 20);
    GUnsignedSL1.Value() = 30;
    CHECK(GUnsignedSL1.Value() == 30);
    CHECK(GUnsignedSL3.Value() == 20);

static GlobalUnsignedML GUnsignedML1("GUnsignedML1");
static GlobalUnsignedML GUnsignedML2("GUnsignedML2", UnsignedML(4, 20));
static GlobalUnsignedML GUnsignedML3("GUnsignedML3", GUnsignedML2);

    CHECK(GUnsignedML1.Value().GetSize() == 0);
    CHECK((UnsignedML &)GUnsignedML2 == 20);
    CHECK(GUnsignedML3.Value() == 20);
    GUnsignedML1 = GUnsignedML3;
    CHECK(GUnsignedML1.Value() == 20);
    GUnsignedML1.Value() = 30;
    CHECK(GUnsignedML1.Value() == 30);
    CHECK(GUnsignedML3.Value() == 20);

static GlobalFloatS GFloatS1("GFloatS1");
static GlobalFloatS GFloatS2("GFloatS2", FloatS(20));
static GlobalFloatS GFloatS3("GFloatS3", GFloatS2);

    CHECK(GFloatS1.Value() == FloatS());
    CHECK((FloatS &)GFloatS2 == 20);
    CHECK(GFloatS3.Value() == 20);
    GFloatS1 = GFloatS3;
    CHECK(GFloatS1.Value() == 20);
    GFloatS1.Value() = 30;
    CHECK(GFloatS1.Value() == 30);
    CHECK(GFloatS3.Value() == 20);

static GlobalFloatM GFloatM1("GFloatM1");
static GlobalFloatM GFloatM2("GFloatM2", FloatM(20));
static GlobalFloatM GFloatM3("GFloatM3", GFloatM2);

    CHECK(GFloatM1.Value() == FloatM());
    CHECK((FloatM &)GFloatM2 == 20);
    CHECK(GFloatM3.Value() == 20);
    GFloatM1 = GFloatM3;
    CHECK(GFloatM1.Value() == 20);
    GFloatM1.Value() = 30;
    CHECK(GFloatM1.Value() == 30);
    CHECK(GFloatM3.Value() == 20);

static GlobalFloatS1D GFloatS1D1("GFloatS1D1");
static GlobalFloatS1D GFloatS1D2("GFloatS1D2", FloatS1D(4, 20));
static GlobalFloatS1D GFloatS1D3("GFloatS1D3", GFloatS1D2);

    CHECK(GFloatS1D1.Value().GetSize() == 0);
    CHECK((FloatS1D &)GFloatS1D2 == 20);
    CHECK(GFloatS1D3.Value() == 20);
    GFloatS1D1 = GFloatS1D3;
    CHECK(GFloatS1D1.Value() == 20);
    GFloatS1D1.Value() = 30;
    CHECK(GFloatS1D1.Value() == 30);
    CHECK(GFloatS1D3.Value() == 20);

static GlobalFloatM1D GFloatM1D1("GFloatM1D1");
static GlobalFloatM1D GFloatM1D2("GFloatM1D2", FloatM1D(4, 20));
static GlobalFloatM1D GFloatM1D3("GFloatM1D3", GFloatM1D2);

    CHECK(GFloatM1D1.Value().GetSize() == 0);
    CHECK((FloatM1D &)GFloatM1D2 == 20);
    CHECK(GFloatM1D3.Value() == 20);
    GFloatM1D1 = GFloatM1D3;
    CHECK(GFloatM1D1.Value() == 20);
    GFloatM1D1.Value() = 30;
    CHECK(GFloatM1D1.Value() == 30);
    CHECK(GFloatM1D3.Value() == 20);

static GlobalFloatS2D GFloatS2D1("GFloatS2D1");
static GlobalFloatS2D GFloatS2D2("GFloatS2D2", FloatS2D(2, 4, 20));
static GlobalFloatS2D GFloatS2D3("GFloatS2D3", GFloatS2D2);

    CHECK(GFloatS2D1.Value().GetSize() == 0);
    CHECK((FloatS2D &)GFloatS2D2 == 20);
    CHECK(GFloatS2D3.Value() == 20);
    GFloatS2D1 = GFloatS2D3;
    CHECK(GFloatS2D1.Value() == 20);
    GFloatS2D1.Value() = 30;
    CHECK(GFloatS2D1.Value() == 30);
    CHECK(GFloatS2D3.Value() == 20);

static GlobalFloatM2D GFloatM2D1("GFloatM2D1");
static GlobalFloatM2D GFloatM2D2("GFloatM2D2", FloatM2D(2, 4, 20));
static GlobalFloatM2D GFloatM2D3("GFloatM2D3", GFloatM2D2);

    CHECK(GFloatM2D1.Value().GetSize() == 0);
    CHECK((FloatM2D &)GFloatM2D2 == 20);
    CHECK(GFloatM2D3.Value() == 20);
    GFloatM2D1 = GFloatM2D3;
    CHECK(GFloatM2D1.Value() == 20);
    GFloatM2D1.Value() = 30;
    CHECK(GFloatM2D1.Value() == 30);
    CHECK(GFloatM2D3.Value() == 20);

static GlobalFloatSL GFloatSL1("GFloatSL1");
static GlobalFloatSL GFloatSL2("GFloatSL2", FloatSL(4, 20));
static GlobalFloatSL GFloatSL3("GFloatSL3", GFloatSL2);

    CHECK(GFloatSL1.Value().GetSize() == 0);
    CHECK((FloatSL &)GFloatSL2 == 20);
    CHECK(GFloatSL3.Value() == 20);
    GFloatSL1 = GFloatSL3;
    CHECK(GFloatSL1.Value() == 20);
    GFloatSL1.Value() = 30;
    CHECK(GFloatSL1.Value() == 30);
    CHECK(GFloatSL3.Value() == 20);

static GlobalFloatML GFloatML1("GFloatML1");
static GlobalFloatML GFloatML2("GFloatML2", FloatML(4, 20));
static GlobalFloatML GFloatML3("GFloatML3", GFloatML2);

    CHECK(GFloatML1.Value().GetSize() == 0);
    CHECK((FloatML &)GFloatML2 == 20);
    CHECK(GFloatML3.Value() == 20);
    GFloatML1 = GFloatML3;
    CHECK(GFloatML1.Value() == 20);
    GFloatML1.Value() = 30;
    CHECK(GFloatML1.Value() == 30);
    CHECK(GFloatML3.Value() == 20);

static GlobalBoolS GBoolS1("GBoolS1");
static GlobalBoolS GBoolS2("GBoolS2", BoolS(true));
static GlobalBoolS GBoolS3("GBoolS3", GBoolS2);

    CHECK(GBoolS1.Value() == BoolS());
    CHECK((BoolS &)GBoolS2 == true);
    CHECK(GBoolS3.Value() == true);
    GBoolS1 = GBoolS3;
    CHECK(GBoolS1.Value() == true);
    GBoolS1.Value() = false;
    CHECK(GBoolS1.Value() == false);
    CHECK(GBoolS3.Value() == true);

static GlobalBoolM GBoolM1("GBoolM1");
static GlobalBoolM GBoolM2("GBoolM2", BoolM(true));
static GlobalBoolM GBoolM3("GBoolM3", GBoolM2);

    CHECK(GBoolM1.Value() == BoolM());
    CHECK((BoolM &)GBoolM2 == true);
    CHECK(GBoolM3.Value() == true);
    GBoolM1 = GBoolM3;
    CHECK(GBoolM1.Value() == true);
    GBoolM1.Value() = false;
    CHECK(GBoolM1.Value() == false);
    CHECK(GBoolM3.Value() == true);

static GlobalBoolS1D GBoolS1D1("GBoolS1D1");
static GlobalBoolS1D GBoolS1D2("GBoolS1D2", BoolS1D(4, true));
static GlobalBoolS1D GBoolS1D3("GBoolS1D3", GBoolS1D2);

    CHECK(GBoolS1D1.Value().GetSize() == 0);
    CHECK((BoolS1D &)GBoolS1D2 == true);
    CHECK(GBoolS1D3.Value() == true);
    GBoolS1D1 = GBoolS1D3;
    CHECK(GBoolS1D1.Value() == true);
    GBoolS1D1.Value() = false;
    CHECK(GBoolS1D1.Value() == false);
    CHECK(GBoolS1D3.Value() == true);

static GlobalBoolM1D GBoolM1D1("GBoolM1D1");
static GlobalBoolM1D GBoolM1D2("GBoolM1D2", BoolM1D(4, true));
static GlobalBoolM1D GBoolM1D3("GBoolM1D3", GBoolM1D2);

    CHECK(GBoolM1D1.Value().GetSize() == 0);
    CHECK((BoolM1D &)GBoolM1D2 == true);
    CHECK(GBoolM1D3.Value() == true);
    GBoolM1D1 = GBoolM1D3;
    CHECK(GBoolM1D1.Value() == true);
    GBoolM1D1.Value() = false;
    CHECK(GBoolM1D1.Value() == false);
    CHECK(GBoolM1D3.Value() == true);

static GlobalBoolS2D GBoolS2D1("GBoolS2D1");
static GlobalBoolS2D GBoolS2D2("GBoolS2D2", BoolS2D(2, 4, true));
static GlobalBoolS2D GBoolS2D3("GBoolS2D3", GBoolS2D2);

    CHECK(GBoolS2D1.Value().GetSize() == 0);
    CHECK((BoolS2D &)GBoolS2D2 == true);
    CHECK(GBoolS2D3.Value() == true);
    GBoolS2D1 = GBoolS2D3;
    CHECK(GBoolS2D1.Value() == true);
    GBoolS2D1.Value() = false;
    CHECK(GBoolS2D1.Value() == false);
    CHECK(GBoolS2D3.Value() == true);

static GlobalBoolM2D GBoolM2D1("GBoolM2D1");
static GlobalBoolM2D GBoolM2D2("GBoolM2D2", BoolM2D(2, 4, true));
static GlobalBoolM2D GBoolM2D3("GBoolM2D3", GBoolM2D2);

    CHECK(GBoolM2D1.Value().GetSize() == 0);
    CHECK((BoolM2D &)GBoolM2D2 == true);
    CHECK(GBoolM2D3.Value() == true);
    GBoolM2D1 = GBoolM2D3;
    CHECK(GBoolM2D1.Value() == true);
    GBoolM2D1.Value() = false;
    CHECK(GBoolM2D1.Value() == false);
    CHECK(GBoolM2D3.Value() == true);

static GlobalStringS GStringS1("GStringS1");
static GlobalStringS GStringS2("GStringS2", StringS("20"));
static GlobalStringS GStringS3("GStringS3", GStringS2);

    CHECK(GStringS1.Value() == StringS());
    CHECK((StringS &)GStringS2 == "20");
    CHECK(GStringS3.Value() == "20");
    GStringS1 = GStringS3;
    CHECK(GStringS1.Value() == "20");
    GStringS1.Value() = "30";
    CHECK(GStringS1.Value() == "30");
    CHECK(GStringS3.Value() == "20");

static GlobalStringM GStringM1("GStringM1");
static GlobalStringM GStringM2("GStringM2", StringM("20"));
static GlobalStringM GStringM3("GStringM3", GStringM2);

    CHECK(GStringM1.Value() == StringM());
    CHECK((StringM &)GStringM2 == "20");
    CHECK(GStringM3.Value() == "20");
    GStringM1 = GStringM3;
    CHECK(GStringM1.Value() == "20");
    GStringM1.Value() = "30";
    CHECK(GStringM1.Value() == "30");
    CHECK(GStringM3.Value() == "20");

static GlobalStringS1D GStringS1D1("GStringS1D1");
static GlobalStringS1D GStringS1D2("GStringS1D2", StringS1D(4, "20"));
static GlobalStringS1D GStringS1D3("GStringS1D3", GStringS1D2);

    CHECK(GStringS1D1.Value().GetSize() == 0);
    CHECK((StringS1D &)GStringS1D2 == "20");
    CHECK(GStringS1D3.Value() == "20");
    GStringS1D1 = GStringS1D3;
    CHECK(GStringS1D1.Value() == "20");
    GStringS1D1.Value() = "30";
    CHECK(GStringS1D1.Value() == "30");
    CHECK(GStringS1D3.Value() == "20");

static GlobalStringM1D GStringM1D1("GStringM1D1");
static GlobalStringM1D GStringM1D2("GStringM1D2", StringM1D(4, "20"));
static GlobalStringM1D GStringM1D3("GStringM1D3", GStringM1D2);

    CHECK(GStringM1D1.Value().GetSize() == 0);
    CHECK((StringM1D &)GStringM1D2 == "20");
    CHECK(GStringM1D3.Value() == "20");
    GStringM1D1 = GStringM1D3;
    CHECK(GStringM1D1.Value() == "20");
    GStringM1D1.Value() = "30";
    CHECK(GStringM1D1.Value() == "30");
    CHECK(GStringM1D3.Value() == "20");

static GlobalStringS2D GStringS2D1("GStringS2D1");
static GlobalStringS2D GStringS2D2("GStringS2D2", StringS2D(2, 4, "20"));
static GlobalStringS2D GStringS2D3("GStringS2D3", GStringS2D2);

    CHECK(GStringS2D1.Value().GetSize() == 0);
    CHECK((StringS2D &)GStringS2D2 == "20");
    CHECK(GStringS2D3.Value() == "20");
    GStringS2D1 = GStringS2D3;
    CHECK(GStringS2D1.Value() == "20");
    GStringS2D1.Value() = "30";
    CHECK(GStringS2D1.Value() == "30");
    CHECK(GStringS2D3.Value() == "20");

static GlobalStringM2D GStringM2D1("GStringM2D1");
static GlobalStringM2D GStringM2D2("GStringM2D2", StringM2D(2, 4, "20"));
static GlobalStringM2D GStringM2D3("GStringM2D3", GStringM2D2);

    CHECK(GStringM2D1.Value().GetSize() == 0);
    CHECK((StringM2D &)GStringM2D2 == "20");
    CHECK(GStringM2D3.Value() == "20");
    GStringM2D1 = GStringM2D3;
    CHECK(GStringM2D1.Value() == "20");
    GStringM2D1.Value() = "30";
    CHECK(GStringM2D1.Value() == "30");
    CHECK(GStringM2D3.Value() == "20");

static GlobalStringSL GStringSL1("GStringSL1");
static GlobalStringSL GStringSL2("GStringSL2", StringSL(4, "20"));
static GlobalStringSL GStringSL3("GStringSL3", GStringSL2);

    CHECK(GStringSL1.Value().GetSize() == 0);
    CHECK((StringSL &)GStringSL2 == "20");
    CHECK(GStringSL3.Value() == "20");
    GStringSL1 = GStringSL3;
    CHECK(GStringSL1.Value() == "20");
    GStringSL1.Value() = "30";
    CHECK(GStringSL1.Value() == "30");
    CHECK(GStringSL3.Value() == "20");

static GlobalStringML GStringML1("GStringML1");
static GlobalStringML GStringML2("GStringML2", StringML(4, "20"));
static GlobalStringML GStringML3("GStringML3", GStringML2);

    CHECK(GStringML1.Value().GetSize() == 0);
    CHECK((StringML &)GStringML2 == "20");
    CHECK(GStringML3.Value() == "20");
    GStringML1 = GStringML3;
    CHECK(GStringML1.Value() == "20");
    GStringML1.Value() = "30";
    CHECK(GStringML1.Value() == "30");
    CHECK(GStringML3.Value() == "20");

static GlobalEnumS<TM_RESULT> GEnumS1("GEnumS1");
static GlobalEnumS<TM_RESULT> GEnumS2("GEnumS2", EnumS<TM_RESULT>(TM_PASS));
static GlobalEnumS<TM_RESULT> GEnumS3("GEnumS3", GEnumS2);

    CHECK(GEnumS1.Value() == EnumS<TM_RESULT>());
    CHECK((EnumS<TM_RESULT> &)GEnumS2 == TM_PASS);
    CHECK(GEnumS3.Value() == TM_PASS);
    GEnumS1 = GEnumS3;
    CHECK(GEnumS1.Value() == TM_PASS);
    GEnumS1.Value() = TM_FAIL;
    CHECK(GEnumS1.Value() == TM_FAIL);
    CHECK(GEnumS3.Value() == TM_PASS);

static GlobalEnumM<TM_RESULT> GEnumM1("GEnumM1");
static GlobalEnumM<TM_RESULT> GEnumM2("GEnumM2", EnumM<TM_RESULT>(TM_PASS));
static GlobalEnumM<TM_RESULT> GEnumM3("GEnumM3", GEnumM2);

    CHECK(GEnumM1.Value() == EnumM<TM_RESULT>());
    CHECK((EnumM<TM_RESULT> &)GEnumM2 == TM_PASS);
    CHECK(GEnumM3.Value() == TM_PASS);
    GEnumM1 = GEnumM3;
    CHECK(GEnumM1.Value() == TM_PASS);
    GEnumM1.Value() = TM_FAIL;
    CHECK(GEnumM1.Value() == TM_FAIL);
    CHECK(GEnumM3.Value() == TM_PASS);

static GlobalEnumS1D<TM_RESULT> GEnumS1D1("GEnumS1D1");
static GlobalEnumS1D<TM_RESULT> GEnumS1D2("GEnumS1D2", EnumS1D<TM_RESULT>(4, TM_PASS));
static GlobalEnumS1D<TM_RESULT> GEnumS1D3("GEnumS1D3", GEnumS1D2);

    CHECK(GEnumS1D1.Value().GetSize() == 0);
    CHECK((EnumS1D<TM_RESULT> &)GEnumS1D2 == TM_PASS);
    CHECK(GEnumS1D3.Value() == TM_PASS);
    GEnumS1D1 = GEnumS1D3;
    CHECK(GEnumS1D1.Value() == TM_PASS);
    GEnumS1D1.Value() = TM_FAIL;
    CHECK(GEnumS1D1.Value() == TM_FAIL);
    CHECK(GEnumS1D3.Value() == TM_PASS);

static GlobalEnumM1D<TM_RESULT> GEnumM1D1("GEnumM1D1");
static GlobalEnumM1D<TM_RESULT> GEnumM1D2("GEnumM1D2", EnumM1D<TM_RESULT>(4, TM_PASS));
static GlobalEnumM1D<TM_RESULT> GEnumM1D3("GEnumM1D3", GEnumM1D2);

    CHECK(GEnumM1D1.Value().GetSize() == 0);
    CHECK((EnumM1D<TM_RESULT> &)GEnumM1D2 == TM_PASS);
    CHECK(GEnumM1D3.Value() == TM_PASS);
    GEnumM1D1 = GEnumM1D3;
    CHECK(GEnumM1D1.Value() == TM_PASS);
    GEnumM1D1.Value() = TM_FAIL;
    CHECK(GEnumM1D1.Value() == TM_FAIL);
    CHECK(GEnumM1D3.Value() == TM_PASS);

static GlobalEnumS2D<TM_RESULT> GEnumS2D1("GEnumS2D1");
static GlobalEnumS2D<TM_RESULT> GEnumS2D2("GEnumS2D2", EnumS2D<TM_RESULT>(2, 4, TM_PASS));
static GlobalEnumS2D<TM_RESULT> GEnumS2D3("GEnumS2D3", GEnumS2D2);

    CHECK(GEnumS2D1.Value().GetSize() == 0);
    CHECK((EnumS2D<TM_RESULT> &)GEnumS2D2 == TM_PASS);
    CHECK(GEnumS2D3.Value() == TM_PASS);
    GEnumS2D1 = GEnumS2D3;
    CHECK(GEnumS2D1.Value() == TM_PASS);
    GEnumS2D1.Value() = TM_FAIL;
    CHECK(GEnumS2D1.Value() == TM_FAIL);
    CHECK(GEnumS2D3.Value() == TM_PASS);

static GlobalEnumM2D<TM_RESULT> GEnumM2D1("GEnumM2D1");
static GlobalEnumM2D<TM_RESULT> GEnumM2D2("GEnumM2D2", EnumM2D<TM_RESULT>(2, 4, TM_PASS));
static GlobalEnumM2D<TM_RESULT> GEnumM2D3("GEnumM2D3", GEnumM2D2);

    CHECK(GEnumM2D1.Value().GetSize() == 0);
    CHECK((EnumM2D<TM_RESULT> &)GEnumM2D2 == TM_PASS);
    CHECK(GEnumM2D3.Value() == TM_PASS);
    GEnumM2D1 = GEnumM2D3;
    CHECK(GEnumM2D1.Value() == TM_PASS);
    GEnumM2D1.Value() = TM_FAIL;
    CHECK(GEnumM2D1.Value() == TM_FAIL);
    CHECK(GEnumM2D3.Value() == TM_PASS);

static GlobalEnumSL<TM_RESULT> GEnumSL1("GEnumSL1");
static GlobalEnumSL<TM_RESULT> GEnumSL2("GEnumSL2", EnumSL<TM_RESULT>(4, TM_PASS));
static GlobalEnumSL<TM_RESULT> GEnumSL3("GEnumSL3", GEnumSL2);

    CHECK(GEnumSL1.Value().GetSize() == 0);
    CHECK((EnumSL<TM_RESULT> &)GEnumSL2 == TM_PASS);
    CHECK(GEnumSL3.Value() == TM_PASS);
    GEnumSL1 = GEnumSL3;
    CHECK(GEnumSL1.Value() == TM_PASS);
    GEnumSL1.Value() = TM_FAIL;
    CHECK(GEnumSL1.Value() == TM_FAIL);
    CHECK(GEnumSL3.Value() == TM_PASS);

static GlobalEnumML<TM_RESULT> GEnumML1("GEnumML1");
static GlobalEnumML<TM_RESULT> GEnumML2("GEnumML2", EnumML<TM_RESULT>(4, TM_PASS));
static GlobalEnumML<TM_RESULT> GEnumML3("GEnumML3", GEnumML2);

    CHECK(GEnumML1.Value().GetSize() == 0);
    CHECK((EnumML<TM_RESULT> &)GEnumML2 == TM_PASS);
    CHECK(GEnumML3.Value() == TM_PASS);
    GEnumML1 = GEnumML3;
    CHECK(GEnumML1.Value() == TM_PASS);
    GEnumML1.Value() = TM_FAIL;
    CHECK(GEnumML1.Value() == TM_FAIL);
    CHECK(GEnumML3.Value() == TM_PASS);

static GlobalArrayOfIntS GArrayOfIntS1("GArrayOfIntS1");
static GlobalArrayOfIntS GArrayOfIntS2("GArrayOfIntS2", ArrayOfIntS(2, IntS(20)));
static GlobalArrayOfIntS GArrayOfIntS3("GArrayOfIntS3", GArrayOfIntS2);

    CHECK(GArrayOfIntS1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntS &)GArrayOfIntS2)[0] == 20);
    CHECK(GArrayOfIntS3.Value()[0] == 20);
    GArrayOfIntS1 = GArrayOfIntS3;
    CHECK(GArrayOfIntS1.Value()[0] == 20);
    GArrayOfIntS1.Value()[0] = 30;
    CHECK(GArrayOfIntS1.Value()[0] == 30);
    CHECK(GArrayOfIntS3.Value()[0] == 20);

static GlobalArrayOfIntM GArrayOfIntM1("GArrayOfIntM1");
static GlobalArrayOfIntM GArrayOfIntM2("GArrayOfIntM2", ArrayOfIntM(2, IntM(20)));
static GlobalArrayOfIntM GArrayOfIntM3("GArrayOfIntM3", GArrayOfIntM2);

    CHECK(GArrayOfIntM1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntM &)GArrayOfIntM2)[0] == 20);
    CHECK(GArrayOfIntM3.Value()[0] == 20);
    GArrayOfIntM1 = GArrayOfIntM3;
    CHECK(GArrayOfIntM1.Value()[0] == 20);
    GArrayOfIntM1.Value()[0] = 30;
    CHECK(GArrayOfIntM1.Value()[0] == 30);
    CHECK(GArrayOfIntM3.Value()[0] == 20);

static GlobalArrayOfIntS1D GArrayOfIntS1D1("GArrayOfIntS1D1");
static GlobalArrayOfIntS1D GArrayOfIntS1D2("GArrayOfIntS1D2", ArrayOfIntS1D(2, IntS1D(4, 20)));
static GlobalArrayOfIntS1D GArrayOfIntS1D3("GArrayOfIntS1D3", GArrayOfIntS1D2);

    CHECK(GArrayOfIntS1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntS1D &)GArrayOfIntS1D2)[0] == 20);
    CHECK(GArrayOfIntS1D3.Value()[0] == 20);
    GArrayOfIntS1D1 = GArrayOfIntS1D3;
    CHECK(GArrayOfIntS1D1.Value()[0] == 20);
    GArrayOfIntS1D1.Value()[0] = 30;
    CHECK(GArrayOfIntS1D1.Value()[0] == 30);
    CHECK(GArrayOfIntS1D3.Value()[0] == 20);

static GlobalArrayOfIntM1D GArrayOfIntM1D1("GArrayOfIntM1D1");
static GlobalArrayOfIntM1D GArrayOfIntM1D2("GArrayOfIntM1D2", ArrayOfIntM1D(2, IntM1D(4, 20)));
static GlobalArrayOfIntM1D GArrayOfIntM1D3("GArrayOfIntM1D3", GArrayOfIntM1D2);

    CHECK(GArrayOfIntM1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntM1D &)GArrayOfIntM1D2)[0] == 20);
    CHECK(GArrayOfIntM1D3.Value()[0] == 20);
    GArrayOfIntM1D1 = GArrayOfIntM1D3;
    CHECK(GArrayOfIntM1D1.Value()[0] == 20);
    GArrayOfIntM1D1.Value()[0] = 30;
    CHECK(GArrayOfIntM1D1.Value()[0] == 30);
    CHECK(GArrayOfIntM1D3.Value()[0] == 20);

static GlobalArrayOfIntS2D GArrayOfIntS2D1("GArrayOfIntS2D1");
static GlobalArrayOfIntS2D GArrayOfIntS2D2("GArrayOfIntS2D2", ArrayOfIntS2D(2, IntS2D(2, 4, 20)));
static GlobalArrayOfIntS2D GArrayOfIntS2D3("GArrayOfIntS2D3", GArrayOfIntS2D2);

    CHECK(GArrayOfIntS2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntS2D &)GArrayOfIntS2D2)[0] == 20);
    CHECK(GArrayOfIntS2D3.Value()[0] == 20);
    GArrayOfIntS2D1 = GArrayOfIntS2D3;
    CHECK(GArrayOfIntS2D1.Value()[0] == 20);
    GArrayOfIntS2D1.Value()[0] = 30;
    CHECK(GArrayOfIntS2D1.Value()[0] == 30);
    CHECK(GArrayOfIntS2D3.Value()[0] == 20);

static GlobalArrayOfIntM2D GArrayOfIntM2D1("GArrayOfIntM2D1");
static GlobalArrayOfIntM2D GArrayOfIntM2D2("GArrayOfIntM2D2", ArrayOfIntM2D(2, IntM2D(2, 4, 20)));
static GlobalArrayOfIntM2D GArrayOfIntM2D3("GArrayOfIntM2D3", GArrayOfIntM2D2);

    CHECK(GArrayOfIntM2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntM2D &)GArrayOfIntM2D2)[0] == 20);
    CHECK(GArrayOfIntM2D3.Value()[0] == 20);
    GArrayOfIntM2D1 = GArrayOfIntM2D3;
    CHECK(GArrayOfIntM2D1.Value()[0] == 20);
    GArrayOfIntM2D1.Value()[0] = 30;
    CHECK(GArrayOfIntM2D1.Value()[0] == 30);
    CHECK(GArrayOfIntM2D3.Value()[0] == 20);

static GlobalArrayOfIntSL GArrayOfIntSL1("GArrayOfIntSL1");
static GlobalArrayOfIntSL GArrayOfIntSL2("GArrayOfIntSL2", ArrayOfIntSL(2, IntSL(4, 20)));
static GlobalArrayOfIntSL GArrayOfIntSL3("GArrayOfIntSL3", GArrayOfIntSL2);

    CHECK(GArrayOfIntSL1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntSL &)GArrayOfIntSL2)[0] == 20);
    CHECK(GArrayOfIntSL3.Value()[0] == 20);
    GArrayOfIntSL1 = GArrayOfIntSL3;
    CHECK(GArrayOfIntSL1.Value()[0] == 20);
    GArrayOfIntSL1.Value()[0] = 30;
    CHECK(GArrayOfIntSL1.Value()[0] == 30);
    CHECK(GArrayOfIntSL3.Value()[0] == 20);

static GlobalArrayOfIntML GArrayOfIntML1("GArrayOfIntML1");
static GlobalArrayOfIntML GArrayOfIntML2("GArrayOfIntML2", ArrayOfIntML(2, IntML(4, 20)));
static GlobalArrayOfIntML GArrayOfIntML3("GArrayOfIntML3", GArrayOfIntML2);

    CHECK(GArrayOfIntML1.Value().GetSize() == 0);
    CHECK(((ArrayOfIntML &)GArrayOfIntML2)[0] == 20);
    CHECK(GArrayOfIntML3.Value()[0] == 20);
    GArrayOfIntML1 = GArrayOfIntML3;
    CHECK(GArrayOfIntML1.Value()[0] == 20);
    GArrayOfIntML1.Value()[0] = 30;
    CHECK(GArrayOfIntML1.Value()[0] == 30);
    CHECK(GArrayOfIntML3.Value()[0] == 20);

static GlobalArrayOfUnsignedS GArrayOfUnsignedS1("GArrayOfUnsignedS1");
static GlobalArrayOfUnsignedS GArrayOfUnsignedS2("GArrayOfUnsignedS2", ArrayOfUnsignedS(2, UnsignedS(20)));
static GlobalArrayOfUnsignedS GArrayOfUnsignedS3("GArrayOfUnsignedS3", GArrayOfUnsignedS2);

    CHECK(GArrayOfUnsignedS1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedS &)GArrayOfUnsignedS2)[0] == 20);
    CHECK(GArrayOfUnsignedS3.Value()[0] == 20);
    GArrayOfUnsignedS1 = GArrayOfUnsignedS3;
    CHECK(GArrayOfUnsignedS1.Value()[0] == 20);
    GArrayOfUnsignedS1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedS1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedS3.Value()[0] == 20);

static GlobalArrayOfUnsignedM GArrayOfUnsignedM1("GArrayOfUnsignedM1");
static GlobalArrayOfUnsignedM GArrayOfUnsignedM2("GArrayOfUnsignedM2", ArrayOfUnsignedM(2, UnsignedM(20)));
static GlobalArrayOfUnsignedM GArrayOfUnsignedM3("GArrayOfUnsignedM3", GArrayOfUnsignedM2);

    CHECK(GArrayOfUnsignedM1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedM &)GArrayOfUnsignedM2)[0] == 20);
    CHECK(GArrayOfUnsignedM3.Value()[0] == 20);
    GArrayOfUnsignedM1 = GArrayOfUnsignedM3;
    CHECK(GArrayOfUnsignedM1.Value()[0] == 20);
    GArrayOfUnsignedM1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedM1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedM3.Value()[0] == 20);

static GlobalArrayOfUnsignedS1D GArrayOfUnsignedS1D1("GArrayOfUnsignedS1D1");
static GlobalArrayOfUnsignedS1D GArrayOfUnsignedS1D2("GArrayOfUnsignedS1D2", ArrayOfUnsignedS1D(2, UnsignedS1D(4, 20)));
static GlobalArrayOfUnsignedS1D GArrayOfUnsignedS1D3("GArrayOfUnsignedS1D3", GArrayOfUnsignedS1D2);

    CHECK(GArrayOfUnsignedS1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedS1D &)GArrayOfUnsignedS1D2)[0] == 20);
    CHECK(GArrayOfUnsignedS1D3.Value()[0] == 20);
    GArrayOfUnsignedS1D1 = GArrayOfUnsignedS1D3;
    CHECK(GArrayOfUnsignedS1D1.Value()[0] == 20);
    GArrayOfUnsignedS1D1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedS1D1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedS1D3.Value()[0] == 20);

static GlobalArrayOfUnsignedM1D GArrayOfUnsignedM1D1("GArrayOfUnsignedM1D1");
static GlobalArrayOfUnsignedM1D GArrayOfUnsignedM1D2("GArrayOfUnsignedM1D2", ArrayOfUnsignedM1D(2, UnsignedM1D(4, 20)));
static GlobalArrayOfUnsignedM1D GArrayOfUnsignedM1D3("GArrayOfUnsignedM1D3", GArrayOfUnsignedM1D2);

    CHECK(GArrayOfUnsignedM1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedM1D &)GArrayOfUnsignedM1D2)[0] == 20);
    CHECK(GArrayOfUnsignedM1D3.Value()[0] == 20);
    GArrayOfUnsignedM1D1 = GArrayOfUnsignedM1D3;
    CHECK(GArrayOfUnsignedM1D1.Value()[0] == 20);
    GArrayOfUnsignedM1D1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedM1D1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedM1D3.Value()[0] == 20);

static GlobalArrayOfUnsignedS2D GArrayOfUnsignedS2D1("GArrayOfUnsignedS2D1");
static GlobalArrayOfUnsignedS2D GArrayOfUnsignedS2D2("GArrayOfUnsignedS2D2", ArrayOfUnsignedS2D(2, UnsignedS2D(2, 4, 20)));
static GlobalArrayOfUnsignedS2D GArrayOfUnsignedS2D3("GArrayOfUnsignedS2D3", GArrayOfUnsignedS2D2);

    CHECK(GArrayOfUnsignedS2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedS2D &)GArrayOfUnsignedS2D2)[0] == 20);
    CHECK(GArrayOfUnsignedS2D3.Value()[0] == 20);
    GArrayOfUnsignedS2D1 = GArrayOfUnsignedS2D3;
    CHECK(GArrayOfUnsignedS2D1.Value()[0] == 20);
    GArrayOfUnsignedS2D1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedS2D1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedS2D3.Value()[0] == 20);

static GlobalArrayOfUnsignedM2D GArrayOfUnsignedM2D1("GArrayOfUnsignedM2D1");
static GlobalArrayOfUnsignedM2D GArrayOfUnsignedM2D2("GArrayOfUnsignedM2D2", ArrayOfUnsignedM2D(2, UnsignedM2D(2, 4, 20)));
static GlobalArrayOfUnsignedM2D GArrayOfUnsignedM2D3("GArrayOfUnsignedM2D3", GArrayOfUnsignedM2D2);

    CHECK(GArrayOfUnsignedM2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedM2D &)GArrayOfUnsignedM2D2)[0] == 20);
    CHECK(GArrayOfUnsignedM2D3.Value()[0] == 20);
    GArrayOfUnsignedM2D1 = GArrayOfUnsignedM2D3;
    CHECK(GArrayOfUnsignedM2D1.Value()[0] == 20);
    GArrayOfUnsignedM2D1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedM2D1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedM2D3.Value()[0] == 20);

static GlobalArrayOfUnsignedSL GArrayOfUnsignedSL1("GArrayOfUnsignedSL1");
static GlobalArrayOfUnsignedSL GArrayOfUnsignedSL2("GArrayOfUnsignedSL2", ArrayOfUnsignedSL(2, UnsignedSL(4, 20)));
static GlobalArrayOfUnsignedSL GArrayOfUnsignedSL3("GArrayOfUnsignedSL3", GArrayOfUnsignedSL2);

    CHECK(GArrayOfUnsignedSL1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedSL &)GArrayOfUnsignedSL2)[0] == 20);
    CHECK(GArrayOfUnsignedSL3.Value()[0] == 20);
    GArrayOfUnsignedSL1 = GArrayOfUnsignedSL3;
    CHECK(GArrayOfUnsignedSL1.Value()[0] == 20);
    GArrayOfUnsignedSL1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedSL1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedSL3.Value()[0] == 20);

static GlobalArrayOfUnsignedML GArrayOfUnsignedML1("GArrayOfUnsignedML1");
static GlobalArrayOfUnsignedML GArrayOfUnsignedML2("GArrayOfUnsignedML2", ArrayOfUnsignedML(2, UnsignedML(4, 20)));
static GlobalArrayOfUnsignedML GArrayOfUnsignedML3("GArrayOfUnsignedML3", GArrayOfUnsignedML2);

    CHECK(GArrayOfUnsignedML1.Value().GetSize() == 0);
    CHECK(((ArrayOfUnsignedML &)GArrayOfUnsignedML2)[0] == 20);
    CHECK(GArrayOfUnsignedML3.Value()[0] == 20);
    GArrayOfUnsignedML1 = GArrayOfUnsignedML3;
    CHECK(GArrayOfUnsignedML1.Value()[0] == 20);
    GArrayOfUnsignedML1.Value()[0] = 30;
    CHECK(GArrayOfUnsignedML1.Value()[0] == 30);
    CHECK(GArrayOfUnsignedML3.Value()[0] == 20);

static GlobalArrayOfFloatS GArrayOfFloatS1("GArrayOfFloatS1");
static GlobalArrayOfFloatS GArrayOfFloatS2("GArrayOfFloatS2", ArrayOfFloatS(2, FloatS(20)));
static GlobalArrayOfFloatS GArrayOfFloatS3("GArrayOfFloatS3", GArrayOfFloatS2);

    CHECK(GArrayOfFloatS1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatS &)GArrayOfFloatS2)[0] == 20);
    CHECK(GArrayOfFloatS3.Value()[0] == 20);
    GArrayOfFloatS1 = GArrayOfFloatS3;
    CHECK(GArrayOfFloatS1.Value()[0] == 20);
    GArrayOfFloatS1.Value()[0] = 30;
    CHECK(GArrayOfFloatS1.Value()[0] == 30);
    CHECK(GArrayOfFloatS3.Value()[0] == 20);

static GlobalArrayOfFloatM GArrayOfFloatM1("GArrayOfFloatM1");
static GlobalArrayOfFloatM GArrayOfFloatM2("GArrayOfFloatM2", ArrayOfFloatM(2, FloatM(20)));
static GlobalArrayOfFloatM GArrayOfFloatM3("GArrayOfFloatM3", GArrayOfFloatM2);

    CHECK(GArrayOfFloatM1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatM &)GArrayOfFloatM2)[0] == 20);
    CHECK(GArrayOfFloatM3.Value()[0] == 20);
    GArrayOfFloatM1 = GArrayOfFloatM3;
    CHECK(GArrayOfFloatM1.Value()[0] == 20);
    GArrayOfFloatM1.Value()[0] = 30;
    CHECK(GArrayOfFloatM1.Value()[0] == 30);
    CHECK(GArrayOfFloatM3.Value()[0] == 20);

static GlobalArrayOfFloatS1D GArrayOfFloatS1D1("GArrayOfFloatS1D1");
static GlobalArrayOfFloatS1D GArrayOfFloatS1D2("GArrayOfFloatS1D2", ArrayOfFloatS1D(2, FloatS1D(4, 20)));
static GlobalArrayOfFloatS1D GArrayOfFloatS1D3("GArrayOfFloatS1D3", GArrayOfFloatS1D2);

    CHECK(GArrayOfFloatS1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatS1D &)GArrayOfFloatS1D2)[0] == 20);
    CHECK(GArrayOfFloatS1D3.Value()[0] == 20);
    GArrayOfFloatS1D1 = GArrayOfFloatS1D3;
    CHECK(GArrayOfFloatS1D1.Value()[0] == 20);
    GArrayOfFloatS1D1.Value()[0] = 30;
    CHECK(GArrayOfFloatS1D1.Value()[0] == 30);
    CHECK(GArrayOfFloatS1D3.Value()[0] == 20);

static GlobalArrayOfFloatM1D GArrayOfFloatM1D1("GArrayOfFloatM1D1");
static GlobalArrayOfFloatM1D GArrayOfFloatM1D2("GArrayOfFloatM1D2", ArrayOfFloatM1D(2, FloatM1D(4, 20)));
static GlobalArrayOfFloatM1D GArrayOfFloatM1D3("GArrayOfFloatM1D3", GArrayOfFloatM1D2);

    CHECK(GArrayOfFloatM1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatM1D &)GArrayOfFloatM1D2)[0] == 20);
    CHECK(GArrayOfFloatM1D3.Value()[0] == 20);
    GArrayOfFloatM1D1 = GArrayOfFloatM1D3;
    CHECK(GArrayOfFloatM1D1.Value()[0] == 20);
    GArrayOfFloatM1D1.Value()[0] = 30;
    CHECK(GArrayOfFloatM1D1.Value()[0] == 30);
    CHECK(GArrayOfFloatM1D3.Value()[0] == 20);

static GlobalArrayOfFloatS2D GArrayOfFloatS2D1("GArrayOfFloatS2D1");
static GlobalArrayOfFloatS2D GArrayOfFloatS2D2("GArrayOfFloatS2D2", ArrayOfFloatS2D(2, FloatS2D(2, 4, 20)));
static GlobalArrayOfFloatS2D GArrayOfFloatS2D3("GArrayOfFloatS2D3", GArrayOfFloatS2D2);

    CHECK(GArrayOfFloatS2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatS2D &)GArrayOfFloatS2D2)[0] == 20);
    CHECK(GArrayOfFloatS2D3.Value()[0] == 20);
    GArrayOfFloatS2D1 = GArrayOfFloatS2D3;
    CHECK(GArrayOfFloatS2D1.Value()[0] == 20);
    GArrayOfFloatS2D1.Value()[0] = 30;
    CHECK(GArrayOfFloatS2D1.Value()[0] == 30);
    CHECK(GArrayOfFloatS2D3.Value()[0] == 20);

static GlobalArrayOfFloatM2D GArrayOfFloatM2D1("GArrayOfFloatM2D1");
static GlobalArrayOfFloatM2D GArrayOfFloatM2D2("GArrayOfFloatM2D2", ArrayOfFloatM2D(2, FloatM2D(2, 4, 20)));
static GlobalArrayOfFloatM2D GArrayOfFloatM2D3("GArrayOfFloatM2D3", GArrayOfFloatM2D2);

    CHECK(GArrayOfFloatM2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatM2D &)GArrayOfFloatM2D2)[0] == 20);
    CHECK(GArrayOfFloatM2D3.Value()[0] == 20);
    GArrayOfFloatM2D1 = GArrayOfFloatM2D3;
    CHECK(GArrayOfFloatM2D1.Value()[0] == 20);
    GArrayOfFloatM2D1.Value()[0] = 30;
    CHECK(GArrayOfFloatM2D1.Value()[0] == 30);
    CHECK(GArrayOfFloatM2D3.Value()[0] == 20);

static GlobalArrayOfFloatSL GArrayOfFloatSL1("GArrayOfFloatSL1");
static GlobalArrayOfFloatSL GArrayOfFloatSL2("GArrayOfFloatSL2", ArrayOfFloatSL(2, FloatSL(4, 20)));
static GlobalArrayOfFloatSL GArrayOfFloatSL3("GArrayOfFloatSL3", GArrayOfFloatSL2);

    CHECK(GArrayOfFloatSL1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatSL &)GArrayOfFloatSL2)[0] == 20);
    CHECK(GArrayOfFloatSL3.Value()[0] == 20);
    GArrayOfFloatSL1 = GArrayOfFloatSL3;
    CHECK(GArrayOfFloatSL1.Value()[0] == 20);
    GArrayOfFloatSL1.Value()[0] = 30;
    CHECK(GArrayOfFloatSL1.Value()[0] == 30);
    CHECK(GArrayOfFloatSL3.Value()[0] == 20);

static GlobalArrayOfFloatML GArrayOfFloatML1("GArrayOfFloatML1");
static GlobalArrayOfFloatML GArrayOfFloatML2("GArrayOfFloatML2", ArrayOfFloatML(2, FloatML(4, 20)));
static GlobalArrayOfFloatML GArrayOfFloatML3("GArrayOfFloatML3", GArrayOfFloatML2);

    CHECK(GArrayOfFloatML1.Value().GetSize() == 0);
    CHECK(((ArrayOfFloatML &)GArrayOfFloatML2)[0] == 20);
    CHECK(GArrayOfFloatML3.Value()[0] == 20);
    GArrayOfFloatML1 = GArrayOfFloatML3;
    CHECK(GArrayOfFloatML1.Value()[0] == 20);
    GArrayOfFloatML1.Value()[0] = 30;
    CHECK(GArrayOfFloatML1.Value()[0] == 30);
    CHECK(GArrayOfFloatML3.Value()[0] == 20);

static GlobalArrayOfBoolS GArrayOfBoolS1("GArrayOfBoolS1");
static GlobalArrayOfBoolS GArrayOfBoolS2("GArrayOfBoolS2", ArrayOfBoolS(2, BoolS(true)));
static GlobalArrayOfBoolS GArrayOfBoolS3("GArrayOfBoolS3", GArrayOfBoolS2);

    CHECK(GArrayOfBoolS1.Value().GetSize() == 0);
    CHECK(((ArrayOfBoolS &)GArrayOfBoolS2)[0] == true);
    CHECK(GArrayOfBoolS3.Value()[0] == true);
    GArrayOfBoolS1 = GArrayOfBoolS3;
    CHECK(GArrayOfBoolS1.Value()[0] == true);
    GArrayOfBoolS1.Value()[0] = false;
    CHECK(GArrayOfBoolS1.Value()[0] == false);
    CHECK(GArrayOfBoolS3.Value()[0] == true);

static GlobalArrayOfBoolM GArrayOfBoolM1("GArrayOfBoolM1");
static GlobalArrayOfBoolM GArrayOfBoolM2("GArrayOfBoolM2", ArrayOfBoolM(2, BoolM(true)));
static GlobalArrayOfBoolM GArrayOfBoolM3("GArrayOfBoolM3", GArrayOfBoolM2);

    CHECK(GArrayOfBoolM1.Value().GetSize() == 0);
    CHECK(((ArrayOfBoolM &)GArrayOfBoolM2)[0] == true);
    CHECK(GArrayOfBoolM3.Value()[0] == true);
    GArrayOfBoolM1 = GArrayOfBoolM3;
    CHECK(GArrayOfBoolM1.Value()[0] == true);
    GArrayOfBoolM1.Value()[0] = false;
    CHECK(GArrayOfBoolM1.Value()[0] == false);
    CHECK(GArrayOfBoolM3.Value()[0] == true);

static GlobalArrayOfBoolS1D GArrayOfBoolS1D1("GArrayOfBoolS1D1");
static GlobalArrayOfBoolS1D GArrayOfBoolS1D2("GArrayOfBoolS1D2", ArrayOfBoolS1D(2, BoolS1D(4, true)));
static GlobalArrayOfBoolS1D GArrayOfBoolS1D3("GArrayOfBoolS1D3", GArrayOfBoolS1D2);

    CHECK(GArrayOfBoolS1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfBoolS1D &)GArrayOfBoolS1D2)[0] == true);
    CHECK(GArrayOfBoolS1D3.Value()[0] == true);
    GArrayOfBoolS1D1 = GArrayOfBoolS1D3;
    CHECK(GArrayOfBoolS1D1.Value()[0] == true);
    GArrayOfBoolS1D1.Value()[0] = false;
    CHECK(GArrayOfBoolS1D1.Value()[0] == false);
    CHECK(GArrayOfBoolS1D3.Value()[0] == true);

static GlobalArrayOfBoolM1D GArrayOfBoolM1D1("GArrayOfBoolM1D1");
static GlobalArrayOfBoolM1D GArrayOfBoolM1D2("GArrayOfBoolM1D2", ArrayOfBoolM1D(2, BoolM1D(4, true)));
static GlobalArrayOfBoolM1D GArrayOfBoolM1D3("GArrayOfBoolM1D3", GArrayOfBoolM1D2);

    CHECK(GArrayOfBoolM1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfBoolM1D &)GArrayOfBoolM1D2)[0] == true);
    CHECK(GArrayOfBoolM1D3.Value()[0] == true);
    GArrayOfBoolM1D1 = GArrayOfBoolM1D3;
    CHECK(GArrayOfBoolM1D1.Value()[0] == true);
    GArrayOfBoolM1D1.Value()[0] = false;
    CHECK(GArrayOfBoolM1D1.Value()[0] == false);
    CHECK(GArrayOfBoolM1D3.Value()[0] == true);

static GlobalArrayOfBoolS2D GArrayOfBoolS2D1("GArrayOfBoolS2D1");
static GlobalArrayOfBoolS2D GArrayOfBoolS2D2("GArrayOfBoolS2D2", ArrayOfBoolS2D(2, BoolS2D(2, 4, true)));
static GlobalArrayOfBoolS2D GArrayOfBoolS2D3("GArrayOfBoolS2D3", GArrayOfBoolS2D2);

    CHECK(GArrayOfBoolS2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfBoolS2D &)GArrayOfBoolS2D2)[0] == true);
    CHECK(GArrayOfBoolS2D3.Value()[0] == true);
    GArrayOfBoolS2D1 = GArrayOfBoolS2D3;
    CHECK(GArrayOfBoolS2D1.Value()[0] == true);
    GArrayOfBoolS2D1.Value()[0] = false;
    CHECK(GArrayOfBoolS2D1.Value()[0] == false);
    CHECK(GArrayOfBoolS2D3.Value()[0] == true);

static GlobalArrayOfBoolM2D GArrayOfBoolM2D1("GArrayOfBoolM2D1");
static GlobalArrayOfBoolM2D GArrayOfBoolM2D2("GArrayOfBoolM2D2", ArrayOfBoolM2D(2, BoolM2D(2, 4, true)));
static GlobalArrayOfBoolM2D GArrayOfBoolM2D3("GArrayOfBoolM2D3", GArrayOfBoolM2D2);

    CHECK(GArrayOfBoolM2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfBoolM2D &)GArrayOfBoolM2D2)[0] == true);
    CHECK(GArrayOfBoolM2D3.Value()[0] == true);
    GArrayOfBoolM2D1 = GArrayOfBoolM2D3;
    CHECK(GArrayOfBoolM2D1.Value()[0] == true);
    GArrayOfBoolM2D1.Value()[0] = false;
    CHECK(GArrayOfBoolM2D1.Value()[0] == false);
    CHECK(GArrayOfBoolM2D3.Value()[0] == true);

static GlobalArrayOfStringS GArrayOfStringS1("GArrayOfStringS1");
static GlobalArrayOfStringS GArrayOfStringS2("GArrayOfStringS2", ArrayOfStringS(2, StringS("20")));
static GlobalArrayOfStringS GArrayOfStringS3("GArrayOfStringS3", GArrayOfStringS2);

    CHECK(GArrayOfStringS1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringS &)GArrayOfStringS2)[0] == "20");
    CHECK(GArrayOfStringS3.Value()[0] == "20");
    GArrayOfStringS1 = GArrayOfStringS3;
    CHECK(GArrayOfStringS1.Value()[0] == "20");
    GArrayOfStringS1.Value()[0] = "30";
    CHECK(GArrayOfStringS1.Value()[0] == "30");
    CHECK(GArrayOfStringS3.Value()[0] == "20");

static GlobalArrayOfStringM GArrayOfStringM1("GArrayOfStringM1");
static GlobalArrayOfStringM GArrayOfStringM2("GArrayOfStringM2", ArrayOfStringM(2, StringM("20")));
static GlobalArrayOfStringM GArrayOfStringM3("GArrayOfStringM3", GArrayOfStringM2);

    CHECK(GArrayOfStringM1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringM &)GArrayOfStringM2)[0] == "20");
    CHECK(GArrayOfStringM3.Value()[0] == "20");
    GArrayOfStringM1 = GArrayOfStringM3;
    CHECK(GArrayOfStringM1.Value()[0] == "20");
    GArrayOfStringM1.Value()[0] = "30";
    CHECK(GArrayOfStringM1.Value()[0] == "30");
    CHECK(GArrayOfStringM3.Value()[0] == "20");

static GlobalArrayOfStringS1D GArrayOfStringS1D1("GArrayOfStringS1D1");
static GlobalArrayOfStringS1D GArrayOfStringS1D2("GArrayOfStringS1D2", ArrayOfStringS1D(2, StringS1D(4, "20")));
static GlobalArrayOfStringS1D GArrayOfStringS1D3("GArrayOfStringS1D3", GArrayOfStringS1D2);

    CHECK(GArrayOfStringS1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringS1D &)GArrayOfStringS1D2)[0] == "20");
    CHECK(GArrayOfStringS1D3.Value()[0] == "20");
    GArrayOfStringS1D1 = GArrayOfStringS1D3;
    CHECK(GArrayOfStringS1D1.Value()[0] == "20");
    GArrayOfStringS1D1.Value()[0] = "30";
    CHECK(GArrayOfStringS1D1.Value()[0] == "30");
    CHECK(GArrayOfStringS1D3.Value()[0] == "20");

static GlobalArrayOfStringM1D GArrayOfStringM1D1("GArrayOfStringM1D1");
static GlobalArrayOfStringM1D GArrayOfStringM1D2("GArrayOfStringM1D2", ArrayOfStringM1D(2, StringM1D(4, "20")));
static GlobalArrayOfStringM1D GArrayOfStringM1D3("GArrayOfStringM1D3", GArrayOfStringM1D2);

    CHECK(GArrayOfStringM1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringM1D &)GArrayOfStringM1D2)[0] == "20");
    CHECK(GArrayOfStringM1D3.Value()[0] == "20");
    GArrayOfStringM1D1 = GArrayOfStringM1D3;
    CHECK(GArrayOfStringM1D1.Value()[0] == "20");
    GArrayOfStringM1D1.Value()[0] = "30";
    CHECK(GArrayOfStringM1D1.Value()[0] == "30");
    CHECK(GArrayOfStringM1D3.Value()[0] == "20");

static GlobalArrayOfStringS2D GArrayOfStringS2D1("GArrayOfStringS2D1");
static GlobalArrayOfStringS2D GArrayOfStringS2D2("GArrayOfStringS2D2", ArrayOfStringS2D(2, StringS2D(2, 4, "20")));
static GlobalArrayOfStringS2D GArrayOfStringS2D3("GArrayOfStringS2D3", GArrayOfStringS2D2);

    CHECK(GArrayOfStringS2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringS2D &)GArrayOfStringS2D2)[0] == "20");
    CHECK(GArrayOfStringS2D3.Value()[0] == "20");
    GArrayOfStringS2D1 = GArrayOfStringS2D3;
    CHECK(GArrayOfStringS2D1.Value()[0] == "20");
    GArrayOfStringS2D1.Value()[0] = "30";
    CHECK(GArrayOfStringS2D1.Value()[0] == "30");
    CHECK(GArrayOfStringS2D3.Value()[0] == "20");

static GlobalArrayOfStringM2D GArrayOfStringM2D1("GArrayOfStringM2D1");
static GlobalArrayOfStringM2D GArrayOfStringM2D2("GArrayOfStringM2D2", ArrayOfStringM2D(2, StringM2D(2, 4, "20")));
static GlobalArrayOfStringM2D GArrayOfStringM2D3("GArrayOfStringM2D3", GArrayOfStringM2D2);

    CHECK(GArrayOfStringM2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringM2D &)GArrayOfStringM2D2)[0] == "20");
    CHECK(GArrayOfStringM2D3.Value()[0] == "20");
    GArrayOfStringM2D1 = GArrayOfStringM2D3;
    CHECK(GArrayOfStringM2D1.Value()[0] == "20");
    GArrayOfStringM2D1.Value()[0] = "30";
    CHECK(GArrayOfStringM2D1.Value()[0] == "30");
    CHECK(GArrayOfStringM2D3.Value()[0] == "20");

static GlobalArrayOfStringSL GArrayOfStringSL1("GArrayOfStringSL1");
static GlobalArrayOfStringSL GArrayOfStringSL2("GArrayOfStringSL2", ArrayOfStringSL(2, StringSL(4, "20")));
static GlobalArrayOfStringSL GArrayOfStringSL3("GArrayOfStringSL3", GArrayOfStringSL2);

    CHECK(GArrayOfStringSL1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringSL &)GArrayOfStringSL2)[0] == "20");
    CHECK(GArrayOfStringSL3.Value()[0] == "20");
    GArrayOfStringSL1 = GArrayOfStringSL3;
    CHECK(GArrayOfStringSL1.Value()[0] == "20");
    GArrayOfStringSL1.Value()[0] = "30";
    CHECK(GArrayOfStringSL1.Value()[0] == "30");
    CHECK(GArrayOfStringSL3.Value()[0] == "20");

static GlobalArrayOfStringML GArrayOfStringML1("GArrayOfStringML1");
static GlobalArrayOfStringML GArrayOfStringML2("GArrayOfStringML2", ArrayOfStringML(2, StringML(4, "20")));
static GlobalArrayOfStringML GArrayOfStringML3("GArrayOfStringML3", GArrayOfStringML2);

    CHECK(GArrayOfStringML1.Value().GetSize() == 0);
    CHECK(((ArrayOfStringML &)GArrayOfStringML2)[0] == "20");
    CHECK(GArrayOfStringML3.Value()[0] == "20");
    GArrayOfStringML1 = GArrayOfStringML3;
    CHECK(GArrayOfStringML1.Value()[0] == "20");
    GArrayOfStringML1.Value()[0] = "30";
    CHECK(GArrayOfStringML1.Value()[0] == "30");
    CHECK(GArrayOfStringML3.Value()[0] == "20");

static GlobalArrayOfEnumS<TM_RESULT> GArrayOfEnumS1("GArrayOfEnumS1");
static GlobalArrayOfEnumS<TM_RESULT> GArrayOfEnumS2("GArrayOfEnumS2", ArrayOfEnumS<TM_RESULT>(2, EnumS<TM_RESULT>(TM_PASS)));
static GlobalArrayOfEnumS<TM_RESULT> GArrayOfEnumS3("GArrayOfEnumS3", GArrayOfEnumS2);

    CHECK(GArrayOfEnumS1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumS<TM_RESULT> &)GArrayOfEnumS2)[0] == TM_PASS);
    CHECK(GArrayOfEnumS3.Value()[0] == TM_PASS);
    GArrayOfEnumS1 = GArrayOfEnumS3;
    CHECK(GArrayOfEnumS1.Value()[0] == TM_PASS);
    GArrayOfEnumS1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumS1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumS3.Value()[0] == TM_PASS);

static GlobalArrayOfEnumM<TM_RESULT> GArrayOfEnumM1("GArrayOfEnumM1");
static GlobalArrayOfEnumM<TM_RESULT> GArrayOfEnumM2("GArrayOfEnumM2", ArrayOfEnumM<TM_RESULT>(2, EnumM<TM_RESULT>(TM_PASS)));
static GlobalArrayOfEnumM<TM_RESULT> GArrayOfEnumM3("GArrayOfEnumM3", GArrayOfEnumM2);

    CHECK(GArrayOfEnumM1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumM<TM_RESULT> &)GArrayOfEnumM2)[0] == TM_PASS);
    CHECK(GArrayOfEnumM3.Value()[0] == TM_PASS);
    GArrayOfEnumM1 = GArrayOfEnumM3;
    CHECK(GArrayOfEnumM1.Value()[0] == TM_PASS);
    GArrayOfEnumM1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumM1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumM3.Value()[0] == TM_PASS);

static GlobalArrayOfEnumS1D<TM_RESULT> GArrayOfEnumS1D1("GArrayOfEnumS1D1");
static GlobalArrayOfEnumS1D<TM_RESULT> GArrayOfEnumS1D2("GArrayOfEnumS1D2", ArrayOfEnumS1D<TM_RESULT>(2, EnumS1D<TM_RESULT>(4, TM_PASS)));
static GlobalArrayOfEnumS1D<TM_RESULT> GArrayOfEnumS1D3("GArrayOfEnumS1D3", GArrayOfEnumS1D2);

    CHECK(GArrayOfEnumS1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumS1D<TM_RESULT> &)GArrayOfEnumS1D2)[0] == TM_PASS);
    CHECK(GArrayOfEnumS1D3.Value()[0] == TM_PASS);
    GArrayOfEnumS1D1 = GArrayOfEnumS1D3;
    CHECK(GArrayOfEnumS1D1.Value()[0] == TM_PASS);
    GArrayOfEnumS1D1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumS1D1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumS1D3.Value()[0] == TM_PASS);

static GlobalArrayOfEnumM1D<TM_RESULT> GArrayOfEnumM1D1("GArrayOfEnumM1D1");
static GlobalArrayOfEnumM1D<TM_RESULT> GArrayOfEnumM1D2("GArrayOfEnumM1D2", ArrayOfEnumM1D<TM_RESULT>(2, EnumM1D<TM_RESULT>(4, TM_PASS)));
static GlobalArrayOfEnumM1D<TM_RESULT> GArrayOfEnumM1D3("GArrayOfEnumM1D3", GArrayOfEnumM1D2);

    CHECK(GArrayOfEnumM1D1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumM1D<TM_RESULT> &)GArrayOfEnumM1D2)[0] == TM_PASS);
    CHECK(GArrayOfEnumM1D3.Value()[0] == TM_PASS);
    GArrayOfEnumM1D1 = GArrayOfEnumM1D3;
    CHECK(GArrayOfEnumM1D1.Value()[0] == TM_PASS);
    GArrayOfEnumM1D1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumM1D1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumM1D3.Value()[0] == TM_PASS);

static GlobalArrayOfEnumS2D<TM_RESULT> GArrayOfEnumS2D1("GArrayOfEnumS2D1");
static GlobalArrayOfEnumS2D<TM_RESULT> GArrayOfEnumS2D2("GArrayOfEnumS2D2", ArrayOfEnumS2D<TM_RESULT>(2, EnumS2D<TM_RESULT>(2, 4, TM_PASS)));
static GlobalArrayOfEnumS2D<TM_RESULT> GArrayOfEnumS2D3("GArrayOfEnumS2D3", GArrayOfEnumS2D2);

    CHECK(GArrayOfEnumS2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumS2D<TM_RESULT> &)GArrayOfEnumS2D2)[0] == TM_PASS);
    CHECK(GArrayOfEnumS2D3.Value()[0] == TM_PASS);
    GArrayOfEnumS2D1 = GArrayOfEnumS2D3;
    CHECK(GArrayOfEnumS2D1.Value()[0] == TM_PASS);
    GArrayOfEnumS2D1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumS2D1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumS2D3.Value()[0] == TM_PASS);

static GlobalArrayOfEnumM2D<TM_RESULT> GArrayOfEnumM2D1("GArrayOfEnumM2D1");
static GlobalArrayOfEnumM2D<TM_RESULT> GArrayOfEnumM2D2("GArrayOfEnumM2D2", ArrayOfEnumM2D<TM_RESULT>(2, EnumM2D<TM_RESULT>(2, 4, TM_PASS)));
static GlobalArrayOfEnumM2D<TM_RESULT> GArrayOfEnumM2D3("GArrayOfEnumM2D3", GArrayOfEnumM2D2);

    CHECK(GArrayOfEnumM2D1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumM2D<TM_RESULT> &)GArrayOfEnumM2D2)[0] == TM_PASS);
    CHECK(GArrayOfEnumM2D3.Value()[0] == TM_PASS);
    GArrayOfEnumM2D1 = GArrayOfEnumM2D3;
    CHECK(GArrayOfEnumM2D1.Value()[0] == TM_PASS);
    GArrayOfEnumM2D1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumM2D1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumM2D3.Value()[0] == TM_PASS);

static GlobalArrayOfEnumSL<TM_RESULT> GArrayOfEnumSL1("GArrayOfEnumSL1");
static GlobalArrayOfEnumSL<TM_RESULT> GArrayOfEnumSL2("GArrayOfEnumSL2", ArrayOfEnumSL<TM_RESULT>(2, EnumSL<TM_RESULT>(4, TM_PASS)));
static GlobalArrayOfEnumSL<TM_RESULT> GArrayOfEnumSL3("GArrayOfEnumSL3", GArrayOfEnumSL2);

    CHECK(GArrayOfEnumSL1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumSL<TM_RESULT> &)GArrayOfEnumSL2)[0] == TM_PASS);
    CHECK(GArrayOfEnumSL3.Value()[0] == TM_PASS);
    GArrayOfEnumSL1 = GArrayOfEnumSL3;
    CHECK(GArrayOfEnumSL1.Value()[0] == TM_PASS);
    GArrayOfEnumSL1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumSL1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumSL3.Value()[0] == TM_PASS);

static GlobalArrayOfEnumML<TM_RESULT> GArrayOfEnumML1("GArrayOfEnumML1");
static GlobalArrayOfEnumML<TM_RESULT> GArrayOfEnumML2("GArrayOfEnumML2", ArrayOfEnumML<TM_RESULT>(2, EnumML<TM_RESULT>(4, TM_PASS)));
static GlobalArrayOfEnumML<TM_RESULT> GArrayOfEnumML3("GArrayOfEnumML3", GArrayOfEnumML2);

    CHECK(GArrayOfEnumML1.Value().GetSize() == 0);
    CHECK(((ArrayOfEnumML<TM_RESULT> &)GArrayOfEnumML2)[0] == TM_PASS);
    CHECK(GArrayOfEnumML3.Value()[0] == TM_PASS);
    GArrayOfEnumML1 = GArrayOfEnumML3;
    CHECK(GArrayOfEnumML1.Value()[0] == TM_PASS);
    GArrayOfEnumML1.Value()[0] = TM_FAIL;
    CHECK(GArrayOfEnumML1.Value()[0] == TM_FAIL);
    CHECK(GArrayOfEnumML3.Value()[0] == TM_PASS);
}

TEST(M1D)
{
    UTL::SITE all_sites[] = {SITE_1,SITE_2};
    UTL::SITE one_site[] = {SITE_2};

    IntM1D m1d1(5,0);

    IntS1D s1d1(10,1);

    utl_Sites::SetActiveSites(one_site,1);

    m1d1 = s1d1;

    utl_Sites::SetActiveSites(all_sites,2);

    CHECK_EQUAL(m1d1[SITE_1].GetSize(), s1d1.GetSize());
    CHECK_EQUAL(m1d1[SITE_2].GetSize(), s1d1.GetSize());
}


template<class T>
void CheckConvert(const T & var)
{
    IMPORT_UT_CONTEXT();
    typedef typename sv_traits::external_types<T>::types types;
    CHECK(var.Valid());
    CHECK(var.GetConfig() == types::CFG);
    CHECK(var.GetType() == types::TYPE);
    CHECK(var == 42);
}

TEST(Conversion)
{
    BasicVar bv;

    // ScalarS
    bv = IntS(42);
    CheckConvert(bv.GetIntS());
    CheckConvert(bv.GetUnsignedS());
    CheckConvert(bv.GetFloatS());

    bv = UnsignedS(42);
    CheckConvert(bv.GetIntS());
    CheckConvert(bv.GetUnsignedS());
    CheckConvert(bv.GetFloatS());

    bv = FloatS(42);
    CheckConvert(bv.GetIntS());
    CheckConvert(bv.GetUnsignedS());
    CheckConvert(bv.GetFloatS());

    // ScalarM
    bv = IntM(42);
    CheckConvert(bv.GetIntM());
    CheckConvert(bv.GetUnsignedM());
    CheckConvert(bv.GetFloatM());

    bv = UnsignedM(42);
    CheckConvert(bv.GetIntM());
    CheckConvert(bv.GetUnsignedM());
    CheckConvert(bv.GetFloatM());

    bv = FloatM(42);
    CheckConvert(bv.GetIntM());
    CheckConvert(bv.GetUnsignedM());
    CheckConvert(bv.GetFloatM());

    // ArrayS1D
    bv = IntS1D(1,42);
    CheckConvert(bv.GetIntS1D());
    CheckConvert(bv.GetUnsignedS1D());
    CheckConvert(bv.GetFloatS1D());

    bv = UnsignedS1D(1,42);
    CheckConvert(bv.GetIntS1D());
    CheckConvert(bv.GetUnsignedS1D());
    CheckConvert(bv.GetFloatS1D());

    bv = FloatS1D(1,42);
    CheckConvert(bv.GetIntS1D());
    CheckConvert(bv.GetUnsignedS1D());
    CheckConvert(bv.GetFloatS1D());

    // ArrayM1D
    bv = IntM1D(1,42);
    CheckConvert(bv.GetIntM1D());
    CheckConvert(bv.GetUnsignedM1D());
    CheckConvert(bv.GetFloatM1D());

    bv = UnsignedM1D(1,42);
    CheckConvert(bv.GetIntM1D());
    CheckConvert(bv.GetUnsignedM1D());
    CheckConvert(bv.GetFloatM1D());

    bv = FloatM1D(1,42);
    CheckConvert(bv.GetIntM1D());
    CheckConvert(bv.GetUnsignedM1D());
    CheckConvert(bv.GetFloatM1D());

    // ArrayS2D
    bv = IntS2D(1,1,42);
    CheckConvert(bv.GetIntS2D());
    CheckConvert(bv.GetUnsignedS2D());
    CheckConvert(bv.GetFloatS2D());

    bv = UnsignedS2D(1,1,42);
    CheckConvert(bv.GetIntS2D());
    CheckConvert(bv.GetUnsignedS2D());
    CheckConvert(bv.GetFloatS2D());

    bv = FloatS2D(1,1,42);
    CheckConvert(bv.GetIntS2D());
    CheckConvert(bv.GetUnsignedS2D());
    CheckConvert(bv.GetFloatS2D());

    // ArrayM2D
    bv = IntM2D(1,1,42);
    CheckConvert(bv.GetIntM2D());
    CheckConvert(bv.GetUnsignedM2D());
    CheckConvert(bv.GetFloatM2D());

    bv = UnsignedM2D(1,1,42);
    CheckConvert(bv.GetIntM2D());
    CheckConvert(bv.GetUnsignedM2D());
    CheckConvert(bv.GetFloatM2D());

    bv = FloatM2D(1,1,42);
    CheckConvert(bv.GetIntM2D());
    CheckConvert(bv.GetUnsignedM2D());
    CheckConvert(bv.GetFloatM2D());

    // ListS
    bv = IntSL(1,42);
    CheckConvert(bv.GetIntSL());
    CheckConvert(bv.GetUnsignedSL());
    CheckConvert(bv.GetFloatSL());

    bv = UnsignedSL(1,42);
    CheckConvert(bv.GetIntSL());
    CheckConvert(bv.GetUnsignedSL());
    CheckConvert(bv.GetFloatSL());

    bv = FloatSL(1,42);
    CheckConvert(bv.GetIntSL());
    CheckConvert(bv.GetUnsignedSL());
    CheckConvert(bv.GetFloatSL());

    // ListM
    bv = IntML(1,42);
    CheckConvert(bv.GetIntML());
    CheckConvert(bv.GetUnsignedML());
    CheckConvert(bv.GetFloatML());

    bv = UnsignedML(1,42);
    CheckConvert(bv.GetIntML());
    CheckConvert(bv.GetUnsignedML());
    CheckConvert(bv.GetFloatML());

    bv = FloatML(1,42);
    CheckConvert(bv.GetIntML());
    CheckConvert(bv.GetUnsignedML());
    CheckConvert(bv.GetFloatML());
}

TEST(SPR149172)
{
    double arr2d[2][3] = {0};
    double arr3d[2][3][4] = {0};

    // S2D
    {
        FloatS2D var(arr2d);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[1][2];
    }
    {
        FloatS2D var(arr2d);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[1][2];
    }
    {
        FloatS2D var(2,3);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[1][2];
    }
    {
        FloatS2D var(2,3);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[1][2];
    }

    // M2D
    {
        FloatM2D var(arr2d);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[SITE_1][1][2];
    }
    {
        FloatM2D var(arr2d);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[SITE_1][1][2];
    }
    {
        FloatM2D var(2,3);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[SITE_1][1][2];
    }
    {
        FloatM2D var(2,3);
        CHECK_EQUAL(3, var.GetSize(1));
        CHECK_EQUAL(2, var.GetSize(2));
        var[SITE_1][1][2];
    }

    // S3D
    {
        FloatS3D var(arr3d);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[1][2][3];
    }
    {
        FloatS3D var(arr3d);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[1][2][3];
    }
    {
        FloatS3D var(2,3,4);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[1][2][3];
    }
    {
        FloatS3D var(2,3,4);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[1][2][3];
    }

    // M3D
    {
        FloatM3D var(arr3d);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[SITE_1][1][2][3];
    }
    {
        FloatM3D var(arr3d);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[SITE_1][1][2][3];
    }
    {
        FloatM3D var(2,3,4);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[SITE_1][1][2][3];
    }
    {
        FloatM3D var(2,3,4);
        CHECK_EQUAL(4, var.GetSize(1));
        CHECK_EQUAL(3, var.GetSize(2));
        CHECK_EQUAL(2, var.GetSize(3));
        var[SITE_1][1][2][3];
    }
}

TEST(UseArrayFromTest)
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    utl_Sites::SetLoadedSites(arr1, 4);

    IntM2D test1(1,24,10);
    {
        IntM1D iarr1(32, 23);
        SiteIter si1;
        CHECK(iarr1.GetSize() == 32);
        CHECK(iarr1 == 23);
        IntM2D iarr2;
        bool is_good = UTL_UseArrayFrom(iarr2, iarr1);
        CHECK(is_good == true);
        CHECK(iarr2.GetSize() == 32);
        CHECK(iarr2.GetSize(1) == 32);
        CHECK(iarr2.GetSize(2) == 1);
//        std::cout << "iarr2 dim0 = " << iarr2.GetSize(0) << ", dim1 = " << iarr2.GetSize(1) << std::endl;
        for (si1 = LoadedSites.Begin(); !si1.End(); ++si1) {
            SITE site = *si1;
            int *istart1 = NULL, *iend1 = NULL;
            iarr1[site].GetPointers(istart1, iend1);
            CHECK(istart1 != NULL);
            CHECK(iend1 != NULL);
            int *istart2 = NULL, *iend2 = NULL;
            iarr2[site].GetPointers(istart2, iend2);
            CHECK(istart2 != NULL);
            CHECK(iend2 != NULL);
//            std::cout << "site " << site << ": istart1 = " << istart1 << ", istart2 = " << istart2 << std::endl;
            if ((istart1 != NULL) && (istart2 != NULL)) {
                CHECK(istart1 == istart2);
                CHECK(iend1 == iend2);
            }
        }
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1));
        iarr2[SITE_1][0][20] = 24;
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1));
        IntM2D iarr3(1, 32, 29);
        iarr2 = iarr3;
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1) == false);



        IntM1D iarr5(32,39);
        CHECK(iarr5 == 39);
        IntM2D iarr6;
        iarr6.Resize(1, 32, 41, SV_CONTENT_LOSE_NO_INIT);
//        std::cout << "iarr6 = " << iarr6 << std::endl;
        CHECK(iarr6 == 41);
        for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            iarr5[*si1] = iarr6[*si1][0];
        CHECK(iarr5 == 41);
    }

    {
        UnsignedM1D iarr1(32, 23);
        SiteIter si1;
        CHECK(iarr1.GetSize() == 32);
        CHECK(iarr1 == 23);
        UnsignedM2D iarr2;
        bool is_good = UTL_UseArrayFrom(iarr2, iarr1);
        CHECK(is_good == true);
        CHECK(iarr2.GetSize() == 32);
        CHECK(iarr2.GetSize(1) == 32);
        CHECK(iarr2.GetSize(2) == 1);
//        std::cout << "iarr2 dim0 = " << iarr2.GetSize(0) << ", dim1 = " << iarr2.GetSize(1) << std::endl;
        for (si1 = LoadedSites.Begin(); !si1.End(); ++si1) {
            SITE site = *si1;
            unsigned int *istart1 = NULL, *iend1 = NULL;
            iarr1[site].GetPointers(istart1, iend1);
            CHECK(istart1 != NULL);
            CHECK(iend1 != NULL);
            unsigned int *istart2 = NULL, *iend2 = NULL;
            iarr2[site].GetPointers(istart2, iend2);
            CHECK(istart2 != NULL);
            CHECK(iend2 != NULL);
//            std::cout << "site " << site << ": istart1 = " << istart1 << ", istart2 = " << istart2 << std::endl;
            if ((istart1 != NULL) && (istart2 != NULL)) {
                CHECK(istart1 == istart2);
                CHECK(iend1 == iend2);
            }
        }
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1));
        iarr2[SITE_1][0][20] = 24;
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1));
        UnsignedM2D iarr3(1, 32, 29);
        iarr2 = iarr3;
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1) == false);



        UnsignedM1D iarr5(32,39);
        CHECK(iarr5 == 39);
        UnsignedM2D iarr6;
        iarr6.Resize(1, 32, 41, SV_CONTENT_LOSE_NO_INIT);
//        std::cout << "iarr6 = " << iarr6 << std::endl;
        CHECK(iarr6 == 41);
        for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            iarr5[*si1] = iarr6[*si1][0];
        CHECK(iarr5 == 41);
    }

    {
        FloatM1D iarr1(32, 23);
        SiteIter si1;
        CHECK(iarr1.GetSize() == 32);
        CHECK(iarr1 == 23);
        FloatM2D iarr2;
        bool is_good = UTL_UseArrayFrom(iarr2, iarr1);
        CHECK(is_good == true);
        CHECK(iarr2.GetSize() == 32);
        CHECK(iarr2.GetSize(1) == 32);
        CHECK(iarr2.GetSize(2) == 1);
//        std::cout << "iarr2 dim0 = " << iarr2.GetSize(0) << ", dim1 = " << iarr2.GetSize(1) << std::endl;
        for (si1 = LoadedSites.Begin(); !si1.End(); ++si1) {
            SITE site = *si1;
            double *istart1 = NULL, *iend1 = NULL;
            iarr1[site].GetPointers(istart1, iend1);
            CHECK(istart1 != NULL);
            CHECK(iend1 != NULL);
            double *istart2 = NULL, *iend2 = NULL;
            iarr2[site].GetPointers(istart2, iend2);
            CHECK(istart2 != NULL);
            CHECK(iend2 != NULL);
//            std::cout << "site " << site << ": istart1 = " << istart1 << ", istart2 = " << istart2 << std::endl;
            if ((istart1 != NULL) && (istart2 != NULL)) {
                CHECK(istart1 == istart2);
                CHECK(iend1 == iend2);
            }
        }
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1));
        iarr2[SITE_1][0][20] = 24;
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1));
        FloatM2D iarr3(1, 32, 29);
        iarr2 = iarr3;
        CHECK(UTL_ArrayIsSameMemory(iarr2, iarr1) == false);

        FloatM1D iarr5(32,39);
        CHECK(iarr5 == 39);
        FloatM2D iarr6;
        iarr6.Resize(1, 32, 41, SV_CONTENT_LOSE_NO_INIT);
//        std::cout << "iarr6 = " << iarr6 << std::endl;
        CHECK(iarr6 == 41);
        for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
            iarr5[*si1] = iarr6[*si1][0];
        CHECK(iarr5 == 41);
    }
}

TEST(Size0SingleValue)
{
    IntS1D s1d1, s1d2;
    s1d2.Resize(1, 0);
    s1d2.Resize(0, 0);

    IntS1DRef s1d1r = s1d1;

    s1d2 = s1d1;
    CHECK(s1d1 == s1d2);


    IntM1D m1d(1, 5);
    IntM1D m1d2(0, 10);
    m1d = m1d2;
    m1d.Resize(1);

    //cout << m1d.GetScalarValue() << endl;
    //cout << m1d[SITE_1][0] << endl;
    //CHECK(m1d.GetScalarValue() == m1d[SITE_1][0]);

}

TEST(SliceByPin)
{
    int ii = 0;
    {
        IntM2D iarr1;
        int npins = 4, dsize = 100;
        iarr1.Resize(npins, dsize, SV_CONTENT_LOSE_NO_INIT);
        for (ii = 0; ii < npins; ii++) {
            IntM2DRef iarr2 = iarr1.Slice(ii, ii);
            for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
                int *start1 = NULL, *end1 = NULL, *start2 = NULL, *end2 = NULL;
                iarr1[*si1].GetPointers(start1, end1);
                iarr2[*si1].GetPointers(start2, end2);
                int *pinptr = &start1[ii * dsize];
                int size1 = end1 - start1;
                int size2 = end2 - start2;
// std::cout << ii << ": site " << *si1 << " -  pinptr " << pinptr << ", start2 " << start2 << ", size1 " << size1 << ", size2 " << size2 << std::endl;
                CHECK(pinptr == start2);
                CHECK(size1 == (npins * dsize));
                CHECK(size2 == dsize);
            }
        }
    }
}

TEST(SPR187559)
{
    {
        StringM1D m1d((char const *[]) {"1"  , "2" , "3"  , "4" });
        StringS1DRef s1d(m1d[SITE_1]);
        s1d = (char const *[]) {"5", "6", "7", "8"};
    }

    {
        int arr1[4] {};
        int arr2[4] {1,2,3,4};
        int bad1[2] {};
        IntM1D m(arr1);
        std::cout << m << '\n';
        m[SITE_1] = arr2;
        std::cout << m << '\n';
        m[SITE_1] = bad1;
    }
    {
        int arr1[2][4] {};
        int arr2[2][4] {1,2,3,4,5,6,7,8};
        int bad1[2][5] {};
        int bad2[4][2] {};
        IntM2D m(arr1);
        std::cout << m << '\n';
        m[SITE_1] = arr2;
        std::cout << m << '\n';
        m[SITE_1] = bad1;
        m[SITE_1] = bad2;
    }
    {
        int arr1[2][3][4] {};
        int arr2[2][3][4] {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24};
        int bad1[2][3][5] {};
        int bad2[2][2][4] {};
        int bad3[4][3][2] {};
        IntM3D m(arr1);
        std::cout << m << '\n';
        m[SITE_1] = arr2;
        std::cout << m << '\n';
        m[SITE_1] = bad1;
        m[SITE_1] = bad2;
        m[SITE_1] = bad3;
    }
}

// ***************************************************************************** 

static UnsignedM globalCppVar1 = 5;
GlobalUnsignedM globalVar1("GlobalVar1", 5);
static UnsignedM globalCppVar2 = UTL_VOID;

static void setup_selected_sites(const Sites &sites)
{
    SITE arr1[MAX_SUPPORTED_SITES];
    int cnt = 0;
    for (SiteIter s1 = sites.Begin(); !s1.End(); ++s1)
        arr1[cnt++] = *s1;
    utl_Sites::SetSelectedSites(arr1, cnt);
}

// This test should be the last test as it increases the number of overall sites from
// 2 sites to 4 sites. This test is testing the changes from ERT 178797 where the SV
// smart copy optimization was moved from EnabledSites to SelectedSites and provision
// was added to insure the Globalxxxx variables optimize at LoadedSites and a syntax
// called OptimizeForLoadedSites() was added to give C++ global variables the same behavior.
// This test tests that behavior which the optimization will occur when ActiveSites is
// equal to SelectedSites unless the variable has been told it needs to key off LoadedSites.
TEST(MultisiteBySelected)
{
    EV_CURTP->AddOverallLoadedSite(3);
    EV_CURTP->AddOverallLoadedSite(4);
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    utl_Sites::SetLoadedSites(arr1, 4);
    // Mark both variables as opt4LoadedSites
    globalCppVar1.OptimizeForLoadedSites();
    globalCppVar2.OptimizeForLoadedSites();  // Since this is initialized to UTL_VOID, this will not take

    // As this loop goes, it will update Selected and Active sites to:
    //     SITE_1
    //     SITE_1 + SITE_2
    //     SITE_1 + SITE_2 + SITE_3
    //     SITE_1 + SITE_2 + SITE_3 + SITE_4
    //     If optimized for SelectedSites, the assignment of the variables (globalCppVar1, globalVar1) to var1
    //     should cause all sites to update to the value (smart copy). If the variable is optimized for LoadedSites,
    //     the assignment should not do a smart copy until SelectedSites is equal to LoadedSites (last loop). Thus
    //     the variables should be equal to var1 (value of 9) on the SelectedSites and equal to their initial value (5)
    //     on the rest of the LoadedSites.
    UnsignedM var1(9);
    UnsignedM var2(7);
    Sites testSites;
    for (SiteIter s1 = LoadedSites.Begin(); !s1.End(); ++s1) {
        testSites += *s1;
        setup_selected_sites(testSites);
        RunTime.SetActiveSites(testSites);
        globalCppVar1 = var1;
        globalVar1.Value() = var1;
        for (SiteIter s2 = LoadedSites.Begin(); !s2.End(); ++s2) {
            unsigned int tval = (testSites.IsSiteEnabled(*s2)) ? 9 : 5;
            CHECK(globalCppVar1[*s2] == tval);
            CHECK(globalVar1.Value()[*s2] == tval);
//            std::cout << "    expect = " << tval << ", globalCppVar1[SITE_" << *s2 << "] = " << globalCppVar1[*s2] << std::endl;
//            std::cout << "    expect = " << tval << ", globalVar1[SITE_" << *s2 << "] = " << globalVar1.Value()[*s2] << std::endl;
        }
    }

    // In this section, we are testing that the opt4LoadedSites persists correctly after the loop above (using globalCppVar1) and
    // that it persists through an assignment to UTL_VOID (using globalCppVar2).
    globalCppVar2 = 5;
    globalCppVar2.OptimizeForLoadedSites();	// This is needed after the first time a value (non UTL_VOID) is assigned
    SiteIter s3;
    for (s3 = LoadedSites.Begin(); !s3.End(); ++s3) {
        CHECK(globalCppVar2[*s3] == 5);
        // std::cout << "globalCppVar2[SITE_" << *s3 << "] = " << globalCppVar2[*s3] << std::endl;
    }
    // Coming into here, globalCppVar1 should have a 9 on every site from loop above and globalCppVar2 should have a 5 on every site
    Sites two_sites(SITE_1 + SITE_2);
    setup_selected_sites(two_sites);
    RunTime.SetActiveSites(two_sites);
    globalCppVar1 = var2;
    globalCppVar2 = var1;
    for (s3 = LoadedSites.Begin(); !s3.End(); ++s3) {
        unsigned int tval = (two_sites.IsSiteEnabled(*s3)) ? 7 : 9;
        CHECK(globalCppVar1[*s3] == tval);
//        std::cout << "    expect = " << tval << ", globalCppVar1[SITE_" << *s3 << "] = " << globalCppVar1[*s3] << std::endl;
        tval = (two_sites.IsSiteEnabled(*s3)) ? 9 : 5;
        CHECK(globalCppVar2[*s3] == tval);
//        std::cout << "    expect = " << tval << ", globalCppVar2[SITE_" << *s3 << "] = " << globalCppVar2[*s3] << std::endl;
    }
    setup_selected_sites(LoadedSites);
    RunTime.SetActiveSites(LoadedSites);
    globalCppVar2 = UTL_VOID;		// Assign it to UTL_VOID
    globalCppVar2 = 6;			// Assign it to 6 (valid value)
    for (s3 = LoadedSites.Begin(); !s3.End(); ++s3) {
        CHECK(globalCppVar2[*s3] == 6);
//        std::cout << "globalCppVar2[SITE_" << *s3 << "] = " << globalCppVar2[*s3] << std::endl;
    }
    setup_selected_sites(two_sites);
    RunTime.SetActiveSites(two_sites);
    globalCppVar2 = var1;
    for (s3 = LoadedSites.Begin(); !s3.End(); ++s3) {
        unsigned int tval = (two_sites.IsSiteEnabled(*s3)) ? 9 : 6;
        CHECK(globalCppVar2[*s3] == tval);
//        std::cout << "    expect = " << tval << ", globalCppVar2[SITE_" << *s3 << "] = " << globalCppVar2[*s3] << std::endl;
    }
    // restore context
    setup_selected_sites(LoadedSites);
    RunTime.SetActiveSites(LoadedSites);
}

// ***************************************************************************** 
#include <dev/UTLDriverManager.h>
bool PreSetup(void)
{
#if 0
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
        //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();
#endif

    return true;
}

bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 2);

    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_AND_POST_SETUP(PreSetup, SetupSites);

