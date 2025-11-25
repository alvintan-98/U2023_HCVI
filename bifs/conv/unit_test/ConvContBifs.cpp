// ****************************** Unison ***************************************
// ConvBifs.cpp
// Unit test code for conversion bifs
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		
#include <unit_test/LtxSutMacros.h>

using namespace std;

namespace
{

//const double mag_ratio_db[4][2] = {10,20, 2,6.0206, 0.5,-6.0206, 0.1,-20};
//const double power_ratio_db[4][2] = {100,20, 4,6.0206, 0.25,-6.0206, 0.01,-20};
//const double mag_ratio_dbc[4][2] = {100,0,  10,-20,  1,-40,   0.1,-60};

const int asize = 4;
const int asize2 = 5;
const double mag_ratio[asize] = {10, 2, 0.5, 0.1};
const double db_mag[asize]   = {20, 6.0206,-6.0206, -20};
const double power_ratio[asize] = {100, 4, 0.25, 0.01};
const double db_power[asize]   = {20, 6.0206, -6.0206, -20};

const double mag_ratioC[asize] = {100, 10, 1, 0.1};
const double db_magC[asize]   = {0, -20,-40, -60};


#define ERROR_LIMIT     0.01

static FloatS1D ratio1D(asize);
static FloatS2D ratio2D(asize2,asize);
static FloatS1D dbValue1D(asize);
static FloatS2D dbValue2D(asize2,asize);


static void initiateMagArr()
{
	for (int i = 0; i < asize; i++)
	{
		ratio1D[i] = mag_ratio[i];
		dbValue1D[i] = db_mag[i];
	}
	for (int i = 0; i < asize2; i++)
	{
		for (int j = 0; j < asize; j++)
		{	
			ratio2D[i][j] = mag_ratio[j];
			dbValue2D[i][j] = db_mag[j];
		}	
	}
}

static void initiatePowArr()
{
	for (int i = 0; i < asize; i++)
	{
		ratio1D[i] = power_ratio[i];
		dbValue1D[i] = db_power[i];
	}
	for (int i = 0; i < asize2; i++)
	{
		for (int j = 0; j < asize; j++)
		{	
			ratio2D[i][j] = power_ratio[j];
			dbValue2D[i][j] = db_power[j];
		}	
	}
}


static void initiateMagCArr()
{
	for (int i = 0; i < asize; i++)
	{
		ratio1D[i] = mag_ratioC[i];
		dbValue1D[i] = db_magC[i];
	}
	for (int i = 0; i < asize2; i++)
	{
		for (int j = 0; j < asize; j++)
		{	
			ratio2D[i][j] = mag_ratioC[j];
			dbValue2D[i][j] = db_magC[j];
		}	
	}
}


//------------------------------------------------------------------------------
//
//	Mag Ratio To dB
//  Single Site Test
//
//------------------------------------------------------------------------------

TEST(MagRatioTodB_S)
{
	FloatS ratio;
	FloatS result;
	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		ratio = mag_ratio[i];
		result = CONV.MagRatioTodB(ratio);
		CHECK_CLOSE(db_mag[i], result, ERROR_LIMIT);
	}

	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	ratio = 0;
	result = CONV.MagRatioTodB(ratio);
	CHECK_CLOSE(-6153.05, result, ERROR_LIMIT);
	
	// Error check - negative value 
	ratio = -4;
	result = CONV.MagRatioTodB(ratio);

	double dRatio;
	double dResult;
	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		dRatio = mag_ratio[i];
		dResult = CONV.MagRatioTodB(dRatio);
		CHECK_CLOSE(db_mag[i], dResult, ERROR_LIMIT);
	}

	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	dRatio = 0;
	dResult = CONV.MagRatioTodB(dRatio);
	CHECK_CLOSE(-6153.05, dResult, ERROR_LIMIT);

	// Error check - negative value
	dRatio = -4;
	dResult = CONV.MagRatioTodB(dRatio);

	initiateMagArr();

	// Check call with FloatsS1D parameter
	FloatS1D results1D;
	results1D = CONV.MagRatioTodB(ratio1D);
	CHECK_ARRAY_CLOSE(dbValue1D,results1D,asize,ERROR_LIMIT);
	
	// Error Check - negative value
	ratio1D[0] = -4.1;
	results1D = CONV.MagRatioTodB(ratio1D);

	// Check call with FloatsS2D parameter
	FloatS2D results2D;
	results2D = CONV.MagRatioTodB(ratio2D);
	CHECK_ARRAY2D_CLOSE(dbValue2D, results2D, asize2, asize, ERROR_LIMIT);

	// Error Check - negative value
	ratio2D[1][0] = -4.2;
	results2D = CONV.MagRatioTodB(ratio2D);

}

//------------------------------------------------------------------------------
//
//	Mag Ratio To dB
//  Multi Site Test
//
//------------------------------------------------------------------------------

TEST(MagRatioTodB_M)
{
	FloatM ratioM,answersM;
	FloatM resultsM;
	SiteIter si1;

	// Check call with FloatM parameter
	// initiate rationM from array mag_ratio	
	for(si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		for (int i = 0; i < asize; i++)
		{
			ratioM[*si1] = mag_ratio[i];
			answersM[*si1] = db_mag[i];
		}

	resultsM = CONV.MagRatioTodB(ratioM);
	CHECK_CLOSE(answersM, resultsM, ERROR_LIMIT);

	// Error Check - negative value, e.g. for SITE_2
	ratioM[SITE_2] = -5;
	resultsM = CONV.MagRatioTodB(ratioM);

	initiateMagArr();

	// Check call with FloatsM1D parameter
	FloatM1D ratioM1D(ratio1D);
	FloatM1D answersM1D(dbValue1D);
	FloatM1D resultsM1D;
	resultsM1D = CONV.MagRatioTodB(ratioM1D);
	CHECK_ARRAY_CLOSE(answersM1D, resultsM1D, asize, ERROR_LIMIT);

	// Error Check, e.g. for SITE_3,
	ratioM1D[SITE_3][1] = -5.1;
	resultsM1D = CONV.MagRatioTodB(ratioM1D);


	// Check call with FloatsM2D parameter
	FloatM2D ratioM2D(ratio2D);
	FloatM2D answersM2D(dbValue2D);
	FloatM2D resultsM2D;

	resultsM2D = CONV.MagRatioTodB(ratioM2D);
	CHECK_ARRAY2D_CLOSE(answersM2D, resultsM2D, asize2, asize, ERROR_LIMIT);

	// Error Check, e.g. for SITE_4,
	ratioM2D[SITE_4][0][2] = -5.2;
	resultsM2D = CONV.MagRatioTodB(ratioM2D);

}

//------------------------------------------------------------------------------
//
//	dB To Mag Ratio  
//  Single Site Test
//
//------------------------------------------------------------------------------

TEST(dBToMagRatio_S)
{
	FloatS dbValue;
	FloatS result;
	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		dbValue = db_mag[i];
		result = CONV.dBToMagRatio(dbValue);
		CHECK_CLOSE(mag_ratio[i],result, ERROR_LIMIT);
	}

	double dbValued;
	double dResult;
	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		dbValued = db_mag[i];
		dResult = CONV.dBToMagRatio(dbValued);
		CHECK_CLOSE(mag_ratio[i],dResult, ERROR_LIMIT);
	}

	initiateMagArr();
	// Check call with FloatsS1D parameter
	FloatS1D results1D;
	results1D = CONV.dBToMagRatio(dbValue1D);
	CHECK_ARRAY_CLOSE(ratio1D,results1D,asize,ERROR_LIMIT);
	
	// Check call with FloatsS2D parameter
	FloatS2D results2D;
	results2D = CONV.dBToMagRatio(dbValue2D);
	CHECK_ARRAY2D_CLOSE(ratio2D, results2D, asize2,asize, ERROR_LIMIT);
}


//------------------------------------------------------------------------------
//
//	dB To Mag Ratio
//  Multi Site Test
//
//------------------------------------------------------------------------------

