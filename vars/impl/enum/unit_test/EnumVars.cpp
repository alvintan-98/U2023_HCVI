// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <TestProg.hxx>

#include <Unison.h>		// global definitions 
#include <BaseObjSupport.h>
#include <unit_test/LtxSutMacros.h>

using namespace std;

enum RegEnum {
    RE_OFF,
    RE_LOW,
    RE_MEDIUM,
    RE_REGULAR,
    RE_HIGH,
    RE_KABOOM
};

enum BFEnum {
    BF_FLAG1 = 1,
    BF_FLAG2 = 2,
    BF_FLAG3 = 4,
    BF_FLAG4 = 8,
    BF_FLAG5 = 16,
    BF_FLAG6 = 32,
    BF_FLAG7 = 64,
    BF_FLAG8 = 128
};

static EnumData::EnumValue RegEnumEnumValues[] = {
		{ "RE_OFF", 0 }, 
		{ "RE_LOW", 1 }, 
		{ "RE_MEDIUM", 2 }, 
		{ "RE_REGULAR", 3 }, 
		{ "RE_HIGH", 4 }, 
		{ "RE_KABOOM", 5 },
	};

static EnumData RegEnumEnumData( "RegEnum", &typeid(RegEnum), 6, RegEnumEnumValues, "/vobs/vars/enum/unit_test/EnumVars.cpp", 11, false );

static EnumData::EnumValue BFEnumEnumValues[] = {
		{ "BF_FLAG1", 1 },
		{ "BF_FLAG2", 2 },
		{ "BF_FLAG3", 4 },
		{ "BF_FLAG4", 8 },
		{ "BF_FLAG5", 16 },
		{ "BF_FLAG6", 32 },
		{ "BF_FLAG7", 64 },
		{ "BF_FLAG8", 128 },
	};

static EnumData BFEnumEnumData( "BFEnum", &typeid(BFEnum), 8, BFEnumEnumValues, "/vobs/vars/enum/unit_test/EnumVars.cpp", 20, true );


typedef EnumS<RegEnum> RegEnumS;
typedef EnumS<BFEnum> BFEnumS;

typedef EnumM<RegEnum> RegEnumM;
typedef EnumM<BFEnum> BFEnumM;

typedef EnumS1D<RegEnum> RegEnumS1D;
typedef EnumS1D<BFEnum> BFEnumS1D;
typedef REnumS1DIter<RegEnum> RRegEnumS1DIter;
typedef RWEnumS1DIter<RegEnum> RWRegEnumS1DIter;

typedef EnumM1D<RegEnum> RegEnumM1D;
typedef EnumM1D<BFEnum> BFEnumM1D;

typedef EnumS2D<RegEnum> RegEnumS2D;
typedef EnumS2D<BFEnum> BFEnumS2D;
typedef REnumS2DIter<RegEnum> RRegEnumS2DIter;
typedef RWEnumS2DIter<RegEnum> RWRegEnumS2DIter;

typedef EnumM2D<RegEnum> RegEnumM2D;
typedef EnumM2D<BFEnum> BFEnumM2D;

typedef EnumSLIter<RegEnum> RegEnumSLIter;

typedef EnumSL<RegEnum> RegEnumSL;
typedef EnumSL<BFEnum> BFEnumSL;

typedef EnumML<RegEnum> RegEnumML;
typedef EnumML<BFEnum> BFEnumML;

// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime ()
{
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
        Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
}

enum Instantiated { InstantiatedFirst };
namespace UTL {
    template class EnumS<Instantiated>;
    template class EnumM<Instantiated>;
    template class EnumS1D<Instantiated>;
    template class EnumS2D<Instantiated>;
    template class EnumS3D<Instantiated>;
    template class EnumSL<Instantiated>;

    template class EnumM1D<Instantiated>;
    template class EnumM2D<Instantiated>;
    template class EnumM3D<Instantiated>;
    template class EnumML<Instantiated>;
}


TEST(EnumSMConvert)
{
    RegEnumS s1 = RE_OFF;
    RegEnumM m1 = RE_LOW;

    IntS is1 = s1;
    IntM im1 = m1;

    CHECK_EQUAL((int)RE_OFF,is1);
    CHECK_EQUAL((int)RE_LOW,im1);
}

// ***************************************************************************** 
#define NUM_LOOPS	100000

template <class MT, typename ST>
void TestMSModOpsS(const MT &enum_m, ST val)
{
    IMPORT_UT_CONTEXT();

    // Do temporary multisite logical operations
    MT and_op = enum_m & val;
    MT or_op =  enum_m | val;
    MT xor_op = enum_m ^ val;

    // Do in-place multisite logical operations
    MT cand_op = enum_m;
    MT cor_op =  enum_m;
    MT cxor_op = enum_m;
    cand_op &= val;
    cor_op  |= val;
    cxor_op ^= val;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
        CHECK_EQUAL( enum_m[*si1] & val, and_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] | val, or_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] ^ val, xor_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] & val, cand_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] | val, cor_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] ^ val, cxor_op[*si1] );
    }
}

template <class MT>
void TestMSModOpsM(const MT &enum_m, const MT &val)
{
    IMPORT_UT_CONTEXT();

    // Do temporary multisite logical operations
    MT and_op = enum_m & val;
    MT or_op =  enum_m | val;
    MT xor_op = enum_m ^ val;

    // Do in-place multisite logical operations
    MT cand_op = enum_m;
    MT cor_op =  enum_m;
    MT cxor_op = enum_m;
    cand_op &= val;
    cor_op  |= val;
    cxor_op ^= val;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
        CHECK_EQUAL( enum_m[*si1] & val[*si1], and_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] | val[*si1], or_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] ^ val[*si1], xor_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] & val[*si1], cand_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] | val[*si1], cor_op[*si1] );
        CHECK_EQUAL( enum_m[*si1] ^ val[*si1], cxor_op[*si1] );
    }
}

template <class MT, class ST>
void TestMSTestOps(const MT &enum_m, const ST &val)
{
    IMPORT_UT_CONTEXT();

    bool anyeq = false;
    bool anyneq = false;
    bool anyl = false;
    bool anyle = false;
    bool anyg = false;
    bool anyge = false;
    bool alleq = true;
    bool allneq = true;
    bool alll = true;
    bool allle = true;
    bool allg = true;
    bool allge = true;

    BoolM beq = enum_m.Equal( val );
    BoolM bneq = enum_m.NotEqual( val );
    BoolM bg = enum_m.Greater( val );
    BoolM bge = enum_m.GreaterOrEqual( val );
    BoolM bl = enum_m.Less( val );
    BoolM ble = enum_m.LessOrEqual( val );

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {

        CHECK( (enum_m[*si1] == val) == beq[*si1] );
        if (enum_m[*si1] == val) {
            anyeq = true;
        } else {
            alleq = false;
        }

        CHECK( (enum_m[*si1] != val) == bneq[*si1] );
        if (enum_m[*si1] != val) {
            anyneq = true;
        } else {
            allneq = false;
        }

        CHECK( (enum_m[*si1] < val) == bl[*si1] );
        if (enum_m[*si1] < val) {
            anyl = true;
        } else {
            alll = false;
        }

        CHECK( (enum_m[*si1] <= val) == ble[*si1] );
        if (enum_m[*si1] <= val) {
            anyle = true;
        } else {
            allle = false;
        }

        CHECK( (enum_m[*si1] > val) == bg[*si1] );
        if (enum_m[*si1] > val) {
            anyg = true;
        } else {
            allg = false;
        }

        CHECK( (enum_m[*si1] >= val) == bge[*si1] );
        if (enum_m[*si1] >= val) {
            anyge = true;
        } else {
            allge = false;
        }
    }

    CHECK_EQUAL( alleq,  ( enum_m == val ) ); 
    CHECK_EQUAL( anyneq, ( enum_m != val ) ); 
    CHECK_EQUAL( alll,   ( enum_m <  val ) ); 
    CHECK_EQUAL( allle,  ( enum_m <= val ) ); 
    CHECK_EQUAL( allg,   ( enum_m >  val ) ); 
    CHECK_EQUAL( allge,  ( enum_m >= val ) ); 
    CHECK_EQUAL( anyeq,  enum_m.AnyEqual(val) ); 
    CHECK_EQUAL( allneq, enum_m.AllNotEqual(val) ); 
    CHECK_EQUAL( anyl,   enum_m.AnyLess(val) ); 
    CHECK_EQUAL( anyle,  enum_m.AnyLessOrEqual(val) ); 
    CHECK_EQUAL( anyg,   enum_m.AnyGreater(val) ); 
    CHECK_EQUAL( anyge,  enum_m.AnyGreaterOrEqual(val) ); 
}

template <class S1DT, typename ST>
void TestS1DModOpsS(const S1DT &enum_s1d, ST val)
{
    IMPORT_UT_CONTEXT();

    // Do temporary multisite logical operations
    S1DT and_op = enum_s1d & val;
    S1DT or_op =  enum_s1d | val;
    S1DT xor_op = enum_s1d ^ val;

    // Do in-place multisite logical operations
    S1DT cand_op = enum_s1d;
    S1DT cor_op =  enum_s1d;
    S1DT cxor_op = enum_s1d;
    cand_op &= val;
    cor_op  |= val;
    cxor_op ^= val;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (int iter = 0; iter < enum_s1d.GetSize(); iter++) {
        CHECK_EQUAL( enum_s1d[iter] & val, and_op[iter] );
        CHECK_EQUAL( enum_s1d[iter] | val, or_op[iter] );
        CHECK_EQUAL( enum_s1d[iter] ^ val, xor_op[iter] );
        CHECK_EQUAL( enum_s1d[iter] & val, cand_op[iter] );
        CHECK_EQUAL( enum_s1d[iter] | val, cor_op[iter] );
        CHECK_EQUAL( enum_s1d[iter] ^ val, cxor_op[iter] );
    }
}

template <class MT, class ST>
void TestS1DTestOpsS(const MT &s1d, const ST &val)
{
    IMPORT_UT_CONTEXT();

    bool anyeq = false;
    bool anyneq = false;
    bool anyl = false;
    bool anyle = false;
    bool anyg = false;
    bool anyge = false;
    bool alleq = true;
    bool allneq = true;
    bool alll = true;
    bool allle = true;
    bool allg = true;
    bool allge = true;

    BoolS1D beq = s1d.Equal( val );
    BoolS1D bneq = s1d.NotEqual( val );
    BoolS1D bg = s1d.Greater( val );
    BoolS1D bge = s1d.GreaterOrEqual( val );
    BoolS1D bl = s1d.Less( val );
    BoolS1D ble = s1d.LessOrEqual( val );

    for (int iter = 0; iter < s1d.GetSize(); iter++) {

        CHECK( (s1d[iter] == val) == beq[iter] );
        if (s1d[iter] == val) {
            anyeq = true;
        } else {
            alleq = false;
        }

        CHECK( (s1d[iter] != val) == bneq[iter] );
        if (s1d[iter] != val) {
            anyneq = true;
        } else {
            allneq = false;
        }

        CHECK( (s1d[iter] < val) == bl[iter] );
        if (s1d[iter] < val) {
            anyl = true;
        } else {
            alll = false;
        }

        CHECK( (s1d[iter] <= val) == ble[iter] );
        if (s1d[iter] <= val) {
            anyle = true;
        } else {
            allle = false;
        }

        CHECK( (s1d[iter] > val) == bg[iter] );
        if (s1d[iter] > val) {
            anyg = true;
        } else {
            allg = false;
        }

        CHECK( (s1d[iter] >= val) == bge[iter] );
        if (s1d[iter] >= val) {
            anyge = true;
        } else {
            allge = false;
        }
    }

    CHECK_EQUAL( alleq,  ( s1d == val ) ); 
    CHECK_EQUAL( anyneq, ( s1d != val ) ); 
    CHECK_EQUAL( alll,   ( s1d <  val ) ); 
    CHECK_EQUAL( allle,  ( s1d <= val ) ); 
    CHECK_EQUAL( allg,   ( s1d >  val ) ); 
    CHECK_EQUAL( allge,  ( s1d >= val ) ); 
    CHECK_EQUAL( anyeq,  s1d.AnyEqual(val) ); 
    CHECK_EQUAL( allneq, s1d.AllNotEqual(val) ); 
    CHECK_EQUAL( anyl,   s1d.AnyLess(val) ); 
    CHECK_EQUAL( anyle,  s1d.AnyLessOrEqual(val) ); 
    CHECK_EQUAL( anyg,   s1d.AnyGreater(val) ); 
    CHECK_EQUAL( anyge,  s1d.AnyGreaterOrEqual(val) ); 
}

template <class S1DT, class S1DT2>
void TestS1DTestOpsS1D(const S1DT &s1d, const S1DT2 &s1d2)
{
    IMPORT_UT_CONTEXT();

    bool anyeq = false;
    bool anyneq = false;
    bool anyl = false;
    bool anyle = false;
    bool anyg = false;
    bool anyge = false;
    bool alleq = true;
    bool allneq = true;
    bool alll = true;
    bool allle = true;
    bool allg = true;
    bool allge = true;

    BoolS1D beq = s1d.Equal( s1d2 );
    BoolS1D bneq = s1d.NotEqual( s1d2 );
    BoolS1D bg = s1d.Greater( s1d2 );
    BoolS1D bge = s1d.GreaterOrEqual( s1d2 );
    BoolS1D bl = s1d.Less( s1d2 );
    BoolS1D ble = s1d.LessOrEqual( s1d2 );

    for (int iter = 0; iter < s1d.GetSize(); iter++) {

        CHECK( (s1d[iter] == s1d2[iter]) == beq[iter] );
        if (s1d[iter] == s1d2[iter]) {
            anyeq = true;
        } else {
            alleq = false;
        }

        CHECK( (s1d[iter] != s1d2[iter]) == bneq[iter] );
        if (s1d[iter] != s1d2[iter]) {
            anyneq = true;
        } else {
            allneq = false;
        }

        CHECK( (s1d[iter] < s1d2[iter]) == bl[iter] );
        if (s1d[iter] < s1d2[iter]) {
            anyl = true;
        } else {
            alll = false;
        }

        CHECK( (s1d[iter] <= s1d2[iter]) == ble[iter] );
        if (s1d[iter] <= s1d2[iter]) {
            anyle = true;
        } else {
            allle = false;
        }

        CHECK( (s1d[iter] > s1d2[iter]) == bg[iter] );
        if (s1d[iter] > s1d2[iter]) {
            anyg = true;
        } else {
            allg = false;
        }

        CHECK( (s1d[iter] >= s1d2[iter]) == bge[iter] );
        if (s1d[iter] >= s1d2[iter]) {
            anyge = true;
        } else {
            allge = false;
        }
    }

    CHECK_EQUAL( alleq,  ( s1d == s1d2 ) ); 
    CHECK_EQUAL( anyneq, ( s1d != s1d2 ) ); 
    CHECK_EQUAL( alll,   ( s1d <  s1d2 ) ); 
    CHECK_EQUAL( allle,  ( s1d <= s1d2 ) ); 
    CHECK_EQUAL( allg,   ( s1d >  s1d2 ) ); 
    CHECK_EQUAL( allge,  ( s1d >= s1d2 ) ); 
    CHECK_EQUAL( anyeq,  s1d.AnyEqual(s1d2) ); 
    CHECK_EQUAL( allneq, s1d.AllNotEqual(s1d2) ); 
    CHECK_EQUAL( anyl,   s1d.AnyLess(s1d2) ); 
    CHECK_EQUAL( anyle,  s1d.AnyLessOrEqual(s1d2) ); 
    CHECK_EQUAL( anyg,   s1d.AnyGreater(s1d2) ); 
    CHECK_EQUAL( anyge,  s1d.AnyGreaterOrEqual(s1d2) ); 
}

template <class M1DT, typename ST>
void TestM1DModOpsS(const M1DT &enum_m1d, ST val)
{
    IMPORT_UT_CONTEXT();

    // Do temporary multisite logical operations
    M1DT and_op = enum_m1d & val;
    M1DT or_op =  enum_m1d | val;
    M1DT xor_op = enum_m1d ^ val;

    // Do in-place multisite logical operations
    M1DT cand_op = enum_m1d;
    M1DT cor_op =  enum_m1d;
    M1DT cxor_op = enum_m1d;
    cand_op &= val;
    cor_op  |= val;
    cxor_op ^= val;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (int iter = 0; iter < enum_m1d.GetSize(); iter++) {
            CHECK_EQUAL( enum_m1d[*si][iter] & val, and_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] | val, or_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] ^ val, xor_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] & val, cand_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] | val, cor_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] ^ val, cxor_op[*si][iter] );
        }
    }
}

template <class M1DT, class M1DT2>
void TestM1DModOpsM1D(const M1DT &enum_m1d, M1DT2 &enum_m1d2)
{
    IMPORT_UT_CONTEXT();

    CHECK_EQUAL(enum_m1d2.GetSize(), enum_m1d.GetSize());

    // Do temporary multisite logical operations
    M1DT and_op = enum_m1d & enum_m1d2;
    M1DT or_op =  enum_m1d | enum_m1d2;
    M1DT xor_op = enum_m1d ^ enum_m1d2;

    // Do in-place multisite logical operations
    M1DT cand_op = enum_m1d;
    M1DT cor_op =  enum_m1d;
    M1DT cxor_op = enum_m1d;
    cand_op &= enum_m1d2;
    cor_op  |= enum_m1d2;
    cxor_op ^= enum_m1d2;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (int iter = 0; iter < enum_m1d.GetSize(); iter++) {
            CHECK_EQUAL( enum_m1d[*si][iter] & enum_m1d2[*si][iter], and_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] | enum_m1d2[*si][iter], or_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] ^ enum_m1d2[*si][iter], xor_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] & enum_m1d2[*si][iter], cand_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] | enum_m1d2[*si][iter], cor_op[*si][iter] );
            CHECK_EQUAL( enum_m1d[*si][iter] ^ enum_m1d2[*si][iter], cxor_op[*si][iter] );
        }
    }
}

