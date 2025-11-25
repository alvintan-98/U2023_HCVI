// ****************************** Unison ***************************************
// CodecBifs.cpp
// Unit test code for Codec BIFs
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>     // global definitions
#include <unit_test/LtxSutMacros.h>
#include <limits.h>
#include <stdlib.h>

// *****************************************************************************
#include <sys/time.h>

namespace
{

//##############################################################################
//########  Functions for initialization Structural Variables  #################
//##############################################################################

////////////////////////////////////////////////////////////////////////////////
// 		       Initialization S1D/M1D type Structural Variables
//      where:
// SV1  - type of Value, must be S1D/M1D (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
// SV2  - type of exp_result, must be S1D/M1D (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
// DT1  - type of val_init array (int, unsigned, double, char*, ...)
// DT2  - type of res_init array (int, unsigned, double, char*, ...)
//
// value - input value for checking function, initialization by values from val_init array
// exp_result - expected result for checking function, initialization by appropriate values from res_init array
// val_init[] - array what contain input values for checking function
// res_init[] - array what contain appropriate expected results for checking function
// init_size - size of arrays val_init and res_init, these array must have same sizes
//
// Note: value and epx_result must have same sizes
////////////////////////////////////////////////////////////////////////////////

template <class SV1, class SV2, class DT1, class DT2>
static void Init_SV_S1D(SV1& value, SV2& exp_result, const DT1 val_init[], const DT2 res_init[], int init_size)
	{
    int asize = value.GetSize();
    int i_val = 0, iloop;

    for (iloop = 0; iloop < asize; iloop++, i_val = (i_val+1) % init_size)
		{
    	value[iloop] = val_init[i_val];
    	exp_result[iloop] = res_init[i_val];
		}
	}

template <class SV1, class SV2, class DT1, class DT2>
static void Init_SV_M1D(SV1& value, SV2& exp_result, const DT1 val_init[], const DT2 res_init[], int init_size)
	{
    int asize = value.GetSize();
    int i_val = 0, iloop;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < asize; iloop++)
			{
    		value[*si1][iloop] = val_init[i_val];
    		exp_result[*si1][iloop] = res_init[i_val];
    		i_val = (i_val+1) % init_size;
			}
	}

// *****************************************************************************

#define ERROR_LIMIT     0.0000001
#define ARRAY_SIZE_1    30

// ################################################################
// ##########  ACode  #############################################
// ################################################################

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const double ACode_Values_Data [24] = { 2.0,  58.0,  114.0,  212.0,  392.0,  720.0,  1312.0,  2368.0,  4224.0,  8064.0,
                                       -2.0, -58.0, -114.0, -212.0, -392.0, -720.0, -1312.0, -2368.0, -4224.0, -8064.0,
                                        8191.0, 8192.0, -8191.0, -8192.0};
const int ACode_Results_Data [24] = {0, 14, 28, 42, 56, 70, 84, 98, 112, 127, 128, 142, 156, 170, 184, 198, 212, 226, 240, 255, 127, 127, 255, 255};

#define ACODE_VAL_SIZE 24

TEST(CodecACodeTest_FloatS1D)
{
    // Test with checking data
	FloatS1D Expression(ARRAY_SIZE_1);
	IntS1D results(ARRAY_SIZE_1);
	IntS1D exp_result(ARRAY_SIZE_1);

    Init_SV_S1D(Expression, exp_result, ACode_Values_Data, ACode_Results_Data, ACODE_VAL_SIZE);
    results = CODEC.ACode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

    // Test error reports
    FloatS1D Exp;
    CODEC.ACode(Exp);

} // CodecACodeTest FloatS1D

TEST(CodecACodeTest_FloatM1D)
{
    // Test with checking data
	FloatM1D Expression(ARRAY_SIZE_1);
	IntM1D results(ARRAY_SIZE_1);
	IntM1D exp_result(ARRAY_SIZE_1);

    Init_SV_M1D(Expression, exp_result, ACode_Values_Data, ACode_Results_Data, ACODE_VAL_SIZE);
    results = CODEC.ACode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

} // CodecACodeTest FloatM1D

// ################################################################
// ##########  ADecode  ###########################################
// ################################################################

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const int ADecode_Values_Data [20] = {0, 14, 28, 42, 56, 70, 84, 98, 112, 127, 128, 142, 156, 170, 184, 198, 212, 226, 240, 255};
const double ADecode_Results_Data [20] = { 2.0,  58.0,  114.0,  212.0,  392.0,  720.0,  1312.0,  2368.0,  4224.0,  8064.0,
                                          -2.0, -58.0, -114.0, -212.0, -392.0, -720.0, -1312.0, -2368.0, -4224.0, -8064.0};