TEST(dBToMagRatio_M)
{
	FloatM dbValueM,answersM;
	FloatM resultsM;
	SiteIter si1;

	// Check call with FloatM parameter
	// initiate dbValueM from array db_mag	
	for(si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		for (int i = 0; i < asize; i++)
		{
			dbValueM[*si1] = db_mag[i];
			answersM[*si1] = mag_ratio[i];
		}

	resultsM = CONV.dBToMagRatio(dbValueM);
	CHECK_CLOSE(answersM, resultsM, ERROR_LIMIT);

	initiateMagArr();
	// Check call with FloatsM1D parameter
	FloatM1D dbValueM1D(dbValue1D);
	FloatM1D answersM1D(ratio1D);
	FloatM1D resultsM1D;
	resultsM1D = CONV.dBToMagRatio(dbValueM1D);
	CHECK_ARRAY_CLOSE(answersM1D, resultsM1D, asize, ERROR_LIMIT);


	// Check call with FloatsM2D parameter
	FloatM2D dbValueM2D(dbValue2D);
	FloatM2D answersM2D(ratio2D);
	FloatM2D resultsM2D;

	resultsM2D = CONV.dBToMagRatio(dbValueM2D);
	CHECK_ARRAY2D_CLOSE(answersM2D, resultsM2D, asize2, asize, ERROR_LIMIT);

}


//------------------------------------------------------------------------------
//
//	Power Ratio To dB
//  Single Site Test
//
//------------------------------------------------------------------------------

TEST(PowerRatioTodB_S)
{
	FloatS ratio;
	FloatS result;
	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		ratio = power_ratio[i];
		result = CONV.PowerRatioTodB(ratio);
		CHECK_CLOSE(db_power[i],result, ERROR_LIMIT);
	}

	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	ratio = 0;
	result = CONV.PowerRatioTodB(ratio);
	CHECK_CLOSE(-3076.53,result, ERROR_LIMIT);
	
	// Error check - negative value
	ratio = -4;
	result = CONV.PowerRatioTodB(ratio);

	double dRatio;
	double dResult;
	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		dRatio = power_ratio[i];
		dResult = CONV.PowerRatioTodB(dRatio);
		CHECK_CLOSE(db_power[i],dResult, ERROR_LIMIT);
	}

	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	dRatio = 0;
	dResult = CONV.PowerRatioTodB(dRatio);
	CHECK_CLOSE(-3076.53,dResult, ERROR_LIMIT);

	// Error check - negative value
	dRatio = -4;
	dResult = CONV.PowerRatioTodB(dRatio);

	initiatePowArr();
	// Check call with FloatsS1D parameter
	FloatS1D results1D;
	results1D = CONV.PowerRatioTodB(ratio1D);
	CHECK_ARRAY_CLOSE(dbValue1D,results1D,asize,ERROR_LIMIT);
	
	// Error Check- negative value
	ratio1D[0] = -4.1;
	results1D = CONV.PowerRatioTodB(ratio1D);

	// Check call with FloatsS2D parameter
	FloatS2D results2D;
	results2D = CONV.PowerRatioTodB(ratio2D);
	CHECK_ARRAY2D_CLOSE(dbValue2D, results2D,asize2, asize, ERROR_LIMIT);

	// Error Check- negative value
	ratio2D[1][0] = -4.2;
	results2D = CONV.PowerRatioTodB(ratio2D);
}

//------------------------------------------------------------------------------
//
//	Power Ratio To dB
//  Multi Site Test
//
//------------------------------------------------------------------------------

TEST(PowerRatioTodB_M)
{
	FloatM ratioM,answersM;
	FloatM resultsM;
	SiteIter si1;

	// Check call with FloatM parameter
	// initiate rationM from array power_ratio	
	for(si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		for (int i = 0; i < asize; i++)
		{
			ratioM[*si1] = power_ratio[i];
			answersM[*si1] = db_power[i];
		}		

	resultsM = CONV.PowerRatioTodB(ratioM);
	CHECK_CLOSE(answersM, resultsM, ERROR_LIMIT);

	// Error Check- negative value, e.g. for SITE_2
	ratioM[SITE_2] = -5;
	resultsM = CONV.PowerRatioTodB(ratioM);

	initiatePowArr();
	// Check call with FloatsM1D parameter
	FloatM1D ratioM1D(ratio1D);
	FloatM1D answersM1D(dbValue1D);
	FloatM1D resultsM1D;
	resultsM1D = CONV.PowerRatioTodB(ratioM1D);
	CHECK_ARRAY_CLOSE(answersM1D, resultsM1D, asize, ERROR_LIMIT);

	// Error Check- negative value, e.g. for SITE_3,
	ratioM1D[SITE_3][1] = -5.1;
	resultsM1D = CONV.PowerRatioTodB(ratioM1D);


	// Check call with FloatsM2D parameter
	FloatM2D ratioM2D(ratio2D);
	FloatM2D answersM2D(dbValue2D);
	FloatM2D resultsM2D;

	resultsM2D = CONV.PowerRatioTodB(ratioM2D);
	CHECK_ARRAY2D_CLOSE(answersM2D, resultsM2D, asize2, asize, ERROR_LIMIT);

	// Error Check, e.g. for SITE_4,
	ratioM2D[SITE_4][0][2] = -5.2;
	resultsM2D = CONV.PowerRatioTodB(ratioM2D);

}


//------------------------------------------------------------------------------
//
//	dB To Power Ratio  
//  Single Site Test
//
//------------------------------------------------------------------------------

TEST(dBToPowerRatio_S)
{
	FloatS dbValue;
	FloatS result;

	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		dbValue = db_power[i];
		result = CONV.dBToPowerRatio(dbValue);
		CHECK_CLOSE(power_ratio[i],result, ERROR_LIMIT);
	}

	double dbValued;
	double dResult;

	// Check call with FloatS parameter
	for (int i = 0; i < asize; i++)
	{
		dbValued = db_power[i];
		dResult = CONV.dBToPowerRatio(dbValued);
		CHECK_CLOSE(power_ratio[i],dResult, ERROR_LIMIT);
	}

	initiatePowArr();
	// Check call with FloatsS1D parameter
	FloatS1D results1D;
	results1D = CONV.dBToPowerRatio(dbValue1D);
	CHECK_ARRAY_CLOSE(ratio1D,results1D,asize,ERROR_LIMIT);
	
	// Check call with FloatsS2D parameter
	FloatS2D results2D;
	results2D = CONV.dBToPowerRatio(dbValue2D);
	CHECK_ARRAY2D_CLOSE(ratio2D, results2D, asize2, asize, ERROR_LIMIT);
}


//------------------------------------------------------------------------------
//
//	dB To Power Ratio
//  Multi Site Test
//
//------------------------------------------------------------------------------

TEST(dBToPowerRatio_M)
{
	FloatM dbValueM,answersM;
	FloatM resultsM;
	SiteIter si1;

	// Check call with FloatM parameter
	// initiate dbValueM from array mag_ratio_db	
	for(si1 = ActiveSites.Begin(); !si1.End(); ++si1)
		for (int i = 0; i < asize; i++)
		{
			dbValueM[*si1] = db_power[i];
			answersM[*si1] = power_ratio[i];
		}


	resultsM = CONV.dBToPowerRatio(dbValueM);
	CHECK_CLOSE(answersM, resultsM, ERROR_LIMIT);

	initiatePowArr();
	// Check call with FloatsM1D parameter
	FloatM1D dbValueM1D(dbValue1D);
	FloatM1D answersM1D(ratio1D);
	FloatM1D resultsM1D;
	resultsM1D = CONV.dBToPowerRatio(dbValueM1D);
	CHECK_ARRAY_CLOSE(answersM1D, resultsM1D, asize, ERROR_LIMIT);


	// Check call with FloatsM2D parameter
	FloatM2D dbValueM2D(dbValue2D);
	FloatM2D answersM2D(ratio2D);
	FloatM2D resultsM2D;

	resultsM2D = CONV.dBToPowerRatio(dbValueM2D);
	CHECK_ARRAY2D_CLOSE(answersM2D, resultsM2D, asize2, asize, ERROR_LIMIT);

}

//------------------------------------------------------------------------------
//
//	Mag Ratio To dBc
//  Single Site Test
//
//------------------------------------------------------------------------------

