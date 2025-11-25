// ****************************** Unison ***************************************
// DacBifs.cpp
// Unit test code for DAC BIFs
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>     // global definitions
#include <math.h>
#include <unit_test/LtxSutMacros.h>
#include <limits.h>
#include <stdlib.h>

// *****************************************************************************
#include <sys/time.h>

namespace
{

// Load a ramp with noise, FloatS1D version.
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
// *****************************************************************************

#define ERROR_LIMIT     0.000001


//##############################################################################
//####################      Best Fit Analysis       ############################
//##############################################################################

TEST(DACBestFitAnalysisArray)
{
    // Generate and prepare the data.
    FloatS1D Samples(1024, 0);
    FloatS1D results;
    FloatS1D Inl(1024, 0.0);
    FloatS1D Dnl(1024, 0.0);

    loadRampData( 0xDAC0, Samples, 10.0 );

    // Test single site
    //------------------

    results = DAC.BestFitAnalysis( Samples, Inl, Dnl );

    CHECK_CLOSE(9.75041758354385,  results[0], ERROR_LIMIT);
    CHECK_EQUAL(575.0,             results[1]);
    CHECK_CLOSE(-9.62012836695318, results[2], ERROR_LIMIT);
    CHECK_EQUAL(184.0,             results[3]);
    CHECK_CLOSE(4.91171421624123,  results[4], ERROR_LIMIT);
    CHECK_EQUAL(359.0,             results[5]);
    CHECK_CLOSE(-5.09006589839713, results[6], ERROR_LIMIT);
    CHECK_EQUAL(754.0,             results[7]);
    CHECK_CLOSE(1.00008309666430,  results[8], ERROR_LIMIT);
    CHECK_CLOSE(0.0,               results[9], ERROR_LIMIT);
    CHECK_CLOSE(1023.0,            results[10], ERROR_LIMIT);
    CHECK_CLOSE(0.03836704327859,  results[11], ERROR_LIMIT);

    // Test multisite
    //----------------

    FloatM1D SamplesM(Samples);
    FloatM1D resultsM;
    FloatM1D InlM(1024);
    FloatM1D DnlM(1024);

    resultsM = DAC.BestFitAnalysis( SamplesM, InlM, DnlM );

    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(results, resultsM[*si1], results.GetSize(), ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Inl, InlM[*si1], 1024, ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Dnl, DnlM[*si1], 1024, ERROR_LIMIT);
    }

} // DACBestFitAnalysisArray


// ####################################################################
// ####################################################################

