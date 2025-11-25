// ****************************** Unison ***************************************
// Adc.cpp
// Source for Analog-to-Digital conversion functions
// ****************************** Unison ***************************************

#include <MtStack.h>
#include <UTL_TracerExtensions.h>
#include <Profiler/ProfilerTimer.hxx>
#include <errno.h>
#include <math.h>
#include <BaseObjSupport.h>

#define END_POINT_ANALYSIS_RESULTS_ARRAY_SIZE 11

namespace UTL {

static void BestFitSlopeOffset( double* best_fit_slope_offset,
                                   const double* samples, int sampleCount );

static void FindWorstINLError( double* INLResults, double* INL,
                                     signed int sampleSize);

static void BestFitAnalysisCore( const int* Samples, int nADCCodes,
                                     double Vmin, double Vmax,
                                     double* INL, double* DNL, double* results, 
                                     unsigned samplesCount, int& index, int& error_code );

static void EndPointAnalysisCore( const int* Samples, int nADCCodes,
                                      double Vmin, double Vmax,
                                      double* INL, double* DNL,
                                      double results[END_POINT_ANALYSIS_RESULTS_ARRAY_SIZE],
                                      unsigned samplesCount, int& index, int& error_code);

UTL_ADC ADC; // useless since all methods are static be still define for completeness

//##############################################################################
//##########  BestFitAnalysis      #############################################
//##############################################################################

#define BEST_FIT_ANALYSIS_RESULTS_ARRAY_SIZE 12
#define UTL_ADC_MAXIMUM_ADC_SAMPLES_COUNT 65536    // 16-bit ADC 

#define ADC_NO_ERROR         0
#define ADC_NEGATIVE_ERROR   1
#define ADC_HISTOGRAM_ERROR  2

/*
* Shows an error message in case of bad index value
*/
static void errorMsg(IntS error, IntS value, IntS index, const StringS& fName, SITE site = NO_SITES)
{
    if (error == ADC_NEGATIVE_ERROR)
    {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Samples value", value));
        value_list.push_back (UTL_ErrorValueInfo("Samples value index", index));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                         fName + " function - "
                         "The Samples argument has a negative value.", 
                         UTL_VOID, site, value_list, __FILE__, __LINE__);
    }
    else if (error == ADC_HISTOGRAM_ERROR)
    {
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("Samples value", value));
        value_list.push_back (UTL_ErrorValueInfo("Samples value index", index));
        UTL_ReportError (UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                         fName + " function - "
                         "The Samples argument has a value that caused a histogram error.", 
                         UTL_VOID, site, value_list, __FILE__, __LINE__);
    }
}


static bool checkADCCodeRange(IntS nADCcodes,const StringS& fName, SITE site = NO_SITES)
{
    if (nADCcodes > UTL_ADC_MAXIMUM_ADC_SAMPLES_COUNT) // 16-bit ADC 
    { 
        UTL_ErrorValueList  value_list;
        value_list.push_back (UTL_ErrorValueInfo("ADC codes", nADCcodes));
        value_list.push_back (UTL_ErrorValueInfo("Max ADC Codes", IntS(UTL_ADC_MAXIMUM_ADC_SAMPLES_COUNT)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, 
                    fName + "function-"
                    "Maximun number of ADC codes exceeded.",
                     UTL_VOID, NO_SITES, value_list,__FILE__, __LINE__ );
        return false;
    }
    return true;
}

FloatS1D UTL_ADC::BestFitAnalysis
(
    const IntS1D& Samples,
    IntS   nADCCodes,
    FloatS Vmin,
    FloatS Vmax,
    FloatS1DRef INLResults,
    FloatS1DRef DNLResults
)
{
    UTL_TRACE_BIFS_SSITE();

    FloatS1D pResults(BEST_FIT_ANALYSIS_RESULTS_ARRAY_SIZE, 0.0);

    if ( !checkADCCodeRange(nADCCodes,"UTL_ADC::BestFitAnalysis") ) 
        return pResults;

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    INLResults.Resize( nADCCodes );
    DNLResults.Resize( nADCCodes );

    // Set the offset of the INLResults and DNLResults array.
    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );

    // Get the pointers to the input Samples array, the output INLResults
    // and DNLResults arrays, and the results S1D array to pass to the
    // core routine.  Thanks to Todor for this idea.

    // Samples array pointers.
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    // INLResults output array pointers.
    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    // DNLResults output array pointers.
    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    // Return value array pointers.  Don't need to error check because we
    // initialized the array ourselves.  Still, it's allocated on the stack
    // and will disappear after we return, so we're counting on the Structured
    // Variables code to do the proper copying.
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;
    
    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(DNLResults, pDNLFrom, pDNLTo)) &&
        (UTL_SV_Helpers::GetPointers(pResults, pResultsFrom, pResultsTo)))
    {
        // Call the core routine to do the work.
    	int index, error_code;
        BestFitAnalysisCore( pSamplesFrom, nADCCodes, Vmin, Vmax,
                             pINLFrom, pDNLFrom, pResultsFrom, pSamplesTo - pSamplesFrom, index, error_code );
        if (error_code != ADC_NO_ERROR)
            errorMsg(error_code, Samples[index], index, "UTL_ADC::BestFitAnalysis");
    }
    return pResults;

} // BestFitAnalysis with array

//##############################################################################
//##############################################################################

