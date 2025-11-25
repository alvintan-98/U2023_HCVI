// ****************************** Unison ***************************************
// ConvBifs.cpp
// Unit test code for conversion bifs
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions
#include <math.h>
#include <unit_test/LtxSutMacros.h>
#include <float.h>

/////////////////////////////////
//         Constants
/////////////////////////////////

#define ARRAY_SIZE_1    	5
#define ARRAY_SIZE_2    20
#define ARRAY_SIZE_3    10

namespace
{

//##############################################################################
//########  Functions for initialization Structural Variables  #################
//##############################################################################

////////////////////////////////////////////////////////////////////////////////
// 		       Initialization S1D/S2D/S3D/M/M1D/M2D/M3D type Structural Variables
//      where:
// SV1  - type of Value, must be S1D/S2D/S3D/M/M1D/M2D/M3D (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
// SV2  - type of exp_result, must be S1D/S2D/S3D/M/M1D/M2D/M3D (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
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

template <class SV1, class DT1>
static void Init_SV_S1D(SV1& value, const DT1 val_init[], int init_size)
 	{
     int asize = value.GetSize();
     int i_val = 0, iloop;

     for (iloop = 0; iloop < asize; iloop++, i_val = (i_val+1) % init_size)
 		{
     	value[iloop] = val_init[i_val];
 		}
 	}


template <class SV1, class SV2, class DT1, class DT2>
static void Init_SV_S2D(SV1& value, SV2& exp_result, const DT1 val_init[], const DT2 res_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;

    for (iloop2 = 0; iloop2 < asize2; iloop2++)
        for (iloop = 0; iloop < asize; iloop++)
            {
        	value[iloop2][iloop] = val_init[i_val];
        	exp_result[iloop2][iloop] = res_init[i_val];
        	i_val = (i_val+1) % init_size;
            }
	}

template <class SV1, class DT1>
static void Init_SV_S2D(SV1& value, const DT1 val_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;

    for (iloop2 = 0; iloop2 < asize2; iloop2++)
        for (iloop = 0; iloop < asize; iloop++)
            {
        	value[iloop2][iloop] = val_init[i_val];
        	i_val = (i_val+1) % init_size;
            }
	}


#ifdef ENABLE_3D
template <class SV1, class SV2, class DT1, class DT2>
static void Init_SV_S3D(SV1& value, SV2& exp_result, const DT1 val_init[], const DT2 res_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;

    for (iloop3 = 0; iloop3 < asize3; iloop3++)
    	for (iloop2 = 0; iloop2 < asize2; iloop2++)
    		for (iloop = 0; iloop < asize; iloop++)
				{
    			value[iloop3][iloop2][iloop] = val_init[i_val];
    			exp_result[iloop3][iloop2][iloop] = res_init[i_val];
    			i_val = (i_val+1) % init_size;
				}
	}

template <class SV1, class DT1>
static void Init_SV_S3D(SV1& value, const DT1 val_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;

    for (iloop3 = 0; iloop3 < asize3; iloop3++)
    	for (iloop2 = 0; iloop2 < asize2; iloop2++)
    		for (iloop = 0; iloop < asize; iloop++)
				{
    			value[iloop3][iloop2][iloop] = val_init[i_val];
    			i_val = (i_val+1) % init_size;
				}
	}
#endif


template <class SV1, class SV2, class DT1, class DT2>
static void Init_SV_M(SV1& value, SV2& exp_result, const DT1 val_init[], const DT2 res_init[], int init_size)
	{
    int i_val = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		{
    	value[*si1] = val_init[i_val];
    	exp_result[*si1] = res_init[i_val];
		i_val = (i_val+1) % init_size;
		}
	}

template <class SV1, class DT1>
static void Init_SV_M(SV1& value, const DT1 val_init[], int init_size)
	{
    int i_val = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		{
    	value[*si1] = val_init[i_val];
		i_val = (i_val+1) % init_size;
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

template <class SV1, class DT1>
static void Init_SV_M1D(SV1& value, const DT1 val_init[], int init_size)
	{
    int asize = value.GetSize();
    int i_val = 0, iloop;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < asize; iloop++)
			{
    		value[*si1][iloop] = val_init[i_val];
    		i_val = (i_val+1) % init_size;
			}
	}


template <class SV1, class SV2, class DT1, class DT2>
static void Init_SV_M2D(SV1& value, SV2& exp_result, const DT1 val_init[], const DT2 res_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            for (iloop = 0; iloop < asize; iloop++)
			{
    		value[*si1][iloop2][iloop] = val_init[i_val];
    		exp_result[*si1][iloop2][iloop] = res_init[i_val];
    		i_val = (i_val+1) % init_size;
			}
	}

template <class SV1, class DT1>
static void Init_SV_M2D(SV1& value, const DT1 val_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int i_val = 0, iloop, iloop2;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop2 = 0; iloop2 < asize2; iloop2++)
            for (iloop = 0; iloop < asize; iloop++)
			{
    		value[*si1][iloop2][iloop] = val_init[i_val];
    		i_val = (i_val+1) % init_size;
			}
	}


#ifdef ENABLE_3D
template <class SV1, class SV2, class DT1, class DT2>
static void Init_SV_M3D(SV1& value, SV2& exp_result, const DT1 val_init[], const DT2 res_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
        	for (iloop2 = 0; iloop2 < asize2; iloop2++)
        		for (iloop = 0; iloop < asize; iloop++)
        		{
        			value[*si1][iloop3][iloop2][iloop] = val_init[i_val];
        			exp_result[*si1][iloop3][iloop2][iloop] = res_init[i_val];
        			i_val = (i_val+1) % init_size;
        		}
	}

template <class SV1, class DT1>
static void Init_SV_M3D(SV1& value, const DT1 val_init[], int init_size)
	{
    int asize = value.GetSize(1);
    int asize2 = value.GetSize(2);
    int asize3 = value.GetSize(3);
    int i_val = 0, iloop, iloop2, iloop3;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < asize3; iloop3++)
        	for (iloop2 = 0; iloop2 < asize2; iloop2++)
        		for (iloop = 0; iloop < asize; iloop++)
        		{
        			value[*si1][iloop3][iloop2][iloop] = val_init[i_val];
        			i_val = (i_val+1) % init_size;
        		}
	}
#endif


//##############################################################################
//#############  Float To String    ############################################
//##############################################################################

/////////////////////////////////
//         Constants
/////////////////////////////////

#define F_VAL_0             0.0
#define F_VAL_1         	M_PI
#define F_VAL_2         	M_PI * 1000.0
#define F_VAL_3         	M_PI * 1000000.0
#define F_VAL_4         	M_PI * 100000000000.0
#define F_VAL_5				-M_PI * 1000000.0
#define F_MAX               DBL_MAX
#define F_MIN               DBL_MIN

#define F_VAL_0_STR         "0"
#define F_VAL_1_STR     	"3.1415927"
#define F_VAL_2_STR     	"3141.5927"
#define F_VAL_3_STR     	"3141592.7"
#define F_VAL_4_STR     	"3.1415927e+11"
#define F_VAL_5_STR         "-3141592.7"
#define F_MAX_STR           "1.7976931e+308"
#define F_MIN_STR           "2.2250739e-308"
#define F_MAX_OVER_STR      "1.5e+320"
#define F_MIN_OVER_STR      "-1.5e+320"

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const double F_Val_Data [8] = {F_MAX, F_MIN, F_VAL_5, F_VAL_0, F_VAL_1, F_VAL_2, F_VAL_3, F_VAL_4};
const char* F_Val_Str_Data [8] = {F_MAX_STR, F_MIN_STR, F_VAL_5_STR, F_VAL_0_STR, F_VAL_1_STR, F_VAL_2_STR, F_VAL_3_STR, F_VAL_4_STR};
#define F_VAL_SIZE 8


TEST(FloatToStringTests_S)
    {
    FloatS value;
    StringS result;
    double dValue;

    // FloatS
    for (int iloop = 0; iloop < F_VAL_SIZE; iloop++)
		{
        value = F_Val_Data[iloop];
        result = CONV.FloatToString(value);
        CHECK_EQUAL(F_Val_Str_Data[iloop], result);
		}

    // double
    for (int iloop = 0; iloop < F_VAL_SIZE; iloop++)
		{
    	dValue = F_Val_Data[iloop];
        result = CONV.FloatToString(dValue);
        CHECK_EQUAL(F_Val_Str_Data[iloop], result);
		}
    }


TEST(FloatToStringTests_S1D)
    {
    FloatS1D Value(ARRAY_SIZE_3);
    StringS1D exp_result(ARRAY_SIZE_3);
    StringS1D result(ARRAY_SIZE_3);

    Value = F_VAL_1;
    exp_result = F_VAL_1_STR;
    result = CONV.FloatToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = F_VAL_2;
    exp_result = F_VAL_2_STR;
    result = CONV.FloatToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_S1D(Value, exp_result, F_Val_Data, F_Val_Str_Data, F_VAL_SIZE);
    result = CONV.FloatToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
    }


TEST(FloatToStringTests_S2D)
    {
    FloatS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = F_VAL_1;
    exp_result = F_VAL_1_STR;
    result = CONV.FloatToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = F_VAL_2;
    exp_result = F_VAL_2_STR;
    result = CONV.FloatToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_S2D(Value, exp_result, F_Val_Data, F_Val_Str_Data, F_VAL_SIZE);
    result = CONV.FloatToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
    }


#ifdef ENABLE_3D
TEST(FloatToStringTests_S3D)
    {
    FloatS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = F_VAL_1;
    exp_result = F_VAL_1_STR;
    result = CONV.FloatToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = F_VAL_2;
    exp_result = F_VAL_2_STR;
    result = CONV.FloatToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_S3D(Value, exp_result, F_Val_Data, F_Val_Str_Data, F_VAL_SIZE);
    result = CONV.FloatToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    }
#endif


TEST(FloatToStringTests_M)
    {
    FloatM Value;
    StringM exp_result;
    StringM result;

    Value = F_VAL_1;
    exp_result = F_VAL_1_STR;
    result = CONV.FloatToString(Value);
    CHECK_EQUAL(exp_result, result);

    Value = F_VAL_2;
    exp_result = F_VAL_2_STR;
    result = CONV.FloatToString(Value);
    CHECK_EQUAL(exp_result, result);

    Init_SV_M(Value, exp_result, F_Val_Data, F_Val_Str_Data, F_VAL_SIZE);
    result = CONV.FloatToString(Value);
    CHECK_EQUAL(exp_result, result);
    }


TEST(FloatToStringTests_M1D)
    {
    FloatM1D Value(ARRAY_SIZE_3);
    StringM1D exp_result(ARRAY_SIZE_3);
    StringM1D result(ARRAY_SIZE_3);

    Value = F_VAL_1;
    exp_result = F_VAL_1_STR;
    result = CONV.FloatToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = F_VAL_2;
    exp_result = F_VAL_2_STR;
    result = CONV.FloatToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_M1D(Value, exp_result, F_Val_Data, F_Val_Str_Data, F_VAL_SIZE);
    result = CONV.FloatToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
    }


TEST(FloatToStringTests_M2D)
    {
    FloatM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = F_VAL_1;
    exp_result = F_VAL_1_STR;
    result = CONV.FloatToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = F_VAL_2;
    exp_result = F_VAL_2_STR;
    result = CONV.FloatToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_M2D(Value, exp_result, F_Val_Data, F_Val_Str_Data, F_VAL_SIZE);
    result = CONV.FloatToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
    }


#ifdef ENABLE_3D
TEST(FloatToStringTests_M3D)
    {
    FloatM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = F_VAL_1;
    exp_result = F_VAL_1_STR;
    result = CONV.FloatToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = F_VAL_2;
    exp_result = F_VAL_2_STR;
    result = CONV.FloatToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_M3D(Value, exp_result, F_Val_Data, F_Val_Str_Data, F_VAL_SIZE);
    result = CONV.FloatToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    }
#endif


//##############################################################################
//#############  String To Float    ############################################
//##############################################################################

TEST(StringToFloatTests_S)
    {
    StringS value;
    FloatS result;
    double exp_result;

    for (int iloop = 0; iloop < F_VAL_SIZE; iloop++)
		{
        value = F_Val_Str_Data[iloop];
        result = CONV.StringToFloat(value);
        exp_result = F_Val_Data[iloop];
        CHECK_CLOSE(exp_result, result, fabs(exp_result/1000000.0));
		}

	// Checking values out of range
    value = F_MAX_OVER_STR;
    result = CONV.StringToFloat(value);
    value = F_MIN_OVER_STR;
    result = CONV.StringToFloat(value);
    }


TEST(StringToFloatTests_S1D)
    {
    StringS1D Value(ARRAY_SIZE_3);
    FloatS1D exp_result(ARRAY_SIZE_3);
    FloatS1D result(ARRAY_SIZE_3);
    int iloop;

    Value = F_VAL_1_STR;
    exp_result = F_VAL_1;
    result = CONV.StringToFloat(Value);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, exp_result[0]/1000000.0);

    Value = F_VAL_2_STR;
    exp_result = F_VAL_2;
    result = CONV.StringToFloat(Value);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, exp_result[0]/1000000.0);

    Init_SV_S1D(Value, exp_result, F_Val_Str_Data, F_Val_Data, F_VAL_SIZE);
    result = CONV.StringToFloat(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
        CHECK_CLOSE(exp_result[iloop], result[iloop], fabs(exp_result[iloop]/1000000.0));

    // Checking values out of range
    Value[0] = F_MAX_OVER_STR;
    Value[3] = F_MIN_OVER_STR;
    result = CONV.StringToFloat(Value);
    }


TEST(StringToFloatTests_S2D)
    {
    StringS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = F_VAL_1_STR;
    exp_result = F_VAL_1;
    result = CONV.StringToFloat(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
            CHECK_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], exp_result[iloop2][iloop]/1000000.0);

    Value = F_VAL_2_STR;
    exp_result = F_VAL_2;
    result = CONV.StringToFloat(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
            CHECK_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], exp_result[iloop2][iloop]/1000000.0);

    Init_SV_S2D(Value, exp_result, F_Val_Str_Data, F_Val_Data, F_VAL_SIZE);
    result = CONV.StringToFloat(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
            CHECK_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], fabs(exp_result[iloop2][iloop]/1000000.0));

    // Checking values out of range
    Value[0][1] = F_MAX_OVER_STR;
    Value[1][2] = F_MIN_OVER_STR;
    result = CONV.StringToFloat(Value);
   }


#ifdef ENABLE_3D
TEST(StringToFloatTests_S3D)
    {
    StringS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2, iloop3;

    Value = F_VAL_1_STR;
    exp_result = F_VAL_1;
    result = CONV.StringToFloat(Value);
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    			CHECK_CLOSE(exp_result[iloop3][iloop2][iloop], result[iloop3][iloop2][iloop], exp_result[iloop3][iloop2][iloop]/1000000.0);

    Value = F_VAL_2_STR;
    exp_result = F_VAL_2;
    result = CONV.StringToFloat(Value);
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    			CHECK_CLOSE(exp_result[iloop3][iloop2][iloop], result[iloop3][iloop2][iloop], exp_result[iloop3][iloop2][iloop]/1000000.0);

    Init_SV_S3D(Value, exp_result, F_Val_Str_Data, F_Val_Data, F_VAL_SIZE);
    result = CONV.StringToFloat(Value);
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    			CHECK_CLOSE(exp_result[iloop3][iloop2][iloop], result[iloop3][iloop2][iloop], fabs(exp_result[iloop3][iloop2][iloop]/1000000.0));

    // Checking values out of range
    Value[0][1][2] = F_MAX_OVER_STR;
    Value[1][2][3] = F_MIN_OVER_STR;
    result = CONV.StringToFloat(Value);
   }
#endif


TEST(StringToFloatTests_M)
    {
    StringM Value;
    FloatM exp_result;
    FloatM result;
    StringS ValueS;

    Value = F_VAL_1_STR;
    exp_result = F_VAL_1;
    result = CONV.StringToFloat(Value);
    CHECK_CLOSE(exp_result, result, exp_result/1000000.0);

    Value = F_VAL_2_STR;
    exp_result = F_VAL_2;
    result = CONV.StringToFloat(Value);
    CHECK_CLOSE(exp_result, result, exp_result/1000000.0);

    Init_SV_M(Value, exp_result, F_Val_Str_Data, F_Val_Data, F_VAL_SIZE);
    result = CONV.StringToFloat(Value);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        CHECK_CLOSE(exp_result[*si1], result[*si1], fabs(exp_result[*si1]/1000000.0));

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
        ValueS = Value[*si1];
    	Value[*si1] = F_MAX_OVER_STR;
    	result = CONV.StringToFloat(Value);
        Value[*si1] = ValueS;
    	++si1;
    	if (!si1.End())
    		Value[*si1] = F_MIN_OVER_STR;
		}
	result = CONV.StringToFloat(Value);
    }


