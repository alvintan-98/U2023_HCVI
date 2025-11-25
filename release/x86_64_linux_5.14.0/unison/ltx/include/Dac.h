// Container class for the dac bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{

struct ConverterResultsS;
struct ConverterResultsM;


    class UTL_DAC
    {
    public:



	// *********************************************************************
	// *********************************************************************
	// BestFitAnalysis Signatures
	// *********************************************************************
	// *********************************************************************


	FloatS1D BestFitAnalysis( const FloatS1D& Samples, FloatS1DRef INLResults, FloatS1DRef DNLResults );
	FloatM1D BestFitAnalysis( const FloatM1D& Samples, FloatM1DRef INLResults, FloatM1DRef DNLResults );
	void BestFitAnalysis( const FloatS1D& Samples, ConverterResultsS& ADCResults);
	void BestFitAnalysis( const FloatM1D& Samples, ConverterResultsM& ADCResults);

	// *********************************************************************
	// *********************************************************************
	// EndPointAnalysis Signatures
	// *********************************************************************
	// *********************************************************************


        FloatS1D EndPointAnalysis( const FloatS1D& Samples, FloatS1DRef INLResults, FloatS1DRef DNLResults );
        void EndPointAnalysis( const FloatS1D& Samples, ConverterResultsS& ADCResults );
        FloatM1D EndPointAnalysis( const FloatM1D& Samples, FloatM1DRef INLResults, FloatM1DRef DNLResults );
        void EndPointAnalysis( const FloatM1D& Samples, ConverterResultsM& ADCResults );
        
    }; // class UTL_DAC

    extern UTL_DAC DAC;     /* Instantiated class for "DAC.*" converter test math functions */

} // namespace UTL