template <class M1DT, class ST>
void TestM1DTestOpsS(const M1DT &m1d, const ST &val)
{
    IMPORT_UT_CONTEXT();

    bool anyeq = false;
    bool anyneq = false;
    bool anyl = false;
    bool anyle = false;
    bool anyg = false;
    bool anyge = false;
    bool alleq = true;
    bool allneq = true;
    bool alll = true;
    bool allle = true;
    bool allg = true;
    bool allge = true;

    BoolM1D beq = m1d.Equal( val );
    BoolM1D bneq = m1d.NotEqual( val );
    BoolM1D bg = m1d.Greater( val );
    BoolM1D bge = m1d.GreaterOrEqual( val );
    BoolM1D bl = m1d.Less( val );
    BoolM1D ble = m1d.LessOrEqual( val );

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (int iter = 0; iter < m1d.GetSize(); iter++) {
    
            CHECK( (m1d[*si][iter] == val) == beq[*si][iter] );
            if (m1d[*si][iter] == val) {
                anyeq = true;
            } else {
                alleq = false;
            }
    
            CHECK( (m1d[*si][iter] != val) == bneq[*si][iter] );
            if (m1d[*si][iter] != val) {
                anyneq = true;
            } else {
                allneq = false;
            }
    
            CHECK( (m1d[*si][iter] < val) == bl[*si][iter] );
            if (m1d[*si][iter] < val) {
                anyl = true;
            } else {
                alll = false;
            }
    
            CHECK( (m1d[*si][iter] <= val) == ble[*si][iter] );
            if (m1d[*si][iter] <= val) {
                anyle = true;
            } else {
                allle = false;
            }
    
            CHECK( (m1d[*si][iter] > val) == bg[*si][iter] );
            if (m1d[*si][iter] > val) {
                anyg = true;
            } else {
                allg = false;
            }
    
            CHECK( (m1d[*si][iter] >= val) == bge[*si][iter] );
            if (m1d[*si][iter] >= val) {
                anyge = true;
            } else {
                allge = false;
            }
        }
    }

    CHECK_EQUAL( alleq,  ( m1d == val ) ); 
    CHECK_EQUAL( allneq, ( m1d != val ) ); 
    CHECK_EQUAL( alll,   ( m1d <  val ) ); 
    CHECK_EQUAL( allle,  ( m1d <= val ) ); 
    CHECK_EQUAL( allg,   ( m1d >  val ) ); 
    CHECK_EQUAL( allge,  ( m1d >= val ) ); 
    CHECK_EQUAL( anyeq,  m1d.AnyEqual(val) ); 
    CHECK_EQUAL( anyneq, m1d.AllNotEqual(val) ); 
    CHECK_EQUAL( anyl,   m1d.AnyLess(val) ); 
    CHECK_EQUAL( anyle,  m1d.AnyLessOrEqual(val) ); 
    CHECK_EQUAL( anyg,   m1d.AnyGreater(val) ); 
    CHECK_EQUAL( anyge,  m1d.AnyGreaterOrEqual(val) ); 
}




template <class MT, class ST>
void TestS2DTestOpsS(const MT &s2d, const ST &val)
{
    IMPORT_UT_CONTEXT();

    bool anyeq = false;
    bool anyneq = false;
    bool anyl = false;
    bool anyle = false;
    bool anyg = false;
    bool anyge = false;
    bool alleq = true;
    bool allneq = true;
    bool alll = true;
    bool allle = true;
    bool allg = true;
    bool allge = true;

    BoolS2D beq = s2d.Equal( val );
    BoolS2D bneq = s2d.NotEqual( val );
    BoolS2D bg = s2d.Greater( val );
    BoolS2D bge = s2d.GreaterOrEqual( val );
    BoolS2D bl = s2d.Less( val );
    BoolS2D ble = s2d.LessOrEqual( val );

    for (int iter1 = 0; iter1 < s2d.GetSize(2); iter1++) {
        for (int iter2 = 0; iter2 < s2d.GetSize(1); iter2++) {
    
            CHECK( beq[iter1] == (s2d[iter1] == val) );
            CHECK( beq[iter1][iter2] == (s2d[iter1][iter2] == val) );
            if (s2d[iter1] == val && s2d[iter1][iter2] == val) {
                anyeq = true;
            } else {
                alleq = false;
            }
    
            CHECK( bneq[iter1] == (s2d[iter1] != val) );
            CHECK( bneq[iter1][iter2] == (s2d[iter1][iter2] != val) );
            if (s2d[iter1] != val || s2d[iter1][iter2] != val) {
                anyneq = true;
            } else {
                allneq = false;
            }
    
            CHECK_EQUAL((s2d[iter1] < val), bl[iter1]);
            CHECK_EQUAL((s2d[iter1][iter2] < val), bl[iter1][iter2]);
            if (s2d[iter1] < val && s2d[iter1][iter2] < val) {
                anyl = true;
            } else {
                alll = false;
            }
    
            CHECK( ble[iter1] == (s2d[iter1] <= val) );
            CHECK( ble[iter1][iter2] == (s2d[iter1][iter2] <= val) );
            if (s2d[iter1] <= val && s2d[iter1][iter2] <= val) {
                anyle = true;
            } else {
                allle = false;
            }
    
            CHECK_EQUAL((s2d[iter1] > val), bg[iter1]);
            CHECK_EQUAL((s2d[iter1][iter2] > val), bg[iter1][iter2]);
            if (s2d[iter1] > val && s2d[iter1][iter2] > val) {
                anyg = true;
            } else {
                allg = false;
            }
    
            CHECK( bge[iter1] == (s2d[iter1] >= val) );
            CHECK( bge[iter1][iter2] == (s2d[iter1][iter2] >= val) );
            if (s2d[iter1] >= val && s2d[iter1][iter2] >= val) {
                anyge = true;
            } else {
                allge = false;
            }
        }
    }

    CHECK_EQUAL( alleq,  ( s2d == val ) ); 
    CHECK_EQUAL( anyneq, ( s2d != val ) ); 
    CHECK_EQUAL( alll,   ( s2d <  val ) ); 
    CHECK_EQUAL( allle,  ( s2d <= val ) ); 
    CHECK_EQUAL( allg,   ( s2d >  val ) ); 
    CHECK_EQUAL( allge,  ( s2d >= val ) ); 
    CHECK_EQUAL( anyeq,  s2d.AnyEqual(val) ); 
    CHECK_EQUAL( allneq, s2d.AllNotEqual(val) ); 
    CHECK_EQUAL( anyl,   s2d.AnyLess(val) ); 
    CHECK_EQUAL( anyle,  s2d.AnyLessOrEqual(val) ); 
    CHECK_EQUAL( anyg,   s2d.AnyGreater(val) ); 
    CHECK_EQUAL( anyge,  s2d.AnyGreaterOrEqual(val) ); 
}

template <class S2DT, class S2DT2>
void TestS2DTestOpsS2D(const S2DT &s2d, const S2DT2 &s2d2)
{
    IMPORT_UT_CONTEXT();

    bool anyeq = false;
    bool anyneq = false;
    bool anyl = false;
    bool anyle = false;
    bool anyg = false;
    bool anyge = false;
    bool alleq = true;
    bool allneq = true;
    bool alll = true;
    bool allle = true;
    bool allg = true;
    bool allge = true;

    BoolS2D beq = s2d.Equal( s2d2 );
    BoolS2D bneq = s2d.NotEqual( s2d2 );
    BoolS2D bg = s2d.Greater( s2d2 );
    BoolS2D bge = s2d.GreaterOrEqual( s2d2 );
    BoolS2D bl = s2d.Less( s2d2 );
    BoolS2D ble = s2d.LessOrEqual( s2d2 );

    for (int iter1 = 0; iter1 < s2d.GetSize(2); iter1++) {
        for (int iter2 = 0; iter2 < s2d.GetSize(1); iter2++) {

            CHECK( beq[iter1] == (s2d[iter1] == s2d2[iter1]) );
            CHECK( beq[iter1][iter2] == (s2d[iter1][iter2] == s2d2[iter1][iter2]) );
            if (s2d[iter1] == s2d2[iter1]) {
                anyeq = true;
            } else {
                alleq = false;
            }
    
            CHECK( bneq[iter1] == (s2d[iter1] != s2d2[iter1]) );
            CHECK( bneq[iter1][iter2] == (s2d[iter1][iter2] != s2d2[iter1][iter2]) );
            if (s2d[iter1] != s2d2[iter1]) {
                anyneq = true;
            } else {
                allneq = false;
            }
    
            CHECK_EQUAL((s2d[iter1] < s2d2[iter1]), bl[iter1]);
            CHECK_EQUAL((s2d[iter1][iter2] < s2d2[iter1][iter2]), bl[iter1][iter2]);
            if (s2d[iter1] < s2d2[iter1]) {
                anyl = true;
            } else {
                alll = false;
            }
    
            CHECK( ble[iter1] == (s2d[iter1] <= s2d2[iter1]) );
            CHECK( ble[iter1][iter2] == (s2d[iter1][iter2] <= s2d2[iter1][iter2]) );
            if (s2d[iter1] <= s2d2[iter1]) {
                anyle = true;
            } else {
                allle = false;
            }
    
            CHECK_EQUAL((s2d[iter1] > s2d2[iter1]), bg[iter1]);
            CHECK_EQUAL((s2d[iter1][iter2] > s2d2[iter1][iter2]), bg[iter1][iter2]);
            if (s2d[iter1] > s2d2[iter1]) {
                anyg = true;
            } else {
                allg = false;
            }
    
            CHECK( bge[iter1] == (s2d[iter1] >= s2d2[iter1]) );
            CHECK( bge[iter1][iter2] == (s2d[iter1][iter2] >= s2d2[iter1][iter2]) );
            if (s2d[iter1] >= s2d2[iter1]) {
                anyge = true;
            } else {
                allge = false;
            }
        }
    }

    CHECK_EQUAL( alleq,  ( s2d == s2d2 ) ); 
    CHECK_EQUAL( anyneq, ( s2d != s2d2 ) ); 
    CHECK_EQUAL( alll,   ( s2d <  s2d2 ) ); 
    CHECK_EQUAL( allle,  ( s2d <= s2d2 ) ); 
    CHECK_EQUAL( allg,   ( s2d >  s2d2 ) ); 
    CHECK_EQUAL( allge,  ( s2d >= s2d2 ) ); 
    CHECK_EQUAL( anyeq,  s2d.AnyEqual(s2d2) ); 
    CHECK_EQUAL( allneq, s2d.AllNotEqual(s2d2) ); 
    CHECK_EQUAL( anyl,   s2d.AnyLess(s2d2) ); 
    CHECK_EQUAL( anyle,  s2d.AnyLessOrEqual(s2d2) ); 
    CHECK_EQUAL( anyg,   s2d.AnyGreater(s2d2) ); 
    CHECK_EQUAL( anyge,  s2d.AnyGreaterOrEqual(s2d2) ); 
}

template <class S2DT, typename ST>
void TestS2DModOpsS(const S2DT &enum_s2d, ST val)
{
    IMPORT_UT_CONTEXT();

    // Do temporary multisite logical operations
    S2DT and_op = enum_s2d & val;
    S2DT or_op =  enum_s2d | val;
    S2DT xor_op = enum_s2d ^ val;

    // Do in-place multisite logical operations
    S2DT cand_op = enum_s2d;
    S2DT cor_op =  enum_s2d;
    S2DT cxor_op = enum_s2d;
    cand_op &= val;
    cor_op  |= val;
    cxor_op ^= val;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (int iter1 = 0; iter1 < enum_s2d.GetSize(2); iter1++) {
        for (int iter2 = 0; iter2 < enum_s2d.GetSize(1); iter2++) {
            CHECK_EQUAL( enum_s2d[iter1] & val, and_op[iter1] );
            CHECK_EQUAL( enum_s2d[iter1][iter2] & val, and_op[iter1][iter2] );
            CHECK_EQUAL( enum_s2d[iter1] | val, or_op[iter1] );
            CHECK_EQUAL( enum_s2d[iter1][iter2] | val, or_op[iter1][iter2] );
            CHECK_EQUAL( enum_s2d[iter1] ^ val, xor_op[iter1] );
            CHECK_EQUAL( enum_s2d[iter1][iter2] ^ val, xor_op[iter1][iter2] );
            CHECK_EQUAL( enum_s2d[iter1] & val, cand_op[iter1] );
            CHECK_EQUAL( enum_s2d[iter1][iter2] & val, cand_op[iter1][iter2] );
            CHECK_EQUAL( enum_s2d[iter1] | val, cor_op[iter1] );
            CHECK_EQUAL( enum_s2d[iter1][iter2] | val, cor_op[iter1][iter2] );
            CHECK_EQUAL( enum_s2d[iter1] ^ val, cxor_op[iter1] );
            CHECK_EQUAL( enum_s2d[iter1][iter2] ^ val, cxor_op[iter1][iter2] );
        }
    }
}

template <class M2DT, typename ST>
void TestM2DModOpsS(const M2DT &enum_m2d, ST val)
{
    IMPORT_UT_CONTEXT();

    // Do temporary multisite logical operations
    M2DT and_op = enum_m2d & val;
    M2DT or_op =  enum_m2d | val;
    M2DT xor_op = enum_m2d ^ val;

    // Do in-place multisite logical operations
    M2DT cand_op = enum_m2d;
    M2DT cor_op =  enum_m2d;
    M2DT cxor_op = enum_m2d;
    cand_op &= val;
    cor_op  |= val;
    cxor_op ^= val;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (int iter1 = 0; iter1 < enum_m2d.GetSize(2); iter1++) {
            for (int iter2 = 0; iter2 < enum_m2d.GetSize(1); iter2++) {
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] & val, and_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] | val, or_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] ^ val, xor_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] & val, cand_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] | val, cor_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] ^ val, cxor_op[*si][iter1][iter2] );
            }
        }
    }
}

template <class M2DT, class M2DT2>
void TestM2DModOpsM2D(const M2DT &enum_m2d, M2DT2 &enum_m2d2)
{
    IMPORT_UT_CONTEXT();

    CHECK_EQUAL( enum_m2d.GetSize(), enum_m2d2.GetSize() );

    // Do temporary multisite logical operations
    M2DT and_op = enum_m2d & enum_m2d2;
    M2DT or_op =  enum_m2d | enum_m2d2;
    M2DT xor_op = enum_m2d ^ enum_m2d2;

    // Do in-place multisite logical operations
    M2DT cand_op = enum_m2d;
    M2DT cor_op =  enum_m2d;
    M2DT cxor_op = enum_m2d;
    cand_op &= enum_m2d2;
    cor_op  |= enum_m2d2;
    cxor_op ^= enum_m2d2;

    // Check the temporary against the in place
    CHECK_EQUAL(and_op, cand_op);
    CHECK_EQUAL(or_op, cor_op);
    CHECK_EQUAL(xor_op, cxor_op);

    // Check all the operations against operating on individual sites
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (int iter1 = 0; iter1 < enum_m2d.GetSize(2); iter1++) {
            for (int iter2 = 0; iter2 < enum_m2d.GetSize(1); iter2++) {
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] & enum_m2d2[*si][iter1][iter2], and_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] | enum_m2d2[*si][iter1][iter2], or_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] ^ enum_m2d2[*si][iter1][iter2], xor_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] & enum_m2d2[*si][iter1][iter2], cand_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] | enum_m2d2[*si][iter1][iter2], cor_op[*si][iter1][iter2] );
                CHECK_EQUAL( enum_m2d[*si][iter1][iter2] ^ enum_m2d2[*si][iter1][iter2], cxor_op[*si][iter1][iter2] );
            }
        }
    }
}

template <class M2DT, class ST>
void TestM2DTestOpsS(const M2DT &m2d, const ST &val)
{
    IMPORT_UT_CONTEXT();

    bool anyeq = false;
    bool anyneq = false;
    bool anyl = false;
    bool anyle = false;
    bool anyg = false;
    bool anyge = false;
    bool alleq = true;
    bool allneq = true;
    bool alll = true;
    bool allle = true;
    bool allg = true;
    bool allge = true;

    BoolM2D beq = m2d.Equal( val );
    BoolM2D bneq = m2d.NotEqual( val );
    BoolM2D bg = m2d.Greater( val );
    BoolM2D bge = m2d.GreaterOrEqual( val );
    BoolM2D bl = m2d.Less( val );
    BoolM2D ble = m2d.LessOrEqual( val );

    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si) {
        for (int iter1 = 0; iter1 < m2d.GetSize(2); iter1++) {
            for (int iter2 = 0; iter2 < m2d.GetSize(1); iter2++) {
        
                CHECK( (m2d[*si][iter1][iter2] == val) == beq[*si][iter1][iter2] );
                if (m2d[*si][iter1][iter2] == val) {
                    anyeq = true;
                } else {
                    alleq = false;
                }
        
                CHECK( (m2d[*si][iter1][iter2] != val) == bneq[*si][iter1][iter2] );
                if (m2d[*si][iter1][iter2] != val) {
                    anyneq = true;
                } else {
                    allneq = false;
                }
        
                CHECK( (m2d[*si][iter1][iter2] < val) == bl[*si][iter1][iter2] );
                if (m2d[*si][iter1][iter2] < val) {
                    anyl = true;
                } else {
                    alll = false;
                }
        
                CHECK( (m2d[*si][iter1][iter2] <= val) == ble[*si][iter1][iter2] );
                if (m2d[*si][iter1][iter2] <= val) {
                    anyle = true;
                } else {
                    allle = false;
                }
        
                CHECK( (m2d[*si][iter1][iter2] > val) == bg[*si][iter1][iter2] );
                if (m2d[*si][iter1][iter2] > val) {
                    anyg = true;
                } else {
                    allg = false;
                }
        
                CHECK( (m2d[*si][iter1][iter2] >= val) == bge[*si][iter1][iter2] );
                if (m2d[*si][iter1][iter2] >= val) {
                    anyge = true;
                } else {
                    allge = false;
                }
            }
        }
    }

    CHECK_EQUAL( alleq,  ( m2d == val ) ); 
    CHECK_EQUAL( allneq, ( m2d != val ) ); 
    CHECK_EQUAL( alll,   ( m2d <  val ) ); 
    CHECK_EQUAL( allle,  ( m2d <= val ) ); 
    CHECK_EQUAL( allg,   ( m2d >  val ) ); 
    CHECK_EQUAL( allge,  ( m2d >= val ) ); 
    CHECK_EQUAL( anyeq,  m2d.AnyEqual(val) ); 
    CHECK_EQUAL( anyneq, m2d.AllNotEqual(val) ); 
    CHECK_EQUAL( anyl,   m2d.AnyLess(val) ); 
    CHECK_EQUAL( anyle,  m2d.AnyLessOrEqual(val) ); 
    CHECK_EQUAL( anyg,   m2d.AnyGreater(val) ); 
    CHECK_EQUAL( anyge,  m2d.AnyGreaterOrEqual(val) ); 
}

