// ****************************** Unison ***************************************
// Dac.cpp
// Source for Digital-to-Analog conversion functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"
#include "vector"
#include <errno.h>
#include <math.h>
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>

namespace UTL {

static void DacBestFitSlopeOffset( double* best_fit_slope_offset,
                                   const double* samples, int sampleCount );

static void DacFindWorstInlError( double* inl_results, int offset, 
                                  const double* samples, int sample_size, 
                                  double m, double b, double* INLResults );

static void DacBestFitAnalysisCore( const double* Samples, unsigned sampleSize,
                                    double* INLResults, double* DNLResults, 
                                    double* results );

static void DacEndPointAnalysisCore( const double* Samples, int nSampleSize,
                                     double* INLResults, double* DNLResults,
                                     double* results );

UTL_DAC DAC; // useless since all methods are static be still define for completeness

//##############################################################################
//##########  BestFitAnalysis      #############################################
//##############################################################################

#define DAC_BEST_FIT_RESULTS_SIZE 12
#define DAC_END_POINT_ANALYSIS_RESULTS_SIZE 11

FloatS1D UTL_DAC::BestFitAnalysis
(
    const FloatS1D& Samples,
    FloatS1DRef INLResults,
    FloatS1DRef DNLResults
)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D Results( DAC_BEST_FIT_RESULTS_SIZE, 0.0 );

    // Get the pointers to the Samples array, and the INL and DNL arrays.
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    // Resize the INL and DNL results to match the input data array size.
    INLResults.Resize( Samples.GetSize() );
    DNLResults.Resize( Samples.GetSize() );

    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    // Get the pointers from the return array.  We don't need to check for an error
    // because we know it's the right size.
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(DNLResults, pDNLFrom, pDNLTo)) &&
        (UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo)))
    {
        // Call the core routine.
        unsigned sampleSize = Samples.GetSize();
        DacBestFitAnalysisCore(pSamplesFrom, sampleSize, pINLFrom, pDNLFrom, pResultsFrom);
    }
    return Results;

} // BestFitAnalysis S1D array

// ############################################################################
// ############################################################################

void UTL_DAC::BestFitAnalysis
(
    const FloatS1D& Samples,
    ConverterResultsS& ADCResults
)
{
    UTL_TRACE_BIFS_SSITE();

    // Get the pointers to the Samples array, and the INL and DNL arrays.
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    // Resize the INL and DNL results to match the input data array size.
    ADCResults.INLResults.Resize( Samples.GetSize() );
    ADCResults.DNLResults.Resize( Samples.GetSize() );

    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.DNLResults, pDNLFrom, pDNLTo)))
    {
        // Call the core routine.
        unsigned sampleSize = Samples.GetSize();
        double results[DAC_BEST_FIT_RESULTS_SIZE];
    
        DacBestFitAnalysisCore(pSamplesFrom, sampleSize, pINLFrom, pDNLFrom, results);

        // Transfer the array of results to the proper members of the results struct.
        ADCResults.MaxWorstDNLError = results[0];
        ADCResults.MaxWorstDNLErrorIndex = (unsigned)results[1];

        ADCResults.MinWorstDNLError = results[2];
        ADCResults.MinWorstDNLErrorIndex = (unsigned)results[3];

        ADCResults.MaxWorstINLError = results[4];
        ADCResults.MaxWorstINLErrorIndex = (unsigned)results[5];

        ADCResults.MinWorstINLError = results[6];
        ADCResults.MinWorstINLErrorIndex = (unsigned)results[7];

        ADCResults.SlopeVoltsPerLSB = results[8];
        ADCResults.FirstCodeVoltage = results[9];
        ADCResults.LastCodeVoltage = results[10];
        ADCResults.Offset = results[11];
    }
} // BestFitAnalysis, S1D structure