void UTL_ADC::BestFitAnalysis
(
    const IntS1D& Samples,
    IntS   nADCCodes,
    FloatS Vmin,
    FloatS Vmax,
    ConverterResultsS& ADCResults
)
{
    UTL_TRACE_BIFS_SSITE();

    if ( !checkADCCodeRange(nADCCodes,"UTL_ADC::BestFitAnalysis") )
        return;

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    ADCResults.INLResults.Resize( nADCCodes );
    ADCResults.DNLResults.Resize( nADCCodes );

    // Set the offset of the INLResults and DNLResults array in the ADCResults struct.
    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );

    double localResults[BEST_FIT_ANALYSIS_RESULTS_ARRAY_SIZE];

    // Initialize pResults.
    for (int index=0; index < BEST_FIT_ANALYSIS_RESULTS_ARRAY_SIZE; index++)
    {
        localResults[index] = 0.0;
    }

    // Step through the input Samples S1D array and transfer the data into the 
    // local container.
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.DNLResults, pDNLFrom, pDNLTo)))
    {
        // Call the core routine to do the work.
        int index, error_code;
        BestFitAnalysisCore( pSamplesFrom, nADCCodes, Vmin, Vmax,
                             pINLFrom, pDNLFrom, localResults, pSamplesTo - pSamplesFrom, index, error_code );

        if (error_code != ADC_NO_ERROR)
		{
            errorMsg(error_code, Samples[index], index, "UTL_ADC::BestFitAnalysis");
            return;
        }

		    // Transfer the array of results to the proper members of the results struct.
        ADCResults.MaxWorstDNLError = localResults[0];
        ADCResults.MaxWorstDNLErrorIndex = (unsigned)localResults[1];

        ADCResults.MinWorstDNLError = localResults[2];
        ADCResults.MinWorstDNLErrorIndex = (unsigned)localResults[3];

        ADCResults.MaxWorstINLError = localResults[4];
        ADCResults.MaxWorstINLErrorIndex = (unsigned)localResults[5];

        ADCResults.MinWorstINLError = localResults[6];
        ADCResults.MinWorstINLErrorIndex = (unsigned)localResults[7];

        ADCResults.SlopeVoltsPerLSB = localResults[8];
        ADCResults.FirstCodeVoltage = localResults[9];
        ADCResults.LastCodeVoltage = localResults[10];
        ADCResults.Offset = localResults[11];
    }
} // BestFitAnalysis with Structure

// ############################################################################
// ############ Best Fit Analysis Single Site routine for MultiThreaded use.
// ############################################################################

void BestFitAnalysis_ss(
    UTL_MT_StackS& stack
)
{
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    int nADCCodes;
    float Vmin; 
    float Vmax;

    // Get the parameter data from the MT stack.

    stack.PopConstInt(pSamplesFrom, pSamplesTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nADCCodes = stack.PopIntS();
    Vmin = stack.PopFloatS();
    Vmax = stack.PopFloatS();
    stack.PopFloat(pINLFrom, pINLTo);
    stack.PopFloat(pDNLFrom, pDNLTo);
    IntS &Index = stack.PopIntS();
    IntS &ErrorCode = stack.PopIntS();
    int index, error_code;

    // Call the core routine to do the work.

    BestFitAnalysisCore( pSamplesFrom, nADCCodes, Vmin, Vmax, 
                        pINLFrom, pDNLFrom, pResultsFrom, pSamplesTo - pSamplesFrom, index, error_code );
    Index = index;
    ErrorCode = error_code;
}  // BestFitAnalysis Single Site routine

// ############################################################################
// ############################################################################

FloatM1D UTL_ADC::BestFitAnalysis
( 
    const IntM1D& Samples, 
    IntM nADCCodes,
    FloatM Vmin, 
    FloatM Vmax, 
    FloatM1DRef INLResults, 
    FloatM1DRef DNLResults 
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( BEST_FIT_ANALYSIS_RESULTS_ARRAY_SIZE, 0.0 );

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    UTL::SITE site = utl_Sites::GetFirstActiveSite();
    if ( !checkADCCodeRange(nADCCodes[site],"UTL_ADC::BestFitAnalysis") )
        return Results;

    INLResults.Resize( nADCCodes[site] );
    DNLResults.Resize( nADCCodes[site] );

    // Make sure that both INLResults and DNLResults have the proper offsets.
    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );

    IntM Index, ErrorCode;

    // Push the required parameters onto the stack.
    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    stack.Push( nADCCodes );
    stack.Push( Vmin );
    stack.Push( Vmax );
    stack.Push( INLResults );
    stack.Push( DNLResults );
    stack.Push( Index );
    stack.Push( ErrorCode );

    UTL_MT_Execute(BestFitAnalysis_ss, stack );
    // Check if there was an error
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        if (ErrorCode[*si1] != ADC_NO_ERROR)
        {
            errorMsg(ErrorCode[*si1], Samples[*si1][Index[*si1]], Index[*si1], "UTL_ADC::BestFitAnalysis",*si1);
        }
    }
    return Results;
}  // BestFitAnalysis M1D

// ############################################################################
// ############################################################################

void UTL_ADC::BestFitAnalysis
( 
    const IntM1D& Samples, 
    IntM nADCCodes,
    FloatM Vmin, 
    FloatM Vmax, 
    ConverterResultsM& ADCResults
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( BEST_FIT_ANALYSIS_RESULTS_ARRAY_SIZE, 0.0 );

    UTL::SITE site = utl_Sites::GetFirstActiveSite();
    if ( !checkADCCodeRange(nADCCodes[site],"UTL_ADC::BestFitAnalysis") ) 
        return;

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    ADCResults.INLResults.Resize( nADCCodes[site] );
    ADCResults.DNLResults.Resize( nADCCodes[site] );

    // Make sure that both INLResults and DNLResults have the proper offsets.
    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );

    IntM Index,ErrorCode;

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    stack.Push( nADCCodes );
    stack.Push( Vmin );
    stack.Push( Vmax );
    stack.Push( ADCResults.INLResults );
    stack.Push( ADCResults.DNLResults );
    stack.Push( Index );
    stack.Push( ErrorCode );

    UTL_MT_Execute(BestFitAnalysis_ss, stack );

    // Check if there was an error
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {   
        if (ErrorCode[*si1] != ADC_NO_ERROR)
        {
            errorMsg(ErrorCode[*si1], Samples[*si1][Index[*si1]], Index[*si1], "UTL_ADC::BestFitAnalysis",*si1);
        }
    }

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

} // BestFitAnalysis signature 4

//#############################################################################
//##########  EndPointAnalysis       ##########################################
//#############################################################################

