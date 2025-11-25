// ****************************** Unison ***************************************
// svars_test.cpp
// Unit test code for structured variables
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>     // global definitions
#include <math.h>
#include <unit_test/LtxSutMacros.h>
#include <limits.h>
#include <stdlib.h>

//#define CHECK_UNIMPLEMENTED

// *****************************************************************************
#include <sys/time.h>

namespace
{
// Load a ramp with noise.  If variance is 0, the ramp will be linear.
void loadRampData( signed int seed, IntS1D& array, int variance )
{
    // Initialize the random number generator so we get repeatability.
	drand48_data rand48Data;
	srand48_r(seed, &rand48Data);

    int delta = 0;
    int size = array.GetSize();

    int halfVariance = variance / 2;
    int i = 0;
	double result;

    for (i=0; i<size; i++)
    {
		drand48_r(&rand48Data, &result);
        delta = (int)(result * variance) - halfVariance;  //  A little noise

        array[i] = i;
        //if ( (i > variance) && (i < (size-variance)))  // Don't vary at ends
        if ( ((array[i] + delta ) > 0) && ((array[i]+delta) < size)) // Keep noise in band.
        {
            array[i] += delta;
        }
    }
}

// Load a ramp with noise.  If variance is 0, the ramp will be linear.
void loadRampData( signed int seed, FloatS1D& array, double variance )
{
    // Initialize the random number generator so we get repeatability.
	drand48_data rand48Data;
	srand48_r(seed, &rand48Data);

    double delta = 0.0;
    int size = array.GetSize();

    double halfVariance = variance / 2.0;
    int i = 0;
	double result;

    for (i=0; i<size; i++)
    {
		drand48_r(&rand48Data, &result);
        delta = (result * variance) - halfVariance;  //  A little noise

        array[i] = i;
        //if ( (i > variance) && (i < (size-variance)))  // Don't vary at ends
        if ( ((array[i] + delta ) > 0) && ((array[i]+delta) < size)) // Keep noise in band.
        {
            array[i] += delta;
        }
    }
}

// Load a multy sample per code (4) ramp with noise.  If variance is 0, the ramp will be linear.
void loadMultiplySamplesRampData( signed int seed, IntS1D& array, int variance)
{
    // Initialize the random number generator so we get repeatability.
	drand48_data rand48Data;
	srand48_r(seed, &rand48Data);
    int delta = 0;
    int size = array.GetSize();

    int halfVariance = variance / 2;
    int i = 0;
    int k = 0;
	double result;
    for (i=0; i<size; )
    {
		drand48_r(&rand48Data, &result);
        delta = (int)(result * variance) - halfVariance;  //  A little noise
        int val = i/4;
        for (k = 0; k < 4; k++)
        {
            array[i] = val;
            //if ( (i > variance) && (i < (size-variance)))  // Don't vary at ends
            if ( ((array[i] + delta ) > 0) && ((array[i]+delta) < size/4)) // Keep noise in band.
            {
                array[i] += delta;
            }
            i++;
        }
    }
}

// *****************************************************************************

#define ERROR_LIMIT     0.00001

//##############################################################################
//####################      Best Fit Analysis       ############################
//##############################################################################

TEST(BestFitAnalysisTestArray)
// Test BestFitAnalysis with generated data.
{
    // Generate and prepare the data.
    IntS1D Samples(1024, 0);
    FloatS1D results;
    FloatS1D Inl(1024);
    FloatS1D Dnl(1024);
    IntS temp;

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------

    // If the first parameters below changes, the answers will also.
    loadRampData( 0xFEED, Samples, 10 );

    // check error - Maximun number of ADC codes exceeded
    results = ADC.BestFitAnalysis( Samples,65537, 0.0, 12.0, Inl, Dnl);
    // check error - The Samples argument has a negative value
    temp = Samples[5];
    Samples[5] = -6;
    results = ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0, Inl, Dnl);
    // check error - The Samples argument has a value that caused a histogram error
    Samples[5] = 1024;
    results = ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0,  Inl, Dnl );
    Samples[5] = temp;

    // Test BestFitAnalysis with 1 sample per code generated data
    results = ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0, Inl, Dnl );

    CHECK_CLOSE(2.99426,     results[0], ERROR_LIMIT);
    CHECK_EQUAL(47.0,        results[1]);
    CHECK_CLOSE(-0.998167,   results[2], ERROR_LIMIT);
    CHECK_EQUAL(7.0,         results[3]);
    CHECK_CLOSE(3.4385,      results[4], ERROR_LIMIT);
    CHECK_EQUAL(93.0,        results[5]);
    CHECK_CLOSE(-3.61094,    results[6], ERROR_LIMIT);
    CHECK_EQUAL(1023.0,      results[7]);
    CHECK_CLOSE(0.0117195,   results[8], ERROR_LIMIT);
    CHECK_CLOSE(0.0,         results[9], ERROR_LIMIT);
    CHECK_CLOSE(11.98828125, results[10], ERROR_LIMIT);

    // Test multisite with 1 sample per code generated data
    //--------------------------------------------------------

    IntM1D SamplesM(Samples);
    FloatM1D resultsM;
    FloatM1D InlM(1024);
    FloatM1D DnlM(1024);

    // check error - Maximun number of ADC codes exceeded
    resultsM = ADC.BestFitAnalysis( SamplesM, (IntM)65537, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    // check error - The Samples argument has a negative value
    temp = SamplesM[SITE_2][5];
    SamplesM[SITE_2][5] = -6;
    resultsM = ADC.BestFitAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    // check error - The Samples argument has a value that caused a histogram error
    SamplesM[SITE_2][5] = 1024;
    resultsM = ADC.BestFitAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    SamplesM[SITE_2][5] = temp;

    resultsM = ADC.BestFitAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(results,resultsM[*si1],results.GetSize(),ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Inl,InlM[*si1],1024,ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Dnl,DnlM[*si1],1024,ERROR_LIMIT);

    }

    // Test single site with multy sample(4) per code generated data
    //---------------------------------------------------------------
    Samples.Resize(4096);
    FloatS1D InlManySamples(1024);
    FloatS1D DnlManySamples(1024);

    loadMultiplySamplesRampData( 0xFEED, Samples, 10 );
    FloatS1D resultsManySamples = ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0, InlManySamples, DnlManySamples);

    CHECK_ARRAY_CLOSE(resultsManySamples,results,results.GetSize(),ERROR_LIMIT);
    CHECK_ARRAY_CLOSE(InlManySamples,Inl,1024,ERROR_LIMIT);
    CHECK_ARRAY_CLOSE(DnlManySamples,Dnl,1024,ERROR_LIMIT);

} // BestFitAnalysisArray