TEST(StringToFloatTests_M1D)
    {
    StringM1D Value(ARRAY_SIZE_3);
    FloatM1D exp_result(ARRAY_SIZE_3);
    FloatM1D result(ARRAY_SIZE_3);
    StringS ValueS;
    int iloop;

    Value = F_VAL_1_STR;
    exp_result = F_VAL_1;
    result = CONV.StringToFloat(Value);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, exp_result[0]/1000000.0);

    Value = F_VAL_2_STR;
    exp_result = F_VAL_2;
    result = CONV.StringToFloat(Value);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, exp_result[0]/1000000.0);

    Init_SV_M1D(Value, exp_result, F_Val_Str_Data, F_Val_Data, F_VAL_SIZE);
    result = CONV.StringToFloat(Value);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
            CHECK_CLOSE(exp_result[*si1][iloop], result[*si1][iloop], fabs(exp_result[*si1][iloop]/1000000.0));

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	ValueS = Value[*si1][1];
    	Value[*si1][1] = F_MAX_OVER_STR;
    	result = CONV.StringToFloat(Value);
    	Value[*si1][1] = ValueS;
    	++si1;
    	if (!si1.End())
    		Value[*si1][2] = F_MIN_OVER_STR;
		}
	result = CONV.StringToFloat(Value);
    }


TEST(StringToFloatTests_M2D)
    {
    StringM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS ValueS;
    int iloop, iloop2;

    Value = F_VAL_1_STR;
    exp_result = F_VAL_1;
    result = CONV.StringToFloat(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
            CHECK_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], exp_result[iloop2][iloop]/1000000.0);

    Value = F_VAL_2_STR;
    exp_result = F_VAL_2;
    result = CONV.StringToFloat(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
            CHECK_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], exp_result[iloop2][iloop]/1000000.0);

    Init_SV_M2D(Value, exp_result, F_Val_Str_Data, F_Val_Data, F_VAL_SIZE);
    result = CONV.StringToFloat(Value);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
                CHECK_CLOSE(exp_result[*si1][iloop2][iloop], result[*si1][iloop2][iloop], fabs(exp_result[*si1][iloop2][iloop]/1000000.0));

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	ValueS = Value[*si1][0][1];
    	Value[*si1][0][1] = F_MAX_OVER_STR;
    	result = CONV.StringToFloat(Value);
    	Value[*si1][0][1] = ValueS;
    	++si1;
    	if (!si1.End())
    		Value[*si1][1][2] = F_MIN_OVER_STR;
		}
	result = CONV.StringToFloat(Value);
    }


#ifdef ENABLE_3D
TEST(StringToFloatTests_M3D)
    {
    StringM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS ValueS;
    int iloop, iloop2, iloop3;

    Value = F_VAL_1_STR;
    exp_result = F_VAL_1;
    result = CONV.StringToFloat(Value);
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
                CHECK_CLOSE(exp_result[iloop3][iloop2][iloop], result[iloop3][iloop2][iloop], exp_result[iloop3][iloop2][iloop3]/1000000.0);

    Value = F_VAL_2_STR;
    exp_result = F_VAL_2;
    result = CONV.StringToFloat(Value);
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
                CHECK_CLOSE(exp_result[iloop3][iloop2][iloop], result[iloop3][iloop2][iloop], exp_result[iloop3][iloop2][iloop3]/1000000.0);

    Init_SV_M3D(Value, exp_result, F_Val_Str_Data, F_Val_Data, F_VAL_SIZE);
    result = CONV.StringToFloat(Value);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
        	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
                    CHECK_CLOSE(exp_result1[*si1][iloop3][iloop2][iloop], result1[*si1][iloop3][iloop2][iloop], fabs(exp_result1[*si1][iloop3][iloop2][iloop]/1000000.0));

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	ValueS = Value[*si1][0][1][0];
    	Value[*si1][0][1][0] = F_MAX_OVER_STR;
    	result = CONV.StringToFloat(Value);
    	Value[*si1][0][1][0] = ValueS;
    	++si1;
    	if (!si1.End())
    		Value[*si1][1][2][1] = F_MIN_OVER_STR;
		}
	result = CONV.StringToFloat(Value);
    }
#endif


//##############################################################################
//#############  Int To String      ############################################
//##############################################################################

/////////////////////////////////
//         Constants
/////////////////////////////////

#define I_VAL_0             0
#define I_VAL_1         	4
#define I_VAL_2         	4000
#define I_VAL_3         	400000
#define I_VAL_4         	4000000
#define I_VAL_5            	-400000
#define I_MAX               INT_MAX
#define I_MIN               INT_MIN

#define I_VAL_0_STR         "0"
#define I_VAL_1_STR     	"4"
#define I_VAL_2_STR     	"4000"
#define I_VAL_3_STR     	"400000"
#define I_VAL_4_STR     	"4000000"
#define I_VAL_5_STR         "-400000"
#define I_MAX_STR           "2147483647"
#define I_MIN_STR           "-2147483648"
#define I_MAX_OVER_STR      "2200000000"
#define I_MIN_OVER_STR      "-2200000000"

/////////////////////////////////
//       Data arrays
/////////////////////////////////
// 32_to_64_porting
const int I_Val_Data [8] = {I_MAX, I_MIN, I_VAL_5, I_VAL_0, I_VAL_1, I_VAL_2, I_VAL_3, I_VAL_4};
const char* I_Val_Str_Data [8] = {I_MAX_STR, I_MIN_STR, I_VAL_5_STR, I_VAL_0_STR, I_VAL_1_STR, I_VAL_2_STR, I_VAL_3_STR, I_VAL_4_STR};
#define I_VAL_SIZE 8


TEST(IntToStringTests_S)
    {
    IntS value;
    StringS result;
    int iValue;

    // IntS
    for (int iloop = 0; iloop < I_VAL_SIZE; iloop++)
		{
        value = I_Val_Data[iloop];
        result = CONV.IntToString(value);
        CHECK_EQUAL(I_Val_Str_Data[iloop], result);
		}

    // int
    for (int iloop = 0; iloop < I_VAL_SIZE; iloop++)
		{
    	iValue = I_Val_Data[iloop];
        result = CONV.IntToString(iValue);
        CHECK_EQUAL(I_Val_Str_Data[iloop], result);
		}
    }


TEST(IntToStringTests_S1D)
    {
    IntS1D Value(ARRAY_SIZE_3);
    StringS1D exp_result(ARRAY_SIZE_3);
    StringS1D result(ARRAY_SIZE_3);

    Value = I_VAL_1;
    exp_result = I_VAL_1_STR;
    result = CONV.IntToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = I_VAL_2;
    exp_result = I_VAL_2_STR;
    result = CONV.IntToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_S1D(Value, exp_result, I_Val_Data, I_Val_Str_Data, I_VAL_SIZE);
    result = CONV.IntToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
    }


TEST(IntToStringTests_S2D)
    {
    IntS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = I_VAL_1;
    exp_result = I_VAL_1_STR;
    result = CONV.IntToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = I_VAL_2;
    exp_result = I_VAL_2_STR;
    result = CONV.IntToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_S2D(Value, exp_result, I_Val_Data, I_Val_Str_Data, I_VAL_SIZE);
    result = CONV.IntToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
    }


#ifdef ENABLE_3D
TEST(IntToStringTests_S3D)
    {
	IntS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = I_VAL_1;
    exp_result = I_VAL_1_STR;
    result = CONV.IntToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = I_VAL_2;
    exp_result = I_VAL_2_STR;
    result = CONV.IntToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_S3D(Value, exp_result, I_Val_Data, I_Val_Str_Data, I_VAL_SIZE);
    result = CONV.IntToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    }
#endif


TEST(IntToStringTests_M)
    {
    IntM Value;
    StringM exp_result;
    StringM result;

    Value = I_VAL_1;
    exp_result = I_VAL_1_STR;
    result = CONV.IntToString(Value);
    CHECK_EQUAL(exp_result, result);

    Value = I_VAL_2;
    exp_result = I_VAL_2_STR;
    result = CONV.IntToString(Value);
    CHECK_EQUAL(exp_result, result);

    Init_SV_M(Value, exp_result, I_Val_Data, I_Val_Str_Data, I_VAL_SIZE);
    result = CONV.IntToString(Value);
    CHECK_EQUAL(exp_result, result);
    }


TEST(IntToStringTests_M1D)
    {
    IntM1D Value(ARRAY_SIZE_3);
    StringM1D exp_result(ARRAY_SIZE_3);
    StringM1D result(ARRAY_SIZE_3);

    Value = I_VAL_1;
    exp_result = I_VAL_1_STR;
    result = CONV.IntToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = I_VAL_2;
    exp_result = I_VAL_2_STR;
    result = CONV.IntToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_M1D(Value, exp_result, I_Val_Data, I_Val_Str_Data, I_VAL_SIZE);
    result = CONV.IntToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
    }


TEST(IntToStringTests_M2D)
    {
    IntM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = I_VAL_1;
    exp_result = I_VAL_1_STR;
    result = CONV.IntToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = I_VAL_2;
    exp_result = I_VAL_2_STR;
    result = CONV.IntToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_M2D(Value, exp_result, I_Val_Data, I_Val_Str_Data, I_VAL_SIZE);
    result = CONV.IntToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
    }


#ifdef ENABLE_3D
TEST(IntToStringTests_M3D)
    {
    IntM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = I_VAL_1;
    exp_result = I_VAL_1_STR;
    result = CONV.IntToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = I_VAL_2;
    exp_result = I_VAL_2_STR;
    result = CONV.IntToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_M3D(Value, exp_result, I_Val_Data, I_Val_Str_Data, I_VAL_SIZE);
    result = CONV.IntToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    }
#endif


//##############################################################################
//#############  String To Int      ############################################
//##############################################################################

TEST(StringToIntTests_S)
    {
    StringS value;
    IntS result;
    int exp_result;

    for (int iloop = 0; iloop < I_VAL_SIZE; iloop++)
		{
        value = I_Val_Str_Data[iloop];
        result = CONV.StringToInt(value);
        exp_result = I_Val_Data[iloop];
        CHECK_EQUAL(exp_result, result);
		}

	// Checking values out of range
    value = I_MAX_OVER_STR;
    result = CONV.StringToInt(value);
    value = I_MIN_OVER_STR;
    result = CONV.StringToInt(value);
    }