FloatS1D UTL_ADC::EndPointAnalysis
(
    const IntS1D& Samples,
    IntS   nADCCodes,
    FloatS Vmin,
    FloatS Vmax,
    FloatS1DRef INLResults,
    FloatS1DRef DNLResults
)
{
    UTL_TRACE_BIFS_SSITE();

    // The return temporary variable from the stack.  We counting on the
    // smarts of the Structured Variable classes to make the necessary copy.
    // We have to instantiate it here so the error checks have something to return.
    FloatS1D pResults(END_POINT_ANALYSIS_RESULTS_ARRAY_SIZE, 0.0);

    if ( !checkADCCodeRange(nADCCodes,"UTL_ADC::EndPointAnalysis") ) 
        return pResults;

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    INLResults.Resize( nADCCodes);
    DNLResults.Resize( nADCCodes);

    // Set the offsets of the INLResults and DNLResults arrays before getting the pointers.
    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );

    // Get the pointers to the input Samples array, the output INL and DNL
    // arrays, and the results S1D array to pass to the core routine.  Thanks
    // to Todor for this info.

    // Samples array pointers.
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    // INLResults output array pointers.
    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    // DNLResults output array pointers.
    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    // Return value array pointers.  Don't need to error check because we
    // initialized the array ourselves.  Still, it's allocated on the stack
    // and will disappear after we return, so we're counting on the Structured
    // Variables code to do the proper copying.
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(DNLResults, pDNLFrom, pDNLTo)) &&
        (UTL_SV_Helpers::GetPointers(pResults, pResultsFrom, pResultsTo)))
    {
        int index, error_code;
        EndPointAnalysisCore( pSamplesFrom, nADCCodes, Vmin, Vmax,
                              pINLFrom, pDNLFrom, pResultsFrom, pSamplesTo - pSamplesFrom, index, error_code );

        if (error_code != ADC_NO_ERROR)
        {
            errorMsg(error_code, Samples[index], index, "UTL_ADC::EndPointAnalysis");
        }
    }
    return pResults;

} // EndPointAnalysis S1D

//#############################################################################
//#############################################################################

void UTL_ADC::EndPointAnalysis
(
    const IntS1D& Samples,
    IntS   nADCCodes,
    FloatS Vmin,
    FloatS Vmax,
    ConverterResultsS& ADCResults
)
{
    UTL_TRACE_BIFS_SSITE();

    if ( !checkADCCodeRange(nADCCodes,"UTL_ADC::EndPointAnalysis") ) 
        return;

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    ADCResults.INLResults.Resize( nADCCodes ); 
    ADCResults.DNLResults.Resize( nADCCodes ); 

    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );
 
    // Samples array pointers.
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    // INL output array pointers.
    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    // DNLResults output array pointers.
    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.INLResults, pINLFrom, pINLTo)) &&
        (UTL_SV_Helpers::GetPointers(ADCResults.DNLResults, pDNLFrom, pDNLTo)))
    {
        double pResults[END_POINT_ANALYSIS_RESULTS_ARRAY_SIZE];
        for (int i=0; i<END_POINT_ANALYSIS_RESULTS_ARRAY_SIZE; i++)
        {
            pResults[i] = 0.0;
        }

        int index, error_code;
        EndPointAnalysisCore( pSamplesFrom, nADCCodes, Vmin, Vmax,
							  pINLFrom, pDNLFrom, pResults, pSamplesTo - pSamplesFrom, index, error_code );
        if (error_code != ADC_NO_ERROR)
        {
            errorMsg(error_code, Samples[index], index, "UTL_ADC::EndPointAnalysis");
            return;
        }

        // Assign the proper array indexes to the ADCResults struct members.
        ADCResults.MaxWorstDNLError = pResults[0];
        ADCResults.MaxWorstDNLErrorIndex = (unsigned)pResults[1];

        ADCResults.MinWorstDNLError = pResults[2];
        ADCResults.MinWorstDNLErrorIndex = (unsigned)pResults[3];

        ADCResults.MaxWorstINLError = pResults[4];
        ADCResults.MaxWorstINLErrorIndex = (unsigned)pResults[5];

        ADCResults.MinWorstINLError = pResults[6];
        ADCResults.MinWorstINLErrorIndex = (unsigned)pResults[7];

        ADCResults.SlopeVoltsPerLSB = pResults[8];
        ADCResults.FirstCodeVoltage = pResults[9];
        ADCResults.LastCodeVoltage = pResults[10];
        ADCResults.Offset = 0.0;//?/pResults[11];
    }
} // EndPointAnalysis ConverterResults structure

// ############################################################################
// ############ End Point Analysis Single Site routine for MultiThreaded use.
// ############################################################################