// ############################################################################
// ####### DacBestFitAnalysis Single Site routine for Multithreaded use #######
// ############################################################################
void DacBestFitAnalysis_ss
(
    UTL_MT_StackS& stack
)
{
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    unsigned nSampleCount = 0;

    stack.PopConstFloat(pSamplesFrom, pSamplesTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nSampleCount = stack.PopIntS();
    stack.PopFloat(pINLFrom, pINLTo);
    stack.PopFloat(pDNLFrom, pDNLTo);

    DacBestFitAnalysisCore(pSamplesFrom, nSampleCount, pINLFrom, pDNLFrom, pResultsFrom);
} // DacBestFitAnalysis_ss

// ############################################################################
// ############################################################################
FloatM1D UTL_DAC::BestFitAnalysis
( 
    const FloatM1D& Samples, 
    FloatM1DRef INLResults, 
    FloatM1DRef DNLResults 
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(DAC_BEST_FIT_RESULTS_SIZE, 0.0 );

    // Resize the INL and DNL results to match the input data array size.
    INLResults.Resize( Samples.GetSize() );
    DNLResults.Resize( Samples.GetSize() );

    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    IntS samplesSize = Samples.GetSize();
    stack.Push( samplesSize );
    stack.Push( INLResults );
    stack.Push( DNLResults );

    UTL_MT_Execute( DacBestFitAnalysis_ss, stack );

    return Results;

}  // BestFitAnalysis M1D array

// ############################################################################
// ############################################################################

void UTL_DAC::BestFitAnalysis
( 
    const FloatM1D& Samples, 
    ConverterResultsM& ADCResults
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(DAC_BEST_FIT_RESULTS_SIZE, 0.0 );

    // Resize the INL and DNL results to match the input data array size.
    ADCResults.INLResults.Resize( Samples.GetSize() );
    ADCResults.DNLResults.Resize( Samples.GetSize() );

    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    IntS samplesSize = Samples.GetSize();
    stack.Push( samplesSize );
    stack.Push( ADCResults.INLResults );
    stack.Push( ADCResults.DNLResults );

    UTL_MT_Execute( DacBestFitAnalysis_ss, stack );

    ADCResults.MaxWorstDNLError = Results[0];
    ADCResults.MaxWorstDNLErrorIndex = Results[1];

    ADCResults.MinWorstDNLError = Results[2];
    ADCResults.MinWorstDNLErrorIndex = Results[3];

    ADCResults.MaxWorstINLError = Results[4];
    ADCResults.MaxWorstINLErrorIndex = Results[5];

    ADCResults.MinWorstINLError = Results[6];
    ADCResults.MinWorstINLErrorIndex = Results[7];

    ADCResults.SlopeVoltsPerLSB = Results[8];
    ADCResults.FirstCodeVoltage = Results[9];
    ADCResults.LastCodeVoltage = Results[10];
    ADCResults.Offset = Results[11];

} // BestFitAnalysis M1D structure 

//#############################################################################
//##########  EndPointAnalysis       ##########################################
//#############################################################################
FloatS1D UTL_DAC::EndPointAnalysis
(
    const FloatS1D& Samples,
    FloatS1DRef INLResults,
    FloatS1DRef DNLResults
)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D Results( DAC_END_POINT_ANALYSIS_RESULTS_SIZE, 0.0 );

    // Get the pointers to the Samples array, and the INL and DNL arrays.
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    // Resize the INL and DNL results to match the input data array size.
    INLResults.Resize( Samples.GetSize() );
    DNLResults.Resize( Samples.GetSize() );

    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    // Get the pointers from the return array.  We don't need to check for an error
    // because we know it's the right size.
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(DNLResults, pDNLFrom, pDNLTo)) &&
        (UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo)))
    {
        // Call the core routine.
        int sampleSize = Samples.GetSize();

        DacEndPointAnalysisCore( pSamplesFrom, sampleSize, pINLFrom, pDNLFrom, pResultsFrom );
    }
    return Results;

} // EndPointAnalysis 

//#############################################################################
//#############################################################################

void UTL_DAC::EndPointAnalysis
(
    const FloatS1D& Samples,
    ConverterResultsS& ADCResults
)
{
    UTL_TRACE_BIFS_SSITE();

    // Get the pointers to the Samples array, and the INL and DNL arrays.
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    // Resize the INL and DNL results to match the input data array size.
    ADCResults.INLResults.Resize( Samples.GetSize() );
    ADCResults.DNLResults.Resize( Samples.GetSize() );

    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.DNLResults, pDNLFrom, pDNLTo)))
    {
        // Call the core routine.
        unsigned sampleSize = Samples.GetSize();
        double results[DAC_BEST_FIT_RESULTS_SIZE];

        DacEndPointAnalysisCore( pSamplesFrom, sampleSize, pINLFrom, pDNLFrom, results );

        // Assign the proper array indexes to the ADCResults struct members.
        ADCResults.MaxWorstDNLError = results[0];
        ADCResults.MaxWorstDNLErrorIndex = (unsigned)results[1];

        ADCResults.MinWorstDNLError = results[2];
        ADCResults.MinWorstDNLErrorIndex = (unsigned)results[3];

        ADCResults.MaxWorstINLError = results[4];
        ADCResults.MaxWorstINLErrorIndex = (unsigned)results[5];

        ADCResults.MinWorstINLError = results[6];
        ADCResults.MinWorstINLErrorIndex = (unsigned)results[7];

        ADCResults.SlopeVoltsPerLSB = results[8];
        ADCResults.FirstCodeVoltage = results[9];
        ADCResults.LastCodeVoltage = results[10];
    }
} // EndPointAnalysis 2