// ***************************************************************************** 

#define ARR_SZ1		64
#define ARR_SZ2		(ARR_SZ1 * 2)
#define ARR_SZ3         (ARR_SZ1 / 2)
#define ARR_SZ4         (ARR_SZ3 / 2)
#define ARR_SZ5         (ARR_SZ4 / 2)

// ***************************************************************************** 

#define ARR22_SZ1	8
#define ARR21_SZ1	4
#define ARR22_SZ2	(2 * ARR22_SZ1)
#define ARR21_SZ2	(2 * ARR21_SZ1)

TEST(EnumM2DTests)
{
    RegEnumM2D v1;
    CHECK_EQUAL(0, v1.GetSize());				// GetSize method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL(0, v1[*si1].GetSize());			// operator index SITE
    RegEnumM2D v2(ARR_SZ1,ARR_SZ5);					// initialization constructor, size only
    CHECK_EQUAL(ARR_SZ1*ARR_SZ5, v2.GetSize());			// GetSize method
    CHECK_EQUAL(ARR_SZ1, v2.GetSize(2));			// GetSize method
    CHECK_EQUAL(ARR_SZ5, v2.GetSize(1));			// GetSize method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
	CHECK_EQUAL(ARR_SZ1, v2[*si1].GetSize(2));		// operator index SITE
	CHECK_EQUAL(ARR_SZ5, v2[*si1].GetSize(1));		// operator index SITE
    }
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2.SetValue(ii, RegEnumM1D(v2.GetSize(1),(RegEnum)ii));				// SetValue method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)ii, v2[ii]);				// operator index
    v2 = RE_MEDIUM;						// operator = int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RE_MEDIUM);				// operator index read

    RegEnumM2D v3(ARR_SZ1, ARR_SZ5, RE_HIGH);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(RE_HIGH, v3[ii]);				// operator index read

    // Make an array
    int val = 0x123;
    for (ii = 0; ii < ARR_SZ1; ii++) {
        for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
            v3[*si1][ii] = (RegEnum) val++;
        }
    }

    // Check it
    val = 0x123;
    for (ii = 0; ii < ARR_SZ1; ii++) {
        for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
            CHECK_EQUAL( val, v3[*si1][ii][0] );
            val++;
        }
    }

    TestM2DModOpsS( v3, RE_OFF );
    TestM2DModOpsS( v3, RE_LOW );
    TestM2DModOpsS( v3, RE_MEDIUM );
    TestM2DModOpsS( v3, RE_REGULAR );
    TestM2DModOpsS( v3, RE_HIGH );
    TestM2DModOpsS( v3, RE_KABOOM );

    TestM2DModOpsM2D( v3, v2 );

    TestM2DTestOpsS( v2, RE_OFF );
    TestM2DTestOpsS( v2, RE_LOW );
    TestM2DTestOpsS( v2, RE_MEDIUM );
    TestM2DTestOpsS( v2, RE_REGULAR );
    TestM2DTestOpsS( v2, RE_HIGH );
    TestM2DTestOpsS( v2, RE_KABOOM );

    BFEnumM2D b1(ARR_SZ1, 1, BF_FLAG1);
    BFEnumM2D b2(ARR_SZ1, 1, BF_FLAG3);
    BFEnumM2D b3(ARR_SZ1, 1, BF_FLAG5);

    CHECK_EQUAL( BF_FLAG3, b1 << 2 ); 
    CHECK_EQUAL( BF_FLAG3, b3 >> 2 ); 
    CHECK_EQUAL( b1 << 2, b3 >> 2 );

    b3 >>= 4;
    CHECK_EQUAL( b3, b1 );
    b3 <<= 2;
    CHECK_EQUAL( b3, b2 );

    b1[SITE_2] <<= 1;
    b1[SITE_3] <<= 2;
    b1[SITE_4] <<= 3;

    b2[SITE_1] >>= 2;
    b2[SITE_2] >>= 1;
    b2[SITE_4] <<= 1;

    CHECK_EQUAL( b1, b2 );


    v1.Resize(ARR22_SZ2, ARR21_SZ2);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR22_SZ2; ii++)
	     v1[*si1][ii] = (RegEnum) ii;
    int sstart = ARR22_SZ2 / 4;
    int sstop = ((ARR22_SZ2 / 4) + ARR22_SZ1) - 1;

    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(ARR22_SZ1, v2.GetSize(2));
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK_EQUAL((RegEnum)(ii + sstart), v2[ii]);

    startM[SITE_2] += 1;
    stopM [SITE_2] += 1;

    startM[SITE_3] += 2;
    stopM [SITE_3] += 2;

    startM[SITE_4] += 3;
    stopM [SITE_4] += 3;

    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(ARR22_SZ1, v2.GetSize(2));
    for (ii = 0; ii < ARR22_SZ1; ii++)
    {
        CHECK_EQUAL((RegEnum)(ii + sstart)    , v2[SITE_1][ii]);
        CHECK_EQUAL((RegEnum)((ii + sstart)+1), v2[SITE_2][ii]);
        CHECK_EQUAL((RegEnum)((ii + sstart)+2), v2[SITE_3][ii]);
        CHECK_EQUAL((RegEnum)((ii + sstart)+3), v2[SITE_4][ii]);
    }

    startM[SITE_4] -= 5;
    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(UTL_VOID,v2);

    startM = 1;
    stopM = 0;
    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(UTL_VOID,v2);

    v2 = v1.Slice(sstart, sstop);
    CHECK_EQUAL(ARR22_SZ1, v2.GetSize(2));
    for (ii = 0; ii < ARR22_SZ1; ii++)
	CHECK_EQUAL((RegEnum)(ii + sstart), v2[ii]);

    // Check the types
    CHECK_EQUAL( "BFEnum", b1.GetEnumName() );
    CHECK_EQUAL( "BFEnum", (b1|BF_FLAG5).GetEnumName() );
    BasicEnumM2D be1(b1);
    CHECK_EQUAL( "BFEnum", be1.GetEnumName() );
    be1 = v1;
    CHECK_EQUAL( "RegEnum", be1.GetEnumName() );


    RegEnumM2D v8 = RegEnumS2D(19,19,RE_KABOOM);
    CHECK_EQUAL(RE_KABOOM,v8);
    CHECK_EQUAL(19*19,v8.GetSize());
    CHECK_EQUAL(19,v8.GetSize(1));
    CHECK_EQUAL(19,v8.GetSize(2));
    v8[SITE_1][18] = RE_OFF;
    CHECK_EQUAL(RE_KABOOM,v8[SITE_1][0]);
    CHECK((v8[SITE_1][18] == RE_KABOOM) == false);
    CHECK_EQUAL(RE_OFF,v8[SITE_1][18]);
    v8[SITE_1] = RE_HIGH;
    CHECK_EQUAL(RE_HIGH,v8[SITE_1][0]);
    CHECK_EQUAL(RE_HIGH,v8[SITE_1][18]);
    
    v1 = RegEnumS2D(10,10,RE_OFF);
    CHECK_EQUAL(RE_OFF,v1);
    CHECK_EQUAL(10*10,v1.GetSize());
    CHECK_EQUAL(10,v1.GetSize(1));
    CHECK_EQUAL(10,v1.GetSize(2));
    v1[SITE_1][9] = RE_KABOOM;
    CHECK_EQUAL(RE_OFF,v1[SITE_1][0]);
    CHECK((v1[SITE_1][9] == RE_OFF) == false);
    CHECK_EQUAL(RE_KABOOM,v1[SITE_1][9]);
    v1[SITE_1] = RE_HIGH;
    CHECK_EQUAL(RE_HIGH,v1[SITE_1][0]);
    CHECK_EQUAL(RE_HIGH,v1[SITE_1][9]);



    const RegEnumM1D m1d1( 15, RE_OFF );
    RegEnumM1D m1d2( 15, RE_LOW );
    m1d2[SITE_1][0] = RE_MEDIUM;
    m1d2[SITE_2][1] = RE_REGULAR;
    m1d2[SITE_3][2] = RE_HIGH;
    RegEnumM2D v11( m1d1 ),v12(m1d2);
    CHECK_EQUAL(m1d1,v11[0]);
    CHECK_EQUAL(m1d2,v12[0]);
    v11 = m1d2;
    v12 = m1d1;
    CHECK_EQUAL(m1d2,v11[0]);
    CHECK_EQUAL(m1d1,v12[0]);
    v11 = RE_OFF;
    CHECK_EQUAL(m1d1[SITE_1],v11[SITE_1][0]);

    // MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK_EQUAL(false, v1.Valid());
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    RegEnumM2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(v1, vv);

    v2 = UTL_VOID;
    v1.Resize(4, 4, (RegEnum)20);					// verify return from UTL_VOID
    CHECK_EQUAL((RegEnum)20, v1);
    v2.Resize(5, 5, (RegEnum)30);
    CHECK_EQUAL((RegEnum)30, v2);

    RegEnumM ms1;
    int cnt = 13;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	ms1[*si1] = (RegEnum)cnt++;
    RegEnumM2D v10(8, 8, ms1);					// contructor with RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    v10 = ms1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    v10.Resize(8, 8, ms1, SV_CONTENT_LOSE);		// Resize RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    RegEnumM ms2 = ms1 & (RegEnum)7;
    v2 = v10 & ms2;					// operator & RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL((ms1[*si1] & ms2[*si1]), v2[*si1]);
    v2 = v10 | ms2;					// operator | RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL(v2[*si1][0][0], (ms1[*si1] | ms2[*si1]));
    v2 = v10 ^ ms2;					// operator ^ RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] ^ ms2[*si1]), v2[*si1]);
    v2 = v10;
    v10 = ms1;						// operator = RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    v10 = v2;
    v10 &= ms2;						// operator &= RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] & ms2[*si1]), v10[*si1]);
    v10 = v2;
    v10 |= ms2;						// operator |= RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] | ms2[*si1]), v10[*si1]);
    v10 = v2;
    v10 ^= ms2;						// operator ^= RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] ^ ms2[*si1]), v10[*si1]);
}

// ***************************************************************************** 

TEST(EnumS2DTests)
{
    RegEnumS2D v1;					// default constructor
    CHECK_EQUAL(0, v1.GetSize());				// GetSize method
    RegEnumS2D v2(ARR_SZ1,ARR_SZ3);				// initialization constructor, size only
    CHECK_EQUAL(ARR_SZ1*ARR_SZ3, v2.GetSize());			// GetSize method
    CHECK_EQUAL(ARR_SZ3, v2.GetSize(1));			// GetSize method
    CHECK_EQUAL(ARR_SZ1, v2.GetSize(2));			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = (RegEnum)ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)ii, v2[ii]);
    v2 = RE_HIGH;						// operator = int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(RE_HIGH, v2[ii]);				// operator index read
    RegEnumS2D v3(ARR_SZ1, ARR_SZ3, RE_LOW);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(RE_LOW, v3[ii]);				// operator index read

    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = v3[ii];

    CHECK_EQUAL(v3, v2);				        // operator == EnumS2D
    CHECK_EQUAL(RE_LOW, v3);			        // operator == int
                                                        // 
    v3 >>= 1;
    CHECK((v2 == v3) == false);				// operator == EnumS2D
    CHECK((v3 == RE_LOW) == false);			// operator == int
    CHECK(v2 != v3);					// operator != EnumS2D
    CHECK(v3 != RE_LOW);				// operator != int

    v1.Resize(ARR_SZ3,ARR_SZ1);					// Resize method, no initialization
    CHECK_EQUAL(ARR_SZ3*ARR_SZ1, v1.GetSize());
    CHECK_EQUAL(ARR_SZ1, v1.GetSize(1));
    CHECK_EQUAL(ARR_SZ3, v1.GetSize(2));

    BFEnumS2D b1( ARR_SZ4, ARR_SZ5, BF_FLAG3 );
    BFEnumS2D b2( ARR_SZ4, ARR_SZ5, BF_FLAG5 );

    TestS2DModOpsS( b1, BF_FLAG1 ); 
    TestS2DModOpsS( b1, BF_FLAG2 ); 
    TestS2DModOpsS( b1, BF_FLAG3 ); 
    TestS2DModOpsS( b1, BF_FLAG4 ); 
    TestS2DModOpsS( b1, BF_FLAG5 ); 
    TestS2DModOpsS( b1, BF_FLAG6 ); 
    TestS2DModOpsS( b1, BF_FLAG7 );

    CHECK_EQUAL( BF_FLAG5, b1 << 2 );
    CHECK_EQUAL( BF_FLAG1, b1 >> 2 );
    CHECK_EQUAL( b2, b1 << 2 );

    // Test the test operations on single values
    b1[1] = BF_FLAG2;
    b1[2] = BF_FLAG4;

    TestS2DTestOpsS( b1, BF_FLAG1 );
    TestS2DTestOpsS( b1, BF_FLAG2 );
    TestS2DTestOpsS( b1, BF_FLAG3 );
    TestS2DTestOpsS( b1, BF_FLAG4 );
    TestS2DTestOpsS( b1, BF_FLAG5 );
    TestS2DTestOpsS( b1, BF_FLAG6 );
    TestS2DTestOpsS( b1, BF_FLAG7 );

    b2[3] = BF_FLAG7;
    b2[4] = BF_FLAG6;

    TestS2DTestOpsS( b2, BF_FLAG1 );
    TestS2DTestOpsS( b2, BF_FLAG2 );
    TestS2DTestOpsS( b2, BF_FLAG3 );
    TestS2DTestOpsS( b2, BF_FLAG4 );
    TestS2DTestOpsS( b2, BF_FLAG5 );
    TestS2DTestOpsS( b2, BF_FLAG6 );
    TestS2DTestOpsS( b2, BF_FLAG7 );

    // Test the test operations on array values
    b2[5] = BF_FLAG3;
    TestS2DTestOpsS2D( b1, b2 );

    // Check the types
    CHECK_EQUAL( "BFEnum", b1.GetEnumName() );
    CHECK_EQUAL( "BFEnum", (b1|BF_FLAG5).GetEnumName() );
    BasicEnumS2D be1(b1);
    CHECK_EQUAL( "BFEnum", be1.GetEnumName() );
    be1 = v1;
    CHECK_EQUAL( "RegEnum", be1.GetEnumName() );


    v1.Resize(ARR_SZ2, 1, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = (RegEnum) ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK_EQUAL(ARR_SZ1, v2.GetSize());			// Slice method
    CHECK_EQUAL(1, v2.GetSize(1));		        // Slice method
    CHECK_EQUAL(ARR_SZ1, v2.GetSize(2));		// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)(ii + sstart), v2[ii]);

    const RegEnumS2D v8 = v1;
    RRegEnumS2DIter ri1;				// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK_EQUAL((RegEnum)cnt++, *ri1);
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK_EQUAL((RegEnum)cnt--, *ri1);
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK_EQUAL((RegEnum)cnt, *ri1);
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK_EQUAL((RegEnum)cnt, *ri1);
	cnt -= 4;
    }

    cnt = 234;
    RWRegEnumS2DIter wi1;
    for (wi1 = v1.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = (RegEnum)cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK_EQUAL((RegEnum)(234 + ii), v1[ii]);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK_EQUAL((RegEnum)ii, v8[ii]);			// check smart copy

    RegEnumS2D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = (RegEnum) cnt; 
	cnt *= 2;
    }
							// recursive iterators
    cnt = 0;
    /*for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	cnt += (int) *wi1;
	for (RWRegEnumS2DIter wi2 = wi1; !wi2.End(); wi2++)
	   cnt += *wi2;
    }
    CHECK_EQUAL(1048576, cnt);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); wi1++) {		// Begin, End, operator ++
	cnt += (int) *wi1;
	for (RWRegEnumS2DIter wi2 = wi1; !wi2.End(); wi2--)
	   cnt += *wi2;
    }
    CHECK_EQUAL(196589, cnt);
    */

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK_EQUAL(false, v1.Valid());
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    IntS2D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(v1, vv);
}

// ***************************************************************************** 