void UTL_EndPointAnalysis_ss(
    UTL_MT_StackS& stack
)
{
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    double* pINLFrom = NULL;
    double* pINLTo = NULL;

    double* pDNLFrom = NULL;
    double* pDNLTo = NULL;

    int nADCCodes;
    double Vmin; 
    double Vmax;

    // Get the parameter data from the MT stack.

    stack.PopConstInt(pSamplesFrom, pSamplesTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    nADCCodes = stack.PopIntS();
    Vmin = stack.PopFloatS();
    Vmax = stack.PopFloatS();
    stack.PopFloat(pINLFrom, pINLTo);
    stack.PopFloat(pDNLFrom, pDNLTo);
    IntS &Index = stack.PopIntS();
    IntS &ErrorCode = stack.PopIntS();
    int index, error_code;

    // Call the core routine to do the work.

    EndPointAnalysisCore( pSamplesFrom, nADCCodes, Vmin, Vmax, 
                         pINLFrom, pDNLFrom, pResultsFrom, pSamplesTo - pSamplesFrom, index, error_code );
    Index = index;
    ErrorCode = error_code;
} // EndPointAnalysis_ss

//#############################################################################
//#############################################################################

FloatM1D UTL_ADC::EndPointAnalysis
(
    const IntM1D& Samples,
    IntM   nADCCodes,
    FloatM Vmin,
    FloatM Vmax,
    FloatM1DRef INLResults,
    FloatM1DRef DNLResults
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( BEST_FIT_ANALYSIS_RESULTS_ARRAY_SIZE, 0.0 );

    UTL::SITE site = utl_Sites::GetFirstActiveSite();
    if ( !checkADCCodeRange(nADCCodes[site],"UTL_ADC::EndPointAnalysis") ) 
        return Results;

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    INLResults.Resize( nADCCodes[site] );
    DNLResults.Resize( nADCCodes[site] );

    // Make sure that both INLResults and DNLResults have the proper offsets.
    //INLResults.SetOffset( Samples.GetOffset() );
    //DNLResults.SetOffset( Samples.GetOffset() );
    IntM Index, ErrorCode;

    // Push the required parameters onto the stack.
    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    stack.Push( nADCCodes );
    stack.Push( Vmin );
    stack.Push( Vmax );
    stack.Push( INLResults );
    stack.Push( DNLResults );
    stack.Push( Index );
    stack.Push( ErrorCode );

    UTL_MT_Execute(UTL_EndPointAnalysis_ss, stack );

    // Check if there was an error
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        if (ErrorCode[*si1] != ADC_NO_ERROR)
        {
            errorMsg(ErrorCode[*si1], Samples[*si1][Index[*si1]], Index[*si1], "UTL_ADC::EndPointAnalysis",*si1);
        }
    }

    return Results;

} // EndPointAnalysis M1D

//#############################################################################
//#############################################################################

void UTL_ADC::EndPointAnalysis
(
    const IntM1D& Samples,
    IntM   nADCCodes,
    FloatM Vmin,
    FloatM Vmax,
    ConverterResultsM& ADCResults
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results( END_POINT_ANALYSIS_RESULTS_ARRAY_SIZE, 0.0 );

    UTL::SITE site = utl_Sites::GetFirstActiveSite();
    if ( !checkADCCodeRange(nADCCodes[site],"UTL_ADC::EndPointAnalysis") ) 
        return;

    // Set the size of the INL and DNL results to match the size of nADCCodes value.
    ADCResults.INLResults.Resize( nADCCodes[site] );
    ADCResults.DNLResults.Resize( nADCCodes[site] );

    // Make sure that both INLResults and DNLResults have the proper offsets.
    //ADCResults.INLResults.SetOffset( Samples.GetOffset() );
    //ADCResults.DNLResults.SetOffset( Samples.GetOffset() );
    IntM Index, ErrorCode;

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    stack.Push( nADCCodes );
    stack.Push( Vmin );
    stack.Push( Vmax );
    stack.Push( ADCResults.INLResults );
    stack.Push( ADCResults.DNLResults );
    stack.Push( Index );
    stack.Push( ErrorCode );


    UTL_MT_Execute(UTL_EndPointAnalysis_ss, stack );

    // Check if there was an error
    for(SiteIter si1 = ActiveSites.Begin(); !si1.End(); ++si1)
    {
        if (ErrorCode[*si1] != ADC_NO_ERROR)
        {
            errorMsg(ErrorCode[*si1], Samples[*si1][Index[*si1]], Index[*si1], "UTL_ADC::EndPointAnalysis",*si1);
        }
    }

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
} // EndPointAnalysis M1D ConverterResults structure

//#############################################################################
//##########  Tally          ##################################################
//#############################################################################
IntS1D UTL_ADC::Tally
(
    const IntS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    int data_w = 0;
    unsigned samplesSize = Samples.GetSize();

    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;
    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    IntS1D results( samplesSize, 0 );
    //results.SetOffset( Samples.GetOffset() );
  
    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo)))
    {
        // Go thru the data and count the tallies.
        while (pSamplesFrom < pSamplesTo)
        {
            data_w = *pSamplesFrom++;

            if ((data_w >= 0) && (data_w < (int)samplesSize))
            {
        	    pResultsFrom[data_w] += 1;
            }
        }
    }
    return results;

} // Tally IntS1D

//#############################################################################
//#############################################################################
UnsignedS1D UTL_ADC::Tally
(
    const UnsignedS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    unsigned  data_w = 0;
    unsigned  samplesSize = Samples.GetSize();

    const unsigned* pSamplesFrom = NULL;
    const unsigned* pSamplesTo = NULL;
    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    UnsignedS1D results(samplesSize, 0 );
    //results.SetOffset( Samples.GetOffset() );

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo)))
    {
        // Go thru the data and count the tallies.
        while (pSamplesFrom < pSamplesTo)
        {
            data_w = *pSamplesFrom++;

            if (data_w < samplesSize)
            {
                pResultsFrom[data_w] += 1;
            }
        }
    }
    return results;

} // Tally UnsignedS1D

//#############################################################################
//#############################################################################
FloatS1D UTL_ADC::Tally
(
    const FloatS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    int data_w = 0;
    unsigned samplesSize = Samples.GetSize();

    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    FloatS1D results(samplesSize, 0.0 );
    //results.SetOffset( Samples.GetOffset() );

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo)))
    {
        // Tally the data
        while (pSamplesFrom < pSamplesTo)
        {
            // Round each sample point.
            data_w = (int)floor(*pSamplesFrom+0.5);

            // Add the tally mark.
            if ((data_w >= 0) && (data_w < (int)samplesSize))
            {
                pResultsFrom[data_w] += 1;
            }
            pSamplesFrom++;
        }
    }
    return results;

} // Tally FloatS1D

// ############################################################################
// ############ Tally Single Site routines using MultiThreaded engine.  #######
// ############################################################################

void Tally_int_ss(
    UTL_MT_StackS& stack
)
{
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    int  maxIndex = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstInt(pSamplesFrom, pSamplesTo);
    stack.PopInt(pResultsFrom, pResultsTo);
    maxIndex = stack.PopIntS();

    // Do the work.

    int dataIndex = 0;

    while (pSamplesFrom < pSamplesTo)
    {
        dataIndex = *pSamplesFrom++;
        if ((dataIndex >= 0) && (dataIndex < maxIndex))
        {
            pResultsFrom[dataIndex] += 1;
        }
    }

}  // Tally Single Site int routine