#define ADECODE_VAL_SIZE 20

TEST(CodecADecodeTest_IntS1D)
{
    // Test with checking data
    IntS1D Expression(ARRAY_SIZE_1);
    FloatS1D results(ARRAY_SIZE_1);
    FloatS1D exp_result(ARRAY_SIZE_1);

    Init_SV_S1D(Expression, exp_result, ADecode_Values_Data, ADecode_Results_Data, ADECODE_VAL_SIZE);
    results = CODEC.ADecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[3] = 256;
    Expression[5] = -3;
    CODEC.ADecode(Expression);

    // Test decoding and coding for all data
    Expression.Resize(256);
    results.Resize(256);
    IntS1D results1(256);

    for (int iloop = 0; iloop < 256; iloop++)
    	Expression[iloop] = iloop;
    results = CODEC.ADecode(Expression);
    results1 = CODEC.ACode(results);
    CHECK_ARRAY_EQUAL(Expression, results1, 256);

    // Test error reports
    IntS1D Exp;
    CODEC.ADecode(Exp);

} // CodecADecodeTest IntS1D

TEST(CodecADecodeTest_UnsignedS1D)
{
	UnsignedS1D Expression(ARRAY_SIZE_1);
    FloatS1D results(ARRAY_SIZE_1);
    FloatS1D exp_result(ARRAY_SIZE_1);

    Init_SV_S1D(Expression, exp_result, ADecode_Values_Data, ADecode_Results_Data, ADECODE_VAL_SIZE);
    results = CODEC.ADecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[3] = 256;
    Expression[5] = (unsigned)-3;
    CODEC.ADecode(Expression);

    // Test error reports
    UnsignedS1D Exp;
    CODEC.ADecode(Exp);

} // CodecADecodeTest UnsignedS1D

TEST(CodecADecodeTest_IntM1D)
{
    // Test with checking data
    IntM1D Expression(ARRAY_SIZE_1);
    FloatM1D results(ARRAY_SIZE_1);
    FloatM1D exp_result(ARRAY_SIZE_1);

    Init_SV_M1D(Expression, exp_result, ADecode_Values_Data, ADecode_Results_Data, ADECODE_VAL_SIZE);
    results = CODEC.ADecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[SITE_2][3] = 256;
    Expression[SITE_3][5] = -3;
    CODEC.ADecode(Expression);

} // CodecADecodeTest IntM1D

TEST(CodecADecodeTest_UnsignedM1D)
{
	UnsignedM1D Expression(ARRAY_SIZE_1);
    FloatM1D results(ARRAY_SIZE_1);
    FloatM1D exp_result(ARRAY_SIZE_1);

    Init_SV_M1D(Expression, exp_result, ADecode_Values_Data, ADecode_Results_Data, ADECODE_VAL_SIZE);
    results = CODEC.ADecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[SITE_2][3] = 256;
    Expression[SITE_3][5] = (unsigned)-3;
    CODEC.ADecode(Expression);

} // CodecADecodeTest UnsignedM1D

// ################################################################
// ##########  MuCode  ############################################
// ################################################################

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const double MuCode_Values_Data [24] = {0.0,   2.0,  30.0,   85.0,  187.0,  375.0,   719.0,  1343.0,  2463.0,  8031.0,
                                        0.0, -28.0, -81.0, -179.0, -359.0, -687.0, -1279.0, -2335.0, -4191.0, -8031.0,
                                        8224.0, 8225.0, -8224.0, -8225.0};
const int MuCode_Results_Data [24] = {0, 1, 15, 29, 43, 57, 71, 85, 99, 127, 0, 142, 156, 170, 184, 198, 212, 226, 240, 255, 127, 127, 255, 255};

#define MUCODE_VAL_SIZE 24

TEST(CodecMuCodeTest_FloatS1D)
{
    // Test with checking data
	FloatS1D Expression(ARRAY_SIZE_1);
	IntS1D results(ARRAY_SIZE_1);
	IntS1D exp_result(ARRAY_SIZE_1);

    Init_SV_S1D(Expression, exp_result, MuCode_Values_Data, MuCode_Results_Data, MUCODE_VAL_SIZE);
    results = CODEC.MuCode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

    // Test error reports
    FloatS1D Exp;
    CODEC.MuCode(Exp);

} // CodecMuCodeTest FloatS1D