TEST(EnumM1DTests)
{
    RegEnumM1D v1;
    CHECK_EQUAL(0, v1.GetSize());				// GetSize method
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL(0, v1[*si1].GetSize());			// operator index SITE
    RegEnumM1D v2(ARR_SZ1);					// initialization constructor, size only
    CHECK_EQUAL(ARR_SZ1, v2.GetSize());			// GetSize method
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ARR_SZ1, v2[*si1].GetSize());		// operator index SITE
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2.SetValue(ii, (RegEnum)ii);				// SetValue method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)ii, v2[ii]);				// operator index
    v2 = RE_MEDIUM;						// operator = int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK(v2[ii] == RE_MEDIUM);				// operator index read
    RegEnumM1D v3(ARR_SZ1, RE_HIGH);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(RE_HIGH, v3[ii]);				// operator index read

    // Make an array
    int val = 0x123;
    for (ii = 0; ii < ARR_SZ1; ii++) {
        for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
            v3[*si1][ii] = (RegEnum) val++;
        }
    }

    // Check it
    val = 0x123;
    for (ii = 0; ii < ARR_SZ1; ii++) {
        for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
            CHECK_EQUAL( val, v3[*si1][ii] );
            val++;
        }
    }

    TestM1DModOpsS( v3, RE_OFF );
    TestM1DModOpsS( v3, RE_LOW );
    TestM1DModOpsS( v3, RE_MEDIUM );
    TestM1DModOpsS( v3, RE_REGULAR );
    TestM1DModOpsS( v3, RE_HIGH );
    TestM1DModOpsS( v3, RE_KABOOM );

    TestM1DModOpsM1D( v3, v2 );

    TestM1DTestOpsS( v2, RE_OFF );
    TestM1DTestOpsS( v2, RE_LOW );
    TestM1DTestOpsS( v2, RE_MEDIUM );
    TestM1DTestOpsS( v2, RE_REGULAR );
    TestM1DTestOpsS( v2, RE_HIGH );
    TestM1DTestOpsS( v2, RE_KABOOM );

    BFEnumM1D b1(ARR_SZ1, BF_FLAG1);
    BFEnumM1D b2(ARR_SZ1, BF_FLAG3);
    BFEnumM1D b3(ARR_SZ1, BF_FLAG5);

    CHECK_EQUAL( BF_FLAG3, b1 << 2 ); 
    CHECK_EQUAL( BF_FLAG3, b3 >> 2 ); 
    CHECK_EQUAL( b1 << 2, b3 >> 2 );

    b3 >>= 4;
    CHECK_EQUAL( b3, b1 );
    b3 <<= 2;
    CHECK_EQUAL( b3, b2 );

    b1[SITE_2] <<= 1;
    b1[SITE_3] <<= 2;
    b1[SITE_4] <<= 3;

    b2[SITE_1] >>= 2;
    b2[SITE_2] >>= 1;
    b2[SITE_4] <<= 1;

    CHECK_EQUAL( b1, b2 );

    v1.Resize(ARR_SZ2, 0);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < ARR_SZ2; ii++)
	     v1[*si1][ii] = (RegEnum) ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;


    IntM startM(sstart),stopM(sstop);

    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(ARR_SZ1, v2.GetSize());
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)(ii + sstart), v2[ii]);

    startM[SITE_2] += 10;
    stopM [SITE_2] += 10;

    startM[SITE_3] += 15;
    stopM [SITE_3] += 15;

    startM[SITE_4] += 20;
    stopM [SITE_4] += 20;

    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(ARR_SZ1, v2.GetSize());
    for (ii = 0; ii < ARR_SZ1; ii++)
    {
        CHECK_EQUAL((RegEnum)(ii + sstart)     , v2[SITE_1][ii]);
        CHECK_EQUAL((RegEnum)((ii + sstart)+10), v2[SITE_2][ii]);
        CHECK_EQUAL((RegEnum)((ii + sstart)+15), v2[SITE_3][ii]);
        CHECK_EQUAL((RegEnum)((ii + sstart)+20), v2[SITE_4][ii]);
    }

    startM[SITE_4] -= 5;
    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(UTL_VOID,v2);

    startM = 1;
    stopM = 0;
    v2 = v1.Slice(startM, stopM);
    CHECK_EQUAL(UTL_VOID,v2);

    v2 = v1.Slice(sstart, sstop);
    CHECK_EQUAL(ARR_SZ1, v2.GetSize());
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)(ii + sstart), v2[ii]);

    // Check the types
    CHECK_EQUAL( "BFEnum", b1.GetEnumName() );
    CHECK_EQUAL( "BFEnum", (b1|BF_FLAG5).GetEnumName() );
    BasicEnumM1D be1(b1);
    CHECK_EQUAL( "BFEnum", be1.GetEnumName() );
    be1 = v1;
    CHECK_EQUAL( "RegEnum", be1.GetEnumName() );


    RegEnumM1D v8 = RegEnumS1D(19,RE_KABOOM);
    CHECK_EQUAL(RE_KABOOM,v8);
    CHECK_EQUAL(19,v8.GetSize());
    v8[SITE_1][18] = RE_OFF;
    CHECK_EQUAL(RE_KABOOM,v8[SITE_1][0]);
    CHECK((v8[SITE_1][18] == RE_KABOOM) == false);
    CHECK_EQUAL(RE_OFF,v8[SITE_1][18]);
    v8[SITE_1] = RE_HIGH;
    CHECK_EQUAL(RE_HIGH,v8[SITE_1][0]);
    CHECK_EQUAL(RE_HIGH,v8[SITE_1][18]);
    
    v1 = RegEnumS1D(10,RE_OFF);
    CHECK_EQUAL(RE_OFF,v1);
    CHECK_EQUAL(10,v1.GetSize());
    v1[SITE_1][9] = RE_KABOOM;
    CHECK_EQUAL(RE_OFF,v1[SITE_1][0]);
    CHECK((v1[SITE_1][9] == RE_OFF) == false);
    CHECK_EQUAL(RE_KABOOM,v1[SITE_1][9]);
    v1[SITE_1] = RE_HIGH;
    CHECK_EQUAL(RE_HIGH,v1[SITE_1][0]);
    CHECK_EQUAL(RE_HIGH,v1[SITE_1][9]);

    // MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK_EQUAL(false, v1.Valid());
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    RegEnumM1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(v1, vv);

    v2 = UTL_VOID;
    v1.Resize(4, (RegEnum)20);					// verify return from UTL_VOID
    CHECK_EQUAL((RegEnum)20, v1);
    v2.Resize(5, (RegEnum)30);
    CHECK_EQUAL((RegEnum)30, v2);

    RegEnumM ms1;
    int cnt = 13;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	ms1[*si1] = (RegEnum)cnt++;
    RegEnumM1D v10(8, ms1);					// contructor with RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    v10 = ms1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    v10.Resize(8, ms1, SV_CONTENT_LOSE);		// Resize RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    RegEnumM ms2 = ms1 & (RegEnum)7;
    v2 = v10 & ms2;					// operator & RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] & ms2[*si1]), v2[*si1]);
    v2 = v10 | ms2;					// operator | RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] | ms2[*si1]), v2[*si1]);
    v2 = v10 ^ ms2;					// operator ^ RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] ^ ms2[*si1]), v2[*si1]);
    v2 = v10;
    v10 = ms1;						// operator = RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(ms1[*si1], v10[*si1]);
    v10 = v2;
    v10 &= ms2;						// operator &= RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] & ms2[*si1]), v10[*si1]);
    v10 = v2;
    v10 |= ms2;						// operator |= RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] | ms2[*si1]), v10[*si1]);
    v10 = v2;
    v10 ^= ms2;						// operator ^= RegEnumM
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL((ms1[*si1] ^ ms2[*si1]), v10[*si1]);
}

// ***************************************************************************** 

TEST(EnumS1DTests)
{
    RegEnumS1D v1;					// default constructor
    CHECK_EQUAL(0, v1.GetSize());				// GetSize method
    RegEnumS1D v2(ARR_SZ1);				// initialization constructor, size only
    CHECK_EQUAL(ARR_SZ1, v2.GetSize());			// GetSize method
    int ii = 0;
    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = (RegEnum)ii;					// operator index assignment
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)ii, v2[ii]);
    v2 = RE_HIGH;						// operator = int
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(RE_HIGH, v2[ii]);				// operator index read
    RegEnumS1D v3(ARR_SZ1, RE_LOW);				// initialization constructor, size and value
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL(RE_LOW, v3[ii]);				// operator index read

    for (ii = 0; ii < ARR_SZ1; ii++)
	v2[ii] = v3[ii];

    CHECK_EQUAL(v3, v2);				        // operator == EnumS1D
    CHECK_EQUAL(RE_LOW, v3);			        // operator == int
                                                        // 
    v3 >>= 1;
    CHECK((v2 == v3) == false);				// operator == EnumS1D
    CHECK((v3 == RE_LOW) == false);			// operator == int
    CHECK(v2 != v3);					// operator != EnumS1D
    CHECK(v3 != RE_LOW);				// operator != int

    v1.Resize(ARR_SZ2);					// Resize method, no initialization
    CHECK_EQUAL(ARR_SZ2, v1.GetSize());

    BFEnumS1D b1( ARR_SZ1, BF_FLAG3 );
    BFEnumS1D b2( ARR_SZ1, BF_FLAG5 );

    TestS1DModOpsS( b1, BF_FLAG1 ); 
    TestS1DModOpsS( b1, BF_FLAG2 ); 
    TestS1DModOpsS( b1, BF_FLAG3 ); 
    TestS1DModOpsS( b1, BF_FLAG4 ); 
    TestS1DModOpsS( b1, BF_FLAG5 ); 
    TestS1DModOpsS( b1, BF_FLAG6 ); 
    TestS1DModOpsS( b1, BF_FLAG7 );

    CHECK_EQUAL( BF_FLAG5, b1 << 2 );
    CHECK_EQUAL( BF_FLAG1, b1 >> 2 );
    CHECK_EQUAL( b2, b1 << 2 );

    // Test the test operations on single values
    b1[1] = BF_FLAG2;
    b1[2] = BF_FLAG4;

    TestS1DTestOpsS( b1, BF_FLAG1 );
    TestS1DTestOpsS( b1, BF_FLAG2 );
    TestS1DTestOpsS( b1, BF_FLAG3 );
    TestS1DTestOpsS( b1, BF_FLAG4 );
    TestS1DTestOpsS( b1, BF_FLAG5 );
    TestS1DTestOpsS( b1, BF_FLAG6 );
    TestS1DTestOpsS( b1, BF_FLAG7 );

    b2[3] = BF_FLAG7;
    b2[4] = BF_FLAG6;

    TestS1DTestOpsS( b2, BF_FLAG1 );
    TestS1DTestOpsS( b2, BF_FLAG2 );
    TestS1DTestOpsS( b2, BF_FLAG3 );
    TestS1DTestOpsS( b2, BF_FLAG4 );
    TestS1DTestOpsS( b2, BF_FLAG5 );
    TestS1DTestOpsS( b2, BF_FLAG6 );
    TestS1DTestOpsS( b2, BF_FLAG7 );

    // Test the test operations on array values
    b2[5] = BF_FLAG3;
    TestS1DTestOpsS1D( b1, b2 );

    // Check the types
    CHECK_EQUAL( "BFEnum", b1.GetEnumName() );
    CHECK_EQUAL( "BFEnum", (b1|BF_FLAG5).GetEnumName() );
    BasicEnumS1D be1(b1);
    CHECK_EQUAL( "BFEnum", be1.GetEnumName() );
    be1 = v1;
    CHECK_EQUAL( "RegEnum", be1.GetEnumName() );


    v1.Resize(ARR_SZ2, 0);
    for (ii = 0; ii < ARR_SZ2; ii++)
	v1[ii] = (RegEnum) ii;
    int sstart = ARR_SZ2 / 4;
    int sstop = ((ARR_SZ2 / 4) + ARR_SZ1) - 1;
    v2 = v1.Slice(sstart, sstop);
    CHECK_EQUAL(ARR_SZ1, v2.GetSize());			// Slice method
    for (ii = 0; ii < ARR_SZ1; ii++)
	CHECK_EQUAL((RegEnum)(ii + sstart), v2[ii]);

    const RegEnumS1D v8 = v1;
    RRegEnumS1DIter ri1;				// read iterator
    int cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ++ri1)		// Begin, End, operator ++
	CHECK_EQUAL((RegEnum)cnt++, *ri1);
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); --ri1)		// RBegin, REnd, operator --
	CHECK_EQUAL((RegEnum)cnt--, *ri1);
    cnt = 0;
    for (ri1 = v8.Begin(); !ri1.End(); ri1 += 4) {	// Begin, End, operator +=
	CHECK_EQUAL((RegEnum)cnt, *ri1);
	cnt += 4;
    }
    cnt = ARR_SZ2 - 1;
    for (ri1 = v8.RBegin(); !ri1.REnd(); ri1 -= 4) {	// Begin, End, operator -=
	CHECK_EQUAL((RegEnum)cnt, *ri1);
	cnt -= 4;
    }

    cnt = 234;
    RWRegEnumS1DIter wi1;
    for (wi1 = v1.Begin(); !wi1.End(); ++wi1)		// Begin, End, operator ++
	*wi1 = (RegEnum)cnt++; 
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK_EQUAL((RegEnum)(234 + ii), v1[ii]);
    for (ii = 0; ii < ARR_SZ2; ii++)
	CHECK_EQUAL((RegEnum)ii, v8[ii]);			// check smart copy

    RegEnumS1D v9(16);
    cnt = 1;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	// should make 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768
	*wi1 = (RegEnum) cnt; 
	cnt *= 2;
    }
							// recursive iterators
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (int) *wi1;
	for (RWRegEnumS1DIter wi2 = wi1; !wi2.End(); ++wi2)
	   cnt += *wi2;
    }
    CHECK_EQUAL(1048576, cnt);
    cnt = 0;
    for (wi1 = v9.Begin(); !wi1.End(); ++wi1) {		// Begin, End, operator ++
	cnt += (int) *wi1;
	for (RWRegEnumS1DIter wi2 = wi1; !wi2.End(); --wi2)
	   cnt += *wi2;
    }
    CHECK_EQUAL(196589, cnt);

							// MagigVar support
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK_EQUAL(false, v1.Valid());
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    IntS1D vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(v1, vv);
}

// ***************************************************************************** 

TEST(EnumSLTests)
{
    RegEnumSL v1(10);					// initialization constructor
    CHECK_EQUAL(10, v1.GetSize());
    RegEnumSL v2(10, (RegEnum)23);					// initialization constructor
    CHECK_EQUAL(10, v2.GetSize());
    int ii = 0;
    for (int ii = 0; ii < 10; ii++)
	CHECK_EQUAL((RegEnum)23, v2[ii]);				// operator index read
    CHECK_EQUAL((RegEnum)23, v2);                                    // operator == unsigned
    CHECK((v2 == (RegEnum)22) == false);                         // operator == unsigned
    CHECK(v2 < (RegEnum)24);                                     // operator < unsigned
    CHECK((v2 < (RegEnum)22) == false);                          // operator < unsigned
    CHECK(v2 <= (RegEnum)24);                                    // operator <= unsigned
    CHECK(v2 <= (RegEnum)23);                                    // operator <= unsigned
    CHECK((v2 <= (RegEnum)22) == false);                         // operator <= unsigned
    CHECK(v2 > (RegEnum)22);                                     // operator > unsigned
    CHECK((v2 > (RegEnum)24) == false);                          // operator > unsigned
    CHECK(v2 >= (RegEnum)22);                                    // operator >= unsigned
    CHECK(v2 >= (RegEnum)23);                                    // operator >= unsigned
    CHECK((v2 >= (RegEnum)24) == false);                         // operator >= unsigned
    for (int ii = 0; ii < 10; ii++)
	v1[ii] = (RegEnum)ii;					// operator index write
    for (int ii = 0; ii < 10; ii++)
	CHECK_EQUAL((RegEnum)ii, v1[ii]);
    RegEnumSL v3 = v1;					// copy constructor
    CHECK_EQUAL(v3, v1);					// operator == RegEnumSL
    CHECK(v1 >= v3);					// operator >= RegEnumSL
    CHECK(v3 <= v1);					// operator <= RegEnumSL
    for (int ii = 0; ii < 10; ii++)
	CHECK_EQUAL((RegEnum)ii, v3[ii]);
    v1[2] = (RegEnum)20;
    for (int ii = 0; ii < 10; ii++)
	CHECK_EQUAL((RegEnum)ii, v3[ii]);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == RegEnumSL
    CHECK(v1 != v3);					// operator != RegEnumSL
    CHECK(v3 < v1);					// operator < RegEnumSL
    CHECK(v3 <= v1);					// operator <= RegEnumSL
    CHECK(v1 > v3);					// operator > RegEnumSL
    CHECK(v1 >= v3);					// operator >= RegEnumSL
    v1[2] = (RegEnum)2;
    CHECK_EQUAL(v3, v1);					// operator == RegEnumSL

    v2 = (RegEnum)44;						// operator = int
    CHECK_EQUAL(1, v2.GetSize());
    v2 += (RegEnum)45;						// operator += int
    CHECK_EQUAL(2, v2.GetSize());
    CHECK_EQUAL((RegEnum)44, v2[0]);
    CHECK_EQUAL((RegEnum)45, v2[1]);
    CHECK_EQUAL(false, v2.Empty());				// Empty method
    v2.PushFront((RegEnum)43);					// PushFront method
    CHECK_EQUAL(3, v2.GetSize());
    CHECK_EQUAL((RegEnum)43, v2[0]);
    CHECK_EQUAL((RegEnum)44, v2[1]);
    CHECK_EQUAL((RegEnum)45, v2[2]);
    CHECK_EQUAL((RegEnum)45, v2.PopBack());				// PopBack method
    CHECK_EQUAL((RegEnum)2, v2.GetSize());
    CHECK_EQUAL((RegEnum)43, v2.PopFront());				// PopFront method
    CHECK_EQUAL((RegEnum)1, v2.GetSize());
    CHECK_EQUAL((RegEnum)44, v2.Front());				// Front method
    CHECK_EQUAL((RegEnum)44, v2.Back());				// Back method
    v2 -= (RegEnum)44;						// operator -= int
    CHECK(v2.Empty());					// Empty method
    v2 += v1;						// operator += RegEnumSL
    CHECK_EQUAL(v2, v1);
    v2 -= v1;						// operator -= RegEnumSL
    CHECK(v2.Empty());					// Empty method
    v2 = (RegEnum)22;
    v2.PushBack((RegEnum)23);					// PushBack int method
    CHECK_EQUAL(2, v2.GetSize());
    CHECK_EQUAL((RegEnum)22, v2[0]);
    CHECK_EQUAL((RegEnum)23, v2[1]);
    v2.PushBack(v1);					// PushBack int method
    CHECK_EQUAL(12, v2.GetSize());
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK_EQUAL(10, v2.GetSize()); 
    RegEnumSLIter it1;
    int cnt = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	CHECK_EQUAL(v3[cnt++], *it1);
    CHECK_EQUAL(v3.GetSize(), cnt);
    cnt = 0;
    for (RegEnumSLIter it2 = v2.Begin(); !it2.End(); it2 += 2)	// Begin and End methods, iterator operator +=
	CHECK_EQUAL(v2[cnt++ * 2], *it2);
    cnt = 0;
    for (it1 = v3.RBegin(); !it1.REnd(); --it1)		// RBegin and End methods, iterator operator --
	CHECK_EQUAL(v3[v3.GetSize() - 1 - cnt++], *it1);
    CHECK_EQUAL(v3.GetSize(), cnt);
    cnt = 0;
    for (it1 = v2.RBegin(); !it1.REnd(); it1 -= 2)	// RBegin and End methods, iterator operator -=
	CHECK_EQUAL(v2[v2.GetSize() - 1 - (cnt++ * 2)], *it1);
    v3.Erase();
    CHECK_EQUAL(0, v3.GetSize());
    CHECK(v3.Empty());
    for (it1 = v3.Begin(); !it1.End(); ++it1)
	CHECK(false);

    for (ii = 0; ii < 10; ii++)
	v3 += (RegEnum)ii;
    cnt = 0;
    int sum = 0;
    for (it1 = v3.Begin(); !it1.End(); ++it1) {
	for (RegEnumSLIter it3 = it1; !it3.End(); ++it3) {	// nested iterators
	    cnt++;
	    sum += *it3;
	}
    }
    CHECK_EQUAL(55, cnt);
    CHECK_EQUAL(330, sum);

    CHECK_EQUAL(3, v3.Find((RegEnum)3));
    CHECK_EQUAL(8, v3.Find((RegEnum)8));
    CHECK_EQUAL(2, v3.RFind((RegEnum)2));
    CHECK_EQUAL(7, v3.RFind((RegEnum)7));
    CHECK_EQUAL(1, v3.Count((RegEnum)8));
    v3 += (RegEnum)3;
    v3 += (RegEnum)5;
    v3 += (RegEnum)8;
    CHECK_EQUAL(10, v3.Find((RegEnum)3, 4));
    CHECK_EQUAL(12, v3.RFind((RegEnum)8));
    CHECK_EQUAL(8, v3.RFind((RegEnum)8, 11));
    CHECK_EQUAL(2, v3.Count((RegEnum)3));

    v1.Erase();
    v2.Erase();
    v3.Erase();
    RegEnumSL v4;
    for (ii = 0; ii < 10; ii++) {
	v1 += (RegEnum)(9 - ii);
	v2 += (RegEnum)(9 - ii);
	v3 += (RegEnum)(9 - ii);
	v4 += (RegEnum)(9 - ii);
    }
    for (ii = 0; ii < 10; ii++) {
	v1 += (RegEnum)(ii + 5);
	v2 += (RegEnum)(ii + 5);
	v3 += (RegEnum)(ii + 5);
	v4 += (RegEnum)(ii + 5);
    }
    v1.AscendingSort(false);
    CHECK_EQUAL(20, v1.GetSize());
    for (ii = 1; ii < v1.GetSize(); ii++)
	CHECK(v1[ii] >= v1[ii - 1]);
    v2.AscendingSort(true);
    CHECK_EQUAL(15, v2.GetSize());
    for (ii = 1; ii < v2.GetSize(); ii++)
	CHECK(v2[ii] > v2[ii - 1]);
    v3.DescendingSort(false);
    CHECK_EQUAL(20, v3.GetSize());
    for (ii = 1; ii < v3.GetSize(); ii++)
	CHECK(v3[ii] <= v3[ii - 1]);
    v4.DescendingSort(true);
    CHECK_EQUAL(15, v4.GetSize());
    for (ii = 1; ii < v4.GetSize(); ii++)
	CHECK(v4[ii] < v4[ii - 1]);

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK_EQUAL(false, v1.Valid());
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    RegEnumSL vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(v1, vv);
}

