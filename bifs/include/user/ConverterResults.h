// Container class for the adc bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL {

    // *******************************************************************
    // *******************************************************************
    //  ConverterResults is the structure that Unison users will use to
    //  get the data from EndPointAnalysis and BestFitAnalysis if they
    //  don't want to use the old Cadence array format.  The array format
    //  is still around so that the Cadence to Unison translater will be
    //  easier to write.
    // *******************************************************************
    // *******************************************************************
    /** @file
    @brief Defines the @ref ConvResult "Converter Result Structs"
    used in @ref ADCAPIs "ADC.*" and @ref DACAPIs "DAC.*" converter test math functions */
    /** @defgroup ConvResult Converter Result Structs
    @{
    @ingroup ConverterTest
    @par Overview

    These structs are used to contain the results from linear best fit or
    end-point analysis DAC and ADC math routines. The structs are the same except
    except one is for multisite, the other is site-less (single-valued).
    */
    /// Site-less (single-valued) struct of converter math calculation results
    struct ConverterResultsS {

        ConverterResultsS();
        virtual ~ConverterResultsS();

        // Copy Constructor
        ConverterResultsS( const ConverterResultsS& );

        // Assignment operator.
        ConverterResultsS &operator =(const ConverterResultsS &);


	FloatS MaxWorstDNLError;            ///< The worst case maximum DNL error in LSBs.
	UnsignedS MaxWorstDNLErrorIndex;    ///< The index of the above result.

	FloatS MinWorstDNLError;            ///< The worst case minimum DNL error in LSBs
	UnsignedS MinWorstDNLErrorIndex;    ///< The index of the above result.

	FloatS MaxWorstINLError;            ///< The worst case maximum INL error in LSBs.
	UnsignedS MaxWorstINLErrorIndex;    ///< The index of the above result.

	FloatS MinWorstINLError;            ///< The worst case minimum INL error in LSBs.
	UnsignedS MinWorstINLErrorIndex;    ///< The index of the above result.

	FloatS SlopeVoltsPerLSB;            ///< The Slope (Volts / LSB) calculated from the end points of the data.
	FloatS FirstCodeVoltage;            ///< The voltage at the upper edge of the first code (V0).
	FloatS LastCodeVoltage;             ///< The voltage at the lower edge of the last code (VN).
	FloatS Offset;                      ///< Best Fit Line Offset in Volts.
        FloatS1D INLResults;            ///< An array containing the Integral Non-Linearity results.
        FloatS1D DNLResults;            ///< An array containing the Differential Non-Linearity results.
    }; // ConverterResultsS

    /// Multisite struct of converter math calculation results
    struct ConverterResultsM {

        ConverterResultsM();
        virtual ~ConverterResultsM();

        // Copy Constructor
        ConverterResultsM( const ConverterResultsM& );

        // Assignment operator.
        ConverterResultsM &operator =(const ConverterResultsM &);


	FloatM MaxWorstDNLError;            ///< The worst case maximum DNL error in LSBs.
	UnsignedM MaxWorstDNLErrorIndex;    ///< The index of the above result.

	FloatM MinWorstDNLError;            ///< The worst case minimum DNL error in LSBs.
	UnsignedM MinWorstDNLErrorIndex;    ///< The index of the above result.

	FloatM MaxWorstINLError;            ///< The worst case maximum INL error in LSBs.
	UnsignedM MaxWorstINLErrorIndex;    ///< The index of the above result.

	FloatM MinWorstINLError;            ///< The worst case minimum INL error in LSBs.
	UnsignedM MinWorstINLErrorIndex;    ///< The index of the above result.

	FloatM SlopeVoltsPerLSB;            ///< The Slope (Volts / LSB) calculated from the end points of the data.
	FloatM FirstCodeVoltage;            ///< The voltage at the upper edge of the first code (V0).
	FloatM LastCodeVoltage;             ///< The voltage at the lower edge of the last code (VN).
	FloatM Offset;                      ///< Best Fit Line Offset in Volts.
        FloatM1D INLResults;            ///< An array containing the Integral Non-Linearity results.
        FloatM1D DNLResults;            ///< An array containing the Differential Non-Linearity results.
    }; // ConverterResultsM
    /** @} ConvResult */

} // Namespace UTL