TEST(MagRatioTodBc_S)
{
	FloatS ratio;
	FloatS result;
	// Check call with FloatS parameter
	ratio = 20.5;
	result = CONV.MagRatioTodBc(ratio);
	CHECK_CLOSE(0.0 ,result, ERROR_LIMIT);

	// Check for zero value
	// zero value is replaced by 1e-12 value;
	ratio = 0;
	result = CONV.MagRatioTodBc(ratio);
	CHECK_CLOSE(0.0 ,result, ERROR_LIMIT);
	
	// Error check- negative value
	ratio = -6;
	result = CONV.MagRatioTodBc(ratio);

	double dRatio;
	double dResult;
	// Check call with FloatS parameter
	dRatio = 20.5;
	dResult = CONV.MagRatioTodBc(dRatio);
	CHECK_CLOSE(0.0, dResult, ERROR_LIMIT);

	initiateMagCArr();
	// Check call with FloatsS1D parameter
	FloatS1D results1D; 

	results1D = CONV.MagRatioTodBc(ratio1D);
	CHECK_ARRAY_CLOSE(dbValue1D,results1D,asize,ERROR_LIMIT);
	
	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	// MaxValue is 100  
	ratio1D[3] = 0;
	results1D = CONV.MagRatioTodBc(ratio1D);
	CHECK_CLOSE(-6193.05 ,results1D[3], ERROR_LIMIT);

	
	// Error Check
	ratio1D[2] = -6.1;
	results1D = CONV.MagRatioTodBc(ratio1D);
	// Error Check
	ratio1D = FloatS1D(asize,-6.2);
	results1D = CONV.MagRatioTodBc(ratio1D);

	// Check call with FloatsS2D parameter
	FloatS2D results2D;
	results2D = CONV.MagRatioTodBc(ratio2D);
	CHECK_ARRAY2D_CLOSE(dbValue2D, results2D, asize2, asize, ERROR_LIMIT);

	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	// MaxValue is 100  
	ratio2D[1][3] = 0;
	results2D = CONV.MagRatioTodBc(ratio2D);
	CHECK_CLOSE(-6193.05 ,results2D[1][3], ERROR_LIMIT);

	
	// Error Check
	ratio2D[1][3] = -6.3;
	results2D = CONV.MagRatioTodBc(ratio2D);

	// Error Check
	ratio2D = FloatS2D(asize2,asize, -6.4);
	results2D = CONV.MagRatioTodBc(ratio2D);

}

//------------------------------------------------------------------------------
//
//	Mag Ratio To dBc
//  Multi Site Test
//
//------------------------------------------------------------------------------


TEST(MagRatioTodBc_M)
{
	FloatM ratioM;
	FloatM resultM;
	
	SiteIter si1;

	// Check call with FloatM parameter
	ratioM = 22.5;
	resultM = CONV.MagRatioTodBc(ratioM);
	CHECK_CLOSE(FloatM(0.0),resultM, ERROR_LIMIT);

	// Error check
	ratioM[SITE_1] = 0;
	resultM = CONV.MagRatioTodBc(ratioM);
	CHECK_CLOSE(FloatM(0.0),resultM, ERROR_LIMIT);

	// Error check
	ratioM[SITE_1] = -7;
	resultM = CONV.MagRatioTodBc(ratioM);

	initiateMagCArr();

	// Check call with FloatsM1D parameter
	FloatM1D ratioM1D(ratio1D);
	FloatM1D answersM1D(dbValue1D);
	FloatM1D resultsM1D; 

	resultsM1D = CONV.MagRatioTodBc(ratioM1D);
	CHECK_ARRAY_CLOSE(answersM1D,resultsM1D,asize, ERROR_LIMIT);
	
	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	// MaxValue is 100  
	ratioM1D[SITE_2][3] = 0;
	resultsM1D = CONV.MagRatioTodBc(ratioM1D);
	CHECK_CLOSE(-6193.05,resultsM1D[SITE_2][3],ERROR_LIMIT);

	// Error Check
	ratioM1D[SITE_2][2] = -7.1;
	resultsM1D = CONV.MagRatioTodBc(ratioM1D);
	// Error Check 
	ratioM1D[SITE_2] = FloatS1D(asize,-7.2);
	resultsM1D = CONV.MagRatioTodBc(ratioM1D);

	// Check call with FloatsM2D parameter
	FloatM2D ratioM2D(ratio2D);
	FloatM2D answersM2D(dbValue2D);
	FloatM2D resultsM2D;
	
	resultsM2D = CONV.MagRatioTodBc(ratioM2D);
	CHECK_ARRAY2D_CLOSE(answersM2D, resultsM2D, asize2, asize, ERROR_LIMIT);

	// Check for zero value
	// zero value is replaced by std::numeric_limits<double>::min();
	// MaxValue is 100  
	ratioM2D[SITE_3][1][2] = 0;
	resultsM2D = CONV.MagRatioTodBc(ratioM2D);
	CHECK_CLOSE(-6193.05,resultsM2D[SITE_3][1][2],ERROR_LIMIT);

	
	// Error Check
	ratioM2D[SITE_3][0][3] = -7.3;
	resultsM2D = CONV.MagRatioTodBc(ratioM2D);

	// Error Check
	ratioM2D[SITE_3] = FloatS2D(2,4, -7.4);
	resultsM2D = CONV.MagRatioTodBc(ratioM2D);


}

//------------------------------------------------------------------------------
//
//	Test MaskBits 
//  Single Site Test
//
//------------------------------------------------------------------------------

TEST(MaskBits_S1D)
{
	std::cout << "-------\nStarting MaskBits_S1D test.\n";
	UnsignedS1D InArray, OutArray,answers1D;
	UnsignedS Mask,MaskLen,Incr1,Start2,Incr2,Len;

	Mask = 0xFF00; MaskLen = 32; Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 4;
	// Check if InArray is 0 length
	InArray.Resize(0);
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	

	// Check if MaskLen > 32
	MaskLen = 33;
	InArray.Resize(4);
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	
	// Check if Incr1 = 0;  Len = 0;
	MaskLen = 32; Incr1 = 0;  Len = 0;
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	

	// Check if inArrSize <= lastIndex;
	// lastIndex = Len*Incr1*MaskLen/32;
	InArray.Resize(4);
	MaskLen = 20; 
	Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 7; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	

    InArray.Resize(4);
    InArray[0] = 0xAAFFBBFF;
    InArray[1] = 0xCCFFDD67;
    InArray[2] = 0xEEFF77FF;
    InArray[3] = 0x11FF22FF;
    OutArray.Resize(10,5,SV_CONTENT_LOSE);
    CONV.MaskBits(InArray, 0xFF00, 16, 1, OutArray, 1, 1, 4);
    // results are: 0, 0xBB, 0xAA, 0xDD, 0xCC, 0, 0, 0, 0, 0 
	answers1D.Resize(10,0,SV_CONTENT_LOSE);
	answers1D[1]=0xBB;answers1D[2]=0xAA;answers1D[3]=0xDD;answers1D[4]=0xCC;
    // Checking that OutArray is not shortened, if an output array larger than the results (4) need
	CHECK_EQUAL(10,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 10);


	// Per-Element Output Mode , Incr2 > 0
    OutArray.Resize(2,5,SV_CONTENT_LOSE);
	InArray.Resize(2);
	InArray[0] = 0xAAFFBBFF; InArray[1] = 0xCCFFDD67;
//	mask_bits(array1, 0xFF00, 16, 1, array2, 0, 1, 4)
//	after execution:
//	OutArray[0] = 0xBB, OutArray[1] = 0xAA,
//	OutArray[2] = 0xDD, OutArray[3] = 0xCC
	answers1D.Resize(4);
	answers1D[0]=0xBB;answers1D[1]=0xAA;answers1D[2]=0xDD;answers1D[3]=0xCC;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 4);

	
	InArray.Resize(2);
	InArray[0] = 0xAAFFBBFF; InArray[1] = 0xCCFFDD67;