//==============================================================================

TEST(BestFitAnalysisStructure_ConverterResults)
{
    // Generate and prepare the data.
    IntS1D Samples(1024, 0);
    IntM1D SamplesM(1024);
    ConverterResultsS results;
    ConverterResultsM resultsM;
    IntS temp;

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------

    // If the first parameters below changes, the answers will also.
    loadRampData( 0xFEED, Samples, 10 );

    // check error - Maximun number of ADC codes exceeded
    ADC.BestFitAnalysis( Samples, 65537, 0.0, 12.0, results);
    // check error - The Samples argument has a negative value
    temp = Samples[5];
    Samples[5] = -6;
    ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0, results);
    // check error - The Samples argument has a value that caused a histogram error
    Samples[5] = 1024;
    ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0, results);
    Samples[5] = temp;

    // Test BestFitAnalysis with 1 sample per code generated data
    ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0, results);

    CHECK_CLOSE(2.99426,     results.MaxWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(47,          results.MaxWorstDNLErrorIndex);
    CHECK_CLOSE(-0.998167,   results.MinWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(7,           results.MinWorstDNLErrorIndex);
    CHECK_CLOSE(3.4385,      results.MaxWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(93,          results.MaxWorstINLErrorIndex);
    CHECK_CLOSE(-3.61094,    results.MinWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(1023,        results.MinWorstINLErrorIndex);
    CHECK_CLOSE(0.0117195,   results.SlopeVoltsPerLSB, ERROR_LIMIT);
    CHECK_CLOSE(0.0,         results.FirstCodeVoltage, ERROR_LIMIT);
    CHECK_CLOSE(11.98828125, results.LastCodeVoltage, ERROR_LIMIT);

    // Test multisite with 1 sample per code generated data
    //--------------------------------------------------------
    SamplesM = Samples;

    // check error - Maximun number of ADC codes exceeded
    ADC.BestFitAnalysis( SamplesM, (IntM)65537, (FloatM)0.0, (FloatM)12.0, resultsM);
    // check error - The Samples argument has a negative value
    temp = SamplesM[SITE_2][5];
    SamplesM[SITE_2][5] = -6;
    ADC.BestFitAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, resultsM);
    // check error - The Samples argument has a value that caused a histogram error
    SamplesM[SITE_2][5] = 1024;
    ADC.BestFitAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, resultsM);
    SamplesM[SITE_2][5] = temp;

    ADC.BestFitAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, resultsM);

    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_CLOSE(2.99426,        resultsM.MaxWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(47,             resultsM.MaxWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(-0.998167,      resultsM.MinWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(7,              resultsM.MinWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(3.4385,         resultsM.MaxWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(93,             resultsM.MaxWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(-3.61094,       resultsM.MinWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(1023,           resultsM.MinWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(0.0117195,      resultsM.SlopeVoltsPerLSB[*si1], ERROR_LIMIT);
        CHECK_CLOSE(0.0,            resultsM.FirstCodeVoltage[*si1], ERROR_LIMIT);
        CHECK_CLOSE(11.98828125,    resultsM.LastCodeVoltage[*si1], ERROR_LIMIT);
        CHECK_CLOSE(results.Offset, resultsM.Offset[*si1], ERROR_LIMIT);

        CHECK_ARRAY_CLOSE(results.INLResults, resultsM.INLResults[*si1], 1024, ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(results.DNLResults, resultsM.DNLResults[*si1], 1024, ERROR_LIMIT);
    }

    // Test ConverterResultsS class functions
    //----------------------------------------
    ConverterResultsS results2;
    ConverterResultsS results3(results);

    CHECK_EQUAL(0.0, results2.MaxWorstDNLError);
    CHECK_EQUAL(0,   results2.MaxWorstDNLErrorIndex);
    CHECK_EQUAL(0.0, results2.MinWorstDNLError);
    CHECK_EQUAL(0,   results2.MinWorstDNLErrorIndex);
    CHECK_EQUAL(0.0, results2.MaxWorstINLError);
    CHECK_EQUAL(0,   results2.MaxWorstINLErrorIndex);
    CHECK_EQUAL(0.0, results2.MinWorstINLError);
    CHECK_EQUAL(0,   results2.MinWorstINLErrorIndex);
    CHECK_EQUAL(0.0, results2.SlopeVoltsPerLSB);
    CHECK_EQUAL(0.0, results2.FirstCodeVoltage);
    CHECK_EQUAL(0.0, results2.LastCodeVoltage);
    CHECK_EQUAL(0.0, results2.Offset);

    results2 = results;
    CHECK_EQUAL(results2.MaxWorstDNLError,      results3.MaxWorstDNLError);
    CHECK_EQUAL(results2.MaxWorstDNLErrorIndex, results3.MaxWorstDNLErrorIndex);
    CHECK_EQUAL(results2.MinWorstDNLError,      results3.MinWorstDNLError);
    CHECK_EQUAL(results2.MinWorstDNLErrorIndex, results3.MinWorstDNLErrorIndex);
    CHECK_EQUAL(results2.MaxWorstINLError,      results3.MaxWorstINLError);
    CHECK_EQUAL(results2.MaxWorstINLErrorIndex, results3.MaxWorstINLErrorIndex);
    CHECK_EQUAL(results2.MinWorstINLError,      results3.MinWorstINLError);
    CHECK_EQUAL(results2.MinWorstINLErrorIndex, results3.MinWorstINLErrorIndex);
    CHECK_EQUAL(results2.SlopeVoltsPerLSB,      results3.SlopeVoltsPerLSB);
    CHECK_EQUAL(results2.FirstCodeVoltage,      results3.FirstCodeVoltage);
    CHECK_EQUAL(results2.LastCodeVoltage,       results3.LastCodeVoltage);
    CHECK_EQUAL(results2.Offset,                results3.Offset);
    CHECK_ARRAY_EQUAL(results2.INLResults, results3.INLResults, 1024);
    CHECK_ARRAY_EQUAL(results2.DNLResults, results3.DNLResults, 1024);

    // Test single site with multy sample(4) per code generated data
    //---------------------------------------------------------------
    Samples.Resize(4096);

    loadMultiplySamplesRampData( 0xFEED, Samples, 10 );
    ADC.BestFitAnalysis( Samples, 1024, 0.0, 12.0, results);

    CHECK_CLOSE(2.99426,     results.MaxWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(47,          results.MaxWorstDNLErrorIndex);
    CHECK_CLOSE(-0.998167,   results.MinWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(7,           results.MinWorstDNLErrorIndex);
    CHECK_CLOSE(3.4385,      results.MaxWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(93,          results.MaxWorstINLErrorIndex);
    CHECK_CLOSE(-3.61094,    results.MinWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(1023,        results.MinWorstINLErrorIndex);
    CHECK_CLOSE(0.0117195,   results.SlopeVoltsPerLSB, ERROR_LIMIT);
    CHECK_CLOSE(0.0,         results.FirstCodeVoltage, ERROR_LIMIT);
    CHECK_CLOSE(11.98828125, results.LastCodeVoltage, ERROR_LIMIT);

    // Test ConverterResultsM class functions
    //----------------------------------------
    ConverterResultsM resultsM2;
    ConverterResultsM resultsM3(resultsM);

    CHECK_EQUAL(0.0, resultsM2.MaxWorstDNLError);
    CHECK_EQUAL(0,   resultsM2.MaxWorstDNLErrorIndex);
    CHECK_EQUAL(0.0, resultsM2.MinWorstDNLError);
    CHECK_EQUAL(0,   resultsM2.MinWorstDNLErrorIndex);
    CHECK_EQUAL(0.0, resultsM2.MaxWorstINLError);
    CHECK_EQUAL(0,   resultsM2.MaxWorstINLErrorIndex);
    CHECK_EQUAL(0.0, resultsM2.MinWorstINLError);
    CHECK_EQUAL(0,   resultsM2.MinWorstINLErrorIndex);
    CHECK_EQUAL(0.0, resultsM2.SlopeVoltsPerLSB);
    CHECK_EQUAL(0.0, resultsM2.FirstCodeVoltage);
    CHECK_EQUAL(0.0, resultsM2.LastCodeVoltage);
    CHECK_EQUAL(0.0, resultsM2.Offset);

    resultsM2 = resultsM;
    CHECK_EQUAL(resultsM2.MaxWorstDNLError,      resultsM3.MaxWorstDNLError);
    CHECK_EQUAL(resultsM2.MaxWorstDNLErrorIndex, resultsM3.MaxWorstDNLErrorIndex);
    CHECK_EQUAL(resultsM2.MinWorstDNLError,      resultsM3.MinWorstDNLError);
    CHECK_EQUAL(resultsM2.MinWorstDNLErrorIndex, resultsM3.MinWorstDNLErrorIndex);
    CHECK_EQUAL(resultsM2.MaxWorstINLError,      resultsM3.MaxWorstINLError);
    CHECK_EQUAL(resultsM2.MaxWorstINLErrorIndex, resultsM3.MaxWorstINLErrorIndex);
    CHECK_EQUAL(resultsM2.MinWorstINLError,      resultsM3.MinWorstINLError);
    CHECK_EQUAL(resultsM2.MinWorstINLErrorIndex, resultsM3.MinWorstINLErrorIndex);
    CHECK_EQUAL(resultsM2.SlopeVoltsPerLSB,      resultsM3.SlopeVoltsPerLSB);
    CHECK_EQUAL(resultsM2.FirstCodeVoltage,      resultsM3.FirstCodeVoltage);
    CHECK_EQUAL(resultsM2.LastCodeVoltage,       resultsM3.LastCodeVoltage);
    CHECK_EQUAL(resultsM2.Offset,                resultsM3.Offset);
    CHECK_ARRAY_EQUAL(resultsM2.INLResults, resultsM3.INLResults, 1024);
    CHECK_ARRAY_EQUAL(resultsM2.DNLResults, resultsM3.DNLResults, 1024);

} // BestFitAnalysisStructure

//##############################################################################
//####################      End Point Analysis      ############################
//##############################################################################

TEST(EndPointAnalysisTestArray)
// Test EndPointAnalysis with generated data.
{
    // Generate and prepare the data.
    IntS1D Samples(1024, 0);
    FloatS1D results;
    FloatS1D Inl(1024);
    FloatS1D Dnl(1024);
    IntS temp;

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------

    // If the first parameters below changes, the answers will also.
    loadRampData( 0xDEAD, Samples, 10 );

    // check error - Maximun number of ADC codes exceeded
    results = ADC.EndPointAnalysis( Samples,65537, 0.0, 12.0, Inl, Dnl);
    // check error - The Samples argument has a negative value
    temp = Samples[5];
    Samples[5] = -6;
    results = ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0, Inl, Dnl);
    // check error - The Samples argument has a value that caused a histogram error
    Samples[5] = 1024;
    results = ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0,  Inl, Dnl );
    Samples[5] = temp;

    // Test EndPointAnalysis with 1 sample per code generated data
    results = ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0, Inl, Dnl );

    // Check - Inl and Dnl do not return 0
    FloatS maxInl = MATH.Max(Inl);
    FloatS minInl = MATH.Min(Inl);
    CHECK_CLOSE(maxInl, 5.0, ERROR_LIMIT );
    CHECK_CLOSE(minInl, -3.0, ERROR_LIMIT );
    FloatS maxDnl = MATH.Max(Dnl);
    FloatS minDnl = MATH.Min(Dnl);
    CHECK_CLOSE(maxDnl, 4.0, ERROR_LIMIT );
    CHECK_CLOSE(minDnl, -1.0, ERROR_LIMIT );

    CHECK_CLOSE(4.0,         results[0], ERROR_LIMIT);
    CHECK_EQUAL(78.0,        results[1]);
    CHECK_CLOSE(-1.0,        results[2], ERROR_LIMIT);
    CHECK_EQUAL(2.0,         results[3]);
    CHECK_CLOSE(5.0,         results[4], ERROR_LIMIT);
    CHECK_EQUAL(391.0,       results[5]);
    CHECK_CLOSE(-3.0,        results[6], ERROR_LIMIT);
    CHECK_EQUAL(146.0,       results[7]);
    CHECK_CLOSE(0.0117188,   results[8], ERROR_LIMIT);
    CHECK_CLOSE(0.0117188,   results[9], ERROR_LIMIT);
    CHECK_CLOSE(11.98828125, results[10], ERROR_LIMIT);

    // Test multisite with 1 sample per code generated data
    //--------------------------------------------------------

    IntM1D SamplesM(Samples);
    FloatM1D resultsM;
    FloatM1D InlM(1024);
    FloatM1D DnlM(1024);

    // check error - Maximun number of ADC codes exceeded
    resultsM = ADC.EndPointAnalysis( SamplesM, (IntM)65537, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    // check error - The Samples argument has a negative value
    temp = SamplesM[SITE_2][5];
    SamplesM[SITE_2][5] = -6;
    resultsM = ADC.EndPointAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    // check error - The Samples argument has a value that caused a histogram error
    SamplesM[SITE_2][5] = 1024;
    resultsM = ADC.EndPointAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    SamplesM[SITE_2][5] = temp;

    resultsM = ADC.EndPointAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, InlM, DnlM );
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(results,resultsM[*si1],results.GetSize(),ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Inl,InlM[*si1],1024,ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Dnl,DnlM[*si1],1024,ERROR_LIMIT);
    }

    // Test single site with multy sample(4) per code generated data
    //---------------------------------------------------------------
    Samples.Resize(4096);
    FloatS1D InlManySamples(1024);
    FloatS1D DnlManySamples(1024);

    loadMultiplySamplesRampData( 0xDEAD, Samples, 10 );
    FloatS1D resultsManySamples = ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0, InlManySamples, DnlManySamples);

    CHECK_ARRAY_CLOSE(resultsManySamples,results,results.GetSize(),ERROR_LIMIT);
    CHECK_ARRAY_CLOSE(InlManySamples,Inl,1024,ERROR_LIMIT);
    CHECK_ARRAY_CLOSE(DnlManySamples,Dnl,1024,ERROR_LIMIT);

} // EndPointAnalysisTestArray

//==============================================================================

TEST(EndPointAnalysisTestStructure)
// Test EndPointAnalysis with generated data.
{
    // Generate and prepare the sample data.
    IntS1D Samples(1024, 0);
    IntM1D SamplesM(1024);
    ConverterResultsS results;
    ConverterResultsM resultsM;
    IntS temp;

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------

    // If the first parameters below changes, the answers will also.
    loadRampData( 0xDEAD, Samples, 10 ); // Array, noise variation level

    // check error - Maximun number of ADC codes exceeded
    ADC.EndPointAnalysis( Samples, 65537, 0.0, 12.0, results);
    // check error - The Samples argument has a negative value
    temp = Samples[5];
    Samples[5] = -6;
    ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0, results);
    // check error - The Samples argument has a value that caused a histogram error
    Samples[5] = 1024;
    ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0, results);
    Samples[5] = temp;

    ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0, results );

    CHECK_CLOSE(4.0,         results.MaxWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(78,          results.MaxWorstDNLErrorIndex);
    CHECK_CLOSE(-1.0,        results.MinWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(2,           results.MinWorstDNLErrorIndex);
    CHECK_CLOSE(5.0,         results.MaxWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(391,         results.MaxWorstINLErrorIndex);
    CHECK_CLOSE(-3.0,        results.MinWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(146,         results.MinWorstINLErrorIndex);
    CHECK_CLOSE(0.0117188,   results.SlopeVoltsPerLSB, ERROR_LIMIT);
    CHECK_CLOSE(0.0117188,   results.FirstCodeVoltage, ERROR_LIMIT);
    CHECK_CLOSE(11.98828125, results.LastCodeVoltage, ERROR_LIMIT);

    // Test multisite with 1 sample per code generated data
    //--------------------------------------------------------
    SamplesM = Samples;

    // check error - Maximun number of ADC codes exceeded
    ADC.EndPointAnalysis( SamplesM, (IntM)65537, (FloatM)0.0, (FloatM)12.0, resultsM);
    // check error - The Samples argument has a negative value
    temp = SamplesM[SITE_2][5];
    SamplesM[SITE_2][5] = -6;
    ADC.EndPointAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, resultsM);
    // check error - The Samples argument has a value that caused a histogram error
    SamplesM[SITE_2][5] = 1024;
    ADC.EndPointAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, resultsM);
    SamplesM[SITE_2][5] = temp;

    ADC.EndPointAnalysis( SamplesM, (IntM)1024, (FloatM)0.0, (FloatM)12.0, resultsM);

    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_CLOSE(4.0,            resultsM.MaxWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(78,             resultsM.MaxWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(-1.0,           resultsM.MinWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(2,              resultsM.MinWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(5.0,            resultsM.MaxWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(391,            resultsM.MaxWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(-3.0,           resultsM.MinWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(146,            resultsM.MinWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(0.0117188,      resultsM.SlopeVoltsPerLSB[*si1], ERROR_LIMIT);
        CHECK_CLOSE(0.0117188,      resultsM.FirstCodeVoltage[*si1], ERROR_LIMIT);
        CHECK_CLOSE(11.98828125,    resultsM.LastCodeVoltage[*si1], ERROR_LIMIT);

        CHECK_ARRAY_CLOSE(results.INLResults, resultsM.INLResults[*si1], 1024, ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(results.DNLResults, resultsM.DNLResults[*si1], 1024, ERROR_LIMIT);
    }

    // Test single site with multy sample(4) per code generated data
    //---------------------------------------------------------------
    Samples.Resize(4096);

    loadMultiplySamplesRampData( 0xDEAD, Samples, 10 );
    ADC.EndPointAnalysis( Samples, 1024, 0.0, 12.0, results);

    CHECK_CLOSE(4.0,         results.MaxWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(78,          results.MaxWorstDNLErrorIndex);
    CHECK_CLOSE(-1.0,        results.MinWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(2,           results.MinWorstDNLErrorIndex);
    CHECK_CLOSE(5.0,         results.MaxWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(391,         results.MaxWorstINLErrorIndex);
    CHECK_CLOSE(-3.0,        results.MinWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(146,         results.MinWorstINLErrorIndex);
    CHECK_CLOSE(0.0117188,   results.SlopeVoltsPerLSB, ERROR_LIMIT);
    CHECK_CLOSE(0.0117188,   results.FirstCodeVoltage, ERROR_LIMIT);
    CHECK_CLOSE(11.98828125, results.LastCodeVoltage, ERROR_LIMIT);

} // EndPointAnalysisStructure


////////////////////////////////////////////////////////////////////////////////
// 		       Initialization S1D type Structural Variables
//      where:
// SV1  - type of Value, must be S1D (FloatS1D, IntS1D, UnsignedS1D, StringS1D/...)
// DT1  - type of val_init array (int, unsigned, double, char*, ...)
//
// value - input value for checking function, initialization by values from val_init array
// val_init[] - array what contain input values for checking function
// init_size - size of array val_init
////////////////////////////////////////////////////////////////////////////////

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

/////////////////////////////////
//       Data arrays
/////////////////////////////////

const int      I_Values_Data   [16] = {12, 7, -12, 2, 8, 5, 16, 7, 10, 3, 101, 0, 1, 0, 7, 14};
const int      I_Tally_Result  [16] = {2, 1, 1, 1, 0, 1, 0, 3, 1, 0, 1, 0, 1, 0, 1, 0};
const int      I_Weight_Result [16] = {26, 13, 4, 10, 0, 6, 0, 25, 5, 0, 9, 0, 1, 0, 16, 0};
const int      I_CumHist_Result[16] = {12, 19, 7, 9, 17, 22, 38, 45, 55, 58, 159, 159, 160, 160, 167, 181};

const unsigned U_Values_Data   [16] = {12, 7, 14, 2, 8, 5, 16, 7, 10, 3, 101, 0, 1, 0, 7, 2150000000u};
const unsigned U_Tally_Result  [16] = {2, 1, 1, 1, 0, 1, 0, 3, 1, 0, 1, 0, 1, 0, 1, 0};
const unsigned U_Weight_Result [16] = {26, 13, 4, 10, 0, 6, 0, 25, 5, 0, 9, 0, 1, 0, 3, 0};
const unsigned U_CumHist_Result[16] = {12, 19, 33, 35, 43, 48, 64, 71, 81, 84, 185, 185, 186, 186, 193, 2150000193u};

const double   F_Values_Data   [16] = {12.3, 6.6, -12.02, 1.75, 8.49, 4.5, 16.33, 6.8, 10.44, 2.55, 100.77, -0.3, 1.4, 0.25, 7.0, 14.29};
const double   F_Tally_Result  [16] = {2, 1, 1, 1, 0, 1, 0, 3, 1, 0, 1, 0, 1, 0, 1, 0};
const double   F_Weight_Result [16] = {26, 13, 4, 10, 0, 6, 0, 25, 5, 0, 9, 0, 1, 0, 16, 0};
const double   F_CumHist_Result[16] = {12.3, 18.9, 6.88, 8.63, 17.12, 21.62, 37.95, 44.75, 55.19, 57.74, 158.51, 158.21, 159.61, 159.86, 166.86, 181.15};

#define VAL_SIZE 16


//##############################################################################
//##########################    Tally    #######################################
//##############################################################################

TEST(TallyTest_IntS1D_IntM1D)
// Test Tally with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	IntS1D xSamples(VAL_SIZE);
	IntS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, I_Values_Data, VAL_SIZE);
    results = ADC.Tally(xSamples);
    CHECK_ARRAY_EQUAL(I_Tally_Result, results, VAL_SIZE);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    IntM1D xSamplesM(xSamples);
    IntM1D resultsM(VAL_SIZE);

    resultsM = ADC.Tally(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(I_Tally_Result, resultsM[*si1], VAL_SIZE);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
	// Generate and prepare the data.
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xDEAD, xSamples, 10 ); // Array, noise variation level
    results = ADC.Tally(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(3, results[288]);
    CHECK_EQUAL(0, results[299]);
    CHECK_EQUAL(1, results[357]);
    CHECK_EQUAL(2, results[880]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.Tally(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(results, resultsM[*si1], 1024);
    }

} // Tally IntS1D, IntM1D

TEST(TallyTest_UnsignedS1D_UnsignedM1D)
// Test Tally with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	UnsignedS1D xSamples(VAL_SIZE);
	UnsignedS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, U_Values_Data, VAL_SIZE);
    results = ADC.Tally(xSamples);
    CHECK_ARRAY_EQUAL(U_Tally_Result, results, VAL_SIZE);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    UnsignedM1D xSamplesM(xSamples);
    UnsignedM1D resultsM(VAL_SIZE);

    resultsM = ADC.Tally(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(U_Tally_Result, resultsM[*si1], VAL_SIZE);
    }

	// Test single site with 1 sample per code generated data
    //--------------------------------------------------------
	// Generate and prepare the data.
	IntS1D xSamples1(1024);
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xDEAD, xSamples1, 10 ); // Array, noise variation level
    xSamples = xSamples1;
    results = ADC.Tally(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(3, results[288]);
    CHECK_EQUAL(0, results[299]);
    CHECK_EQUAL(1, results[357]);
    CHECK_EQUAL(2, results[880]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.Tally(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(results, resultsM[*si1], 1024);
    }

} // Tally UnsignedS1D, UnsignedM1D

TEST(TallyTest_FloatS1D_FloatM1D)
// Test Tally with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	FloatS1D xSamples(VAL_SIZE);
	FloatS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, F_Values_Data, VAL_SIZE);
    results = ADC.Tally(xSamples);
    CHECK_ARRAY_CLOSE(F_Tally_Result, results, VAL_SIZE, ERROR_LIMIT);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    FloatM1D xSamplesM(xSamples);
    FloatM1D resultsM(VAL_SIZE);

    resultsM = ADC.Tally(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(F_Tally_Result, resultsM[*si1], VAL_SIZE, ERROR_LIMIT);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
	// Generate and prepare the data.
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xDEAD, xSamples, 10.0 ); // Array, noise variation level
    results = ADC.Tally(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(3.0, results[0]);
    CHECK_EQUAL(3.0, results[288]);
    CHECK_EQUAL(2.0, results[299]);
    CHECK_EQUAL(0.0, results[457]);
    CHECK_EQUAL(4.0, results[880]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.Tally(xSamplesM);

    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(results, resultsM[*si1], 1024, ERROR_LIMIT);
    }

} // Tally FloatS1D, FloatM1D

//##############################################################################
//##########################    Weight   #######################################
//##############################################################################

TEST(WeightTest_IntS1D_IntM1D)
// Test Weight with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	IntS1D xSamples(VAL_SIZE);
	IntS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, I_Values_Data, VAL_SIZE);
    results = ADC.Weight(xSamples);
    CHECK_ARRAY_EQUAL(I_Weight_Result, results, VAL_SIZE);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    IntM1D xSamplesM(xSamples);
    IntM1D resultsM(VAL_SIZE);

    resultsM = ADC.Weight(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(I_Weight_Result, resultsM[*si1], VAL_SIZE);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
    // Generate and prepare the data.
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xDEAD, xSamples, 10 ); // Array, noise variation level
    results = ADC.Weight(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(15,   results[4]);
    CHECK_EQUAL(134,  results[128]);
    CHECK_EQUAL(996,  results[497]);
    CHECK_EQUAL(777,  results[771]);
    CHECK_EQUAL(2047, results[1022]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.Weight(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(results, resultsM[*si1], 1024);
    }

} // Weight Test - IntS1D, IntM1D

TEST(WeightTest_UnsignedS1D_UnsignedM1D)
// Test Weight with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	UnsignedS1D xSamples(VAL_SIZE);
	UnsignedS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, U_Values_Data, VAL_SIZE);
    results = ADC.Weight(xSamples);
    CHECK_ARRAY_EQUAL(U_Weight_Result, results, VAL_SIZE);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    UnsignedM1D xSamplesM(xSamples);
    UnsignedM1D resultsM(VAL_SIZE);

    resultsM = ADC.Weight(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(U_Weight_Result, resultsM[*si1], VAL_SIZE);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
    // Generate and prepare the data.
	IntS1D xSamples1(1024);
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xDEAD, xSamples1, 10 ); // Array, noise variation level
    xSamples = xSamples1;
    results = ADC.Weight(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(15,   results[4]);
    CHECK_EQUAL(134,  results[128]);
    CHECK_EQUAL(996,  results[497]);
    CHECK_EQUAL(777,  results[771]);
    CHECK_EQUAL(2047, results[1022]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.Weight(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(results, resultsM[*si1], 1024);
    }

} // Weight Test - UnsignedS1D, UnsignedM1D

TEST(WeightTest_FloatS1D_FloatM1D)
// Test Weight with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	FloatS1D xSamples(VAL_SIZE);
	FloatS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, F_Values_Data, VAL_SIZE);
    results = ADC.Weight(xSamples);
    CHECK_ARRAY_CLOSE(F_Weight_Result, results, VAL_SIZE,ERROR_LIMIT);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    FloatM1D xSamplesM(xSamples);
    FloatM1D resultsM(VAL_SIZE);

    resultsM = ADC.Weight(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(F_Weight_Result, resultsM[*si1], VAL_SIZE, ERROR_LIMIT);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
    // Generate and prepare the data.
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xDEAD, xSamples, 10.0 ); // Array, noise variation level
    results = ADC.Weight(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(19.0,   results[4]);
    CHECK_EQUAL(264.0,  results[128]);
    CHECK_EQUAL(1489.0, results[497]);
    CHECK_EQUAL(777.0,  results[771]);
    CHECK_EQUAL(2047.0, results[1022]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.Weight(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(results, resultsM[*si1], 1024, ERROR_LIMIT);
    }

} // Weight Test - FloatS1D, FloatM1D

//##############################################################################
//##################   Cumulative Histogram   ##################################
//##############################################################################

TEST(CumulativeHistogramCorrelationTest_IntS1D_IntM1D)
// Test CumHist with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	IntS1D xSamples(VAL_SIZE);
	IntS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, I_Values_Data, VAL_SIZE);
    results = ADC.CumulativeHistogram(xSamples);
    CHECK_ARRAY_EQUAL(I_CumHist_Result, results, VAL_SIZE);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    IntM1D xSamplesM(xSamples);
    IntM1D resultsM(VAL_SIZE);

    resultsM = ADC.CumulativeHistogram(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(I_CumHist_Result, resultsM[*si1], VAL_SIZE);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
    // Generate and prepare the data.
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xEDFD, xSamples, 10 ); // Array, noise variation level
    results = ADC.CumulativeHistogram(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(64, results[10]);
    CHECK_EQUAL(4441, results[94]);
    CHECK_EQUAL(4920, results[99]);
    CHECK_EQUAL(76858, results[392]);
    CHECK_EQUAL(94178, results[434]);
    CHECK_EQUAL(144712, results[538]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.CumulativeHistogram(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(results, resultsM[*si1], 1024);
    }

} // CumHist Test - IntS1D, IntM1D

TEST(CumulativeHistogramCorrelationTest_UnsignedS1D_UnsignedM1D)
// Test CumHist with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	UnsignedS1D xSamples(VAL_SIZE);
	UnsignedS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, U_Values_Data, VAL_SIZE);
    results = ADC.CumulativeHistogram(xSamples);
    CHECK_ARRAY_EQUAL(U_CumHist_Result, results, VAL_SIZE);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    UnsignedM1D xSamplesM(xSamples);
    UnsignedM1D resultsM(VAL_SIZE);

    resultsM = ADC.CumulativeHistogram(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(U_CumHist_Result, resultsM[*si1], VAL_SIZE);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
    // Generate and prepare the data.
	IntS1D xSamples1(1024);
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xEDFD, xSamples1, 10 ); // Array, noise variation level
    xSamples = xSamples1;
    results = ADC.CumulativeHistogram(xSamples);

    // Check a few "random" locations
    CHECK_EQUAL(64, results[10]);
    CHECK_EQUAL(4441, results[94]);
    CHECK_EQUAL(4920, results[99]);
    CHECK_EQUAL(76858, results[392]);
    CHECK_EQUAL(94178, results[434]);
    CHECK_EQUAL(144712, results[538]);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.CumulativeHistogram(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_EQUAL(results, resultsM[*si1], 1024);
    }

} // CumHist Test - UnsignedS1D, UnsignedM1D

TEST(CumulativeHistogramCorrelationTest_FloatS1D_FloatM1D)
// Test CumHist with generated data.
{
    // Test single site with error checking data
    //-------------------------------------------
	FloatS1D xSamples(VAL_SIZE);
	FloatS1D results(VAL_SIZE);

    Init_SV_S1D(xSamples, F_Values_Data, VAL_SIZE);
    results = ADC.CumulativeHistogram(xSamples);
    CHECK_ARRAY_CLOSE(F_CumHist_Result, results, VAL_SIZE, ERROR_LIMIT);

    // Test multisite with 1 error checking data
    //-------------------------------------------
    FloatM1D xSamplesM(xSamples);
    FloatM1D resultsM(VAL_SIZE);

    resultsM = ADC.CumulativeHistogram(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(F_CumHist_Result, resultsM[*si1], VAL_SIZE, ERROR_LIMIT);
    }

    // Test single site with 1 sample per code generated data
    //--------------------------------------------------------
    // Generate and prepare the data.
	xSamples.Resize(1024);
	results.Resize(1024);

    loadRampData( 0xEDFD, xSamples, 10.0 ); // Array, noise variation level
    results = ADC.CumulativeHistogram(xSamples);

    // Check a few "random" locations
    CHECK_CLOSE(67.62857083881499, results[10], ERROR_LIMIT);
    CHECK_CLOSE(4484.581503718752, results[94], ERROR_LIMIT);
    CHECK_CLOSE(4965.533347778365, results[99], ERROR_LIMIT);
    CHECK_CLOSE(77057.558993928775, results[392], ERROR_LIMIT);
    CHECK_CLOSE(94400.011138843576, results[434], ERROR_LIMIT);
    CHECK_CLOSE(144989.437331846537, results[538], ERROR_LIMIT);

    // Test multisite with 1 sample per code generated data
    //------------------------------------------------------
    xSamplesM.Resize(1024);
    resultsM.Resize(1024);
    xSamplesM = xSamples;

    resultsM = ADC.CumulativeHistogram(xSamplesM);
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(results, resultsM[*si1], 1024, ERROR_LIMIT);
    }

} // CumHist Test - FloatS1D, FloatM1D

} // The end of namespace

//==============================================================================
//   Support
//==============================================================================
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

