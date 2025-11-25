// Container class for the math bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{
    /** @file 
    @brief Defines @ref MATHAPIs "MATH.*" built-in functions */
    /** @defgroup MATHAPIs Math
    @ingroup BIFS
    @par Math Routines
            
    Unison provides a rich library of mathematic routines. See
    @ref MATHAPIs "MATH", @ref ADCAPIs "ADC", @ref CODECAPIs "CODEC", 
    @ref CONVAPIs "CONV", @ref DACAPIs "DAC",
    @ref EVMAPIs "EVM", or @ref VPAPIs "VP".
    
    @anchor PerfTune
    @par Performance Tuning

    Within the Unison runtime operating system, the speed performance of
    math array and other built-in functions is automatically tested to
    see if they run faster using multi-threading, or using a single CPU
    thread execution. 
    
    During tuning, each built-in function used is time measured when it
    is run. Function executions alternate using single-threaded and
    multi-threaded execution. Each function used is run and measured
    with and without multi-threading for a total of six executions of
    the function; after that the faster choice is used for all
    executions. Since the number of active sites and the data array size
    can affect the choice, the system measures six times and produces a
    choice for each count of active sites and each data size combination
    encountered.

    Performance Tuning is used with most of the @ref MATHAPIs "MATH", 
    @ref ADCAPIs "ADC", @ref CODECAPIs "CODEC", 
    @ref CONVAPIs "CONV", @ref DACAPIs "DAC",
    @ref EVMAPIs "EVM", and @ref VPAPIs "VP" APIs.

    The Performance Tuning is normally enabled. It can be temporarily
    disabled in the TestTool Services menu. If disabled, single-thread
    execution is used for all built-in functions. If Performance Tuning
    is turned back on, the tuning process restarts from the beginning.
    
    */
        /** @defgroup ARITH Arithmetic
        @{
        @ingroup MATHAPIs
        @par Arithmetic Routines
        
        In addition to the structured variable @ref Type_Operators, 
        @ref Type_Math, @ref Type_Bitwise, @ref Type_Cond, @ref Type_Assign, and
        @ref Type_Casts, there are many arithmetic routines available in
        Unison.
        @note MATH and VP Classes@n
        Some of the routines listed here use @ref MATHAPIs "MATH.",
        some use @ref VPAPIs "VP.".
        */
        /** @} ARITH */
        /** @defgroup BITS Bit Manipulation
        @{
        @ingroup MATHAPIs
        @par Bit Manipulation Routines
                
        In addition to the structured variable @ref Type_Bitwise,
        there are many bit manipulation routines available in
        Unison.
        @note CONV and VP Classes@n
        Some of the routines listed here use @ref CONVAPIs "CONV.",
        some use @ref VPAPIs "VP.".
        
        */
        /** @} BITS */
        /** @defgroup BOUND Bounding and Clipping
        @{
        @ingroup MATHAPIs
        @par Bounding and Clipping Routines
        @note MATH and VP Classes@n
        Some of the routines listed here use @ref MATHAPIs "MATH.",
        some use @ref VPAPIs "VP.".
        */
        /** @} BOUND */
        /** @defgroup CODECAPIs CODEC Math
        @{
        @ingroup MATHAPIs
        */
        /** @} CODECAPIs */
        /** @defgroup COMPLEX Complex Math
        @{
        @ingroup MATHAPIs
        @par Complex Math
                
        These routines are all used for data arrays containing complex
        (real, imaginary) data pairs.
        @note MATH and VP Classes@n
        Some of the routines listed here use @ref MATHAPIs "MATH.",
        some use @ref VPAPIs "VP.".
        */
        /** @} COMPLEX */
        /** @defgroup ConverterTest Converter Test
        @{
        @ingroup MATHAPIs
        @par Converter Test
        
        These routines are math routines used for testing ADC and DAC devices.
        */
        /** @} ConverterTest */
        /** @defgroup FILTER Filter and Window
        @{
        @ingroup MATHAPIs
        @par Filter and Window Routines
        
        These routines perform mathematical filtering, correlation, and
        convolution.
        @note MATH and VP Classes@n
        Some of the routines listed here use @ref MATHAPIs "MATH.",
        some use @ref VPAPIs "VP.".
        */
        /** @} FILTER */
        /** @defgroup FREQ Fourier and Frequency Analysis
        @{
        @ingroup MATHAPIs
        @par Fourier and Frequency Analysis Routines
        
        These routines perform spectral analysis using Fourier conversions.
        @note MATH and VP Classes@n
        Some of the routines listed here use @ref MATHAPIs "MATH.",
        some use @ref VPAPIs "VP.".
        */
        /** @} FREQ */
        /** @defgroup GENERATE Array Generation
        @{
        @ingroup MATHAPIs
        @par Array Generation Routines
                
        These routines can load an array with signal data without prior 
        computations.
        @note MATH and VP Classes@n
        Some of the routines listed here use @ref MATHAPIs "MATH.",
        the Set() routines use @ref VPAPIs "VP.".
        */
        /** @} GENERATE */
        /** @defgroup INTEGRATION Integration
        @{
        @ingroup MATHAPIs
        */
        /** @} INTEGRATION */
        /** @defgroup ARRANGE Array Pick and Place
        @{
        @ingroup MATHAPIs
        
        @par Array Pick and Place
                
        These routines allow you to algorithmically move array element
        values from one place to another.
        @note CONV and VP Classes@n
        Some of the routines listed here use @ref CONVAPIs "CONV.",
        other routines use @ref VPAPIs "VP.".
        */
        /** @} ARRANGE */
        /** @defgroup EVMAPIs RF Signal Math
        @{
        @ingroup MATHAPIs
        @par RF Signal Math        
        @note MATH and EVM Classes@n
        Some of the routines listed here (SettlingTimeCalc()) use @ref MATHAPIs "MATH.",
        some use use @ref EVMAPIs "EVM.".
        */
        /** @} EVM */
        /** @defgroup SCALE Signal Array Scaling
        @{
        @ingroup MATHAPIs
        */
        /** @} SCALE */
        /** @defgroup TRIG Trigonometry
        @{
        @ingroup MATHAPIs
        @par Trigonometry Routines
        @note MATH, CONV, and VP Classes@n
        Some of the routines listed here use @ref CONVAPIs "CONV.",
        some use @ref MATHAPIs "MATH.", 
        other routines use @ref VPAPIs "VP.".
        */
        /** @} TRIG */

    /** @addtogroup FREQ
    @{
    @ingroup MATHAPIs
    */
    enum UP_SAMPLE_TYPE
        {
            UP_SAMPLE_IDEAL,          ///< interpolate between points using FFT
            UP_SAMPLE_ZERO_ORDER_HOLD,///< earlier point value is held fixed until next point
            UP_SAMPLE_ZERO_PAD,       ///< values between points are set to zero
        };
    typedef EnumS<UP_SAMPLE_TYPE>       UpSampleTypeS;

    enum CALC_TYPE
        {
            LEVEL_SETTLING=1,      ///< Settling time to percentage level
            FREQ_SETTLING          ///< Settling time to percentage of frequency
        };
    typedef EnumS<CALC_TYPE>       CalcTypeS;
    
    /** @brief Struct for MATH.MeasureFrequency built-in function */
    struct MeasureFrequencyResultsS
    {
        FloatS InterpolatedFrequencyOfTheCarrier;
        FloatS InterpolatedCarrierMagnitudeRMS;
        FloatS IndexFreqBinToCarrier;
        FloatS InterpolatedFrequencyOfTheLowSpur;
        FloatS InterpolatedLowSpurMagnitudeRMS;
        FloatS IndexFreqBinToTheLowSpur;
        FloatS InterpolatedFrequencyOfTheHighSpur;
        FloatS InterpolatedHighSpurMagnitudeRMS;
        FloatS IndexFreqBinToTheHighSpur;
        FloatS1D OutputArray;
    };


    /** @brief Struct for MATH.MeasureFrequency built-in function */
    struct MeasureFrequencyResultsM
    {
        FloatM InterpolatedFrequencyOfTheCarrier;
        FloatM InterpolatedCarrierMagnitudeRMS;
        FloatM IndexFreqBinToCarrier;
        FloatM InterpolatedFrequencyOfTheLowSpur;
        FloatM InterpolatedLowSpurMagnitudeRMS;
        FloatM IndexFreqBinToTheLowSpur;
        FloatM InterpolatedFrequencyOfTheHighSpur;
        FloatM InterpolatedHighSpurMagnitudeRMS;
        FloatM IndexFreqBinToTheHighSpur;
        FloatM1D  OutputArray;
    };
    /** @} end FREQ */

    /** @brief Class for @ref MATHAPIs "MATH.*" built-in functions */
    class UTL_MATH
    {
        
    public:
        /** @addtogroup TRIG
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis

        - Cosine = MATH.Cos(Angle);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D Angle  }
             @cell{ I }
             @cell{ An angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Cosine }
          @endrow
        @endtable

        @par Description

        This routine returns the cosine for the specified angle in
        radians. If an array is passed, the function is applied to each
        element/site of the array and the result has the same dimensions
        and offsets as the argument.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Angle }
             @cell{ An angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The cosine (-1..1) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Cos(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Cos() "VP.Cos()" - Cosine with array stepping
        - ACos() - Arc cosine function.
        */

        static FloatS          Cos (const FloatS& Angle);
        /** See @ref Cos() */
        static FloatS1D        Cos (const FloatS1D& Angle);
        /** See @ref Cos() */
        static FloatS2D        Cos (const FloatS2D& Angle);
        /** See @ref Cos() */
        static FloatS3D        Cos (const FloatS3D& Angle);
        /** See @ref Cos() */
        static FloatM          Cos (const FloatM& Angle);
        /** See @ref Cos() */
        static FloatM1D        Cos (const FloatM1D& Angle);
        /** See @ref Cos() */
        static FloatM2D        Cos (const FloatM2D& Angle);
        /** See @ref Cos() */
        static FloatM3D        Cos (const FloatM3D& Angle);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Cos() */
        static double          Cos (double Angle);
        // End.

        /**

        @par Synopsis

        - Angle = MATH.ACos(Cosine);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D Cosine  }
             @cell{ I }
             @cell{ Cosine }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Angle in radians }
          @endrow
        @endtable

        @par Description

        This routine returns the angle in radians for a given cosine.
        @newline
        If an array is passed, the function is applied to each
        element/site of the array and the result has the same dimensions
        and offsets as the argument.
        @newline
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Cosine }
             @cell{ Cosine (-1..1) }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The angle in radians (0..PI) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid value has been passed.
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.ACos(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::ACos() "VP.ACos()" - Arccosine with array stepping
        - Cos() - Cosine function.
        */

        static FloatS          ACos (const FloatS& Cosine);
        /** See @ref ACos() */
        static FloatS1D        ACos (const FloatS1D& Cosine);
        /** See @ref ACos() */
        static FloatS2D        ACos (const FloatS2D& Cosine);
        /** See @ref ACos() */
        static FloatS3D        ACos (const FloatS3D& Cosine);
        /** See @ref ACos() */
        static FloatM          ACos (const FloatM& Cosine);
        /** See @ref ACos() */
        static FloatM1D        ACos (const FloatM1D& Cosine);
        /** See @ref ACos() */
        static FloatM2D        ACos (const FloatM2D& Cosine);
        /** See @ref ACos() */
        static FloatM3D        ACos (const FloatM3D& Cosine);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref ACos() */
        static double          ACos (double Cosine);
        // End.

        /**

        @par Synopsis

        - Sine = MATH.Sin(Angle);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D Angle  }
             @cell{ I }
             @cell{ An angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Sine }
          @endrow
        @endtable

        @par Description

        This routine returns the sine for the specified angle in
        radians. If an array is passed, the function is applied to each element/site of
        the array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Angle }
             @cell{ An angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The sine (-1..1) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Sin(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Sin() "VP.Sin()" - Sine with array stepping
        - ASin() - Arc sine function.
        */

        static FloatS          Sin (const FloatS& Angle);
        /** See @ref Sin() */
        static FloatS1D        Sin (const FloatS1D& Angle);
        /** See @ref Sin() */
        static FloatS2D        Sin (const FloatS2D& Angle);
        /** See @ref Sin() */
        static FloatS3D        Sin (const FloatS3D& Angle);
        /** See @ref Sin() */
        static FloatM          Sin (const FloatM& Angle);
        /** See @ref Sin() */
        static FloatM1D        Sin (const FloatM1D& Angle);
        /** See @ref Sin() */
        static FloatM2D        Sin (const FloatM2D& Angle);
        /** See @ref Sin() */
        static FloatM3D        Sin (const FloatM3D& Angle);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Sin() */
        static double          Sin (double Angle);
        // End.

        /**
        @par Synopsis

        - Angle = MATH.ASin(Sine);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D Sine  }
             @cell{ I }
             @cell{ Sine }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Angle in radians }
          @endrow
        @endtable

        @par Description

        This routine returns the angle in radians for a given sine. If
        an array is passed, the function is applied to each element/site of the array
        and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Sine }
             @cell{ Sine (-1..1) }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The angle in radians (-PI/2..PI/2) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid value has been passed.
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.ASin(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::ASin() "VP.ASin()" - Arcsine with array stepping
        - Sin() - Sine function.
        */

        static FloatS          ASin (const FloatS& Sine);
        /** See @ref ASin() */
        static FloatS1D        ASin (const FloatS1D& Sine);
        /** See @ref ASin() */
        static FloatS2D        ASin (const FloatS2D& Sine);
        /** See @ref ASin() */
        static FloatS3D        ASin (const FloatS3D& Sine);
        /** See @ref ASin() */
        static FloatM          ASin (const FloatM& Sine);
        /** See @ref ASin() */
        static FloatM1D        ASin (const FloatM1D& Sine);
        /** See @ref ASin() */
        static FloatM2D        ASin (const FloatM2D& Sine);
        /** See @ref ASin() */
        static FloatM3D        ASin (const FloatM3D& Sine);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref ASin() */
        static double          ASin (double Sine);
        // End.

        /**
        @par Synopsis

        - Tangent = MATH.Tan(Angle);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                    FloatM1D\, FloatM2D\, FloatM3D Angle  }
             @cell{ I }
             @cell{ An angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Tangent }
          @endrow
        @endtable

        @par Description

        This routine returns the tangent for the specified angle in
        radians. If an array is passed, the function is applied to each element/site of
        the array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Angle }
             @cell{ An angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The tangent. The maximum positive or negative 
                    values for the data type are returned in the case of
                    positive or negative infinity. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Tan(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Tan() "VP.Tan()" - Tangent with array stepping
        - ATan() - Arc tangent function.
        */

        static FloatS          Tan (const FloatS& Angle);
        /** See @ref Tan() */
        static FloatS1D        Tan (const FloatS1D& Angle);
        /** See @ref Tan() */
        static FloatS2D        Tan (const FloatS2D& Angle);
        /** See @ref Tan() */
        static FloatS3D        Tan (const FloatS3D& Angle);
        /** See @ref Tan() */
        static FloatM          Tan (const FloatM& Angle);
        /** See @ref Tan() */
        static FloatM1D        Tan (const FloatM1D& Angle);
        /** See @ref Tan() */
        static FloatM2D        Tan (const FloatM2D& Angle);
        /** See @ref Tan() */
        static FloatM3D        Tan (const FloatM3D& Angle);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Tan() */
        static double          Tan (double Angle);
        // End.

        /**
        @par Synopsis

        - Angle = MATH.ATan(Tangent);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Tangent  }
             @cell{ I }
             @cell{ Tangent }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Angle in radians }
          @endrow
        @endtable

        @par Description

        This routine returns the angle in radians for a given tangent.
        If an array is passed, the function is applied to each element/site of the
        array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Tangent }
             @cell{ Tangent }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The angle in radians (-PI/2..PI/2) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.ATan(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::ATan() "VP.ATan()" - Arctangent with array stepping
        - Tan() - Tangent function.
        */

        static FloatS          ATan (const FloatS& Tangent);
        /** See @ref ATan() */
        static FloatS1D        ATan (const FloatS1D& Tangent);
        /** See @ref ATan() */
        static FloatS2D        ATan (const FloatS2D& Tangent);
        /** See @ref ATan() */
        static FloatS3D        ATan (const FloatS3D& Tangent);
        /** See @ref ATan() */
        static FloatM          ATan (const FloatM& Tangent);
        /** See @ref ATan() */
        static FloatM1D        ATan (const FloatM1D& Tangent);
        /** See @ref ATan() */
        static FloatM2D        ATan (const FloatM2D& Tangent);
        /** See @ref ATan() */
        static FloatM3D        ATan (const FloatM3D& Tangent);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref ATan() */
        static double          ATan (double Tangent);
        // End.

        /**
        @par Synopsis

        - Angle = MATH.ATan2(Y, X);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Y }
             @cell{ I }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D X }
             @cell{ I }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatM2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Angle in radians }
          @endrow
        @endtable

        @par Description
                  
        This routine returns the four-quadrant arc tangent of the two
        variables Y and X. It's similar to calculating the arc tangent
        of Y/X (sine/cosine), except that the signs of both arguments
        are used to determine the quadrant of the result. In other
        words, it returns the polar coordinate angle of the equivalent
        Cartesian coordinates. The two values have to be of the same
        type. If arrays are passed, the function is applied to each
        pair of elements for each site of the arrays and the result has
        the same dimensions as the arguments.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Y }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ X }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The arc tangent of Y/X in radians (-PI..PI) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass X and Y 
                  arrays of different dimensions.
        @par Examples
        @code
        FloatM1D CosArr(10), SinArr(10);
        FloatM1D OutArr = MATH.ATan2(SinArr, CosArr);
        @endcode
        @par See also
        - @ref UTL_VP::ATan2() "VP.ATan2()" - 4-quadrant arctangent with array stepping
        - Tan() - Tangent function.
        */

        static FloatS          ATan2 (const FloatS& Y, const FloatS& X);
        /** See @ref ATan2() */
        static FloatS1D        ATan2 (const FloatS1D& Y, const FloatS1D& X);
        /** See @ref ATan2() */
        static FloatS2D        ATan2 (const FloatS2D& Y, const FloatS2D& X);
        /** See @ref ATan2() */
        static FloatS3D        ATan2 (const FloatS3D& Y, const FloatS3D& X);
        /** See @ref ATan2() */
        static FloatM          ATan2 (const FloatM& Y, const FloatM& X);
        /** See @ref ATan2() */
        static FloatM1D        ATan2 (const FloatM1D& Y, const FloatM1D& X);
        /** See @ref ATan2() */
        static FloatM2D        ATan2 (const FloatM2D& Y, const FloatM2D& X);
        /** See @ref ATan2() */
        static FloatM3D        ATan2 (const FloatM3D& Y, const FloatM3D& X);

        /**
        @par Synopsis

        - Degrees = MATH.Deg(Radians);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Radians  }
             @cell{ I }
             @cell{ Angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Angle in degrees }
          @endrow
        @endtable

        @par Description

        This routine converts radians into degrees. If an array is
        passed, the function is applied to each element/site of the array and the
        result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Radians }
             @cell{ Angle in radians }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Angle in degrees }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Deg(InArr);
        @endcode
        @par See also
        - Rad() - Converts degrees to radians.
        */

        static FloatS          Deg (const FloatS& Radians);
        /** See @ref Deg() */
        static FloatS1D        Deg (const FloatS1D& Radians);
        /** See @ref Deg() */
        static FloatS2D        Deg (const FloatS2D& Radians);
        /** See @ref Deg() */
        static FloatS3D        Deg (const FloatS3D& Radians);
        /** See @ref Deg() */
        static FloatM          Deg (const FloatM& Radians);
        /** See @ref Deg() */
        static FloatM1D        Deg (const FloatM1D& Radians);
        /** See @ref Deg() */
        static FloatM2D        Deg (const FloatM2D& Radians);
        /** See @ref Deg() */
        static FloatM3D        Deg (const FloatM3D& Radians);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Deg() */
        static double          Deg (double Radians);
        // End.

        /**
        @par Synopsis

        - Radians = MATH.Rad(Degrees);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Degrees  }
             @cell{ I }
             @cell{ Angle in degrees }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Angle in radians }
          @endrow
        @endtable

        @par Description

        This routine converts degrees into radians. If an array is
        passed, the function is applied to each element/site of the array and the
        result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Degrees }
             @cell{ Angle in degrees }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Angle in radians }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Rad(InArr);
        @endcode
        @par See also
        - Deg() - Converts radians to degrees.
        */

        static FloatS          Rad (const FloatS& Degrees);
        /** See @ref Rad() */
        static FloatS1D        Rad (const FloatS1D& Degrees);
        /** See @ref Rad() */
        static FloatS2D        Rad (const FloatS2D& Degrees);
        /** See @ref Rad() */
        static FloatS3D        Rad (const FloatS3D& Degrees);
        /** See @ref Rad() */
        static FloatM          Rad (const FloatM& Degrees);
        /** See @ref Rad() */
        static FloatM1D        Rad (const FloatM1D& Degrees);
        /** See @ref Rad() */
        static FloatM2D        Rad (const FloatM2D& Degrees);
        /** See @ref Rad() */
        static FloatM3D        Rad (const FloatM3D& Degrees);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Rad() */
        static double          Rad (double Degrees);
        // End.

	    /** @} TRIG */

        /** @addtogroup ARITH
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis

        - Result = MATH.Pow(X, Y);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D X }
             @cell{ I }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Y }
             @cell{ I }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ X raised to the power of Y }
          @endrow
        @endtable

        @par Description

        This routine returns the value of X raised to the power of Y.
        The two values have to be of the same type. If arrays are
        passed, the function is applied to each pair of elements for
        each site of the arrays and the result has the same dimensions
        as the arguments.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Y }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ X }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ X raised to the power of Y }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass X and Y 
                  arrays of different dimensions.
        - #ERR_PARAMETER_OUT_OF_RANGE - X is negative and Y is not an 
                  integral value. This would otherwise result into a 
                  complex number.
        @par Examples
        @code
        FloatM1D XArr(10), YArr(10);
        FloatM1D OutArr = MATH.Pow(XArr, YArr);
        @endcode
        @par See also
        - @ref UTL_VP::Xpwy() "VP.Xpwy()" - x<sup>y</sup> with array stepping
        - Exp() - e<sup>x</sup>
        */

        static FloatS          Pow (const FloatS& X, const FloatS& Y);
        /** See @ref Pow() */
        static FloatS1D        Pow (const FloatS1D& X, const FloatS1D& Y);
        /** See @ref Pow() */
        static FloatS2D        Pow (const FloatS2D& X, const FloatS2D& Y);
        //            static FloatS3D        Pow (const FloatS3D& X, const FloatS3D& Y);
        /** See @ref Pow() */
        static FloatM          Pow (const FloatM& X, const FloatM& Y);
        /** See @ref Pow() */
        static FloatM1D        Pow (const FloatM1D& X, const FloatM1D& Y);
        /** See @ref Pow() */
        static FloatM2D        Pow (const FloatM2D& X, const FloatM2D& Y);
        //            static FloatM3D        Pow (const FloatM3D& X, const FloatM3D& Y);

        /**
        @par Synopsis

        - Result = MATH.Exp(Power);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Power  }
             @cell{ I }
             @cell{ Power }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The mathematical number e raised to the specified power }
          @endrow
        @endtable

        @par Description

        This routine returns the mathematical number e (the base of
        natural logarithms) raised to the specified power. If an array is passed, the
        function is applied to each element/site of the array and the result has the
        same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Power }
             @cell{ Power }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The mathematical number e raised to the specified power }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Exp(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Expe() "VP.Expe()" - e<sup>x</sup> with array stepping
        - Ln() - Calculates a natural logarithm.
        - Pow() - x<sup>y</sup>
        */

        static FloatS          Exp (const FloatS& Power);
        /** See @ref Exp() */
        static FloatS1D        Exp (const FloatS1D& Power);
        /** See @ref Exp() */
        static FloatS2D        Exp (const FloatS2D& Power);
        //            static FloatS3D        Exp (const FloatS3D& Power);
        /** See @ref Exp() */
        static FloatM          Exp (const FloatM& Power);
        /** See @ref Exp() */
        static FloatM1D        Exp (const FloatM1D& Power);
        /** See @ref Exp() */
        static FloatM2D        Exp (const FloatM2D& Power);
        //            static FloatM3D        Exp (const FloatM3D& Power);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Exp() */
        static double          Exp (double Power);
        // End.

        /**
        @par Synopsis

        - Result = MATH.Ln(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ Floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The natural logarithm of the specified value }
          @endrow
        @endtable

        @par Description

        This routine returns the natural logarithm of the specified
        value. If an array is passed, the function is applied to each element/site of
        the array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point value greater than zero }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The natural logarithm of the specified value }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors

        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid value has been passed.
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Ln(InArr);
        @endcode
        @par See also
        - Exp() - Returns the mathematical number e raised to a specified power.
        - @ref UTL_VP::Log() "VP.Log()" - log with array stepping
        - @ref UTL_VP::Ln() "VP.Ln()" - natural log with array stepping
        */

        static FloatS          Ln (const FloatS& Value);
        /** See @ref Ln() */
        static FloatS1D        Ln (const FloatS1D& Value);
        /** See @ref Ln() */
        static FloatS2D        Ln (const FloatS2D& Value);
        //            static FloatS3D        Ln (const FloatS3D& Value);
        /** See @ref Ln() */
        static FloatM          Ln (const FloatM& Value);
        /** See @ref Ln() */
        static FloatM1D        Ln (const FloatM1D& Value);
        /** See @ref Ln() */
        static FloatM2D        Ln (const FloatM2D& Value);
        //            static FloatM3D        Ln (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Ln() */
        static double          Ln (double Value);
        // End.

        /**
        @par Synopsis

        - Result = MATH.Log(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ Floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The base-10 logarithm of the specified value }
          @endrow
        @endtable

        @par Description

        This routine returns the base-10 logarithm of the specified
        value. If an array is passed, the function is applied to each element/site of
        the array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point value greater than zero }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The base-10 logarithm of the specified value }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid value has been passed.
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Log(InArr);
        @endcode
        @par See also
        - Ln() - Calculates a natural logarithm.
        - @ref UTL_VP::Log() "VP.Log()" - log with array stepping
        - @ref UTL_VP::Ln() "VP.Ln()" - natural log with array stepping
        */

        static FloatS          Log (const FloatS& Value);
        /** See @ref Log() */
        static FloatS1D        Log (const FloatS1D& Value);
        /** See @ref Log() */
        static FloatS2D        Log (const FloatS2D& Value);
        //            static FloatS3D        Log (const FloatS3D& Value);
        /** See @ref Log() */
        static FloatM          Log (const FloatM& Value);
        /** See @ref Log() */
        static FloatM1D        Log (const FloatM1D& Value);
        /** See @ref Log() */
        static FloatM2D        Log (const FloatM2D& Value);
        //            static FloatM3D        Log (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Log() */
        static double          Log (double Value);
        // End.

        /**
        @par Synopsis

        - Result = MATH.Sqrt(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A non-negative floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The square root of the specified value }
          @endrow
        @endtable

        @par Description

        This routine returns the square root of the specified value. If
        an array is passed, the function is applied to each element/site of the array
        and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point value (&gt;= 0) }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The square root of the specified value }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors

        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid value has been passed.
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Sqrt(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Sqrt() "VP.Sqrt()" - Square root with array stepping
        - @ref UTL_VP::Sqr() "VP.Sqr()" - Compute square with array stepping
        */

        static FloatS          Sqrt (const FloatS& Value);
        /** See @ref Sqrt() */
        static FloatS1D        Sqrt (const FloatS1D& Value);
        /** See @ref Sqrt() */
        static FloatS2D        Sqrt (const FloatS2D& Value);
        //            static FloatS3D        Sqrt (const FloatS3D& Value);
        /** See @ref Sqrt() */
        static FloatM          Sqrt (const FloatM& Value);
        /** See @ref Sqrt() */
        static FloatM1D        Sqrt (const FloatM1D& Value);
        /** See @ref Sqrt() */
        static FloatM2D        Sqrt (const FloatM2D& Value);
        //            static FloatM3D        Sqrt (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Sqrt() */
        static double          Sqrt (double Value);
        // End.

	    /** @} ARITH */

        /** @addtogroup BOUND
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis

        - Absolute = MATH.Abs(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS\, int\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, 
                  IntM2D\, IntM3D\, FloatS\, double\, FloatS1D\, FloatS2D\, 
                  FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, 
                  FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, int\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, 
                     IntM2D\, IntM3D\, FloatS\, double\, FloatS1D\, FloatS2D\, 
                     FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ Absolute value }
          @endrow
        @endtable

        @par Description

        This routine returns the absolute value of the input argument.
        If an array is passed, the function is applied to each element/site of the
        array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ Absolute value }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Abs(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Abs() "VP.Abs()" - Absolute value with array stepping
        */

        static IntS            Abs (const IntS& Value);
        /** See @ref Abs() */
        static IntS1D          Abs (const IntS1D& Value);
        /** See @ref Abs() */
        static IntS2D          Abs (const IntS2D& Value);
        //            static IntS3D          Abs (const IntS3D& Value);
        /** See @ref Abs() */
        static IntM            Abs (const IntM& Value);
        /** See @ref Abs() */
        static IntM1D          Abs (const IntM1D& Value);
        /** See @ref Abs() */
        static IntM2D          Abs (const IntM2D& Value);
        //            static IntM3D          Abs (const IntM3D& Value);
        /** See @ref Abs() */
        static FloatS          Abs (const FloatS& Value);
        /** See @ref Abs() */
        static FloatS1D        Abs (const FloatS1D& Value);
        /** See @ref Abs() */
        static FloatS2D        Abs (const FloatS2D& Value);
        //            static FloatS3D        Abs (const FloatS3D& Value);
        /** See @ref Abs() */
        static FloatM          Abs (const FloatM& Value);
        /** See @ref Abs() */
        static FloatM1D        Abs (const FloatM1D& Value);
        /** See @ref Abs() */
        static FloatM2D        Abs (const FloatM2D& Value);
        //            static FloatM3D        Abs (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Abs() */
        static int			   Abs (int Value);
        /** See @ref Abs() */
        static double		   Abs (double Value);
        // End.

        /**
        @par Synopsis

        - Sign = MATH.Sign(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS\, int\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, 
                  IntM2D\, IntM3D\, FloatS\, double\, FloatS1D\, FloatS2D\, 
                  FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, int\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, 
                     IntM2D\, IntM3D\, FloatS\, double\, FloatS1D\, FloatS2D\, 
                     FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A value of the same type equal to +1 or -1 depending 
                     on the sign of the argument or zero if the argument 
                     is equal to zero }
          @endrow
        @endtable

        @par Description

        This routine returns a value (+1 or -1) of the type of the input
        argument indicating its sign. If an array is passed, the function is applied to
        each element/site of the array and the result has the same dimensions and
        offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A value of the same type equal to +1 or -1 depending
                    on the sign of the argument or zero if the argument 
                     is equal to zero }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM1D OutArr = MATH.Sign(InArr);
        @endcode
        @par See also
        - Abs() - get the absolute value
        - Clip() - clip to an absolute value
        */

        static IntS            Sign (const IntS& Value);
        /** See @ref Sign() */
        static IntS1D          Sign (const IntS1D& Value);
        /** See @ref Sign() */
        static IntS2D          Sign (const IntS2D& Value);
        //            static IntS3D          Sign (const IntS3D& Value);
        /** See @ref Sign() */
        static IntM            Sign (const IntM& Value);
        /** See @ref Sign() */
        static IntM1D          Sign (const IntM1D& Value);
        /** See @ref Sign() */
        static IntM2D          Sign (const IntM2D& Value);
        //            static IntM3D          Sign (const IntM3D& Value);
        /** See @ref Sign() */
        static FloatS          Sign (const FloatS& Value);
        /** See @ref Sign() */
        static FloatS1D        Sign (const FloatS1D& Value);
        /** See @ref Sign() */
        static FloatS2D        Sign (const FloatS2D& Value);
        //            static FloatS3D        Sign (const FloatS3D& Value);
        /** See @ref Sign() */
        static FloatM          Sign (const FloatM& Value);
        /** See @ref Sign() */
        static FloatM1D        Sign (const FloatM1D& Value);
        /** See @ref Sign() */
        static FloatM2D        Sign (const FloatM2D& Value);
        //            static FloatM3D        Sign (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Sign() */
        static int			   Sign (int Value);
        /** See @ref Sign() */
        static double          Sign (double Value);
        // End.

        /**
        @par Synopsis

        - Result = MATH.Round(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatM2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatM2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The rounded value }
          @endrow
        @endtable

        @par Description

        This routine rounds the value to the nearest integer according
        to the current rounding directions, i.e. the halfway cases are rounded to the
        nearest even integer. If an array is passed, the function is applied to each
        element/site of the array and the result has the same dimensions and offsets as
        the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The rounded value }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
FloatM1D Result = MATH.Round(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Round() "VP.Round()" - Round with array stepping
        - Truncate() - Rounds to the nearest integer not larger in absolute value.
        - LegacyRound() - Rounds according to the old rules.
        */

        static FloatS          Round (const FloatS& Value);
        /** See @ref Round() */
        static FloatS1D        Round (const FloatS1D& Value);
        /** See @ref Round() */
        static FloatS2D        Round (const FloatS2D& Value);
        //            static FloatS3D        Round (const FloatS3D& Value);
        /** See @ref Round() */
        static FloatM          Round (const FloatM& Value);
        /** See @ref Round() */
        static FloatM1D        Round (const FloatM1D& Value);
        /** See @ref Round() */
        static FloatM2D        Round (const FloatM2D& Value);
        //            static FloatM3D        Round (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Round() */
        static double          Round (double Value);
        // End.

        /**
        @par Synopsis

        - Result = MATH.LegacyRound(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatM2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatM2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The rounded value }
          @endrow
        @endtable

        @par Description

        This routine rounds the value according to the old rounding
        rules, i.e. the halfway cases are rounded to the nearest integer larger in
        absolute value. If an array is passed, the function is applied to each
        element/site of the array and the result has the same dimensions and offsets as
        the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The rounded value }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
FloatM1D Result = MATH.LegacyRound(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::LegacyRound() "VP.LegacyRound()" - LegacyRound with array stepping
        - Truncate() - Rounds to the nearest integer not larger in absolute value.
        - Round() - Rounds according to the current rules.
        */

        static FloatS          LegacyRound (const FloatS& Value);
        /** See @ref LegacyRound() */
        static FloatS1D        LegacyRound (const FloatS1D& Value);
        /** See @ref LegacyRound() */
        static FloatS2D        LegacyRound (const FloatS2D& Value);
        //            static FloatS3D        LegacyRound (const FloatS3D& Value);
        /** See @ref LegacyRound() */
        static FloatM          LegacyRound (const FloatM& Value);
        /** See @ref LegacyRound() */
        static FloatM1D        LegacyRound (const FloatM1D& Value);
        /** See @ref LegacyRound() */
        static FloatM2D        LegacyRound (const FloatM2D& Value);
        //            static FloatM3D        LegacyRound (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref LegacyRound() */
        static double          LegacyRound (double Value);
        // End.

        /**
        @par Synopsis

        - Result = MATH.Truncate(Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatM2D\, FloatS3D\, FloatM\, 
                  FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatM2D\, FloatS3D\, FloatM\, 
                     FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The rounded value }
          @endrow
        @endtable

        @par Description

        This routine rounds the value to the nearest integer not larger
        in absolute value. If an array is passed, the function is applied to each
        element/site of the array and the result has the same dimensions and offsets as
        the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The rounded value }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM Result = MATH.Truncate(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Truncate() "VP.Truncate()" - Truncate with array stepping
        - Round() - Rounds to the nearest integer.
        */

        static FloatS          Truncate (const FloatS& Value);
        /** See @ref Truncate() */
        static FloatS1D        Truncate (const FloatS1D& Value);
        /** See @ref Truncate() */
        static FloatS2D        Truncate (const FloatS2D& Value);
        //            static FloatS3D        Truncate (const FloatS3D& Value);
        /** See @ref Truncate() */
        static FloatM          Truncate (const FloatM& Value);
        /** See @ref Truncate() */
        static FloatM1D        Truncate (const FloatM1D& Value);
        /** See @ref Truncate() */
        static FloatM2D        Truncate (const FloatM2D& Value);
        //            static FloatM3D        Truncate (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Truncate() */
        static double          Truncate (double Value);
        // End.

        /**
        @par Synopsis

        - Minimum = MATH.Min(Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
                  IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
                  UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
                  FloatS2D\, FloatS3D\, FloatM1D\, FloatM2D\, 
                  FloatM3D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The minimum value in the array for each site (if applicable) }
          @endrow
        @endtable
                  
        - Minimum = MATH.Min (Value1, Value2);
          
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM Value1  }
             @cell{ I }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM Value2  }
             @cell{ I }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The minimum value of the two arguments for each site (if applicable) }
          @endrow
        @endtable

        @par Description

        The first routine returns the minimum value of an array. For
        multi-site arrays each site is evaluated independently of the others and the
        result is multi-site.
        The second routine returns the minimum value of two arguments.
        For multi-site arguments each site is evaluated independently of the others and
        the result is multi-site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Value1 }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Value2 }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The minimum value of the array or the arguments
                      for each site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM Minimum1 = MATH.Min(InArr);

        FloatM Val1, Val2;
        FloatM Minimum2 = MATH.Min(Val1, Val2);
        FloatM Minimum3 = MATH.Min(Val1, 5); // The constant is cast to multi-site

        FloatS Val3, Val4;
        FloatS Minimum4 = MATH.Min(Val3, Val4);
        @endcode
        @par See also
        - @ref UTL_VP::Min() "VP.Min()" - Min with array stepping
        - Max() - Returns the maximum value of an array or two arguments.
        */

        static IntS            Min (const IntS1D& Array);
        /** See @ref Min() */
        static IntS            Min (const IntS2D& Array);
        /** See @ref Min() */
        static IntS            Min (const IntS3D& Array);
        /** See @ref Min() */
        static IntM            Min (const IntM1D& Array);
        /** See @ref Min() */
        static IntM            Min (const IntM2D& Array);
        /** See @ref Min() */
        static IntM            Min (const IntM3D& Array);
        /** See @ref Min() */
        static UnsignedS       Min (const UnsignedS1D& Array);
        /** See @ref Min() */
        static UnsignedS       Min (const UnsignedS2D& Array);
        /** See @ref Min() */
        static UnsignedS       Min (const UnsignedS3D& Array);
        /** See @ref Min() */
        static UnsignedM       Min (const UnsignedM1D& Array);
        /** See @ref Min() */
        static UnsignedM       Min (const UnsignedM2D& Array);
        /** See @ref Min() */
        static UnsignedM       Min (const UnsignedM3D& Array);
        /** See @ref Min() */
        static FloatS          Min (const FloatS1D& Array);
        /** See @ref Min() */
        static FloatS          Min (const FloatS2D& Array);
        /** See @ref Min() */
        static FloatS          Min (const FloatS3D& Array);
        /** See @ref Min() */
        static FloatM          Min (const FloatM1D& Array);
        /** See @ref Min() */
        static FloatM          Min (const FloatM2D& Array);
        /** See @ref Min() */
        static FloatM          Min (const FloatM3D& Array);
        /** See @ref Min() */
        static IntS            Min (const IntS& Value1, const IntS& Value2);
        /** See @ref Min() */
        static IntM            Min (const IntM& Value1, const IntM& Value2);
        /** See @ref Min() */
        static UnsignedS       Min (const UnsignedS& Value1, const UnsignedS& Value2);
        /** See @ref Min() */
        static UnsignedM       Min (const UnsignedM& Value1, const UnsignedM& Value2);
        /** See @ref Min() */
        static FloatS          Min (const FloatS& Value1, const FloatS& Value2);
        /** See @ref Min() */
        static FloatM          Min (const FloatM& Value1, const FloatM& Value2);

        /**
        @par Synopsis

        - Maximum = MATH.Max(Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
                  IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
                  UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
                  FloatM2D\, FloatS3D\, FloatM1D\, FloatM2D\, FloatM3D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The maximum value in the array for each site (if applicable) }
          @endrow
        @endtable
                  
        - Maximum = MATH.Max (Value1, Value2);
          
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM Value1  }
             @cell{ I }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM Value2  }
             @cell{ I }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The maximum value of the two arguments for each site (if applicable) }
          @endrow
        @endtable

        @par Description

        The first routine returns the maximum value of an array. For
        multi-site arrays each site is evaluated independently of the others and the
        result is multi-site.
        The second routine returns the maximum value of two arguments.
        For multi-site arguments each site is evaluated independently of the others and
        the result is multi-site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Value1 }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Value2 }
             @cell{ A floating-point or integer value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The maximum value of the array or the arguments for each site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM Maximum1 = MATH.Max(InArr);

        FloatM Val1, Val2;
        FloatM Maximum2 = MATH.Max(Val1, Val2);
        FloatM Maximum3 = MATH.Max(Val1, 5); // The constant is cast to multi-site

        FloatS Val3, Val4;
        FloatS Maximum4 = MATH.Max(Val3, Val4);
        @endcode
        @par See also
        - @ref UTL_VP::Max() "VP.Max()" - Max with array stepping
        - Min() - Returns the minimum value of an array or two arguments.
        */

        static IntS            Max (const IntS1D& Array);
        /** See @ref Max() */
        static IntS            Max (const IntS2D& Array);
        /** See @ref Max() */
        static IntS            Max (const IntS3D& Array);
        /** See @ref Max() */
        static IntM            Max (const IntM1D& Array);
        /** See @ref Max() */
        static IntM            Max (const IntM2D& Array);
        /** See @ref Max() */
        static IntM            Max (const IntM3D& Array);
        /** See @ref Max() */
        static UnsignedS       Max (const UnsignedS1D& Array);
        /** See @ref Max() */
        static UnsignedS       Max (const UnsignedS2D& Array);
        /** See @ref Max() */
        static UnsignedS       Max (const UnsignedS3D& Array);
        /** See @ref Max() */
        static UnsignedM       Max (const UnsignedM1D& Array);
        /** See @ref Max() */
        static UnsignedM       Max (const UnsignedM2D& Array);
        /** See @ref Max() */
        static UnsignedM       Max (const UnsignedM3D& Array);
        /** See @ref Max() */
        static FloatS          Max (const FloatS1D& Array);
        /** See @ref Max() */
        static FloatS          Max (const FloatS2D& Array);
        /** See @ref Max() */
        static FloatS          Max (const FloatS3D& Array);
        /** See @ref Max() */
        static FloatM          Max (const FloatM1D& Array);
        /** See @ref Max() */
        static FloatM          Max (const FloatM2D& Array);
        /** See @ref Max() */
        static FloatM          Max (const FloatM3D& Array);
        /** See @ref Max() */
        static IntS            Max (const IntS& Value1, const IntS& Value2);
        /** See @ref Max() */
        static IntM            Max (const IntM& Value1, const IntM& Value2);
        /** See @ref Max() */
        static UnsignedS       Max (const UnsignedS& Value1, const UnsignedS& Value2);
        /** See @ref Max() */
        static UnsignedM       Max (const UnsignedM& Value1, const UnsignedM& Value2);
        /** See @ref Max() */
        static FloatS          Max (const FloatS& Value1, const FloatS& Value2);
        /** See @ref Max() */
        static FloatM          Max (const FloatM& Value1, const FloatM& Value2);

        /**
        @par Synopsis

        - Results = MATH.Xtrm(Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
                  IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
                  UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
                  FloatS2D\, FloatS3D\, FloatM1D\, FloatM2D\, FloatM3D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, 
                     FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array containing the maximum value\, its index\,
                      the minimum value and its index for each site (if 
                     applicable) }
          @endrow
        @endtable

        @par Description

        This routine finds the maximum and minimum values of an array
        and returns these values and the indices of their first occurrence as an array
        of the same fundamental type. For multi-site arrays each site is evaluated
        independently of the others and the result is multi-site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array of 4 elements containing the maximum 
                     value\, its index\, the minimum value and its 
                     index for each site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM2D InArr(10, 20);
        FloatM1D Results = MATH.Xtrm(InArr);
        @endcode
        @par See also
        - Min() - Returns the minimum value of an array.
        - Max() - Returns the maximum value of an array.
        */

        static IntS1D          Xtrm (const IntS1D& Array);
        /** See @ref Xtrm() */
        static IntS1D          Xtrm (const IntS2D& Array);
        /** See @ref Xtrm() */
        static IntS1D          Xtrm (const IntS3D& Array);
        /** See @ref Xtrm() */
        static IntM1D          Xtrm (const IntM1D& Array);
        /** See @ref Xtrm() */
        static IntM1D          Xtrm (const IntM2D& Array);
        /** See @ref Xtrm() */
        static IntM1D          Xtrm (const IntM3D& Array);
        /** See @ref Xtrm() */
        static UnsignedS1D     Xtrm (const UnsignedS1D& Array);
        /** See @ref Xtrm() */
        static UnsignedS1D     Xtrm (const UnsignedS2D& Array);
        /** See @ref Xtrm() */
        static UnsignedS1D     Xtrm (const UnsignedS3D& Array);
        /** See @ref Xtrm() */
        static UnsignedM1D     Xtrm (const UnsignedM1D& Array);
        /** See @ref Xtrm() */
        static UnsignedM1D     Xtrm (const UnsignedM2D& Array);
        /** See @ref Xtrm() */
        static UnsignedM1D     Xtrm (const UnsignedM3D& Array);
        /** See @ref Xtrm() */
        static FloatS1D        Xtrm (const FloatS1D& Array);
        /** See @ref Xtrm() */
        static FloatS1D        Xtrm (const FloatS2D& Array);
        /** See @ref Xtrm() */
        static FloatS1D        Xtrm (const FloatS3D& Array);
        /** See @ref Xtrm() */
        static FloatM1D        Xtrm (const FloatM1D& Array);
        /** See @ref Xtrm() */
        static FloatM1D        Xtrm (const FloatM2D& Array);
        /** See @ref Xtrm() */
        static FloatM1D        Xtrm (const FloatM3D& Array);
	    /** @} BOUND */

        /** @addtogroup ARITH
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis

        - Average = MATH.Average(Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
                  IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
                  UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
                  FloatS2D\, FloatS3D\, FloatM1D\, FloatM2D\, FloatM3D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The average value of the array for each site (if applicable) }
          @endrow
        @endtable

        @par Description

        This routine returns the average value of an array. For
        multi-site arrays each site is evaluated independently of the others and the
        result is multi-site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The average value of the array for each site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM Average = MATH.Average(InArr);
        @endcode
        @par See also
        - Average(Array, Count) - Average-every-N elements
        - RunningAverage() - Returns running averages of array elements.
        */

        static IntS            Average (const IntS1D& Array);
        /** See @ref Average() */
        static IntS            Average (const IntS2D& Array);
        /** See @ref Average() */
        static IntS            Average (const IntS3D& Array);
        /** See @ref Average() */
        static IntM            Average (const IntM1D& Array);
        /** See @ref Average() */
        static IntM            Average (const IntM2D& Array);
        /** See @ref Average() */
        static IntM            Average (const IntM3D& Array);
        /** See @ref Average() */
        static UnsignedS       Average (const UnsignedS1D& Array);
        /** See @ref Average() */
        static UnsignedS       Average (const UnsignedS2D& Array);
        /** See @ref Average() */
        static UnsignedS       Average (const UnsignedS3D& Array);
        /** See @ref Average() */
        static UnsignedM       Average (const UnsignedM1D& Array);
        /** See @ref Average() */
        static UnsignedM       Average (const UnsignedM2D& Array);
        /** See @ref Average() */
        static UnsignedM       Average (const UnsignedM3D& Array);
        /** See @ref Average() */
        static FloatS          Average (const FloatS1D& Array);
        /** See @ref Average() */
        static FloatS          Average (const FloatS2D& Array);
        /** See @ref Average() */
        static FloatS          Average (const FloatS3D& Array);
        /** See @ref Average() */
        static FloatM          Average (const FloatM1D& Array);
        /** See @ref Average() */
        static FloatM          Average (const FloatM2D& Array);
        /** See @ref Average() */
        static FloatM          Average (const FloatM3D& Array);
        /**
        @par Synopsis
        
        - Average = MATH.Average(Array, Count);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, 
                  FloatS1D\, FloatM1D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ UnsignedS Count }
             @cell{ I }
             @cell{ The number of Array elements to average-every-n 
                     over\, for each element of the output array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, 
                     FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ Returned array (sized as Array_size/Count) 
                     containing each of the average values of the 
                     input array for each site (if applicable) }
          @endrow
        @endtable

        @par Description

        This version of the Average routine performs an average-every-N array elements. 
        It returns an array of values. The first element is the average 
        of the first Count Array elements, the next is the average of the next 
        Count Array elements, etc. For multi-site arrays each site is evaluated
        independently of the others and the result is multi-site.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Count }
             @cell{ The N of average-every-N array elements. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The average value of the array for each site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
                  
        @code
FloatM1D InArr(10);
FloatM1D Average = MATH.Average(InArr, 5); // result has 2 elements
        @endcode
        @par See also
                
        - Average() - Returns average of all array elements.
        - RunningAverage() - Returns running averages of array elements.
        */
        static IntS1D          Average (const IntS1D& Array, const UnsignedS Count);
        /** See @ref Average(const IntS1D& Array, const UnsignedS Count) */
        static IntM1D          Average (const IntM1D& Array, const UnsignedS Count);
        /** See @ref Average(const IntS1D& Array, const UnsignedS Count) */
        static UnsignedS1D     Average (const UnsignedS1D& Array, const UnsignedS Count);
        /** See @ref Average(const IntS1D& Array, const UnsignedS Count) */
        static UnsignedM1D     Average (const UnsignedM1D& Array, const UnsignedS Count);
        /** See @ref Average(const IntS1D& Array, const UnsignedS Count) */
        static FloatS1D        Average (const FloatS1D& Array, const UnsignedS Count);
        /** See @ref Average(const IntS1D& Array, const UnsignedS Count) */
        static FloatM1D        Average (const FloatM1D& Array, const UnsignedS Count);

        /**
        @par Synopsis

        - AverageArray = MATH.RunningAverage(Array, Count);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ UnsignedS Count  }
             @cell{ I }
             @cell{ A number of points to average }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array containing running averages of Count points each }
          @endrow
        @endtable

        @par Description

        This routine returns an array equal to the input array in size,
        each value of which is an average of <i>Count</i> elements of
        the input array. The first value will be the average of
        <i>Count</i> elements starting with the first element, the
        second value will be the average of <i>Count</i> elements
        starting with the second element and so on. The algorithm will
        wrap around the input array taking elements from the beginning
        of the array to produce the last <i>Count</i>-1 elements of the
        output array. For multi-site arrays each site is evaluated
        independently of the others and the result is multi-site.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Count }
             @cell{ A number of points to average }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array containing running averages of <i>Count</i> points each }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - A zero is passed for the <i>Count</i> argument.
        @par Examples
        @code
        FloatM1D InArr(1000);
        FloatM1D AverageArray = MATH.RunningAverage(InArr, 10);
        @endcode
        @par See also
        - Average(Array, Count) - Average-every-N elements
        - Average() - Returns average of array elements.
        */

        static IntS1D          RunningAverage (const IntS1D& Array, const UnsignedS Count);
        /** See @ref RunningAverage() */
        static IntM1D          RunningAverage (const IntM1D& Array, const UnsignedS Count);
        /** See @ref RunningAverage() */
        static UnsignedS1D     RunningAverage (const UnsignedS1D& Array, const UnsignedS Count);
        /** See @ref RunningAverage() */
        static UnsignedM1D     RunningAverage (const UnsignedM1D& Array, const UnsignedS Count);
        /** See @ref RunningAverage() */
        static FloatS1D        RunningAverage (const FloatS1D& Array, const UnsignedS Count);
        /** See @ref RunningAverage() */
        static FloatM1D        RunningAverage (const FloatM1D& Array, const UnsignedS Count);

	    /** @} ARITH */

        /** @addtogroup BestFit
        @{
        @ingroup ConverterTest
        */
        /**
        @par Synopsis

        - ResultsArray = MATH.LinearRegression( Array1, Array2 );
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D Array1  }
             @cell{ I }
             @cell{ A floating-point\, unsigned\, or integer array }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D Array2  }
             @cell{ I }
             @cell{ A floating-point\, unsigned\, or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array containing a linear regression of the input arrays. }
          @endrow
        @endtable

        @par Description

        This routine returns an array equal to the input arrays in size,
        representing a least square best-fit approximation. It is
        typically used in D/A and A/D testing. Input arrays must match
        in size. For multi-site arrays each site is evaluated
        independently of the others and the result is multi-site.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1\, Array2 }
             @cell{ A floating-point\, unsigned\, or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array containing a linear regression of the input arrays. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors

        - #ERR_INVALID_PARAMETER - The input arguments are not equal in
        size, or were not properly initialized..
        @par Examples
        @code
        FloatM1D LinearRegressionArray = MATH.LinearRegression(Array1, Array2);
        @endcode
        @par See also
        - BestFitLine() - Performs a line-fitting on the input data.
        */

        static IntS1D          LinearRegression( const IntS1D& Array1, const IntS1D& Array2 );
        /** See @ref LinearRegression() */
        static IntM1D          LinearRegression( const IntM1D& Array1, const IntM1D& Array2 );
        /** See @ref LinearRegression() */
        static UnsignedS1D     LinearRegression( const UnsignedS1D& Array1, const UnsignedS1D& Array2 );
        /** See @ref LinearRegression() */
        static UnsignedM1D     LinearRegression( const UnsignedM1D& Array1, const UnsignedM1D& Array2 );
        /** See @ref LinearRegression() */
        static FloatS1D        LinearRegression( const FloatS1D& Array1, const FloatS1D& Array2 );
        /** See @ref LinearRegression() */
        static FloatM1D        LinearRegression( const FloatM1D& Array1, const FloatM1D& Array2 );

        /**
        @par Synopsis

        - ResultsArray = MATH.BestFitLine( Array );
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D Array  }
             @cell{ I }
             @cell{ A floating-point\, unsigned\, or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array containing a linear regression of the input arrays. }
          @endrow
        @endtable

        @par Description

        This routine returns an array equal to the input array in size,
        representing a line that best fits through the data. For
        multi-site arrays each site is evaluated independently of the
        others and the result is multi-site.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point\, unsigned\, or integer array\, 
                     usually representing Y axis values. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array containing a best fit line of the input array. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None.
        @par Examples
        @code
        FloatM1D ResultArray = MATH.BestFitLine(Array);
        @endcode
        @par See also
        - LinearRegression() - Performs a linear regression on the input data.
        */

        static IntS1D          BestFitLine( const IntS1D& Array );
        /** See @ref BestFitLine() */
        static IntM1D          BestFitLine( const IntM1D& Array );
        /** See @ref BestFitLine() */
        static UnsignedS1D     BestFitLine( const UnsignedS1D& Array );
        /** See @ref BestFitLine() */
        static UnsignedM1D     BestFitLine( const UnsignedM1D& Array );
        /** See @ref BestFitLine() */
        static FloatS1D        BestFitLine( const FloatS1D& Array );
        /** See @ref BestFitLine() */
        static FloatM1D        BestFitLine( const FloatM1D& Array );
	    /** @} BestFit */

        /** @addtogroup BestFit
        @{
        @ingroup ConverterTest
        */
        /**
        @par Synopsis
        
        - Results = MATH.BestFitSine(Array, Ft, Fs, N);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array  }
             @cell{ I }
             @cell{ A floating-point array }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Ft  }
             @cell{ I }
             @cell{ The tone frequency in Hz }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Fs  }
             @cell{ I }
             @cell{ The sampling frequency in Hz }
          @endrow
          @startrow
             @cell{ UnsignedS\, UnsignedM N  }
             @cell{ I }
             @cell{ The number of samples }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array of results describing the analyzed array }
          @endrow
        @endtable

        @par Description

        This routine returns an array of results, describing a sine
        wave that best fits through the Array data. For multi-site
        arrays each site is evaluated independently of the others and
        the result is multi-site.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array  }
             @cell{ A floating-point array containing sinewave data }
          @endrow
          @startrow
             @cell{ Ft  }
             @cell{ The expected tone frequency in Hz }
          @endrow
          @startrow
             @cell{ Fs  }
             @cell{ The sampling frequency in Hz }
          @endrow
          @startrow
             @cell{ N  }
             @cell{ The number of samples }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The results array contains:
                     - results[0] - waveform amplitude
                     - results[1] - waveform phase in radians
                     - results[2] - waveform DC offset
                     }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(1024);
        FloatM1D BestFit = MATH.BestFitSine(InArr, 10kHz, 1MHz, 1024);
        FloatM Amplitude = BestFit[0];
        @endcode
        @par See also
        - BestFitLine() - Performs a line-fitting on the input data.
        */

				static FloatS1D        BestFitSine( const FloatS1D& Array, const FloatS& Ft, const FloatS& Fs, const UnsignedS& N );
				/** See @ref BestFitSine() */
				static FloatM1D        BestFitSine( const FloatM1D& Array, const FloatM& Ft, const FloatM& Fs, const UnsignedM& N );
			/** @} BestFit */

				/** @addtogroup ARITH
				@{
				@ingroup MATHAPIs
				*/
				/**
				@par Synopsis
                
				- Sum = MATH.Sum(Array);
                
				@starttable
					@startrow
						 @header{ Arguments }
						 @header{ In/Out }
						 @header{ Acceptable Values }
					@endrow
					@startrow
						 @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
									IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
									UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
									FloatS2D\, FloatS3D\, FloatM1D\, FloatM2D\, FloatM3D Array  }
						 @cell{ I }
						 @cell{ A floating-point or integer array }
					@endrow
					@startrow
						 @cell{ Return }
						 @emptycell
						 @emptycell
					@endrow
					@startrow
						 @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
						 @cell{ O }
						 @cell{ The sum of the array elements for each site (if applicable) }
					@endrow
				@endtable

				@par Description
                
				This routine returns the sum of the elements of an array. For
				multi-site arrays each site is evaluated independently of the others and the
				result is multi-site.
				
				@starttable
					@startrow
						 @header{ Argument }
						 @header{ Description }
					@endrow
					@startrow
						 @cell{ Array }
						 @cell{ A floating-point or integer array }
					@endrow
					@startrow
						 @cell{ Return }
						 @cell{ The sum of the array elements for each site (if applicable) }
					@endrow
				@endtable
				@par Context
				Not context dependent.
				@par Restrictions
				No restrictions apply.
				@par Errors
				None
				@par Examples
				@code
				FloatM1D InArr(10);
				FloatM Sum = MATH.Sum(InArr);
				@endcode
				@par See also
	            - @ref UTL_VP::Sum() "VP.Sum()" - Sum with array stepping
			    - Average() - Returns the average of array elements.
				- SumOfSquares() - Returns the sum of squares of array elements.
				*/

        static IntS            Sum (const IntS1D& Array);
        /** See @ref Sum() */
        static IntS            Sum (const IntS2D& Array);
        /** See @ref Sum() */
        static IntS            Sum (const IntS3D& Array);
        /** See @ref Sum() */
        static IntM            Sum (const IntM1D& Array);
        /** See @ref Sum() */
        static IntM            Sum (const IntM2D& Array);
        /** See @ref Sum() */
        static IntM            Sum (const IntM3D& Array);
        /** See @ref Sum() */
        static UnsignedS       Sum (const UnsignedS1D& Array);
        /** See @ref Sum() */
        static UnsignedS       Sum (const UnsignedS2D& Array);
        /** See @ref Sum() */
        static UnsignedS       Sum (const UnsignedS3D& Array);
        /** See @ref Sum() */
        static UnsignedM       Sum (const UnsignedM1D& Array);
        /** See @ref Sum() */
        static UnsignedM       Sum (const UnsignedM2D& Array);
        /** See @ref Sum() */
        static UnsignedM       Sum (const UnsignedM3D& Array);
        /** See @ref Sum() */
        static FloatS          Sum (const FloatS1D& Array);
        /** See @ref Sum() */
        static FloatS          Sum (const FloatS2D& Array);
        /** See @ref Sum() */
        static FloatS          Sum (const FloatS3D& Array);
        /** See @ref Sum() */
        static FloatM          Sum (const FloatM1D& Array);
        /** See @ref Sum() */
        static FloatM          Sum (const FloatM2D& Array);
        /** See @ref Sum() */
        static FloatM          Sum (const FloatM3D& Array);

        /**
        @par Synopsis

        - Sum = MATH.SumOfSquares(Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
                  IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
                  UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
                  FloatS2D\, FloatS3D\, FloatM1D\, FloatM2D\, FloatM3D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The sum the squares of the array elements for each site (if applicable) }
          @endrow
        @endtable

        @par Description

        This routine returns the sum of the squares of the elements of
        an array. For multi-site arrays each site is evaluated independently of the
        others and the result is multi-site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The sum the squares of the array elements for each 
                     site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM Sum = MATH.SumOfSquares(InArr);
        @endcode
        @par See also
        - @ref UTL_VP::Sumsq() "VP.Sumsq()" - Sum of squares with array stepping
        - Sum() - Returns the sum of array elements.
        - RMS() - returns the RMS of the elements
        */

        static IntS            SumOfSquares (const IntS1D& Array);
        /** See @ref SumOfSquares() */
        static IntS            SumOfSquares (const IntS2D& Array);
        /** See @ref SumOfSquares() */
        static IntS            SumOfSquares (const IntS3D& Array);
        /** See @ref SumOfSquares() */
        static IntM            SumOfSquares (const IntM1D& Array);
        /** See @ref SumOfSquares() */
        static IntM            SumOfSquares (const IntM2D& Array);
        /** See @ref SumOfSquares() */
        static IntM            SumOfSquares (const IntM3D& Array);
        /** See @ref SumOfSquares() */
        static UnsignedS       SumOfSquares (const UnsignedS1D& Array);
        /** See @ref SumOfSquares() */
        static UnsignedS       SumOfSquares (const UnsignedS2D& Array);
        /** See @ref SumOfSquares() */
        static UnsignedS       SumOfSquares (const UnsignedS3D& Array);
        /** See @ref SumOfSquares() */
        static UnsignedM       SumOfSquares (const UnsignedM1D& Array);
        /** See @ref SumOfSquares() */
        static UnsignedM       SumOfSquares (const UnsignedM2D& Array);
        /** See @ref SumOfSquares() */
        static UnsignedM       SumOfSquares (const UnsignedM3D& Array);
        /** See @ref SumOfSquares() */
        static FloatS          SumOfSquares (const FloatS1D& Array);
        /** See @ref SumOfSquares() */
        static FloatS          SumOfSquares (const FloatS2D& Array);
        /** See @ref SumOfSquares() */
        static FloatS          SumOfSquares (const FloatS3D& Array);
        /** See @ref SumOfSquares() */
        static FloatM          SumOfSquares (const FloatM1D& Array);
        /** See @ref SumOfSquares() */
        static FloatM          SumOfSquares (const FloatM2D& Array);
        /** See @ref SumOfSquares() */
        static FloatM          SumOfSquares (const FloatM3D& Array);

        /**
        @par Synopsis

        - RMS = MATH.RMS(Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
                  IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
                  UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
                  FloatS2D\, FloatS3D\, FloatM1D\, FloatM2D\, 
                  FloatM3D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The root mean square of the array elements for each 
                     site (if applicable) }
          @endrow
        @endtable

        @par Description

        This routine returns the root mean square of the elements of an
        array. For multi-site arrays each site is evaluated independently of the others
        and the result is multi-site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The root mean square of the array elements for each site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM RMS = MATH.RMS(InArr);
        @endcode
        @par See also
        - SumOfSquares() - Returns the sum of squares of array elements.
        */

        static IntS            RMS (const IntS1D& Array);
        /** See @ref RMS() */
        static IntS            RMS (const IntS2D& Array);
        /** See @ref RMS() */
        static IntS            RMS (const IntS3D& Array);
        /** See @ref RMS() */
        static IntM            RMS (const IntM1D& Array);
        /** See @ref RMS() */
        static IntM            RMS (const IntM2D& Array);
        /** See @ref RMS() */
        static IntM            RMS (const IntM3D& Array);
        /** See @ref RMS() */
        static UnsignedS       RMS (const UnsignedS1D& Array);
        /** See @ref RMS() */
        static UnsignedS       RMS (const UnsignedS2D& Array);
        /** See @ref RMS() */
        static UnsignedS       RMS (const UnsignedS3D& Array);
        /** See @ref RMS() */
        static UnsignedM       RMS (const UnsignedM1D& Array);
        /** See @ref RMS() */
        static UnsignedM       RMS (const UnsignedM2D& Array);
        /** See @ref RMS() */
        static UnsignedM       RMS (const UnsignedM3D& Array);
        /** See @ref RMS() */
        static FloatS          RMS (const FloatS1D& Array);
        /** See @ref RMS() */
        static FloatS          RMS (const FloatS2D& Array);
        /** See @ref RMS() */
        static FloatS          RMS (const FloatS3D& Array);
        /** See @ref RMS() */
        static FloatM          RMS (const FloatM1D& Array);
        /** See @ref RMS() */
        static FloatM          RMS (const FloatM2D& Array);
        /** See @ref RMS() */
        static FloatM          RMS (const FloatM3D& Array);

        /**
        @par Synopsis

        - Sigma = MATH.Sigma(Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntS2D\, IntS3D\, IntM1D\, IntM2D\, 
                  IntM3D\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, 
                  UnsignedM1D\, UnsignedM2D\, UnsignedM3D\, FloatS1D\, 
                  FloatS2D\, FloatS3D\, FloatM1D\, FloatM2D\, FloatM3D Array  }
             @cell{ I }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntM\, UnsignedS\, UnsignedM\, FloatS\, FloatM }
             @cell{ O }
             @cell{ The standard deviation of the array elements for 
                     each site (if applicable) }
          @endrow
        @endtable

        @par Description

        This routine returns the standard deviation of the elements of
        an array. For multi-site arrays each site is evaluated independently of the
        others and the result is multi-site.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A floating-point or integer array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The standard deviation of the array elements for 
                     each site (if applicable) }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatM1D InArr(10);
        FloatM Sigma = MATH.Sigma(InArr);
        @endcode
        @par See also
        - RMS() - Returns the root mean square of array elements.
        - @ref UTL_VP::Sigma() "VP.Sigma()" - Sigma with array stepping
        */

        static IntS            Sigma (const IntS1D& Array);
        /** See @ref Sigma() */
        static IntS            Sigma (const IntS2D& Array);
        /** See @ref Sigma() */
        static IntS            Sigma (const IntS3D& Array);
        /** See @ref Sigma() */
        static IntM            Sigma (const IntM1D& Array);
        /** See @ref Sigma() */
        static IntM            Sigma (const IntM2D& Array);
        /** See @ref Sigma() */
        static IntM            Sigma (const IntM3D& Array);
        /** See @ref Sigma() */
        static UnsignedS       Sigma (const UnsignedS1D& Array);
        /** See @ref Sigma() */
        static UnsignedS       Sigma (const UnsignedS2D& Array);
        /** See @ref Sigma() */
        static UnsignedS       Sigma (const UnsignedS3D& Array);
        /** See @ref Sigma() */
        static UnsignedM       Sigma (const UnsignedM1D& Array);
        /** See @ref Sigma() */
        static UnsignedM       Sigma (const UnsignedM2D& Array);
        /** See @ref Sigma() */
        static UnsignedM       Sigma (const UnsignedM3D& Array);
        /** See @ref Sigma() */
        static FloatS          Sigma (const FloatS1D& Array);
        /** See @ref Sigma() */
        static FloatS          Sigma (const FloatS2D& Array);
        /** See @ref Sigma() */
        static FloatS          Sigma (const FloatS3D& Array);
        /** See @ref Sigma() */
        static FloatM          Sigma (const FloatM1D& Array);
        /** See @ref Sigma() */
        static FloatM          Sigma (const FloatM2D& Array);
        /** See @ref Sigma() */
        static FloatM          Sigma (const FloatM3D& Array);

        /**
        @par Synopsis
        
        - Result = MATH.Rnd();
        
        @starttable
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ FloatS  }
             @cell{ O }
             @cell{ A pseudorandom value greater or equal to zero and 
                     less than 1 }
          @endrow
        @endtable

        @par Description

        This routine returns a pseudorandom floating-point value.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A pseudorandom value greater or equal to zero and less than 1 }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        FloatS Value = MATH.Rnd();
        @endcode
        @par See also
        - Randomize() - Seeds the random value generator.
        */
        static FloatS          Rnd ();
        /** @} */
        /** @addtogroup GENERATE
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - Result = MATH.Rnd(Value);
        
        @starttable
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatM\, 
                  FloatM1D\, FloatM2D  }
             @cell{ I }
             @cell{ Array to be filled with random values }
          @endrow
          @startrow
             @header{ Return }
             @header{ In/Out }
             @header{ Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatM\, 
                  FloatM1D\, FloatM2D  }
             @cell{ O }
             @cell{ An array of pseudo-random value greater or equal to zero and 
                     less than 1 }
          @endrow
        @endtable

        @par Description

        This routine generates an array of pseudo-random floating-point values.
        The routine gets the number of array elements to return from the 
        size of the input array (normally the input and output are the same array).

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A pseudorandom value greater or equal to zero and less than 1 }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
FloatS1D RndValues(45);
RndValues = MATH.Rnd(RndValues);
        @endcode
        @par See also
        - Randomize() - Seeds the random value generator.
        */
        static FloatS          Rnd (const FloatS& Value);
        /** See @ref Rnd(const FloatS&) */
        static FloatS1D        Rnd (const FloatS1D& Value);
        /** See @ref Rnd(const FloatS&) */
        static FloatS2D        Rnd (const FloatS2D& Value);
        //static FloatS3D        Rnd (const FloatS3D& Value);
        /** See @ref Rnd(const FloatS&) */
        static FloatM          Rnd (const FloatM& Value);
        /** See @ref Rnd(const FloatS&) */
        static FloatM1D        Rnd (const FloatM1D& Value);
        /** See @ref Rnd(const FloatS&) */
        static FloatM2D        Rnd (const FloatM2D& Value);
        //static FloatM3D        Rnd (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref Rnd() */
        static double          Rnd (double Value);
        // End.

        /** @} */
        /** @addtogroup ARITH
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis

        - MATH.Randomize(Seed);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS Seed  }
             @cell{ I }
             @cell{ An integer value }
          @endrow
        @endtable

        @par Description

        This routine seeds the random value generator with an integer number.
        If zero is passed, the seed will be obtained from the system clock, otherwise
        the repeatability of the pseudorandom numbers for a given seed 
        is guaranteed. Rnd()
        should be used to obtain a pseudorandom value.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Seed }
             @cell{ An integer value for seeding the random value 
                     generator. If zero is passed\, the actual seed 
                     will be obtained from the system clock. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        None
        @par Examples
        @code
        MATH.Randomize(0);
        FloatS RandomValue = MATH.Rnd();
        @endcode
        @par See also
        - Rnd() - Returns a pseudorandom value.
        */
        static void            Randomize (const IntS Seed);
	    /** @} ARITH */

        /** @addtogroup GENERATE
        @{
        @ingroup MATHAPIs
        */

        /**
        @par Synopsis
        
        - RampArray = MATH.GenerateRamp(NumberOfSamples, StartValue, EndValue);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ Any unsigned integer such that NumberOfSamples is at least 2. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM StartValue }
             @cell{ I }
             @cell{ Any Float }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM EndValue }
             @cell{ I }
             @cell{ Any Float }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  }
             @cell{ O }
             @cell{ A floating-point array containing the ramp waveform }
          @endrow
        @endtable

        @par Description

        This function returns an array of values that represents a
        ramp.
        For a multisite array: @newline
        RampArray[SITE][n] = StartValue[SITE] + (n*(EndValue[SITE]-StartValue[SITE]))/(NumberOfSamples-1)

        NumberOfSamples is site-less (single-valued).
        StartValue and EndValue are single values or multi-site values.
        The output is a one-dimensional array. For multi-site inputs,
        each site is evaluated independently of the others and the result is a
        multi-site one-dimensional array.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ The number of samples to generate in the output array. }
          @endrow
          @startrow
             @cell{ StartValue }
             @cell{ The value of the first sample to generate in the output array }
          @endrow
          @startrow
             @cell{ EndValue }
             @cell{ The value of the last sample to generate in the output array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array of floats that represents the ramp 
                     specified by the input arguments. }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid NumberOfSamples has been
        passed.

        @par Examples
        
        @code
UnsignedS NumSamples;
FloatM NegFullScale;
FloatM PosFullScale;
// Insert code that sets NumSamples, NegFullScale and PosFullScale
FloatM1D Ramp2 = MATH.GenerateRamp(NumSamples, NegFullScale, PosFullScale);
        @endcode
                
        @par See also
                
        - GenerateTriangle() - Generates a triangle waveform.
        - @ref UTL_VP::GenerateRamp() "VP.GenerateRamp()" - generate ramp with a step increment argument
        */
        static FloatS1D        GenerateRamp(const UnsignedS& NumberOfSamples,const FloatS& StartValue,const FloatS& EndValue);

        /** See @ref GenerateRamp() */
        static FloatM1D        GenerateRamp(const UnsignedS& NumberOfSamples,const FloatM& StartValue,const FloatM& EndValue);

        /**
        @par Synopsis
        
        - TriangleArray = MATH.GenerateTriangle(NumberOfSamples, StartValue, PeakValue, PeakSample);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ Any unsigned integer such that NumberOfSamples is at least 3. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM StartValue }
             @cell{ I }
             @cell{ Any Float }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM PeakValue }
             @cell{ I }
             @cell{ Any Float }
          @endrow
          @startrow
             @cell{ UnsignedS\, UnsignedM PeakSample }
             @cell{ I }
             @cell{ PeakSample must be not less than 1 and not greater than NumberOfSamples-2 }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  }
             @cell{ O }
             @cell{ A floating-point array containing the triangle waveform }
          @endrow
        @endtable
        @par Description

        This function returns an array of values that represents a triangle.
        For a multisite array, for values of the index n between 0 and PeakSample: @newline
        	TriangleArray[SITE][n] = StartValue[SITE] + (n*( PeakValue[SITE]-StartValue[SITE]))/( PeakSample[SITE])  @newline
        For values of the index n greater than PeakSample:  @newline
        	TriangleArray[SITE][n] = PeakValue[SITE] + ((n- PeakSample[SITE])*( StartValue[SITE]-PeakValue[SITE]))/( NumberOfSamples-PeakSample[SITE]-1) @newline 
        The inputs are values or multi-site values. The output is a
        one-dimensional array. For multi-site inputs, each site is evaluated
        independently of the others and the result is a multi-site one-dimensional
        array.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ The number of samples to generate in the output array }
          @endrow
          @startrow
             @cell{ StartValue }
             @cell{ The value of the first sample to generate in the output array }
          @endrow
          @startrow
             @cell{ PeakValue }
             @cell{ The value of the apex of the triangle waveform }
          @endrow
          @startrow
             @cell{ PeakSample }
             @cell{ The index of the element of the output array that holds PeakValue }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array of floats that represents the triangle specified by the input arguments }
          @endrow
        @endtable

        @par Context

        Not context dependent.

        @par Restrictions

        No restrictions apply.

        @par Errors
        
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid NumberOfSamples or
        PeakSample has been passed.
        
        @par Examples
        
        @code
FloatS1D Triangle1 = MATH.GenerateTriangle(1024, 0.0, 10.0, 512);
UnsignedS SampleCount;
FloatM StartValue;
FloatM PeakValue;
FloatM PeakSample;
// Insert code to set SampleCount, StartValue, PeakValue and
// PeakSample
FloatM1D Triangle2 = MATH.GenerateTriangle (SampleCount, StartValue, PeakValue, PeakSample);
        @endcode
                
        @par See also
                
        - GenerateRamp() - Generates a ramp waveform.
        */

        static FloatS1D        GenerateTriangle(const UnsignedS& NumberOfSamples,const FloatS& StartValue,
                                                const FloatS& PeakValue,const UnsignedS& PeakSample);
        /** See @ref GenerateTriangle() */
        static FloatM1D        GenerateTriangle(const UnsignedS& NumberOfSamples,const FloatM& StartValue,
                                                        const FloatM& PeakValue,const UnsignedM& PeakSample);
	    /** @} GENERATE */

        /** @addtogroup FREQ
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - Result = MATH.ComplexFFT(InputArray);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array. The length of this array 
                     is the same as the length of the input array. }
          @endrow
        @endtable

        @par Description

        This built-in function calculates the complex Fourier transform
        of the time-domain input array.
        @newline
        The function considers consecutive pairs of elements in the
        input array to be the real and imaginary parts of the complex numbers.
        The result of this function is not normalized. That is, applying
        the MATH.InverseComplexFFT function to the result of this function will give
        the original array with each data element multiplied by the length of the
        array.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ A one-dimensional floating-point array which 
                     contains the complex time-domain data. 
                     Example: FloatS1D InputArray[1024]; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the complex frequency spectrum of the 
                     input data. The length of this array is the same 
                     as the length of the input array. }
          @endrow
        @endtable
        @note The sine component is inverted. A pure sine wave will
        return a sine amplitude of -1.
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D ComplexTimeData(1024);
        FloatS1D ComplexFrequencyData = MATH.ComplexFFT(ComplexTimeData);
        @endcode
        @par See also
        - InverseComplexFFT() - calculates the inverse complex Fourier 
                transform of the frequency-domain input array.
        - FFT() - calculates the Fourier transform of the time-domain 
                input array.
        - ComplexMultiply() - complex multiply
        - ComplexDivide() - complex divide
        */
        static FloatS1D        ComplexFFT(const FloatS1D &Array);

        /** See @ref ComplexFFT() */
        static FloatM1D        ComplexFFT(const FloatM1D &Array);

        /**
        @par Synopsis
        
        - Results = MATH.InverseComplexFFT(InputArray);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array. The length of this array is 
                     the same as the length of the input array. }
          @endrow
        @endtable

        @par Description

        This built-in function calculates the inverse complex Fourier
        transform of the frequency-domain input array.
        @newline
        The function considers consecutive pairs of elements in the
        input array to be the real and imaginary parts of the complex numbers.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ A one-dimensional floating-point array which 
                     contains the frequency-domain complex data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the complex time-domain result. The 
                     length of this array is the same as the length of 
                     the input array. }
          @endrow
        @endtable

        @note The sine component is inverted. A sine amplitude of -1
        will return a pure sine wave of amplitude 1.

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D ComplexFrequencyData(1024);
        FloatS1D ComplexTimeData = MATH.InverseComplexFFT(ComplexFrequencyData);
        @endcode
        @par See also
        - ComplexFFT() - calculates the complex Fourier transform of the time-domain input array.
        - ComplexMultiply() - complex multiply
        - ComplexDivide() - complex divide
        */
        static FloatS1D        InverseComplexFFT(const FloatS1D &Array);

        /** See @ref InverseComplexFFT() */
        static FloatM1D        InverseComplexFFT(const FloatM1D &Array);

        /**
        @par Synopsis
        
        - Result = MATH.FFT(InputArray);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array. The length of this array is 
                     the same as the length of the input array. }
          @endrow
        @endtable

        @par Description

        This built-in function calculates the Fourier transform of the
        time-domain input array.
        @newline
        The first value in the result array is the DC component of the
        input signal. The second value is the cosine component at the
        highest frequency (half the sampling rate, that is, Fs/2).
        Other values are in cosine, sine order of multiple of the
        fundamental analysis frequency (the Fourier Frequency, Ff).
        @newline
        The result of this function is not normalized. That is, applying
        the MATH.InverseComplexFFT function to the result of this
        function will give the original array with each data element
        multiplied by the length of the array.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ A one-dimensional floating-point array which 
                     contains the time-domain data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the frequency spectrum of the input data.
                      The length of this array is the same as the length
                      of the input array. The first value in the result
                      array is the DC component of the input signal. 
                     The second value is the cosine component at the 
                     highest frequency (half the sampling rate\, that 
                     is\, Fs/2). Other values are in cosine\, sine 
                     order of multiple of the fundamental analysis 
                     frequency (the Fourier Frequency\, Ff). }
          @endrow
        @endtable

        @note The sine component is inverted. A pure sine wave will 
        return a sine amplitude of -1. 
                
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D TimeData(1024);
        FloatS1D FrequencyData = MATH.FFT(TimeData);
        @endcode
        @par See also
        - @ref UTL_VP::FFT() "VP.FFT()" - FFT with array stepping
        - InverseFFT() - calculates the inverse Fourier transform of 
                the frequency-domain input array.
        - ComplexFFT() - calculates the complex Fourier transform of 
                the time-domain input array.
        */
        static FloatS1D        FFT(const FloatS1D &Array);

        /** See @ref FFT() */
        static FloatM1D        FFT(const FloatM1D &Array);

        /**
        @par Synopsis
        
        - Results = MATH.InverseFFT(InputArray);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array. The length of this array is 
                     the same as the length of the input array. }
          @endrow
        @endtable

        @par Description

        This built-in function calculates the inverse Fourier transform
        of the frequency-domain input array.
        @newline
        When the input values are in the order
        which is output by the built-in FFT function, the output values are in time
        series order.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ A one-dimensional floating-point array which 
                     contains the frequency-domain data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the time-domain result. The length of 
                     this array is the same as the length of the input 
                     array. }
          @endrow
        @endtable

        @note The sine component is inverted. A sine amplitude of -1 
        will return a pure sine wave of amplitude 1.
        
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D FrequencyData(1024);
        FloatS1D TimeData = MATH.InverseFFT(FrequencyData);
        @endcode
        @par See also
        - @ref UTL_VP::InverseFFT() "VP.InverseFFT()" - InverseFFT with array stepping
        - FFT() - calculates the Fourier transform of the time-domain input array.
        */

        static FloatS1D        InverseFFT(const FloatS1D &Array);

        /** See @ref InverseFFT() */
        static FloatM1D        InverseFFT(const FloatM1D &Array);

        /**
        @par Synopsis

        - Results = MATH.MagFFT(InputArray);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array. The length of this array 
                     is one more than half of the length of the input 
                     array. }
          @endrow
        @endtable

        @par Description

        This built-in function calculates the amplitude spectrum of the
        input signal.
        @newline
        The first element of the result is the absolute value of the DC
        component of the input signal. Subsequent values are the amplitudes (the square
        root of the sum of squares of the cosine and sine components) of the
        fundamental analysis frequency and its harmonics, ordered by frequency.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ A one-dimensional floating-point array which 
                     contains time-domain data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the amplitude spectrum of the input 
                     array. The first element of the result is the 
                     absolute value of the DC component of the input 
                     signal. Subsequent values are the amplitudes (the 
                     square root of the sum of squares of the cosine 
                     and sine components) of the fundamental analysis 
                     frequency and its harmonics\, ordered by frequency. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of 
                  memory.
        @par Examples
        @code
        FloatS1D TimeData(1024);
        FloatS1D FrequencyData = MATH.MagFFT(TimeData);
        @endcode
        @par See also
        - FFT() - calculates the Fourier transform of the time-domain input array.
        - PowerFFT() - calculates the power spectrum of the input signal.
        */

        static FloatS1D        MagFFT(const FloatS1D &Array);

        /** See @ref MagFFT() */
        static FloatM1D        MagFFT(const FloatM1D &Array);

        /**
        @par Synopsis

        - Results = MATH.PowerFFT(InputArray);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array. The length of this array 
                     is one more than half of the length of the input 
                     array. }
          @endrow
        @endtable

        @par Description

        This built-in function calculates the power spectrum of the
        input signal.
        @newline
        The first element of the result is the square of the absolute
        value of the DC component of the input signal. Subsequent values are the
        squares of the amplitudes (power content into a 1 Ohm load) of the fundamental
        analysis frequency and its harmonics, on order of frequency. The result
        returned is the sum of squares of the cosine and sine components, not the
        square root.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ A one-dimensional floating-point array which 
                     contains time-domain data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the power spectrum of the input array. 
                     The first element of the result is the square of 
                     the absolute value of the DC component of the 
                     input signal. Subsequent values are the squares 
                     of the amplitudes (power content into a 1Ohm load) 
                     of the fundamental analysis frequency and its 
                     harmonics\, on order of frequency. The result 
                     returned is the sum of squares of the cosine and 
                     sine components\, not the square root. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D TimeData(1024);
        FloatS1D FrequencyData = MATH.PowerFFT(TimeData);
        @endcode
        @par See also
        - FFT() - calculates the Fourier transform of the time-domain input array.
        - MagFFT() - calculates the amplitude spectrum of the input signal.
        */

        static FloatS1D        PowerFFT(const FloatS1D &Array);

        /** See @ref PowerFFT() */
        static FloatM1D        PowerFFT(const FloatM1D &Array);

        static FloatS1D        ComplexPowerFFT(const FloatS1D &Array);

        static FloatM1D        ComplexPowerFFT(const FloatM1D &Array);


        /**
        @par Synopsis
        
        - Results = MATH.FVM(InputData, Harmonic);
        - MATH.FVM(InputData, Harmonic, Cosine, Sine);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputData }
             @cell{ I }
             @cell{ An array containing the input time-domain signal. }
          @endrow
          @startrow
             @cell{ UnsignedS Harmonic }
             @cell{ I }
             @cell{ Which spectral bin to measure. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatMD Cosine }
             @cell{ O }
             @cell{ Returned cosine amplitude. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Sine }
             @cell{ O }
             @cell{ Returned sine amplitude. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ An array of two elements. }
          @endrow
        @endtable

        @par Description

        The FVM (Fourier Voltmeter) built-in function returns two
        elements which contain the cosine and sine amplitude terms of
        the specified harmonic of the Fourier frequency of the input
        time-domain signal. This harmonic is also referred to as the
        spectral bin. The Fourier frequency is the sample rate divided
        by the number of samples. 
        
        In the set of sample clock coherent time-domain sample data,
        the Fourier frequency is 1/N where N is the number of
        non-repeated samples in the sample set. The spectral bin
        harmonic is often referred to as M, or M/N in the sample set.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputData }
             @cell{ A one-dimensional floating-point array which 
                     contains the time-domain data. }
          @endrow
          @startrow
             @cell{ Harmonic }
             @cell{ An integer which specifies which harmonic of the 
                    Fourier frequency (spectral bin) to measure. }
          @endrow
          @startrow
             @cell{ Cosine }
             @cell{ This will contain the cosine amplitude terms of 
                     the specified spectral bin of the input time-domain 
                     signal. }
          @endrow
          @startrow
             @cell{ Sine }
             @cell{ This will contain the sine amplitude terms of the 
                     specified spectral bin of the input time-domain signal. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A two-element floating-point array containing the 
                     cosine and sine amplitude terms of the specified 
                     spectral bin of the input time-domain signal. }
          @endrow
        @endtable

        @note The sine component is inverted. A pure sine wave will
        return a sine amplitude of -1.

        @par Context

        Not context dependent.
        @par Restrictions

        No restrictions apply.

        @par Errors

        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.

        @par Examples
        
        @code
        FloatS1D TimeData(1024);
        FloatS1D Results = MATH.FVM(TimeData, 2);
        @endcode
                
        @par See also
                
        - DFTHarmonics() - extracts the magnitude of a particular 
                frequency, its components, and its harmonics from the 
                time-domain input signal.
        */

        static FloatS1D        FVM(const FloatS1D &Array, const UnsignedS &Harmonic);
        /** See @ref FVM() */
        static FloatM1D        FVM(const FloatM1D &Array, const UnsignedS &Harmonic);
        /** See @ref FVM() */
        static void            FVM(const FloatS1D &Array, const UnsignedS &Harmonic, FloatSRef Cosine, FloatSRef Sine);
        /** See @ref FVM() */
        static void            FVM(const FloatM1D &Array, const UnsignedS &Harmonic, FloatMRef Cosine, FloatMRef Sine);

        /**
        @par Synopsis
        
        - Result = MATH.DFTHarmonics(InputArray, SignalFrequency, SamplingFrequency, NumHarmonics);
        - Result = MATH.DFTHarmonics(InputArray, SignalFrequency, SamplingFrequency, NumHarmonics, SignalRMS, NonHarmonicRMS, DcVoltage);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ Time domain signal data. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, UnsignedS\, UnsignedM SignalFrequency }
             @cell{ I }
             @cell{ The signal frequency (the test tone F<sub>t</sub>) }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM\, UnsignedS\, UnsignedM SamplingFrequency }
             @cell{ I }
             @cell{ The sampling frequency. }
          @endrow
          @startrow
             @cell{ IntS\, UnsignedS NumHarmonics }
             @cell{ I }
             @cell{ The number of harmonics to return. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM SignalRms }
             @cell{ O }
             @cell{ Total signal RMS x square root of 2. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM NonHarmonicRms }
             @cell{ O }
             @cell{ Non-harmonic RMS x square root of 2. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM DcVoltage }
             @cell{ O }
             @cell{ D.C. Voltage. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ The calculated harmonics. The length of this array is NumHarmonics * 3. }
          @endrow
        @endtable

        @par Description

        This built-in function extracts the magnitude of a particular
        frequency, its components, and its harmonics from the time-domain input signal.
        The function also returns some basic information about the overall signal.
        If the actual frequencies SignalFrequency and SamplingFrequency are not whole numbers,
        the ratio of SignalFrequency/SamplingFrequency can usually be reduced to a fraction M/N.
        The whole numbers M and N can be used in the function call, which is interested in the ratio of 
        SignalFrequency to SamplingFrequency, not the actual numbers.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ An array which contains the time-domain data. }
          @endrow
          @startrow
             @cell{ SignalFrequency }
             @cell{ The input signal frequency (the test tone 
                     F<sub>t</sub>). }
          @endrow
          @startrow
             @cell{ SamplingFrequency }
             @cell{ The sampling frequency of the input signal. }
          @endrow
          @startrow
             @cell{ NumHarmonics }
             @cell{ The number of harmonics of the test tone 
                     (F<sub>t</sub>) to be calculated. }
          @endrow
          @startrow
             @cell{ SignalRms }
             @cell{ This will contain the total signal RMS x square root of 2. }
          @endrow
          @startrow
             @cell{ NonHarmonicRms }
             @cell{ This will contain the non-harmonic RMS x square root of 2. }
          @endrow
          @startrow
             @cell{ DcVoltage }
             @cell{ This will contain the D.C. voltage of the input signal. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell
                The first version of the function returns an array 
                     which contains the harmonic information as follows:
                - Return[0] - total signal RMS x square root of 2
                - Return[1] - non-harmonic RMS x square root of 2
                - Return[2] - D.C. voltage of the input signal
                - Return[3] - peak amplitude of 1<sup>st</sup> harmonic of the test tone (F<sub>t</sub>)
                - Return[4] - peak amplitude sine of 1<sup>st</sup> harmonic
                - Return[5] - peak amplitude cosine of 1<sup>st</sup> harmonic
                - Return[6] - peak amplitude of 2<sup>nd</sup> harmonic of the test tone (F<sub>t</sub>)
                - Return[7] - peak amplitude sine of 2<sup>nd</sup> harmonic
                - Return[8] - peak amplitude cosine of 2<sup>nd</sup> harmonic
                - Return[9] - peak amplitude of 3<sup>rd</sup> harmonic of the test tone (F<sub>t</sub>)
                - Return[10] - peak amplitude sine of 3<sup>rd</sup> harmonic
                - Return[11] - peak amplitude cosine of 3<sup>rd</sup> harmonic Etc.

                The second version of the function returns a simpler 
                array which contains the harmonic information as follows:
                - Return[0] - peak amplitude of 1<sup>st</sup> harmonic of the test tone (F<sub>t</sub>)
                - Return[1] - peak amplitude sine of 1<sup>st</sup> harmonic
                - Return[2] - peak amplitude cosine of 1<sup>st</sup> harmonic
                - Return[3] - peak amplitude of 2<sup>nd</sup> harmonic of the test tone (F<sub>t</sub>)
                - Return[4] - peak amplitude sine of 2<sup>nd</sup> harmonic
                - Return[5] - peak amplitude cosine of 2<sup>nd</sup> harmonic
                - Return[6] - peak amplitude of 3<sup>rd</sup> harmonic of the test tone (F<sub>t</sub>)
                - Return[7] - peak amplitude sine of 3<sup>rd</sup> harmonic
                - Return[8] - peak amplitude cosine of 3<sup>rd</sup> harmonic Etc.
             @endcell
          @endrow
        @endtable
        @note The sine component is inverted. A pure sine wave will
        return a sine amplitude of -1.
        
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
FloatS1D TimeData(1024);
FloatS SignalRms;
FloatS NonHarmonicRms;
FloatS DcVoltage;
FloatS1D Harmonics = MATH.DFTHarmonics(TimeData, FloatS(1000), FloatS(20000), IntS(3), SignalRms, NonHarmonicRms, DcVoltage);
        @endcode
        @par See also
        - FFT() - calculates the Fourier transform of the time-domain input array.
        */

        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const IntS &NumHarmonics);
        /** See @ref DFTHarmonics() */
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const UnsignedS &NumHarmonics);
        /** See @ref DFTHarmonics() */
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const IntS &NumHarmonics);
        /** See @ref DFTHarmonics() */
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const UnsignedS &NumHarmonics);
        /** See @ref DFTHarmonics() */
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const IntS &NumHarmonics, FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage);
        /** See @ref DFTHarmonics() */
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const UnsignedS &NumHarmonics, FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage);
        /** See @ref DFTHarmonics() */
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const IntS &NumHarmonics, FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage);
        /** See @ref DFTHarmonics() */
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const UnsignedS &NumHarmonics, FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage);
        /** See @ref DFTHarmonics() */
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const UnsignedS &SignalFrequency, const UnsignedS &SamplingFrequency, const UnsignedS &NumHarmonics);
        /** See @ref DFTHarmonics() */
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const UnsignedS &SignalFrequency, const UnsignedS &SamplingFrequency, const UnsignedS &NumHarmonics, FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage);
        /** See @ref DFTHarmonics() */
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const UnsignedM &SignalFrequency, const UnsignedM &SamplingFrequency, const UnsignedS &NumHarmonics);
        /** See @ref DFTHarmonics() */
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const UnsignedM &SignalFrequency, const UnsignedM &SamplingFrequency, const UnsignedS &NumHarmonics, FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage);

        /** @} FREQ */
        
        /** @addtogroup GENERATE
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - SineArray = MATH.SineBin(NumberOfSamples, PeakAmplitude, Bin);
        - SineArray = MATH.SineBin(NumberOfSamples, PeakAmplitude, Bin, Phase);
        - SineArray = MATH.SineBin(NumberOfSamples, PeakAmplitude, Bin, Phase, DoSinxCorrection);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS\, unsigned NumberOfSamples }
             @cell{ I }
             @cell{ Any UnsignedS sized at least 1. }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatM PeakAmplitude }
             @cell{ I }
             @cell{ Any float such that PeakAmplitude is 0.0 or greater. }
          @endrow
          @startrow
             @cell{ UnsignedS\, unsigned\, UnsignedM Bin }
             @cell{ I }
             @cell{ Any Unsigned such that Bin is at least 1. }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatM Phase }
             @cell{ I }
             @cell{ Any float }
          @endrow
          @startrow
             @cell{ BoolS\, BoolM DoSinxCorrection }
             @cell{ I }
             @cell{ True or false }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  }
             @cell{ O }
             @cell{ The output waveform array }
          @endrow
        @endtable
        @par Description

        This function returns an array of values that represents a sine
        wave. Bin determines the number of sine wave periods represented by the array.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ The number of samples in the output array. }
          @endrow
          @startrow
             @cell{ PeakAmplitude }
             @cell{ The maximum value of the samples in the output array. }
          @endrow
          @startrow
             @cell{ Bin }
             @cell{ The Fourier Frequency harmonic to generate }
          @endrow
          @startrow
             @cell{ Phase }
             @cell{ Optional parameter. The phase offset\, in radians\, 
                     of SineArray. The default is 0.0. }
          @endrow
          @startrow
             @cell{ DoSinxCorrection }
             @cell{ Optional parameter only if Phase is specified. This 
                     Boolean enables or disables sinx / x correction. 
                     Default is false (no correction). }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array of floats that represents the sine wave 
                     specified by the input arguments. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
                  
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid NumberOfSamples,
        PeakAmplitude or Bin has been passed.

        @par Examples
        
        @code
FloatS1D Sine1 = MATH.SineBin(1024, 10.0, 1);
UnsignedS NumSamples, Bin;
FloatM Phase;
FloatM PosFullScale;
BoolM DoSinx;
// Insert code to initialize the parameter variables
FloatM1D Sine2 = MATH.SineBin(NumSamples, PosFullScale, Bin, Phase, DoSinx);
        @endcode

        @par See also

        - GenerateTriangle() - Generates a triangle waveform.
        - GenerateRamp() - Generates a ramp waveform.
        - SineFrequency() - Generates a sine waveform.
        */

        static FloatS1D        SineBin(const UnsignedS& NumberOfSamples,const FloatS& PeakAmplitude,const UnsignedS& Bin,
                                       const FloatS& Phase = 0.0,const BoolS& DoSinxCorrection = false);
        /** See @ref SineBin() */
        static FloatM1D        SineBin(const UnsignedS& NumberOfSamples,const FloatM& PeakAmplitude,const UnsignedM& Bin,
                                       const FloatM& Phase = FloatM(0.0),const BoolM& DoSinxCorrection = BoolM(false));
        /** See @ref SineBin() */
        static FloatS1D        SineBin(unsigned NumberOfSamples,double PeakAmplitude,unsigned Bin,
                                       double Phase = 0, bool DoSinxCorrection = false);
        /**
        @par Synopsis
        
        - SineArray = MATH.SineFrequency(SampleRate, NumberOfSamples, PeakAmplitude, Frequency);
        - SineArray = MATH.SineFrequency(SampleRate, NumberOfSamples, PeakAmplitude, Frequency, Phase);
        - SineArray = MATH.SineFrequency(SampleRate, NumberOfSamples, PeakAmplitude, Frequency, Phase, DoSinxCorrection);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM SampleRate }
             @cell{ I }
             @cell{ Any float such that SampleRate is greater than 0.0. }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ Any unsigned such that NumberOfSamples is at least 1. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM PeakAmplitude }
             @cell{ I }
             @cell{ Any float such that PeakAmplitude is 0.0 or greater. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Frequency }
             @cell{ I }
             @cell{ Any float such that Frequency is 0.0 or greater. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Phase }
             @cell{ I }
             @cell{ Any float }
          @endrow
          @startrow
             @cell{ BoolS\, BoolM DoSinxCorrection }
             @cell{ I }
             @cell{ true or false }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  }
             @cell{ O }
             @cell{ A floating-point array containing the sine waveform }
          @endrow
        @endtable
        @par Description

        This function returns an array of values that represents a sine
        wave.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ SampleRate }
             @cell{ The rate\, in Hz\, at which samples are generated. }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ The number of samples in the output array. }
          @endrow
          @startrow
             @cell{ PeakAmplitude }
             @cell{ The maximum value of the samples in the output array. }
          @endrow
          @startrow
             @cell{ Frequency }
             @cell{ The Frequency\, in Hz\, of the sine wave to generate }
          @endrow
          @startrow
             @cell{ Phase }
             @cell{ Optional parameter. The phase offset\, in radians. 
                     The default is 0.0. }
          @endrow
          @startrow
             @cell{ DoSinxCorrection }
             @cell{ Optional parameter only if Phase is specified. This 
                     Boolean enables or disables sinx / x correction. 
                     Default is false (no correction). }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array of floats that represents the sine wave specified by the input arguments. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors

        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid NumberOfSamples, PeakAmplitude or Frequency has been passed.

        @par Examples
        
        @code
UnsignedS NumSamples = 1024;
FloatM SampleRate = 3MHz, Frequency = 500.88KHz, Phase = 0.;
FloatM PosFullScale = 100mV;
BoolM DoSinx = true;
FloatM1D Sine2 = MATH.SineFrequency(SampleRate, NumSamples, PosFullScale, Frequency, Phase, DoSinx);
        @endcode

        @par See also

        - SineBin() - Generates a sine waveform.
        */

        static FloatS1D        SineFrequency(const FloatS& SampleRate,const UnsignedS& NumberOfSamples,const FloatS& PeakAmplitude,
                                   const FloatS&  Frequency,const FloatS& Phase = 0.0,const BoolS& DoSinxCorrection = false);

        /** See @ref SineFrequency() */
        static FloatM1D        SineFrequency(const FloatM& SampleRate,const UnsignedS& NumberOfSamples,const FloatM& PeakAmplitude,
                                           const FloatM& Frequency,const FloatM& Phase = FloatM(0.0),const BoolM& DoSinxCorrection = BoolM(false));
        /** @} GENERATE */
        
        /** @addtogroup FREQ
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis

        - UpSampledArray = MATH.UpSample(InputArray, SamplingRateRatio, Method);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A 1D floating-point array to up-sample }
          @endrow
          @startrow
             @cell{ UnsignedS SamplingRateRatio }
             @cell{ I }
             @cell{ An unsigned integer such that SamplingRateRatio is at least 1. }
          @endrow
          @startrow
             @cell{ UpSampleTypeS Type }
             @cell{ I }
             @cell{ #UP_SAMPLE_IDEAL #UP_SAMPLE_ZERO_ORDER_HOLD #UP_SAMPLE_ZERO_PAD }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  }
             @cell{ O }
             @cell{ The up-sampled array  }
          @endrow
        @endtable
        @par Description

        This function generates a sequence of samples representing the
        same waveform that is represented in InputArray, but at an integer multiple of
        the InputArray sampling rate.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ This array contains the sample sequence that is to be up-sampled. }
          @endrow
          @startrow
             @cell{ SamplingRateRatio }
             @cell{ This is the factor by which the function increases 
                     the sampling rate in the generated array. 
                     SamplingRateRatio = (UpSampledArray sampling rate)
                      / (InputArray sampling rate). Also\, 
                     SamplingRateRatio = UpSampledArrayLength / InputArrayLength. }
          @endrow
          @startrow
             @cell{ Type }
             @cell{ This function supports three methods of calculating 
                     the element values of the output array. In the 
                     following description\, 
                     N = UpSampledArrayLength / InputArrayLength 
                     and it is assumed that the arrays are zero-based. 
                     Each method maps the nth sample of InputArray to 
                     the (n * N)th sample of the output array. Thus\, 
                     if N=10\, samples 0\, 1\, 2 and 3 of InputArray 
                     map to samples 0\, 10\, 20 and 30 of output array\,
                      respectively. The methods differ in the way that 
                     they determine the values of the remaining samples 
                     of the output array.          
                     - #UP_SAMPLE_IDEAL implements FFT interpolation.
                     - #UP_SAMPLE_ZERO_ORDER_HOLD fills in the gaps in the output 
                     array by duplicating the value of each sample of InputArray 
                     N consecutive times. Thus\, if N=10\, samples 0\, 1\, 2 and 3
                     of InputArray map to samples 0 - 9\, 10 - 19\, 20 - 29 and 3
                     0-39 of the output array\, respectively. A sequence of 
                     2785 in InputArray maps to the sequence: 
                     2222222222777777777788888888885555555555 in the 
                     output array.          
                     - #UP_SAMPLE_ZERO_PAD fills in the gaps in the 
                     output arrays by inserting zeros. Thus\, if N=10\, 
                     a sequence of 2785 in InputArray maps to the 
                     sequence: 2000000000700000000080000000005000000000 
                     in the output array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
          @endrow
          @startrow
             @cell{ UpSampledArray }
             @cell{ This is the generated up-sampled array. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid parameter has been passed.
        @par Examples
        @code
        // This generates an up-sampled sequence, doubling the sample rate by
        // FFT interpolation.
        FloatS1D InputWaveform(1024);
        FloatS1D UpSampledWaveform;
        UpSampledWaveform = MATH.UpSample(InputWaveform, 2, UP_SAMPLE_IDEAL);
        @endcode
        @par See also
        - Decimate() - Decimates a waveform array.
        */

        static FloatS1D        UpSample(const FloatS1D& InputArray,const UnsignedS& SamplingRateRatio,UpSampleTypeS Type);

        /** See @ref UpSample() */
        static FloatM1D        UpSample(const FloatM1D& InputArray,const UnsignedS& SamplingRateRatio,UpSampleTypeS Type);

        /**
        @par Synopsis

        - DecimatedArray = MATH.Decimate(InputArray, SamplingRateRatio);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A floating-point 1D array to decimate  }
          @endrow
          @startrow
             @cell{ UnsignedS SamplingRateRatio }
             @cell{ I }
             @cell{ An unsigned integer representing the decimation 
                     ration\, greater or equal to 2. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  }
             @cell{ O }
             @cell{ An output array  }
          @endrow
        @endtable
        @par Description

        InputArray contains a sequence of samples that represents a
        waveform. MATH.Decimate() returns a sequence of samples representing the same
        waveform, but at a lower sampling rate.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ This array contains the sample sequence that is to be decimated. }
          @endrow
          @startrow
             @cell{ SamplingRateRatio }
             @cell{ This is the factor by which the function decreases 
                     the sampling rate in the generated array. 
                     SamplingRateRatio = (InputArray sampling rate) / (DecimatedArray sampling rate). 
                     Also\, SamplingRateRatio = InputArrayLength / DecimatedArrayLength. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ This is the array in which the decimated sequence is generated. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid parameter has been passed.
        @par Examples
        @code
        // This generates a decimated sequence with 1/4 the sampling rate of the input sequence.
        FloatS1D InputWaveform(1024);
        FloatS1D DecimatedWaveform;
        DecimatedWaveform = MATH.Decimate(InputWaveform, 4);
        @endcode
        @par See also
        - UpSample() - Up-samples a waveform array.
        */

        static FloatS1D        Decimate(const FloatS1D& InputArray,const UnsignedS& SamplingRateRatio);

        /** See @ref Decimate() */
        static FloatM1D        Decimate(const FloatM1D& InputArray,const UnsignedS& SamplingRateRatio);

        /**
        @par Synopsis

        - UTPAveragedArray = MATH.UTPAverage(InputArray, UTPs);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ A 1D floating-point array to average }
          @endrow
          @startrow
             @cell{ UnsignedS UTPs }
             @cell{ I }
             @cell{ An unsigned integer of value 2 or greater 
                     representing the number of UTPs to average }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D  }
             @cell{ O }
             @cell{ A 1D floating-point output array }
          @endrow
        @endtable
        @par Description

        InputArray contains a sequence of samples that represents
        multiple Unit Test Periods (UTPs) of a waveform. MATH.UTPAverage() generates a
        sequence of samples representing a single UTP of the same waveform.
        Note that the algorithm ignores samples in InputArray after the
        last complete UTP.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ This array contains the sample sequence that is to be UTP averaged. }
          @endrow
          @startrow
             @cell{ UTPs }
             @cell{ This is the number of UTPs represented by InputArray. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ This is the array in which the UTP averaged sequence is generated. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid parameter has been passed.
        @par Examples
        @code
        // This generates a UTP-averaged sequence.
        FloatS1D FourUTPWaveform(1024);
        FloatS1D UTPAveragedWaveform = MATH.UTPAverage(FourUTPWaveform, 4);
        @endcode
        @par See also
        - Decimate() - Decimates a waveform array.
        */

        static FloatS1D        UTPAverage(const FloatS1D& InputArray,const UnsignedS& UTPs);

        /** See @ref UTPAverage() */
        static FloatM1D        UTPAverage(const FloatM1D& InputArray,const UnsignedS& UTPs);

        /**
        @par Synopsis

        - ResultsArray = MATH.MeasureFrequency(InputArray, SamplingFrequency, FrequencyOffset, OutputArray);
        - ResultsStructure = MATH.MeasureFrequency(InputArray, SamplingFrequency, FrequencyOffset);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray }
             @cell{ I }
             @cell{ Any array of floats }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM SamplingFrequency }
             @cell{ I }
             @cell{ Any positive Float }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM FrequencyOffset }
             @cell{ I }
             @cell{ Any non-negative Float }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D OutputArray }
             @cell{ O }
             @cell{ A Float array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A Float array of length: 9 and Offset: 1 }
          @endrow
          @startrow
             @cell{ MeasureFrequencyResultsS\, MeasureFrequencyResultsM }
             @cell{ O }
             @cell{ A structure of type: MeasureFrequencyResultsS or MeasureFrequencyResultsM  }
          @endrow
        @endtable
        @par Description

        This function interpolates the frequency of the strongest
        spectral component (carrier) of the signal using the Rosenfeld window. It also
        determines the RMS of that component's magnitude and the RMS of two spectral components
        located symmetrically at a given offset below and above the carrier. The
        calculations are based upon interpolating the spectral bands of the windowed
        input array. The input signal does not need to
        be synchronous with the sample UTP.
        The inputs and outputs may be single site or multi-site. For
        multi-site inputs, each site is evaluated independently of the others;
        OutputArray and the results array are multi-site one-dimensional.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray }
             @cell{ A Float array\, representing the time domain signal. }
          @endrow
          @startrow
             @cell{ SamplingFrequency }
             @cell{ A Float\, specifying the sample rate at which the 
                     waveform represented in InputArray was sampled. }
          @endrow
          @startrow
             @cell{ FrequencyOffset }
             @cell{ A Float\, specifying the frequency difference 
                     between the major spectral component (carrier) 
                     and the symmetrically located spurious components 
                     of interest. If frequency offset is equal to 0.0 
                     no spurious components calculations are made. }
          @endrow
          @startrow
             @cell{ OutputArray }
             @cell{ A Float array\, that holds the generated by 
                     MagFFT(RosenfeldWindow(InputArray)). Returned size 
                     will be: N/2 + 1\, where N is the size of the input 
                     array. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell
                A Float array of length: 9, that holds the generated 
                results described below. Note that elements 3 through 8 
                will be set to 0.0, if freq_offset is 0.0. 
                ResultsArray element definitions: 
                - ResultsArray [0] - interpolated frequency of the carrier 
                - ResultsArray [1] - interpolated carrier magnitude RMS 
                - ResultsArray [2] - index (freq_bin) to carrier 
                - ResultsArray [3] - interpolated frequency of the low spur 
                - ResultsArray [4] - interpolated low spur magnitude RMS 
                - ResultsArray [5] - index (freq_bin) to the low spur 
                - ResultsArray [6] - interpolated frequency of the high spur 
                - ResultsArray [7] - interpolated high spur magnitude RMS 
                - ResultsArray [8] - index (freq_bin) to the high spur
             @endcell   
          @endrow
          @startrow
             @cell{ Return }
             @startcell
                A structure of type MeasureFrequencyResultsS or 
                MeasureFrequencyResultsM having the following 
                members:
                - FloatS, FloatM InterpolatedFrequencyOfTheCarrier
                - FloatS, FloatM InterpolatedCarrierMagnitudeRMS
                - FloatS, FloatM Index_FreqBinPlus1_ToCarrier
                - FloatS, FloatM InterpolatedFrequencyOfTheLowSpur
                - FloatS, FloatM InterpolatedLowSpurMagnitudeRMS
                - FloatS, FloatM Index_FreqBinPlus1_ToTheLowSpur
                - FloatS, FloatM InterpolatedFrequencyOfTheHighSpur
                - FloatS, FloatM InterpolatedHighSpurMagnitudeRMS
                - FloatS, FloatM Index_FreqBinPlus1_ToTheHighSpur
                - FloatS1D, FloatM1D OutputArray
                   
                Note that OutputArray is a Float array, that holds the 
                generated MagFFT(RosenfeldWindow(InputArray)). Its size 
                must be: N/2 + 1, where N is the size of the input 
                array.
             @endcell   
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid parameter has been passed.
        @par Examples
        @code
FloatS1D Results(9);
        FloatS1D TimeDomainArray(8192);
        FloatS1D FrequencyDomainArray(4097);
        // Insert code that samples the signal
        Results = MATH.MeasureFrequency(TimeDomainArray, 1.0e6, 400, FrequencyDomainArray);
        FloatS1D FftArray;
        FftArray = MATH.MeasureFrequency(TimeDomainArray, 1.0e6, 400).OutputArray;
        @endcode
        */
        static FloatS1D        MeasureFrequency(const FloatS1D& InputArray,const FloatS& SamplingFrequency,
                                   const FloatS& FrequencyOffset,FloatS1DRef OutputArray);
        /** See @ref MeasureFrequency() */
        static FloatM1D        MeasureFrequency(const FloatM1D& InputArray,const FloatM& SamplingFrequency,
                                   const FloatM& FrequencyOffset,FloatM1DRef OutputArray);
        /** See @ref MeasureFrequency() */
        static MeasureFrequencyResultsS MeasureFrequency(const FloatS1D& InputArray,const FloatS& SamplingFrequency,
                                 const FloatS& FrequencyOffset);
        /** See @ref MeasureFrequency() */
        static MeasureFrequencyResultsM MeasureFrequency(const FloatM1D& InputArray,const FloatM& SamplingFrequency,
                                 const FloatM& FrequencyOffset);
        
	    /** @} FREQ */

        /** @addtogroup FILTER
        @{
        @ingroup MATHAPIs
        */
        
        /**
        @par Synopsis

        - Results = MATH.BartlettWindow(NumberOfSamples);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ An unsigned integer greater than 0. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D }
             @cell{ O }
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        This built-in function creates a Bartlett window of the
        specified length using the following function:
        @image html Bartlett_eq.gif "Bartlett window function"
        The created window is periodic and is scaled for unity power
        gain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ An unsigned integer which specifies the length of 
                     the window to create. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the Bartlett window function. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.

        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input array is less than 1.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Window = MATH.BartlettWindow(128);
        @endcode
        @par See also
        - FFT() - calculates the Fourier transform of the time-domain input array.
        */
        static FloatS1D            BartlettWindow(const UnsignedS& NumberOfSamples);

        /**
        @par Synopsis

        - Results = MATH.BlackmanWindow(NumberOfSamples);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ An unsigned integer greater than 0. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D }
             @cell{ O }
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        This built-in function creates a Blackman window of the
        specified length using the following function:
        @image html Blackman_eq1.gif
        @image html Blackman_eq2.gif "Blackman window function" 
        Where &#945; = 0.16. The
        created window is periodic and is scaled for unity power gain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ An unsigned integer which specifies the length of 
                     the window to create. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the Blackman window function. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.

        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input array is less than 1.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Window = MATH.BlackmanWindow(128);
        @endcode
        @par See also
        - BartlettWindow() - creates a Bartlett window of the specified length.
        */
        static FloatS1D            BlackmanWindow(const UnsignedS& NumberOfSamples);

        /**
        @par Synopsis

        - Results = MATH.BlackmanHarrisWindow(NumberOfSamples);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ An unsigned integer greater than 0. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D }
             @cell{ O }
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        This built-in function creates a Blackman-Harris window of the
        specified length using the following function:
        @image html Blackman-Harris_eq1.gif
        @image html Blackman-Harris_eq2.gif "Blackman-Harris window function"
        The created window is periodic and is scaled for unity power
        gain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ An unsigned integer which specifies the length of 
                     the window to create. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with 
                     contains the BlackmanHarris window function. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.

        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input array is less than 1.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Window = MATH.BlackmanHarrisWindow(128);

        @endcode
        @par See also
        - BartlettWindow() - creates a Bartlett window of the specified length.
        */
        static FloatS1D            BlackmanHarrisWindow(const UnsignedS& NumberOfSamples);

        /**
        @par Synopsis

        - Results = MATH.HammingWindow(NumberOfSamples);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ An unsigned integer greater than 0. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D }
             @cell{ O }
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        This built-in function creates a Hamming window of the specified
        length using the following function:
        @image html Hamming_eq.gif "Hamming window function"
        The created window is periodic and is scaled for unity power
        gain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ An unsigned integer which specifies the length of 
                     the window to create. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with contains
                      the Hamming window function. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.

        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input array is less than 1.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.

        @par Examples
        @code
        FloatS1D Window = MATH.HammingWindow(128);

        @endcode
        @par See also
        - BartlettWindow() - creates a Bartlett window of the specified length.
        */
        static FloatS1D         HammingWindow(const UnsignedS& NumberOfSamples);

        /**
        @par Synopsis

        - Results = MATH.HannWindow(NumberOfSamples);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ An unsigned integer greater than 0. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D }
             @cell{ O }
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        This built-in function creates a Hann window of the specified
        length using the following function:
        @image html Hann_eq.gif "Hann window function"
        The created window is periodic and is scaled for unity power
        gain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ An unsigned integer which specifies the length of 
                     the window to create. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with contains
                      the Hann window function. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input array is less than 1.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Window = MATH.HannWindow(128);
        @endcode
        @par See also
        - BartlettWindow() - creates a Bartlett window of the specified length.
        */
        static FloatS1D         HannWindow(const UnsignedS& NumberOfSamples);

        /**
        @par Synopsis

        - Results = MATH.Blackman3TermWindow(NumberOfSamples);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ An unsigned integer greater than 0. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D }
             @cell{ O }
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        This built-in function creates a 3-term Blackman window of the
        specified length. The created window is periodic and is scaled 
        for unity power gain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ An unsigned integer which specifies the length of 
                     the window to create. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with contains
                      the 3-term Blackman window function. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input array is less than 1.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Window = MATH.Blackman3TermWindow(128);
        @endcode
        @par See also
        - BartlettWindow() - creates a Bartlett window of the specified length.
        */
        static FloatS1D         Blackman3TermWindow(const UnsignedS& NumberOfSamples);

        /**
        @par Synopsis

        - Results = MATH.RosenfeldWindow(NumberOfSamples);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS NumberOfSamples }
             @cell{ I }
             @cell{ An unsigned integer greater than 0. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D }
             @cell{ O }
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        This built-in function creates a Rosenfeld window of the
        specified length. The created window is periodic and is scaled for unity power
        gain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ NumberOfSamples }
             @cell{ An unsigned integer which specifies the length of 
                     the window to create. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array with contains
                      the Rosenfeld window function. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input array is less than 1.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Window = MATH.RosenfeldWindow(128);
        @endcode
        @par See also
        - BartlettWindow() - creates a Bartlett window of the specified length.
        */
        static FloatS1D         RosenfeldWindow(const UnsignedS& NumberOfSamples);

        /**
        @par Synopsis

        - Results = MATH.Correlation(InputArray1, InputArray2);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray1 }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray2 }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatM }
             @cell{ O }
             @cell{ A floating-point value. }
          @endrow
        @endtable

        @par Description

        This built-in function calculates normalized correlation. It
        accepts two arrays of the same size, performs a correlation, and returns a
        scalar result. The result is a real number between -1.0 and 1.0 representing
        the correlation between the two input arrays.
        Given two input arrays A and B of length n, the algorithm is as
        follows:
        Result = ((n * SUM(A[i] * B[i])) - (SUM A[i] * SUM B[i])) /<br>
         Sqrt( ((n * SUM(A[i] * A[i])) - (SUM A[i] * SUM A[i]))<br>
         * ((n * SUM(B[i] * B[i])) - (SUM B[i] * SUM B[i])) )
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray1 }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D InputArray[1024]; }
          @endrow
          @startrow
             @cell{ InputArray2 }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D InputArray[1024]; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A real number between -1.0 and 1.0 representing the 
                     correlation between the two input arrays. }
          @endrow
        @endtable

        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.

        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input arrays are not equal.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.

        @par Examples
        @code
        FloatS1D Array1(1024);
        FloatS1D Array2(1024);
        FloatS Correlation = MATH.Correlation(Array1, Array2);

        @endcode
        @par See also
        - @ref UTL_VP::Correlation() "VP.Correlation()" - Correlation with array stepping
        - Correlated() - calculates normalized correlation on a periodic signal.
        */

        static FloatS              Correlation(const FloatS1D& InputArray1, const FloatS1D& InputArray2);
        /** See @ref Correlation() */
        static FloatM              Correlation(const FloatM1D& InputArray1, const FloatM1D& InputArray2);

        /**
        @par Synopsis

        - Results = MATH.Correlated(InputArray1, InputArray2, Start, End);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray1 }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray2 }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ IntS Start }
             @cell{ I }
             @cell{ An integer value.  }
          @endrow
          @startrow
             @cell{ IntS End }
             @cell{ I }
             @cell{ An integer value.  }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array of size End-Start }
          @endrow
        @endtable

        @par Description

        This built-in function calculates normalized correlation on a
        periodic signal. It accepts two arrays, performs a correlation, and returns a
        vector result. It performs a correlation starting at the Start element and up
        to but not including the End element of InputArray2. The result is an array of
        real numbers between -1.0 and 1.0.@newline
        InputArray2 is assumed to be periodic.@newline
        The size of InputArray1 is less than or equal to size of
        InputArray2.@newline
        The indices Start and End are integers (negative, zero, or
        positive) and must satisfy the following relations, either:
        (-size_of InputArray2 + 1) &lt;= Start &lt;= End &lt;= (size_of
        InputArray2), if at least one of them is non-positive
        or
        Start &lt;= End &lt;= (size_of InputArray2), if both are
        positive.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray1 }
             @cell{ A one-dimensional floating-point array.}
          @endrow
          @startrow
             @cell{ InputArray2 }
             @cell{ A one-dimensional floating-point array.}
          @endrow
          @startrow
             @cell{ Start }
             @cell{ A integer value. Example: IntS Start = 0; }
          @endrow
          @startrow
             @cell{ End }
             @cell{ A integer value. Example: IntS End = 10; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array of real numbers between -1.0 and 1.0 
                     representing the correlation between the two 
                     input arrays. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the input arrays are not equal.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Array1(1024);
        FloatS1D Array2(1024);
        FloatS1D Correlated = MATH.Correlated(Array1, Array2, 0, 1024);
        @endcode
        @par See also
        - Correlation() - calculates normalized correlation.
        */
        static FloatS1D         Correlated(const FloatS1D& InputArray1, const FloatS1D& InputArray2,
                                           const IntS& Start, const IntS& End);
        /** See @ref Correlated() */
        static FloatM1D         Correlated(const FloatM1D& InputArray1, const FloatM1D& InputArray2,
                                           const IntS& Start, const IntS& End);

        /**
        @par Synopsis

        - Results = MATH.CorrelatedOpen(InputArray1, InputArray2, Start, End);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray1 }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D InputArray2 }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ IntS Start }
             @cell{ I }
             @cell{ An integer value.  }
          @endrow
          @startrow
             @cell{ IntS End }
             @cell{ I }
             @cell{ An integer value.  }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array of size End-Start }
          @endrow
        @endtable

        @par Description

        This built-in function calculates normalized correlation on a
        non-periodic signal. It accepts two arrays, performs a correlation, and returns
        a vector result. It performs a correlation starting at the Start element and up
        to but not including the End element of InputArray2. The result is an array of
        real numbers between -1.0 and 1.0.
        InputArray2 is assumed to be periodic.
        The size of InputArray1 is less than or equal to size of
        InputArray2.
        The indices Start and End are integers (negative, zero, or
        positive) and must satisfy the following relations, either:
        (-size_of InputArray2 + 1) &lt;= Start &lt;= End &lt;= (size_of
        InputArray2), if at least one of them is non-positive
        or
        Start &lt;= End &lt;= (size_of InputArray2), if both are
        positive.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InputArray1 }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D InputArray[1024]; }
          @endrow
          @startrow
             @cell{ InputArray2 }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D InputArray[1024]; }
          @endrow
          @startrow
             @cell{ Start }
             @cell{ A integer value. Example: IntS Start = 0; }
          @endrow
          @startrow
             @cell{ End }
             @cell{ A integer value. Example: IntS End = 10; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An array of real numbers between -1.0 and 1.0 
                     representing the correlation between the two 
                     input arrays. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - Start or End do not satisfy the constraints.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D Array1(1024);
        FloatS1D Array2(1024);
        FloatS1D Correlated = MATH.Correlated(Array1, Array2, 0, 1024);
        @endcode
        @par See also
        - Correlation() - calculates normalized correlation.
        */
        static FloatS1D         CorrelatedOpen(const FloatS1D& InputArray1, const FloatS1D& InputArray2,
                                               const IntS& Start, const IntS& End);
        /** See @ref CorrelatedOpen() */
        static FloatM1D         CorrelatedOpen(const FloatM1D& InputArray1, const FloatM1D& InputArray2,
                                               const IntS& Start, const IntS& End);

        /**
        @par Synopsis

        - Results = MATH.FirFilter(TimeDoman, Filter);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D TimeDomain }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Filter }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array\, the same size as TimeDomain }
          @endrow
        @endtable

        @par Description

        This built-in function returns the value of TimeDomain filtered
        through Filter as a digital convolutional filter. The function
        assumes that TimeDoman is one cycle of a periodic signal. The
        result contains the same number of values as TimeDomain.
                  
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ TimeDomain }
             @cell{ A one-dimensional floating-point array. The length 
                     of this array must be greater or equal to the 
                     length of the Filter array minus one. 
                     Example: FloatS1D TimeDomain[1024]; }
          @endrow
          @startrow
             @cell{ Filter }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D Filter[6]; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array containing 
                     the filtered results. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the Filter array is 
                  greater than the length of the TimeDomain array.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D TimeDomain(1024);
        FloatS1D Filter(6);
        FloatS1D Filtered = MATH.FirFilter(TimeDomain, Filter);
        @endcode
        @par See also
        - Correlation() - calculates normalized correlation.
        */
        static FloatS1D         FirFilter(const FloatS1D& TimeDomain, const FloatS1D& Filter);      
        /** See @ref FirFilter() */
        static FloatM1D         FirFilter(const FloatM1D& TimeDomain, const FloatM1D& Filter);

        /**
        @par Synopsis

        - Results = MATH.FirFilterOpen(TimeDomain, Filter);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D TimeDomain }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Filter }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array\, the same size as TimeDomain }
          @endrow
        @endtable
        @par Description

        This built-in function returns the value of TimeDomain filtered
        through Filter as a digital convolutional filter. The function assumes that
        TimeDoman is a pulse train surrounded by zero-amplitude signal. The result
        contains the same number of values as TimeDomain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ TimeDomain }
             @cell{ A one-dimensional floating-point array. The length 
                     of this array must be greater or equal to the 
                     length of the Filter array minus one. 
                     Example: FloatS1D TimeDomain[1024]; }
          @endrow
          @startrow
             @cell{ Filter }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D Filter[6]; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array 
                     containing the filtered results. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The length of the Filter array is 
                  greater than the length of the TimeDomain array.
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D TimeDomain(1024);
        FloatS1D Filter(6);
        FloatS1D Filtered = MATH.FirFilterOpen(TimeDomain, Filter);
        @endcode
        @par See also
        - Correlation() - calculates normalized correlation.
        */
        static FloatS1D         FirFilterOpen(const FloatS1D& TimeDomain, const FloatS1D& Filter);
        /** See @ref FirFilterOpen() */
        static FloatM1D         FirFilterOpen(const FloatM1D& TimeDomain, const FloatM1D& Filter);

        /**
        @par Synopsis

        - Results = MATH.Cpcm(TimeDomain);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D TimeDomain }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array\, the same size as TimeDomain }
          @endrow
        @endtable

        @par Description

        This built-in function returns the value of TimeDomain filtered
        through a digital filter approximating the C-message weighting plus PCM response.
        The function is valid only for an 8kHz sampling rate. The result contains the
        same number of values as TimeDomain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ TimeDomain }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D TimeDomain[1024]; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array containing 
                     the filtered results. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
FloatS1D TimeDomain(1024);
        FloatS1D Filtered = MATH.Cpcm(TimeDomain);
        @endcode
        @par See also
        - Correlation() - calculates normalized correlation.
        */
        static FloatS1D         Cpcm(const FloatS1D& TimeDomain );      
        /** See @ref Cpcm() */
        static FloatM1D         Cpcm(const FloatM1D& TimeDomain );      

        /**
        @par Synopsis

        - Results = MATH.Ppcm(TimeDomain);

        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D TimeDomain }
             @cell{ I }
             @cell{ A floating-point array.  }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ A floating-point array\, the same size as TimeDomain }
          @endrow
        @endtable

        @par Description

        This built-in function returns the value of TimeDomain filtered
        through a digital filter approximating Psophometric weighting plus PCM
        response. The function is valid only for an 8kHz sampling rate. The result
        contains the same number of values as TimeDomain.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ TimeDomain }
             @cell{ A one-dimensional floating-point array. 
                     Example: FloatS1D TimeDomain[1024]; }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional floating-point array containing 
                     the filtered results. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INSUFFICIENT_FATAL_MEMORY - The function ran out of memory.
        @par Examples
        @code
        FloatS1D TimeDomain(1024);
        FloatS1D Filtered = MATH.Ppcm(TimeDomain);
        @endcode
        @par See also
        - Correlation() - calculates normalized correlation.
        */
        static FloatS1D         Ppcm(const FloatS1D& TimeDomain );      
        /** See @ref Ppcm() */
        static FloatM1D         Ppcm(const FloatM1D& TimeDomain );
	    /** @} FILTER */

        /** @addtogroup COMPLEX
        @{
        @ingroup MATHAPIs
        Also see ComplexFFT() and InverseComplexFFT() 
        */

        /**
        @par Synopsis

        - Result = MATH.ComplexMultiply(Array1, Array2);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Result  }
             @emptycell
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        Multiplies the complex vector elements pairs of Array1 times the
        complex pairs of Array2, returning the complex result pair of elements into a
        complex array result. All arrays are of floats and take the form: Array[Size]
        = {Real1, Imag1, Real2, Imag2, ..}
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @cell{ A floating-point array taking the form of 
                     Array[Size] = {Real1\, Imag1\, Real2\, Imag2\, ..}. }
          @endrow
          @startrow
             @cell{ Array2 }
             @cell{ A floating-point array taking the form of 
                     Array[Size] = {Real1\, Imag1\, Real2\, Imag2\, ..}. }
          @endrow
          @startrow
             @cell{ Result  }
             @startcell
                     A floating-point array taking the form of 
                     Array[Size] = {Real1, Imag1, Real2, Imag2, ..}. 
                     Represents the product of &lt;array_var1&gt; 
                     and &lt;array_var2&gt;.
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The input arguments are not equal in size.
        @par Examples
        @code
        FloatS1D InArr1(2);
        FloatS1D InArr2(2);
        FloatS1D result = MATH.ComplexMultiply(InArr1, InArr2);
        @endcode
        @par See also
        - @ref UTL_VP::ComplexMultiply() "VP.ComplexMultiply()" - Complex Multiply with array stepping
        - ComplexDivide() - Divides complex vector pairs.
        */
        static FloatS1D        ComplexMultiply( const FloatS1D& Array1, const FloatS1D& Array2 );
        /** See @ref ComplexMultiply() */
        static FloatM1D        ComplexMultiply( const FloatM1D& Array1, const FloatM1D& Array2 );

        /**
        @par Synopsis

        - Result = MATH.ComplexDivide(Array1, Array2);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array1 }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array2 }
             @cell{ I }
             @cell{ A floating-point array. }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Result  }
             @emptycell
             @cell{ A floating-point array. }
          @endrow
        @endtable

        @par Description

        Divides the complex vector element pairs of Array1 by the
        complex element pairs of Array2, returning the complex result pair of elements
        into a complex array result. All arrays are of floats and take the form:
        Array[Size] = {Real1, Imag1, Real2, Imag2, ..}
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1 }
             @startcell
                 A floating-point array taking the form of 
                 Array[Size] = {Real1, Imag1, Real2, Imag2, ..}. 
                 Represents the dividend of the division.
             @endcell
          @endrow
          @startrow
             @cell{ Array2 }
             @startcell
             	A floating-point array taking the form of 
                 Array[Size] = {Real1, Imag1, Real2, Imag2, ..}. 
                 Represents the divisor of the operation.
             @endcell
          @endrow
          @startrow
             @cell{ Result  }
             @startcell
                 A floating-point array taking the form of 
                 Array[Size] = {Real1, Imag1, Real2, Imag2, ..}. 
                 Represents the quotient of the division. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - The input arguments are not equal in size.
        @par Examples
        @code
        FloatS1D InArr1(2);
        FloatS1D InArr2(2);
        FloatS1D result = MATH.ComplexDivide(InArr1, InArr2);
        @endcode
        @par See also
        - @ref UTL_VP::ComplexDivide() "VP.ComplexDivide()" - Complex Divide with array stepping
        - ComplexMultiply() - Multiplies complex vector pairs.
        */
        static FloatS1D        ComplexDivide( const FloatS1D& Array1, const FloatS1D& Array2 );
        /** See @ref ComplexDivide() */
        static FloatM1D        ComplexDivide( const FloatM1D& Array1, const FloatM1D& Array2 );
        /** @} COMPLEX */
        
        /** @addtogroup EVMAPIs RF Signal Math
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - SettlingTime = MATH.SettlingTimeCalc(CalcType, DataArray, SampleFreq,
        						Smoothing, SettledPct, OutputVsTime);
                
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ CalcTypeS CalcType }
             @cell{ I }
             @cell{ #LEVEL_SETTLING or #FREQ_SETTLING }
          @endrow
          @startrow
             @cell{ FloatS1D& or FloatM1D DataArray }
             @cell{ I }
             @cell{ Array of data to be used to find the settling time of }
          @endrow
          @startrow
             @cell{ FloatM& or FloatS& SampleFreq }
             @cell{ I }
             @cell{ Sample rate used to measure the samples in DataArray }
          @endrow
          @startrow
             @cell{ UnsignedS& or UnsignedM& Smoothing }
             @cell{ I }
             @cell{ Moving average filter for noisy data. This is the number of
                    samples to average. Some smoothing (4 - 32 points) is
                    recommended to remove spikes and ripple. 0 = no
                    smoothing. }
          @endrow
          @startrow
             @cell{ FloatS& or FloatM& SettledPct }
             @cell{ I }
             @cell{ Percent expressed as a raw number\, i.e. 80.0 means 80%.
                    It must be between 0 and 100. This percentage is the 
                    percent settling to compute the time of}
          @endrow
          @startrow
             @cell{ FloatS1D& or FloatM1D& OutputVsTime }
             @cell{ I }
             @cell{ Output plot for debug\, showing either level vs. time
            (CalcType == #LEVEL_SETTLING) or frequency vs. time (CalcType == #FREQ_SETTLING).
            This array must be the same size as DataArray. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS or FloatM }
             @cell{ O }
             @cell{ Calculated settling time }
          @endrow
        @endtable

        @par Description
        
        For the time-domain captured waveform in DataArray, captured at
        sample rate SampleFreq, SettlingTimeCalc() returns the length of
        time from the beginning of the sample set that it took the
        waveform to settle to within SettledPct of its final value. The
        final value is defined as the value found in the final 2.5% of
        the sample set in DataArray. Depending on the value of CalcType,
        SettlingTimeCalc() looks either for the signal to have settled
        to a final frequency, or to a final signal amplitude.

        @par Context
        
        Not context dependent.
        
        @par Restrictions
        
        No restrictions apply.
        
        @par Errors
        
        - #ERR_INVALID_PARAMETER - The input arguments are not equal in size.
        
        @par Examples
        
        @image html settlingTime.gif "Settling Time Signal" 

        For the example capture shown in green, the task was to find the
        time that the signal require to settle within 0.3dB of its final
        amplitude value. The captured signal happens to be changing in
        both frequency and amplitude. The 0.3dB can be entered into the
        function as a percentage by using

        SettledPct = 100. * 10.^(-0.3dB/20.) -- 96.61%

        The black graph line shown in the figure is the output array,
        and is proportional to the envelope of the data array. The value
        returned in this example case is 702usec, which is how long it
        took to settle to 96.6% of the final amplitude.

        **/
        static FloatS SettlingTimeCalc(CalcTypeS CalcType,const FloatS1D& DataArray,const FloatS& SampleFreq,
        						const UnsignedS& Smoothing,const FloatS& SettledPct,FloatS1DRef OutputVsTime);
        /** See @ref SettlingTimeCalc() */
   		static FloatM SettlingTimeCalc(CalcTypeS CalcType,const FloatM1D& DataArray,const FloatM& SampleFreq,
        						const UnsignedM& Smoothing,const FloatM& SettledPct,FloatM1DRef OutputVsTime);
        /** @} EVM */
		
    };
    extern UTL_MATH MATH;       /**< Instantiated class for @ref MATHAPIs "MATH.*" built-in functions */
		

}