//	If the Start2 = 4 and Incr2 = 2
//	mask_bits(array1, 0xFF00, 16, 1, array2, 4, 2, 4)
//	after execution:
//	OutArray[Start2-1] = 0xBB, OutArray[6] = 0xAA,
//	OutArray[8] = 0xDD, OutArray[10] = 0xCC
//	and other array elements are set to 0.
	answers1D.Resize(11,0,SV_CONTENT_LOSE);
	answers1D[4]=0xBB;answers1D[6]=0xAA;answers1D[8]=0xDD;answers1D[10]=0xCC;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 1; Start2 = 4; Incr2 = 2; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(11,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 11);
	
	InArray.Resize(4);
	InArray[0] = 0xAAFFBBFF; InArray[1] = 0xCCFFDD67;
	InArray[2] = 0xEEFF77FF; InArray[3] = 0x11FF22FF;
//	If Incr1 = 2, then alternate input frames get skipped:
//	mask_bits(array1, 0xFF00, 16, 2, array2, 0, 1, 4)
//	after execution:
//	OutArray[0] = 0xBB, OutArray[1] = 0xDD,
//	OutArray[2] = 0x77, OutArray[3] = 0x22
    OutArray.Resize(4,0,SV_CONTENT_LOSE);
	answers1D.Resize(4,0,SV_CONTENT_LOSE);
	answers1D[0]=0xBB;answers1D[1]=0xDD;answers1D[2]=0x77;answers1D[3]=0x22;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 2; Start2 = 0; Incr2 = 1; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 4);
	
	InArray.Resize(2);
	InArray[0] = 0xAAFFBBFF; InArray[1] = 0xCCFFDD67;
//	if a user has data captured in a stream of	contiguous data, 
//	and wants to divide it into array elements of 12 bits each:
//	mask_bits(array1, 0xFFF, 12, 1, array2, 0, 1, 4)
//	after execution:
//	OutArray[0] = 0xBFF, OutArray[1] = 0xFFB,
//	OutArray[2] = 0x7AA, OutArray[3] = 0xDD6
//	Note that the third output result shows how the third bit-stream
//	frame straddles the first and second input array elements.
	answers1D.Resize(4,0,SV_CONTENT_LOSE);
	answers1D[0]=0xBFF;answers1D[1]=0xFFB;answers1D[2]=0x7AA;answers1D[3]=0xDD6;
	Mask = 0xFFF; MaskLen = 12; Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 4);

    // Check of call with numeric parameters 	
    OutArray.Resize(1,0,SV_CONTENT_LOSE);
	InArray.Resize(1);
	InArray[0] = 0xA5B5CD55;
	answers1D.Resize(1,0,SV_CONTENT_LOSE);
	answers1D[0]=0xABCD;
	CONV.MaskBits(InArray,0xF0F0FF00,32,1,OutArray,0,1,1);	
	CHECK_EQUAL(1,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 1);
	
    // Check of call with MaskLen = 0, 
	// zero value must be replaced in function by value 32 
	MaskLen = 0;
	CONV.MaskBits(InArray,0xF0F0FF00,MaskLen,1,OutArray,0,1,1);	
	CHECK_EQUAL(1,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 1);

//  Bit Stream Output Mode - Incr2 = 0
	
//	masking and compressing are executed as in Per- Element Output Mode. 
//	However, results are written to the output
//	array as another bit stream. Parameter Start2 is ignored, the
//	output stream always starts in the first output array element.
	InArray.Resize(2);
	InArray[0] = 0xAAFFBBFF; InArray[1] = 0xCCFFDD67;
//	mask_bits(array1, 0xFF00, 16, 1, array2, 0, 0, 4)
//	after execution:
//	OutArray[0] = 0xCCDDAABB, OutArray[1] = 0x0,
//	OutArray[2] = 0x0, OutArray[3] = 0x0.
    OutArray.Resize(4,0,SV_CONTENT_LOSE);
	answers1D.Resize(4,0,SV_CONTENT_LOSE);
	answers1D[0]=0xCCDDAABB;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 1; Start2 = 0; Incr2 = 0; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 4);

	InArray[0] = 0xAAFFBBFF; InArray[1] = 0xCCFFDD67;
//	mask_bits(array1, 0xFFF0, 16, 1, array2, 0, 0, 4)
//	after execution:
//	OutArray[0] = 0xD6AAFBBF, OutArray[1] = 0xCCFD,
//	OutArray[2] = 0x0, OutArray[3] = 0x0.
	answers1D.Resize(4,0,SV_CONTENT_LOSE);
	answers1D[0]=0xD6AAFBBF;answers1D[1]=0xCCFD;
	Mask = 0xFFF0; MaskLen = 16; Incr1 = 1; Start2 = 0; Incr2 = 0; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 4);


	InArray[0] = 0xA89E5BD4; InArray[1] = 0xCA4B8D67;
	//	mask_bits(array1, 0xFF00F, 20, 1, array2, 0, 0, 3)
	//	after execution:
	//	OutArray[0] = 0x4D679E54, OutArray[1] = 0xA,
	//	OutArray[2] = 0x0 
    OutArray.Resize(2,0,SV_CONTENT_LOSE);
	answers1D.Resize(4,0,SV_CONTENT_LOSE);
	answers1D[0]=0x4D679E54;answers1D[1]=0xA;
	Mask = 0xFF00F; MaskLen = 20; Incr1 = 1; Start2 = 0; Incr2 = 0; Len = 3; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(3,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answers1D, OutArray, 3);
}

//------------------------------------------------------------------------------
//
//	Test MaskBits 
//  Multi Site Test
//
//------------------------------------------------------------------------------

TEST(MaskBits_M1D)
{
	std::cout << "-------\nStarting MaskBits_M1D test.\n";
	UnsignedM1D InArray, OutArray,answersM1D;
	UnsignedS1D InArrayS1D, initS1D;
	UnsignedS Mask,MaskLen,Incr1,Start2,Incr2,Len;

	Mask = 0xFF00; MaskLen = 32; Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 4;
	// Check if InArray is 0 length
	InArray.Resize(0);
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	

	// Check if MaskLen > 32
	MaskLen = 33;
	InArray.Resize(4);
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	
	// Check if Incr1 = 0;  Len = 0;
	MaskLen = 32; Incr1 = 0;  Len = 0;
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	

	// Check if inArrSize <= lastIndex;
	// lastIndex = Len*Incr1*MaskLen/32;
	InArray.Resize(4);
	MaskLen = 20;Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 7; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	

    InArray.Resize(4);
    InArrayS1D.Resize(4);
    InArrayS1D[0] = 0xAAFFBBFF;
    InArrayS1D[1] = 0xCCFFDD67;
    InArrayS1D[2] = 0xEEFF77FF;
    InArrayS1D[3] = 0x11FF22FF;
	InArray = InArrayS1D;
    OutArray.Resize(10,5,SV_CONTENT_LOSE);
    CONV.MaskBits(InArray, 0xFF00, 16, 1, OutArray, 1, 1, 4);
    // results are: 0, 0xBB, 0xAA, 0xDD, 0xCC, 0, 0, 0, 0, 0 
	answersM1D.Resize(10,0,SV_CONTENT_LOSE);
	initS1D.Resize(10,0,SV_CONTENT_LOSE);
	initS1D[1]=0xBB;initS1D[2]=0xAA;initS1D[3]=0xDD;initS1D[4]=0xCC;
	answersM1D = initS1D;
    // Checking that OutArray is not shortened, if an output array larger than the results(4) need
	CHECK_EQUAL(10,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 10);

    
    
	// Per-Element Output Mode , Incr2 > 0
	InArray.Resize(2);
	InArrayS1D.Resize(2);
	InArrayS1D[0] = 0xAAFFBBFF; InArrayS1D[1] = 0xCCFFDD67;
	InArray = InArrayS1D;
//	mask_bits(array1, 0xFF00, 16, 1, array2, 0, 1, 4)
//	after execution:
//	OutArray[0] = 0xBB, OutArray[1] = 0xAA,
//	OutArray[2] = 0xDD, OutArray[3] = 0xCC
    OutArray.Resize(4,0,SV_CONTENT_LOSE);
	answersM1D.Resize(4);
	initS1D.Resize(4);
	initS1D[0]=0xBB;initS1D[1]=0xAA;initS1D[2]=0xDD;initS1D[3]=0xCC;
	answersM1D = initS1D;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 4);

	
	InArray.Resize(2);
	InArrayS1D.Resize(2);
	InArrayS1D[0] = 0xAAFFBBFF; InArrayS1D[1] = 0xCCFFDD67;
	InArray = InArrayS1D;