// ############################################################################
// ############################################################################

void Tally_unsigned_ss(
    UTL_MT_StackS& stack
)
{
    const unsigned* pSamplesFrom = NULL;
    const unsigned* pSamplesTo = NULL;

    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    int  maxIndex = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstUnsigned(pSamplesFrom, pSamplesTo);
    stack.PopUnsigned(pResultsFrom, pResultsTo);
    maxIndex = stack.PopIntS();

    // Do the work.

    unsigned dataIndex = 0;

    while (pSamplesFrom < pSamplesTo)
    {
        dataIndex = *pSamplesFrom++;
        if (dataIndex < (unsigned)maxIndex)
        {
            pResultsFrom[dataIndex] += 1;
        }
    }

}  // Tally Single Site unsigned routine

// ############################################################################
// ############################################################################

void Tally_float_ss(
    UTL_MT_StackS& stack
)
{
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    int  maxIndex = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstFloat(pSamplesFrom, pSamplesTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    maxIndex = stack.PopIntS();

    // Do the work.

    int dataIndex = 0;

    while (pSamplesFrom < pSamplesTo)
    {
        // Round each sample point.
        dataIndex = (int)floor(*pSamplesFrom+0.5);

        if ((dataIndex >= 0) && (dataIndex < maxIndex))
        {
            pResultsFrom[dataIndex] += 1;
        }
        pSamplesFrom++;
    }

}  // Tally Single Site float routine


//#############################################################################
//#############################################################################
IntM1D UTL_ADC::Tally // One dimensional multisite array.
(
    const IntM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    IntM1D Results(Samples.GetSize(), 0);
    //Results.SetOffset( Samples.GetOffset());

    // Push the data on the stack and execute

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    IntS count = Samples.GetSize();
    stack.Push( count );
    UTL_MT_Execute(Tally_int_ss, stack);

    return Results;

} // Tally IntM1D

//#############################################################################
//#############################################################################
UnsignedM1D UTL_ADC::Tally
(
    const UnsignedM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    UnsignedM1D Results(Samples.GetSize(), 0);
    //Results.SetOffset(Samples.GetOffset());

    // Push the data on the stack and execute

    UTL_MT_Stack stack;
    stack.Push( Samples );
    stack.Push( Results );
    IntS count = Samples.GetSize();
    stack.Push( count );
    UTL_MT_Execute(Tally_unsigned_ss, stack);

    return Results;

} // Tally UnsignedM1D

//#############################################################################
//#############################################################################
FloatM1D UTL_ADC::Tally
(
    const FloatM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(Samples.GetSize(), 0.0);

    UTL_MT_Stack stack;
    stack.Push(Samples);
    stack.Push(Results);
    IntS count = Samples.GetSize();
    stack.Push(count);
    UTL_MT_Execute(Tally_float_ss, stack);

    return Results;

} // Tally FloatM1D


//#############################################################################
//##########  Weight                 ##########################################
//#############################################################################

IntS1D UTL_ADC::Weight(
    const IntS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    /* local */
    int index = 0;
    int samplesSize = Samples.GetSize();
    int data = 0;

    IntS1D results( Samples.GetSize(), 0);

    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo)))
    {
        index = 0;
        while (pSamplesFrom < pSamplesTo)
        {
            data = *pSamplesFrom++;
      
            if ( (data >= 0) && (data < samplesSize) )
            {
                pResultsFrom[data] += (index + 1);
            }
            index++;
        }
    }
    return results;

} // Weight IntS1D

//#############################################################################
//#############################################################################
UnsignedS1D UTL_ADC::Weight(
    const UnsignedS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    /* local */
    int index = 0;
    unsigned samplesSize = Samples.GetSize();
    unsigned data = 0;

    UnsignedS1D results(samplesSize, 0);

    const unsigned* pSamplesFrom = NULL;
    const unsigned* pSamplesTo = NULL;

    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo)))
    {
        index = 0;
        while (pSamplesFrom < pSamplesTo)
        {
            data = *pSamplesFrom++;
      
            if (data < samplesSize)
            {
                pResultsFrom[data] += (index + 1);
            }
            index++;
        }
    }
    return results;

} // Weight UnsignedS1D

//#############################################################################
//#############################################################################
FloatS1D UTL_ADC::Weight(
    const FloatS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    /* local */
    int index = 0;
    int samplesSize = Samples.GetSize();
    int data = 0;

    FloatS1D results(samplesSize, 0);
    //results.SetOffset( Samples.GetOffset() );

    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(results, pResultsFrom, pResultsTo)))
    {
         while (pSamplesFrom < pSamplesTo)
         {
             data = (int)floor( *pSamplesFrom + 0.5 );
      
             if ( (data >= 0) && (data < samplesSize) )
             {
                 pResultsFrom[data] += (index + 1);
             }

             pSamplesFrom++;
             index++;
         }
    }
    return results;

} // Weight FloatS1D

// ############################################################################
// ############ Wieght Single Site routines using MultiThreaded engine.  ######
// ############################################################################

void Weight_int_ss(
    UTL_MT_StackS& stack
)
{
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    int  samplesSize = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstInt(pSamplesFrom, pSamplesTo);
    stack.PopInt(pResultsFrom, pResultsTo);
    samplesSize = stack.PopIntS();

    // Do the work.

    int index = 0;
    int data = 0;
    while (pSamplesFrom < pSamplesTo)
    {
        data = *pSamplesFrom++;
      
        if ( (data >= 0) && (data < samplesSize) )
        {
            pResultsFrom[data] += (index + 1);
        }
        index++;
    }

}  // Weight Single Site int routine

// ############################################################################