TEST(CodecMuCodeTest_FloatM1D)
{
    // Test with checking data
	FloatM1D Expression(ARRAY_SIZE_1);
	IntM1D results(ARRAY_SIZE_1);
	IntM1D exp_result(ARRAY_SIZE_1);

    Init_SV_M1D(Expression, exp_result, MuCode_Values_Data, MuCode_Results_Data, MUCODE_VAL_SIZE);
    results = CODEC.MuCode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

} // CodecMuCodeTest FloatM1D

// ################################################################
// ##########  MuDecode  ##########################################
// ################################################################

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const int MuDecode_Values_Data [20] = {0, 1, 15, 29, 43, 57, 71, 85, 99, 127, 128, 142, 156, 170, 184, 198, 212, 226, 240, 255};
const double MuDecode_Results_Data [20] = {0.0,   2.0,  30.0,   85.0,  187.0,  375.0,   719.0,  1343.0,  2463.0,  8031.0,
                                           0.0, -28.0, -81.0, -179.0, -359.0, -687.0, -1279.0, -2335.0, -4191.0, -8031.0};
#define MUDECODE_VAL_SIZE 20

TEST(CodecMuDecodeTest_IntS1D)
{
    // Test with checking data
    IntS1D Expression(ARRAY_SIZE_1);
    FloatS1D results(ARRAY_SIZE_1);
    FloatS1D exp_result(ARRAY_SIZE_1);

    Init_SV_S1D(Expression, exp_result, MuDecode_Values_Data, MuDecode_Results_Data, MUDECODE_VAL_SIZE);
    results = CODEC.MuDecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[3] = 256;
    Expression[5] = -3;
    CODEC.MuDecode(Expression);

    // Test decoding and coding for all data
    Expression.Resize(256);
    results.Resize(256);
    IntS1D results1(256);

    for (int iloop = 0; iloop < 256; iloop++)
    	Expression[iloop] = iloop;
    results = CODEC.MuDecode(Expression);
    results1 = CODEC.MuCode(results);
    Expression[128] = 0;
    CHECK_ARRAY_EQUAL(Expression, results1, 256);

    // Test error reports
    IntS1D Exp;
    CODEC.MuDecode(Exp);

} // CodecMuDecodeTest IntS1D

TEST(CodecMuDecodeTest_UnsignedS1D)
{
	UnsignedS1D Expression(ARRAY_SIZE_1);
    FloatS1D results(ARRAY_SIZE_1);
    FloatS1D exp_result(ARRAY_SIZE_1);

    Init_SV_S1D(Expression, exp_result, MuDecode_Values_Data, MuDecode_Results_Data, MUDECODE_VAL_SIZE);
    results = CODEC.MuDecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[3] = 256;
    Expression[5] = (unsigned)-3;
    CODEC.MuDecode(Expression);

    // Test error reports
    UnsignedS1D Exp;
    CODEC.MuDecode(Exp);

} // CodecMuDecodeTest UnsignedS1D

TEST(CodecMuDecodeTest_IntM1D)
{
    // Test with checking data
    IntM1D Expression(ARRAY_SIZE_1);
    FloatM1D results(ARRAY_SIZE_1);
    FloatM1D exp_result(ARRAY_SIZE_1);

    Init_SV_M1D(Expression, exp_result, MuDecode_Values_Data, MuDecode_Results_Data, MUDECODE_VAL_SIZE);
    results = CODEC.MuDecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[SITE_2][3] = 256;
    Expression[SITE_3][5] = -3;
    CODEC.MuDecode(Expression);

} // CodecMuDecodeTest IntM1D

TEST(CodecMuDecodeTest_UnsignedM1D)
{
	UnsignedM1D Expression(ARRAY_SIZE_1);
    FloatM1D results(ARRAY_SIZE_1);
    FloatM1D exp_result(ARRAY_SIZE_1);

    Init_SV_M1D(Expression, exp_result, MuDecode_Values_Data, MuDecode_Results_Data, MUDECODE_VAL_SIZE);
    results = CODEC.MuDecode(Expression);
    CHECK_ARRAY_EQUAL(exp_result, results, ARRAY_SIZE_1);

	// Checking bits values out of range
    Expression[SITE_2][3] = 256;
    Expression[SITE_3][5] = (unsigned)-3;
    CODEC.MuDecode(Expression);

} // CodecMuDecodeTest UnsignedM1D

} // The end of namespace

//##############################################################################
//   Support
//##############################################################################
bool SetupSites()
    {
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[1] = SITE_2;
    arr1[2] = SITE_3;
    arr1[3] = SITE_4;
    utl_Sites::SetLoadedSites(arr1, 4);
    return true;
    }

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
