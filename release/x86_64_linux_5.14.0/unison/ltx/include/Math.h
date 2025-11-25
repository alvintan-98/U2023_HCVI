// Container class for the math bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
{


















    enum UP_SAMPLE_TYPE
        {
            UP_SAMPLE_IDEAL,          // interpolate between points using FFT
            UP_SAMPLE_ZERO_ORDER_HOLD,// earlier point value is held fixed until next point
            UP_SAMPLE_ZERO_PAD,       // values between points are set to zero
        };
    typedef EnumS<UP_SAMPLE_TYPE>       UpSampleTypeS;

    enum CALC_TYPE
        {
            LEVEL_SETTLING=1,      // Settling time to percentage level
            FREQ_SETTLING          // Settling time to percentage of frequency
        };
    typedef EnumS<CALC_TYPE>       CalcTypeS;
    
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

    class UTL_MATH
    {
        
    public:



        static FloatS          Cos (const FloatS& Angle);
        static FloatS1D        Cos (const FloatS1D& Angle);
        static FloatS2D        Cos (const FloatS2D& Angle);
        static FloatS3D        Cos (const FloatS3D& Angle);
        static FloatM          Cos (const FloatM& Angle);
        static FloatM1D        Cos (const FloatM1D& Angle);
        static FloatM2D        Cos (const FloatM2D& Angle);
        static FloatM3D        Cos (const FloatM3D& Angle);

        // New functions which should exclude ambiguous calls. Start.
        static double          Cos (double Angle);
        // End.



        static FloatS          ACos (const FloatS& Cosine);
        static FloatS1D        ACos (const FloatS1D& Cosine);
        static FloatS2D        ACos (const FloatS2D& Cosine);
        static FloatS3D        ACos (const FloatS3D& Cosine);
        static FloatM          ACos (const FloatM& Cosine);
        static FloatM1D        ACos (const FloatM1D& Cosine);
        static FloatM2D        ACos (const FloatM2D& Cosine);
        static FloatM3D        ACos (const FloatM3D& Cosine);

        // New functions which should exclude ambiguous calls. Start.
        static double          ACos (double Cosine);
        // End.



        static FloatS          Sin (const FloatS& Angle);
        static FloatS1D        Sin (const FloatS1D& Angle);
        static FloatS2D        Sin (const FloatS2D& Angle);
        static FloatS3D        Sin (const FloatS3D& Angle);
        static FloatM          Sin (const FloatM& Angle);
        static FloatM1D        Sin (const FloatM1D& Angle);
        static FloatM2D        Sin (const FloatM2D& Angle);
        static FloatM3D        Sin (const FloatM3D& Angle);

        // New functions which should exclude ambiguous calls. Start.
        static double          Sin (double Angle);
        // End.



        static FloatS          ASin (const FloatS& Sine);
        static FloatS1D        ASin (const FloatS1D& Sine);
        static FloatS2D        ASin (const FloatS2D& Sine);
        static FloatS3D        ASin (const FloatS3D& Sine);
        static FloatM          ASin (const FloatM& Sine);
        static FloatM1D        ASin (const FloatM1D& Sine);
        static FloatM2D        ASin (const FloatM2D& Sine);
        static FloatM3D        ASin (const FloatM3D& Sine);

        // New functions which should exclude ambiguous calls. Start.
        static double          ASin (double Sine);
        // End.



        static FloatS          Tan (const FloatS& Angle);
        static FloatS1D        Tan (const FloatS1D& Angle);
        static FloatS2D        Tan (const FloatS2D& Angle);
        static FloatS3D        Tan (const FloatS3D& Angle);
        static FloatM          Tan (const FloatM& Angle);
        static FloatM1D        Tan (const FloatM1D& Angle);
        static FloatM2D        Tan (const FloatM2D& Angle);
        static FloatM3D        Tan (const FloatM3D& Angle);

        // New functions which should exclude ambiguous calls. Start.
        static double          Tan (double Angle);
        // End.



        static FloatS          ATan (const FloatS& Tangent);
        static FloatS1D        ATan (const FloatS1D& Tangent);
        static FloatS2D        ATan (const FloatS2D& Tangent);
        static FloatS3D        ATan (const FloatS3D& Tangent);
        static FloatM          ATan (const FloatM& Tangent);
        static FloatM1D        ATan (const FloatM1D& Tangent);
        static FloatM2D        ATan (const FloatM2D& Tangent);
        static FloatM3D        ATan (const FloatM3D& Tangent);

        // New functions which should exclude ambiguous calls. Start.
        static double          ATan (double Tangent);
        // End.



        static FloatS          ATan2 (const FloatS& Y, const FloatS& X);
        static FloatS1D        ATan2 (const FloatS1D& Y, const FloatS1D& X);
        static FloatS2D        ATan2 (const FloatS2D& Y, const FloatS2D& X);
        static FloatS3D        ATan2 (const FloatS3D& Y, const FloatS3D& X);
        static FloatM          ATan2 (const FloatM& Y, const FloatM& X);
        static FloatM1D        ATan2 (const FloatM1D& Y, const FloatM1D& X);
        static FloatM2D        ATan2 (const FloatM2D& Y, const FloatM2D& X);
        static FloatM3D        ATan2 (const FloatM3D& Y, const FloatM3D& X);



        static FloatS          Deg (const FloatS& Radians);
        static FloatS1D        Deg (const FloatS1D& Radians);
        static FloatS2D        Deg (const FloatS2D& Radians);
        static FloatS3D        Deg (const FloatS3D& Radians);
        static FloatM          Deg (const FloatM& Radians);
        static FloatM1D        Deg (const FloatM1D& Radians);
        static FloatM2D        Deg (const FloatM2D& Radians);
        static FloatM3D        Deg (const FloatM3D& Radians);

        // New functions which should exclude ambiguous calls. Start.
        static double          Deg (double Radians);
        // End.



        static FloatS          Rad (const FloatS& Degrees);
        static FloatS1D        Rad (const FloatS1D& Degrees);
        static FloatS2D        Rad (const FloatS2D& Degrees);
        static FloatS3D        Rad (const FloatS3D& Degrees);
        static FloatM          Rad (const FloatM& Degrees);
        static FloatM1D        Rad (const FloatM1D& Degrees);
        static FloatM2D        Rad (const FloatM2D& Degrees);
        static FloatM3D        Rad (const FloatM3D& Degrees);

        // New functions which should exclude ambiguous calls. Start.
        static double          Rad (double Degrees);
        // End.





        static FloatS          Pow (const FloatS& X, const FloatS& Y);
        static FloatS1D        Pow (const FloatS1D& X, const FloatS1D& Y);
        static FloatS2D        Pow (const FloatS2D& X, const FloatS2D& Y);
        //            static FloatS3D        Pow (const FloatS3D& X, const FloatS3D& Y);
        static FloatM          Pow (const FloatM& X, const FloatM& Y);
        static FloatM1D        Pow (const FloatM1D& X, const FloatM1D& Y);
        static FloatM2D        Pow (const FloatM2D& X, const FloatM2D& Y);
        //            static FloatM3D        Pow (const FloatM3D& X, const FloatM3D& Y);



        static FloatS          Exp (const FloatS& Power);
        static FloatS1D        Exp (const FloatS1D& Power);
        static FloatS2D        Exp (const FloatS2D& Power);
        //            static FloatS3D        Exp (const FloatS3D& Power);
        static FloatM          Exp (const FloatM& Power);
        static FloatM1D        Exp (const FloatM1D& Power);
        static FloatM2D        Exp (const FloatM2D& Power);
        //            static FloatM3D        Exp (const FloatM3D& Power);

        // New functions which should exclude ambiguous calls. Start.
        static double          Exp (double Power);
        // End.



        static FloatS          Ln (const FloatS& Value);
        static FloatS1D        Ln (const FloatS1D& Value);
        static FloatS2D        Ln (const FloatS2D& Value);
        //            static FloatS3D        Ln (const FloatS3D& Value);
        static FloatM          Ln (const FloatM& Value);
        static FloatM1D        Ln (const FloatM1D& Value);
        static FloatM2D        Ln (const FloatM2D& Value);
        //            static FloatM3D        Ln (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static double          Ln (double Value);
        // End.



        static FloatS          Log (const FloatS& Value);
        static FloatS1D        Log (const FloatS1D& Value);
        static FloatS2D        Log (const FloatS2D& Value);
        //            static FloatS3D        Log (const FloatS3D& Value);
        static FloatM          Log (const FloatM& Value);
        static FloatM1D        Log (const FloatM1D& Value);
        static FloatM2D        Log (const FloatM2D& Value);
        //            static FloatM3D        Log (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static double          Log (double Value);
        // End.



        static FloatS          Sqrt (const FloatS& Value);
        static FloatS1D        Sqrt (const FloatS1D& Value);
        static FloatS2D        Sqrt (const FloatS2D& Value);
        //            static FloatS3D        Sqrt (const FloatS3D& Value);
        static FloatM          Sqrt (const FloatM& Value);
        static FloatM1D        Sqrt (const FloatM1D& Value);
        static FloatM2D        Sqrt (const FloatM2D& Value);
        //            static FloatM3D        Sqrt (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static double          Sqrt (double Value);
        // End.





        static IntS            Abs (const IntS& Value);
        static IntS1D          Abs (const IntS1D& Value);
        static IntS2D          Abs (const IntS2D& Value);
        //            static IntS3D          Abs (const IntS3D& Value);
        static IntM            Abs (const IntM& Value);
        static IntM1D          Abs (const IntM1D& Value);
        static IntM2D          Abs (const IntM2D& Value);
        //            static IntM3D          Abs (const IntM3D& Value);
        static FloatS          Abs (const FloatS& Value);
        static FloatS1D        Abs (const FloatS1D& Value);
        static FloatS2D        Abs (const FloatS2D& Value);
        //            static FloatS3D        Abs (const FloatS3D& Value);
        static FloatM          Abs (const FloatM& Value);
        static FloatM1D        Abs (const FloatM1D& Value);
        static FloatM2D        Abs (const FloatM2D& Value);
        //            static FloatM3D        Abs (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static int			   Abs (int Value);
        static double		   Abs (double Value);
        // End.



        static IntS            Sign (const IntS& Value);
        static IntS1D          Sign (const IntS1D& Value);
        static IntS2D          Sign (const IntS2D& Value);
        //            static IntS3D          Sign (const IntS3D& Value);
        static IntM            Sign (const IntM& Value);
        static IntM1D          Sign (const IntM1D& Value);
        static IntM2D          Sign (const IntM2D& Value);
        //            static IntM3D          Sign (const IntM3D& Value);
        static FloatS          Sign (const FloatS& Value);
        static FloatS1D        Sign (const FloatS1D& Value);
        static FloatS2D        Sign (const FloatS2D& Value);
        //            static FloatS3D        Sign (const FloatS3D& Value);
        static FloatM          Sign (const FloatM& Value);
        static FloatM1D        Sign (const FloatM1D& Value);
        static FloatM2D        Sign (const FloatM2D& Value);
        //            static FloatM3D        Sign (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static int			   Sign (int Value);
        static double          Sign (double Value);
        // End.



        static FloatS          Round (const FloatS& Value);
        static FloatS1D        Round (const FloatS1D& Value);
        static FloatS2D        Round (const FloatS2D& Value);
        //            static FloatS3D        Round (const FloatS3D& Value);
        static FloatM          Round (const FloatM& Value);
        static FloatM1D        Round (const FloatM1D& Value);
        static FloatM2D        Round (const FloatM2D& Value);
        //            static FloatM3D        Round (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static double          Round (double Value);
        // End.



        static FloatS          LegacyRound (const FloatS& Value);
        static FloatS1D        LegacyRound (const FloatS1D& Value);
        static FloatS2D        LegacyRound (const FloatS2D& Value);
        //            static FloatS3D        LegacyRound (const FloatS3D& Value);
        static FloatM          LegacyRound (const FloatM& Value);
        static FloatM1D        LegacyRound (const FloatM1D& Value);
        static FloatM2D        LegacyRound (const FloatM2D& Value);
        //            static FloatM3D        LegacyRound (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static double          LegacyRound (double Value);
        // End.



        static FloatS          Truncate (const FloatS& Value);
        static FloatS1D        Truncate (const FloatS1D& Value);
        static FloatS2D        Truncate (const FloatS2D& Value);
        //            static FloatS3D        Truncate (const FloatS3D& Value);
        static FloatM          Truncate (const FloatM& Value);
        static FloatM1D        Truncate (const FloatM1D& Value);
        static FloatM2D        Truncate (const FloatM2D& Value);
        //            static FloatM3D        Truncate (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static double          Truncate (double Value);
        // End.



        static IntS            Min (const IntS1D& Array);
        static IntS            Min (const IntS2D& Array);
        static IntS            Min (const IntS3D& Array);
        static IntM            Min (const IntM1D& Array);
        static IntM            Min (const IntM2D& Array);
        static IntM            Min (const IntM3D& Array);
        static UnsignedS       Min (const UnsignedS1D& Array);
        static UnsignedS       Min (const UnsignedS2D& Array);
        static UnsignedS       Min (const UnsignedS3D& Array);
        static UnsignedM       Min (const UnsignedM1D& Array);
        static UnsignedM       Min (const UnsignedM2D& Array);
        static UnsignedM       Min (const UnsignedM3D& Array);
        static FloatS          Min (const FloatS1D& Array);
        static FloatS          Min (const FloatS2D& Array);
        static FloatS          Min (const FloatS3D& Array);
        static FloatM          Min (const FloatM1D& Array);
        static FloatM          Min (const FloatM2D& Array);
        static FloatM          Min (const FloatM3D& Array);
        static IntS            Min (const IntS& Value1, const IntS& Value2);
        static IntM            Min (const IntM& Value1, const IntM& Value2);
        static UnsignedS       Min (const UnsignedS& Value1, const UnsignedS& Value2);
        static UnsignedM       Min (const UnsignedM& Value1, const UnsignedM& Value2);
        static FloatS          Min (const FloatS& Value1, const FloatS& Value2);
        static FloatM          Min (const FloatM& Value1, const FloatM& Value2);



        static IntS            Max (const IntS1D& Array);
        static IntS            Max (const IntS2D& Array);
        static IntS            Max (const IntS3D& Array);
        static IntM            Max (const IntM1D& Array);
        static IntM            Max (const IntM2D& Array);
        static IntM            Max (const IntM3D& Array);
        static UnsignedS       Max (const UnsignedS1D& Array);
        static UnsignedS       Max (const UnsignedS2D& Array);
        static UnsignedS       Max (const UnsignedS3D& Array);
        static UnsignedM       Max (const UnsignedM1D& Array);
        static UnsignedM       Max (const UnsignedM2D& Array);
        static UnsignedM       Max (const UnsignedM3D& Array);
        static FloatS          Max (const FloatS1D& Array);
        static FloatS          Max (const FloatS2D& Array);
        static FloatS          Max (const FloatS3D& Array);
        static FloatM          Max (const FloatM1D& Array);
        static FloatM          Max (const FloatM2D& Array);
        static FloatM          Max (const FloatM3D& Array);
        static IntS            Max (const IntS& Value1, const IntS& Value2);
        static IntM            Max (const IntM& Value1, const IntM& Value2);
        static UnsignedS       Max (const UnsignedS& Value1, const UnsignedS& Value2);
        static UnsignedM       Max (const UnsignedM& Value1, const UnsignedM& Value2);
        static FloatS          Max (const FloatS& Value1, const FloatS& Value2);
        static FloatM          Max (const FloatM& Value1, const FloatM& Value2);



        static IntS1D          Xtrm (const IntS1D& Array);
        static IntS1D          Xtrm (const IntS2D& Array);
        static IntS1D          Xtrm (const IntS3D& Array);
        static IntM1D          Xtrm (const IntM1D& Array);
        static IntM1D          Xtrm (const IntM2D& Array);
        static IntM1D          Xtrm (const IntM3D& Array);
        static UnsignedS1D     Xtrm (const UnsignedS1D& Array);
        static UnsignedS1D     Xtrm (const UnsignedS2D& Array);
        static UnsignedS1D     Xtrm (const UnsignedS3D& Array);
        static UnsignedM1D     Xtrm (const UnsignedM1D& Array);
        static UnsignedM1D     Xtrm (const UnsignedM2D& Array);
        static UnsignedM1D     Xtrm (const UnsignedM3D& Array);
        static FloatS1D        Xtrm (const FloatS1D& Array);
        static FloatS1D        Xtrm (const FloatS2D& Array);
        static FloatS1D        Xtrm (const FloatS3D& Array);
        static FloatM1D        Xtrm (const FloatM1D& Array);
        static FloatM1D        Xtrm (const FloatM2D& Array);
        static FloatM1D        Xtrm (const FloatM3D& Array);




        static IntS            Average (const IntS1D& Array);
        static IntS            Average (const IntS2D& Array);
        static IntS            Average (const IntS3D& Array);
        static IntM            Average (const IntM1D& Array);
        static IntM            Average (const IntM2D& Array);
        static IntM            Average (const IntM3D& Array);
        static UnsignedS       Average (const UnsignedS1D& Array);
        static UnsignedS       Average (const UnsignedS2D& Array);
        static UnsignedS       Average (const UnsignedS3D& Array);
        static UnsignedM       Average (const UnsignedM1D& Array);
        static UnsignedM       Average (const UnsignedM2D& Array);
        static UnsignedM       Average (const UnsignedM3D& Array);
        static FloatS          Average (const FloatS1D& Array);
        static FloatS          Average (const FloatS2D& Array);
        static FloatS          Average (const FloatS3D& Array);
        static FloatM          Average (const FloatM1D& Array);
        static FloatM          Average (const FloatM2D& Array);
        static FloatM          Average (const FloatM3D& Array);

        static IntS1D          Average (const IntS1D& Array, const UnsignedS Count);
        static IntM1D          Average (const IntM1D& Array, const UnsignedS Count);
        static UnsignedS1D     Average (const UnsignedS1D& Array, const UnsignedS Count);
        static UnsignedM1D     Average (const UnsignedM1D& Array, const UnsignedS Count);
        static FloatS1D        Average (const FloatS1D& Array, const UnsignedS Count);
        static FloatM1D        Average (const FloatM1D& Array, const UnsignedS Count);



        static IntS1D          RunningAverage (const IntS1D& Array, const UnsignedS Count);
        static IntM1D          RunningAverage (const IntM1D& Array, const UnsignedS Count);
        static UnsignedS1D     RunningAverage (const UnsignedS1D& Array, const UnsignedS Count);
        static UnsignedM1D     RunningAverage (const UnsignedM1D& Array, const UnsignedS Count);
        static FloatS1D        RunningAverage (const FloatS1D& Array, const UnsignedS Count);
        static FloatM1D        RunningAverage (const FloatM1D& Array, const UnsignedS Count);





        static IntS1D          LinearRegression( const IntS1D& Array1, const IntS1D& Array2 );
        static IntM1D          LinearRegression( const IntM1D& Array1, const IntM1D& Array2 );
        static UnsignedS1D     LinearRegression( const UnsignedS1D& Array1, const UnsignedS1D& Array2 );
        static UnsignedM1D     LinearRegression( const UnsignedM1D& Array1, const UnsignedM1D& Array2 );
        static FloatS1D        LinearRegression( const FloatS1D& Array1, const FloatS1D& Array2 );
        static FloatM1D        LinearRegression( const FloatM1D& Array1, const FloatM1D& Array2 );



        static IntS1D          BestFitLine( const IntS1D& Array );
        static IntM1D          BestFitLine( const IntM1D& Array );
        static UnsignedS1D     BestFitLine( const UnsignedS1D& Array );
        static UnsignedM1D     BestFitLine( const UnsignedM1D& Array );
        static FloatS1D        BestFitLine( const FloatS1D& Array );
        static FloatM1D        BestFitLine( const FloatM1D& Array );




				static FloatS1D        BestFitSine( const FloatS1D& Array, const FloatS& Ft, const FloatS& Fs, const UnsignedS& N );
				static FloatM1D        BestFitSine( const FloatM1D& Array, const FloatM& Ft, const FloatM& Fs, const UnsignedM& N );




        static IntS            Sum (const IntS1D& Array);
        static IntS            Sum (const IntS2D& Array);
        static IntS            Sum (const IntS3D& Array);
        static IntM            Sum (const IntM1D& Array);
        static IntM            Sum (const IntM2D& Array);
        static IntM            Sum (const IntM3D& Array);
        static UnsignedS       Sum (const UnsignedS1D& Array);
        static UnsignedS       Sum (const UnsignedS2D& Array);
        static UnsignedS       Sum (const UnsignedS3D& Array);
        static UnsignedM       Sum (const UnsignedM1D& Array);
        static UnsignedM       Sum (const UnsignedM2D& Array);
        static UnsignedM       Sum (const UnsignedM3D& Array);
        static FloatS          Sum (const FloatS1D& Array);
        static FloatS          Sum (const FloatS2D& Array);
        static FloatS          Sum (const FloatS3D& Array);
        static FloatM          Sum (const FloatM1D& Array);
        static FloatM          Sum (const FloatM2D& Array);
        static FloatM          Sum (const FloatM3D& Array);



        static IntS            SumOfSquares (const IntS1D& Array);
        static IntS            SumOfSquares (const IntS2D& Array);
        static IntS            SumOfSquares (const IntS3D& Array);
        static IntM            SumOfSquares (const IntM1D& Array);
        static IntM            SumOfSquares (const IntM2D& Array);
        static IntM            SumOfSquares (const IntM3D& Array);
        static UnsignedS       SumOfSquares (const UnsignedS1D& Array);
        static UnsignedS       SumOfSquares (const UnsignedS2D& Array);
        static UnsignedS       SumOfSquares (const UnsignedS3D& Array);
        static UnsignedM       SumOfSquares (const UnsignedM1D& Array);
        static UnsignedM       SumOfSquares (const UnsignedM2D& Array);
        static UnsignedM       SumOfSquares (const UnsignedM3D& Array);
        static FloatS          SumOfSquares (const FloatS1D& Array);
        static FloatS          SumOfSquares (const FloatS2D& Array);
        static FloatS          SumOfSquares (const FloatS3D& Array);
        static FloatM          SumOfSquares (const FloatM1D& Array);
        static FloatM          SumOfSquares (const FloatM2D& Array);
        static FloatM          SumOfSquares (const FloatM3D& Array);



        static IntS            RMS (const IntS1D& Array);
        static IntS            RMS (const IntS2D& Array);
        static IntS            RMS (const IntS3D& Array);
        static IntM            RMS (const IntM1D& Array);
        static IntM            RMS (const IntM2D& Array);
        static IntM            RMS (const IntM3D& Array);
        static UnsignedS       RMS (const UnsignedS1D& Array);
        static UnsignedS       RMS (const UnsignedS2D& Array);
        static UnsignedS       RMS (const UnsignedS3D& Array);
        static UnsignedM       RMS (const UnsignedM1D& Array);
        static UnsignedM       RMS (const UnsignedM2D& Array);
        static UnsignedM       RMS (const UnsignedM3D& Array);
        static FloatS          RMS (const FloatS1D& Array);
        static FloatS          RMS (const FloatS2D& Array);
        static FloatS          RMS (const FloatS3D& Array);
        static FloatM          RMS (const FloatM1D& Array);
        static FloatM          RMS (const FloatM2D& Array);
        static FloatM          RMS (const FloatM3D& Array);



        static IntS            Sigma (const IntS1D& Array);
        static IntS            Sigma (const IntS2D& Array);
        static IntS            Sigma (const IntS3D& Array);
        static IntM            Sigma (const IntM1D& Array);
        static IntM            Sigma (const IntM2D& Array);
        static IntM            Sigma (const IntM3D& Array);
        static UnsignedS       Sigma (const UnsignedS1D& Array);
        static UnsignedS       Sigma (const UnsignedS2D& Array);
        static UnsignedS       Sigma (const UnsignedS3D& Array);
        static UnsignedM       Sigma (const UnsignedM1D& Array);
        static UnsignedM       Sigma (const UnsignedM2D& Array);
        static UnsignedM       Sigma (const UnsignedM3D& Array);
        static FloatS          Sigma (const FloatS1D& Array);
        static FloatS          Sigma (const FloatS2D& Array);
        static FloatS          Sigma (const FloatS3D& Array);
        static FloatM          Sigma (const FloatM1D& Array);
        static FloatM          Sigma (const FloatM2D& Array);
        static FloatM          Sigma (const FloatM3D& Array);


        static FloatS          Rnd ();


        static FloatS          Rnd (const FloatS& Value);
        static FloatS1D        Rnd (const FloatS1D& Value);
        static FloatS2D        Rnd (const FloatS2D& Value);
        //static FloatS3D        Rnd (const FloatS3D& Value);
        static FloatM          Rnd (const FloatM& Value);
        static FloatM1D        Rnd (const FloatM1D& Value);
        static FloatM2D        Rnd (const FloatM2D& Value);
        //static FloatM3D        Rnd (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static double          Rnd (double Value);
        // End.



        static void            Randomize (const IntS Seed);




        static FloatS1D        GenerateRamp(const UnsignedS& NumberOfSamples,const FloatS& StartValue,const FloatS& EndValue);

        static FloatM1D        GenerateRamp(const UnsignedS& NumberOfSamples,const FloatM& StartValue,const FloatM& EndValue);



        static FloatS1D        GenerateTriangle(const UnsignedS& NumberOfSamples,const FloatS& StartValue,
                                                const FloatS& PeakValue,const UnsignedS& PeakSample);
        static FloatM1D        GenerateTriangle(const UnsignedS& NumberOfSamples,const FloatM& StartValue,
                                                        const FloatM& PeakValue,const UnsignedM& PeakSample);



        static FloatS1D        ComplexFFT(const FloatS1D &Array);

        static FloatM1D        ComplexFFT(const FloatM1D &Array);


        static FloatS1D        InverseComplexFFT(const FloatS1D &Array);

        static FloatM1D        InverseComplexFFT(const FloatM1D &Array);


        static FloatS1D        FFT(const FloatS1D &Array);

        static FloatM1D        FFT(const FloatM1D &Array);



        static FloatS1D        InverseFFT(const FloatS1D &Array);

        static FloatM1D        InverseFFT(const FloatM1D &Array);



        static FloatS1D        MagFFT(const FloatS1D &Array);

        static FloatM1D        MagFFT(const FloatM1D &Array);



        static FloatS1D        PowerFFT(const FloatS1D &Array);

        static FloatM1D        PowerFFT(const FloatM1D &Array);

        static FloatS1D        ComplexPowerFFT(const FloatS1D &Array);

        static FloatM1D        ComplexPowerFFT(const FloatM1D &Array);




        static FloatS1D        FVM(const FloatS1D &Array, const UnsignedS &Harmonic);
        static FloatM1D        FVM(const FloatM1D &Array, const UnsignedS &Harmonic);
        static void            FVM(const FloatS1D &Array, const UnsignedS &Harmonic, FloatSRef Cosine, FloatSRef Sine);
        static void            FVM(const FloatM1D &Array, const UnsignedS &Harmonic, FloatMRef Cosine, FloatMRef Sine);



        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const IntS &NumHarmonics);
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const UnsignedS &NumHarmonics);
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const IntS &NumHarmonics);
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const UnsignedS &NumHarmonics);
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const IntS &NumHarmonics, FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage);
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const FloatS &SignalFrequency, const FloatS &SamplingFrequency, const UnsignedS &NumHarmonics, FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage);
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const IntS &NumHarmonics, FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage);
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const FloatM &SignalFrequency, const FloatM &SamplingFrequency, const UnsignedS &NumHarmonics, FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage);
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const UnsignedS &SignalFrequency, const UnsignedS &SamplingFrequency, const UnsignedS &NumHarmonics);
        static FloatS1D        DFTHarmonics(const FloatS1D &Array, const UnsignedS &SignalFrequency, const UnsignedS &SamplingFrequency, const UnsignedS &NumHarmonics, FloatSRef SignalRms, FloatSRef NonHarmonicRms, FloatSRef DcVoltage);
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const UnsignedM &SignalFrequency, const UnsignedM &SamplingFrequency, const UnsignedS &NumHarmonics);
        static FloatM1D        DFTHarmonics(const FloatM1D &Array, const UnsignedM &SignalFrequency, const UnsignedM &SamplingFrequency, const UnsignedS &NumHarmonics, FloatMRef SignalRms, FloatMRef NonHarmonicRms, FloatMRef DcVoltage);

        



        static FloatS1D        SineBin(const UnsignedS& NumberOfSamples,const FloatS& PeakAmplitude,const UnsignedS& Bin,
                                       const FloatS& Phase = 0.0,const BoolS& DoSinxCorrection = false);
        static FloatM1D        SineBin(const UnsignedS& NumberOfSamples,const FloatM& PeakAmplitude,const UnsignedM& Bin,
                                       const FloatM& Phase = FloatM(0.0),const BoolM& DoSinxCorrection = BoolM(false));
        static FloatS1D        SineBin(unsigned NumberOfSamples,double PeakAmplitude,unsigned Bin,
                                       double Phase = 0, bool DoSinxCorrection = false);


        static FloatS1D        SineFrequency(const FloatS& SampleRate,const UnsignedS& NumberOfSamples,const FloatS& PeakAmplitude,
                                   const FloatS&  Frequency,const FloatS& Phase = 0.0,const BoolS& DoSinxCorrection = false);

        static FloatM1D        SineFrequency(const FloatM& SampleRate,const UnsignedS& NumberOfSamples,const FloatM& PeakAmplitude,
                                           const FloatM& Frequency,const FloatM& Phase = FloatM(0.0),const BoolM& DoSinxCorrection = BoolM(false));
        



        static FloatS1D        UpSample(const FloatS1D& InputArray,const UnsignedS& SamplingRateRatio,UpSampleTypeS Type);

        static FloatM1D        UpSample(const FloatM1D& InputArray,const UnsignedS& SamplingRateRatio,UpSampleTypeS Type);



        static FloatS1D        Decimate(const FloatS1D& InputArray,const UnsignedS& SamplingRateRatio);

        static FloatM1D        Decimate(const FloatM1D& InputArray,const UnsignedS& SamplingRateRatio);



        static FloatS1D        UTPAverage(const FloatS1D& InputArray,const UnsignedS& UTPs);

        static FloatM1D        UTPAverage(const FloatM1D& InputArray,const UnsignedS& UTPs);


        static FloatS1D        MeasureFrequency(const FloatS1D& InputArray,const FloatS& SamplingFrequency,
                                   const FloatS& FrequencyOffset,FloatS1DRef OutputArray);
        static FloatM1D        MeasureFrequency(const FloatM1D& InputArray,const FloatM& SamplingFrequency,
                                   const FloatM& FrequencyOffset,FloatM1DRef OutputArray);
        static MeasureFrequencyResultsS MeasureFrequency(const FloatS1D& InputArray,const FloatS& SamplingFrequency,
                                 const FloatS& FrequencyOffset);
        static MeasureFrequencyResultsM MeasureFrequency(const FloatM1D& InputArray,const FloatM& SamplingFrequency,
                                 const FloatM& FrequencyOffset);
        


        

        static FloatS1D            BartlettWindow(const UnsignedS& NumberOfSamples);


        static FloatS1D            BlackmanWindow(const UnsignedS& NumberOfSamples);


        static FloatS1D            BlackmanHarrisWindow(const UnsignedS& NumberOfSamples);


        static FloatS1D         HammingWindow(const UnsignedS& NumberOfSamples);


        static FloatS1D         HannWindow(const UnsignedS& NumberOfSamples);


        static FloatS1D         Blackman3TermWindow(const UnsignedS& NumberOfSamples);


        static FloatS1D         RosenfeldWindow(const UnsignedS& NumberOfSamples);



        static FloatS              Correlation(const FloatS1D& InputArray1, const FloatS1D& InputArray2);
        static FloatM              Correlation(const FloatM1D& InputArray1, const FloatM1D& InputArray2);


        static FloatS1D         Correlated(const FloatS1D& InputArray1, const FloatS1D& InputArray2,
                                           const IntS& Start, const IntS& End);
        static FloatM1D         Correlated(const FloatM1D& InputArray1, const FloatM1D& InputArray2,
                                           const IntS& Start, const IntS& End);


        static FloatS1D         CorrelatedOpen(const FloatS1D& InputArray1, const FloatS1D& InputArray2,
                                               const IntS& Start, const IntS& End);
        static FloatM1D         CorrelatedOpen(const FloatM1D& InputArray1, const FloatM1D& InputArray2,
                                               const IntS& Start, const IntS& End);


        static FloatS1D         FirFilter(const FloatS1D& TimeDomain, const FloatS1D& Filter);      
        static FloatM1D         FirFilter(const FloatM1D& TimeDomain, const FloatM1D& Filter);


        static FloatS1D         FirFilterOpen(const FloatS1D& TimeDomain, const FloatS1D& Filter);
        static FloatM1D         FirFilterOpen(const FloatM1D& TimeDomain, const FloatM1D& Filter);


        static FloatS1D         Cpcm(const FloatS1D& TimeDomain );      
        static FloatM1D         Cpcm(const FloatM1D& TimeDomain );      


        static FloatS1D         Ppcm(const FloatS1D& TimeDomain );      
        static FloatM1D         Ppcm(const FloatM1D& TimeDomain );




        static FloatS1D        ComplexMultiply( const FloatS1D& Array1, const FloatS1D& Array2 );
        static FloatM1D        ComplexMultiply( const FloatM1D& Array1, const FloatM1D& Array2 );


        static FloatS1D        ComplexDivide( const FloatS1D& Array1, const FloatS1D& Array2 );
        static FloatM1D        ComplexDivide( const FloatM1D& Array1, const FloatM1D& Array2 );
        


        static FloatS SettlingTimeCalc(CalcTypeS CalcType,const FloatS1D& DataArray,const FloatS& SampleFreq,
        						const UnsignedS& Smoothing,const FloatS& SettledPct,FloatS1DRef OutputVsTime);
   		static FloatM SettlingTimeCalc(CalcTypeS CalcType,const FloatM1D& DataArray,const FloatM& SampleFreq,
        						const UnsignedM& Smoothing,const FloatM& SettledPct,FloatM1DRef OutputVsTime);
		
    };
    extern UTL_MATH MATH;       /* Instantiated class for "MATH.*" built-in functions */
		

}