void Weight_unsigned_ss(
    UTL_MT_StackS& stack
)
{
    const unsigned* pSamplesFrom = NULL;
    const unsigned* pSamplesTo = NULL;

    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    int  samplesSize = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstUnsigned(pSamplesFrom, pSamplesTo);
    stack.PopUnsigned(pResultsFrom, pResultsTo);
    samplesSize = stack.PopIntS();

    // Do the work.

    int index = 0;
    unsigned data = 0;
    while (pSamplesFrom < pSamplesTo)
    {
        data = *pSamplesFrom++;
      
        if (data < (unsigned)samplesSize)
        {
            pResultsFrom[data] += (index + 1);
        }
        index++;
    }

}  // Weight Single Site unsigned routine

// ############################################################################

void Weight_float_ss(
    UTL_MT_StackS& stack
)
{
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    int  samplesSize = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstFloat(pSamplesFrom, pSamplesTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    samplesSize = stack.PopIntS();

    // Do the work.

    int index = 0;
    int data = 0;
    while (pSamplesFrom < pSamplesTo)
    {
        data = (int)floor(*pSamplesFrom + 0.5);
      
        if ( (data >= 0) && (data < samplesSize) )
        {
            pResultsFrom[data] += (index + 1);
        }
        pSamplesFrom++;
        index++;
    }

}  // Weight Single Site float routine

//#############################################################################
//#############################################################################
IntM1D UTL_ADC::Weight(
    const IntM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    IntM1D Results(Samples.GetSize(), 0);
    //Results.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push(Samples);
    stack.Push(Results);
    IntS count = Samples.GetSize();
    stack.Push(count);
    UTL_MT_Execute(Weight_int_ss, stack);

    return Results;

} // Weight IntM1D
 
//#############################################################################
//#############################################################################
UnsignedM1D UTL_ADC::Weight(
    const UnsignedM1D& Samples
)
{ 
    UTL_TRACE_BIFS_MSITE();

    UnsignedM1D Results(Samples.GetSize(), 0);
    //Results.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push(Samples);
    stack.Push(Results);
    IntS count = Samples.GetSize();
    stack.Push(count);
    UTL_MT_Execute(Weight_unsigned_ss, stack);

    return Results;
} // Weight UnsignedM1D
 
//#############################################################################
//#############################################################################
FloatM1D UTL_ADC::Weight(
    const FloatM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(Samples.GetSize(), 0.0);
    //Results.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push(Samples);
    stack.Push(Results);
    IntS count = Samples.GetSize();
    stack.Push(count);
    UTL_MT_Execute(Weight_float_ss, stack);

    return Results;

} // Weight FloatM1D

//#############################################################################
//##########  CumulativeHistogram  ############################################
//#############################################################################

IntS1D UTL_ADC::CumulativeHistogram(
    const IntS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;
    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    int samplesSize = Samples.GetSize();
    IntS1D Results( samplesSize, 0 );
    //Results.SetOffset( Samples.GetOffset() );

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo)))
    {
        int sum = 0;
        int index = 0;

        /* go thru data and accumulate the histogam */
        for ( index = 0; index < samplesSize; index++ )
        {
            sum += *pSamplesFrom++;
            pResultsFrom[index] = sum;
        }
    }
    return Results;

} // CumulativeHistogram IntS1D

//#############################################################################
//#############################################################################

UnsignedS1D UTL_ADC::CumulativeHistogram(
    const UnsignedS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    const unsigned* pSamplesFrom = NULL;
    const unsigned* pSamplesTo = NULL;
    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    int samplesSize = Samples.GetSize();
    UnsignedS1D Results( samplesSize, 0 );
    //Results.SetOffset( Samples.GetOffset() );

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo)))
    {
        unsigned sum = 0;
        int index = 0;

        /* go thru data and accumulate the histogam */
        for ( index = 0; index < samplesSize; index++ )
        {
            sum += *pSamplesFrom++;
            pResultsFrom[index] = sum;
        }
    }
    return Results;

} // CumulativeHistogram UnsignedS1D

//#############################################################################
//#############################################################################

FloatS1D UTL_ADC::CumulativeHistogram(
    const FloatS1D& Samples
)
{
    UTL_TRACE_BIFS_SSITE();

    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;
    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    int samplesSize = Samples.GetSize();
    FloatS1D Results( samplesSize, 0.0 );
    //Results.SetOffset( Samples.GetOffset() );

    if ((UTL_SV_Helpers::GetPointers(Samples, pSamplesFrom, pSamplesTo)) &&
        (UTL_SV_Helpers::GetPointers(Results, pResultsFrom, pResultsTo)))
    {
        double sum = 0.0;
        int index = 0;

        /* go thru data and accumulate the histogam */
        for ( index = 0; index < samplesSize; index++ )
        {
            sum += *pSamplesFrom++;
            pResultsFrom[index] = sum;
        }
    }
    return Results;

} // CumulativeHistogram FloatS1D

// ############################################################################
// ############ CumulativeHistogram Single Site routines using MultiThreaded engine.  #####
// ############################################################################

void CumHist_int_ss(
    UTL_MT_StackS& stack
)
{
    const int* pSamplesFrom = NULL;
    const int* pSamplesTo = NULL;

    int* pResultsFrom = NULL;
    int* pResultsTo = NULL;

    int  samplesSize = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstInt(pSamplesFrom, pSamplesTo);
    stack.PopInt(pResultsFrom, pResultsTo);
    samplesSize = stack.PopIntS();

    // Do the work.

    int sum = 0;
    int index = 0;

    /* go thru data and accumulate the histogam */
    for ( index = 0; index < samplesSize; index++ )
    {
      sum += *pSamplesFrom++;
      pResultsFrom[index] = sum;
    }

}  // CumHist Single Site int routine

// ############################################################################