//	If the Start2 = 4 and Incr2 = 2
//	mask_bits(array1, 0xFF00, 16, 1, array2, 4, 2, 4)
//	after execution:
//	OutArray[Start2-1] = 0xBB, OutArray[6] = 0xAA,
//	OutArray[8] = 0xDD, OutArray[10] = 0xCC
//	and other array elements are set to 0.
	answersM1D.Resize(11,0,SV_CONTENT_LOSE);
	initS1D.Resize(11,0,SV_CONTENT_LOSE);
	initS1D[4]=0xBB;initS1D[6]=0xAA;initS1D[8]=0xDD;initS1D[10]=0xCC;
	answersM1D = initS1D;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 1; Start2 = 4; Incr2 = 2; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(11,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 11);
	
    OutArray.Resize(4,0,SV_CONTENT_LOSE);
	InArray.Resize(4);
	InArrayS1D.Resize(4);
	InArrayS1D[0] = 0xAAFFBBFF; InArrayS1D[1] = 0xCCFFDD67;
	InArrayS1D[2] = 0xEEFF77FF; InArrayS1D[3] = 0x11FF22FF;
	InArray = InArrayS1D;
//	If Incr1 = 2, then alternate input frames get skipped:
//	mask_bits(array1, 0xFF00, 16, 2, array2, 0, 1, 4)
//	after execution:
//	OutArray[0] = 0xBB, OutArray[1] = 0xDD,
//	OutArray[2] = 0x77, OutArray[3] = 0x22
	answersM1D.Resize(4,0,SV_CONTENT_LOSE);
	initS1D.Resize(4,0,SV_CONTENT_LOSE);
	initS1D[0]=0xBB;initS1D[1]=0xDD;initS1D[2]=0x77;initS1D[3]=0x22;
	answersM1D = initS1D;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 2; Start2 = 0; Incr2 = 1; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 4);
	
	InArray.Resize(2);
	InArrayS1D.Resize(2);
	InArrayS1D[0] = 0xAAFFBBFF; InArrayS1D[1] = 0xCCFFDD67;
	InArray = InArrayS1D;
//	if a user has data captured in a stream of	contiguous data, 
//	and wants to divide it into array elements of 12 bits each:
//	mask_bits(array1, 0xFFF, 12, 1, array2, 0, 1, 4)
//	after execution:
//	OutArray[0] = 0xBFF, OutArray[1] = 0xFFB,
//	OutArray[2] = 0x7AA, OutArray[3] = 0xDD6
//	Note that the third output result shows how the third bit-stream
//	frame straddles the first and second input array elements.
	answersM1D.Resize(4,0,SV_CONTENT_LOSE);
	initS1D.Resize(4,0,SV_CONTENT_LOSE);
	initS1D[0]=0xBFF;initS1D[1]=0xFFB;initS1D[2]=0x7AA;initS1D[3]=0xDD6;
	answersM1D = initS1D;
	Mask = 0xFFF; MaskLen = 12; Incr1 = 1; Start2 = 0; Incr2 = 1; Len = 4; 
	CONV.MaskBits(InArray,Mask,MaskLen,Incr1,OutArray,Start2,Incr2,Len);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 4);
     

    // Check of call with numeric parameters 	
    OutArray.Resize(1,0,SV_CONTENT_LOSE);
	InArray.Resize(1);
	InArrayS1D.Resize(1);
	InArrayS1D[0] = 0xA5B5CD55;
	InArray = InArrayS1D;
	answersM1D.Resize(1,0,SV_CONTENT_LOSE);
	initS1D.Resize(1,0,SV_CONTENT_LOSE);
	initS1D[0]=0xABCD;
	answersM1D = initS1D;
	CONV.MaskBits(InArray,0xF0F0FF00,32,1,OutArray,0,1,1);	
	CHECK_EQUAL(1,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 1);
	
    // Check of call with MaskLen = 0, 
	// zero value must be replaced in function by value 32 
	MaskLen = 0;
	CONV.MaskBits(InArray,0xF0F0FF00,MaskLen,1,OutArray,0,1,1);	
	CHECK_EQUAL(1,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 1);

	
//  Bit Stream Output Mode - Incr2 = 0
	
//	masking and compressing are executed as in Per- Element Output Mode. 
//	However, results are written to the output
//	array as another bit stream. Parameter Start2 is ignored, the
//	output stream always starts in the first output array element.
	InArray.Resize(2);
	InArrayS1D.Resize(2);
	InArrayS1D[0] = 0xAAFFBBFF; InArrayS1D[1] = 0xCCFFDD67;
	InArray = InArrayS1D;
//	mask_bits(array1, 0xFF00, 16, 1, array2, 0, 0, 4)
//	after execution:
//	OutArray[0] = 0xCCDDAABB, OutArray[1] = 0x0,
//	OutArray[2] = 0x0, OutArray[3] = 0x0.
    OutArray.Resize(3,0,SV_CONTENT_LOSE);
	answersM1D.Resize(4,0,SV_CONTENT_LOSE);
	initS1D.Resize(4,0,SV_CONTENT_LOSE);
	initS1D[0]=0xCCDDAABB;
	answersM1D = initS1D;
	Mask = 0xFF00; MaskLen = 16; Incr1 = 1; Start2 = 0; Incr2 = 0; Len = 4; 
	CONV.MaskBits(InArray,0xFF00,16,1,OutArray,0,0,4);	
	CHECK_EQUAL(4,OutArray.GetSize());
	CHECK_ARRAY_EQUAL(answersM1D, OutArray, 4);
}


//------------------------------------------------------------------------------
// Template function compares for equality all columns of 2 arrays except the i-th  
// 
//------------------------------------------------------------------------------
template <class T, class U> 
bool check_equal(const T& arr2d_before, const T& arr2d, 
				 unsigned int dim1, unsigned int dim2, unsigned int i, 
				 U& a, U& b)
{
	unsigned int j, col;

	for (col = 0; col < dim1; col++) {
		if (col != i)
			for (j = 0; j < dim2; j++) {
				if(arr2d_before[j][col] != arr2d[j][col]){
					a = arr2d_before[j][col];
					b = arr2d[j][col];
					return false;
				}					
			}
	}
	return  true;
}

//------------------------------------------------------------------------------
//
//	Scatters elements of a one-dimensional array into a two-dimensional 
//  
//
//------------------------------------------------------------------------------
const unsigned int SCT_1size = 5;
const unsigned int SCT_2size = 4;

const int scatter1D[SCT_2size] = { 2, 4, 8, 16};

const int scatter2D[SCT_2size][SCT_1size] = {	 2,  3,  5,  7, 11,
												13, 17, 19, 21, 23,
												25, 29, 31, 37, 41, 
												43, 47, 53, 59, 61 												
											};

TEST(Scatter1D_IntS)
{
	IntS2D arr2d_test(SCT_2size, SCT_1size);
	IntS1D arr1d_test(SCT_2size);
	IntS index;

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for (i = 0; i < SCT_2size; i ++)
	{
		arr1d_test[i] = scatter1D[i];

		for (j = 0; j < SCT_1size; j ++)
		{
			arr2d_test[i][j] = scatter2D[i][j];
		}
	}

	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d_test, arr2d_test, 6);

	// Error Check (dims are different)
	IntS1D arr1d_test2(SCT_2size+1);

	for (i = 0; i < SCT_2size; i ++)
	{
		arr1d_test2[i] = scatter1D[i];
	}

	arr1d_test2[SCT_2size] = scatter1D[0];
	CONV.Scatter1D(arr1d_test2, arr2d_test, 3);

	//////////////////////
	// Copying

	IntS2D arr2d_before;
	int a=0, b=1;
	 
	for (i = 0; i < SCT_1size; i++){

		arr2d_before = arr2d_test;

		CONV.Scatter1D(arr1d_test, arr2d_test, i);

		for (j = 0; j < SCT_2size; j++) {
			CHECK_EQUAL(scatter1D[j], arr2d_test[j][i]);
		}
		
		if(!check_equal(arr2d_before, arr2d_test, SCT_1size, SCT_2size, i, a, b) )
			CHECK_EQUAL(a,b);

	}


	cout << "Scatter1D_IntS passed\n" ;
}


////////////////////////////////////////////////////////////////
// 
// 

