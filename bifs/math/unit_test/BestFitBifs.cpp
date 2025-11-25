// ****************************** Unison ***************************************
// BestFitBifs.cpp
// Unit test code for BestFitLine and LinearRegression.
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>     // global definitions 
#include <math.h>
#include <unit_test/LtxSutMacros.h>

#define ERROR_LIMIT 0.0000001
#define LOADED_SITES_NUM 4


// Load a ramp with noise.  If variance is 0, the ramp will be a staight line.
template <class TArray,class T> 
void loadRampData( signed int seed, TArray& array, T variance )
{
    // Initialize the random number generator so we get repeatability.
	drand48_data rand48Data;
	srand48_r(seed, &rand48Data);

	double result;
    T delta = 0;
    int size = array.GetSize();

    T halfVariance = variance / 2;

    for (int i=0; i<size; i++)
    {
		drand48_r(&rand48Data, &result);
        delta = (T)(result * variance) - halfVariance;  //  A little noise

        array[i] = i;
        if ( ((array[i] + delta ) > 0) && ((array[i]+delta) < size)) // Keep noise in band.
        {
            array[i] += delta;
        }
    }
}

//
// Test BestFitLine with generated data
// FloatS1D and FloatM1D variant call
//
TEST(BestFitLine_Float) 
{
    // Check single site variant call function 
    FloatS1D xSamples(1024, 0.0);
    FloatS1D results(1024, 0.0);
    // Generate and prepare the data.
    loadRampData( 0xBF1D, xSamples, (double)100.0 ); // Wide dispersion

    results = MATH.BestFitLine( xSamples );

    CHECK_CLOSE (6.77707121092168,   results[7],ERROR_LIMIT );
    CHECK_CLOSE (249.97597105907150, results[250],ERROR_LIMIT );
    CHECK_CLOSE (383.08483393892305, results[383], ERROR_LIMIT );
    CHECK_CLOSE (747.382774452200923,results[747], ERROR_LIMIT );
    CHECK_CLOSE (1000.58985947928693,results[1000], ERROR_LIMIT );
    
    // Check multisite variant call function 

    FloatM1D xSamplesM(xSamples); // initiate all sites with same data
    FloatM1D resultsM(1024,0.0);
    // Change input data for site 3
    loadRampData( 0xBE1C, xSamples, (double)80.0 ); // Wide dispersion
    for (int i = 0; i < 1024; i++)
	{
    	xSamplesM[SITE_3][i] = xSamples[i];
	}
    
    resultsM = MATH.BestFitLine( xSamplesM );
    
    // Check result for site 1
    CHECK_CLOSE (6.77707121092168,resultsM[SITE_1][7], ERROR_LIMIT );
    CHECK_CLOSE (249.97597105907150,resultsM[SITE_1][250],  ERROR_LIMIT );
    CHECK_CLOSE (383.08483393892305, resultsM[SITE_1][383],ERROR_LIMIT );
    CHECK_CLOSE (747.382774452200923,resultsM[SITE_1][747],  ERROR_LIMIT );
    CHECK_CLOSE (1000.58985947928693,resultsM[SITE_1][1000], ERROR_LIMIT );
    
    // Check result for site 3
    CHECK_CLOSE (10.76090068,resultsM[SITE_3][7],   ERROR_LIMIT );
    CHECK_CLOSE (251.7724615,resultsM[SITE_3][250], ERROR_LIMIT );
    CHECK_CLOSE (383.6841387,resultsM[SITE_3][383], ERROR_LIMIT );
    CHECK_CLOSE (744.7055713,resultsM[SITE_3][747], ERROR_LIMIT );
    CHECK_CLOSE (995.6353033,resultsM[SITE_3][1000],ERROR_LIMIT );

} 