//#############################################################################
// ###### DacEndPointAnalysis Single Site routine for Multithreaded use #######
//#############################################################################
void DacEndPointAnalysis_ss
(
    UTL_MT_StackS& stack
)
{
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    unsigned nSampleCount = 0;

    stack.PopConstFloat(pSamplesFrom, pSamplesTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nSampleCount = stack.PopIntS();
    stack.PopFloat(pINLFrom, pINLTo);
    stack.PopFloat(pDNLFrom, pDNLTo);

    DacEndPointAnalysisCore( pSamplesFrom, nSampleCount, pINLFrom, pDNLFrom, 
            pResultsFrom );

} // DacEndPointAnalysis_ss

//#############################################################################
//#############################################################################

FloatM1D UTL_DAC::EndPointAnalysis
(
    const FloatM1D& Samples,
    FloatM1DRef INLResults,
    FloatM1DRef DNLResults
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(DAC_END_POINT_ANALYSIS_RESULTS_SIZE, 0.0 );

    // Resize the INL and DNL results to match the input data array size.
    INLResults.Resize( Samples.GetSize() );
    DNLResults.Resize( Samples.GetSize() );

    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    IntS samplesSize = Samples.GetSize();
    stack.Push( samplesSize );
    stack.Push( INLResults );
    stack.Push( DNLResults );

    UTL_MT_Execute( DacEndPointAnalysis_ss, stack );

    return Results;

} // EndPointAnalysis M1D array

//#############################################################################
//#############################################################################

void UTL_DAC::EndPointAnalysis
(
    const FloatM1D& Samples,
    ConverterResultsM& ADCResults
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(DAC_END_POINT_ANALYSIS_RESULTS_SIZE, 0.0 );

    // Resize the INL and DNL results to match the input data array size.
    ADCResults.INLResults.Resize( Samples.GetSize() );
    ADCResults.DNLResults.Resize( Samples.GetSize() );

    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    IntS samplesSize = Samples.GetSize();
    stack.Push( samplesSize );
    stack.Push( ADCResults.INLResults );
    stack.Push( ADCResults.DNLResults );

    UTL_MT_Execute( DacEndPointAnalysis_ss, stack );

    ADCResults.MaxWorstDNLError = Results[0];
    ADCResults.MaxWorstDNLErrorIndex = Results[1];

    ADCResults.MinWorstDNLError = Results[2];
    ADCResults.MinWorstDNLErrorIndex = Results[3];

    ADCResults.MaxWorstINLError = Results[4];
    ADCResults.MaxWorstINLErrorIndex = Results[5];

    ADCResults.MinWorstINLError = Results[6];
    ADCResults.MinWorstINLErrorIndex = Results[7];

    ADCResults.SlopeVoltsPerLSB = Results[8];
    ADCResults.FirstCodeVoltage = Results[9];
    ADCResults.LastCodeVoltage = Results[10];

} // EndPointAnalysis M1D structure


//#############################################################################
//##########  DacBestFitSlopeOffset  ##########################################
//#############################################################################
void DacBestFitSlopeOffset(
    double* best_fit_slope_offset, 
    const double* samples, 
    int sampleCount 
)
{
    // No code changes in porting to Unison.  10 Jan 2009 SJS (Steve Sibert, Co Spgs)
    double    cA=0.0;
    double    B=0.0;
    double    C=0.0;
    double    D=0.0;
    double    E=0.0;
    double    cF=0.0;
    double    e=0.0;
    int       i=0;
    double    s1=0.0;
    double    off1=0.0;
    double    fN=0.0;

    fN = (double)sampleCount;

    s1   = (samples[sampleCount-1] - samples[0]) / (fN - 1.0);
    off1 = samples[0];

    cA = ( (fN * (fN + 1.0) * (2.0 * fN + 1.0) ) ) / 6.0;
    B = ( fN * (fN + 1.0) ) / 2.0;
    C = 0.0;
    cF = 0.0;

    for (i = 0; i < sampleCount; i++ )
    {
        e = samples[i] - off1 - ( (double)(i+1) - 1.0 ) * s1;
        C = C + e * (double)(i+1);
        cF = cF + e;
    }

    D = ( fN * (fN + 1.0) ) / 2.0;
    E = ( fN );

    best_fit_slope_offset[0] = (C * E - B * cF) / (E * cA - B * D);
    best_fit_slope_offset[1] = (cF * cA - C * D) / (E * cA - B * D);

    best_fit_slope_offset[0] = best_fit_slope_offset[0] + s1;
    best_fit_slope_offset[1] = best_fit_slope_offset[1] + off1 - s1;

}

//#############################################################################
//##########  DacFindWorstInlError      #######################################
//#############################################################################
void DacFindWorstInlError
(
    double* inl_results, 
    int offset,
    const double* samples, 
    int   sample_size, 
    double m, 
    double b, 
    double* INLResults
)
{

    int    i;

    /* initialization */
    inl_results[0+offset] = 0.0;  
    inl_results[1+offset] = 1.0;
    inl_results[2+offset] = 0.0;
    inl_results[3+offset] = 1.0;

    /* Processing */
    for ( i = 0; i < sample_size; i++ )
    {
        INLResults[i] = (samples[i] - m * (double)(i+1) - b ) / m;

        if ( INLResults[i] > inl_results[0+offset] )
        {
            inl_results[0+offset] = INLResults[i];
            inl_results[1+offset] = (double)(i+1);
        }

        if ( INLResults[i] < inl_results[2+offset] )
        {
            inl_results[2+offset] = INLResults[i];
            inl_results[3+offset] = (double)(i+1);
        }
    }
}

//#############################################################################
//##########  DacBestFitAnalysisCore    #######################################
//#############################################################################
static void DacBestFitAnalysisCore
( 
    const double* Samples, 
    unsigned nSampleCount,
    double* INLResults,
    double* DNLResults, 
    double* results 
)
{

    /* loacal */
    int    size = 0;
    double   best_fit_parameters[2];
    double   m = 0.0;
    double   b = 0.0;
    int      i = 0;

    size = nSampleCount;

    DacBestFitSlopeOffset(best_fit_parameters, Samples, size );

    m = best_fit_parameters[0]; /* volts / count */
    b = best_fit_parameters[1]; /* volts */

    DNLResults[size-1] = 0.0;
    INLResults[size-1] = 0.0;

    results[0] = results[2] = ( Samples[1] - Samples[0] - m ) / m;
    results[1] = results[3] = 1.0;

    for (i = 1; i < size; i++ )
    {
        DNLResults[i-1] = ( (Samples[i] - Samples[i-1]) - m ) / m;

        if (DNLResults[i-1]  > results[0] )
        {
            results[0] = DNLResults[i-1];
            results[1] = (double)(i);
        }

        if (DNLResults[i-1] < results[2] )
        {
            results[2] = DNLResults[i-1];
            results[3] = (double)(i);
        }
    }

    DacFindWorstInlError( results, 4, Samples, size, m, b, INLResults );

    results[8]  = m;

    results[9]  = Samples[0];
    results[10] = Samples[size-1];
    results[11] = m*1.0 + b - Samples[0];
    
} // DacBestFitAnalysisCore

//#############################################################################
//##########  DacEndPointAnalysisCore   #######################################
//#############################################################################
void DacEndPointAnalysisCore
(
    const double* Samples,
    int nSampleSize,
    double* INLResults,
    double* DNLResults,
    double* results
)
{

    // This code copied directly from calcfct.cxx.  6 Feb 2009 SJS.
    // The only changes made were to fit it into the Unison framework.

	/* local */
    double    m = 0.0;
    double    b = 0.0;
    int       i = 0;

    /* body */
    m = (Samples[nSampleSize-1] - Samples[0]) / (double)( nSampleSize - 1 );
    b = Samples[0] - m;

    results[8]  = m;    /* volts / lsb */
    results[9]  = Samples[0];
    results[10] = Samples[nSampleSize-1];

    results[0]  = results[2] = ( Samples[1] - Samples[0] - m ) / m;
    results[1]  = results[3] = 1.0;

    DNLResults[nSampleSize-1] = 0.0;

    INLResults[0]      = 0.0;

    for (i = 1; i < nSampleSize; i++ )
    {
        DNLResults[i-1] = ( (Samples[i] - Samples[i-1]) - m ) / m;

        if (DNLResults[i-1]  > results[0] )
        {
            results[0] = DNLResults[i-1];
            results[1] = (double)(i);
        }

        if (DNLResults[i-1] < results[2] )
        {
            results[2] = DNLResults[i-1];
            results[3] = (double)(i);
        }
    }

    DacFindWorstInlError( results, 4, Samples, nSampleSize, m, b, INLResults );

    results[9]  = Samples[0];
    results[10] = Samples[nSampleSize-1];
    
} // EndPointAnalysis core

} // UTL namespace