TEST(StringToIntTests_S1D)
    {
    StringS1D Value(ARRAY_SIZE_3);
    IntS1D exp_result(ARRAY_SIZE_3);
    IntS1D result(ARRAY_SIZE_3);

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToInt(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToInt(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_S1D(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToInt(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    // Checking values out of range
    Value[0] = I_MAX_OVER_STR;
    Value[3] = I_MIN_OVER_STR;
    result = CONV.StringToInt(Value);
    }


TEST(StringToIntTests_S2D)
    {
    StringS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToInt(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToInt(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_S2D(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToInt(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // Checking values out of range
    Value[0][1] = I_MAX_OVER_STR;
    Value[1][2] = I_MIN_OVER_STR;
    result = CONV.StringToInt(Value);
    }


#ifdef ENABLE_3D
TEST(StringToIntTests_S3D)
    {
    StringS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToInt(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToInt(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_S3D(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToInt(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    // Checking values out of range
    Value[0][1][2] = I_MAX_OVER_STR;
    Value[1][2][3] = I_MIN_OVER_STR;
    result = CONV.StringToInt(Value);
   }
#endif


TEST(StringToIntTests_M)
    {
    StringM Value;
    IntM exp_result;
    IntM result;
    StringS ValueS;

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToInt(Value);
    CHECK_EQUAL(exp_result, result);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToInt(Value);
    CHECK_EQUAL(exp_result, result);

    Init_SV_M(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToInt(Value);
    CHECK_EQUAL(exp_result, result);

	// Checking values out of range
   	SiteIter si1 = ActiveSites.Begin();
   	if (!si1.End())
		{
   		ValueS = Value[*si1];
   		Value[*si1] = I_MAX_OVER_STR;
   	    result = CONV.StringToInt(Value);
   		Value[*si1] = ValueS;
   		++si1;
   		if (!si1.End())
   			Value[*si1] = I_MIN_OVER_STR;
		}
    result = CONV.StringToInt(Value);
    }


TEST(StringToIntTests_M1D)
    {
    StringM1D Value(ARRAY_SIZE_3);
    IntM1D exp_result(ARRAY_SIZE_3);
    IntM1D result(ARRAY_SIZE_3);
    StringS ValueS;

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToInt(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToInt(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_M1D(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToInt(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

	// Checking values out of range
   	SiteIter si1 = ActiveSites.Begin();
   	if (!si1.End())
		{
   		ValueS = Value[*si1][1];
   		Value[*si1][1] = I_MAX_OVER_STR;
   	    result = CONV.StringToInt(Value);
   		Value[*si1][1] = ValueS;
   		++si1;
   		if (!si1.End())
   			Value[*si1][2] = I_MIN_OVER_STR;
		}
    result = CONV.StringToInt(Value);
    }


TEST(StringToIntTests_M2D)
    {
    StringM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS ValueS;
    int iloop;

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToInt(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToInt(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_M2D(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToInt(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

	// Checking values out of range
    SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	ValueS = Value[*si1][0][1];
    	Value[*si1][0][1] = I_MAX_OVER_STR;
        result = CONV.StringToInt(Value);
    	Value[*si1][0][1] = ValueS;
    	++si1;
    	if (!si1.End())
    		Value[*si1][1][2] = I_MIN_OVER_STR;
		}
    result = CONV.StringToInt(Value);
    }


#ifdef ENABLE_3D
TEST(StringToIntTests_M3D)
    {
    StringM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS ValueS;
    int iloop, iloop2;

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToInt(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToInt(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_M3D(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToInt(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    // Checking values out of range
    SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	ValueS = Value[*si1][0][1][0];
    	Value[*si1][0][1][0] = I_MAX_OVER_STR;
        result = CONV.StringToInt(Value);
    	Value[*si1][0][1][0] = ValueS;
    	++si1;
    	if (!si1.End())
    		Value[*si1][1][2][1] = I_MIN_OVER_STR;
		}
    result = CONV.StringToInt(Value);
    }
#endif


//##############################################################################
//#############  Unsigned To String   ##########################################
//##############################################################################

/////////////////////////////////
//         Constants
/////////////////////////////////

#define U_VAL_0             0
#define U_VAL_1             4
#define U_VAL_2             4000
#define U_VAL_3             400000
#define U_VAL_4             4000000
#define U_VAL_5             333333
#define U_MAX               4294967295u   // ULONG_MAX

#define U_VAL_0_STR         "0"
#define U_VAL_1_STR         "4"
#define U_VAL_2_STR         "4000"
#define U_VAL_3_STR         "400000"
#define U_VAL_4_STR         "4000000"
#define U_VAL_5_STR         "333333"
#define U_MAX_STR           "4294967295"
#define U_MAX_OVER_STR      "4300000000"

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const unsigned U_Val_Data [7] = {U_MAX, U_VAL_5, U_VAL_0, U_VAL_1, U_VAL_2, U_VAL_3, U_VAL_4};
const char* U_Val_Str_Data [7] = {U_MAX_STR, U_VAL_5_STR, U_VAL_0_STR, U_VAL_1_STR, U_VAL_2_STR, U_VAL_3_STR, U_VAL_4_STR};
#define U_VAL_SIZE 7


TEST(UnsignedToStringTests_S)
    {
    UnsignedS value;
    StringS result;
    unsigned int uiValue;

    // UnsignedS
    for (int iloop = 0; iloop < U_VAL_SIZE; iloop++)
		{
        value = U_Val_Data[iloop];
        result = CONV.UnsignedToString(value);
        CHECK_EQUAL(U_Val_Str_Data[iloop], result);
		}

    // unsigned
    for (int iloop = 0; iloop < U_VAL_SIZE; iloop++)
		{
    	uiValue = U_Val_Data[iloop];
        result = CONV.UnsignedToString(uiValue);
        CHECK_EQUAL(U_Val_Str_Data[iloop], result);
		}
    }


TEST(UnsignedToStringTests_S1D)
    {
    UnsignedS1D Value(ARRAY_SIZE_3);
    StringS1D exp_result(ARRAY_SIZE_3);
    StringS1D result(ARRAY_SIZE_3);

    Value = U_VAL_1;
    exp_result = U_VAL_1_STR;
    result = CONV.UnsignedToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = U_VAL_2;
    exp_result = U_VAL_2_STR;
    result = CONV.UnsignedToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_S1D(Value, exp_result, U_Val_Data, U_Val_Str_Data, U_VAL_SIZE);
    result = CONV.UnsignedToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
    }


TEST(UnsignedToStringTests_S2D)
    {
    UnsignedS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = U_VAL_1;
    exp_result = U_VAL_1_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = U_VAL_2;
    exp_result = U_VAL_2_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_S2D(Value, exp_result, U_Val_Data, U_Val_Str_Data, U_VAL_SIZE);
    result = CONV.UnsignedToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
   }


#ifdef ENABLE_3D
TEST(UnsignedToStringTests_S3D)
    {
	UnsignedS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = U_VAL_1;
    exp_result = U_VAL_1_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = U_VAL_2;
    exp_result = U_VAL_2_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_S3D(Value, exp_result, U_Val_Data, U_Val_Str_Data, U_VAL_SIZE);
    result = CONV.UnsignedToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    }
#endif


TEST(UnsignedToStringTests_M)
    {
    UnsignedM Value;
    StringM exp_result;
    StringM result;

    Value = U_VAL_1;
    exp_result = U_VAL_1_STR;
    result = CONV.UnsignedToString(Value);
    CHECK_EQUAL(exp_result, result);

    Value = U_VAL_2;
    exp_result = U_VAL_2_STR;
    result = CONV.UnsignedToString(Value);
    CHECK_EQUAL(exp_result, result);

    Init_SV_M(Value, exp_result, U_Val_Data, U_Val_Str_Data, U_VAL_SIZE);
    result = CONV.UnsignedToString(Value);
    CHECK_EQUAL(exp_result, result);
    }


TEST(UnsignedToStringTests_M1D)
    {
    UnsignedM1D Value(ARRAY_SIZE_3);
    StringM1D exp_result(ARRAY_SIZE_3);
    StringM1D result(ARRAY_SIZE_3);

    Value = U_VAL_1;
    exp_result = U_VAL_1_STR;
    result = CONV.UnsignedToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = U_VAL_2;
    exp_result = U_VAL_2_STR;
    result = CONV.UnsignedToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_M1D(Value, exp_result, U_Val_Data, U_Val_Str_Data, U_VAL_SIZE);
    result = CONV.UnsignedToString(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
    }


TEST(UnsignedToStringTests_M2D)
    {
    UnsignedM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = U_VAL_1;
    exp_result = U_VAL_1_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = U_VAL_2;
    exp_result = U_VAL_2_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_M2D(Value, exp_result, U_Val_Data, U_Val_Str_Data, U_VAL_SIZE);
    result = CONV.UnsignedToString(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
    }


#ifdef ENABLE_3D
TEST(UnsignedToStringTests_M3D)
    {
    UnsignedM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    StringM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = U_VAL_1;
    exp_result = U_VAL_1_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = U_VAL_2;
    exp_result = U_VAL_2_STR;
    result = CONV.UnsignedToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_M3D(Value, exp_result, U_Val_Data, U_Val_Str_Data, U_VAL_SIZE);
    result = CONV.UnsignedToString(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    }
#endif


//##############################################################################
//#############  String To Unsigned      ############################################
//##############################################################################

TEST(StringToUnsignedTests_S)
    {
    StringS value;
    UnsignedS result;
    unsigned exp_result;

    for (int iloop = 0; iloop < U_VAL_SIZE; iloop++)
		{
        value = U_Val_Str_Data[iloop];
        result = CONV.StringToUnsigned(value);
        exp_result = U_Val_Data[iloop];
        CHECK_EQUAL(exp_result, result);
		}

	// Checking value out of range
    value = U_MAX_OVER_STR;
    result = CONV.StringToUnsigned(value);
    }


TEST(StringToUnsignedTests_S1D)
    {
    StringS1D Value(ARRAY_SIZE_3);
    UnsignedS1D exp_result(ARRAY_SIZE_3);
    UnsignedS1D result(ARRAY_SIZE_3);

    Value = U_VAL_1_STR;
    exp_result = U_VAL_1;
    result = CONV.StringToUnsigned(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = U_VAL_2_STR;
    exp_result = U_VAL_2;
    result = CONV.StringToUnsigned(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_S1D(Value, exp_result, U_Val_Str_Data, U_Val_Data, U_VAL_SIZE);
    result = CONV.StringToUnsigned(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    // Checking value out of range
    Value[0] = U_MAX_OVER_STR;
    result = CONV.StringToUnsigned(Value);
    }


TEST(StringToUnsignedTests_S2D)
    {
    StringS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = U_VAL_1_STR;
    exp_result = U_VAL_1;
    result = CONV.StringToUnsigned(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = U_VAL_2_STR;
    exp_result = U_VAL_2;
    result = CONV.StringToUnsigned(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_S2D(Value, exp_result, U_Val_Str_Data, U_Val_Data, U_VAL_SIZE);
    result = CONV.StringToUnsigned(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // Checking value out of range
    Value[0][1] = U_MAX_OVER_STR;
    result = CONV.StringToUnsigned(Value);
    }


#ifdef ENABLE_3D
TEST(StringToUnsignedTests_S3D)
    {
    StringS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = I_VAL_1_STR;
    exp_result = I_VAL_1;
    result = CONV.StringToUnsigned(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = I_VAL_2_STR;
    exp_result = I_VAL_2;
    result = CONV.StringToUnsigned(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_S3D(Value, exp_result, I_Val_Str_Data, I_Val_Data, I_VAL_SIZE);
    result = CONV.StringToUnsigned(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    // Checking values out of range
    Value[0][1][2] = U_MAX_OVER_STR;
    result = CONV.StringToUnsigned(Value);
   }
#endif


TEST(StringToUnsignedTests_M)
    {
    StringM Value;
    UnsignedM exp_result;
    UnsignedM result;

    Value = U_VAL_1_STR;
    exp_result = U_VAL_1;
    result = CONV.StringToUnsigned(Value);
    CHECK_EQUAL(exp_result, result);

    Value = U_VAL_2_STR;
    exp_result = U_VAL_2;
    result = CONV.StringToUnsigned(Value);
    CHECK_EQUAL(exp_result, result);

    Init_SV_M(Value, exp_result, U_Val_Str_Data, U_Val_Data, U_VAL_SIZE);
    result = CONV.StringToUnsigned(Value);
    CHECK_EQUAL(exp_result, result);

	// Checking value out of range
    SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
    	Value[*si1] = U_MAX_OVER_STR;
	result = CONV.StringToUnsigned(Value);
    }


TEST(StringToUnsignedTests_M1D)
    {
    StringM1D Value(ARRAY_SIZE_3);
    UnsignedM1D exp_result(ARRAY_SIZE_3);
    UnsignedM1D result(ARRAY_SIZE_3);

    Value = U_VAL_1_STR;
    exp_result = U_VAL_1;
    result = CONV.StringToUnsigned(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Value = U_VAL_2_STR;
    exp_result = U_VAL_2;
    result = CONV.StringToUnsigned(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

    Init_SV_M1D(Value, exp_result, U_Val_Str_Data, U_Val_Data, U_VAL_SIZE);
    result = CONV.StringToUnsigned(Value);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);

	// Checking value out of range
    SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
    	Value[*si1][1] = U_MAX_OVER_STR;
    result = CONV.StringToUnsigned(Value);
    }


TEST(StringToUnsignedTests_M2D)
    {
    StringM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop;

    Value = U_VAL_1_STR;
    exp_result = U_VAL_1;
    result = CONV.StringToUnsigned(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Value = U_VAL_2_STR;
    exp_result = U_VAL_2;
    result = CONV.StringToUnsigned(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    Init_SV_M2D(Value, exp_result, U_Val_Str_Data, U_Val_Data, U_VAL_SIZE);
    result = CONV.StringToUnsigned(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

	// Checking value out of range
    SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
    	Value[*si1][0][1] = U_MAX_OVER_STR;
    result = CONV.StringToUnsigned(Value);
    }


#ifdef ENABLE_3D
TEST(StringToUnsignedTests_M3D)
    {
    StringM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    int iloop, iloop2;

    Value = U_VAL_1_STR;
    exp_result = U_VAL_1;
    result = CONV.StringToUnsigned(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Value = U_VAL_2_STR;
    exp_result = U_VAL_2;
    result = CONV.StringToUnsigned(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    Init_SV_M3D(Value, exp_result, U_Val_Str_Data, U_Val_Data, U_VAL_SIZE);
    result = CONV.StringToUnsigned(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
   	        CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

	// Checking value out of range
    SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
    	Value[*si1][0][1][0] = U_MAX_OVER_STR;
    result = CONV.StringToUnsigned(Value);
    }
#endif


//#######################################################################################
//#############  Fractional Int/Unsigned to Float  ######################################
//#######################################################################################

struct Compare
{
	unsigned    ivalue;
	unsigned    bits;
	double      dvalue;
};

TEST(FractToFloat_Test_IntS_UnsinedS)
    {
	Compare compare[18] =
		{
		{0x8001, 		16, -1.0},
		{0x7fff, 		16, 1.0},
		{0x0a00, 		12, -((double)0x600/((1u<<(12-1))-1))},
		{0x30001, 		18, -((double)0xffff/((1u<<(18-1))-1))},
		{0x380, 		10, -((double)0x80/((1u<<(10-1))-1))},
		{0, 			20, 0.0},
		{0x20, 		 	 8, (double)0x20/((1u<<(8-1))-1)},
		{0x00100000, 	22, (double)0x00100000/((1u<<(22-1))-1)},
		{0x00600000, 	24, (double)0x00600000/((1u<<(24-1))-1)},
		{0x2000001, 	26, -1.0},
		{0x80000001, 	32, -1.0},
		{0x7fffffff, 	32, 1.0},
		{0xaaaaaaaa, 	32, -((double)0x55555556/((1u<<(32-1))-1))},
		{0x55555555, 	32, (double)0x55555555/((1u<<(32-1))-1)},
		{0x9,			 4, -1.0},
		{0x7,			 4, 1.0},
		{0xa,		 	 4, -((double)0x6/((1u<<(4-1))-1))},
		{0x5,		 	 4, (double)0x5/((1u<<(4-1))-1)}
		};

	UnsignedS Value;
	UnsignedS uValue;
	UnsignedS Bits;
	FloatS result;
	double dresult;
	FloatS ScaleFactor(100.0);

	// ScaleFactor is default: 1.0
	for (int i = 0; i < 18; ++i)
		{
		Value = compare[i].ivalue;
		uValue = compare[i].ivalue;
		Bits = compare[i].bits;

		//Test FractionalToFloat for IntS
		result = CONV.FractionalToFloat(Value, Bits);
		dresult = result;
		CHECK_CLOSE(compare[i].dvalue, dresult, 0.000001);

		//Test FractionalToFloat for UnsignedS
		result = CONV.FractionalToFloat(uValue, Bits);
		dresult = result;
		CHECK_CLOSE(compare[i].dvalue, dresult, 0.000001);
		}

	// ScaleFactor is 100.0
	for (int i = 0; i < 18; ++i)
		{
		Value = compare[i].ivalue;
		uValue = compare[i].ivalue;
		Bits = compare[i].bits;

		//Test FractionalToFloat for IntS
		result = CONV.FractionalToFloat(Value, Bits, ScaleFactor);
		dresult = result;
		CHECK_CLOSE(compare[i].dvalue * 100, dresult, 0.000001);

		//Test FractionalToFloat for UnsignedS
		result = CONV.FractionalToFloat(uValue, Bits, ScaleFactor);
		dresult = result;
		CHECK_CLOSE(compare[i].dvalue * 100, dresult, 0.000001);
		}

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
	}


/////////////////////////////////
//       Data arrays
/////////////////////////////////

// 32 bits
const unsigned  Fract_Value_32 [4] = {0x80000001, 0x7fffffff, 0xaaaaaaaa, 0x55555555};
const double    Float_Value_32 [4] = {-1.0, 1.0, -((double)0x55555556/0x7fffffff), (double)0x55555555/0x7fffffff};
#define         FRACT_VALUE_32_SIZE 4

// 4 bits
const int    Fract_Value_4 [4] = {9, 7, 10, 5};
const double Float_Value_4 [4] = {-1.0, 1.0, -((double)6/7), (double)5/7};
#define      FRACT_VALUE_4_SIZE 4

// 16 bits
const int    Fract_Value_16 [9] = {0x8001, 0xaaaa, 0xcccc, 0xeeee, 0x0000, 0x2222, 0x4444, 0x6666, 0x7fff};
const double Float_Value_16 [9] = {-1.0, -((double)0x5556/0x7fff), -((double)0x3334/0x7fff), -((double)0x1112/0x7fff), 0.0,
					               (double)0x2222/0x7fff, (double)0x4444/0x7fff, (double)0x6666/0x7fff, 1.0};
#define      FRACT_VALUE_16_SIZE 9

TEST(FractToFloat_Test_IntS1D_UnsignedS1D)
    {
    IntS1D Value(ARRAY_SIZE_3);
    UnsignedS1D uValue(ARRAY_SIZE_3);
    FloatS1D result (ARRAY_SIZE_3);
    FloatS1D exp_result (ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_S1D(Value, exp_result, Fract_Value_32, Float_Value_32, FRACT_VALUE_32_SIZE);
    Init_SV_S1D(uValue, Fract_Value_32, FRACT_VALUE_32_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 32);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 32);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_S1D(Value, exp_result, Fract_Value_4, Float_Value_4, FRACT_VALUE_4_SIZE);
    Init_SV_S1D(uValue, Fract_Value_4, FRACT_VALUE_4_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 4);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 4);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_S1D(Value, exp_result, Fract_Value_16, Float_Value_16, FRACT_VALUE_16_SIZE);
    Init_SV_S1D(uValue, Fract_Value_16, FRACT_VALUE_16_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is 100.0
	for (int iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
		exp_result[iloop] *= 100.0;
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16, ScaleFactor);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16, ScaleFactor);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
    }


TEST(FractToFloat_Test_IntS2D_UnsignedS2D)
    {
    IntS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedS2D uValue(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D result (ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D exp_result (ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	int iloop, iloop2;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_S2D(Value, exp_result, Fract_Value_32, Float_Value_32, FRACT_VALUE_32_SIZE);
    Init_SV_S2D(uValue, Fract_Value_32, FRACT_VALUE_32_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_S2D(Value, exp_result, Fract_Value_4, Float_Value_4, FRACT_VALUE_4_SIZE);
    Init_SV_S2D(uValue, Fract_Value_4, FRACT_VALUE_4_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_S2D(Value, exp_result, Fract_Value_16, Float_Value_16, FRACT_VALUE_16_SIZE);
    Init_SV_S2D(uValue, Fract_Value_16, FRACT_VALUE_16_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is 100.0
		//Test FractionalToFloat for IntS1D
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    	for (int iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    		exp_result[iloop2][iloop] *= 100.0;
    result = CONV.FractionalToFloat(Value, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
    }


#ifdef ENABLE_3D
TEST(FractToFloat_Test_IntS3D_UnsignedS3D)
    {
    IntS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedS3D uValue(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D result (ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D exp_result (ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	int iloop, iloop2, iloop3;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_S3D(Value, exp_result, Fract_Value_32, Float_Value_32, FRACT_VALUE_32_SIZE);
    Init_SV_S3D(uValue, Fract_Value_32, FRACT_VALUE_32_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 32);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 32);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_S3D(Value, exp_result, Fract_Value_4, Float_Value_4, FRACT_VALUE_4_SIZE);
    Init_SV_S3D(uValue, Fract_Value_4, FRACT_VALUE_4_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_S3D(Value, exp_result, Fract_Value_16, Float_Value_16, FRACT_VALUE_16_SIZE);
    Init_SV_S3D(uValue, Fract_Value_16, FRACT_VALUE_16_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is 100.0
		//Test FractionalToFloat for IntS1D
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    			exp_result[iloop3][iloop2][iloop] *= 100.0;
    result = CONV.FractionalToFloat(Value, 16, ScaleFactor);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16, ScaleFactor);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
    }
#endif


TEST(FractToFloat_Test_IntM_UnsignedM)
    {
    IntM Value;
    UnsignedM uValue;
    FloatM result;
    FloatM exp_result;
	FloatS ScaleFactor(100.0);

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M(Value, exp_result, Fract_Value_32, Float_Value_32, FRACT_VALUE_32_SIZE);
    Init_SV_M(uValue, Fract_Value_32, FRACT_VALUE_32_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 32);
    CHECK_CLOSE(exp_result, result, 0.00001);
    	//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 32);
    CHECK_CLOSE(exp_result, result, 0.00001);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M(Value, exp_result, Fract_Value_4, Float_Value_4, FRACT_VALUE_4_SIZE);
    Init_SV_M(uValue, Fract_Value_4, FRACT_VALUE_4_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 4);
    CHECK_CLOSE(exp_result, result, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 4);
	CHECK_CLOSE(exp_result, result, 0.00001);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M(Value, exp_result, Fract_Value_16, Float_Value_16, FRACT_VALUE_16_SIZE);
    Init_SV_M(uValue, Fract_Value_16, FRACT_VALUE_16_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16);
    CHECK_CLOSE(exp_result, result, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16);
	CHECK_CLOSE(exp_result, result, 0.00001);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		exp_result[*si1] *= 100.0;
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16, ScaleFactor);
    CHECK_CLOSE(exp_result, result, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16, ScaleFactor);
	CHECK_CLOSE(exp_result, result, 0.00001);

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
    }


TEST(FractToFloat_Test_IntM1D_UnsignedM1D)
    {
    IntM1D Value(ARRAY_SIZE_3);
    UnsignedM1D uValue(ARRAY_SIZE_3);
    FloatM1D result (ARRAY_SIZE_3);
    FloatM1D exp_result (ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M1D(Value, exp_result, Fract_Value_32, Float_Value_32, FRACT_VALUE_32_SIZE);
    Init_SV_M1D(uValue, Fract_Value_32, FRACT_VALUE_32_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 32);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 32);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M1D(Value, exp_result, Fract_Value_4, Float_Value_4, FRACT_VALUE_4_SIZE);
    Init_SV_M1D(uValue, Fract_Value_4, FRACT_VALUE_4_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 4);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 4);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M1D(Value, exp_result, Fract_Value_16, Float_Value_16, FRACT_VALUE_16_SIZE);
    Init_SV_M1D(uValue, Fract_Value_16, FRACT_VALUE_16_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (int iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    		exp_result[*si1][iloop] *= 100.0;
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16, ScaleFactor);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16, ScaleFactor);
	CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.00001);

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
    }


TEST(FractToFloat_Test_IntM2D_UnsignedM2D)
    {
    IntM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM2D uValue(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D result (ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D exp_result (ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	int iloop, iloop2;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M2D(Value, exp_result, Fract_Value_32, Float_Value_32, FRACT_VALUE_32_SIZE);
    Init_SV_M2D(uValue, Fract_Value_32, FRACT_VALUE_32_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M2D(Value, exp_result, Fract_Value_4, Float_Value_4, FRACT_VALUE_4_SIZE);
    Init_SV_M2D(uValue, Fract_Value_4, FRACT_VALUE_4_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M2D(Value, exp_result, Fract_Value_16, Float_Value_16, FRACT_VALUE_16_SIZE);
    Init_SV_M2D(uValue, Fract_Value_16, FRACT_VALUE_16_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    			exp_result[*si1][iloop2][iloop] *= 100.0;
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.00001);

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
    }


#ifdef ENABLE_3D
TEST(FractToFloat_Test_IntM3D_UnsignedM3D)
    {
    IntM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM3D uValue(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D result (ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D exp_result (ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	int iloop, iloop2, iloop3;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M3D(Value, exp_result, Fract_Value_32, Float_Value_32, FRACT_VALUE_32_SIZE);
    Init_SV_M3D(uValue, Fract_Value_32, FRACT_VALUE_32_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 32);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 32);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M3D(Value, exp_result, Fract_Value_4, Float_Value_4, FRACT_VALUE_4_SIZE);
    Init_SV_M3D(uValue, Fract_Value_4, FRACT_VALUE_4_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M3D(Value, exp_result, Fract_Value_16, Float_Value_16, FRACT_VALUE_16_SIZE);
    Init_SV_M3D(uValue, Fract_Value_16, FRACT_VALUE_16_SIZE);
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
        	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
        			exp_result[*si1][iloop3][iloop2][iloop] *= 100.0;
		//Test FractionalToFloat for IntS1D
    result = CONV.FractionalToFloat(Value, 16, ScaleFactor);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
		//Test FractionalToFloat for UnsignedS1D
    result = CONV.FractionalToFloat(uValue, 16, ScaleFactor);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.00001);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
        	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
					CHECK_CLOSE(exp_result[*si1][iloop3][iloop2][iloop] * 100, result[*si1][iloop3][iloop2][iloop], 0.00001);

	// Checking bits values out of range
		//Test FractionalToFloat for IntS
	result = CONV.FractionalToFloat(Value, 3);
	result = CONV.FractionalToFloat(Value, 33);
		//Test FractionalToFloat for UnsignedS
	result = CONV.FractionalToFloat(uValue, 3);
	result = CONV.FractionalToFloat(uValue, 33);
    }
#endif


//##############################################################################
//#############  Float To Fractional Int/Unsigned  #############################
//##############################################################################

TEST(FloatToFract_Test_IntS_UnsinedS)
    {
    unsigned int ivalue[18] = {0x8000, 0x0a00, 0x30000, 0x380, 0, 0x0020, 0x00100000, 0x00600000, 0x2000000, 0x1ffffff,
					  0x80000000, 0x7fffffff, 0xc0000000, 0x20000000, 8, 7, 0xe, 4};
    double dvalue[18] = {-1.0, -0.75, -0.5, -0.25, 0.0, 0.25, 0.50, 0.75, -1.0, 1.0, -1.0, 1.0, -0.5, 0.25, -1.0, 1.0, -0.25, 0.5};
    int nbits[18] = {16, 12, 18, 10, 20, 8, 22, 24, 26, 26, 32, 32, 32, 32, 4, 4, 4, 4};

    FloatS Value;
	UnsignedS result;
	UnsignedS uresult;
	UnsignedS Bits;
	FloatS ScaleFactor(100.0);
    int iresult;

	// ScaleFactor is default: 1.0
	for (int iloop = 0; iloop < 18; iloop++)
        {
        Value = dvalue[iloop];
        Bits = nbits[iloop];

		//Test FloatToFractionalInt
        result = CONV.FloatToFractionalInt(Value, Bits);
        iresult = result;
		CHECK_EQUAL(ivalue[iloop], iresult);

		//Test FloatToFractionalUnsigned
        uresult = CONV.FloatToFractionalUnsigned(Value, Bits);
        iresult = (int)uresult;
		CHECK_EQUAL(ivalue[iloop], iresult);
		}

	// ScaleFactor is 100.0
	for (int iloop = 0; iloop < 18; iloop++)
		{
		Value = dvalue[iloop] * 100.0;
        Bits = nbits[iloop];

		//Test FloatToFractionalInt
        result = CONV.FloatToFractionalInt(Value, Bits, ScaleFactor);
        iresult = result;
		CHECK_EQUAL(ivalue[iloop], iresult);

		//Test FloatToFractionalUnsigned
        uresult = CONV.FloatToFractionalUnsigned(Value, Bits, ScaleFactor);
        iresult = (int)uresult;
		CHECK_EQUAL(ivalue[iloop], iresult);
		}

	// Checking bits values out of range
		//Test FloatToFractionalInt
	result = CONV.FloatToFractionalInt(Value, 3);
	result = CONV.FloatToFractionalInt(Value, 33);
		//Test FloatToFractionalUnsigned
	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

	// Checking values out of range
	Value = 1.001;
	result = CONV.FloatToFractionalInt(Value, 16);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16); 	//Test FloatToFractionalUnsigned
	Value = -1.001;
	result = CONV.FloatToFractionalInt(Value, 16);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16); 	//Test FloatToFractionalUnsigned
	Value = 100.001;
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
	Value = -100.001;
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
    }


/////////////////////////////////
//       Data arrays
/////////////////////////////////

// 32 bits
const unsigned int  Fract_Value_32_Rev [4] = {0x80000000, 0x7fffffff, 0xaaaaaaaa, 0x55555555};
const double        Float_Value_32_Rev [4] = {-1.0, 1.0, -((double)0x55555556/0x80000000), (double)0x55555555/0x80000000};
#define             FRACT_VALUE_32_SIZE_REV 4

// 4 bits
const int    Fract_Value_4_Rev [4] = {8, 7, 10, 5};
const double Float_Value_4_Rev [4] = {-1.0, 1.0, -((double)6/8), (double)5/8};
#define      FRACT_VALUE_4_SIZE_REV 4

// 16 bits
const int    Fract_Value_16_Rev [9] = {0x8000, 0xaaaa, 0xcccc, 0xeeee, 0x0000, 0x2222, 0x4444, 0x6666, 0x7fff};
const double Float_Value_16_Rev [9] = {-1.0, -((double)0x5556/0x8000), -((double)0x3334/0x8000), -((double)0x1112/0x8000), 0.0,
					               (double)0x2222/0x8000, (double)0x4444/0x8000, (double)0x6666/0x8000, 1.0};
#define      FRACT_VALUE_16_SIZE_REV 9


TEST(FloatToFract_Test_IntS1D_UnsinedS1D)
    {
	FloatS1D Value(ARRAY_SIZE_3);
    IntS1D result(ARRAY_SIZE_3);
    UnsignedS1D uresult(ARRAY_SIZE_3);
    IntS1D exp_result(ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_S1D(Value, exp_result, Float_Value_32_Rev, Fract_Value_32_Rev, FRACT_VALUE_32_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 32);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 32);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_S1D(Value, exp_result, Float_Value_4_Rev, Fract_Value_4_Rev, FRACT_VALUE_4_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 4);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 4);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_S1D(Value, exp_result, Float_Value_16_Rev, Fract_Value_16_Rev, FRACT_VALUE_16_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is 100.0
	for (int iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
		Value[iloop] *= 100.0;
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

	// Checking bits values out of range
		//Test FloatToFractionalInt
	result = CONV.FloatToFractionalInt(Value, 3);
	result = CONV.FloatToFractionalInt(Value, 33);
		//Test FloatToFractionalUnsigned
	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

	// Checking values out of range
	Value[0] = 100.001;
	Value[2] = -100.001;
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
    }


TEST(FloatToFract_Test_IntS2D_UnsinedS2D)
    {
	FloatS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedS2D uresult(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	int iloop, iloop2;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_S2D(Value, exp_result, Float_Value_32_Rev, Fract_Value_32_Rev, FRACT_VALUE_32_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_S2D(Value, exp_result, Float_Value_4_Rev, Fract_Value_4_Rev, FRACT_VALUE_4_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_S2D(Value, exp_result, Float_Value_16_Rev, Fract_Value_16_Rev, FRACT_VALUE_16_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is 100.0
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    	for (int iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    		Value[iloop2][iloop] *= 100.0;
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

	// Checking bits values out of range
		//Test FloatToFractionalInt
	result = CONV.FloatToFractionalInt(Value, 3);
	result = CONV.FloatToFractionalInt(Value, 33);
		//Test FloatToFractionalUnsigned
	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

	// Checking values out of range
	Value[0][1] = 100.001;
	Value[2][3] = -100.001;
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
    }


#ifdef ENABLE_3D
TEST(FloatToFract_Test_IntS3D_UnsinedS3D)
    {
    	FloatS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
        IntS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
        UnsignedS3D uresult(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
        IntS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    	FloatS ScaleFactor(100.0);
    	int iloop, iloop2, iloop3;

        // 32 bits, ScaleFactor is default: 1.0
        Init_SV_S3D(Value, exp_result, Float_Value_32_Rev, Fract_Value_32_Rev, FRACT_VALUE_32_SIZE_REV);
    		//Test FloatToFractionalInt
        result = CONV.FloatToFractionalInt(Value, 32);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    		//Test FloatToFractionalUnsigned
        uresult = CONV.FloatToFractionalUnsigned(Value, 32);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

        // 4 bits, ScaleFactor is default: 1.0
        Init_SV_S3D(Value, exp_result, Float_Value_4_Rev, Fract_Value_4_Rev, FRACT_VALUE_4_SIZE_REV);
    		//Test FloatToFractionalInt
        result = CONV.FloatToFractionalInt(Value, 4);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    		//Test FloatToFractionalUnsigned
        uresult = CONV.FloatToFractionalUnsigned(Value, 4);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

        // 16 bits, ScaleFactor is default: 1.0
        Init_SV_S3D(Value, exp_result, Float_Value_16_Rev, Fract_Value_16_Rev, FRACT_VALUE_16_SIZE_REV);
    		//Test FloatToFractionalInt
        result = CONV.FloatToFractionalInt(Value, 16);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    		//Test FloatToFractionalUnsigned
        uresult = CONV.FloatToFractionalUnsigned(Value, 16);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

        // 16 bits, ScaleFactor is 100.0
        for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
        	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        		for (int iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
        			Value[iloop3][iloop2][iloop] *= 100.0;
    		//Test FloatToFractionalInt
        result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
    		//Test FloatToFractionalUnsigned
        uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
        	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    	// Checking bits values out of range
    		//Test FloatToFractionalInt
    	result = CONV.FloatToFractionalInt(Value, 3);
    	result = CONV.FloatToFractionalInt(Value, 33);
    		//Test FloatToFractionalUnsigned
    	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
    	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

    	// Checking values out of range
    	Value[0][1][2] = 100.001;
    	Value[1][2][3] = -100.001;
    	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
    	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
    }
#endif


TEST(FloatToFract_Test_IntM_UnsinedM)
{
	FloatM Value;
    IntM result;
    UnsignedM uresult;
    IntM exp_result;
	FloatS ScaleFactor(100.0);
	double fvalue;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M(Value, exp_result, Float_Value_32_Rev, Fract_Value_32_Rev, FRACT_VALUE_32_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 32);
    CHECK_EQUAL(exp_result, result);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 32);
    CHECK_EQUAL(exp_result, uresult);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M(Value, exp_result, Float_Value_4_Rev, Fract_Value_4_Rev, FRACT_VALUE_4_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 4);
    CHECK_EQUAL(exp_result, result);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 4);
    CHECK_EQUAL(exp_result, uresult);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M(Value, exp_result, Float_Value_16_Rev, Fract_Value_16_Rev, FRACT_VALUE_16_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16);
    CHECK_EQUAL(exp_result, result);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16);
    CHECK_EQUAL(exp_result, uresult);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		Value[*si1] *= 100.0;
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);
    CHECK_EQUAL(exp_result, result);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);
    CHECK_EQUAL(exp_result, uresult);

	// Checking bits values out of range
		//Test FloatToFractionalInt
	result = CONV.FloatToFractionalInt(Value, 3);
	result = CONV.FloatToFractionalInt(Value, 33);
		//Test FloatToFractionalUnsigned
	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

	// Checking values out of range
   	SiteIter si1 = ActiveSites.Begin();
   	if (!si1.End())
		{
   		fvalue = Value[*si1];
   		Value[*si1] = 100.001;
   		result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
   		uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
   		Value[*si1] = fvalue;
   		++si1;
   		if (!si1.End())
   			Value[*si1] = -100.001;
		}
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
}


TEST(FloatToFract_Test_IntM1D_UnsinedM1D)
{
	FloatM1D Value(ARRAY_SIZE_3);
    IntM1D result(ARRAY_SIZE_3);
    UnsignedM1D uresult(ARRAY_SIZE_3);
    IntM1D exp_result(ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	double fvalue;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M1D(Value, exp_result, Float_Value_32_Rev, Fract_Value_32_Rev, FRACT_VALUE_32_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 32);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 32);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M1D(Value, exp_result, Float_Value_4_Rev, Fract_Value_4_Rev, FRACT_VALUE_4_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 4);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 4);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M1D(Value, exp_result, Float_Value_16_Rev, Fract_Value_16_Rev, FRACT_VALUE_16_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (int iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    		Value[*si1][iloop] *= 100.0;
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);
    CHECK_ARRAY_EQUAL(exp_result, result, ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);
    CHECK_ARRAY_EQUAL(exp_result, uresult, ARRAY_SIZE_3);

	// Checking bits values out of range
		//Test FloatToFractionalInt
	result = CONV.FloatToFractionalInt(Value, 3);
	result = CONV.FloatToFractionalInt(Value, 33);
		//Test FloatToFractionalUnsigned
	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

	// Checking values out of range
   	SiteIter si1 = ActiveSites.Begin();
   	if (!si1.End())
		{
   		fvalue = Value[*si1][1];
   		Value[*si1][1] = 100.001;
   		result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
   		uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
   		Value[*si1][1] = fvalue;
   		++si1;
   		if (!si1.End())
   			Value[*si1][2] = -100.001;
		}
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
}


TEST(FloatToFract_Test_IntM2D_UnsinedM2D)
{
	FloatM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM2D uresult(ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	int iloop, iloop2;
	double fvalue;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M2D(Value, exp_result, Float_Value_32_Rev, Fract_Value_32_Rev, FRACT_VALUE_32_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 32);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M2D(Value, exp_result, Float_Value_4_Rev, Fract_Value_4_Rev, FRACT_VALUE_4_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M2D(Value, exp_result, Float_Value_16_Rev, Fract_Value_16_Rev, FRACT_VALUE_16_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    			Value[*si1][iloop2][iloop] *= 100.0;
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(exp_result[iloop], result[iloop], ARRAY_SIZE_3);

	// Checking bits values out of range
		//Test FloatToFractionalInt
	result = CONV.FloatToFractionalInt(Value, 3);
	result = CONV.FloatToFractionalInt(Value, 33);
		//Test FloatToFractionalUnsigned
	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

	// Checking values out of range
   	SiteIter si1 = ActiveSites.Begin();
   	if (!si1.End())
		{
   		fvalue = Value[*si1][1][2];
   		Value[*si1][1][2] = 100.001;
   		result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
   		uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
   		Value[*si1][1][2] = fvalue;
   		++si1;
   		if (!si1.End())
   			Value[*si1][2][3] = -100.001;
		}
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
}


#ifdef ENABLE_3D
TEST(FloatToFract_Test_IntM2D_UnsinedM3D)
{
	FloatM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    UnsignedM3D uresult(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    IntM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS ScaleFactor(100.0);
	int iloop, iloop2, iloop3;
	double fvalue;

    // 32 bits, ScaleFactor is default: 1.0
    Init_SV_M3D(Value, exp_result, Float_Value_32_Rev, Fract_Value_32_Rev, FRACT_VALUE_32_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 32);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 32);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    // 4 bits, ScaleFactor is default: 1.0
    Init_SV_M3D(Value, exp_result, Float_Value_4_Rev, Fract_Value_4_Rev, FRACT_VALUE_4_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is default: 1.0
    Init_SV_M3D(Value, exp_result, Float_Value_16_Rev, Fract_Value_16_Rev, FRACT_VALUE_16_SIZE_REV);
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

    // 16 bits, ScaleFactor is 100.0
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
        	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
        			Value[*si1][iloop3][iloop2][iloop] *= 100.0;
		//Test FloatToFractionalInt
    result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);
		//Test FloatToFractionalUnsigned
    uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        	CHECK_ARRAY_EQUAL(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3);

	// Checking bits values out of range
		//Test FloatToFractionalInt
	result = CONV.FloatToFractionalInt(Value, 3);
	result = CONV.FloatToFractionalInt(Value, 33);
		//Test FloatToFractionalUnsigned
	uresult = CONV.FloatToFractionalUnsigned(Value, 3);
	uresult = CONV.FloatToFractionalUnsigned(Value, 33);

	// Checking values out of range
   	SiteIter si1 = ActiveSites.Begin();
   	if (!si1.End())
		{
   		fvalue = Value[*si1][1][2][3];
   		Value[*si1][1][2][3] = 100.001;
   		result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
   		uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
   		Value[*si1][1][2][3] = fvalue;
   		++si1;
   		if (!si1.End())
   			Value[*si1][2][3][4] = -100.001;
		}
	result = CONV.FloatToFractionalInt(Value, 16, ScaleFactor);			//Test FloatToFractionalInt
	uresult = CONV.FloatToFractionalUnsigned(Value, 16, ScaleFactor);	//Test FloatToFractionalUnsigned
}
#endif


//##############################################################################
//#########     Cartesian to Polar            ##################################
//##############################################################################

/////////////////////////////////
//         Constants
/////////////////////////////////

#define X_VAL_0			0.0
#define X_VAL_1			1.0
#define X_VAL_2			-1.0
#define X_VAL_3			1.0
#define X_VAL_4			-1.0
#define X_VAL_5			100.0
#define X_VAL_6			-15
#define X_VAL_7			111.111
#define X_VAL_8			-9999
#define X_VAL_9			0.77777

#define Y_VAL_0			0.0
#define Y_VAL_1			1.0
#define Y_VAL_2			1.0
#define Y_VAL_3			-1.0
#define Y_VAL_4			-1.0
#define Y_VAL_5			500
#define Y_VAL_6			95
#define Y_VAL_7			-222.222
#define Y_VAL_8			-3333
#define Y_VAL_9			0.11111

#define MAGN_VAL_0		0.0
#define MAGN_VAL_1		sqrt(X_VAL_1 * X_VAL_1 + Y_VAL_1 * Y_VAL_1)
#define MAGN_VAL_2		sqrt(X_VAL_2 * X_VAL_2 + Y_VAL_2 * Y_VAL_2)
#define MAGN_VAL_3		sqrt(X_VAL_3 * X_VAL_3 + Y_VAL_3 * Y_VAL_3)
#define MAGN_VAL_4		sqrt(X_VAL_4 * X_VAL_4 + Y_VAL_4 * Y_VAL_4)
#define MAGN_VAL_5		sqrt(X_VAL_5 * X_VAL_5 + Y_VAL_5 * Y_VAL_5)
#define MAGN_VAL_6		sqrt(X_VAL_6 * X_VAL_6 + Y_VAL_6 * Y_VAL_6)
#define MAGN_VAL_7		sqrt(X_VAL_7 * X_VAL_7 + Y_VAL_7 * Y_VAL_7)
#define MAGN_VAL_8		sqrt(X_VAL_8 * X_VAL_8 + Y_VAL_8 * Y_VAL_8)
#define MAGN_VAL_9		sqrt(X_VAL_9 * X_VAL_9 + Y_VAL_9 * Y_VAL_9)

#define ANGLE_VAL_0		0.0
#define ANGLE_VAL_1		atan2(Y_VAL_1, X_VAL_1)
#define ANGLE_VAL_2		atan2(Y_VAL_2, X_VAL_2)
#define ANGLE_VAL_3		atan2(Y_VAL_3, X_VAL_3)
#define ANGLE_VAL_4		atan2(Y_VAL_4, X_VAL_4)
#define ANGLE_VAL_5		atan2(Y_VAL_5, X_VAL_5)
#define ANGLE_VAL_6		atan2(Y_VAL_6, X_VAL_6)
#define ANGLE_VAL_7		atan2(Y_VAL_7, X_VAL_7)
#define ANGLE_VAL_8		atan2(Y_VAL_8, X_VAL_8)
#define ANGLE_VAL_9		atan2(Y_VAL_9, X_VAL_9)

#define RAD_TO_DEG		(180.0 / M_PI)

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const double X_Value [10] = {X_VAL_0, X_VAL_1, X_VAL_2, X_VAL_3, X_VAL_4, X_VAL_5, X_VAL_6, X_VAL_7, X_VAL_8, X_VAL_9};
const double Y_Value [10] = {Y_VAL_0, Y_VAL_1, Y_VAL_2, Y_VAL_3, Y_VAL_4, Y_VAL_5, Y_VAL_6, Y_VAL_7, Y_VAL_8, Y_VAL_9};
const double Magn_Value [10] = {MAGN_VAL_0, MAGN_VAL_1, MAGN_VAL_2, MAGN_VAL_3, MAGN_VAL_4, MAGN_VAL_5, MAGN_VAL_6, MAGN_VAL_7, MAGN_VAL_8, MAGN_VAL_9};
const double Angle_Value [10] = {ANGLE_VAL_0, ANGLE_VAL_1, ANGLE_VAL_2, ANGLE_VAL_3, ANGLE_VAL_4, ANGLE_VAL_5, ANGLE_VAL_6, ANGLE_VAL_7, ANGLE_VAL_8, ANGLE_VAL_9};
#define CART_TO_POLAR_SIZE 10


TEST(CartesianToPolarTestS1D)
    {
    FloatS1D Value(CART_TO_POLAR_SIZE * 2);
    FloatS1D Result(CART_TO_POLAR_SIZE * 2);
    FloatS1D Exp_result(CART_TO_POLAR_SIZE * 2);
    FloatS1D Exp_resultD(CART_TO_POLAR_SIZE * 2);
    int iloop;

    for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
		{
    	Value[iloop*2] = X_Value[iloop];
    	Value[iloop*2+1] = Y_Value[iloop];
    	Exp_result[iloop*2] = Magn_Value[iloop];
    	Exp_result[iloop*2+1] = Angle_Value[iloop];
    	Exp_resultD[iloop*2] = Magn_Value[iloop];
    	Exp_resultD[iloop*2+1] = Angle_Value[iloop] * RAD_TO_DEG;
		}

    // Check default unit: degree
    Result = CONV.CartesianToPolar(Value);
    CHECK_ARRAY_CLOSE(Exp_resultD, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check radian unit
    Result = CONV.CartesianToPolar(Value, UNITS_RADIANS);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check degree unit
    Result = CONV.CartesianToPolar(Value, UNITS_DEGREES);
    CHECK_ARRAY_CLOSE(Exp_resultD, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check array dimension error: odd dimension
    FloatS1D wrongDimensArray(15);
    CONV.CartesianToPolar(wrongDimensArray);
    }


TEST(CartesianToPolarTestS2D)
    {
    FloatS2D Value(2, CART_TO_POLAR_SIZE);
    FloatS2D Result(2, CART_TO_POLAR_SIZE);
    FloatS2D Exp_result(2, CART_TO_POLAR_SIZE);
    FloatS2D Exp_resultD(2, CART_TO_POLAR_SIZE);
    int iloop;

    for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
		{
    	Value[0][iloop] = X_Value[iloop];
    	Value[1][iloop] = Y_Value[iloop];
    	Exp_result[0][iloop] = Magn_Value[iloop];
    	Exp_result[1][iloop] = Angle_Value[iloop];
    	Exp_resultD[0][iloop] = Magn_Value[iloop];
    	Exp_resultD[1][iloop] = Angle_Value[iloop] * RAD_TO_DEG;
		}

    // Check default unit: degree
    Result = CONV.CartesianToPolar(Value);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_resultD[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check radian unit
    Result = CONV.CartesianToPolar(Value, UNITS_RADIANS);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check degree unit
    Result = CONV.CartesianToPolar(Value, UNITS_DEGREES);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_resultD[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check array dimension error: dim2 != 2
    FloatS2D wrongDimensArray(4, CART_TO_POLAR_SIZE);
    CONV.CartesianToPolar(wrongDimensArray);
    }


TEST(CartesianToPolarTestM1D)
    {
    FloatM1D Value(CART_TO_POLAR_SIZE * 2);
    FloatM1D Result(CART_TO_POLAR_SIZE * 2);
    FloatM1D Exp_result(CART_TO_POLAR_SIZE * 2);
    FloatM1D Exp_resultD(CART_TO_POLAR_SIZE * 2);
    int iloop;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
			{
    		Value[*si1][iloop*2] = X_Value[iloop];
    		Value[*si1][iloop*2+1] = Y_Value[iloop];
    		Exp_result[*si1][iloop*2] = Magn_Value[iloop];
    		Exp_result[*si1][iloop*2+1] = Angle_Value[iloop];
    		Exp_resultD[*si1][iloop*2] = Magn_Value[iloop];
    		Exp_resultD[*si1][iloop*2+1] = Angle_Value[iloop] * RAD_TO_DEG;
			}

    // Check default unit: degree
    Result = CONV.CartesianToPolar(Value);
    CHECK_ARRAY_CLOSE(Exp_resultD, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check radian unit
    Result = CONV.CartesianToPolar(Value, UNITS_RADIANS);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check degree unit
    Result = CONV.CartesianToPolar(Value, UNITS_DEGREES);
    CHECK_ARRAY_CLOSE(Exp_resultD, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check array dimension error: odd dimension
    FloatM1D wrongDimensArray(15);
    CONV.CartesianToPolar(wrongDimensArray);
    }


TEST(CartesianToPolarTestM2D)
    {
    FloatM2D Value(2, CART_TO_POLAR_SIZE);
    FloatM2D Result(2, CART_TO_POLAR_SIZE);
    FloatM2D Exp_result(2, CART_TO_POLAR_SIZE);
    FloatM2D Exp_resultD(2, CART_TO_POLAR_SIZE);
    int iloop;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
			{
    		Value[*si1][0][iloop] = X_Value[iloop];
    		Value[*si1][1][iloop] = Y_Value[iloop];
    		Exp_result[*si1][0][iloop] = Magn_Value[iloop];
    		Exp_result[*si1][1][iloop] = Angle_Value[iloop];
    		Exp_resultD[*si1][0][iloop] = Magn_Value[iloop];
    		Exp_resultD[*si1][1][iloop] = Angle_Value[iloop] * RAD_TO_DEG;
			}

    // Check default unit: degree
    Result = CONV.CartesianToPolar(Value);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_resultD[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check radian unit
    Result = CONV.CartesianToPolar(Value, UNITS_RADIANS);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check degree unit
    Result = CONV.CartesianToPolar(Value, UNITS_DEGREES);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_resultD[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check array dimension error: dim2 != 2
    FloatM2D wrongDimensArray(4, CART_TO_POLAR_SIZE);
    CONV.CartesianToPolar(wrongDimensArray);
    }


//##############################################################################
//#########      Polar to Cartesian           ##################################
//##############################################################################

TEST(PolarToCartesianTestS1D)
    {
    FloatS1D Value(CART_TO_POLAR_SIZE * 2);
    FloatS1D ValueD(CART_TO_POLAR_SIZE * 2);
    FloatS1D Result(CART_TO_POLAR_SIZE * 2);
    FloatS1D Exp_result(CART_TO_POLAR_SIZE * 2);
    int iloop;

    for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
		{
    	Value[iloop*2] = Magn_Value[iloop];
    	Value[iloop*2+1] = Angle_Value[iloop];
    	ValueD[iloop*2] = Magn_Value[iloop];
    	ValueD[iloop*2+1] = Angle_Value[iloop] * RAD_TO_DEG;
    	Exp_result[iloop*2] = X_Value[iloop];
    	Exp_result[iloop*2+1] = Y_Value[iloop];
		}

    // Check default unit: degree
    Result = CONV.PolarToCartesian(ValueD);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check radian unit
    Result = CONV.PolarToCartesian(Value, UNITS_RADIANS);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check degree unit
    Result = CONV.PolarToCartesian(ValueD, UNITS_DEGREES);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check array dimension error: odd dimension
    FloatS1D wrongDimensArray(15);
    CONV.PolarToCartesian(wrongDimensArray);
    }


TEST(PolarToCartesianTestS2D)
    {
    FloatS2D Value(2, CART_TO_POLAR_SIZE);
    FloatS2D ValueD(2, CART_TO_POLAR_SIZE);
    FloatS2D Result(2, CART_TO_POLAR_SIZE);
    FloatS2D Exp_result(2, CART_TO_POLAR_SIZE);
    int iloop;

    for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
		{
    	Value[0][iloop] = Magn_Value[iloop];
    	Value[1][iloop] = Angle_Value[iloop];
    	ValueD[0][iloop] = Magn_Value[iloop];
    	ValueD[1][iloop] = Angle_Value[iloop] * RAD_TO_DEG;
    	Exp_result[0][iloop] = X_Value[iloop];
    	Exp_result[1][iloop] = Y_Value[iloop];
		}

    // Check default unit: degree
    Result = CONV.PolarToCartesian(ValueD);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check radian unit
    Result = CONV.PolarToCartesian(Value, UNITS_RADIANS);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check degree unit
    Result = CONV.PolarToCartesian(ValueD, UNITS_DEGREES);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check array dimension error: dim2 != 2
    FloatS2D wrongDimensArray(4, CART_TO_POLAR_SIZE);
    CONV.PolarToCartesian(wrongDimensArray);
    }


TEST(PolarToCartesianTestM1D)
    {
    FloatM1D Value(CART_TO_POLAR_SIZE * 2);
    FloatM1D ValueD(CART_TO_POLAR_SIZE * 2);
    FloatM1D Result(CART_TO_POLAR_SIZE * 2);
    FloatM1D Exp_result(CART_TO_POLAR_SIZE * 2);
    int iloop;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
			{
    		Value[*si1][iloop*2] = Magn_Value[iloop];
    		Value[*si1][iloop*2+1] = Angle_Value[iloop];
    		ValueD[*si1][iloop*2] = Magn_Value[iloop];
    		ValueD[*si1][iloop*2+1] = Angle_Value[iloop] * RAD_TO_DEG;
    		Exp_result[*si1][iloop*2] = X_Value[iloop];
    		Exp_result[*si1][iloop*2+1] = Y_Value[iloop];
			}

    // Check default unit: degree
    Result = CONV.PolarToCartesian(ValueD);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check radian unit
    Result = CONV.PolarToCartesian(Value, UNITS_RADIANS);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check degree unit
    Result = CONV.PolarToCartesian(ValueD, UNITS_DEGREES);
    CHECK_ARRAY_CLOSE(Exp_result, Result, CART_TO_POLAR_SIZE * 2, 0.00001);

    // Check array dimension error: odd dimension
    FloatM1D wrongDimensArray(15);
    CONV.PolarToCartesian(wrongDimensArray);
    }


TEST(PolarToCartesianTestM2D)
    {
    FloatM2D Value(2, CART_TO_POLAR_SIZE);
    FloatM2D ValueD(2, CART_TO_POLAR_SIZE);
    FloatM2D Result(2, CART_TO_POLAR_SIZE);
    FloatM2D Exp_result(2, CART_TO_POLAR_SIZE);
    int iloop, iloop2;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    	for (iloop = 0; iloop < CART_TO_POLAR_SIZE; iloop++)
			{
    		Value[*si1][0][iloop] = Magn_Value[iloop];
    		Value[*si1][1][iloop] = Angle_Value[iloop];
    		ValueD[*si1][0][iloop] = Magn_Value[iloop];
    		ValueD[*si1][1][iloop] = Angle_Value[iloop] * RAD_TO_DEG;
    		Exp_result[*si1][0][iloop] = X_Value[iloop];
    		Exp_result[*si1][1][iloop] = Y_Value[iloop];
			}

    // Check default unit: degree
    Result = CONV.PolarToCartesian(ValueD);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check radian unit
    Result = CONV.PolarToCartesian(Value, UNITS_RADIANS);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check degree unit
    Result = CONV.PolarToCartesian(ValueD, UNITS_DEGREES);
    for (iloop = 0; iloop < 2; iloop++)
    	CHECK_ARRAY_CLOSE(Exp_result[iloop], Result[iloop], CART_TO_POLAR_SIZE, 0.00001);

    // Check array dimension error: dim2 != 2
    FloatM2D wrongDimensArray(4, CART_TO_POLAR_SIZE);
    CONV.PolarToCartesian(wrongDimensArray);
    }


//##############################################################################
//#########     Array To List                 ##################################
//##############################################################################

TEST(ArrayToList_IntS1D)
    {
    IntS1D Value (ARRAY_SIZE_2, 0);
    IntSL result (ARRAY_SIZE_2, 0);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        Value[iloop] = iloop * 3;

    result = CONV.ArrayToList(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_EQUAL(iloop * 3, result[iloop]);
    }

TEST(ArrayToList_IntM1D)
    {
    IntM1D Value (ARRAY_SIZE_2, 0);
    IntML result (ARRAY_SIZE_2, 0);
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            Value[*si1][iloop] = ivalue++ * 3;

    result = CONV.ArrayToList(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            CHECK_EQUAL(ivalue++ * 3, result[*si1][iloop]);
    }


TEST(ArrayToList_UnsignedS1D)
    {
    UnsignedS1D Value (ARRAY_SIZE_2, 0);
    UnsignedSL result (ARRAY_SIZE_2, 0);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        Value[iloop] = iloop * 3;

    result = CONV.ArrayToList(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_EQUAL(iloop * 3, result[iloop]);
    }


TEST(ArrayToList_UnsignedM1D)
    {
    UnsignedM1D Value (ARRAY_SIZE_2, 0);
    UnsignedML result (ARRAY_SIZE_2, 0);
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            Value[*si1][iloop] = ivalue++ * 3;

    result = CONV.ArrayToList(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            CHECK_EQUAL(ivalue++ * 3, result[*si1][iloop]);
    }


TEST(ArrayToList_FloatS1D)
    {
    FloatS1D Value (ARRAY_SIZE_2, 0.0);
    FloatSL result (ARRAY_SIZE_2, 0.0);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        Value[iloop] = double(iloop * 3);

    result = CONV.ArrayToList(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_EQUAL(double(iloop * 3), result[iloop]);
    }


TEST(ArrayToList_FloatM1D)
    {
    FloatM1D Value (ARRAY_SIZE_2, 0.0);
    FloatML result (ARRAY_SIZE_2, 0.0);
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            Value[*si1][iloop] = double(ivalue++ * 3);

    result = CONV.ArrayToList(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            CHECK_EQUAL(double(ivalue++ * 3), result[*si1][iloop]);
    }


TEST(ArrayToList_StringS1D)
    {
    StringS1D Value (ARRAY_SIZE_2);
    StringSL result (ARRAY_SIZE_2);
    char str_tmp[256];
    int str_chk;

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        {
        str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (iloop * 3));
        if (str_chk >= 255)
            fprintf(stdout, "*** unit test error: snprint > 255\n");
        Value[iloop] = str_tmp;
        }

    result = CONV.ArrayToList(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        {
        str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (iloop * 3));
        if (str_chk >= 255)
            fprintf(stdout, "*** unit test error: snprint > 255\n");
        CHECK_EQUAL(str_tmp, result[iloop]);
        }
    }


TEST(ArrayToList_StringM1D)
    {
    StringM1D Value (ARRAY_SIZE_2);
    StringML result (ARRAY_SIZE_2);
    char str_tmp[256];
    int str_chk;
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            {
            str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (ivalue++ * 3));
            if (str_chk >= 255)
                fprintf(stdout, "*** unit test error: snprint > 255\n");
            Value[*si1][iloop] = str_tmp;
            }

    result = CONV.ArrayToList(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            {
            str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (ivalue++ * 3));
            CHECK_EQUAL(str_tmp, result[*si1][iloop]);
            }
    }


//##############################################################################
//#########     List To Array                 ##################################
//##############################################################################

TEST(ListToArray_IntS1D)
    {
    IntSL Value (ARRAY_SIZE_2, 0);
    IntS1D result (ARRAY_SIZE_2, 0);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        Value[iloop] = iloop * 3;

    result = CONV.ListToArray(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_EQUAL(iloop * 3, result[iloop]);
    }


TEST(ListToArray_IntM1D)
    {
    IntML Value (ARRAY_SIZE_2, 0);
    IntM1D result (ARRAY_SIZE_2, 0);
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            Value[*si1][iloop] = ivalue++ * 3;

    result = CONV.ListToArray(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            CHECK_EQUAL(ivalue++ * 3, result[*si1][iloop]);
    }


TEST(ListToArray_UnsignedS1D)
    {
    UnsignedSL Value (ARRAY_SIZE_2, 0);
    UnsignedS1D result (ARRAY_SIZE_2, 0);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        Value[iloop] = iloop * 3;

    result = CONV.ListToArray(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_EQUAL(iloop * 3, result[iloop]);
    }


TEST(ListToArray_UnsignedM1D)
    {
    UnsignedML Value (ARRAY_SIZE_2, 0);
    UnsignedM1D result (ARRAY_SIZE_2, 0);
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            Value[*si1][iloop] = ivalue++ * 3;

    result = CONV.ListToArray(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            CHECK_EQUAL(ivalue++ * 3, result[*si1][iloop]);
    }


TEST(ListToArray_FloatS1D)
    {
    FloatSL Value (ARRAY_SIZE_2, 0.0);
    FloatS1D result (ARRAY_SIZE_2, 0.0);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        Value[iloop] = double(iloop * 3);

    result = CONV.ListToArray(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        CHECK_EQUAL(double(iloop * 3), result[iloop]);
    }


TEST(ListToArray_FloatM1D)
    {
    FloatML Value (ARRAY_SIZE_2, 0.0);
    FloatM1D result (ARRAY_SIZE_2, 0.0);
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            Value[*si1][iloop] = double(ivalue++ * 3);

    result = CONV.ListToArray(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            CHECK_EQUAL(double(ivalue++ * 3), result[*si1][iloop]);
    }


TEST(ListToArray_StringS1D)
    {
    StringSL Value (ARRAY_SIZE_2);
    StringS1D result (ARRAY_SIZE_2);
    char str_tmp[256];
    int str_chk;

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        {
        str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (iloop * 3));
        if (str_chk >= 255)
            fprintf(stdout, "*** unit test error: snprint > 255\n");
        Value[iloop] = str_tmp;
        }

    result = CONV.ListToArray(Value);

    for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
        {
        str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (iloop * 3));
        if (str_chk >= 255)
            fprintf(stdout, "*** unit test error: snprint > 255\n");
        CHECK_EQUAL(str_tmp, result[iloop]);
        }
    }


TEST(ListToArray_StringM1D)
    {
    StringML Value (ARRAY_SIZE_2);
    StringM1D result (ARRAY_SIZE_2);
    char str_tmp[256];
    int str_chk;
    int ivalue = 0;

    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            {
            str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (ivalue++ * 3));
            if (str_chk >= 255)
                fprintf(stdout, "*** unit test error: snprint > 255\n");
            Value[*si1][iloop] = str_tmp;
            }

    result = CONV.ListToArray(Value);

    ivalue = 0;
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (int iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
            {
            str_chk = snprintf(str_tmp, 255, "Loop * 3 = %d", (ivalue++ * 3));
            CHECK_EQUAL(str_tmp, result[*si1][iloop]);
            }
    }


//##############################################################################
//#########     Flip Bits                     ##################################
//##############################################################################

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const unsigned FlipBitsValue_32 [7]    = {0x55555555, 0x12345678, 0x3c96a50f, 0xedcba987, 0x137fec8d, 0x84210db9, 0xfec81375};
const unsigned FlipBitsResult_32 [7]   = {0xaaaaaaaa, 0x1e6a2c48, 0xf0a5693c, 0xe195d3b7, 0xb137fec8, 0x9db08421, 0xaec8137f};

const unsigned FlipBitsValue_4_23 [7]  = {0x55555555, 0x12345678, 0x3c96a50f, 0xedcba987, 0x137fec8d, 0x84214db9, 0xfec81375};
const unsigned FlipBitsResult_4_23 [7] = {0x55aaaaa5, 0x12e6a2c8, 0x3c0a569f, 0xed195d37, 0x13137fed, 0x84db2849, 0xfeec8135};

const unsigned FlipBitsValue_8_20 [7]  = {0x55555555, 0x12345678, 0x3c96a50f, 0xedcba987, 0x137fec8d, 0x84214db9, 0xfec81375};
const unsigned FlipBitsResult_8_20 [7] = {0x55555555, 0x122d4578, 0x3c94ad0f, 0xedd2ba87, 0x1366ff8d, 0x843650b9, 0xfed90275};

#define FLIP_BITS_SIZE 7


TEST(FlipBits_UnsignedS)
    {
    UnsignedS Value, InterimValue;
    UnsignedS result, expected_result;
    unsigned iloop, ivalue;

    // UnsignedS, Flip 32 bits, running 1
    for (iloop = 1, ivalue = 0x80000000; iloop != 0; iloop <<= 1, ivalue >>= 1)
        {
        Value = iloop;
        result = CONV.FlipBits(Value);
        CHECK_EQUAL(ivalue, result);
        }

    // UnsignedS, Flip 32 bits, running 1 with addition
    for (iloop = 1, ivalue = 0x80000000; iloop != 0xffffffff; iloop = (iloop << 1) + 1, ivalue = (ivalue >> 1) | 0x80000000)
        {
        Value = iloop;
        result = CONV.FlipBits(Value);
        CHECK_EQUAL(ivalue, result);
        }

    // UnsignedS, Flip 8 - 23 bits, running 1
    for (iloop = 1; iloop != 0; iloop <<= 1)
        {
        Value = iloop;
        InterimValue = CONV.FlipBits(Value, 23, 8);
        result = CONV.FlipBits(InterimValue, 23, 8);
        CHECK_EQUAL(Value, result);
        }

    // UnsignedS, Flip 32 bits
    for (iloop = 0; iloop < FLIP_BITS_SIZE; iloop++)
        {
        Value = FlipBitsValue_32[iloop];
        expected_result = FlipBitsResult_32[iloop];
        result = CONV.FlipBits(Value);
        CHECK_EQUAL(expected_result, result);
        }

    // UnsignedS, Flip 4 - 23 bits
    for (iloop = 0; iloop < FLIP_BITS_SIZE; iloop++)
        {
        Value = FlipBitsValue_4_23[iloop];
        expected_result = FlipBitsResult_4_23[iloop];
        result = CONV.FlipBits(Value, 23, 4);
        CHECK_EQUAL(expected_result, result);
        }

    // UnsignedS, Flip 8 - 20 bits
    for (iloop = 0; iloop < FLIP_BITS_SIZE; iloop++)
        {
        Value = FlipBitsValue_8_20[iloop];
        expected_result = FlipBitsResult_8_20[iloop];
        result = CONV.FlipBits(Value, 20, 8);
        CHECK_EQUAL(expected_result, result);
        }

    unsigned uiValue, uiInterimValue;
    unsigned uiResult;

    // unsigned, Flip 32 bits, running 1
    for (iloop = 1; iloop != 0; iloop <<= 1)
        {
        uiValue = iloop;
        uiInterimValue = CONV.FlipBits(uiValue);
        uiResult = CONV.FlipBits(uiInterimValue);
        CHECK_EQUAL(uiValue, uiResult);
        }

    // unsigned, Flip 32 bits, running 1 with addition
    for (iloop = 1; iloop != 0xffffffff; iloop = (iloop << 1) + 1)
        {
        uiValue = iloop;
        uiInterimValue = CONV.FlipBits(uiValue);
        uiResult = CONV.FlipBits(uiInterimValue);
        CHECK_EQUAL(uiValue, uiResult);
        }

    // Checking MSB, LSB wrong values errors
    CONV.FlipBits(Value, 8, 23);
    CONV.FlipBits(Value, 3, 3);
    CONV.FlipBits(Value, 32, 0);
    CONV.FlipBits(Value, 0, 0);
    CONV.FlipBits(Value, 31, 31);
    }


TEST(FlipBits_UnsignedS1D)
    {
    UnsignedS1D Value(32);
    UnsignedS1D result(32);
    UnsignedS1D expected_result(32);
	int iloop;

    // Flip 32 bits, running 1
    for (iloop = 0; iloop < 32 ; iloop++)
        {
        Value[iloop] = 1 << iloop;
        expected_result[iloop] = 0x80000000 >> iloop;
        }
    result = CONV.FlipBits(Value);
    CHECK_ARRAY_EQUAL(expected_result, result, 32);

    // Flip 32 bits
    Init_SV_S1D(Value, expected_result, FlipBitsValue_32, FlipBitsResult_32, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value);
    CHECK_ARRAY_EQUAL(expected_result, result, 32);

    // Flip 4 - 23 bits
    Init_SV_S1D(Value, expected_result, FlipBitsValue_4_23, FlipBitsResult_4_23, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 23, 4);
    CHECK_ARRAY_EQUAL(expected_result, result, 32);

    // Flip 8 - 20 bits
    Init_SV_S1D(Value, expected_result, FlipBitsValue_8_20, FlipBitsResult_8_20, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 20, 8);
    CHECK_ARRAY_EQUAL(expected_result, result, 32);

    // Checking MSB, LSB wrong values error
    CONV.FlipBits(Value, 8, 23);
    }


TEST(FlipBits_UnsignedS2D)
    {
    UnsignedS2D Value(ARRAY_SIZE_2, 32);
    UnsignedS2D result(ARRAY_SIZE_2, 32);
    UnsignedS2D expected_result(ARRAY_SIZE_2, 32);
	int iloop, iloop2;

    // Flip 32 bits, running 1
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        for (iloop = 0; iloop < 32; iloop++)
            {
            Value[iloop2][iloop] = 1 << iloop;
            expected_result[iloop2][iloop] = 0x80000000 >> iloop;
            }
    result = CONV.FlipBits(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(expected_result[iloop], result[iloop], 32);

    // Flip 32 bits
    Init_SV_S2D(Value, expected_result, FlipBitsValue_32, FlipBitsResult_32, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(expected_result[iloop], result[iloop], 32);

    // Flip 4 - 23 bits
    Init_SV_S2D(Value, expected_result, FlipBitsValue_4_23, FlipBitsResult_4_23, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 23, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(expected_result[iloop], result[iloop], 32);

    // Flip 8 - 20 bits
    Init_SV_S2D(Value, expected_result, FlipBitsValue_8_20, FlipBitsResult_8_20, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 20, 8);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(expected_result[iloop], result[iloop], 32);

    // Checking MSB, LSB wrong values error
    CONV.FlipBits(Value, 8, 23);
    }


#ifdef ENABLE_3D
TEST(FlipBits_UnsignedS3D)
    {
    UnsignedS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, 32, 0);
    UnsignedS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, 32, 0);
    UnsignedS3D expected_result(ARRAY_SIZE_1, ARRAY_SIZE_2, 32, 0);
	int iloop, iloop2, iloop3;

    // Flip 32 bits, running 1
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            for (iloop = 0; iloop < 32; iloop++)
                {
                Value[iloop3][iloop2][iloop] = 1 << iloop;
                expected_result[iloop3][iloop2][iloop] = 0x80000000 >> iloop;
                }
    result = CONV.FlipBits(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(expected_result[iloop2][iloop], result[iloop2][iloop], 32);

    // Flip 32 bits
    Init_SV_S3D(Value, expected_result, FlipBitsValue_32, FlipBitsResult_32, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(expected_result[iloop2][iloop], result[iloop2][iloop], 32);

    // Flip 4 - 23 bits
    Init_SV_S3D(Value, expected_result, FlipBitsValue_4_23, FlipBitsResult_4_23, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 23, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(expected_result[iloop2][iloop], result[iloop2][iloop], 32);

    // Flip 8 - 20 bits
    Init_SV_S3D(Value, expected_result, FlipBitsValue_8_20, FlipBitsResult_8_20, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 20, 8);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(expected_result[iloop2][iloop], result[iloop2][iloop], 32);

    // Checking MSB, LSB wrong values error
    CONV.FlipBits(Value, 8, 23);
    }
#endif


TEST(FlipBits_UnsignedM)
    {
    UnsignedM Value;
    UnsignedM result, expected_result;
    int iloop = 0;

    // Flip 32 bits, running 1
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, ++iloop)
        Value[*si1] = 1 << iloop;
    expected_result = CONV.FlipBits(Value);
    result = CONV.FlipBits(expected_result);
    CHECK_EQUAL(Value, result);

    // Flip 32 bits
    Init_SV_M(Value, expected_result, FlipBitsValue_32, FlipBitsResult_32, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value);
    CHECK_EQUAL(expected_result, result);

    // Flip 4 - 23 bits
    Init_SV_M(Value, expected_result, FlipBitsValue_4_23, FlipBitsResult_4_23, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 23, 4);
    CHECK_EQUAL(expected_result, result);

    // Flip 8 - 20 bits
    Init_SV_M(Value, expected_result, FlipBitsValue_8_20, FlipBitsResult_8_20, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 20, 8);
    CHECK_EQUAL(expected_result, result);

    // Checking MSB, LSB wrong values error
    CONV.FlipBits(Value, 8, 23);
    }


TEST(FlipBits_UnsignedM1D)
    {
    UnsignedM1D Value(32);
    UnsignedM1D result(32);
    UnsignedM1D expected_result(32);
	int iloop;

    // Flip 32 bits, running 1
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop = 0; iloop < 32; iloop++)
            Value[*si1][iloop]= 1 << iloop;
    expected_result = CONV.FlipBits(Value);
    result = CONV.FlipBits(expected_result);
    CHECK_ARRAY_EQUAL(Value, result, 32);

    // Flip 32 bits
    Init_SV_M1D(Value, expected_result, FlipBitsValue_32, FlipBitsResult_32, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value);
    CHECK_ARRAY_EQUAL(expected_result, result, 32);

    // Flip 4 - 23 bits
    Init_SV_M1D(Value, expected_result, FlipBitsValue_4_23, FlipBitsResult_4_23, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 23, 4);
    CHECK_ARRAY_EQUAL(expected_result, result, 32);

    // Flip 8 - 20 bits
    Init_SV_M1D(Value, expected_result, FlipBitsValue_8_20, FlipBitsResult_8_20, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 20, 8);
    CHECK_ARRAY_EQUAL(expected_result, result, 32);

    // Checking MSB, LSB wrong values error
    CONV.FlipBits(Value, 8, 23);
    }


TEST(FlipBits_UnsignedM2D)
    {
    UnsignedM2D Value(ARRAY_SIZE_2, 32);
    UnsignedM2D result(ARRAY_SIZE_2, 32);
    UnsignedM2D expected_result(ARRAY_SIZE_2, 32);
	int iloop, iloop2;

    // Flip 32 bits, running 1
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            for (iloop = 0; iloop < 32; iloop++)
                Value[*si1][iloop2][iloop] = 1 << iloop;
    expected_result = CONV.FlipBits(Value);
    result = CONV.FlipBits(expected_result);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(Value[iloop], result[iloop], 32);

    // Flip 32 bits
    Init_SV_M2D(Value, expected_result, FlipBitsValue_32, FlipBitsResult_32, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(expected_result[iloop], result[iloop], 32);

    // Flip 4 - 23 bits
    Init_SV_M2D(Value, expected_result, FlipBitsValue_4_23, FlipBitsResult_4_23, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 23, 4);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(expected_result[iloop], result[iloop], 32);

    // Flip 8 - 20 bits
    Init_SV_M2D(Value, expected_result, FlipBitsValue_8_20, FlipBitsResult_8_20, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 20, 8);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_EQUAL(expected_result[iloop], result[iloop], 32);

    // Checking MSB, LSB wrong values error
    CONV.FlipBits(Value, 8, 23);
    }


#ifdef ENABLE_3D
TEST(FlipBits_UnsignedM3D)
    {
    UnsignedM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, 32);
    UnsignedM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, 32);
    UnsignedM3D expected_result(ARRAY_SIZE_1, ARRAY_SIZE_2, 32);
	int iloop, iloop2, iloop3;

    // Flip 32 bits, running 1
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
        for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
            for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
                for (iloop = 0; iloop < 32; iloop++)
                    Value[*si1][iloop3][iloop2][iloop] = 1 << iloop;
    expected_result = CONV.FlipBits(Value);
    result = CONV.FlipBits(expected_result);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(Value[iloop2][iloop], result[iloop2][iloop], 32);

    // Flip 32 bits
    Init_SV_M3D(Value, expected_result, FlipBitsValue_32, FlipBitsResult_32, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(expected_result[iloop2][iloop], result[iloop2][iloop], 32);

    // Flip 4 - 23 bits
    Init_SV_M3D(Value, expected_result, FlipBitsValue_4_23, FlipBitsResult_4_23, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 23, 4);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(expected_result[iloop2][iloop], result[iloop2][iloop], 32);

    // Flip 8 - 20 bits
    Init_SV_M3D(Value, expected_result, FlipBitsValue_8_20, FlipBitsResult_8_20, FLIP_BITS_SIZE);
    result = CONV.FlipBits(Value, 20, 8);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
    	for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    		CHECK_ARRAY_EQUAL(expected_result[iloop2][iloop], result[iloop2][iloop], 32);

    // Checking MSB, LSB wrong values error
    CONV.FlipBits(Value, 8, 23);
    }
#endif


//##############################################################################
//#########     Pack Words                    ##################################
//##############################################################################

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const unsigned UnpackValue     [12] = {0xaaaa, 0x5555, 0x8421, 0xabcd, 0xf0f0, 0x0f0f, 0x1357, 0x9bdf, 0xeca8, 0x6420, 0x7777, 0xeeee};
const unsigned PackValue_BigEnd [6] = {0xaaaa5555, 0x8421abcd, 0xf0f00f0f, 0x13579bdf, 0xeca86420, 0x7777eeee};
const unsigned PackValue_LitEnd [6] = {0x5555aaaa, 0xabcd8421, 0x0f0ff0f0, 0x9bdf1357, 0x6420eca8, 0xeeee7777};

#define UNPACK_VALUE_SIZE 12
#define PACK_VALUE_SIZE 6

TEST(PackWords_UnsignedS1D)
    {
    UnsignedS1D Value(2*ARRAY_SIZE_2);
    UnsignedS1D result(ARRAY_SIZE_2);
    UnsignedS1D expected_result(ARRAY_SIZE_2);

    // Default: Big Endian
    Init_SV_S1D(Value, UnpackValue, UNPACK_VALUE_SIZE);
    Init_SV_S1D(expected_result, PackValue_BigEnd, PACK_VALUE_SIZE);
    result = CONV.PackWords(Value);
    CHECK_ARRAY_EQUAL(expected_result, result, ARRAY_SIZE_2);

    // Little Endian
    Init_SV_S1D(expected_result, PackValue_LitEnd, PACK_VALUE_SIZE);
    result = CONV.PackWords(Value, LITTLE_ENDIAN);
    CHECK_ARRAY_EQUAL(expected_result, result, ARRAY_SIZE_2);

    // Check array dimension error: odd dimension
    UnsignedS1D wrongDimensArray(15);
    CONV.PackWords(wrongDimensArray);
    }


TEST(PackWords_UnsignedM1D)
    {
    UnsignedM1D Value(2*ARRAY_SIZE_2);
    UnsignedM1D result(ARRAY_SIZE_2);
    UnsignedM1D expected_result(ARRAY_SIZE_2);

    // Default: Big Endian
    Init_SV_M1D(Value, UnpackValue, UNPACK_VALUE_SIZE);
    Init_SV_M1D(expected_result, PackValue_BigEnd, PACK_VALUE_SIZE);
    result = CONV.PackWords(Value);
    CHECK_ARRAY_EQUAL(expected_result, result, ARRAY_SIZE_2);

    // Little Endian
    Init_SV_M1D(expected_result, PackValue_LitEnd, PACK_VALUE_SIZE);
    result = CONV.PackWords(Value, LITTLE_ENDIAN);
    CHECK_ARRAY_EQUAL(expected_result, result, ARRAY_SIZE_2);

    // Check array dimension error: odd dimension
    UnsignedM1D wrongDimensArray(15);
    CONV.PackWords(wrongDimensArray);
    }


//##############################################################################
//#########     Unpack Words                  ##################################
//##############################################################################

TEST(UnpackWords_UnsignedS1D)
    {
    UnsignedS1D Value(ARRAY_SIZE_2);
    UnsignedS1D result(2*ARRAY_SIZE_2);
    UnsignedS1D expected_result(2*ARRAY_SIZE_2);

    // Default: Big Endian
    Init_SV_S1D(Value, PackValue_BigEnd, PACK_VALUE_SIZE);
    Init_SV_S1D(expected_result, UnpackValue, UNPACK_VALUE_SIZE);
    result = CONV.UnpackWords(Value);
    CHECK_ARRAY_EQUAL(expected_result, result, 2*ARRAY_SIZE_2);

    // Little Endian
    Init_SV_S1D(Value, PackValue_LitEnd, PACK_VALUE_SIZE);
    result = CONV.UnpackWords(Value, LITTLE_ENDIAN);
    CHECK_ARRAY_EQUAL(expected_result, result, 2*ARRAY_SIZE_2);
    }


TEST(UnpackWords_UnsignedM1D)
    {
    UnsignedM1D Value(ARRAY_SIZE_2);
    UnsignedM1D result(2*ARRAY_SIZE_2);
    UnsignedM1D expected_result(2*ARRAY_SIZE_2);

    // Default: Big Endian
    Init_SV_M1D(Value, PackValue_BigEnd, PACK_VALUE_SIZE);
    Init_SV_M1D(expected_result, UnpackValue, UNPACK_VALUE_SIZE);
    result = CONV.UnpackWords(Value);
    CHECK_ARRAY_EQUAL(expected_result, result, 2*ARRAY_SIZE_2);

    // Little Endian
    Init_SV_M1D(Value, PackValue_LitEnd, PACK_VALUE_SIZE);
    result = CONV.UnpackWords(Value, LITTLE_ENDIAN);
    CHECK_ARRAY_EQUAL(expected_result, result, 2*ARRAY_SIZE_2);
    }


///////////////////////////////////////////////////////////////////////////////
//
//	VoltsTodBm
//
//////////////////////////////////////////////////////////////////////////////

/////////////////////////////////
//         Constants
/////////////////////////////////

#define VOLT_VAL_1		0.004
#define VOLT_VAL_2		0.04
#define VOLT_VAL_3		0.4
#define VOLT_VAL_4		1.0
#define VOLT_VAL_5		2.0
#define VOLT_VAL_6		4.0
#define VOLT_VAL_7		8.0
#define VOLT_VAL_8		12.0

#define IMPED_VAL_1		50
#define IMPED_VAL_2		75
#define IMPED_VAL_3		100
#define IMPED_VAL_4		10000

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const double Volt_Value [8] = {VOLT_VAL_1, VOLT_VAL_2, VOLT_VAL_3, VOLT_VAL_4, VOLT_VAL_5, VOLT_VAL_6, VOLT_VAL_7, VOLT_VAL_8};
#define VOLT_VALUE_SIZE 8

const double Imped_Value [4] = {IMPED_VAL_1, IMPED_VAL_2, IMPED_VAL_3, IMPED_VAL_4};
#define IMPED_VALUE_SIZE 4

const double dBm_Value_Imped [4][8] =
	{
	   {20.0 * log10(VOLT_VAL_1 / sqrt(IMPED_VAL_1 * 0.001)),
		20.0 * log10(VOLT_VAL_2 / sqrt(IMPED_VAL_1 * 0.001)),
		20.0 * log10(VOLT_VAL_3 / sqrt(IMPED_VAL_1 * 0.001)),
		20.0 * log10(VOLT_VAL_4 / sqrt(IMPED_VAL_1 * 0.001)),
		20.0 * log10(VOLT_VAL_5 / sqrt(IMPED_VAL_1 * 0.001)),
		20.0 * log10(VOLT_VAL_6 / sqrt(IMPED_VAL_1 * 0.001)),
		20.0 * log10(VOLT_VAL_7 / sqrt(IMPED_VAL_1 * 0.001)),
		20.0 * log10(VOLT_VAL_8 / sqrt(IMPED_VAL_1 * 0.001))},

	   {20.0 * log10(VOLT_VAL_1 / sqrt(IMPED_VAL_2 * 0.001)),
		20.0 * log10(VOLT_VAL_2 / sqrt(IMPED_VAL_2 * 0.001)),
		20.0 * log10(VOLT_VAL_3 / sqrt(IMPED_VAL_2 * 0.001)),
		20.0 * log10(VOLT_VAL_4 / sqrt(IMPED_VAL_2 * 0.001)),
		20.0 * log10(VOLT_VAL_5 / sqrt(IMPED_VAL_2 * 0.001)),
		20.0 * log10(VOLT_VAL_6 / sqrt(IMPED_VAL_2 * 0.001)),
		20.0 * log10(VOLT_VAL_7 / sqrt(IMPED_VAL_2 * 0.001)),
		20.0 * log10(VOLT_VAL_8 / sqrt(IMPED_VAL_2 * 0.001))},

	   {20.0 * log10(VOLT_VAL_1 / sqrt(IMPED_VAL_3 * 0.001)),
		20.0 * log10(VOLT_VAL_2 / sqrt(IMPED_VAL_3 * 0.001)),
		20.0 * log10(VOLT_VAL_3 / sqrt(IMPED_VAL_3 * 0.001)),
		20.0 * log10(VOLT_VAL_4 / sqrt(IMPED_VAL_3 * 0.001)),
		20.0 * log10(VOLT_VAL_5 / sqrt(IMPED_VAL_3 * 0.001)),
		20.0 * log10(VOLT_VAL_6 / sqrt(IMPED_VAL_3 * 0.001)),
		20.0 * log10(VOLT_VAL_7 / sqrt(IMPED_VAL_3 * 0.001)),
		20.0 * log10(VOLT_VAL_8 / sqrt(IMPED_VAL_3 * 0.001))},

	   {20.0 * log10(VOLT_VAL_1 / sqrt(IMPED_VAL_4 * 0.001)),
		20.0 * log10(VOLT_VAL_2 / sqrt(IMPED_VAL_4 * 0.001)),
		20.0 * log10(VOLT_VAL_3 / sqrt(IMPED_VAL_4 * 0.001)),
		20.0 * log10(VOLT_VAL_4 / sqrt(IMPED_VAL_4 * 0.001)),
		20.0 * log10(VOLT_VAL_5 / sqrt(IMPED_VAL_4 * 0.001)),
		20.0 * log10(VOLT_VAL_6 / sqrt(IMPED_VAL_4 * 0.001)),
		20.0 * log10(VOLT_VAL_7 / sqrt(IMPED_VAL_4 * 0.001)),
		20.0 * log10(VOLT_VAL_8 / sqrt(IMPED_VAL_4 * 0.001))}
	};


TEST(VoltsTodBm_S)
{
	FloatS Value;
	FloatS result;
	FloatS exp_result;
	FloatS Imped;

   	for (int iloop2 = 0; iloop2 < IMPED_VALUE_SIZE; iloop2++)
		{
   		Imped = Imped_Value[iloop2];
   		for (int iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
			{
   			Value = Volt_Value[iloop];
   			exp_result = dBm_Value_Imped[iloop2][iloop];
   			result = CONV.VoltsTodBm(Value, Imped);
   			CHECK_CLOSE(exp_result, result, 0.000001);
			}
		}

    // Checking values out of range
	Value = -2;
	Imped = 75;
	CONV.VoltsTodBm(Value, Imped);
	Value = 4;
	Imped = -50;
	CONV.VoltsTodBm(Value, Imped);
	Imped = 0;
	CONV.VoltsTodBm(Value, Imped);
	Value = -21;
	Imped = -5;
	CONV.VoltsTodBm(Value, Imped);
	}


TEST(VoltsTodBm_S1D)
{
    FloatS1D Value(ARRAY_SIZE_2);
    FloatS1D exp_result(ARRAY_SIZE_2);
    FloatS1D result(ARRAY_SIZE_2);
	FloatS Imped;
	double exp_result_data[VOLT_VALUE_SIZE];

    // Impedance 1
	Imped = Imped_Value[0];
	for (int iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		exp_result_data[iloop] = dBm_Value_Imped[0][iloop];
    Init_SV_S1D(Value, exp_result, Volt_Value, exp_result_data, VOLT_VALUE_SIZE);
	result = CONV.VoltsTodBm(Value, Imped);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_2, 0.000001);

    // Impedance 2
	Imped = Imped_Value[1];
	for (int iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		exp_result_data[iloop] = dBm_Value_Imped[1][iloop];
    Init_SV_S1D(Value, exp_result, Volt_Value, exp_result_data, VOLT_VALUE_SIZE);
	result = CONV.VoltsTodBm(Value, Imped);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_2, 0.000001);

    // Checking values out of range
	Value[3] = -2;
	CONV.VoltsTodBm(Value, Imped);
	Value[3] = Volt_Value[0];
	Imped = -50;
	CONV.VoltsTodBm(Value, Imped);
	Imped = 0;
	CONV.VoltsTodBm(Value, Imped);
	Value[1] = -21;
	Imped = -5;
	CONV.VoltsTodBm(Value, Imped);
	}


TEST(VoltsTodBm_S2D)
{
    FloatS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS Imped;
	double exp_result_data[VOLT_VALUE_SIZE];
	int iloop;

    // Impedance 1
	Imped = Imped_Value[0];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		exp_result_data[iloop] = dBm_Value_Imped[0][iloop];
    Init_SV_S2D(Value, exp_result, Volt_Value, exp_result_data, VOLT_VALUE_SIZE);
	result = CONV.VoltsTodBm(Value, Imped);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.000001);

    // Impedance 2
	Imped = Imped_Value[1];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		exp_result_data[iloop] = dBm_Value_Imped[1][iloop];
    Init_SV_S2D(Value, exp_result, Volt_Value, exp_result_data, VOLT_VALUE_SIZE);
	result = CONV.VoltsTodBm(Value, Imped);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	Value[1][2] = -2;
	CONV.VoltsTodBm(Value, Imped);
	Value[1][2] = Volt_Value[0];
	Imped = -50;
	CONV.VoltsTodBm(Value, Imped);
	Imped = 0;
	CONV.VoltsTodBm(Value, Imped);
	Value[0][1] = -21;
	Imped = -5;
	CONV.VoltsTodBm(Value, Imped);
	}


#ifdef ENABLE_3D
TEST(VoltsTodBm_S3D)
	{
    FloatS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS Imped;
	double exp_result_data[VOLT_VALUE_SIZE];
	int iloop, iloop2;

    // Impedance 1
	Imped = Imped_Value[0];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		exp_result_data[iloop] = dBm_Value_Imped[0][iloop];
    Init_SV_S3D(Value, exp_result, Volt_Value, exp_result_data, VOLT_VALUE_SIZE);
	result = CONV.VoltsTodBm(Value, Imped);
	for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
		for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
			CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.000001);

    // Impedance 2
	Imped = Imped_Value[1];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		exp_result_data[iloop] = dBm_Value_Imped[1][iloop];
    Init_SV_S3D(Value, exp_result, Volt_Value, exp_result_data, VOLT_VALUE_SIZE);
	result = CONV.VoltsTodBm(Value, Imped);
	for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
		for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
			CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	Value[0][1][2] = -2;
	CONV.VoltsTodBm(Value, Imped);
	Value[0][1][2] = Volt_Value[0];
	Imped = -50;
	CONV.VoltsTodBm(Value, Imped);
	Imped = 0;
	CONV.VoltsTodBm(Value, Imped);
	Value[2][3][4] = -21;
	Imped = -5;
	CONV.VoltsTodBm(Value, Imped);
	}
#endif


TEST(VoltsTodBm_M)
{
    FloatM Value;
    FloatM exp_result;
    FloatM result;
	FloatM Imped;
	int i_val = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		{
    	Value[*si1] = Volt_Value[i_val];
    	exp_result[*si1] = dBm_Value_Imped[i_val][i_val];
		i_val = (i_val+1) % IMPED_VALUE_SIZE;
		}
	result = CONV.VoltsTodBm(Value, Imped);
    CHECK_CLOSE(exp_result, result, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Value[*si1] = -2;
    	CONV.VoltsTodBm(Value, Imped);
    	Value[*si1] = Volt_Value[0];
    	Imped[*si1] = -50;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = 0;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = Imped_Value[0];
    	++si1;
    	if (!si1.End())
			{
    		Value[*si1] = -21;
			Imped[*si1] = -5;
			CONV.VoltsTodBm(Value, Imped);
			}
		}
	}


TEST(VoltsTodBm_M1D)
{
    FloatM1D Value(ARRAY_SIZE_3);
    FloatM1D exp_result(ARRAY_SIZE_3);
    FloatM1D result(ARRAY_SIZE_3);
	FloatM Imped;
	int iloop, i_val, i_imped = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, i_imped = (i_imped+1) % IMPED_VALUE_SIZE)
		{
    	i_val = 0;
		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++, i_val = (i_val+1) % VOLT_VALUE_SIZE)
			{
			Value[*si1][iloop] = Volt_Value[i_val];
			exp_result[*si1][iloop] = dBm_Value_Imped[i_imped][i_val];
			}
		}
	result = CONV.VoltsTodBm(Value, Imped);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Value[*si1][3] = -2;
    	CONV.VoltsTodBm(Value, Imped);
    	Value[*si1][3] = Volt_Value[0];
    	Imped[*si1] = -50;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = 0;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = Imped_Value[0];
    	++si1;
    	if (!si1.End())
			{
    		Value[*si1][1] = -21;
			Imped[*si1] = -5;
			CONV.VoltsTodBm(Value, Imped);
			}
		}
	}


TEST(VoltsTodBm_M2D)
{
    FloatM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatM Imped;
	int iloop, iloop2, i_val, i_imped = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, i_imped = (i_imped+1) % IMPED_VALUE_SIZE)
		{
    	i_val = 0;
		for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
			for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
				{
				Value[*si1][iloop2][iloop] = Volt_Value[i_val];
				exp_result[*si1][iloop2][iloop] = dBm_Value_Imped[i_imped][i_val];
				i_val = (i_val+1) % VOLT_VALUE_SIZE;
				}
		}
	result = CONV.VoltsTodBm(Value, Imped);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Value[*si1][2][3] = -2;
    	CONV.VoltsTodBm(Value, Imped);
    	Value[*si1][2][3] = Volt_Value[0];
    	Imped[*si1] = -50;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = 0;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = Imped_Value[0];
    	++si1;
    	if (!si1.End())
			{
    		Value[*si1][3][1] = -21;
			Imped[*si1] = -5;
			CONV.VoltsTodBm(Value, Imped);
			}
		}
	}

#ifdef ENABLE_3D
TEST(VoltsTodBm_M3D)
	{
    FloatM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatM Imped;
	int iloop, iloop2, iloop3, i_val, i_imped = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, i_imped = (i_imped+1) % IMPED_VALUE_SIZE)
		{
    	i_val = 0;
		for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
			for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
				for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
					{
					Value[*si1][iloop3][iloop2][iloop] = Volt_Value[i_val];
					exp_result[*si1][iloop3][iloop2][iloop] = dBm_Value_Imped[i_imped][i_val];
					i_val = (i_val+1) % VOLT_VALUE_SIZE;
					}
		}
	result = CONV.VoltsTodBm(Value, Imped);
	for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
		for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
			CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Value[*si1][1][2][3] = -2;
    	CONV.VoltsTodBm(Value, Imped);
    	Value[*si1][1][2][3] = Volt_Value[0];
    	Imped[*si1] = -50;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = 0;
    	CONV.VoltsTodBm(Value, Imped);
    	Imped[*si1] = Imped_Value[0];
    	++si1;
    	if (!si1.End())
			{
    		Value[*si1][2][3][1] = -21;
			Imped[*si1] = -5;
			CONV.VoltsTodBm(Value, Imped);
			}
		}
	}
#endif


/////////////////////////////////////////////////////////////////////////////
//
//	dBm To Volts
//
//////////////////////////////////////////////////////////////////////////////

TEST(dBmToVolts_S)
{
	FloatS Value;
	FloatS result;
	FloatS exp_result;
	FloatS Imped;

   	for (int iloop2 = 0; iloop2 < IMPED_VALUE_SIZE; iloop2++)
		{
   		Imped = Imped_Value[iloop2];
   		for (int iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
			{
   			Value = dBm_Value_Imped[iloop2][iloop];
   			exp_result = Volt_Value[iloop];
   			result = CONV.dBmToVolts(Value, Imped);
   			CHECK_CLOSE(exp_result, result, 0.000001);
			}
		}

    // Checking values out of range
	Imped = -50;
	CONV.dBmToVolts(Value, Imped);
	Imped = 0;
	result = CONV.dBmToVolts(Value, Imped);
	CHECK_CLOSE(0.0, result, 0.000001);
	}


TEST(dBmToVolts_S1D)
{
    FloatS1D Value(ARRAY_SIZE_2);
    FloatS1D exp_result(ARRAY_SIZE_2);
    FloatS1D result(ARRAY_SIZE_2);
	FloatS Imped;
	double value_data[VOLT_VALUE_SIZE];

    // Impedance 1
	Imped = Imped_Value[0];
	for (int iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		value_data[iloop] = dBm_Value_Imped[0][iloop];
    Init_SV_S1D(Value, exp_result, value_data, Volt_Value, VOLT_VALUE_SIZE);
	result = CONV.dBmToVolts(Value, Imped);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_2, 0.000001);

    // Impedance 2
	Imped = Imped_Value[1];
	for (int iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		value_data[iloop] = dBm_Value_Imped[1][iloop];
    Init_SV_S1D(Value, exp_result, value_data, Volt_Value, VOLT_VALUE_SIZE);
	result = CONV.dBmToVolts(Value, Imped);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_2, 0.000001);

    // Checking values out of range
	Imped = -50;
	CONV.dBmToVolts(Value, Imped);
	Imped = 0;
	result = CONV.dBmToVolts(Value, Imped);
	exp_result = 0.0;
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_2, 0.000001);
	}


TEST(dBmToVolts_S2D)
{
    FloatS2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS Imped;
	double value_data[VOLT_VALUE_SIZE];
	int iloop, iloop2;

    // Impedance 1
	Imped = Imped_Value[0];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		value_data[iloop] = dBm_Value_Imped[0][iloop];
    Init_SV_S2D(Value, exp_result, value_data, Volt_Value, VOLT_VALUE_SIZE);
	result = CONV.dBmToVolts(Value, Imped);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.000001);

    // Impedance 2
	Imped = Imped_Value[1];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		value_data[iloop] = dBm_Value_Imped[1][iloop];
    Init_SV_S2D(Value, exp_result, value_data, Volt_Value, VOLT_VALUE_SIZE);
	result = CONV.dBmToVolts(Value, Imped);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	Imped = -50;
	CONV.dBmToVolts(Value, Imped);
	Imped = 0;
	result = CONV.dBmToVolts(Value, Imped);
    for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
			CHECK_CLOSE(0.0, result[iloop2][iloop], 0.000001);
	}


#ifdef ENABLE_3D
TEST(dBmToVolts_S3D)
	{
    FloatS3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatS3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatS Imped;
	double value_data[VOLT_VALUE_SIZE];
	int iloop, iloop2, iloop3;

    // Impedance 1
	Imped = Imped_Value[0];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		value_data[iloop] = dBm_Value_Imped[0][iloop];
    Init_SV_S3D(Value, exp_result, value_data, Volt_Value, VOLT_VALUE_SIZE);
	result = CONV.dBmToVolts(Value, Imped);
	for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
		for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
			CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.000001);

    // Impedance 2
	Imped = Imped_Value[1];
	for (iloop = 0; iloop < VOLT_VALUE_SIZE; iloop++)
		value_data[iloop] = dBm_Value_Imped[1][iloop];
    Init_SV_S3D(Value, exp_result, value_data, Volt_Value, VOLT_VALUE_SIZE);
	result = CONV.dBmToVolts(Value, Imped);
	for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
		for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
			CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	Imped = -50;
	CONV.dBmToVolts(Value, Imped);
	Imped = 0;
	result = CONV.dBmToVolts(Value, Imped);
    for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
    	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
    		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
    			CHECK_CLOSE(0.0, result[iloop3][iloop2][iloop], 0.000001);
	}
#endif


TEST(dBmToVolts_M)
{
    FloatM Value;
    FloatM exp_result;
    FloatM result;
	FloatM Imped;
	int i_val = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		{
    	Value[*si1] = dBm_Value_Imped[i_val][i_val];
    	exp_result[*si1] = Volt_Value[i_val];
		i_val = (i_val+1) % IMPED_VALUE_SIZE;
		}
	result = CONV.dBmToVolts(Value, Imped);
    CHECK_CLOSE(exp_result, result, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Imped[*si1] = -50;
    	CONV.dBmToVolts(Value, Imped);
    	Imped[*si1] = 0;
    	result = CONV.dBmToVolts(Value, Imped);
    	exp_result[*si1] = 0.0;
        CHECK_CLOSE(exp_result, result, 0.000001);
		}
	}


TEST(dBmToVolts_M1D)
{
    FloatM1D Value(ARRAY_SIZE_3);
    FloatM1D exp_result(ARRAY_SIZE_3);
    FloatM1D result(ARRAY_SIZE_3);
	FloatM Imped;
	int iloop, i_val, i_imped = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, i_imped = (i_imped+1) % IMPED_VALUE_SIZE)
		{
    	i_val = 0;
		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++, i_val = (i_val+1) % VOLT_VALUE_SIZE)
			{
			Value[*si1][iloop] = dBm_Value_Imped[i_imped][i_val];
			exp_result[*si1][iloop] = Volt_Value[i_val];
			}
		}
	result = CONV.dBmToVolts(Value, Imped);
    CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Imped[*si1] = -50;
    	CONV.dBmToVolts(Value, Imped);
    	Imped[*si1] = 0;
    	result = CONV.dBmToVolts(Value, Imped);
    	exp_result[*si1] = 0.0;
        CHECK_ARRAY_CLOSE(exp_result, result, ARRAY_SIZE_3, 0.000001);
		}
	}


TEST(dBmToVolts_M2D)
{
    FloatM2D Value(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D exp_result(ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM2D result(ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatM Imped;
	int iloop, iloop2, i_val, i_imped = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, i_imped = (i_imped+1) % IMPED_VALUE_SIZE)
		{
    	i_val = 0;
		for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
			for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
				{
				Value[*si1][iloop2][iloop] = dBm_Value_Imped[i_imped][i_val];
				exp_result[*si1][iloop2][iloop] = Volt_Value[i_val];
				i_val = (i_val+1) % VOLT_VALUE_SIZE;
				}
		}
	result = CONV.dBmToVolts(Value, Imped);
    for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
    	CHECK_ARRAY_CLOSE(exp_result[iloop], result[iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Imped[*si1] = -50;
    	CONV.dBmToVolts(Value, Imped);
    	Imped[*si1] = 0;
    	result = CONV.dBmToVolts(Value, Imped);
    	exp_result[*si1] = 0.0;
        for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
            for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
                CHECK_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], 0.000001);
		}
	}


#ifdef ENABLE_3D
TEST(dBmToVolts_M3D)
	{
    FloatM3D Value(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D exp_result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
    FloatM3D result(ARRAY_SIZE_1, ARRAY_SIZE_2, ARRAY_SIZE_3);
	FloatM Imped;
	int iloop, iloop2, iloop3, i_val, i_imped = 0;

    Init_SV_M(Imped, Imped_Value, IMPED_VALUE_SIZE);
    for (SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1, i_imped = ++i_imped % IMPED_VALUE_SIZE)
		{
    	i_val = 0;
		for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
			for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
				for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
					{
					Value[*si1][iloop3][iloop2][iloop] = dBm_Value_Imped[i_imped][i_val];
					exp_result[*si1][iloop3][iloop2][iloop] = Volt_Value[i_val];
					i_val = ++i_val % VOLT_VALUE_SIZE;
					}
		}
	result = CONV.dBmToVolts(Value, Imped);
	for (iloop2 = 0; iloop2 < ARRAY_SIZE_1; iloop2++)
		for (iloop = 0; iloop < ARRAY_SIZE_2; iloop++)
			CHECK_ARRAY_CLOSE(exp_result[iloop2][iloop], result[iloop2][iloop], ARRAY_SIZE_3, 0.000001);

    // Checking values out of range
	SiteIter si1 = ActiveSites.Begin();
    if (!si1.End())
		{
    	Imped[*si1] = -50;
    	CONV.dBmToVolts(Value, Imped);
    	Imped[*si1] = 0;
    	result = CONV.dBmToVolts(Value, Imped);
    	exp_result[*si1] = 0.0;
        for (iloop3 = 0; iloop3 < ARRAY_SIZE_1; iloop3++)
        	for (iloop2 = 0; iloop2 < ARRAY_SIZE_2; iloop2++)
        		for (iloop = 0; iloop < ARRAY_SIZE_3; iloop++)
        			CHECK_CLOSE(exp_result[iloop3][iloop2][iloop], result[iloop3][iloop2][iloop], 0.000001);
		}
	}
#endif

} // The end of namespace

//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
    {
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
    return true;
    }

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

