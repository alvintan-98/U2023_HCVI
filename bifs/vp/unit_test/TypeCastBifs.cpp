#include "BaseObjSupport.h"
#include "Unison.h"
#include "unit_test/LtxSutMacros.h"
#include <math.h>



// Testing vector processing function - Fraction to Float
// Single site


static int intFractionValue[]  = 
       {0x00008000, 0x0000999a, 0x0000b334, 0x0000cccd,0x0000e667,
		0x00000000, 0x00001999,0x00003333,0x00004ccc,0x00006666};
static double dvalue[10] = {-1.0, -0.8, -0.6, -0.4, -0.2, 0.0, 0.2, 0.40, 0.6, 0.8};
static double dvalueIncr1[5] = {-1.0, -0.6, -0.2, 0.2, 0.6};
static double dvalueIncr2[10] = {-1.0, 0, -0.8, 0, -0.6, 0.0, -0.4, 0, -0.2, 0};


TEST(VP_FractToFloat_S)
{
    IntS1D InpArrInt(10);
    UnsignedS1D InpArrUn(10);
    FloatS1D Result(10);
	std::cout << "-------\nStarting VP_FractToFloat_S test\n";

	// Cheking call for IntS1D type array 
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.FractionalToFloat(InpArrInt,0,Result,0,0,16);
    // Checking - last index value must be less than size of input or output arrays
    VP.FractionalToFloat(InpArrInt,2,Result,1,10,16);
	// Checking - last index value must be less than size of output array
    VP.FractionalToFloat(InpArrInt,1,Result,2,10,16);
    // Numbewr of Bits must in range from 4 to 32
    VP.FractionalToFloat(InpArrInt,1,Result,1,10,3);
    VP.FractionalToFloat(InpArrInt,1,Result,1,10,33);

    
	for (int i = 0; i < 10; i++)
	{
		InpArrInt[i] = intFractionValue[i];
		InpArrUn[i] = intFractionValue[i];
	}

    VP.FractionalToFloat(InpArrInt,1,Result,1,10,16);
    CHECK_ARRAY_CLOSE(dvalue, Result, 10 , 0.001);

    // Checking with Incr1 = 2
    Result = 0;
    VP.FractionalToFloat(InpArrInt,2,Result,1,5,16);
    CHECK_ARRAY_CLOSE(dvalueIncr1, Result, 5 , 0.001);

    // Checking with Incr2 = 2
    Result = 0;
    VP.FractionalToFloat(InpArrInt,1,Result,2,5,16);
    CHECK_ARRAY_CLOSE(dvalueIncr2, Result, 10 , 0.001);

    
	// Cheking call for UnsignedS1D type array 
    
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.FractionalToFloat(InpArrUn,0,Result,0,0,16);
    // Numbewr of Bits must in range from 4 to 32
    VP.FractionalToFloat(InpArrUn,1,Result,1,10,3);
    VP.FractionalToFloat(InpArrUn,1,Result,1,10,33);
    Result = 0;
    VP.FractionalToFloat(InpArrUn,1,Result,1,10,16);
    CHECK_ARRAY_CLOSE(dvalue, Result, 10 , 0.001);
}


// Testing vector processing function of Fractional to Float
// Multi site
TEST(VP_FractToFloat_M)
{
    IntS1D InpArrInt(10);
    UnsignedS1D InpArrUn(10);
    IntM1D InpArrIntM(10);
    UnsignedM1D InpArrUnM(10);
    FloatM1D ResultM(10);

    std::cout << "-------\nStarting VP_FractToFloat_M test\n";

	// Cheking call for IntM1D type array 
	
    // Checking - Inc1,Incr2,Len must greater than 0
    VP.FractionalToFloat(InpArrIntM,0,ResultM,0,0,16);
    // Numbewr of Bits must be not greater than 32
    VP.FractionalToFloat(InpArrIntM,1,ResultM,1,10,33);

    
	for (int i = 0; i < 10; i++)
	{
		InpArrInt[i] = intFractionValue[i];
		InpArrUn[i] = intFractionValue[i];
	}

	InpArrIntM = InpArrInt;
	InpArrUnM  = InpArrUn;
	
    VP.FractionalToFloat(InpArrIntM,1,ResultM,1,10,16);
    CHECK_ARRAY_CLOSE(dvalue, ResultM, 10 , 0.001);

    
	// Cheking call for UnsignedM1D type array 
    
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.FractionalToFloat(InpArrUnM,0,ResultM,0,0,16);
    // Numbewr of Bits must be not greater than 32
    VP.FractionalToFloat(InpArrUnM,1,ResultM,1,10,33);
    ResultM = 0;
    VP.FractionalToFloat(InpArrUnM,1,ResultM,1,10,16);
    CHECK_ARRAY_CLOSE(dvalue, ResultM, 10 , 0.001);

}


