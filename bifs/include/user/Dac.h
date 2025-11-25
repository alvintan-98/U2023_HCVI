// Container class for the dac bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{

struct ConverterResultsS;
struct ConverterResultsM;

    /** @file
    @brief Defines @ref DACAPIs "DAC.*" converter test math functions */
    /** @brief Class for @ref DACAPIs "DAC.*" converter test math functions */
    class UTL_DAC
    {
    public:

    /** @defgroup DACAPIs DAC
    @{
    @ingroup ConverterTest
    @par D/A Converter Routines

    The DAC procedures are used to perform data processing for
    static DAC testing. They are designed to calculate Gain, Offset, Differential
    Non-Linearity (DNL) and Integral Non-Linearity (INL).

    The DAC data is assumed to be collected in a float array <i>Samples</i>[<i>N</i>]
    where <i>N</i> is the numbers of codes that the DAC accepts. The measurements
    are in volts. The DAC is assumed to have an ideal maximum output of <i>Vmax</i>,
    and an ideal minimum output of <i>Vmin</i>. The <i>Vmin</i> output is assumed
    to correspond to the code of 0. The maximum output is assumed to correspond to
    the code of <i>N</i>-1. 
    */

	// *********************************************************************
	// *********************************************************************
	// BestFitAnalysis Signatures
	// *********************************************************************
	// *********************************************************************

        /**
        @par Synopsis
        
        - Results = DAC.BestFitAnalysis(Samples, INLResults, DNLResults);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Samples }
             @cell{ I }
             @cell{ An array containing DAC samples. }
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
             @cell{ Return  }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Results }
             @cell{ O }
             @cell{ An array to hold the results of the analysis. }
          @endrow
        @endtable

        - DAC.BestFitAnalysis(Samples, DACResults);
          
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Samples }
             @cell{ I }
             @cell{ An array containing DAC samples. }
          @endrow
          @startrow
             @cell{ ConverterResultsS\, ConverterResultsM DACResults }
             @cell{ O }
             @cell{ A structure to hold the results of the analysis }
          @endrow
        @endtable
         
        @par Description
                  
        <i>Samples</i> is the actual sample data collected by the
        digitizer Measure. There should be one element in <i>Samples</i> for every
        possible DAC code. Larger data sets should be computationally reduced.

        In the first form of the procedure the arrays <i>INLResults</i>
        and <i>DNLResults</i> are generated in units of LSB and will contain the actual
        INL and DNL curves. The size of the arrays are the same as those of <i>Samples</i>
        (assumed to be <i>N</i>). <i>DNLResults</i>[<i>N</i>] is defined as 0.000V
        since there are <i>N</i>-1 points of DNL. <i>DNLResults</i>[1] corresponds to
        the difference between the output with a code of 1 applied and the output with
        a code of 0 applied. Because of the calibration algorithm <i>INLResults</i>[1]
        and <i>INLResults</i>[<i>N</i>] are always 0.000V.

        All arguments must be either single-site or multi-site. That
        is, mixing of single-site and multi-site variables is not supported.
         
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ A single-site or multi-site float array containing DAC data\, assumed to be of size N. }
          @endrow
          @startrow
             @cell{ INLResults }
             @startcell
                An array of size N containing the Integral Non-Linearity results.
                - There are N-1 valid points, element 0 will be set to 0.0.
                - INLResults [1] and INLResults [n-1] are always 0.0. 
             @endcell
          @endrow
          @startrow
             @cell{ DNLResults }
             @startcell
                An array of size N containing the Differential Non-Linearity results.
                - There are N-2 valid DNL points.
                - DNLResults[0] and DNLResults [N-1] are defined as 0.0. 
             @endcell
          @endrow
          @startrow
             @cell{ DACResults }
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
                A FloatM1D array consisting of the following 12 values:
                - Results[0] = Worst Case Maximum DNL Error in LSB's.
                - Results[1] = The Index of Results[0].
                - Results[2] = Worst Case Minimum DNL Error in LSB's.
                - Results[3] = The Index of Results[2].
                - Results[4] = Worst Case Maximum INL Error in LSB's.
                - Results[5] = The Index of Results[4].
                - Results[6] = Worst Case Minimum INL Error in LSB's.
                - Results[7] = The Index of Results[6].
                - Results[8] = Slope of Best Fit Line (Volts / LSB).
                - Results[9] = V0 (Volts at output with first code applied.)
                - Results[10] = Vn (Volts at output with last code applied.)
                - Results[11] = Best Fit Line Offset in Volts from V0. 
             @endcell
          @endrow
        @endtable
         
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR_INSUFFICIENT_FATAL_MEMORY - The process ran out of memory to store temporary data during the computations.
        @par Examples

        @code
IntM1D Samples(1024);
FloatM1D INLResults, DNLResults;
FloatM1D Results = DAC.BestFitAnalysis(Samples, INLResults, DNLResults );
ConverterResultsM DACResults;
DAC.BestFitAnalysis(Samples, DACResults );
        @endcode
        @par See also
        - EndPointAnalysis() - Performs an End Point Analysis of DAC data.
        */
	FloatS1D BestFitAnalysis( const FloatS1D& Samples, FloatS1DRef INLResults, FloatS1DRef DNLResults );
        /** See @ref BestFitAnalysis() */
	FloatM1D BestFitAnalysis( const FloatM1D& Samples, FloatM1DRef INLResults, FloatM1DRef DNLResults );
        /** See @ref BestFitAnalysis() */
	void BestFitAnalysis( const FloatS1D& Samples, ConverterResultsS& ADCResults);
        /** See @ref BestFitAnalysis() */
	void BestFitAnalysis( const FloatM1D& Samples, ConverterResultsM& ADCResults);

	// *********************************************************************
	// *********************************************************************
	// EndPointAnalysis Signatures
	// *********************************************************************
	// *********************************************************************

        /**
        @par Synopsis
        
        - Results = DAC.EndPointAnalysis(Samples, INLResults, DNLResults);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Samples }
             @cell{ I }
             @cell{ An array containing DAC samples. }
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

        - DAC.EndPointAnalysis(Samples, DACResults);
          
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Samples }
             @cell{ I }
             @cell{ An array containing DAC samples. }
          @endrow
          @startrow
             @cell{ ConverterResultsS\, ConverterResultsM DACResults }
             @cell{ O }
             @cell{ A structure to hold the results of the analysis. }
          @endrow
        @endtable
         
        @par Description
                  
        This routine performs an end-point analysis of DAC data. The
        DAC data is assumed to be collected in an array of floats Samples[N] where N is
        the number of codes that the DAC accepts. The measurements are in volts. The
        DAC is assumed to have an ideal maximum output of Vmax, and an ideal minimum
        output of Vmin. The Vmin code is assumed to correspond to the code of 0, and the
        maximum output is assumed to correspond to the code of N-1. All arguments must
        be either single-site or multi-site.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ A single-site or multi-site integer array containing DAC data. }
          @endrow
          @startrow
             @cell{ INLResults }
             @startcell
                An array containing the Integral Non-Linearity results.
                - There are N-1 valid INL points; element 0 will be set to 0.0.
                - INLResults[[1] and INLResults[ [N-1] are always 0.0. 
             @endcell
          @endrow
          @startrow
             @cell{ DNLResults }
             @startcell
                An array containing the Differential Non-Linearity results.
                - There are N-2 valid DNL points.
                - DNLResults[0] and DNLResults[N-1] are defined as 0.0. 
             @endcell
          @endrow
          @startrow
             @cell{ DACResults }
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
                - Results[8] = Slope (Volts / LSB).
                - Results[9] = V0 (Volts at output with first code applied.) 
                - Results[10] = Vn (Volts at output with last code applied.) 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - ERR_INSUFFICIENT_FATAL_MEMORY - The process ran out of memory to
        store temporary data during the computations.
        @par Examples

        @code
IntM1D Samples(1024);
FloatM1D INLResults, DNLResults;
DAC.EndPointAnalysis(Samples, INLResults, DNLResults, DACResults);
ConverterResultsM epResults;
DAC.EndPointAnalysis( Samples, epResults );
        @endcode
        @par See also
        - BestFitAnalysis() - Performs a best fit line analysis of DAC data.
        */
        FloatS1D EndPointAnalysis( const FloatS1D& Samples, FloatS1DRef INLResults, FloatS1DRef DNLResults );
        /** See @ref EndPointAnalysis() */
        void EndPointAnalysis( const FloatS1D& Samples, ConverterResultsS& ADCResults );
        /** See @ref EndPointAnalysis() */
        FloatM1D EndPointAnalysis( const FloatM1D& Samples, FloatM1DRef INLResults, FloatM1DRef DNLResults );
        /** See @ref EndPointAnalysis() */
        void EndPointAnalysis( const FloatM1D& Samples, ConverterResultsM& ADCResults );
        /** @} DAC */
        
    }; // class UTL_DAC

    extern UTL_DAC DAC;     /**< Instantiated class for @ref DACAPIs "DAC.*" converter test math functions */

} // namespace UTL