//
// Test BestFitLine with generated data
// IntS1D and IntM1D variant call
//
TEST(BestFitLine_Int)
{
    // Check single site variant call function 
    IntS1D xSamples(1024, 0);
    IntS1D results(1024, 0);

    // Generate and prepare the data.
    loadRampData( 0xBF1D, xSamples, (int)100 ); // Wide dispersion

    results = MATH.BestFitLine( xSamples );

    CHECK_EQUAL(26, (double)results[27] );
    CHECK_EQUAL(126, (double)results[127] );
    CHECK_EQUAL(226, (double)results[227] );
    CHECK_EQUAL(326, (double)results[327] );
    CHECK_EQUAL(426, (double)results[427] );
    CHECK_EQUAL(526, (double)results[527] );
    CHECK_EQUAL(927, (double)results[927] );
    CHECK_EQUAL(1007, (double)results[1007] );

    // Check multisite variant call function 

    IntM1D xSamplesM(xSamples); // initiate all sites with same data
    IntM1D resultsM(1024,0);
    // Change input data for site 3
    loadRampData( 0xBE1C, xSamples, (int)80 ); // Wide dispersion
    for (int i = 0; i < 1024; i++)
	{
    	xSamplesM[SITE_3][i] = xSamples[i];
	}
    
    resultsM = MATH.BestFitLine( xSamplesM );

    CHECK_EQUAL(26, (double)resultsM[SITE_1][27] );
    CHECK_EQUAL(126, (double)resultsM[SITE_1][127] );
    CHECK_EQUAL(226, (double)resultsM[SITE_1][227] );
    CHECK_EQUAL(326, (double)resultsM[SITE_1][327] );
    CHECK_EQUAL(426, (double)resultsM[SITE_1][427] );
    CHECK_EQUAL(526, (double)resultsM[SITE_1][527] );
    CHECK_EQUAL(927, (double)resultsM[SITE_1][927] );
    CHECK_EQUAL(1007, (double)resultsM[SITE_1][1007] );

    CHECK_EQUAL(30, (double)resultsM[SITE_3][27] );
    CHECK_EQUAL(129, (double)resultsM[SITE_3][127] );
    CHECK_EQUAL(228, (double)resultsM[SITE_3][227] );
    CHECK_EQUAL(327, (double)resultsM[SITE_3][327] );
    CHECK_EQUAL(426, (double)resultsM[SITE_3][427] );
    CHECK_EQUAL(526, (double)resultsM[SITE_3][527] );
    CHECK_EQUAL(922, (double)resultsM[SITE_3][927] );
    CHECK_EQUAL(1002, (double)resultsM[SITE_3][1007] );
}


//
// Test BestFitLine with generated data
// UnsignedS1D and UnsignedM1D variant call
//
TEST(BestFitLine_Unsigned)
{
	// Check single site variant call function 
	UnsignedS1D xSamples(1024, 0);
	UnsignedS1D results(1024, 0);

    // Generate and prepare the data.
    loadRampData( 0xBF1D, xSamples, (unsigned int)100 ); // Wide dispersion

    results = MATH.BestFitLine( xSamples );

    CHECK_EQUAL(26, (double)results[27] );
    CHECK_EQUAL(126, (double)results[127] );
    CHECK_EQUAL(226, (double)results[227] );
    CHECK_EQUAL(326, (double)results[327] );
    CHECK_EQUAL(426, (double)results[427] );
    CHECK_EQUAL(526, (double)results[527] );
    CHECK_EQUAL(927, (double)results[927] );
    CHECK_EQUAL(1007, (double)results[1007] );

    // Check multisite variant call function 

    UnsignedM1D xSamplesM(xSamples); // initiate all sites with same data
    UnsignedM1D resultsM(1024,0);
    // Change input data for site 3
    loadRampData( 0xBE1C, xSamples, (unsigned int)80 ); // Wide dispersion
    for (int i = 0; i < 1024; i++)
	{
    	xSamplesM[SITE_3][i] = xSamples[i];
	}
    
    resultsM = MATH.BestFitLine( xSamplesM );

    CHECK_EQUAL(26, (double)resultsM[SITE_1][27] );
    CHECK_EQUAL(126, (double)resultsM[SITE_1][127] );
    CHECK_EQUAL(226, (double)resultsM[SITE_1][227] );
    CHECK_EQUAL(326, (double)resultsM[SITE_1][327] );
    CHECK_EQUAL(426, (double)resultsM[SITE_1][427] );
    CHECK_EQUAL(526, (double)resultsM[SITE_1][527] );
    CHECK_EQUAL(927, (double)resultsM[SITE_1][927] );
    CHECK_EQUAL(1007, (double)resultsM[SITE_1][1007] );

    CHECK_EQUAL(30, (double)resultsM[SITE_3][27] );
    CHECK_EQUAL(129, (double)resultsM[SITE_3][127] );
    CHECK_EQUAL(228, (double)resultsM[SITE_3][227] );
    CHECK_EQUAL(327, (double)resultsM[SITE_3][327] );
    CHECK_EQUAL(426, (double)resultsM[SITE_3][427] );
    CHECK_EQUAL(526, (double)resultsM[SITE_3][527] );
    CHECK_EQUAL(922, (double)resultsM[SITE_3][927] );
    CHECK_EQUAL(1002, (double)resultsM[SITE_3][1007] );
}