void CumHist_unsigned_ss(
    UTL_MT_StackS& stack
)
{
    const unsigned* pSamplesFrom = NULL;
    const unsigned* pSamplesTo = NULL;

    unsigned* pResultsFrom = NULL;
    unsigned* pResultsTo = NULL;

    int  samplesSize = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstUnsigned(pSamplesFrom, pSamplesTo);
    stack.PopUnsigned(pResultsFrom, pResultsTo);
    samplesSize = stack.PopIntS();

    // Do the work.

    unsigned sum = 0;
    int index = 0;

    /* go thru data and accumulate the histogam */
    for ( index = 0; index < samplesSize; index++ )
    {
      sum += *pSamplesFrom++;
      pResultsFrom[index] = sum;
    }

}  // CumHist Single Site unsigned routine


// ############################################################################

void CumHist_float_ss(
    UTL_MT_StackS& stack
)
{
    const double* pSamplesFrom = NULL;
    const double* pSamplesTo = NULL;

    double* pResultsFrom = NULL;
    double* pResultsTo = NULL;

    int  samplesSize = 0;

    // Get the parameter data from the MT stack.

    stack.PopConstFloat(pSamplesFrom, pSamplesTo);
    stack.PopFloat(pResultsFrom, pResultsTo);
    samplesSize = stack.PopIntS();

    // Do the work.

    double sum = 0;
    int index = 0;

    /* go thru data and accumulate the histogam */
    for ( index = 0; index < samplesSize; index++ )
    {
      sum += *pSamplesFrom++;
      pResultsFrom[index] = sum;
    }

}  // CumHist Single Site float routine


// ############################################################################
IntM1D UTL_ADC::CumulativeHistogram(
    const IntM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    IntM1D Results(Samples.GetSize(), 0);
    //Results.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push(Samples);
    stack.Push(Results);
    IntS count = Samples.GetSize();
    stack.Push(count);
    UTL_MT_Execute(CumHist_int_ss, stack);

    return Results;

} // CumulativeHistogram IntM1D

//#############################################################################
//#############################################################################

UnsignedM1D UTL_ADC::CumulativeHistogram(
    const UnsignedM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    UnsignedM1D Results(Samples.GetSize(), 0);
    //Results.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push(Samples);
    stack.Push(Results);
    IntS count = Samples.GetSize();
    stack.Push(count);
    UTL_MT_Execute(CumHist_unsigned_ss, stack);

    return Results;
} // CumulativeHistogram UnsignedM1D

//#############################################################################
//#############################################################################

FloatM1D UTL_ADC::CumulativeHistogram(
    const FloatM1D& Samples
)
{
    UTL_TRACE_BIFS_MSITE();

    FloatM1D Results(Samples.GetSize(), 0.0);
    //Results.SetOffset( Samples.GetOffset() );

    UTL_MT_Stack stack;
    stack.Push(Samples);
    stack.Push(Results);
    IntS count = Samples.GetSize();
    stack.Push(count);
    UTL_MT_Execute(CumHist_float_ss, stack);

    return Results;
} // CumulativeHistogram FloatM1D

//#########################################################################
//##########  BestFitSlopeOffset    #######################################
//#########################################################################
void BestFitSlopeOffset(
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

} // BestFitSlopeOffset

//#########################################################################
//##########  FindWorstINLError     #######################################
//#########################################################################
void FindWorstINLError
(
    double* inlResults, 
    double* inl, 
    signed int    sampleSize 
)
{

    int   i;

    /* initialization */
    inlResults[0] = 0.0;
    inlResults[1] = 1.0;
    inlResults[2] = 0.0;
    inlResults[3] = 1.0;

    /* Processing */
    for ( i = 0; i < sampleSize; i++ )
    {
        if ( inl[i] > inlResults[0] )
        {
            inlResults[0] = inl[i] ;
            inlResults[1] = (double)(i+1) ;
        }

        if ( inl[i] < inlResults[2] )
        {
            inlResults[2] = inl[i] ;
            inlResults[3] = (double)(i+1);
        }
    }

} // FindWorstINLError

//#############################################################################
//##########  BestFitAnalysisCore    ##########################################
//#############################################################################
void BestFitAnalysisCore( 
    const int* Samples, 
    int nADCCodes,
    double Vmin, 
    double Vmax,
    double* Inl, 
    double* Dnl, 
    double* results,
    unsigned samplesCount,
    int &index,
    int &error_code
)
{
    // local variables
    int        tmp_tally_index = 0;
    double*    tally = NULL;
    double*    Hc = NULL; 
    double*    Tc = NULL; 
    double*    Tci = NULL;
    double     S = 0.0;
    double     a = 0.0;
    double     best_fit_parameters[2];
    double     m = 0.0;
    double     b = 0.0;
    double     cC = 0.0;
    double     cA = 0.0;

    error_code = ADC_NO_ERROR;

    tally = new double[nADCCodes];
    Hc = new double[nADCCodes];
    Tc = new double[nADCCodes];
    Tci = new double[nADCCodes];

    /* body */
    for (int i = 0; i < nADCCodes; i++ )
        tally[i] = 0.0;

    for (unsigned i = 0; i < samplesCount; i++ )
    {
        /* Check for negative values here */

        if (Samples[i] < 0)
        {
            delete [] tally;
            delete [] Hc;
            delete [] Tc;
            delete [] Tci;
            index = i;
            error_code = ADC_NEGATIVE_ERROR;
            return;
        }
            
        tmp_tally_index = Samples[i] + 1;
        if (tmp_tally_index > nADCCodes)
        {
            delete [] tally;
            delete [] Hc;
            delete [] Tc;
            delete [] Tci;
            index = i;
            error_code = ADC_HISTOGRAM_ERROR;
            return;
        }
        tally[tmp_tally_index - 1] = 1.0 + tally[tmp_tally_index - 1];
    }

    /* The following code is shamelessly copied directly from calcfct.cxx.  
     * The only changes were to the names of some of the variables.
     */
    Hc[0] = tally[0];
    Tc[1] = 0.5;
    for (int i = 1; i < nADCCodes; i++)
    {
        Hc[i] = Hc[i-1] + tally[i];
    }

    Tc[nADCCodes-1] = (double)(nADCCodes - 2) + 0.5;
    
    S = Hc[nADCCodes-1];
    a = (S - tally[nADCCodes-1] - tally[0] );
    cC = Tc[1] - (Tc[nADCCodes-1] - Tc[1]) * Hc[0] / a;
    cA = (Tc[nADCCodes-1] - Tc[1]) / a;
    for (int i = 2; i < nADCCodes-1; i++)
    {
        Tc[i] = cC + cA * Hc[i-1];
    }

    int nCodes = nADCCodes;
    BestFitSlopeOffset( best_fit_parameters, &Tc[1], nCodes-1 );

    m = best_fit_parameters[0]; /* volts / count */
    b = best_fit_parameters[1]; /* volts */

    for (int i = 1; i < nADCCodes; i++ )
        Tci[i] = m * (double)(i) + b;

    /* inl[2:n] = (Tc[2:nADCCodes] - Tci[2:nADCCodes]) */
    for (int i = 1; i < nADCCodes; i++ )
        Inl[i] = (Tc[i] - Tci[i]);

    /* dnl[2:n-1] = ((Tc[3:nADCCodes] - Tc[2:nADCCodes-1]) - m) * m */
    Dnl[0] = Dnl[nADCCodes-1] = 0.0;
    for (int i = 1; i < nADCCodes-1; i++ )
    {
        Dnl[i] = (Tc[i+1] - Tc[i] - m) * m;
    }

    FindWorstINLError( results, Dnl, nADCCodes );
    FindWorstINLError( &results[4], &Inl[1], nADCCodes-1 );

    results[5] += 1.0;
    results[7] += 1.0;
    
    results[9]  = Vmin + (Vmax - Vmin) / S * Hc[0];
    results[10] = Vmin + (Vmax - Vmin) / S * Hc[ nADCCodes-2 ];

    results[8]  = (results[10] - results[9]) / (double)( nADCCodes - 2 ) * m;

    results[11] = b * results[8];

    /* Post processing */
    delete [] tally;
    delete [] Hc;
    delete [] Tc;
    delete [] Tci;

}  // BestFitAnalysis Core

