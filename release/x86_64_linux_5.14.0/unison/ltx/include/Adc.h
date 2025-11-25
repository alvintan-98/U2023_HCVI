// Container class for the adc bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{

struct ConverterResultsS;
struct ConverterResultsM;


    class UTL_ADC
    {
            
    public:



	// *********************************************************************
	// *********************************************************************
	// BestFitAnalysis Signatures
	// *********************************************************************
	// *********************************************************************

	static FloatS1D BestFitAnalysis( const IntS1D& Samples, IntS nADCCodes,
		FloatS Vmin, FloatS Vmax, 
		FloatS1DRef INLResults, FloatS1DRef DNLResults );
	static void BestFitAnalysis( const IntS1D& Samples, IntS nADCCodes,
		FloatS Vmin, FloatS Vmax, 
                ConverterResultsS& ADCResults);

	static FloatM1D BestFitAnalysis( const IntM1D& Samples, IntM nADCCodes,
		FloatM Vmin, FloatM Vmax, 
		FloatM1DRef INLResults, FloatM1DRef DNLResults );

	static void BestFitAnalysis( const IntM1D& Samples, IntM nADCCodes,
		FloatM Vmin, FloatM Vmax, 
                ConverterResultsM& ADCResults );

	// *********************************************************************
	// *********************************************************************
	// EndPointAnalysis Signatures
	// *********************************************************************
	// *********************************************************************

        // All the other method signatures call this first one.

        static FloatS1D EndPointAnalysis( const IntS1D& Samples, 
                IntS nADCCodes,
                FloatS Vmin, FloatS Vmax,
                FloatS1DRef INLResults, FloatS1DRef DNLResults );

        static void EndPointAnalysis( const IntS1D& Samples, IntS nADCCodes,
                FloatS Vmin, FloatS Vmax,
                ConverterResultsS& ADCResults );

        static FloatM1D EndPointAnalysis( const IntM1D& Samples, 
                IntM nADCCodes,
                FloatM Vmin, FloatM Vmax,
                FloatM1DRef INLResults, FloatM1DRef DNLResults );

        static void EndPointAnalysis( const IntM1D& Samples, IntM nADCCodes,
                FloatM Vmin, FloatM Vmax,
                ConverterResultsM& ADCResults );

	// *********************************************************************
	// *********************************************************************
	// Tally Signatures
	// *********************************************************************
	// *********************************************************************


        static IntS1D      Tally( const IntS1D& Samples );
        static UnsignedS1D Tally( const UnsignedS1D& Samples );
        static FloatS1D    Tally( const FloatS1D& Samples );

        static IntM1D      Tally( const IntM1D& Samples );
        static UnsignedM1D Tally( const UnsignedM1D& Samples );
        static FloatM1D    Tally( const FloatM1D& Samples );

	// *********************************************************************
	// *********************************************************************
	// Weight Signatures
	// *********************************************************************
	// *********************************************************************


        static IntS1D      Weight( const IntS1D& Samples );
        static UnsignedS1D Weight( const UnsignedS1D& Samples );
        static FloatS1D    Weight( const FloatS1D& Samples );

        static IntM1D      Weight( const IntM1D& Samples );
        static UnsignedM1D Weight( const UnsignedM1D& Samples );
        static FloatM1D    Weight( const FloatM1D& Samples );

	// *********************************************************************
	// *********************************************************************
	// CumulativeHistogram Signatures
	// *********************************************************************
	// *********************************************************************



        static IntS1D      CumulativeHistogram( const IntS1D& Samples );
        static UnsignedS1D CumulativeHistogram( const UnsignedS1D& Samples );
        static FloatS1D    CumulativeHistogram( const FloatS1D& Samples );

        static IntM1D      CumulativeHistogram( const IntM1D& Samples );
        static UnsignedM1D CumulativeHistogram( const UnsignedM1D& Samples );
        static FloatM1D    CumulativeHistogram( const FloatM1D& Samples );

    }; // class UTL_ADC

    extern UTL_ADC ADC;     /* Instantiated class for "ADC.*" converter test math functions */
} // namespace UTL