//
// Test LinearRegression with generated data.
// FloatS1D and FloatM1D variant call
//
TEST(LinearRegression_Float)
{
    // Check single site variant call function 
    FloatS1D xSamples(1024);
    FloatS1D ySamples(1024);
    FloatS1D results(1024);
    
    FloatS1D ySamplesOtherSize(512);
    // cheking if sizes of input arrays arn't equal 
    results = MATH.LinearRegression( xSamples, ySamplesOtherSize );
    CHECK_EQUAL(results.GetSize(), 0);
    
    // Generate and prepare the data.
    loadRampData( 0xDA7A, xSamples, 0.0 );
    loadRampData( 0xBEEF, ySamples, 75.0 );

    results = MATH.LinearRegression( xSamples, ySamples );
    
    CHECK_CLOSE (8.29699997943169,   results[7],   ERROR_LIMIT );
    CHECK_CLOSE (250.36728436005589, results[250], ERROR_LIMIT );
    CHECK_CLOSE (382.85842766308053, results[383], ERROR_LIMIT );
    CHECK_CLOSE (745.46576722925317, results[747], ERROR_LIMIT );
    CHECK_CLOSE (997.49779170793920, results[1000],ERROR_LIMIT );

    // Check multisite variant call function 
    FloatM1D xSamplesM(xSamples); // initiate all sites with same data
    FloatM1D ySamplesM(ySamples);
    FloatM1D resultsM(1024);
    
    FloatM1D ySamplesOtherSizeM(724);
    // cheking if sizes of input arrays arn't equal 
    resultsM = MATH.LinearRegression( xSamplesM, ySamplesOtherSizeM );
    CHECK_EQUAL(resultsM.GetSize(), 0);
        
    // Change input data for site 3
    loadRampData( 0xC45B, xSamples, 25.0 );
    loadRampData( 0xD5C8, ySamples, 50.0 );
    for (int i = 0; i < 1024; i++)
	{
    	xSamplesM[SITE_3][i] = xSamples[i];
    	ySamplesM[SITE_3][i] = ySamples[i];
	}
    
    resultsM = MATH.LinearRegression( xSamplesM ,ySamplesM);

    CHECK_CLOSE (  8.29699997943169, resultsM[SITE_1][7],    ERROR_LIMIT );
    CHECK_CLOSE (250.36728436005589, resultsM[SITE_1][250], ERROR_LIMIT );
    CHECK_CLOSE (382.85842766308053, resultsM[SITE_1][383], ERROR_LIMIT );
    CHECK_CLOSE (745.46576722925317, resultsM[SITE_1][747], ERROR_LIMIT );
    CHECK_CLOSE (997.49779170793920, resultsM[SITE_1][1000],ERROR_LIMIT );

    CHECK_CLOSE (12.36658236,        resultsM[SITE_3][7],ERROR_LIMIT);
	CHECK_CLOSE (241.8833616,        resultsM[SITE_3][250],ERROR_LIMIT);
	CHECK_CLOSE (380.8030832,        resultsM[SITE_3][383],ERROR_LIMIT);
	CHECK_CLOSE (743.8331777,        resultsM[SITE_3][747],ERROR_LIMIT);
	CHECK_CLOSE (990.6947451,        resultsM[SITE_3][1000],ERROR_LIMIT);
} 