// ***************************************************************************** 
// ***************************************************************************** 

struct AnyAllStruct {
    bool anyeq;
    bool anyneq ;
    bool anyl;
    bool anyle;
    bool anyg;
    bool anyge;
    bool alleq;
    bool allneq;
    bool alll;
    bool allle;
    bool allg;
    bool allge;
   
    void Init()
    {
    	anyeq = anyneq = anyl = anyle = anyg = anyge = false;
    	alleq = allneq = alll = allle = allg = allge = true;
    }
};

template <class RT, class CT>
void TestMSVals(AnyAllStruct &res, const RT &v1, const CT &val)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	if (v1[*si1] == val)
	    res.anyeq = true;
    	if (v1[*si1] != val)
	    res.anyneq = true;
    	if (v1[*si1] < val)
	    res.anyl = true;
    	if (v1[*si1] <= val)
	    res.anyle = true;
    	if (v1[*si1] > val)
	    res.anyg = true;
    	if (v1[*si1] >= val)
	    res.anyge = true;
	if (v1[*si1] != val)
	    res.alleq = false;
	if (v1[*si1] == val)
	    res.allneq = false;
	if (v1[*si1] >= val)
	    res.alll = false;
	if (v1[*si1] > val)
	    res.allle = false;
	if (v1[*si1] <= val)
	    res.allg = false;
	if (v1[*si1] < val)
	    res.allge = false;
    }
}

template <class RT, class CT>
void TestMMVals(AnyAllStruct &res, const RT &v1, const CT &v2)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	if (v1[*si1] == v2[*si1])
	    res.anyeq = true;
    	if (v1[*si1] != v2[*si1])
	    res.anyneq = true;
    	if (v1[*si1] < v2[*si1])
	    res.anyl = true;
    	if (v1[*si1] <= v2[*si1])
	    res.anyle = true;
    	if (v1[*si1] > v2[*si1])
	    res.anyg = true;
    	if (v1[*si1] >= v2[*si1])
	    res.anyge = true;
	if (v1[*si1] != v2[*si1])
	    res.alleq = false;
	if (v1[*si1] == v2[*si1])
	    res.allneq = false;
	if (v1[*si1] >= v2[*si1])
	    res.alll = false;
	if (v1[*si1] > v2[*si1])
	    res.allle = false;
	if (v1[*si1] <= v2[*si1])
	    res.allg = false;
	if (v1[*si1] < v2[*si1])
	    res.allge = false;
    }
}

// ***************************************************************************** 

struct CompStruct {
    BoolM eq;
    BoolM neq;
    BoolM lt;
    BoolM ltoeq;
    BoolM gt;
    BoolM gtoeq;

    void Init()
    {
	eq = neq = lt = ltoeq = gt = gtoeq = false;
    }
};

template <class RT, class CT>
void TestMSVals(CompStruct &res, const RT &v1, const CT &val)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	res.eq[*si1] = (v1[*si1] == val);
    	res.neq[*si1] = (v1[*si1] != val);
    	res.lt[*si1] = (v1[*si1] < val);
    	res.ltoeq[*si1] = (v1[*si1] <= val);
    	res.gt[*si1] = (v1[*si1] > val);
    	res.gtoeq[*si1] = (v1[*si1] >= val);
    }
}

template <class RT, class CT>
void TestMMVals(CompStruct &res, const RT &v1, const CT &v2)
{
    res.Init();
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	res.eq[*si1] = (v1[*si1] == v2[*si1]);
    	res.neq[*si1] = (v1[*si1] != v2[*si1]);
    	res.lt[*si1] = (v1[*si1] < v2[*si1]);
    	res.ltoeq[*si1] = (v1[*si1] <= v2[*si1]);
    	res.gt[*si1] = (v1[*si1] > v2[*si1]);
    	res.gtoeq[*si1] = (v1[*si1] >= v2[*si1]);
    }
}

TEST(EnumMLTests)
{
    RegEnumML v1(10);					// initialization constructor
    CHECK_EQUAL(10, v1.GetSize());
    RegEnumML v2(10, (RegEnum)23);					// initialization constructor
    CHECK_EQUAL(10, v2.GetSize());
    CHECK_EQUAL( "RegEnum", v1.GetEnumName() );
    CHECK_EQUAL( "RegEnum", v1[SITE_1].GetEnumName() );

    int ii = 0;
    SiteIter si1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK_EQUAL((RegEnum)23, v2[*si1][ii]);			// operator site index
    for (ii = 0; ii < 10; ii++)
	CHECK_EQUAL((RegEnum)23, v2[ii]);				// operator index for read
    RegEnumSL comp1(10, (RegEnum)23);
    CHECK_EQUAL((RegEnum)23, v2);					// operator == int
    CHECK((v2 == (RegEnum)22) == false);				// operator == int
    CHECK_EQUAL(comp1, v2);					// operator == RegEnumSL
    CHECK(v2 < (RegEnum)24);					// operator < int
    CHECK((v2 < comp1) == false);			// operator < RegEnumSL
    CHECK((v2 < (RegEnum)22) == false);				// operator < int
    CHECK(v2 <= (RegEnum)24);					// operator <= int
    CHECK(v2 <= (RegEnum)23);					// operator <= int
    CHECK(v2 <= comp1);					// operator <= RegEnumSL
    CHECK((v2 <= (RegEnum)22) == false);				// operator <= int
    CHECK(v2 > (RegEnum)22);					// operator > int
    CHECK((v2 > (RegEnum)24) == false);				// operator > int
    CHECK((v2 > comp1) == false);			// operator > RegEnumSL
    CHECK(v2 >= (RegEnum)22);					// operator >= int
    CHECK(v2 >= (RegEnum)23);					// operator >= int
    CHECK(v2 >= comp1);					// operator >= RegEnumSL
    CHECK((v2 >= (RegEnum)24) == false);				// operator >= int
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    v1[*si1][ii] = (RegEnum)ii;				// operator index write
    CHECK_EQUAL(v1[SITE_1], v1);				// operator == RegEnumSL
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (ii = 0; ii < 10; ii++)
	    CHECK_EQUAL((RegEnum)ii, v1[*si1][ii]);
    RegEnumML v3 = v1;					// copy constructor
    CHECK_EQUAL(v3, v1);					// operator == RegEnumML
    CHECK(v1 >= v3);					// operator >= RegEnumML
    CHECK(v3 <= v1);					// operator <= RegEnumML
    for (ii = 0; ii < 10; ii++)
	CHECK_EQUAL((RegEnum)ii, v3[ii]);
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = (RegEnum)20;
    for (ii = 0; ii < 10; ii++)
	CHECK_EQUAL((RegEnum)ii, v3[ii]);				// test smart copy
    CHECK((v1 == v3) == false);				// operator == RegEnumML
    CHECK(v1 != v3);					// operator != RegEnumML
    CHECK(v3 < v1);					// operator < RegEnumML
    CHECK(v3 <= v1);					// operator <= RegEnumML
    CHECK(v1 > v3);					// operator > RegEnumML
    CHECK(v1 >= v3);					// operator >= RegEnumML
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	v1[*si1][2] = (RegEnum)2;
    CHECK_EQUAL(v3, v1);					// operator == RegEnumML

    v2 = (RegEnum)44;						// operator = int
    CHECK_EQUAL(1, v2.GetSize());
    v2 += (RegEnum)45;						// operator += int
    CHECK_EQUAL(2, v2.GetSize());
    CHECK_EQUAL((RegEnum)44, v2[0]);
    CHECK_EQUAL((RegEnum)45, v2[1]);
    CHECK_EQUAL(false, v2.Empty());				// Empty method
    v2.PushFront((RegEnum)43);					// PushFront method
    CHECK_EQUAL(3, v2.GetSize());
    CHECK_EQUAL((RegEnum)43, v2[0]);
    CHECK_EQUAL((RegEnum)44, v2[1]);
    CHECK_EQUAL((RegEnum)45, v2[2]);
    CHECK_EQUAL((RegEnum)45, v2.PopBack());				// PopBack method
    CHECK_EQUAL((RegEnum)2, v2.GetSize());
    CHECK_EQUAL((RegEnum)43, v2.PopFront());				// PopFront method
    CHECK_EQUAL((RegEnum)1, v2.GetSize());
    CHECK_EQUAL((RegEnum)44, v2.Front());				// Front method
    CHECK_EQUAL((RegEnum)44, v2.Back());				// Back method
    v2 -= (RegEnum)44;						// operator -= int
    CHECK_EQUAL(true, v2.Empty());				// Empty method
    v2 += v1;						// operator += RegEnumML
    CHECK_EQUAL(v2, v1);
    v2 -= v1;						// operator -= RegEnumML
    CHECK_EQUAL(true, v2.Empty());				// Empty method
    v2 = (RegEnum)22;
    v2.PushBack((RegEnum)23);					// PushBack int method
    CHECK_EQUAL(2, v2.GetSize());
    CHECK_EQUAL((RegEnum)22, v2[0]);
    CHECK_EQUAL((RegEnum)23, v2[1]);
    v2.PushBack(v1);					// PushBack int method
    CHECK_EQUAL(12, v2.GetSize());
    v3 = v1[5];
    v3 += v1[6];
    v2 -= v3;
    CHECK_EQUAL(10, v2.GetSize()); 
    RegEnumSLIter it1;
    IntM vsize = v3.GetSize();
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1) {
    	int cnt = 0;
    	for (it1 = v3[*si1].Begin(); !it1.End(); ++it1)		// Begin and End methods, iterator operator ++
	    CHECK_EQUAL(v3[*si1][cnt++], *it1);
    	CHECK_EQUAL(vsize[*si1], cnt);
    }
    //int cnt = 0;
    v3.Erase();
    CHECK_EQUAL(0, v3.GetSize());
    CHECK_EQUAL(true, v3.Empty());
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (it1 = v3[*si1].Begin(); !it1.End(); ++it1)
	    CHECK(false);

    for (ii = 0; ii < 10; ii++)
	v3 += (RegEnum)ii;
    //cnt = 0;

    CHECK_EQUAL(3, v3.Find((RegEnum)3));
    CHECK_EQUAL(8, v3.Find((RegEnum)8));
    CHECK_EQUAL(2, v3.RFind((RegEnum)2));
    CHECK_EQUAL(7, v3.RFind((RegEnum)7));
    CHECK_EQUAL(1, v3.Count((RegEnum)8));
    v3 += (RegEnum)3;
    v3 += (RegEnum)5;
    v3 += (RegEnum)8;
    CHECK_EQUAL(10, v3.Find((RegEnum)3, 4));
    CHECK_EQUAL(12, v3.RFind((RegEnum)8));
    CHECK_EQUAL(8, v3.RFind((RegEnum)8, 11));
    CHECK_EQUAL(2, v3.Count((RegEnum)3));

    v1.Erase();
    v2.Erase();
    v3.Erase();
    RegEnumML v4;
    for (ii = 0; ii < 10; ii++) {
	v1 += (RegEnum)(9 - ii);
	v2 += (RegEnum)(9 - ii);
	v3 += (RegEnum)(9 - ii);
	v4 += (RegEnum)(9 - ii);
    }
    for (ii = 0; ii < 10; ii++) {
	v1 += (RegEnum)(ii + 5);
	v2 += (RegEnum)(ii + 5);
	v3 += (RegEnum)(ii + 5);
	v4 += (RegEnum)(ii + 5);
    }
    v1.AscendingSort(false);
    CHECK_EQUAL(20, v1.GetSize());
    int ssize = v1.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v1[ii] >= v1[ii - 1]);
    v2.AscendingSort(true);
    CHECK_EQUAL(15, v2.GetSize());
    ssize = v2.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v2[ii] > v2[ii - 1]);
    v3.DescendingSort(false);
    CHECK_EQUAL(20, v3.GetSize());
    ssize = v3.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v3[ii] <= v3[ii - 1]);
    v4.DescendingSort(true);
    CHECK_EQUAL(15, v4.GetSize());
    ssize = v4.GetSize()[SITE_1];
    for (ii = 1; ii < ssize; ii++)
	CHECK(v4[ii] < v4[ii - 1]);

    v1.Erase();
    v2.Erase();
    v3.Erase();
    v4.Erase();
    comp1.Erase();
    for (ii = 0; ii < 10; ii++)
	comp1 += (RegEnum)ii;
    v1 = comp1;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
	CHECK_EQUAL(comp1, v1[*si1]);
    v2 = v1;

    AnyAllStruct res;
    CompStruct res2;
    TestMMVals(res, v2, v1);
    TestMMVals(res2, v2, v1);
    CHECK((v2 == v1) == res.alleq);
    CHECK_EQUAL(res.anyeq, (v2.AnyEqual(v1)));
    CHECK((v2 != v1) == res.anyneq);
    CHECK_EQUAL(res.allneq, (v2.AllNotEqual(v1)));
    CHECK((v2 < v1) == res.alll);
    CHECK_EQUAL(res.anyl, (v2.AnyLess(v1)));
    CHECK((v2 <= v1) == res.allle);
    CHECK_EQUAL(res.anyle, (v2.AnyLessOrEqual(v1)));
    CHECK((v2 > v1) == res.allg);
    CHECK_EQUAL(res.anyg, (v2.AnyGreater(v1)));
    CHECK((v2 >= v1) == res.allge);
    CHECK_EQUAL(res.anyge, (v2.AnyGreaterOrEqual(v1)));
    v2[SITE_2] += (RegEnum)11;
    CHECK_EQUAL(10, v1.GetSize());
    CHECK((v1 == v2) == false);
    CHECK((v2.GetSize() == 10) == false);
    TestMMVals(res, v2, v1);
    TestMMVals(res2, v2, v1);
    CHECK((v2 == v1) == res.alleq);
    CHECK_EQUAL(res.anyeq, (v2.AnyEqual(v1)));
    CHECK((v2 != v1) == res.anyneq);
    CHECK_EQUAL(res.allneq, (v2.AllNotEqual(v1)));
    CHECK((v2 < v1) == res.alll);
    CHECK_EQUAL(res.anyl, (v2.AnyLess(v1)));
    CHECK((v2 <= v1) == res.allle);
    CHECK_EQUAL(res.anyle, (v2.AnyLessOrEqual(v1)));
    CHECK((v2 > v1) == res.allg);
    CHECK_EQUAL(res.anyg, (v2.AnyGreater(v1)));
    CHECK((v2 >= v1) == res.allge);
    CHECK_EQUAL(res.anyge, (v2.AnyGreaterOrEqual(v1)));

    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK_EQUAL(res.anyeq, (v2.AnyEqual(comp1)));
    CHECK((v2 != comp1) == res.anyneq);
    CHECK_EQUAL(res.allneq, (v2.AllNotEqual(comp1)));
    CHECK((v2 < comp1) == res.alll);
    CHECK_EQUAL(res.anyl, (v2.AnyLess(comp1)));
    CHECK((v2 <= comp1) == res.allle);
    CHECK_EQUAL(res.anyle, (v2.AnyLessOrEqual(comp1)));
    CHECK((v2 > comp1) == res.allg);
    CHECK_EQUAL(res.anyg, (v2.AnyGreater(comp1)));
    CHECK((v2 >= comp1) == res.allge);
    CHECK_EQUAL(res.anyge, (v2.AnyGreaterOrEqual(comp1)));
    CHECK_EQUAL(res2.eq, v2.Equal(comp1));
    CHECK_EQUAL(res2.neq, v2.NotEqual(comp1));
    CHECK_EQUAL(res2.lt, v2.Less(comp1));
    CHECK_EQUAL(res2.ltoeq, v2.LessOrEqual(comp1));
    CHECK_EQUAL(res2.gt, v2.Greater(comp1));
    CHECK_EQUAL(res2.gtoeq, v2.GreaterOrEqual(comp1));
    comp1 += (RegEnum)11;
    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK_EQUAL(res.anyeq, (v2.AnyEqual(comp1)));
    CHECK((v2 != comp1) == res.anyneq);
    CHECK_EQUAL(res.allneq, (v2.AllNotEqual(comp1)));
    CHECK((v2 < comp1) == res.alll);
    CHECK_EQUAL(res.anyl, (v2.AnyLess(comp1)));
    CHECK((v2 <= comp1) == res.allle);
    CHECK_EQUAL(res.anyle, (v2.AnyLessOrEqual(comp1)));
    CHECK((v2 > comp1) == res.allg);
    CHECK_EQUAL(res.anyg, (v2.AnyGreater(comp1)));
    CHECK((v2 >= comp1) == res.allge);
    CHECK_EQUAL(res.anyge, (v2.AnyGreaterOrEqual(comp1)));
    CHECK_EQUAL(res2.eq, v2.Equal(comp1));
    CHECK_EQUAL(res2.neq, v2.NotEqual(comp1));
    CHECK_EQUAL(res2.lt, v2.Less(comp1));
    CHECK_EQUAL(res2.ltoeq, v2.LessOrEqual(comp1));
    CHECK_EQUAL(res2.gt, v2.Greater(comp1));
    CHECK_EQUAL(res2.gtoeq, v2.GreaterOrEqual(comp1));
    comp1 -= (RegEnum)8;
    TestMSVals(res, v2, comp1);
    TestMSVals(res2, v2, comp1);
    CHECK((v2 == comp1) == res.alleq);
    CHECK_EQUAL(res.anyeq, (v2.AnyEqual(comp1)));
    CHECK((v2 != comp1) == res.anyneq);
    CHECK_EQUAL(res.allneq, (v2.AllNotEqual(comp1)));
    CHECK((v2 < comp1) == res.alll);
    CHECK_EQUAL(res.anyl, (v2.AnyLess(comp1)));
    CHECK((v2 <= comp1) == res.allle);
    CHECK_EQUAL(res.anyle, (v2.AnyLessOrEqual(comp1)));
    CHECK((v2 > comp1) == res.allg);
    CHECK_EQUAL(res.anyg, (v2.AnyGreater(comp1)));
    CHECK((v2 >= comp1) == res.allge);
    CHECK_EQUAL(res.anyge, (v2.AnyGreaterOrEqual(comp1)));
    CHECK_EQUAL(res2.eq, v2.Equal(comp1));
    CHECK_EQUAL(res2.neq, v2.NotEqual(comp1));
    CHECK_EQUAL(res2.lt, v2.Less(comp1));
    CHECK_EQUAL(res2.ltoeq, v2.LessOrEqual(comp1));
    CHECK_EQUAL(res2.gt, v2.Greater(comp1));
    CHECK_EQUAL(res2.gtoeq, v2.GreaterOrEqual(comp1));

    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK_EQUAL(false, v1.Valid());
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    RegEnumML vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(v1, vv);
}

