// Container class for the adc bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{

struct ConverterResultsS;
struct ConverterResultsM;

    /** @file
    @brief Defines @ref ADCAPIs "ADC.*" converter test math functions */
    /** @brief Class for @ref ADCAPIs "ADC.*" converter test math functions */
    class UTL_ADC
    {
            
    public:

    /** @addtogroup ConverterTest Converter Test
    @{
    @ingroup MATHAPIs
    */
        /** @defgroup ADCAPIs ADC
        @{
        @ingroup ConverterTest
        @par A/D Converter Routines

        The ADC built-in functions perform data processing for
        static Analog to Digital Converter testing. They are designed to calculate
        Gain, Offset, Differential Non-Linearity (DNL) and Integral Non-Linearity
        (INL). Each method has several different signatures that allow a user to
        choose the calling method and parameters. Both production and characterization
        versions are available.
        @note ADC and VP Classes@n
        Some of the routines listed here use @ref ADCAPIs "ADC.",
        some use @ref VPAPIs "VP.".

        */
	// *********************************************************************
	// *********************************************************************
	// BestFitAnalysis Signatures
	// *********************************************************************
	// *********************************************************************
        /**
        @par Synopsis
        
        - Results = ADC.BestFitAnalysis(Samples, nADCCodes, Vmin, Vmax, INLResults, DNLResults);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D Samples }
             @cell{ I }
             @cell{ An array containing ADC codes. }
          @endrow
          @startrow
             @cell{ IntS\, IntM nADCCodes }
             @cell{ I }
             @cell{ The number of ADC codes (e.g. 1024 for 10-bit). }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmin }
             @cell{ I }
             @cell{ The voltage corresponding to the minimum code. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmax }
             @cell{ I }
             @cell{ The voltage corresponding to the maximum code. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D INLResults }
             @cell{ O }
             @cell{ An array to hold the Inl data. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D DNLResults }
             @cell{ O }
             @cell{ An array to hold the Dnl data. }
          @endrow
          @startrow
             @cell{ Return  }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array to hold the results of the analysis. }
          @endrow
        @endtable

        - ADC.BestFitAnalysis(Samples, nADCCodes, Vmin, Vmax, ADCResults);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D Samples }
             @cell{ I }
             @cell{ An array containing ADC codes. }
          @endrow
          @startrow
             @cell{ IntS\, IntM nADCCodes }
             @cell{ I }
             @cell{ The number of ADC codes (e.g. 1024 for 10-bit). }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmin }
             @cell{ I }
             @cell{ The voltage corresponding to the minimum code. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmax }
             @cell{ I }
             @cell{ The voltage corresponding to the maximum code. }
          @endrow
          @startrow
             @cell{ ConverterResultsS\, ConverterResultsM ADCResults }
             @cell{ O }
             @cell{ A structure to hold the results of the analysis. }
          @endrow
        @endtable
         
        @par Description

        The ADC data is contained in the integer array <i>Samples</i>.

        The data is assumed to be generated from a ramp input to the ADC, and is the
        output data from the ADC. The values of the data in <i>Samples</i> must be in
        the range of 0 to <i>nADCCodes</i>-1. The number <i>nADCCodes</i> refers to
        the number of possible converter outputs. A 10 bit ADC would set <i>nADCCodes</i>
        to 1024. <i>Vmax</i> is the positive peak of the ramp in volts, and <i>Vmin</i>
        is the negative peak of the ramp in volts. The results are computed based on a
        best fit line calibration of the converter. All arguments must be single site
        variables or all arguments must be multi site variables.

        In the characterization versions of the function the arrays <i>INLResults</i>
        and <i>DNLResults</i> are filled in and returned. The size of the two arrays is
        the same as the size of <i>Samples</i>, assumed to be <i>nADCCodes</i>. Since
        there are only <i>nADCCodes</i>-2 valid DNL points, <i>DNLResults</i>[<i>nADCCodes</i>]
        and <i>DNLResults</i>[0] are arbitrarily defined as 0.0 LSBs. <i>DNLResults</i>[2]
        corresponds to the difference between the code transition voltage between
        output codes 1 and 2 and the code transition voltage between output codes 0 and
        1.

        INLResults[1] is arbitrarily defined as the amount that the INL
        curve has been offset to adjust the values of the positive peak error to be
        equal but opposite in sign to that of the minimum negative error.
         
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ A single-site or multi-site integer array containing the ADC data. }
          @endrow
          @startrow
             @cell{ nADCCodes }
             @cell{ The number of possible ADC codes. }
          @endrow
          @startrow
             @cell{ Vmin }
             @cell{ A single-site or multi-site floating-point value representing the voltage for the minimum ADC code. }
          @endrow
          @startrow
             @cell{ Vmax }
             @cell{ A single-site or multi-site floating-point value representing the voltage for the maximum ADC code. }
          @endrow
          @startrow
             @cell{ INLResults }
             @startcell
                  - An array of size nADCCodes, containing the Integral Non-Linearity results.
                  - There are nADCCodes-1 valid points, element 0 will be set to 0.0.
                  - INLResults[1] and INLResults[nADCCodes-1] are always 0.0. 
             @endcell
          @endrow
          @startrow
             @cell{ Dnl }
             @startcell 
                - An array of size nADCCodes, containing the Differential Non-Linearity results.
                - There are nADCCodes-2 valid DNL points.
                - DNLResults[0] and DNLResults[nADCCodes-1] are defined as 0.0.
             @endcell
          @endrow
          @startrow
             @cell{ ADCResults }
             @startcell 
                A #ConverterResultsS or #ConverterResultsM structure consisting of the following elements:
                - MaxWorstDNLError - The worst case maximum DNL error in LSBs.
                - MaxWorstDNLErrorIndex - The index of the above result.
                - MinWorstDNLError - The worst case minimum DNL error in LSBs.
                - MinWorstDNLErrorIndex - The index of the above result.
                - MaxWorstINLError - The worst case maximum INL error in LSBs.
                - MaxWorstINLErrorIndex - The index of the above result.
                - MinWorstINLError - The worst case minimum INL error in LSBs.
                - MinWorstINLErrorIndex - The index of the above result.
                - SlopeVoltsPerLSB - The Slope (Volts / LSB) calculated from the end points of the data.
                - FirstCodeVoltage - The voltage at the upper edge of the first code (V0).
                - LastCodeVoltage - The voltage at the lower edge of the last code (VN).
                - Offset - The Best Fit Line Offset in Volts.
                - INLResults - An array containing the Integral Non-Linearity (INL) results.
                - DNLResults - An array containing the Differential Non-Linearity (DNL) results.
             @endcell
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                A FloatM1D array consisting of the following 11 values:
                - Results[0] = Worst Case Maximum DNL Error in LSB's.
                - Results[1] = The Index of Results[0].
                - Results[2] = Worst Case Minimum DNL Error in LSB's.
                - Results[3] = The Index of Results[2].
                - Results[4] = Worst Case Maximum INL Error in LSB's.
                - Results[5] = The Index of Results[4].
                - Results[6] = Worst Case Minimum INL Error in LSB's.
                - Results[7] = The Index of Results[6].
                - Results[8] = Slope (Volts / LSB) Based on end points.
                - Results[9] = V0 (Volts at upper edge of the first code.)
                - Results[10] = Vn (Volts at lower edge of the last code.) 
             @endcell
          @endrow
        @endtable
         
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - The Samples array contains a code that is outside of the range 0..nADCCodes.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - Allocation of memory failed.
        @par Examples

        @code
IntS1D Samples(1024);
FloatS1D INLResults, DNLResults;
FloatM1D SummaryResults = ADC.BestFitAnalysis(Samples, 1024, -5V, 5V, INLResults, DNLResults);
ConverterResultsS ADCResults;
ADC.BestFitAnalysis(Samples, 1024, -5V, 5V, ADCResults );
        @endcode
        @par See also
        - EndPointAnalysis() - Performs an end point analysis of the ADC data.
        */
	static FloatS1D BestFitAnalysis( const IntS1D& Samples, IntS nADCCodes,
		FloatS Vmin, FloatS Vmax, 
		FloatS1DRef INLResults, FloatS1DRef DNLResults );
        /** See @ref BestFitAnalysis */
	static void BestFitAnalysis( const IntS1D& Samples, IntS nADCCodes,
		FloatS Vmin, FloatS Vmax, 
                ConverterResultsS& ADCResults);

        /** See @ref BestFitAnalysis */
	static FloatM1D BestFitAnalysis( const IntM1D& Samples, IntM nADCCodes,
		FloatM Vmin, FloatM Vmax, 
		FloatM1DRef INLResults, FloatM1DRef DNLResults );

        /** See @ref BestFitAnalysis */
	static void BestFitAnalysis( const IntM1D& Samples, IntM nADCCodes,
		FloatM Vmin, FloatM Vmax, 
                ConverterResultsM& ADCResults );

	// *********************************************************************
	// *********************************************************************
	// EndPointAnalysis Signatures
	// *********************************************************************
	// *********************************************************************

        // All the other method signatures call this first one.
        /**
        @par Synopsis
        
        - Results = ADC.EndPointAnalysis(Samples, nADCCodes, Vmin, Vmax, INLResults, DNLResults);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D Samples }
             @cell{ I }
             @cell{ An array containing ADC codes. }
          @endrow
          @startrow
             @cell{ IntS\, IntM nADCCodes }
             @cell{ I }
             @cell{ The number of ADC codes (e.g. 1024 for 10-bit). }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmin }
             @cell{ I }
             @cell{ The voltage corresponding to the minimum code. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmax }
             @cell{ I }
             @cell{ The voltage corresponding to the maximum code. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D INLResults }
             @cell{ O }
             @cell{ An array to hold the INL data. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D DNLResults }
             @cell{ O }
             @cell{ An array to hold the DNL data. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array to hold the results of the analysis. }
          @endrow
        @endtable

        - ADC.EndPointAnalysis(Samples, nADCCodes, Vmin, Vmax, ADCResult);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D Samples }
             @cell{ I }
             @cell{ An array containing ADC codes. }
          @endrow
          @startrow
             @cell{ IntS\, IntM nADCCodes }
             @cell{ I }
             @cell{ The number of ADC codes (e.g. 1024 for 10-bit). }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmin }
             @cell{ I }
             @cell{ The voltage corresponding to the minimum code. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Vmax }
             @cell{ I }
             @cell{ The voltage corresponding to the maximum code. }
          @endrow
          @startrow
             @cell{ ConverterResultsS\, ConverterResultsM ADCResult }
             @cell{ I }
             @cell{ A structure to hold the results of the analysis. }
          @endrow
        @endtable
         
        @par Description

        The ADC results are assumed to be contained in the integer array
        <i>Samples</i>. The data is assumed to be generated from a ramp input. The
        values of the data in <i>Samples</i> must be in the range of 0 to <i>nADCCodes</i>-1,
        where <i>nADCCodes</i> refers to the number of possible converter outputs. For
        instance, a 10-bit ADC would set <i>nADCCodes </i>to 1024. <i>Vmax</i> is the
        positive peak of the ramp in volts, and <i>Vmin</i> is the negative peak of the
        ramp in volts. All arguments must be either single-site or multi-site.

        The arrays <i>INLResults</i> and <i>DNLResults</i> are generated
        and returned. The sizes of the arrays are the same as those of the ADC codes
        (assumed to be <i>nADCCodes</i>). Since there are <i>nADCCodes</i>-2 valid DNL
        points, <i>DNLResults</i>[<i>nADCCodes</i>] and <i>DNLResults</i>[1] are
        arbitrarily defined as 0.0 LSBs. <i>DNLResults</i>[2] corresponds to the
        difference between the code transition voltage between output codes 1 and 2 and
        the code transition voltage between output codes 0 and 1. 

        There are <i>nADCCodes</i>-1 valid INL points. Arbitrarily, <i>INLResults</i>[1]
        is defined as 0.0 LSBs. Because of the end point calibration, <i>INLResults</i>[2]
        and <i>INLResults</i>[<i>nADCCodes</i>] (corresponding to the lower edges of the
        1 and <i>nADCCodes</i>-1 ADC output codes) are always 0.0 LSBs.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ A single-site or multi-site integer array containing ADC data. }
          @endrow
          @startrow
             @cell{ nADCCodes }
             @cell{ The number of possible ADC codes. }
          @endrow
          @startrow
             @cell{ Vmin }
             @cell{ A single-site or multi-site floating-point value representing the voltage for the minimum ADC code. }
          @endrow
          @startrow
             @cell{ Vmax }
             @cell{ A single-site or multi-site floating-point value representing the voltage for the maximum ADC code. }
          @endrow
          @startrow
             @cell{ INLResults }
             @startcell 
                An array of size nADCCodes, containing the Integral Non-Linearity results.
                - There are nADCCodes-1 valid points, element 0 will be set to 0.0.
                - INLResults[1] and INLResults[nADCCodes-1] are always 0.0. 
             @endcell
          @endrow
          @startrow
             @cell{ DNLResults }
             @startcell
                An array of size nADCCodes, containing the Differential Non-Linearity results.
                - There are nADCCodes-2 valid DNLResults points.
                - DNLResults[0] and DNLResults[nADCCodes-1] are defined as 0.0. 
             @endcell
          @endrow
          @startrow
             @cell{ ADCResults }
             @startcell 
                A #ConverterResultsS or #ConverterResultsM structure consisting of the following elements:
                - MaxWorstDNLError - The worst case maximum DNL error in LSBs.
                - MaxWorstDNLErrorIndex - The index of the above result.
                - MinWorstDNLError - The worst case minimum DNL error in LSBs.
                - MinWorstDNLErrorIndex - The index of the above result.
                - MaxWorstINLError - The worst case maximum INL error in LSBs.
                - MaxWorstINLErrorIndex - The index of the above result.
                - MinWorstINLError - The worst case minimum INL error in LSBs.
                - MinWorstINLErrorIndex - The index of the above result.
                - SlopeVoltsPerLSB - The Slope (Volts / LSB) calculated from the end points of the data.
                - FirstCodeVoltage - The voltage at the upper edge of the first code (V0).
                - LastCodeVoltage - The voltage at the lower edge of the last code (VN).
                - Offset - The Best Fit Line Offset in Volts.
                - INLResults - An array containing the Integral Non-Linearity results.
                - DNLResults - An array containing the Differential Non-Linearity results. 
             @endcell
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                A FloatM1D array consisting of the following 11 values:
                - Results[0] = Worst Case Maximum DNL Error in LSB's.
                - Results[1] = The Index of Results[0].
                - Results[2] = Worst Case Minimum DNL Error in LSB's.
                - Results[3] = The Index of Results[2].
                - Results[4] = Worst Case Maximum INL Error in LSB's.
                - Results[5] = The Index of Results[4].
                - Results[6] = Worst Case Minimum INL Error in LSB's.
                - Results[7] = The Index of Results[6].
                - Results[8] = Slope (Volts / LSB) Based on end points.
                - Results[9] = V0 (Volts at upper edge of the first code.)
                - Results[10] = Vn (Volts at lower edge of the last code.) 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - The Samples array contains a code that is outside of the range 0..nADCCodes.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - Allocation of memory failed.
        @par Examples

        @code
FloatM1D results = ADC.EndPointAnalysis(Samples, 1024, -5V, 5V, INLResults, DNLResults);
ADC.EndPointAnalysis(Samples, 1024, -5V, 5V, ADCResults );
        @endcode
        @par See also
        - BestFitAnalysis() - Performs a best fit analysis of the ADC data.
        */
        static FloatS1D EndPointAnalysis( const IntS1D& Samples, 
                IntS nADCCodes,
                FloatS Vmin, FloatS Vmax,
                FloatS1DRef INLResults, FloatS1DRef DNLResults );

        /** See @ref EndPointAnalysis */
        static void EndPointAnalysis( const IntS1D& Samples, IntS nADCCodes,
                FloatS Vmin, FloatS Vmax,
                ConverterResultsS& ADCResults );

        /** See @ref EndPointAnalysis */
        static FloatM1D EndPointAnalysis( const IntM1D& Samples, 
                IntM nADCCodes,
                FloatM Vmin, FloatM Vmax,
                FloatM1DRef INLResults, FloatM1DRef DNLResults );

        /** See @ref EndPointAnalysis */
        static void EndPointAnalysis( const IntM1D& Samples, IntM nADCCodes,
                FloatM Vmin, FloatM Vmax,
                ConverterResultsM& ADCResults );

	// *********************************************************************
	// *********************************************************************
	// Tally Signatures
	// *********************************************************************
	// *********************************************************************

        /**
        @par Synopsis
        
        - Result = ADC.Tally(Samples);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, Unsigned M1D\, FloatS1D\, FloatM1D Samples }
             @cell{ I }
             @cell{ Input array of collected data. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ The output array. }
          @endrow
        @endtable
         
        @par Description

        This procedure is used when testing A/D converters, to calculate
        the tally array of collected codes, typically in a ramp test. Tally counts the
        occurrences of each code value by incrementing the count of that array element.
        The input array can be any valid array type. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ A single-site or multi-site array containing collected data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A single-site or multi-site array containing tallied data. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Examples

        @code
FloatS1D LineArray = ADC.Tally(Samples);
        @endcode
        @par See also
        - Weight() - Performs a code position summation on the input data.
        */
        static IntS1D      Tally( const IntS1D& Samples );
        /** See @ref Tally() */
        static UnsignedS1D Tally( const UnsignedS1D& Samples );
        /** See @ref Tally() */
        static FloatS1D    Tally( const FloatS1D& Samples );

        /** See @ref Tally() */
        static IntM1D      Tally( const IntM1D& Samples );
        /** See @ref Tally() */
        static UnsignedM1D Tally( const UnsignedM1D& Samples );
        /** See @ref Tally() */
        static FloatM1D    Tally( const FloatM1D& Samples );

	// *********************************************************************
	// *********************************************************************
	// Weight Signatures
	// *********************************************************************
	// *********************************************************************

        /**
        @par Synopsis
        
        - Result = ADC.Weight (Samples);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D Samples }
             @cell{ I }
             @cell{ Input array of collected data. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ The output array. }
          @endrow
        @endtable
         
        @par Description

        This procedure is used when testing A/D converters, typically in
        a ramp test. Weight adds the code position to the summation of that code
        positions value for each input code. The input array can be any valid array
        type. 

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ A single-site or multi-site array containing collected data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A single-site or multi-site array containing weighed data. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Examples

        @code
FloatS1D LineArray = ADC.Weight(Samples);
        @endcode
        @par See also
        - Tally() - Performs a linear regression on the input data.
        */
        static IntS1D      Weight( const IntS1D& Samples );
        /** See @ref Weight() */
        static UnsignedS1D Weight( const UnsignedS1D& Samples );
        /** See @ref Weight() */
        static FloatS1D    Weight( const FloatS1D& Samples );

        /** See @ref Weight() */
        static IntM1D      Weight( const IntM1D& Samples );
        /** See @ref Weight() */
        static UnsignedM1D Weight( const UnsignedM1D& Samples );
        /** See @ref Weight() */
        static FloatM1D    Weight( const FloatM1D& Samples );

	// *********************************************************************
	// *********************************************************************
	// CumulativeHistogram Signatures
	// *********************************************************************
	// *********************************************************************

        /**
        @par Synopsis
        
        - Result = ADC.CumulativeHistogram(Samples);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D Samples }
             @cell{ I }
             @cell{ An array of sampled data. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ Output Array. }
          @endrow
        @endtable
         
        @par Description

        This function will return an output array with each element N
        set to the sum of the input array from element 1 to element N. This is used in
        A/D testing for doing histograms of DUT output.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ A single-site or multi-site integer array containing ADC data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The accumulated histogram of the input data. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Examples

        @code
FloatS1D HistData = ADC.CumulativeHistogram(Samples);
        @endcode
        */

        static IntS1D      CumulativeHistogram( const IntS1D& Samples );
        /** See @ref CumulativeHistogram() */
        static UnsignedS1D CumulativeHistogram( const UnsignedS1D& Samples );
        /** See @ref CumulativeHistogram() */
        static FloatS1D    CumulativeHistogram( const FloatS1D& Samples );

        /** See @ref CumulativeHistogram() */
        static IntM1D      CumulativeHistogram( const IntM1D& Samples );
        /** See @ref CumulativeHistogram() */
        static UnsignedM1D CumulativeHistogram( const UnsignedM1D& Samples );
        /** See @ref CumulativeHistogram() */
        static FloatM1D    CumulativeHistogram( const FloatM1D& Samples );
        /** @} ADC */
        /** @} ConverterTest */

    }; // class UTL_ADC

    extern UTL_ADC ADC;     /**< Instantiated class for @ref ADCAPIs "ADC.*" converter test math functions */
} // namespace UTL