//
// Test LinearRegression with generated data.
// IntS1D and IntM1D variant call
//
TEST(LinearRegression_IntS1D)
{
    // Check single site variant call function 
    IntS1D xSamples(1024, 0);
    IntS1D ySamples(1024, 0);
    IntS1D results(1024, 0);

    IntS1D ySamplesOtherSize(258);
    // cheking if sizes of input arrays arn't equal 
    results = MATH.LinearRegression( xSamples, ySamplesOtherSize );
    CHECK_EQUAL(results.GetSize(), 0);

    // Generate and prepare the data.
    loadRampData( 0xDA6A, xSamples, (int)0 );
    loadRampData( 0xBAAA, ySamples, (int)75 );

    results = MATH.LinearRegression( xSamples, ySamples );

    CHECK_EQUAL(29, (double)results[27] );
    CHECK_EQUAL(129, (double)results[127] );
    CHECK_EQUAL(229, (double)results[227] );
    CHECK_EQUAL(328, (double)results[327] );
    CHECK_EQUAL(428, (double)results[427] );
    CHECK_EQUAL(528, (double)results[527] );
    CHECK_EQUAL(926, (double)results[927] );
    CHECK_EQUAL(1006, (double)results[1007] );

    // Check multisite variant call function 
    IntM1D xSamplesM(xSamples); // initiate all sites with same data
    IntM1D ySamplesM(ySamples);
    IntM1D resultsM(1024);
    
    IntM1D ySamplesOtherSizeM(754);
    // cheking if sizes of input arrays arn't equal 
    resultsM = MATH.LinearRegression( xSamplesM, ySamplesOtherSizeM );
    CHECK_EQUAL(resultsM.GetSize(), 0);
        
    // Change input data for site 3
    loadRampData( 0xC45B, xSamples, (int)25 );
    loadRampData( 0xD5C8, ySamples, (int)50 );
    for (int i = 0; i < 1024; i++)
	{
    	xSamplesM[SITE_3][i] = xSamples[i];
    	ySamplesM[SITE_3][i] = ySamples[i];
	}
    
    resultsM = MATH.LinearRegression( xSamplesM ,ySamplesM);


    CHECK_EQUAL(29, (double)resultsM[SITE_1][27] );
    CHECK_EQUAL(129, (double)resultsM[SITE_1][127] );
    CHECK_EQUAL(229, (double)resultsM[SITE_1][227] );
    CHECK_EQUAL(328, (double)resultsM[SITE_1][327] );
    CHECK_EQUAL(428, (double)resultsM[SITE_1][427] );
    CHECK_EQUAL(528, (double)resultsM[SITE_1][527] );
    CHECK_EQUAL(926, (double)resultsM[SITE_1][927] );
    CHECK_EQUAL(1006, (double)resultsM[SITE_1][1007] );

    CHECK_EQUAL(20, (double)resultsM[SITE_3][27] );
    CHECK_EQUAL(127, (double)resultsM[SITE_3][127] );
    CHECK_EQUAL(225, (double)resultsM[SITE_3][227] );
    CHECK_EQUAL(323, (double)resultsM[SITE_3][327] );
    CHECK_EQUAL(423, (double)resultsM[SITE_3][427] );
    CHECK_EQUAL(520, (double)resultsM[SITE_3][527] );
    CHECK_EQUAL(918, (double)resultsM[SITE_3][927] );
    CHECK_EQUAL(1002, (double)resultsM[SITE_3][1007] );

} 


//
// Test LinearRegression with generated data.
// UnsignedS1D and UnsignedM1D variant call
//
TEST(LinearRegression_UnsignedS1D)
{
    // Check single site variant call function 
	UnsignedS1D xSamples(1024, 0);
	UnsignedS1D ySamples(1024, 0);
	UnsignedS1D results(1024, 0);

	UnsignedS1D ySamplesOtherSize(998);
    // cheking if sizes of input arrays arn't equal 
    results = MATH.LinearRegression( xSamples, ySamplesOtherSize );
    CHECK_EQUAL(results.GetSize(), 0);

    // Generate and prepare the data.
    loadRampData( 0xDA6A, xSamples, (unsigned int)0 );
    loadRampData( 0xBAAA, ySamples, (unsigned int)75 );

    results = MATH.LinearRegression( xSamples, ySamples );

    CHECK_EQUAL(29, (double)results[27] );
    CHECK_EQUAL(129, (double)results[127] );
    CHECK_EQUAL(229, (double)results[227] );
    CHECK_EQUAL(328, (double)results[327] );
    CHECK_EQUAL(428, (double)results[427] );
    CHECK_EQUAL(528, (double)results[527] );
    CHECK_EQUAL(926, (double)results[927] );
    CHECK_EQUAL(1006, (double)results[1007] );

    // Check multisite variant call function 
    UnsignedM1D xSamplesM(xSamples); // initiate all sites with same data
    UnsignedM1D ySamplesM(ySamples);
    UnsignedM1D resultsM(1024);
    
    UnsignedM1D ySamplesOtherSizeM(754);
    // cheking if sizes of input arrays arn't equal 
    resultsM = MATH.LinearRegression( xSamplesM, ySamplesOtherSizeM );
    CHECK_EQUAL(resultsM.GetSize(), 0);
        
    // Change input data for site 3
    loadRampData( 0xC45B, xSamples, (int)25 );
    loadRampData( 0xD5C8, ySamples, (int)50 );
    for (int i = 0; i < 1024; i++)
	{
    	xSamplesM[SITE_3][i] = xSamples[i];
    	ySamplesM[SITE_3][i] = ySamples[i];
	}
    
    resultsM = MATH.LinearRegression( xSamplesM ,ySamplesM);


    CHECK_EQUAL(29, (double)resultsM[SITE_1][27] );
    CHECK_EQUAL(129, (double)resultsM[SITE_1][127] );
    CHECK_EQUAL(229, (double)resultsM[SITE_1][227] );
    CHECK_EQUAL(328, (double)resultsM[SITE_1][327] );
    CHECK_EQUAL(428, (double)resultsM[SITE_1][427] );
    CHECK_EQUAL(528, (double)resultsM[SITE_1][527] );
    CHECK_EQUAL(926, (double)resultsM[SITE_1][927] );
    CHECK_EQUAL(1006, (double)resultsM[SITE_1][1007] );

    CHECK_EQUAL(20, (double)resultsM[SITE_3][27] );
    CHECK_EQUAL(127, (double)resultsM[SITE_3][127] );
    CHECK_EQUAL(225, (double)resultsM[SITE_3][227] );
    CHECK_EQUAL(323, (double)resultsM[SITE_3][327] );
    CHECK_EQUAL(423, (double)resultsM[SITE_3][427] );
    CHECK_EQUAL(520, (double)resultsM[SITE_3][527] );
    CHECK_EQUAL(918, (double)resultsM[SITE_3][927] );
    CHECK_EQUAL(1002, (double)resultsM[SITE_3][1007] );
} 