const unsigned int SCT_1Usize = 3;
const unsigned int SCT_2Usize = 4;

const unsigned scatter1UD[SCT_2Usize] = { 2, 4, 8, 16};

const unsigned scatter2UD[SCT_2Usize][SCT_1Usize] = {	 2,  3,  5,
												13, 17, 19,
												25, 29, 31,
												43, 47, 53,
											};

TEST(Scatter1D_UnsignedS)
{
	UnsignedS2D arr2d(SCT_2Usize, SCT_1Usize);
	UnsignedS1D arr1d(SCT_2Usize);
	IntS index;

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for (i = 0; i < SCT_2Usize; i ++)
	{
		arr1d[i] = scatter1UD[i];

		for (j = 0; j < SCT_1Usize; j ++)
		{
			arr2d[i][j] = scatter2UD[i][j];
		}
	}

	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d, arr2d, 6);

	// Error Check (dims are different)
	UnsignedS1D arr1d_test2(SCT_2Usize+1);

	for (i = 0; i < SCT_2Usize; i ++)
	{
		arr1d_test2[i] = scatter1UD[i];
	}

	arr1d_test2[SCT_2Usize] = scatter1UD[0];
	CONV.Scatter1D(arr1d_test2, arr2d, 3);

	//////////////////////
	// Copying
	UnsignedS2D arr2d_before;
	unsigned int a=0, b=1;
	 
	for (i = 0; i < SCT_1Usize; i++){

		arr2d_before = arr2d;

		CONV.Scatter1D(arr1d, arr2d, i);
		
		for (j = 0; j < SCT_2Usize; j++)
		{
			CHECK_EQUAL(scatter1UD[j], arr2d[j][i]);
		}

		if(!check_equal(arr2d_before, arr2d, SCT_1Usize,SCT_2Usize, i, a, b) )
			CHECK_EQUAL(a,b);

	}

	
	cout << "Scatter1D_UnsignedS passed\n" ;
}
////////////////////////////////////////////////////////////////
// 
// 

const unsigned int SCT_1Fsize = 3;
const unsigned int SCT_2Fsize = 4;

const double scatter1FD[SCT_2Fsize] = { 2.2, 4.5, 8.7, 16.3};

const double scatter2FD[SCT_2Fsize][SCT_1Fsize] = {	 2.9,  3.61,  5.12,
												13.85, 17.2, 19.001,
												25.3, 29.65, 31.02,
												43.25, 47.21, 53.58,
											};

TEST(Scatter1D_FloatS)
{
	FloatS2D arr2d(SCT_2Usize, SCT_1Usize);
	FloatS1D arr1d(SCT_2Usize);
	IntS index;

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for (i = 0; i < SCT_2Fsize; i ++)
	{
		arr1d[i] = scatter1FD[i];

		for (j = 0; j < SCT_1Fsize; j ++)
		{
			arr2d[i][j] = scatter2FD[i][j];
		}
	}

	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d, arr2d, 6);
	
	// Error Check (dims are different)
	FloatS1D arr1d_test2(SCT_2Fsize+1);

	for (i = 0; i < SCT_2Fsize; i ++)
	{
		arr1d_test2[i] = scatter1FD[i];
	}

	arr1d_test2[SCT_2Fsize] = scatter1FD[0];
	CONV.Scatter1D(arr1d_test2, arr2d, 3);

	//////////////////////
	// Copying
	FloatS2D arr2d_before;
	double a=0, b=1;

	for (i = 0; i < SCT_1Usize; i++){

		arr2d_before = arr2d;

		CONV.Scatter1D(arr1d, arr2d, i);

		for (j = 0; j < SCT_2Fsize; j++)
		{
			CHECK_EQUAL(scatter1FD[j], arr2d[j][i]);
		}
		if(!check_equal(arr2d_before, arr2d, SCT_1Usize, SCT_2Usize, i, a, b) )
			CHECK_EQUAL(a,b);
	}

	cout << "Scatter1D_FloatS passed\n" ;
}

////////////////////////////////////////////////////////////////
// 
// 

const unsigned int SCT_1Bsize = 6;
const unsigned int SCT_2Bsize = 5;

const bool scatter1BD[SCT_2Bsize] = { 1, 0, 1, 0, 1};

const bool scatter2BD[SCT_2Bsize][SCT_1Bsize] = { 0,0,0,0,0,0,
												  1,1,1,1,1,1,
												  0,0,0,0,0,0,
												  1,1,1,1,1,1,
												  0,0,0,0,0,0,
											};

TEST(Scatter1D_BoolS)
{
	BoolS2D arr2d(SCT_2Bsize, SCT_1Bsize);
	BoolS1D arr1d(SCT_2Bsize);
	IntS index;

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for (i = 0; i < SCT_2Bsize; i ++)
	{
		arr1d[i] = scatter1BD[i];

		for (j = 0; j < SCT_1Bsize; j ++)
		{
			arr2d[i][j] = scatter2BD[i][j];
		}
	}

	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d, arr2d, 6);

	// Error Check (dims are different)
	BoolS1D arr1d_test2(SCT_2Bsize+1);

	for (i = 0; i < SCT_2Bsize; i ++)
	{
		arr1d_test2[i] = scatter1BD[i];
	}

	arr1d_test2[SCT_2Bsize] = scatter1BD[0];
	CONV.Scatter1D(arr1d_test2, arr2d, 3);

	//////////////////////
	// Copying
	BoolS2D arr2d_before;
	bool a=0, b=1;
	 
	for (i = 0; i < SCT_1Bsize; i++){

		arr2d_before = arr2d;

		CONV.Scatter1D(arr1d, arr2d, i);

		for (j = 0; j < SCT_2Bsize; j++)
		{
			CHECK_EQUAL(scatter1BD[j], arr2d[j][i]);
		}

		if(!check_equal(arr2d_before, arr2d, SCT_1Bsize, SCT_2Bsize, i, a, b) )
			CHECK_EQUAL(a,b);
	}

	cout << "Scatter1D_BoolS passed\n" ;
}

////////////////////////////////////////////////////////////////
// 
// 
const StringS scatter1SD[SCT_2size] = { "2", "4", "8", "16"};

const StringS scatter2SD[SCT_2size][SCT_1size] = {	 "2",  "3",  "5",  "7", "11",
												"13", "17, 19", "21", "23",
												"25", "29, 31", "37", "41", 
												"43", "47, 53", "59", "61" 												
											};

TEST(Scatter1D_StringS)
{
	StringS2D arr2d_test(SCT_2size, SCT_1size);
	StringS1D arr1d_test(SCT_2size);
	IntS index;

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for (i = 0; i < SCT_2size; i ++)
	{
		arr1d_test[i] = scatter1SD[i];

		for (j = 0; j < SCT_1size; j ++)
		{
			arr2d_test[i][j] = scatter2SD[i][j];
		}
	}

	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d_test, arr2d_test, 6);

	// Error Check (dims are different)
	StringS1D arr1d_test2(SCT_2size+1);

	for (i = 0; i < SCT_2size; i ++)
	{
		arr1d_test2[i] = scatter1SD[i];
	}

	arr1d_test2[SCT_2size] = scatter1SD[0];
	CONV.Scatter1D(arr1d_test2, arr2d_test, 3);


	//////////////////////
	// Copying
	StringS2D arr2d_before;
	StringS a="0", b="1";
	 
	for (i = 0; i < SCT_1size; i++){

		arr2d_before = arr2d_test;

		CONV.Scatter1D(arr1d_test, arr2d_test, i);

		for (j = 0; j < SCT_2size; j++)
		{
			CHECK_EQUAL(scatter1SD[j], arr2d_test[j][i]);
		}
		if(!check_equal(arr2d_before, arr2d_test, SCT_1size, SCT_2size, i, a, b) )
			CHECK_EQUAL(a,b);

	}

	cout << "Scatter1D_StringS passed\n" ;
}

////////////////////////////////////////////////////////////////
// 
// 