// ***************************************************************************** 

static IntM ValPerSite(int val = 0)
{
    IntM temp(val);
    int nv = val;
    for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
	temp[*si] = nv++;
    return temp;
}

TEST(EnumMTests)
{
    RegEnumS s1( RE_OFF );
    RegEnumS s2( RE_LOW );
    RegEnumS s3( RE_MEDIUM );
    RegEnumS s4( RE_REGULAR );
    RegEnumS s5( RE_HIGH );
    RegEnumS s6( RE_KABOOM );
    RegEnumM v1;
    SiteIter si1;
    BFEnum b1s1, b1s2, b1s3, b1s4, b2s1, b2s2, b2s3, b2s4, b3s1, b3s2, b3s3, b3s4;

    // Check all sites got initialized correctly to default values
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL( RE_OFF, v1[*si1] );

    // Initialize to a new value and check all sites
    v1 = RE_HIGH;
    for (si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_EQUAL( RE_HIGH, v1[*si1] );


    // Check using an structured variable enum
    CHECK_EQUAL( s5, v1 );

    // Check all the equivalence ops (==, !=, >, >=, <, <=)
    TestMSTestOps( v1, RE_OFF );
    TestMSTestOps( v1, RE_LOW );
    TestMSTestOps( v1, RE_MEDIUM );
    TestMSTestOps( v1, RE_REGULAR );
    TestMSTestOps( v1, RE_HIGH );
    TestMSTestOps( v1, RE_KABOOM );
    TestMSTestOps( v1, s1 );
    TestMSTestOps( v1, s2 );
    TestMSTestOps( v1, s3 );
    TestMSTestOps( v1, s4 );
    TestMSTestOps( v1, s5 );
    TestMSTestOps( v1, s6 );

    // Check site operators and that they don't contaminate copied vars
    RegEnumM v2( v1 );
    v2[SITE_2] = RE_MEDIUM;
    CHECK_EQUAL( RE_MEDIUM, v2[SITE_2] );
    CHECK_EQUAL( RE_HIGH, v1[SITE_2] );
    CHECK_EQUAL(false, v1.AllNotEqual(v2));
    CHECK( v1 != v2 );
    v2 = RE_KABOOM;
    CHECK( v1.AllNotEqual(v2) );

    // Check all the equivalence ops (==, !=, >, >=, <, <=) against a more complex case
    TestMSTestOps( v2, RE_OFF );
    TestMSTestOps( v2, RE_LOW );
    TestMSTestOps( v2, RE_MEDIUM );
    TestMSTestOps( v2, RE_REGULAR );
    TestMSTestOps( v2, RE_HIGH );
    TestMSTestOps( v2, RE_KABOOM );
    TestMSTestOps( v2, s1 );
    TestMSTestOps( v2, s2 );
    TestMSTestOps( v2, s3 );
    TestMSTestOps( v2, s4 );
    TestMSTestOps( v2, s5 );
    TestMSTestOps( v2, s6 );

    IntM iv1 = ValPerSite(0);
    RegEnumM v3(iv1);
    CHECK_EQUAL(RE_OFF, v3[SITE_1]);
    CHECK_EQUAL(RE_LOW, v3[SITE_2]);
    CHECK(v3[SITE_3] == RE_MEDIUM);
    CHECK(v3[SITE_4] == RE_REGULAR);

    // Initialize and make sure copy works
    BFEnumM b1( BF_FLAG2 );
    BFEnumM b2;
    BFEnumM b3( BF_FLAG1 );
    b2 = b1;
    CHECK_EQUAL( b1, b2 );

    // Check the in place shifting operators
    b2 >>= 1;
    CHECK_EQUAL( b3, b2 );
    b3 <<= 1;
    CHECK_EQUAL( b1, b3 );

    // Check the temporary shifting operators
    CHECK( ( b1 == b2 ) == false );
    CHECK( (b1 >> 1) == b2 );
    CHECK( ( b1 == b2 ) == false );
    CHECK_EQUAL(( b2 << 1 ), b1);
    CHECK( ( b1 == b2 ) == false );

    // Setup some multisite variables
    b1[SITE_1] = b1s1 = BFEnum( BF_FLAG3 );
    b1[SITE_2] = b1s2 = BFEnum( BF_FLAG2 | BF_FLAG7 );
    b1[SITE_3] = b1s3 = BFEnum( BF_FLAG5 | BF_FLAG8 );
    b1[SITE_4] = b1s4 = BFEnum( BF_FLAG1 | BF_FLAG2 | BF_FLAG3 | BF_FLAG4 | BF_FLAG6 | BF_FLAG7 );

    b2[SITE_1] = b2s1 = BFEnum( BF_FLAG6 );
    b2[SITE_2] = b2s2 = BFEnum( BF_FLAG3 | BF_FLAG5 );
    b2[SITE_3] = b2s3 = BFEnum( BF_FLAG4 | BF_FLAG7 );
    b2[SITE_4] = b2s4 = BFEnum( BF_FLAG1 | BF_FLAG2 | BF_FLAG3 | BF_FLAG4 | BF_FLAG5 | BF_FLAG6 | BF_FLAG7 | BF_FLAG8 );

    b3[SITE_1] = b3s1 = BFEnum( BF_FLAG1 | BF_FLAG3 | BF_FLAG7 );
    b3[SITE_2] = b3s2 = BFEnum( BF_FLAG2 | BF_FLAG3 | BF_FLAG5 );
    b3[SITE_3] = b3s3 = BFEnum( BF_FLAG4 | BF_FLAG6 | BF_FLAG7 );
    b3[SITE_4] = b3s4 = BFEnum( BF_FLAG1 | BF_FLAG5 | BF_FLAG8 );

    // Make sure we can get the sites back out
    CHECK_EQUAL( b3[SITE_1], BFEnum( BF_FLAG1 | BF_FLAG3 | BF_FLAG7 ) );
    CHECK_EQUAL( b3[SITE_2], BFEnum( BF_FLAG2 | BF_FLAG3 | BF_FLAG5 ) );
    CHECK_EQUAL( b3[SITE_3], BFEnum( BF_FLAG4 | BF_FLAG6 | BF_FLAG7 ) );
    CHECK_EQUAL( b3[SITE_4], BFEnum( BF_FLAG1 | BF_FLAG5 | BF_FLAG8 ) );

    // Test the logical operators
    TestMSModOpsS( b3, BF_FLAG1 );
    TestMSModOpsS( b3, BF_FLAG2 );
    TestMSModOpsS( b3, BF_FLAG3 );
    TestMSModOpsS( b3, BF_FLAG4 );
    TestMSModOpsS( b3, BF_FLAG5 );
    TestMSModOpsS( b3, BF_FLAG6 );
    TestMSModOpsS( b3, BF_FLAG7 );
    TestMSModOpsS( b3, BF_FLAG8 );
    TestMSModOpsS( b3, BFEnum( BF_FLAG2 | BF_FLAG3 | BF_FLAG5 ) );
    TestMSModOpsS( b3, BFEnum( BF_FLAG5 | BF_FLAG6 | BF_FLAG7 ) );

    // Check the logical operators against an EnumS
    BFEnumS sb1( BF_FLAG1 );
    BFEnumS sb2( BFEnum( BF_FLAG1 | BF_FLAG7 | BF_FLAG8 ) );
    BFEnumS sb3( BFEnum( BF_FLAG2 | BF_FLAG3 | BF_FLAG4 ) );
    TestMSModOpsS( b1, sb1 );
    TestMSModOpsS( b1, sb2 );
    TestMSModOpsS( b1, sb3 );
    TestMSModOpsS( b2, sb1 );
    TestMSModOpsS( b2, sb2 );
    TestMSModOpsS( b2, sb3 );
    TestMSModOpsS( b3, sb1 );
    TestMSModOpsS( b3, sb2 );
    TestMSModOpsS( b3, sb3 );

    // Test the multisite logical operators
    TestMSModOpsM( b3, b2 );
    TestMSModOpsM( b3, b1 );

    // Double check that no logical operators cross contaminated
    CHECK_EQUAL( b1s1, b1[SITE_1] );
    CHECK_EQUAL( b1s2, b1[SITE_2] );
    CHECK_EQUAL( b1s3, b1[SITE_3] );
    CHECK_EQUAL( b1s4, b1[SITE_4] );
    CHECK_EQUAL( b2s1, b2[SITE_1] );
    CHECK_EQUAL( b2s2, b2[SITE_2] );
    CHECK_EQUAL( b2s3, b2[SITE_3] );
    CHECK_EQUAL( b2s4, b2[SITE_4] );
    CHECK_EQUAL( b3s1, b3[SITE_1] );
    CHECK_EQUAL( b3s2, b3[SITE_2] );
    CHECK_EQUAL( b3s3, b3[SITE_3] );
    CHECK_EQUAL( b3s4, b3[SITE_4] );

    // Note: We need to check that the const site [] works right (doesn't make a copy)

    // Check the types
    CHECK_EQUAL( "BFEnum", b1.GetEnumName() );
    CHECK_EQUAL( "BFEnum", b1[SITE_1].GetEnumName() );
    BasicEnumM be1(b1);
    CHECK_EQUAL( "BFEnum", be1.GetEnumName() );
    CHECK_EQUAL( "BFEnum", be1[SITE_1].GetEnumName() );
    be1 = v1;
    CHECK_EQUAL( "RegEnum", be1.GetEnumName() );
    CHECK_EQUAL( "RegEnum", be1[SITE_1].GetEnumName() );

    // Make sure that we can't set the enum type on a site of a multisite
    // Note: We can't test this for now because no exceptions have real types we can catch
    //be1[SITE_1].SetEnumType( &typeid(BFEnum) );

    // Check the special variables
    v1 = UTL_VOID;
    CHECK(v1 == UTL_VOID);
    CHECK((v1 != UTL_VOID) == false);
    CHECK(v2 != UTL_VOID);
    CHECK_EQUAL(false, v1.Valid());
    CHECK((v1 == v2) == false);
    CHECK((v1 != v2) == true);
    CHECK((v1 != v2) != (v1 == v2));
    CHECK((v1 < v2) == false);
    CHECK((v1 <= v2) == false);
    CHECK((v1 > v2) == false);
    CHECK((v1 >= v2) == false);
    RegEnumM vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(v1, vv);
}

TEST(EnumSTests)
{
    RegEnumS v1;
    int i1 = (int) RE_MEDIUM;
    int i2 = (int) RE_LOW;
    int i3 = (int) RE_HIGH;

    CHECK_EQUAL( 0, int(v1) );				// default integer value, operator int
    CHECK_EQUAL( RE_OFF, v1 );                          // default integer value, operator int  
    v1 = RE_MEDIUM;
    CHECK_EQUAL( RE_MEDIUM, v1 );                       // operator ==, operator int
    CHECK_EQUAL( i1, int(v1) );                         // operator == enum
    CHECK(v1 == RE_MEDIUM);				// operator == enum
    CHECK(v1 != RE_LOW);				// operator != enum
                                                        // 
    CHECK((int)v1 < i3);				// operator less than int
    CHECK(v1 < RE_KABOOM);				// operator less than enum
    CHECK(v1 > RE_OFF);				        // operator greater than enum                                                        // 
    CHECK(v1 >= RE_OFF);				// operator >= than enum                                                        // 
    CHECK((int)v1 >= i2);				// operator >= than int                                                        // 
    CHECK(v1 >= RE_MEDIUM);				// operator >= than enum                                                        // 
    CHECK((int)v1 >= i1);				// operator >= than int                                                        // 
    CHECK(v1 <= RE_KABOOM);				// operator <= than enum                                                        // 
    CHECK((int)v1 <= i3);				// operator <= than int                                                        // 
    CHECK(v1 <= RE_MEDIUM);				// operator <= than enum                                                        // 
    CHECK((int)v1 <= i1);				// operator <= than int

    // Check that all modify in place operations work right and don't contaminate
    // original values
    BFEnumS b1;
    BFEnumS b2( BF_FLAG1 | BF_FLAG3 );
    BFEnumS b3;
    CHECK_EQUAL( 5, int(b2) );                          // Make sure we have the initialized val
    b1 = b2;                                            // Copy to another variable
    CHECK_EQUAL( 5, int(b1) );                          // Make sure it copied
    CHECK_EQUAL( b2, b1 );                              // Make sure we're both equal
    b1 <<= 1;                                           // Modify one via shift left
    CHECK( (int) b1 != 5 );                             // Make sure we changed value
    CHECK( b1 != b2 );                                  // Make sure the original didn't get modified likewise
    CHECK_EQUAL( 10, int(b1) );                         // Make sure we shifted properly
    CHECK_EQUAL( 5, int(b2) );                               // Make sure the original is the proper value
    b3 = b1;                                            // Copy the the value
    b3 >>= 1;                                           // Modify one via shift right
    CHECK_EQUAL( 5, int(b3) );                               // Check against the proper value
    CHECK_EQUAL( b2, b3 );                              // Check against the original
    CHECK_EQUAL( 10, int(b1) );                              // Check the value we copied from didn't change
    b3 = b1;                                            // Copy the the value
    b3 |= BF_FLAG3;                                     // Modify by oring with enum
    CHECK_EQUAL( 14, int(b3) );                              // Check against the proper value
    CHECK_EQUAL( 10, int(b1) );                              // Check the value we copied from didn't change
    b3 = b1;                                            // Copy the the value                          
    b3 |= BFEnumS(BF_FLAG3);                            // Modify by oring with EnumS                   
    CHECK_EQUAL( 14, int(b3) );                              // Check against the proper value              
    CHECK_EQUAL( 10, int(b1) );                              // Check the value we copied from didn't change
    b3 = b1;                                            // Copy the the value                          
    b3 &= BFEnum( BF_FLAG2 | BF_FLAG3 );                // Modify by anding with enum                   
    CHECK_EQUAL( 2, int(b3) );                               // Check against the proper value              
    CHECK_EQUAL( 10, int(b1) );                              // Check the value we copied from didn't change
    b3 = b1;                                            // Copy the the value                          
    b3 &= BFEnumS(BF_FLAG2 | BF_FLAG3);                 // Modify by anding with EnumS                  
    CHECK_EQUAL( 2, int(b3) );                               // Check against the proper value              
    CHECK_EQUAL( 10, int(b1) );                              // Check the value we copied from didn't change
    b3 = b1;                                            // Copy the the value                          
    b3 ^= BFEnum( BF_FLAG2 | BF_FLAG3 );                // Modify by xoring with enum                   
    CHECK_EQUAL( 12, int(b3) );                              // Check against the proper value              
    CHECK_EQUAL( 10, int(b1) );                              // Check the value we copied from didn't change
    b3 = b1;                                            // Copy the the value                          
    b3 ^= BFEnumS(BF_FLAG2 | BF_FLAG3);                 // Modify by xoring with EnumS                  
    CHECK_EQUAL( 12, int(b3) );                              // Check against the proper value              
    CHECK_EQUAL( 10, int(b1) );                              // Check the value we copied from didn't change

    // Check and operators
    CHECK_EQUAL( BF_FLAG2, b1 & BF_FLAG2 );
    CHECK_EQUAL( 0, int(b1 & BF_FLAG3) );
    CHECK_EQUAL( BF_FLAG3, b2 & BF_FLAG3 );
    CHECK_EQUAL( 0, int(b2 & b1) );
    CHECK_EQUAL( 4, int(b2 & BF_FLAG3) );

    // Check or operators
    CHECK_EQUAL( 15, int(b2 | b1) );
    CHECK_EQUAL( 0x85, int(b2 | BF_FLAG8) );

    // Check xor operators
    CHECK_EQUAL( BF_FLAG1, b2 ^ BF_FLAG3 );
    CHECK_EQUAL( 7, int(b2 ^ BF_FLAG2) );
    CHECK_EQUAL( 15, int(b2 ^ b1) );

    // Check shift operators
    CHECK_EQUAL( 20, int(b2 << 2) );
    CHECK_EQUAL( 1, int(b2 >> 2) );

    // Check complex case of all of the above
    CHECK_EQUAL( 26, int( ( b2 << 2 ) ^ b2 & BFEnum( BF_FLAG3 | BF_FLAG4 | BF_FLAG4 ) | b1 ) );

    // Make sure our values are still good
    CHECK_EQUAL( 10, int(b1) );
    CHECK_EQUAL( 5, int(b2) );

    // Make sure types get preserved
    CHECK_EQUAL(0, strcmp( (const char*) b1.GetEnumName(), "BFEnum" ));
    CHECK_EQUAL(0, strcmp( (const char*) v1.GetEnumName(), "RegEnum" ));
    CHECK_EQUAL((b1 & BF_FLAG4).GetEnumName(), b1.GetEnumName());

    CHECK_EQUAL(v1.GetEnumName(), "RegEnum" );
    BasicEnumS be1(v1);
    CHECK_EQUAL(v1.GetEnumName(), "RegEnum" );
    CHECK_EQUAL(be1.GetEnumName(), "RegEnum" );

    be1 = b1;
    CHECK_EQUAL(v1.GetEnumName(), "RegEnum" );
    CHECK_EQUAL(be1.GetEnumName(), "BFEnum" );

    // Check the void/default functionality
    b1 = UTL_VOID;
    CHECK(b1 == UTL_VOID);
    CHECK((b1 != UTL_VOID) == false);
    CHECK(b2 != UTL_VOID);
    CHECK_EQUAL(false, b1.Valid());
    CHECK((b1 == b2) == false);
    CHECK((b1 != b2) == true);
    CHECK((b1 != b2) != (b1 == b2));
    CHECK((b1 < b2) == false);
    CHECK((b1 <= b2) == false);
    CHECK((b1 > b2) == false);
    CHECK((b1 >= b2) == false);

    BFEnumS vv = UTL_VOID;
    CHECK(vv == UTL_VOID);
    CHECK_EQUAL(b1, vv);

//    BasicVar bv1 = *(static_cast<BasicVar*>(b3));
//    BFEnumS b4 = bv1;
//    CHECK_EQUAL(bv1, b3);
}

// ***************************************************************************** 

TEST(EnumScalarTest)
{
    RunTime.SetActiveSites(LoadedSites);

    RegEnumS s1(RE_HIGH);
    RegEnumM m1(RE_LOW);
    RegEnumS1D s1d1(10,RE_MEDIUM);
    RegEnumM1D m1d1(10,RE_HIGH);
    RegEnumS2D s2d1(10,10,RE_MEDIUM);
    RegEnumM2D m2d1(10,10,RE_HIGH);

    CHECK_EQUAL(SV_SCALAR_S, s1.GetDataConfig());
    CHECK_EQUAL(RE_HIGH, s1.GetScalarValue());

    CHECK_EQUAL(SV_SCALAR_S, m1.GetDataConfig());
    CHECK_EQUAL(RE_LOW, m1.GetScalarValue());

    CHECK_EQUAL(SV_SCALAR_S, s1d1.GetDataConfig());
    CHECK_EQUAL(RE_MEDIUM, s1d1.GetScalarValue());

    CHECK_EQUAL(SV_SCALAR_S, m1d1.GetDataConfig());
    CHECK_EQUAL(RE_HIGH, m1d1.GetScalarValue());


    s1 = RE_LOW;

    CHECK_EQUAL(SV_SCALAR_S, s1.GetDataConfig());
    CHECK_EQUAL(RE_LOW, s1.GetScalarValue());

    m1[SITE_1] = RE_MEDIUM;
    CHECK_EQUAL(SV_SCALAR_M, m1.GetDataConfig());

    m1 = RE_MEDIUM;

    CHECK_EQUAL(SV_SCALAR_S, m1.GetDataConfig());
    CHECK_EQUAL(RE_MEDIUM, m1.GetScalarValue());

    s1d1[0] = RE_LOW;
    CHECK_EQUAL(SV_ARRAY_S1D, s1d1.GetDataConfig());

    s1d1 = RE_HIGH;

    CHECK_EQUAL(SV_SCALAR_S, s1d1.GetDataConfig());
    CHECK_EQUAL(RE_HIGH, s1d1.GetScalarValue());

    m1d1[SITE_1][0] = RE_LOW;
    CHECK_EQUAL(SV_ARRAY_M1D, m1d1.GetDataConfig());

    m1d1 = RE_MEDIUM;

    CHECK_EQUAL(SV_SCALAR_S, m1d1.GetDataConfig());
    CHECK_EQUAL(RE_MEDIUM, m1d1.GetScalarValue());



    s2d1[0][0] = RE_LOW;
    CHECK_EQUAL(SV_ARRAY_S2D, s2d1.GetDataConfig());

    s2d1 = RE_HIGH;

    CHECK_EQUAL(SV_SCALAR_S, s2d1.GetDataConfig());
    CHECK_EQUAL(RE_HIGH, s2d1.GetScalarValue());

    m2d1[SITE_1][0][0] = RE_LOW;
    CHECK_EQUAL(SV_ARRAY_M2D, m2d1.GetDataConfig());

    m2d1 = RE_MEDIUM;

    CHECK_EQUAL(SV_SCALAR_S, m2d1.GetDataConfig());
    CHECK_EQUAL(RE_MEDIUM, m2d1.GetScalarValue());
}

TEST(Missing_SPR190225)
{
    {
        // const EnumSL operator + (EN) const;                 // add number to end of copied list
        auto e1 = EnumSL<RegEnum>(1, RegEnum::RE_HIGH) + RegEnum::RE_KABOOM;
        CHECK(e1.GetSize() == 2);
        CHECK(e1.GetDataConfig() != SV_SCALAR_S);
        CHECK(e1[0] == RegEnum::RE_HIGH);
        CHECK(e1[1] == RegEnum::RE_KABOOM);

        // const EnumSL operator + (const EnumSL &) const;     // add specified list to end copied of list
        auto e2 = EnumSL<RegEnum>(1, RegEnum::RE_OFF) + e1;
        CHECK(e2.GetSize() == 3);
        CHECK(e2.GetDataConfig() != SV_SCALAR_S);
        CHECK(e2[0] == RegEnum::RE_OFF);
        CHECK(e2[1] == RegEnum::RE_HIGH);
        CHECK(e2[2] == RegEnum::RE_KABOOM);

        // const EnumSL operator - (EN) const;                 // remove number from list
        auto e3 = e1 - RegEnum::RE_HIGH;
        CHECK(e3.GetSize() == 1);
        CHECK(e3.GetDataConfig() != SV_SCALAR_S);
        CHECK(e3[0] == RegEnum::RE_KABOOM);

        // const EnumSL operator - (const EnumSL &) const;     // remove specified list from list    
        auto e4 = e2 - e3;
        CHECK(e4.GetSize() == 2);
        CHECK(e3.GetDataConfig() != SV_SCALAR_S);
        CHECK(e4[0] == RegEnum::RE_OFF);
        CHECK(e4[1] == RegEnum::RE_HIGH);

        EnumSL<RegEnum> e5;
        e5 += RegEnum::RE_HIGH;
        e5 += RegEnum::RE_KABOOM;
        CHECK(e5.GetSize() == 2);
        CHECK(e5.GetDataConfig() != SV_SCALAR_S);
        CHECK(e5[0] == RegEnum::RE_HIGH);
        CHECK(e5[1] == RegEnum::RE_KABOOM);

        e5 -= RegEnum::RE_HIGH;;
        CHECK(e5.GetSize() == 1);
        CHECK(e5.GetDataConfig() != SV_SCALAR_S);
        CHECK(e5[0] == RegEnum::RE_KABOOM);

        e5.PushFront(RegEnum::RE_LOW);
        e5.PushBack(RegEnum::RE_HIGH);
        CHECK(e5.GetSize() == 3);
        CHECK(e5.GetDataConfig() != SV_SCALAR_S);
        CHECK(e5[0] == RegEnum::RE_LOW);
        CHECK(e5[1] == RegEnum::RE_KABOOM);
        CHECK(e5[2] == RegEnum::RE_HIGH);
    }

    {
        // const EnumML operator + (EN) const;                 // add number to end of list on each site
        auto e1 = EnumML<RegEnum>(1, RegEnum::RE_HIGH) + RegEnum::RE_KABOOM;
        CHECK(e1.GetSize() == 2);
        CHECK(e1.GetDataConfig() != SV_SCALAR_S);
        CHECK(e1[0] == RegEnum::RE_HIGH);
        CHECK(e1[1] == RegEnum::RE_KABOOM);

        // const EnumML operator + (const EnumM<EN> &) const;  // add number to end of list on each site
        auto e2 = EnumML<RegEnum>(1, RegEnum::RE_HIGH) + EnumM<RegEnum>(RegEnum::RE_KABOOM);
        CHECK(e2.GetSize() == 2);
        CHECK(e2.GetDataConfig() != SV_SCALAR_S);
        CHECK(e2[0] == RegEnum::RE_HIGH);
        CHECK(e2[1] == RegEnum::RE_KABOOM);

        // const EnumML operator + (const EnumSL<EN> &) const; // add specified list to end of list on each site
        auto e3 = EnumML<RegEnum>(1, RegEnum::RE_HIGH) + EnumSL<RegEnum>(1, RegEnum::RE_KABOOM);
        CHECK(e3.GetSize() == 2);
        CHECK(e3.GetDataConfig() != SV_SCALAR_S);
        CHECK(e3[0] == RegEnum::RE_HIGH);
        CHECK(e3[1] == RegEnum::RE_KABOOM);

        // const EnumML operator + (const EnumML &) const;     // add per site lists to end
        auto e4 = e1 + e2;
        CHECK(e4.GetSize() == 4);
        CHECK(e4.GetDataConfig() != SV_SCALAR_S);
        CHECK(e4[0] == RegEnum::RE_HIGH);
        CHECK(e4[1] == RegEnum::RE_KABOOM);
        CHECK(e4[2] == RegEnum::RE_HIGH);
        CHECK(e4[3] == RegEnum::RE_KABOOM);
        
        // const EnumML operator - (EN) const;                 // remove number from list on each site
        auto e5 = e4 - RegEnum::RE_KABOOM;
        CHECK(e5.GetSize() == 2);
        CHECK(e5.GetDataConfig() != SV_SCALAR_S);
        CHECK(e5[0] == RegEnum::RE_HIGH);
        CHECK(e5[1] == RegEnum::RE_HIGH);
        
        // const EnumML operator - (const EnumM<EN> &) const;  // remove number from list on each site
        auto e6 = e4 - EnumM<RegEnum>(RegEnum::RE_KABOOM);
        CHECK(e6.GetSize() == 2);
        CHECK(e6.GetDataConfig() != SV_SCALAR_S);
        CHECK(e6[0] == RegEnum::RE_HIGH);
        CHECK(e6[1] == RegEnum::RE_HIGH);
        
        // const EnumML operator - (const EnumSL<EN> &) const; // remove specified list from list on each site
        auto e7 = e4 - EnumSL<RegEnum>(1, RegEnum::RE_KABOOM);
        CHECK(e7.GetSize() == 2);
        CHECK(e7.GetDataConfig() != SV_SCALAR_S);
        CHECK(e7[0] == RegEnum::RE_HIGH);
        CHECK(e7[1] == RegEnum::RE_HIGH);
        
        // const EnumML operator - (const EnumML &) const;     // remove per site lists from list
        auto e8 = e4 - EnumML<RegEnum>(1, RegEnum::RE_KABOOM);
        CHECK(e8.GetSize() == 2);
        CHECK(e8.GetDataConfig() != SV_SCALAR_S);
        CHECK(e8[0] == RegEnum::RE_HIGH);
        CHECK(e8[1] == RegEnum::RE_HIGH);

        EnumML<RegEnum> e9;
        e9 += RegEnum::RE_HIGH;
        e9 += RegEnum::RE_KABOOM;
        CHECK(e9.GetSize() == 2);
        CHECK(e9.GetDataConfig() != SV_SCALAR_S);
        CHECK(e9[0] == RegEnum::RE_HIGH);
        CHECK(e9[1] == RegEnum::RE_KABOOM);

        e9 -= RegEnum::RE_HIGH;;
        CHECK(e9.GetSize() == 1);
        CHECK(e9.GetDataConfig() != SV_SCALAR_S);
        CHECK(e9[0] == RegEnum::RE_KABOOM);

        e9.PushFront(RegEnum::RE_LOW);
        e9.PushBack(RegEnum::RE_HIGH);
        CHECK(e9.GetSize() == 3);
        CHECK(e9.GetDataConfig() != SV_SCALAR_S);
        CHECK(e9[0] == RegEnum::RE_LOW);
        CHECK(e9[1] == RegEnum::RE_KABOOM);
        CHECK(e9[2] == RegEnum::RE_HIGH);
    }

    {
        EnumS1D<RegEnum> s1d(2, RegEnum::RE_HIGH);
        EnumS2D<RegEnum> s2d(2, 2, RegEnum::RE_HIGH);
        EnumS3D<RegEnum> s3d(2, 2, 2, RegEnum::RE_HIGH);
        // REnumS1DIter(const RWEnumS1DIter<EN> &)
        {
            RWEnumS1DIter<RegEnum> rwIter = s1d.Begin();
            REnumS1DIter<RegEnum> rIter = rwIter;

            size_t count = 0;
            for (; !rwIter.End() && !rIter.End(); ++rwIter, ++rIter, ++count)
            {
                CHECK_EQUAL(*rwIter, RegEnum::RE_HIGH);
                CHECK_EQUAL(*rIter, RegEnum::RE_HIGH);
            }
            CHECK_EQUAL(count, 2);
        }

        // REnumS2DIter(const RWEnumS2DIter<EN> &)
        {
            RWEnumS2DIter<RegEnum> rwIter = s2d.Begin();
            REnumS2DIter<RegEnum> rIter = rwIter;

            size_t count = 0;
            for (; !rwIter.End() && !rIter.End(); ++rwIter, ++rIter, ++count)
            {
                CHECK_EQUAL(*rwIter, s1d);
                CHECK_EQUAL(*rIter, s1d);
            }
            CHECK_EQUAL(count, 2);
        }

        // REnumS3DIter(const RWEnumS3DIter<EN> &)
        {
            RWEnumS3DIter<RegEnum> rwIter = s3d.Begin();
            REnumS3DIter<RegEnum> rIter = rwIter;

            size_t count = 0;
            for (; !rwIter.End() && !rIter.End(); ++rwIter, ++rIter, ++count)
            {
                CHECK_EQUAL(*rwIter, s2d);
                CHECK_EQUAL(*rIter, s2d);
            }
            CHECK_EQUAL(count, 2);
        }
    }

    // void ResizeDimension(int dim, int size, SV_CONTENT content = SV_CONTENT_KEEP);
    // void ResizeDimension(int dim, int size, const EnumS<EN> &val, SV_CONTENT content = SV_CONTENT_KEEP);
    // For S2D, M2D, S3D, M3D
    {
        EnumS2D<RegEnum> s2d(2, 2);
        s2d.ResizeDimension(1, 3);
        CHECK_EQUAL(s2d.GetSize(0), 6);

        EnumM2D<RegEnum> m2d(2, 2);
        m2d.ResizeDimension(1, 3);
        CHECK_EQUAL(m2d.GetSize(0), 6);

        EnumS3D<RegEnum> s3d(2, 2, 2);
        s3d.ResizeDimension(1, 3);
        CHECK_EQUAL(s3d.GetSize(0), 12);

        EnumM3D<RegEnum> m3d(2, 2, 2);
        m3d.ResizeDimension(1, 3);
        CHECK_EQUAL(m3d.GetSize(0), 12);
    }

    // EnumSLIter &operator = (const EnumSL<EN> &);        // iterator for read only
    {
        auto sl = EnumSL<RegEnum>(1, RegEnum::RE_OFF) + RegEnum::RE_MEDIUM + RegEnum::RE_HIGH;
        EnumSLIter<RegEnum> iter;
        iter = sl.Begin();
        CHECK(!iter.End());
        CHECK_EQUAL(*iter, RegEnum::RE_OFF);
        ++iter;
        CHECK_EQUAL(*iter, RegEnum::RE_MEDIUM);
        ++iter;
        CHECK_EQUAL(*iter, RegEnum::RE_HIGH);
        ++iter;
        CHECK(iter.End());
    }
}

// ***************************************************************************** 

#if 0
TEST(SVOffset)
{
    const int ARR_DIM1 = 20;
    const int ARR_DIM2 = 20;

    // S1D
    RegEnumS1D s1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
        s1d1[ii] = (RegEnum)ii;

    for(int ii = 0; ii < ARR_DIM1; ++ii)
        CHECK_EQUAL(ii,s1d1[ii]);

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s1d1.SetOffset(oi);
        CHECK_EQUAL(oi,s1d1.GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
            CHECK_EQUAL(oi+ii,s1d1[ii]);
    }

    // M1D
    RegEnumM1D m1d1(ARR_DIM1);
    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        m1d1[SITE_1][ii] = (RegEnum)ii;
        m1d1[SITE_2][ii] = (RegEnum)ii;
        m1d1[SITE_3][ii] = (RegEnum)ii;
        m1d1[SITE_4][ii] = (RegEnum)ii;
    }

    for(int ii = 0; ii < ARR_DIM1; ++ii)
    {
        CHECK_EQUAL((RegEnum)ii,m1d1[ii]);
        CHECK_EQUAL((RegEnum)ii,m1d1[ii][SITE_1]);
        CHECK_EQUAL((RegEnum)ii,m1d1[ii][SITE_2]);
        CHECK_EQUAL((RegEnum)ii,m1d1[ii][SITE_3]);
        CHECK_EQUAL((RegEnum)ii,m1d1[ii][SITE_4]);
        CHECK_EQUAL((RegEnum)ii,m1d1[SITE_1][ii]);
        CHECK_EQUAL((RegEnum)ii,m1d1[SITE_2][ii]);
        CHECK_EQUAL((RegEnum)ii,m1d1[SITE_3][ii]);
        CHECK_EQUAL((RegEnum)ii,m1d1[SITE_4][ii]);
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        m1d1.SetOffset(oi);
        CHECK_EQUAL(oi,m1d1.GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_1].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_2].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_3].GetOffset());
        CHECK_EQUAL(oi,m1d1[SITE_4].GetOffset());
        for(int ii = 0; ii < ARR_DIM1/2; ++ii)
        {
            RegEnum val = (RegEnum)(oi + ii);
            CHECK_EQUAL(val,m1d1[ii]);
            CHECK_EQUAL(val,m1d1[ii][SITE_1]);
            CHECK_EQUAL(val,m1d1[ii][SITE_2]);
            CHECK_EQUAL(val,m1d1[ii][SITE_3]);
            CHECK_EQUAL(val,m1d1[ii][SITE_4]);
            CHECK_EQUAL(val,m1d1[SITE_1][ii]);
            CHECK_EQUAL(val,m1d1[SITE_2][ii]);
            CHECK_EQUAL(val,m1d1[SITE_3][ii]);
            CHECK_EQUAL(val,m1d1[SITE_4][ii]);
        }
    }

    m1d1.SetOffset(0);
    m1d1[SITE_1].SetOffset(1);
    m1d1[SITE_2].SetOffset(1);
    m1d1[SITE_3].SetOffset(1);
    m1d1[SITE_4].SetOffset(1);
    CHECK_EQUAL(0,m1d1.GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_2].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_3].GetOffset());
    CHECK_EQUAL(0,m1d1[SITE_4].GetOffset());

    // S2D
    RegEnumS2D s2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = (RegEnum)xx;

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_EQUAL((RegEnum)xx,s2d1[xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            CHECK_EQUAL((RegEnum)xx,s2d1[xx][yy]);
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s2d1.SetOffset(oi);
        CHECK_EQUAL(oi,s2d1.GetOffset());
        for(int xx = 0; xx < ARR_DIM1/2; ++xx)
        {
            RegEnum val = (RegEnum)(oi + xx);
            CHECK_EQUAL(val,s2d1[xx]);
            for(int yy = 0; yy < ARR_DIM2; ++yy)
                CHECK_EQUAL(val,s2d1[xx][yy]);
        }
    }

    s2d1.SetOffset(0);
    s2d1[0].SetOffset(1);
    CHECK_EQUAL(0,s2d1.GetOffset());
    CHECK_EQUAL(0,s2d1[0].GetOffset());

    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
            s2d1[xx][yy] = (RegEnum)(xx * 100 + yy);

    s2d1.SetOffset(1,1);
    CHECK_EQUAL(0,s2d1.GetOffset());
    CHECK_EQUAL(1,s2d1[0].GetOffset());

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        s2d1.SetOffset(1, oi);
        CHECK_EQUAL(oi,s2d1.GetOffset(1));
        for(int xx = 0; xx < ARR_DIM1; ++xx)
        {
            int val = xx * 100 + oi;
            CHECK_EQUAL(oi,s2d1[xx].GetOffset());
            for(int yy = 0; yy < ARR_DIM2/2; ++yy)
                CHECK_EQUAL((RegEnum)(val + yy),s2d1[xx][yy]);
        }
    }


    // M2D
    RegEnumM2D m2d1(ARR_DIM1, ARR_DIM2);
    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            m2d1[SITE_1][xx][yy] = (RegEnum)xx;
            m2d1[SITE_2][xx][yy] = (RegEnum)xx;
            m2d1[SITE_3][xx][yy] = (RegEnum)xx;
            m2d1[SITE_4][xx][yy] = (RegEnum)xx;
        }

    for(int xx = 0; xx < ARR_DIM1; ++xx)
    {
        CHECK_EQUAL((RegEnum)xx,m2d1[xx]);
        CHECK_EQUAL((RegEnum)xx,m2d1[xx]);
        CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_1]);
        CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_2]);
        CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_3]);
        CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_4]);
        CHECK_EQUAL((RegEnum)xx,m2d1[SITE_1][xx]);
        CHECK_EQUAL((RegEnum)xx,m2d1[SITE_2][xx]);
        CHECK_EQUAL((RegEnum)xx,m2d1[SITE_3][xx]);
        CHECK_EQUAL((RegEnum)xx,m2d1[SITE_4][xx]);
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[SITE_1][xx][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[SITE_2][xx][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[SITE_3][xx][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[SITE_4][xx][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][yy][SITE_1]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][yy][SITE_2]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][yy][SITE_3]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][yy][SITE_4]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_1][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_2][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_3][yy]);
            CHECK_EQUAL((RegEnum)xx,m2d1[xx][SITE_4][yy]);
        }
    }

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        m2d1.SetOffset(oi);
        CHECK_EQUAL(oi,m2d1.GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_1].GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_2].GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_3].GetOffset());
        CHECK_EQUAL(oi,m2d1[SITE_4].GetOffset());
        for(int xx = 0; xx < ARR_DIM1/2; ++xx)
        {
            RegEnum val = (RegEnum)(oi + xx);
            CHECK_EQUAL(val,m2d1[xx]);
            CHECK_EQUAL(val,m2d1[xx][SITE_1]);
            CHECK_EQUAL(val,m2d1[xx][SITE_2]);
            CHECK_EQUAL(val,m2d1[xx][SITE_3]);
            CHECK_EQUAL(val,m2d1[xx][SITE_4]);
            CHECK_EQUAL(val,m2d1[SITE_1][xx]);
            CHECK_EQUAL(val,m2d1[SITE_2][xx]);
            CHECK_EQUAL(val,m2d1[SITE_3][xx]);
            CHECK_EQUAL(val,m2d1[SITE_4][xx]);
            for(int yy = 0; yy < ARR_DIM2; ++yy)
            {
                CHECK_EQUAL(val,m2d1[xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_1][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_2][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_3][xx][yy]);
                CHECK_EQUAL(val,m2d1[SITE_4][xx][yy]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_1]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_2]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_3]);
                CHECK_EQUAL(val,m2d1[xx][yy][SITE_4]);
                CHECK_EQUAL(val,m2d1[xx][SITE_1][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_2][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_3][yy]);
                CHECK_EQUAL(val,m2d1[xx][SITE_4][yy]);
            }
        }
    }

    m2d1.SetOffset(0);
    m2d1[SITE_1].SetOffset(1);
    m2d1[SITE_2].SetOffset(1);
    m2d1[SITE_3][0].SetOffset(1);
    m2d1[SITE_4][0].SetOffset(1);
    CHECK_EQUAL(0,m2d1.GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_2].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_3][0].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_4][0].GetOffset());


    for(int xx = 0; xx < ARR_DIM1; ++xx)
        for(int yy = 0; yy < ARR_DIM2; ++yy)
        {
            RegEnum val = (RegEnum)(xx * 100 + yy);
            m2d1[SITE_1][xx][yy] = val;
            m2d1[SITE_2][xx][yy] = val;
            m2d1[SITE_3][xx][yy] = val;
            m2d1[SITE_4][xx][yy] = val;
        }

    m2d1.SetOffset(1,1);
    m2d1[SITE_1].SetOffset(1);
    m2d1[SITE_2].SetOffset(1);
    m2d1[SITE_3][0].SetOffset(1);
    m2d1[SITE_4][0].SetOffset(1);
    CHECK_EQUAL(0,m2d1.GetOffset());
    CHECK_EQUAL(1,m2d1.GetOffset(1));
    CHECK_EQUAL(0,m2d1[SITE_1].GetOffset());
    CHECK_EQUAL(0,m2d1[SITE_2].GetOffset());
    CHECK_EQUAL(1,m2d1[SITE_1].GetOffset(1));
    CHECK_EQUAL(1,m2d1[SITE_2].GetOffset(1));
    CHECK_EQUAL(1,m2d1[SITE_3][0].GetOffset());
    CHECK_EQUAL(1,m2d1[SITE_4][0].GetOffset());

    for(int oi = 0; oi < ARR_DIM1/2; ++oi)
    {
        m2d1.SetOffset(1, oi);
        CHECK_EQUAL(oi,m2d1.GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_1].GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_2].GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_3].GetOffset(1));
        CHECK_EQUAL(oi,m2d1[SITE_4].GetOffset(1));
        for(int xx = 0; xx < ARR_DIM1; ++xx)
        {
            int val = xx * 100 + oi;
            CHECK_EQUAL(oi,m2d1[xx].GetOffset());
            for(int yy = 0; yy < ARR_DIM2/2; ++yy)
            {
                RegEnum ival = (RegEnum)(val + yy);
                CHECK_EQUAL(ival,m2d1[SITE_1][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_1][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_2][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_3][xx][yy]);
                CHECK_EQUAL(ival,m2d1[SITE_4][xx][yy]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_1]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_2]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_3]);
                CHECK_EQUAL(ival,m2d1[xx][yy][SITE_4]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_1][yy]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_2][yy]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_3][yy]);
                CHECK_EQUAL(ival,m2d1[xx][SITE_4][yy]);
            }
        }
    }
}
#endif

