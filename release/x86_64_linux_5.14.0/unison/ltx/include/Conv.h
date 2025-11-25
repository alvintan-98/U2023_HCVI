// Container class for the conversion bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
    {



    enum UNITS_TYPE
        {
            UNITS_DEGREES,
            UNITS_RADIANS
        };
    typedef EnumS<UNITS_TYPE>       UnitsTypeS;


#undef BIG_ENDIAN
#undef LITTLE_ENDIAN


    enum ENDIAN_TYPE
        {
            BIG_ENDIAN,
            LITTLE_ENDIAN
        };

    typedef EnumS<ENDIAN_TYPE>       EndianTypeS;
    
    class UTL_CONV
    {
    public:





        static StringS         FloatToString (const FloatS& Value);
        static StringS1D       FloatToString (const FloatS1D& Value);
        static StringS2D       FloatToString (const FloatS2D& Value);
        //            static StringS3D       FloatToString (const FloatS3D& Value);
        static StringM         FloatToString (const FloatM& Value);
        static StringM1D       FloatToString (const FloatM1D& Value);
        static StringM2D       FloatToString (const FloatM2D& Value);
        //            static StringM3D       FloatToString (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static StringS         FloatToString (double Value);
        // End.


        
        static FloatS          StringToFloat (const StringS& Value);
        static FloatS1D        StringToFloat (const StringS1D& Value);
        static FloatS2D        StringToFloat (const StringS2D& Value);
        //            static FloatS3D        StringToFloat (const StringS3D& Value);
        static FloatM          StringToFloat (const StringM& Value);
        static FloatM1D        StringToFloat (const StringM1D& Value);
        static FloatM2D        StringToFloat (const StringM2D& Value);
        //            static FloatM3D        StringToFloat (const StringM3D& Value);
                

        
        static StringS         IntToString (const IntS& Value);
        static StringS1D       IntToString (const IntS1D& Value);
        static StringS2D       IntToString (const IntS2D& Value);
        //            static StringS3D       IntToString (const IntS3D& Value);
        static StringM         IntToString (const IntM& Value);
        static StringM1D       IntToString (const IntM1D& Value);
        static StringM2D       IntToString (const IntM2D& Value);
        //            static StringM3D       IntToString (const IntM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static StringS         IntToString (int Value);
        // End.
            

        
        static IntS            StringToInt (const StringS& Value);
        static IntS1D          StringToInt (const StringS1D& Value);
        static IntS2D          StringToInt (const StringS2D& Value);
        //            static IntS3D          StringToInt (const StringS3D& Value);
        static IntM            StringToInt (const StringM& Value);
        static IntM1D          StringToInt (const StringM1D& Value);
        static IntM2D          StringToInt (const StringM2D& Value);
        //            static IntM3D          StringToInt (const StringM3D& Value);
                

        
        static StringS         UnsignedToString (const UnsignedS& Value);
        static StringS1D       UnsignedToString (const UnsignedS1D& Value);
        static StringS2D       UnsignedToString (const UnsignedS2D& Value);
        //            static StringS3D       UnsignedToString (const UnsignedS3D& Value);
        static StringM         UnsignedToString (const UnsignedM& Value);
        static StringM1D       UnsignedToString (const UnsignedM1D& Value);
        static StringM2D       UnsignedToString (const UnsignedM2D& Value);
        //            static StringM3D       UnsignedToString (const UnsignedM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        static StringS         UnsignedToString (unsigned int Value);
        // End.


        
        static UnsignedS       StringToUnsigned (const StringS& Value);
        static UnsignedS1D     StringToUnsigned (const StringS1D& Value);
        static UnsignedS2D     StringToUnsigned (const StringS2D& Value);
        //            static UnsignedS3D     StringToUnsigned (const StringS3D& Value);
        static UnsignedM       StringToUnsigned (const StringM& Value);
        static UnsignedM1D     StringToUnsigned (const StringM1D& Value);
        static UnsignedM2D     StringToUnsigned (const StringM2D& Value);
        //            static UnsignedM3D     StringToUnsigned (const StringM3D& Value);
                

        
        static FloatS          FractionalToFloat (const IntS& Value, const UnsignedS& Bits);
        static FloatS1D        FractionalToFloat (const IntS1D& Value, const UnsignedS& Bits);
        static FloatS2D        FractionalToFloat (const IntS2D& Value, const UnsignedS& Bits);
        //            static FloatS3D        FractionalToFloat (const IntS3D& Value, const UnsignedS& Bits);
        static FloatM          FractionalToFloat (const IntM& Value, const UnsignedS& Bits);
        static FloatM1D        FractionalToFloat (const IntM1D& Value, const UnsignedS& Bits);
        static FloatM2D        FractionalToFloat (const IntM2D& Value, const UnsignedS& Bits);
        //            static FloatM3D        FractionalToFloat (const IntM3D& Value, const UnsignedS& Bits);
        static FloatS          FractionalToFloat (const IntS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatS1D        FractionalToFloat (const IntS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatS2D        FractionalToFloat (const IntS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatS3D        FractionalToFloat (const IntS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatM          FractionalToFloat (const IntM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatM1D        FractionalToFloat (const IntM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatM2D        FractionalToFloat (const IntM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatM3D        FractionalToFloat (const IntM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatS          FractionalToFloat (const UnsignedS& Value, const UnsignedS& Bits);
        static FloatS1D        FractionalToFloat (const UnsignedS1D& Value, const UnsignedS& Bits);
        static FloatS2D        FractionalToFloat (const UnsignedS2D& Value, const UnsignedS& Bits);
        //            static FloatS3D        FractionalToFloat (const UnsignedS3D& Value, const UnsignedS& Bits);
        static FloatM          FractionalToFloat (const UnsignedM& Value, const UnsignedS& Bits);
        static FloatM1D        FractionalToFloat (const UnsignedM1D& Value, const UnsignedS& Bits);
        static FloatM2D        FractionalToFloat (const UnsignedM2D& Value, const UnsignedS& Bits);
        //            static FloatM3D        FractionalToFloat (const UnsignedM3D& Value, const UnsignedS& Bits);
        static FloatS          FractionalToFloat (const UnsignedS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatS1D        FractionalToFloat (const UnsignedS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatS2D        FractionalToFloat (const UnsignedS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatS3D        FractionalToFloat (const UnsignedS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatM          FractionalToFloat (const UnsignedM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatM1D        FractionalToFloat (const UnsignedM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static FloatM2D        FractionalToFloat (const UnsignedM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatM3D        FractionalToFloat (const UnsignedM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
                            

                
        static IntS            FloatToFractionalInt (const FloatS& Value, const UnsignedS& Bits);
        static IntS1D          FloatToFractionalInt (const FloatS1D& Value, const UnsignedS& Bits);
        static IntS2D          FloatToFractionalInt (const FloatS2D& Value, const UnsignedS& Bits);
        //            static IntS3D          FloatToFractionalInt (const FloatS3D& Value, const UnsignedS& Bits);
        static IntM            FloatToFractionalInt (const FloatM& Value, const UnsignedS& Bits);
        static IntM1D          FloatToFractionalInt (const FloatM1D& Value, const UnsignedS& Bits);
        static IntM2D          FloatToFractionalInt (const FloatM2D& Value, const UnsignedS& Bits);
        //            static IntM3D          FloatToFractionalInt (const FloatM3D& Value, const UnsignedS& Bits);
        static IntS            FloatToFractionalInt (const FloatS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static IntS1D          FloatToFractionalInt (const FloatS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static IntS2D          FloatToFractionalInt (const FloatS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static IntS3D          FloatToFractionalInt (const FloatS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static IntM            FloatToFractionalInt (const FloatM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static IntM1D          FloatToFractionalInt (const FloatM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static IntM2D          FloatToFractionalInt (const FloatM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static IntM3D          FloatToFractionalInt (const FloatM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);

        static UnsignedS       FloatToFractionalUnsigned(const FloatS& Value, const UnsignedS& Bits);
        static UnsignedS1D     FloatToFractionalUnsigned(const FloatS1D& Value, const UnsignedS& Bits);
        static UnsignedS2D          FloatToFractionalUnsigned(const FloatS2D& Value, const UnsignedS& Bits);
        //            static UnsignedS3D          FloatToFractionalUnsigned(const FloatS3D& Value, const UnsignedS& Bits);
        static UnsignedM       FloatToFractionalUnsigned(const FloatM& Value, const UnsignedS& Bits);
        static UnsignedM1D     FloatToFractionalUnsigned(const FloatM1D& Value, const UnsignedS& Bits);
        static UnsignedM2D     FloatToFractionalUnsigned(const FloatM2D& Value, const UnsignedS& Bits);
        //            static UnsignedM3D          FloatToFractionalUnsigned(const FloatM3D& Value, const UnsignedS& Bits);
        static UnsignedS       FloatToFractionalUnsigned(const FloatS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static UnsignedS1D     FloatToFractionalUnsigned(const FloatS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static UnsignedS2D     FloatToFractionalUnsigned(const FloatS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static UnsignedS3D          FloatToFractionalUnsigned(const FloatS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static UnsignedM       FloatToFractionalUnsigned(const FloatM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static UnsignedM1D     FloatToFractionalUnsigned(const FloatM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        static UnsignedM2D     FloatToFractionalUnsigned(const FloatM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static UnsignedM3D          FloatToFractionalUnsigned(const FloatM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
                            


        
        static FloatS1D        CartesianToPolar (const FloatS1D& Array);
        static FloatS2D        CartesianToPolar (const FloatS2D& Array);
        static FloatM1D        CartesianToPolar (const FloatM1D& Array);
        static FloatM2D        CartesianToPolar (const FloatM2D& Array);
        static FloatS1D        CartesianToPolar (const FloatS1D& Array, const UnitsTypeS& AngleUnits);
        static FloatS2D        CartesianToPolar (const FloatS2D& Array, const UnitsTypeS& AngleUnits);
        static FloatM1D        CartesianToPolar (const FloatM1D& Array, const UnitsTypeS& AngleUnits);
        static FloatM2D        CartesianToPolar (const FloatM2D& Array, const UnitsTypeS& AngleUnits);
                            

        
        static FloatS1D        PolarToCartesian (const FloatS1D& Array);
        static FloatS2D        PolarToCartesian (const FloatS2D& Array);
        static FloatM1D        PolarToCartesian (const FloatM1D& Array);
        static FloatM2D        PolarToCartesian (const FloatM2D& Array);
        static FloatS1D        PolarToCartesian (const FloatS1D& Array, const UnitsTypeS& AngleUnits);
        static FloatS2D        PolarToCartesian (const FloatS2D& Array, const UnitsTypeS& AngleUnits);
        static FloatM1D        PolarToCartesian (const FloatM1D& Array, const UnitsTypeS& AngleUnits);
        static FloatM2D        PolarToCartesian (const FloatM2D& Array, const UnitsTypeS& AngleUnits);

                   

        
        static IntSL           ArrayToList (const IntS1D& Array);
        static IntML           ArrayToList (const IntM1D& Array);
        static UnsignedSL      ArrayToList (const UnsignedS1D& Array);
        static UnsignedML      ArrayToList (const UnsignedM1D& Array);
        static FloatSL         ArrayToList (const FloatS1D& Array);
        static FloatML         ArrayToList (const FloatM1D& Array);
        static StringSL        ArrayToList (const StringS1D& Array);
        static StringML        ArrayToList (const StringM1D& Array);
        

        
        static IntS1D          ListToArray (const IntSL& Array);
        static IntM1D          ListToArray (const IntML& Array);
        static UnsignedS1D     ListToArray (const UnsignedSL& Array);
        static UnsignedM1D     ListToArray (const UnsignedML& Array);
        static FloatS1D        ListToArray (const FloatSL& Array);
        static FloatM1D        ListToArray (const FloatML& Array);
        static StringS1D       ListToArray (const StringSL& Array);
        static StringM1D       ListToArray (const StringML& Array);
                            
        


        static IntS            FlipBits (const IntS& Value);
        static IntS1D          FlipBits (const IntS1D& Value);
        static IntS2D          FlipBits (const IntS2D& Value);
        static IntS3D          FlipBits (const IntS3D& Value);
        static IntM            FlipBits (const IntM& Value);
        static IntM1D          FlipBits (const IntM1D& Value);
        static IntM2D          FlipBits (const IntM2D& Value);
        //            static IntM3D          FlipBits (const IntM3D& Value);
        static UnsignedS       FlipBits (const UnsignedS& Value);
        static UnsignedS1D     FlipBits (const UnsignedS1D& Value);
        static UnsignedS2D     FlipBits (const UnsignedS2D& Value);
        //            static UnsignedS3D     FlipBits (const UnsignedS3D& Value);
        static UnsignedM       FlipBits (const UnsignedM& Value);
        static UnsignedM1D     FlipBits (const UnsignedM1D& Value);
        static UnsignedM2D     FlipBits (const UnsignedM2D& Value);
        //            static UnsignedM3D     FlipBits (const UnsignedM3D& Value);
        static UnsignedS       FlipBits (const UnsignedS& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        static UnsignedS1D     FlipBits (const UnsignedS1D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        static UnsignedS2D     FlipBits (const UnsignedS2D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        //            static UnsignedS3D     FlipBits (const UnsignedS3D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        static UnsignedM       FlipBits (const UnsignedM& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        static UnsignedM1D     FlipBits (const UnsignedM1D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        static UnsignedM2D     FlipBits (const UnsignedM2D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        //            static UnsignedM3D     FlipBits (const UnsignedM3D& Value, const UnsignedS& MSB, const UnsignedS& LSB);


        // New functions which should exclude ambiguous calls. Start.
        static unsigned int    FlipBits (unsigned int Value);
        // End.


        
        static UnsignedS1D     PackWords (const UnsignedS1D& Array);
        static UnsignedM1D     PackWords (const UnsignedM1D& Array);
        static UnsignedS1D     PackWords (const UnsignedS1D& Array, const EndianTypeS& EndianType);
        static UnsignedM1D     PackWords (const UnsignedM1D& Array, const EndianTypeS& EndianType);
                            

                
        static UnsignedS1D     UnpackWords (const UnsignedS1D& Array);
        static UnsignedM1D     UnpackWords (const UnsignedM1D& Array);
        static UnsignedS1D     UnpackWords (const UnsignedS1D& Array, const EndianTypeS& EndianType);
        static UnsignedM1D     UnpackWords (const UnsignedM1D& Array, const EndianTypeS& EndianType);

        

        
        static FloatS          VoltsTodBm(const FloatS& Volts, const FloatS& Impedance);
        static FloatS1D        VoltsTodBm(const FloatS1D& Volts, const FloatS& Impedance);
        static FloatS2D        VoltsTodBm(const FloatS2D& Volts, const FloatS& Impedance);
        static FloatS3D        VoltsTodBm(const FloatS3D& Volts, const FloatS& Impedance);
        static FloatM          VoltsTodBm(const FloatM& Volts, const FloatM& Impedance);
        static FloatM1D        VoltsTodBm(const FloatM1D& Volts, const FloatM& Impedance);
        static FloatM2D        VoltsTodBm(const FloatM2D& Volts, const FloatM& Impedance);
        static FloatM3D        VoltsTodBm(const FloatM3D& Volts, const FloatM& Impedance);
                

        
        static FloatS          dBmToVolts(const FloatS& dBm, const FloatS& Impedance);
        static FloatS1D        dBmToVolts(const FloatS1D& dBm, const FloatS& Impedance);
        static FloatS2D        dBmToVolts(const FloatS2D& dBm, const FloatS& Impedance);
        static FloatS3D        dBmToVolts(const FloatS3D& dBm, const FloatS& Impedance);
        static FloatM          dBmToVolts(const FloatM& dBm, const FloatM& Impedance);
        static FloatM1D        dBmToVolts(const FloatM1D& dBm, const FloatM& Impedance);
        static FloatM2D        dBmToVolts(const FloatM2D& dBm, const FloatM& Impedance);
        static FloatM3D        dBmToVolts(const FloatM3D& dBm, const FloatM& Impedance);
            

            
        static FloatS          MagRatioTodB(const FloatS& Ratio);
        static FloatS1D        MagRatioTodB(const FloatS1D& Ratio);
        static FloatS2D        MagRatioTodB(const FloatS2D& Ratio);
        static FloatS3D        MagRatioTodB(const FloatS3D& Ratio);
        static FloatM          MagRatioTodB(const FloatM& Ratio);
        static FloatM1D        MagRatioTodB(const FloatM1D& Ratio);
        static FloatM2D        MagRatioTodB(const FloatM2D& Ratio);
        static FloatM3D        MagRatioTodB(const FloatM3D& Ratio);

        // New functions which should exclude ambiguous calls. Start.
        static double		   MagRatioTodB(double Ratio);
        // End.


        
        static FloatS          dBToMagRatio(const FloatS& dB);
        static FloatS1D        dBToMagRatio(const FloatS1D& dB);
        static FloatS2D        dBToMagRatio(const FloatS2D& dB);
        static FloatS3D        dBToMagRatio(const FloatS3D& dB);
        static FloatM          dBToMagRatio(const FloatM& dB);
        static FloatM1D        dBToMagRatio(const FloatM1D& dB);
        static FloatM2D        dBToMagRatio(const FloatM2D& dB);
        static FloatM3D        dBToMagRatio(const FloatM3D& dB);

        // New functions which should exclude ambiguous calls. Start.
        static double		   dBToMagRatio(double dB);
        // End.


                
        static FloatS          MagRatioTodBc(const FloatS& Ratio);
        static FloatS1D        MagRatioTodBc(const FloatS1D& Ratio);
        static FloatS2D        MagRatioTodBc(const FloatS2D& Ratio);
        static FloatS3D        MagRatioTodBc(const FloatS3D& Ratio);
        static FloatM          MagRatioTodBc(const FloatM& Ratio);
        static FloatM1D        MagRatioTodBc(const FloatM1D& Ratio);
        static FloatM2D        MagRatioTodBc(const FloatM2D& Ratio);
        static FloatM3D        MagRatioTodBc(const FloatM3D& Ratio);

        // New functions which should exclude ambiguous calls. Start.
        static double		   MagRatioTodBc(double Ratio);
        // End.


        
        static FloatS          PowerRatioTodB(const FloatS& Ratio);
        static FloatS1D        PowerRatioTodB(const FloatS1D& Ratio);
        static FloatS2D        PowerRatioTodB(const FloatS2D& Ratio);
        static FloatS3D        PowerRatioTodB(const FloatS3D& Ratio);
        static FloatM          PowerRatioTodB(const FloatM& Ratio);
        static FloatM1D        PowerRatioTodB(const FloatM1D& Ratio);
        static FloatM2D        PowerRatioTodB(const FloatM2D& Ratio);
        static FloatM3D        PowerRatioTodB(const FloatM3D& Ratio);

        // New functions which should exclude ambiguous calls. Start.
        static double		   PowerRatioTodB(double Ratio);
        // End.


        
        static FloatS          dBToPowerRatio(const FloatS& dB);
        static FloatS1D        dBToPowerRatio(const FloatS1D& dB);
        static FloatS2D        dBToPowerRatio(const FloatS2D& dB);
        static FloatS3D        dBToPowerRatio(const FloatS3D& dB);
        static FloatM          dBToPowerRatio(const FloatM& dB);
        static FloatM1D        dBToPowerRatio(const FloatM1D& dB);
        static FloatM2D        dBToPowerRatio(const FloatM2D& dB);
        static FloatM3D        dBToPowerRatio(const FloatM3D& dB);
        static double		   dBToPowerRatio(double dB);


            
        static IntS1D          Gather1D(const IntS2D& Array2D, const UnsignedS& Index);
        static StringS1D       Gather1D(const StringS2D& Array2D, const UnsignedS& Index);
        static IntM1D          Gather1D(const IntM2D& Array2D, const UnsignedS& Index);
        static UnsignedS1D     Gather1D(const UnsignedS2D& Array2D, const UnsignedS& Index);
        static FloatS1D        Gather1D(const FloatS2D& Array2D, const UnsignedS& Index);
        static UnsignedM1D     Gather1D(const UnsignedM2D& Array2D, const UnsignedS& Index);
        static BoolS1D         Gather1D(const BoolS2D& Array2D, const UnsignedS& Index);
        static FloatM1D        Gather1D(const FloatM2D& Array2D, const UnsignedS& Index);
        static BoolM1D         Gather1D(const BoolM2D& Array2D, const UnsignedS& Index);
        static StringM1D       Gather1D(const StringM2D& Array2D, const UnsignedS& Index);
            

            
        static void            Scatter1D(const IntS1D& Array1D, IntS2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const UnsignedS1D& Array1D, UnsignedS2DRef Array2D, const UnsignedS& Index);    
        static void            Scatter1D(const FloatS1D& Array1D, FloatS2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const BoolS1D& Array1D, BoolS2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const StringS1D& Array1D, StringS2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const IntM1D& Array1D, IntM2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const UnsignedM1D& Array1D, UnsignedM2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const FloatM1D& Array1D, FloatM2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const BoolM1D& Array1D, BoolM2DRef Array2D, const UnsignedS& Index);
        static void            Scatter1D(const StringM1D& Array1D, StringM2DRef Array2D, const UnsignedS& Index);
                



        static void            MaskBits(const UnsignedS1D& InArray, const UnsignedS& Mask, const UnsignedS& MaskLen, const UnsignedS& Incr1, UnsignedS1DRef OutArray, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);
        static void            MaskBits(const UnsignedM1D& InArray, const UnsignedS& Mask, const UnsignedS& MaskLen, const UnsignedS& Incr1, UnsignedM1DRef OutArray, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);
    };
    extern UTL_CONV CONV;       /* Instantiated class for "CONV.*" built-in math conversion functions */
}        