TEST(Scatter1D_IntM)
{
	IntM2D arr2d_M(SCT_2size, SCT_1size);
	IntM1D arr1d_M(SCT_2size);

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		
		for (i = 0; i < SCT_2size; i ++)
		{
			arr1d_M[*si1][i] = scatter1D[i];
	
			for (j = 0; j < SCT_1size; j ++)
			{
				arr2d_M[*si1][i][j] = scatter2D[i][j];
			}
		}
	}
	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d_M, arr2d_M, 6);


	// Error Check (dims are different)
	IntM1D arr1d_test2(SCT_2size+1);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < SCT_2size; i ++)
		{
			arr1d_test2[*si1][i] = scatter1D[i];
		}

		arr1d_test2[*si1][SCT_2size] = scatter1D[0];
	}

	
	CONV.Scatter1D(arr1d_test2, arr2d_M, 3);


	//////////////////////
	// Copying
	IntM2D arr2d_before;
	int a=0, b=1;
	 
	for (i = 0; i < SCT_1size; i++){

		arr2d_before = arr2d_M;

		CONV.Scatter1D(arr1d_M, arr2d_M, i);

		for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
			for (j = 0; j < SCT_2size; j++)
			{
				CHECK_EQUAL(scatter1D[j], arr2d_M[*si1][j][i]);
			}

			if(!check_equal(arr2d_before[*si1], arr2d_M[*si1], SCT_1size, SCT_2size, i, a, b) )
				CHECK_EQUAL(a,b);
		}

	}


	cout << "Scatter1D_IntM passed\n" ;
}

////////////////////////////////////////////////////////////////
// 
// 
//

TEST(Scatter1D_UnsignedM)
{
	UnsignedM2D arr2d_M(SCT_2Usize, SCT_1Usize);
	UnsignedM1D arr1d_M(SCT_2Usize);

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		
		for (i = 0; i < SCT_2Usize; i ++)
		{
			arr1d_M[*si1][i] = scatter1UD[i];
	
			for (j = 0; j < SCT_1Usize; j ++)
			{
				arr2d_M[*si1][i][j] = scatter2UD[i][j];
			}
		}
			
	}
	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d_M, arr2d_M, 6);

	// Error Check (dims are different)
	UnsignedM1D arr1d_test2(SCT_2Usize+1);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < SCT_2Usize; i ++)
		{
			arr1d_test2[*si1][i] = scatter1UD[i];
		}

		arr1d_test2[*si1][SCT_2Usize] = scatter1UD[0];
	}

	
	CONV.Scatter1D(arr1d_test2, arr2d_M, 3);


	//////////////////////
	// Copying
	UnsignedM2D arr2d_before;
	unsigned int a=0, b=1;
	 
	for (i = 0; i < SCT_1Usize; i++){

		arr2d_before = arr2d_M;

		CONV.Scatter1D(arr1d_M, arr2d_M, i);

		for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
			for (j = 0; j < SCT_2Usize; j++)
			{
				CHECK_EQUAL(scatter1UD[j], arr2d_M[*si1][j][i]);
			}

			if(!check_equal(arr2d_before[*si1], arr2d_M[*si1], SCT_1Usize, SCT_2Usize, i, a, b) )
				CHECK_EQUAL(a,b);
		}
	}


	cout << "Scatter1D_UnsignedM passed\n" ;
}

////////////////////////////////////////////////////////////////
// 
// 
//

TEST(Scatter1D_FloatM)
{
	FloatM2D arr2d_M(SCT_2Fsize, SCT_1Fsize);
	FloatM1D arr1d_M(SCT_2Fsize);

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		
		for (i = 0; i < SCT_2Fsize; i ++)
		{
			arr1d_M[*si1][i] = scatter1FD[i];
	
			for (j = 0; j < SCT_1Fsize; j ++)
			{
				arr2d_M[*si1][i][j] = scatter2FD[i][j];
			}
		}
			
	}

	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d_M, arr2d_M, 6);

	// Error Check (dims are different)
	FloatM1D arr1d_test2(SCT_2Fsize+1);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < SCT_2Fsize; i ++)
		{
			arr1d_test2[*si1][i] = scatter1FD[i];
		}

		arr1d_test2[*si1][SCT_2Fsize] = scatter1FD[0];
	}

	
	CONV.Scatter1D(arr1d_test2, arr2d_M, 3);

	//////////////////////
	// Copying
	FloatM2D arr2d_before;
	double a=0, b=1;
	 
	for (i = 0; i < SCT_1Fsize; i++){
		arr2d_before = arr2d_M;

		CONV.Scatter1D(arr1d_M, arr2d_M, i);

		for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
			for (j = 0; j < SCT_2Fsize; j++)
			{
				CHECK_EQUAL(scatter1FD[j], arr2d_M[*si1][j][i]);
			}

			if(!check_equal(arr2d_before[*si1], arr2d_M[*si1], SCT_1Fsize, SCT_2Fsize, i, a, b) )
				CHECK_EQUAL(a,b);

		}
	}
	cout << "Scatter1D_FloatM passed\n" ;
}


////////////////////////////////////////////////////////////////
// 
// 
//

TEST(Scatter1D_BoolM)
{
	BoolM2D arr2d_M(SCT_2Bsize, SCT_1Bsize);
	BoolM1D arr1d_M(SCT_2Bsize);

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		
		for (i = 0; i < SCT_2Bsize; i ++)
		{
			arr1d_M[*si1][i] = scatter1BD[i];
	
			for (j = 0; j < SCT_1Bsize; j ++)
			{
				arr2d_M[*si1][i][j] = scatter2BD[i][j];
			}
		}
			
	}
	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d_M, arr2d_M, 6);

	// Error Check (dims are different)
	BoolM1D arr1d_test2(SCT_2Bsize+1);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < SCT_2Bsize; i ++)
		{
			arr1d_test2[*si1][i] = scatter1BD[i];
		}

		arr1d_test2[*si1][SCT_2Bsize] = scatter1BD[0];
	}


	CONV.Scatter1D(arr1d_test2, arr2d_M, 3);

	//////////////////////
	// Copying
	BoolM2D arr2d_before;
	bool a=0, b=1;
	 
	for (i = 0; i < SCT_1Bsize; i++){

		arr2d_before = arr2d_M;

		CONV.Scatter1D(arr1d_M, arr2d_M, i);

		for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
			for (j = 0; j < SCT_2Bsize; j++)
			{
				CHECK_EQUAL(scatter1BD[j], arr2d_M[*si1][j][i]);
			}

			if(!check_equal(arr2d_before[*si1], arr2d_M[*si1], SCT_1Bsize, SCT_2Bsize, i, a, b) )
				CHECK_EQUAL(a,b);

		}
	}

	cout << "Scatter1D_BoolM passed\n" ;
}


////////////////////////////////////////////////////////////////
// 
// 
//

TEST(Scatter1D_StringM)
{
	StringM2D arr2d_M(SCT_2size, SCT_1size);
	StringM1D arr1d_M(SCT_2size);

	///////////////////////
	//Inilialize arrays
	unsigned int i, j;
	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		
		for (i = 0; i < SCT_2size; i ++)
		{
			arr1d_M[*si1][i] = scatter1SD[i];
	
			for (j = 0; j < SCT_1size; j ++)
			{
				arr2d_M[*si1][i][j] = scatter2SD[i][j];
			}
		}
			
	}
	//////////////////////
	// Errors 

	// Error Check (Index is out of bounds)
	CONV.Scatter1D(arr1d_M, arr2d_M, 100);

	// Error Check (dims are different)
	StringM1D arr1d_test2(SCT_2size+1);

	for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
		for (i = 0; i < SCT_2size; i ++)
		{
			arr1d_test2[*si1][i] = scatter1SD[i];
		}

		arr1d_test2[*si1][SCT_2size] = scatter1SD[0];
	}

	
	CONV.Scatter1D(arr1d_test2, arr2d_M, 3);
	
	//////////////////////
	// Copying

	StringM2D arr2d_before;
	StringS a="0", b="1";

	for (i = 0; i < SCT_1size; i++){

		arr2d_before = arr2d_M;

		CONV.Scatter1D(arr1d_M, arr2d_M, i);

		for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1){
			for (j = 0; j < SCT_2size; j++)
			{
				CHECK_EQUAL(scatter1SD[j], arr2d_M[*si1][j][i]);
			}
			if(!check_equal(arr2d_before[*si1], arr2d_M[*si1], SCT_1size, SCT_2size, i, a, b) )
				CHECK_EQUAL(a,b);

		}
	}

	cout << "Scatter1D_StringM passed\n" ;
}