namespace UTL
{
    enum MyEnum
    {
        MyEnumV1,MyEnumV2
    };
}

TEST(GetTextUTLEnum)
{
    // Test to make sure that enum's inside the UTL namespace remove UTL::
    EnumS<UTL::MyEnum>   s1(MyEnumV1);
    EnumS1D<UTL::MyEnum> s1d1(2,MyEnumV1);
    EnumS2D<UTL::MyEnum> s2d1(2,2,MyEnumV1);
    EnumM<UTL::MyEnum>   m1(MyEnumV1);
    EnumM1D<UTL::MyEnum> m1d1(1,MyEnumV1);
    EnumM2D<UTL::MyEnum> m2d1(1,1,MyEnumV1);

    CHECK_EQUAL("MyEnum::0",s1.GetText());
    CHECK_EQUAL("S1D[2] = MyEnum::0,MyEnum::0",s1d1.GetText());
    CHECK_EQUAL("S2D[2][2] = MyEnum::0,MyEnum::0,MyEnum::0,MyEnum::0",s2d1.GetText());
    CHECK_EQUAL("MyEnum::0, MyEnum::0, MyEnum::0, MyEnum::0",m1.GetText());
    CHECK_EQUAL("S1D[1] = MyEnum::0, S1D[1] = MyEnum::0, S1D[1] = MyEnum::0, S1D[1] = MyEnum::0",m1d1.GetText());
    CHECK_EQUAL("S2D[1][1] = MyEnum::0, S2D[1][1] = MyEnum::0, S2D[1][1] = MyEnum::0, S2D[1][1] = MyEnum::0",m2d1.GetText());

    // And a case for an enum defined in UTL
    TMResultM test_res(TM_FAIL);
    CHECK_EQUAL("TM_RESULT::TM_FAIL, TM_RESULT::TM_FAIL, TM_RESULT::TM_FAIL, TM_RESULT::TM_FAIL",test_res.GetText());
}