//#############################################################################
//##########  EndPointAnalysisCore    #########################################
//#############################################################################
void EndPointAnalysisCore
( 
    const int* Samples, 
    int nADCCodes,
    double Vmin, 
    double Vmax,
    double* Inl, 
    double* Dnl, 
    double pResults[END_POINT_ANALYSIS_RESULTS_ARRAY_SIZE],
    unsigned samplesCount,
    int &index,
    int &error_code
)
{

    /* local variables */
    int     tmp_tally_index = 0;
    double* tally = NULL;
    double* Hc = NULL;
    double* Tc = NULL;
    double* Tci = NULL;
    double  S = 0.0;
    double  a = 0.0;
    double  cC = 0.0;
    double  cA = 0.0;
    error_code = ADC_NO_ERROR;

    // Allocate memory for local calculation variables. 
    tally = new double[nADCCodes];
    Hc = new double[nADCCodes];
    Tc = new double[nADCCodes];
    Tci = new double[nADCCodes];

    for (int i = 0; i < nADCCodes; i++ )
        tally[i] = 0.0 ;

    for (unsigned i = 0; i < samplesCount; i++ )
    {
        // Check for negative values here
        if (Samples[i] < 0)
        {
            delete [] tally;
            delete [] Hc;
            delete [] Tc;
            delete [] Tci;
            index = i;
            error_code = ADC_NEGATIVE_ERROR;
            return;
        }

        tmp_tally_index = Samples[i] + 1;
        if (tmp_tally_index > nADCCodes)
        {

            delete [] tally;
            delete [] Hc;
            delete [] Tc;
            delete [] Tci;
            index = i;
            error_code = ADC_HISTOGRAM_ERROR;
            return;
        }

        tally[tmp_tally_index-1] = 1.0 + tally[tmp_tally_index-1];
    }

    Hc[0] = tally[0];
    Tc[0] = -0.5;
    Tc[1] = 0.5;
    for (int i = 1; i < nADCCodes; i++)
        Hc[i] = Hc[i-1] + tally[i];

    Tc[nADCCodes-1] = (double)(nADCCodes - 2) + 0.5;

    S = Hc[nADCCodes-1];
    a = (S - tally[nADCCodes-1] - tally[0] );
    cC = Tc[1] - (Tc[nADCCodes-1] - Tc[1]) * Hc[0] / a;
    cA = (Tc[nADCCodes-1] - Tc[1]) / a;

    for (int i = 2; i < nADCCodes-1; i++)
        Tc[i] = cC + cA * Hc[i-1];

    for (int i = 0; i < nADCCodes; i++ )
        Tci[i] = Tc[1] + (double)(i-1); /* can be computed in advance */

    /* inl = (Tc[1:n] - Tci[1:n]) */
    for (int i = 0; i < nADCCodes; i++ )
        Inl[i] = Tc[i] - Tci[i];

    //Find_ADC_worst_inl_error_d( &pResults[4], inl, nADCCodes );
    FindWorstINLError( &pResults[4], Inl, nADCCodes );

    /* dnl[1:n-1] = (Tc[2:n] - Tc[1:n-1]) - 1.0 */
    Dnl[nADCCodes-1] = 0.0;
    for (int i = 1; i < nADCCodes; i++ )
        Dnl[i-1] = (Tc[i] - Tc[i-1]) - 1.0;

    //Find_ADC_worst_inl_error_d( pResults, dnl, nADCCodes );
    FindWorstINLError( pResults, Dnl, nADCCodes );

    pResults[9]  = Vmin + (Vmax - Vmin) / S * Hc[0];
    pResults[10] = Vmin + (Vmax - Vmin) / S * Hc[ nADCCodes-2 ];
    pResults[8]  = (pResults[10] - pResults[9]) / (double)( nADCCodes - 2 ) ;

    /* Post processing */
    delete [] tally;
    delete [] Hc;
    delete [] Tc;
    delete [] Tci;

} // EndPointAnalysis core

} // UTL namespace