// Testing vector processing function - Float to Fractional 
// Single site and multi site versions
TEST(VP_FloatToFract)
{
    FloatS1D InpArrF(10);
    IntS1D Result(10);
	std::cout << "-------\nStarting VP_FloatToFract test\n";

	int intFractionValueIncr1[] =  {0x8000,  0xb334, 0xe667, 0x1999,0x4ccc};
	int intFractionValueIncr2[]  =  {0x8000, 0, 0x999a, 0, 0xb334, 0 , 0xcccd, 0, 0xe667, 0};


	// Cheking call for IntS1D type array 
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.FloatToFractional(InpArrF,0,Result,0,0,16);
    // Checking - last index value must be less than size of input or output arrays
    VP.FloatToFractional(InpArrF,2,Result,1,10,16);
	// Checking - last index value must be less than size of output array
    VP.FloatToFractional(InpArrF,1,Result,2,10,16);
    // Numbewr of Bits must in range from 4 to 32
    VP.FloatToFractional(InpArrF,1,Result,1,10,3);
    VP.FloatToFractional(InpArrF,1,Result,1,10,33);

    
	for (int i = 0; i < 10; i++)
	{
		InpArrF[i] = dvalue[i];
	}

    VP.FloatToFractional(InpArrF,1,Result,1,10,16);
    CHECK_ARRAY_EQUAL(intFractionValue, Result, 10 );

    // Checking with Incr1 = 2
    Result = 0;
    VP.FloatToFractional(InpArrF,2,Result,1,5,16);
    CHECK_ARRAY_EQUAL(intFractionValueIncr1, Result, 5 );

    // Checking with Incr2 = 2
    Result = 0;
    VP.FloatToFractional(InpArrF,1,Result,2,5,16);
    CHECK_ARRAY_EQUAL(intFractionValueIncr2, Result, 10 );

    // Cheking Multy site version of function    
    FloatM1D InpArrFM(10);
    IntM1D ResultM(10);

	// Cheking call for IntS1D type array 
	// Checking - Inc1,Incr2,Len must greater than 0
    VP.FloatToFractional(InpArrFM,0,ResultM,0,0,16);
    // Numbewr of Bits must in range from 4 to 32
    VP.FloatToFractional(InpArrF,1,Result,1,10,3);

    InpArrFM = InpArrF;

    VP.FloatToFractional(InpArrFM,1,ResultM,1,10,16);
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(intFractionValue, ResultM[*si], 10 );
	}

 
}

   
// Testing vector processing function - Round 
// Single site and multi site versions
TEST(VP_Round)
{
    FloatS1D InpArrF(20);
    FloatS1D Result(20);
    FloatS1D Answer(20);
	std::cout << "-------\nStarting VP_Round test\n";

	InpArrF =  9.9;
	InpArrF[1] =  3.6;
	InpArrF[2] =  3.1;
	InpArrF[3] =  3.5;
	InpArrF[4] =  2.5;
	InpArrF[5] = -3.6;
	InpArrF[6] = -3.1;
	InpArrF[7] = -3.5;
	InpArrF[8] = -2.5;

	Answer = 10.0;
	Answer[1] =  4.0;
	Answer[2] =  3.0;
	Answer[3] =  4.0;
	Answer[4] =  2.0;
	Answer[5] = -4.0;
	Answer[6] = -3.0;
	Answer[7] = -4.0;
	Answer[8] = -2.0; 

    // Checking - last index value must be less than size of input or output arrays
    VP.Round(InpArrF,2,Result,1,11);
    Result = 0;
    VP.Round(InpArrF,1,Result,1,20);
    CHECK_ARRAY_CLOSE(Answer, Result, 20, 0.001 );
    
    // Checking with Incr1 = 2
    Result = 7;
    FloatS1D Answer1(20,7);
    for (int i = 0; i < 10 ; i++)
   		Answer1[i] = Answer[i*2];
    VP.Round(InpArrF,2,Result,1,10);
    CHECK_ARRAY_CLOSE(Answer1, Result, 20, 0.001 );

    // Checking with Incr2 = 2
    Result = 6;
    Answer1 = 6;
    for (int i = 0; i < 10 ; i++)
   		Answer1[i*2] = Answer[i];
    VP.Round(InpArrF,1,Result,2,10);
    CHECK_ARRAY_CLOSE(Answer1, Result, 20, 0.001 );

    // Cheking Multy site version of function    
    FloatM1D InpArrFM(20);
    FloatM1D ResultM(20);

	// Checking - Inc1 must greater than 0
    VP.Round(InpArrFM,0,ResultM,1,10);

    InpArrFM = InpArrF;
    ResultM = 0;
    VP.Round(InpArrFM,1,ResultM,1,20);
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(Answer, ResultM[*si], 20 );
	}
}