TEST(TestName)
{
    RegEnumS s1(RE_LOW);
    CHECK_EQUAL("RegEnum::RE_LOW",s1.GetText());
    s1 = RE_MEDIUM;
    CHECK_EQUAL("RegEnum::RE_MEDIUM",s1.GetText());

    RegEnumM m1(RE_HIGH);
    CHECK_EQUAL("RegEnum::RE_HIGH, RegEnum::RE_HIGH, RegEnum::RE_HIGH, RegEnum::RE_HIGH",m1.GetText());
    CHECK_EQUAL("RegEnum::RE_HIGH",m1[SITE_1].GetText());

    RegEnumS1D s1d1(1,RE_KABOOM);
    CHECK_EQUAL("S1D[1] = RegEnum::RE_KABOOM",s1d1.GetText());

    RegEnumS2D s2d1(1,1,RE_REGULAR);
    CHECK_EQUAL("S2D[1][1] = RegEnum::RE_REGULAR",s2d1.GetText());
    CHECK_EQUAL("S1D[1] = RegEnum::RE_REGULAR",s2d1[0].GetText());

    RegEnumM1D m1d1(1,RE_KABOOM);
    CHECK_EQUAL("S1D[1] = RegEnum::RE_KABOOM, S1D[1] = RegEnum::RE_KABOOM, S1D[1] = RegEnum::RE_KABOOM, S1D[1] = RegEnum::RE_KABOOM",
                m1d1.GetText());

    RegEnumM2D m2d1(1,1,RE_REGULAR);
    CHECK_EQUAL("S2D[1][1] = RegEnum::RE_REGULAR, S2D[1][1] = RegEnum::RE_REGULAR, S2D[1][1] = RegEnum::RE_REGULAR, S2D[1][1] = RegEnum::RE_REGULAR",
                m2d1.GetText());
    CHECK_EQUAL("S2D[1][1] = RegEnum::RE_REGULAR",
                m2d1[SITE_1].GetText());
    CHECK_EQUAL("S1D[1] = RegEnum::RE_REGULAR",
                m2d1[SITE_1][0].GetText());
    CHECK_EQUAL("S1D[1] = RegEnum::RE_REGULAR, S1D[1] = RegEnum::RE_REGULAR, S1D[1] = RegEnum::RE_REGULAR, S1D[1] = RegEnum::RE_REGULAR",
                m2d1[0].GetText());
    CHECK_EQUAL("S1D[1] = RegEnum::RE_REGULAR",
                m2d1[0][SITE_1].GetText());
}

template<typename EN, template<typename> class ET>
BasicVar TestEnumVar(const ET<EN> & ivar)
{
    IMPORT_UT_CONTEXT();
    EN eval = static_cast<EN>(1);
    ET<EN> var(ivar);
    var = eval;
    BasicVar bv = var;
    var = UTL_VOID;
    var = ivar;
    CHECK_EQUAL(eval,var);
    ET<EN> var2 = ivar;
    CHECK_EQUAL(eval,var2);
    return bv;
}

template<typename EN, template<typename> class ET, class T, class O>
void TestEnumBVar(T bvar, O eval)
{
    IMPORT_UT_CONTEXT();
    ET<EN> var(bvar);
    ET<EN> var2 = bvar;
    CHECK_EQUAL(eval,var);
}

TEST(GetEnumBasicVar)
{
    RegEnum eval = static_cast<RegEnum>(1);
    EnumS<RegEnum> s1(eval);
    EnumM<RegEnum> m1(eval);

    EnumS1D<RegEnum> s1d1(1,eval);
    EnumM1D<RegEnum> m1d1(1,eval);

    EnumS2D<RegEnum> s2d1(1,1,eval);
    EnumM2D<RegEnum> m2d1(1,1,eval);

    EnumSL<RegEnum> sl1(1,eval);
    EnumML<RegEnum> ml1(1,eval);

    TestEnumBVar<RegEnum,EnumS  >(TestEnumVar(s1).GetEnumS(),eval);
    TestEnumBVar<RegEnum,EnumM  >(TestEnumVar(m1).GetEnumM(),eval);
    TestEnumBVar<RegEnum,EnumS1D>(TestEnumVar(s1d1).GetEnumS1D(),eval);
    TestEnumBVar<RegEnum,EnumM1D>(TestEnumVar(m1d1).GetEnumM1D(),eval);
    TestEnumBVar<RegEnum,EnumS2D>(TestEnumVar(s2d1).GetEnumS2D(),eval);
    TestEnumBVar<RegEnum,EnumM2D>(TestEnumVar(m2d1).GetEnumM2D(),eval);
    TestEnumBVar<RegEnum,EnumSL >(TestEnumVar(sl1).GetEnumSL(),eval);
    TestEnumBVar<RegEnum,EnumML >(TestEnumVar(ml1).GetEnumML(),eval);

    

    cout << "-- 16 expected errors --" << endl;
    TestEnumBVar<BFEnum,EnumS  >(TestEnumVar(s1).GetEnumS(),UTL_VOID);
    TestEnumBVar<BFEnum,EnumM  >(TestEnumVar(m1).GetEnumM(),UTL_VOID);
    TestEnumBVar<BFEnum,EnumS1D>(TestEnumVar(s1d1).GetEnumS1D(),UTL_VOID);
    TestEnumBVar<BFEnum,EnumM1D>(TestEnumVar(m1d1).GetEnumM1D(),UTL_VOID);
    TestEnumBVar<BFEnum,EnumS2D>(TestEnumVar(s2d1).GetEnumS2D(),UTL_VOID);
    TestEnumBVar<BFEnum,EnumM2D>(TestEnumVar(m2d1).GetEnumM2D(),UTL_VOID);
    TestEnumBVar<BFEnum,EnumSL >(TestEnumVar(sl1).GetEnumSL(),UTL_VOID);
    TestEnumBVar<BFEnum,EnumML >(TestEnumVar(ml1).GetEnumML(),UTL_VOID);
    cout << "------------------------" << endl;
}

// ***************************************************************************** 

bool SetupSites()
{
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    EV_CURTP->AddOverallLoadedSite(1);
    EV_CURTP->AddOverallLoadedSite(2);
    EV_CURTP->AddOverallLoadedSite(3);
    EV_CURTP->AddOverallLoadedSite(4);
    utl_Sites::SetLoadedSites(arr1, 4);

    return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