TEST(BestFitSineS1D)
{
  UnsignedS MsrPoints(32), BinS(2);
  FloatS Phase(0.0), SrcAmpl(5.0);
  FloatS DCOffset(0);
  FloatS1D MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinS, Phase);
  FloatS MsrFreq(1e3); //1KHz
  FloatS MsrRate = MsrFreq * MsrPoints/BinS;
  FloatS1D BestFit = MATH.BestFitSine( MsrData, MsrFreq, MsrRate, MsrPoints); 

  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT);  // Amplitude
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT); // Phase
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT); // DC Offset
//  for (int i = 0; i < MsrData.GetSize(); i++ )
//    std::cout << MsrData[i] << " ";
//  std::cout << BestFit << std::endl;
  
  Phase = M_PI/2;  // 90 deg in radians
  MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinS, Phase);
  BestFit = MATH.BestFitSine(MsrData, MsrFreq, MsrRate, MsrPoints); 
  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT); 
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT); 
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT); 

  Phase = -M_PI/2;  // -90 deg in radians
  MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinS, Phase);
  BestFit = MATH.BestFitSine(MsrData, MsrFreq, MsrRate, MsrPoints); 
  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT);
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT);
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT);

  // Make DC offset = 1.5
  Phase = 0.0; 
  DCOffset = 1.5;
  MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinS, Phase);
  MsrData += DCOffset;
  BestFit = MATH.BestFitSine(MsrData, MsrFreq, MsrRate, MsrPoints); 
  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT); 
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT); 
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT); 

  // Make DC offset = -1.2 and Phase = PI/2
  Phase = M_PI/2; 
  DCOffset = -1.2;
  MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinS, Phase);
  MsrData += DCOffset;
  BestFit = MATH.BestFitSine(MsrData, MsrFreq, MsrRate, MsrPoints); 
  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT); 
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT); 
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT); 
}


TEST(BestFitSineM1D)
{
  UnsignedS MsrPoints(32);
  UnsignedM BinM(2);
  FloatM Phase(0.0), SrcAmpl(5.0);
  FloatM DCOffset(0);
  FloatM1D MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinM, Phase);
  FloatM MsrFreq(1e3); //1KHz
  FloatM MsrRate = MsrFreq * MsrPoints/BinM;
  FloatM1D BestFit = MATH.BestFitSine( MsrData, MsrFreq, MsrRate, MsrPoints); 

  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT);  // Amplitude
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT); // Phase
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT); // DC Offset

  Phase = M_PI/2;  // 90 deg in radians
  MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinM, Phase);
  BestFit = MATH.BestFitSine(MsrData, MsrFreq, MsrRate, MsrPoints); 
  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT); 
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT); 
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT); 

  // Testing with different values for sites
  Phase[SITE_2] = -M_PI/2;
  SrcAmpl[SITE_2] = 7.0;
  DCOffset[SITE_2] = 1.5;
  BinM[SITE_2] = 4;
  MsrFreq[SITE_2] = 3e3;
  MsrData = MATH.SineBin(MsrPoints, SrcAmpl, BinM, Phase);
  MsrData += DCOffset;
  MsrRate = MsrFreq * MsrPoints/BinM;
  BestFit = MATH.BestFitSine(MsrData, MsrFreq, MsrRate, MsrPoints); 
  CHECK_CLOSE(SrcAmpl, BestFit[0], ERROR_LIMIT); 
  CHECK_CLOSE(Phase, BestFit[1], ERROR_LIMIT); 
  CHECK_CLOSE(DCOffset, BestFit[2], ERROR_LIMIT); 
}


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
    utl_Sites::SetLoadedSites(arr1, LOADED_SITES_NUM);
    return true;
    }

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);