// Testing vector processing function - LegacyRound 
// Single site and multi site versions
TEST(VP_LegacyRound)
{
    FloatS1D InpArrF(20);
    FloatS1D Result(20);
    FloatS1D Answer(20);
	std::cout << "-------\nStarting VP_LegacyRound test\n";

	InpArrF =  9.9;
	InpArrF[1] =  3.6;
	InpArrF[2] =  3.1;
	InpArrF[3] =  3.5;
	InpArrF[4] =  2.5;
	InpArrF[5] = -3.6;
	InpArrF[6] = -3.1;
	InpArrF[7] = -3.5;
	InpArrF[8] = -2.5;

	Answer = 10.0;
	Answer[1] =  4.0;
	Answer[2] =  3.0;
	Answer[3] =  4.0;
	Answer[4] =  3.0;
	Answer[5] = -4.0;
	Answer[6] = -3.0;
	Answer[7] = -4.0;
	Answer[8] = -3.0; 

	// Checking - last index value must be less than size of input or output arrays
    VP.LegacyRound(InpArrF,2,Result,1,11);
    Result = 0;
    VP.LegacyRound(InpArrF,1,Result,1,20);
    CHECK_ARRAY_CLOSE(Answer, Result, 20, 0.001 );
    
    // Checking with Incr1 = 2
    Result = 7;
    FloatS1D Answer1(20,7);
    for (int i = 0; i < 10 ; i++)
   		Answer1[i] = Answer[i*2];
    VP.LegacyRound(InpArrF,2,Result,1,10);
    CHECK_ARRAY_CLOSE(Answer1, Result, 20, 0.001 );

    // Checking with Incr2 = 2
    Result = 6;
    Answer1 = 6;
    for (int i = 0; i < 10 ; i++)
   		Answer1[i*2] = Answer[i];
    VP.LegacyRound(InpArrF,1,Result,2,10);
    CHECK_ARRAY_CLOSE(Answer1, Result, 20, 0.001 );

    // Cheking Multy site version of function    
    FloatM1D InpArrFM(20);
    FloatM1D ResultM(20);

	// Checking - Inc1 must greater than 0
    VP.LegacyRound(InpArrFM,0,ResultM,1,10);

    InpArrFM = InpArrF;
    ResultM = 0;
    VP.LegacyRound(InpArrFM,1,ResultM,1,20);
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(Answer, ResultM[*si], 20 );
	}
}



// Testing vector processing function - Truncate 
// Single site and multi site versions
TEST(VP_Truncate)
{
    FloatS1D InpArrF(20);
    FloatS1D Result(20);
    FloatS1D Answer(20);
	std::cout << "-------\nStarting VP_Truncate test\n";

	InpArrF =  9.9;
	InpArrF[1] =  3.6;
	InpArrF[2] =  3.1;
	InpArrF[3] =  3.5;
	InpArrF[4] =  2.5;
	InpArrF[5] = -3.6;
	InpArrF[6] = -3.1;
	InpArrF[7] = -3.5;
	InpArrF[8] = -3.0;
	InpArrF[9] = 4294967345.6;

	Answer = 9.0;
	Answer[1] =  3.0;
	Answer[2] =  3.0;
	Answer[3] =  3.0;
	Answer[4] =  2.0;
	Answer[5] = -3.0;
	Answer[6] = -3.0;
	Answer[7] = -3.0;
	Answer[8] = -3.0; 
	Answer[9] = 4294967345.0;

    // Checking - last index value must be less than size of input or output arrays
    VP.Truncate(InpArrF,2,Result,1,11);
    Result = 0;
    VP.Truncate(InpArrF,1,Result,1,20);
    CHECK_ARRAY_CLOSE(Answer, Result, 20, 0.001 );
    
    // Checking with Incr1 = 2
    Result = 7;
    FloatS1D Answer1(20,7);
    for (int i = 0; i < 10 ; i++)
   		Answer1[i] = Answer[i*2];
    VP.Truncate(InpArrF,2,Result,1,10);
    CHECK_ARRAY_CLOSE(Answer1, Result, 20, 0.001 );

    // Checking with Incr2 = 2
    Result = 6;
    Answer1 = 6;
    for (int i = 0; i < 10 ; i++)
   		Answer1[i*2] = Answer[i];
    VP.Truncate(InpArrF,1,Result,2,10);
    CHECK_ARRAY_CLOSE(Answer1, Result, 20, 0.001 );

    // Cheking Multy site version of function    
    FloatM1D InpArrFM(20);
    FloatM1D ResultM(20);

	// Cheking call for IntS1D type array 
	// Checking - Inc1 must greater than 0
    VP.Truncate(InpArrFM,0,ResultM,1,10);

    InpArrFM = InpArrF;
    ResultM = 0;
    VP.Truncate(InpArrFM,1,ResultM,1,20);
    for (SiteIter si = ActiveSites.Begin();!si.End(); ++si)
	{
    	CHECK_ARRAY_EQUAL(Answer, ResultM[*si], 20 );
	}
}


static bool SetupSites()
{
	int NUM_LOADED_SITES = 4;

	SITE arr1[MAX_SUPPORTED_SITES];

	arr1[0] = SITE_1;
	arr1[1] = SITE_2;
	arr1[2] = SITE_3;
	arr1[3] = SITE_4;

	utl_Sites::SetLoadedSites(arr1, NUM_LOADED_SITES);

	return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);