TEST(DACBestFitAnalysisStructure)
{
    // Generate and prepare the data.
    FloatS1D Samples(1024, 0);
    FloatM1D SamplesM(1024);
    ConverterResultsS results;
    ConverterResultsM resultsM;

    loadRampData( 0xDAC0, Samples, 10 );

    // Test single site
    //------------------

    DAC.BestFitAnalysis( Samples, results);
#if 0
    double p1 = results.MaxWorstDNLError;
    unsigned p2 = results.MaxWorstDNLErrorIndex;
    printf("MaxWorstDNLError = %g, index = %d\n", p1, p2 );
    p1 = results.MinWorstDNLError;
    p2 = results.MinWorstDNLErrorIndex;
    printf("MinWorstDNLError = %g, index = %d\n", p1, p2 );

    p1 = results.MaxWorstINLError;
    p2 = results.MaxWorstINLErrorIndex;
    printf("MaxWorstINLError = %g, index = %d\n", p1, p2 );
    p1 = results.MinWorstINLError;
    p2 = results.MinWorstINLErrorIndex;
    printf("MinWorstINLError = %g, index = %d\n", p1, p2 );

    p1 = results.SlopeVoltsPerLSB;
    printf("SlopeVoltsPerLSB = %g\n", p1 );

    p1 = results.FirstCodeVoltage;
    printf("FirstCodeVoltage = %g\n", p1 );
    p1 = results.LastCodeVoltage;
    printf("LastCodeVoltage = %g\n", p1 );
    p1 = results.Offset;
    printf("Offset = %g\n", p1 );
#endif

    CHECK_CLOSE(9.75041758354385,  results.MaxWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(575,               results.MaxWorstDNLErrorIndex);
    CHECK_CLOSE(-9.62012836695318, results.MinWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(184,               results.MinWorstDNLErrorIndex);
    CHECK_CLOSE(4.91171421624123,  results.MaxWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(359,               results.MaxWorstINLErrorIndex);
    CHECK_CLOSE(-5.09006589839713, results.MinWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(754,               results.MinWorstINLErrorIndex);
    CHECK_CLOSE(1.00008309666430,  results.SlopeVoltsPerLSB, ERROR_LIMIT);
    CHECK_CLOSE(0.0,               results.FirstCodeVoltage, ERROR_LIMIT);
    CHECK_CLOSE(1023.0,            results.LastCodeVoltage, ERROR_LIMIT);
    CHECK_CLOSE(0.03836704327859,  results.Offset, ERROR_LIMIT);

    // Test multisite
    //----------------
    SamplesM = Samples;

    DAC.BestFitAnalysis(SamplesM, resultsM);

    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_CLOSE(9.75041758354385,  resultsM.MaxWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(575,               resultsM.MaxWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(-9.62012836695318, resultsM.MinWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(184,               resultsM.MinWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(4.91171421624123,  resultsM.MaxWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(359,               resultsM.MaxWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(-5.09006589839713, resultsM.MinWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(754,               resultsM.MinWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(1.00008309666430,  resultsM.SlopeVoltsPerLSB[*si1], ERROR_LIMIT);
        CHECK_CLOSE(0.0,               resultsM.FirstCodeVoltage[*si1], ERROR_LIMIT);
        CHECK_CLOSE(1023.0,            resultsM.LastCodeVoltage[*si1], ERROR_LIMIT);
        CHECK_CLOSE(0.03836704327859,  resultsM.Offset[*si1], ERROR_LIMIT);

        CHECK_ARRAY_CLOSE(results.INLResults, resultsM.INLResults[*si1], 1024, ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(results.DNLResults, resultsM.DNLResults[*si1], 1024, ERROR_LIMIT);
    }

} // DACBestFitAnalysisStructure


//##############################################################################
//####################      End Point Analysis      ############################
//##############################################################################

TEST(DacEndPointAnalysisTestArray)
// Test DacEndPointAnalysis with generated data.
{
    // Generate and prepare the data.
    FloatS1D Samples(1024, 0);
    FloatS1D results;
    FloatS1D Inl(1024, 0.0);
    FloatS1D Dnl(1024, 0.0);

    loadRampData( 0x2DAC, Samples, 10.0 );

    results = DAC.EndPointAnalysis( Samples, Inl, Dnl );

    CHECK_CLOSE(9.78777535580267,  results[0], ERROR_LIMIT);
    CHECK_EQUAL(1015.0,            results[1]);
    CHECK_CLOSE(-9.73467602631978, results[2], ERROR_LIMIT);
    CHECK_EQUAL(315.0,             results[3]);
    CHECK_CLOSE(4.84496576180478,  results[4], ERROR_LIMIT);
    CHECK_EQUAL(1016.0,            results[5]);
    CHECK_CLOSE(-5.83293883740789, results[6], ERROR_LIMIT);
    CHECK_EQUAL(30.0,              results[7]);
    CHECK_CLOSE(0.99910634453405,  results[8], ERROR_LIMIT);
    CHECK_CLOSE(0.91420954167010,  results[9], ERROR_LIMIT);
    CHECK_CLOSE(1023.0,            results[10], ERROR_LIMIT);

    // Test multisite
    //----------------

    FloatM1D SamplesM(Samples);
    FloatM1D resultsM;
    FloatM1D InlM(1024);
    FloatM1D DnlM(1024);

    resultsM = DAC.EndPointAnalysis( SamplesM, InlM, DnlM );

    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_ARRAY_CLOSE(results,resultsM[*si1], results.GetSize() ,ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Inl,InlM[*si1], 1024, ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(Dnl,DnlM[*si1], 1024, ERROR_LIMIT);
    }

} // DAC End Point Analysis Array


// ####################################################################
// ####################################################################

TEST(EndPointAnalysisTestStructure)
{
    // Generate and prepare the sample data.
    FloatS1D Samples(1024, 0);
    FloatM1D SamplesM(1024);
    ConverterResultsS results;
    ConverterResultsM resultsM;

    loadRampData( 0x2DAC, Samples, 10 ); // Array, noise variation level

    DAC.EndPointAnalysis( Samples, results );

    CHECK_CLOSE(9.78777535580267,  results.MaxWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(1015,              results.MaxWorstDNLErrorIndex);
    CHECK_CLOSE(-9.73467602631978, results.MinWorstDNLError, ERROR_LIMIT);
    CHECK_EQUAL(315,               results.MinWorstDNLErrorIndex);
    CHECK_CLOSE(4.84496576180478,  results.MaxWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(1016,              results.MaxWorstINLErrorIndex);
    CHECK_CLOSE(-5.83293883740789, results.MinWorstINLError, ERROR_LIMIT);
    CHECK_EQUAL(30,                results.MinWorstINLErrorIndex);
    CHECK_CLOSE(0.99910634453405,  results.SlopeVoltsPerLSB, ERROR_LIMIT);
    CHECK_CLOSE(0.91420954167010,  results.FirstCodeVoltage, ERROR_LIMIT);
    CHECK_CLOSE(1023.0,            results.LastCodeVoltage, ERROR_LIMIT);

    // Test multisite
    //----------------
    SamplesM = Samples;

    DAC.EndPointAnalysis(SamplesM, resultsM);

    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        CHECK_CLOSE(9.78777535580267,  resultsM.MaxWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(1015,              resultsM.MaxWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(-9.73467602631978, resultsM.MinWorstDNLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(315,               resultsM.MinWorstDNLErrorIndex[*si1]);
        CHECK_CLOSE(4.84496576180478,  resultsM.MaxWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(1016,              resultsM.MaxWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(-5.83293883740789, resultsM.MinWorstINLError[*si1], ERROR_LIMIT);
        CHECK_EQUAL(30,                resultsM.MinWorstINLErrorIndex[*si1]);
        CHECK_CLOSE(0.99910634453405,  resultsM.SlopeVoltsPerLSB[*si1], ERROR_LIMIT);
        CHECK_CLOSE(0.91420954167010,  resultsM.FirstCodeVoltage[*si1], ERROR_LIMIT);
        CHECK_CLOSE(1023.0,            resultsM.LastCodeVoltage[*si1], ERROR_LIMIT);

        CHECK_ARRAY_CLOSE(results.INLResults, resultsM.INLResults[*si1], 1024, ERROR_LIMIT);
        CHECK_ARRAY_CLOSE(results.DNLResults, resultsM.DNLResults[*si1], 1024, ERROR_LIMIT);
    }

} // DACEndPointAnalysis Structure

} // The end of namespace


// ####################################################################
//   Support
// ####################################################################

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