////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  IntS2D array according to index
//
//------------------------------------------------------------------------------

const int gather_int[4][5] = {	11,12,13,14,15,
								21,22,23,24,25,
								31,32,33,34,35,
								41,42,43,44,45
							};


TEST(Gather_IntS2D)
{
	IntS2D arr_test(4, 5);
	int i, j;
	for (i = 0; i < 4; i ++)
	{
		for (j = 0; j < 5; j ++)
		{
			arr_test[i][j] = gather_int[i][j];
		}
	}
	IntS1D result;


	for (i = 0; i < 5; i++)
	{
		result = CONV.Gather1D(arr_test, i);
		for (j = 0; j < 4; j++)
		{
			CHECK_EQUAL(arr_test[j][i], result[j]);
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_IntS2D passed\n" ;
}

////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  UnsignedS2D array according to index
//
//------------------------------------------------------------------------------

const unsigned int gather_unsigned[4][5] = {	11,12,13,14,15,
												21,22,23,24,25,
												31,32,33,34,35,
												41,42,43,44,45
											};


TEST(Gather_UnsignedS2D)
{
	UnsignedS2D arr_test(4, 5);
	int i, j;
	for (i = 0; i < 4; i ++)
	{
		for (j = 0; j < 5; j ++)
		{
			arr_test[i][j] = gather_unsigned[i][j];
		}
	}
	UnsignedS1D result;


	for (i = 0; i < 5; i++)
	{
		result = CONV.Gather1D(arr_test, i);
		for (j = 0; j < 4; j++)
		{
			CHECK_EQUAL(arr_test[j][i], result[j]);
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_unsignedS2D passed\n" ;
}

////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  FloatS2D array according to index
//
//------------------------------------------------------------------------------

const float gather_float[4][5] = {	11.1,12.2,13.3,14.4,15.5,
									21.1,22.2,23.3,24.4,25.5,
									31.1,32.2,33.3,34.4,35.5,
									41.1,42.2,43.3,44.4,45.5
								};


TEST(Gather_FloatS2D)
{
	FloatS2D arr_test(4, 5);
	int i, j;
	for (i = 0; i < 4; i ++)
	{
		for (j = 0; j < 5; j ++)
		{
			arr_test[i][j] = gather_float[i][j];
		}
	}
	FloatS1D result;


	for (i = 0; i < 5; i++)
	{
		result = CONV.Gather1D(arr_test, i);
		for (j = 0; j < 4; j++)
		{
			CHECK_CLOSE(arr_test[j][i], result[j], 1e-10);
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_floatS2D passed\n" ;
}

////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  IntS2D array according to index
//
//------------------------------------------------------------------------------

const bool gather_bool[4][5] = {true,false,true,false,false,
								false,true,false,true,false,
								true,false,true,false,true,
								false,true,false,true,false
							};


TEST(Gather_BoolS2D)
{
	BoolS2D arr_test(4, 5);
	int i, j;
	for (i = 0; i < 4; i ++)
	{
		for (j = 0; j < 5; j ++)
		{
			arr_test[i][j] = gather_bool[i][j];
		}
	}
	BoolS1D result;


	for (i = 0; i < 5; i++)
	{
		result = CONV.Gather1D(arr_test, i);
		for (j = 0; j < 4; j++)
		{
			CHECK_EQUAL(arr_test[j][i], result[j]);
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_BoolS2D passed\n" ;
}


////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  StringS2D array according to index
//
//------------------------------------------------------------------------------

const char* gather_string[4][5] = {	"11","12","13","14","15",
									"21","22","23","24","25",
									"31","32","33","34","35",
									"41","42","43","44","45"
							};


TEST(Gather_StringS2D)
{
	StringS2D arr_test(4, 5);
	int i, j;
	for (i = 0; i < 4; i ++)
	{
		for (j = 0; j < 5; j ++)
		{
			arr_test[i][j] = gather_string[i][j];
		}
	}
	StringS1D result;

	for (i = 0; i < 5; i++)
	{
		result = CONV.Gather1D(arr_test, i);
		for (j = 0; j < 4; j++)
		{
			CHECK_EQUAL(arr_test[j][i], result[j]);
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());

	cout << "Gather_String2D passed\n" ;
}

////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  IntS2D array according to index
//
//------------------------------------------------------------------------------



TEST(Gather_IntM2D)
{
	IntM2D arr_test(4, 5);
	int i, j;
	SiteIter si;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 4; i ++)
		{
			for (j = 0; j < 5; j ++)
			{
				arr_test[*si][i][j] = gather_int[i][j] + (*si * 100);
			}
		}
	}	

	IntM1D result(arr_test.GetSize(2));

	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 5; i++)
		{
			result = CONV.Gather1D(arr_test, i);
			for (j = 0; j < 4; j++)
			{
				CHECK_EQUAL(arr_test[*si][j][i], result[*si][j]);
			}
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_IntM2D passed\n" ;
}

////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  UnsignedS2D array according to index
//
//------------------------------------------------------------------------------



TEST(Gather_UnsignedM2D)
{
	UnsignedM2D arr_test(4, 5);
	int i, j;
	SiteIter si;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 4; i ++)
		{
			for (j = 0; j < 5; j ++)
			{
				arr_test[*si][i][j] = gather_unsigned[i][j] + (*si * 100);
			}
		}
	}	

	UnsignedM1D result(arr_test.GetSize(2));

	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 5; i++)
		{
			result = CONV.Gather1D(arr_test, i);
			for (j = 0; j < 4; j++)
			{
				CHECK_EQUAL(arr_test[*si][j][i], result[*si][j]);
			}
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_UnsignedM2D passed\n" ;
}

////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  Gather_FloatM2D array according to index
//
//------------------------------------------------------------------------------



TEST(Gather_FloatM2D)
{
	FloatM2D arr_test(4, 5);
	int i, j;
	SiteIter si;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 4; i ++)
		{
			for (j = 0; j < 5; j ++)
			{
				arr_test[*si][i][j] = gather_float[i][j] + (*si * 100);
			}
		}
	}	

	FloatM1D result(arr_test.GetSize(2));

	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 5; i++)
		{
			result = CONV.Gather1D(arr_test, i);
			for (j = 0; j < 4; j++)
			{
				CHECK_EQUAL(arr_test[*si][j][i], result[*si][j]);
			}
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_FloatM2D passed\n" ;
}

////////////////////////////////////////////////////////////////////////
//------------------------------------------------------------------------------
//
//	Gather the 
//  Gather_BoolM2D array according to index
//
//------------------------------------------------------------------------------



TEST(Gather_BoolM2D)
{
	BoolM2D arr_test(4, 5);
	int i, j;
	SiteIter si;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 4; i ++)
		{
			for (j = 0; j < 5; j ++)
			{
				arr_test[*si][i][j] = j%2 == 0 ? gather_bool[i][j] : !gather_bool[i][j];
			}
		}
	}	

	BoolM1D result(arr_test.GetSize(2));

	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 5; i++)
		{
			result = CONV.Gather1D(arr_test, i);
			for (j = 0; j < 4; j++)
			{
				CHECK_EQUAL(arr_test[*si][j][i], result[*si][j]);
			}
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_BoolM2D passed\n" ;
}

TEST(Gather_StringM2D)
{
	StringM2D arr_test(4, 5);
	int i, j;
	SiteIter si;
	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 4; i ++)
		{
			for (j = 0; j < 5; j ++)
			{
				arr_test[*si][i][j] = gather_string[i][j];
			}
		}
	}	

	StringM1D result(arr_test.GetSize(2));

	for(si = ActiveSites.Begin(); !si.End(); ++si)
	{	
		for (i = 0; i < 5; i++)
		{
			result = CONV.Gather1D(arr_test, i);
			for (j = 0; j < 4; j++)
			{
				CHECK_EQUAL(arr_test[*si][j][i], result[*si][j]);
			}
		}
	}
	result = CONV.Gather1D(arr_test, 6);
	CHECK_EQUAL(0, result.GetSize());
	cout << "Gather_StringM2D passed\n" ;
}

} // The end of namespace


//////////////////////////////////////////////////////////////////////////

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

