// Container class for the conversion bifs.

#pragma once

#include "UnisonVars.h"

namespace UTL
    {

    /** @file 
    @brief Defines @ref CONVAPIs "CONV.*" built-in math conversion functions */
    /** @addtogroup TRIG Trigonometry
    @{
    @ingroup MATHAPIs
    */
    enum UNITS_TYPE
        {
            UNITS_DEGREES,
            UNITS_RADIANS
        };
    typedef EnumS<UNITS_TYPE>       UnitsTypeS;
    /** @} TRIG */


#undef BIG_ENDIAN
#undef LITTLE_ENDIAN

    /** @addtogroup ARRANGE Array Pick and Place
    @{
    @ingroup MATHAPIs
    */
    enum ENDIAN_TYPE
        {
            BIG_ENDIAN,
            LITTLE_ENDIAN
        };

    typedef EnumS<ENDIAN_TYPE>       EndianTypeS;
    /** @} ARRANGE */
    
    /** @brief Class for @ref CONVAPIs "CONV.*" built-in math conversion functions */
    class UTL_CONV
    {
    public:

        /** @defgroup CONVAPIs Type Conversion
        @{
        @ingroup BIFS
                
        These APIs are used to convert between specific structured variable types.
        Many structured variable types have constructors to allow type casts
        and type promotion between types. For more information, see
        <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Unison_Test_Language&topic=subsection_Typecast">Type Casting</a>.
                
        @note CONV and VP Classes@n
        Some of the routines listed here use @ref CONVAPIs "CONV.",
        other routines use @ref VPAPIs "VP.".
        */

        /**
        @par Synopsis
        
        - Result = CONV.FloatToString (Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ StringS\, StringS1D\, StringS2D\, StringS3D\, StringM\, StringM1D\, StringM2D\, StringM3D }
             @cell{ O }
             @cell{ The decimal textual representation of the value }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an ASCII string for a given floating-point
        value. If an array is passed, the function is applied to each element/site of
        the array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating point value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The decimal textual representation of the value }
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
StringM1D OutArr = CONV.FloatToString(InArr);
        @endcode
        @par See also
        - StringToFloat() - Converts an ASCII string to a floating-point value.
        */

        static StringS         FloatToString (const FloatS& Value);
        /** See @ref FloatToString() */
        static StringS1D       FloatToString (const FloatS1D& Value);
        /** See @ref FloatToString() */
        static StringS2D       FloatToString (const FloatS2D& Value);
        //            static StringS3D       FloatToString (const FloatS3D& Value);
        /** See @ref FloatToString() */
        static StringM         FloatToString (const FloatM& Value);
        /** See @ref FloatToString() */
        static StringM1D       FloatToString (const FloatM1D& Value);
        /** See @ref FloatToString() */
        static StringM2D       FloatToString (const FloatM2D& Value);
        //            static StringM3D       FloatToString (const FloatM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref FloatToString() */
        static StringS         FloatToString (double Value);
        // End.

        /**
        @par Synopsis
        
        - Result = CONV.StringToFloat (Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS\, StringS1D\, StringS2D\, StringS3D\, StringM\, StringM1D\, StringM2D\, StringM3D Value  }
             @cell{ I }
             @cell{ A string starting with a decimal textual representation of a floating-point or integer number }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The floating-point representation of the string }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns a floating-point value representing the
        initial part of an ASCII string (up to a white space or a non-numeric
        character). If an array is passed, the function is applied to each element/site
        of the array and the result has the same dimensions and offsets as the
        argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A string starting with a decimal textual representation of a floating-point or integer number. A fault will be set if the numerical representation is out of the range of the return type or if the string is empty. No fault will be set in case precision is lost. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The integer representation of the string }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass an empty string.
        - #ERR_PARAMETER_OUT_OF_RANGE - The numerical representation of the string is out of the range of the return type.
        @par Examples
        @code
StringM1D InArr(10);
FloatM1D OutArr = CONV.StringToFloat(InArr);
        @endcode
        @par See also
        - FloatToString() - Converts a floating-point value to an ASCII string.
        */
        
        static FloatS          StringToFloat (const StringS& Value);
        /** See @ref StringToFloat() */
        static FloatS1D        StringToFloat (const StringS1D& Value);
        /** See @ref StringToFloat() */
        static FloatS2D        StringToFloat (const StringS2D& Value);
        //            static FloatS3D        StringToFloat (const StringS3D& Value);
        /** See @ref StringToFloat() */
        static FloatM          StringToFloat (const StringM& Value);
        /** See @ref StringToFloat() */
        static FloatM1D        StringToFloat (const StringM1D& Value);
        /** See @ref StringToFloat() */
        static FloatM2D        StringToFloat (const StringM2D& Value);
        //            static FloatM3D        StringToFloat (const StringM3D& Value);
                
        /**
        @par Synopsis
        
        - Result = CONV.IntToString (Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS\, int\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, IntM2D\, IntM3D Value  }
             @cell{ I }
             @cell{ An integer value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ StringS\, StringS1D\, StringS2D\, StringS3D\, StringM\, StringM1D\, StringM2D\, StringM3D }
             @cell{ O }
             @cell{ The decimal textual representation of the value }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an ASCII string for a given integer value.
        If an array is passed, the function is applied to each element/site of the
        array and the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ An integer value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The decimal textual representation of the value }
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
IntM1D InArr(10);
StringM1D OutArr = CONV.IntToString(InArr);
        @endcode
        @par See also
        - StringToInt() - Converts an ASCII string to an integer value.
        */
        
        static StringS         IntToString (const IntS& Value);
        /** See @ref IntToString() */
        static StringS1D       IntToString (const IntS1D& Value);
        /** See @ref IntToString() */
        static StringS2D       IntToString (const IntS2D& Value);
        //            static StringS3D       IntToString (const IntS3D& Value);
        /** See @ref IntToString() */
        static StringM         IntToString (const IntM& Value);
        /** See @ref IntToString() */
        static StringM1D       IntToString (const IntM1D& Value);
        /** See @ref IntToString() */
        static StringM2D       IntToString (const IntM2D& Value);
        //            static StringM3D       IntToString (const IntM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref IntToString() */
        static StringS         IntToString (int Value);
        // End.
            
        /**
        @par Synopsis
        
        - Result = CONV.StringToInt (Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS\, StringS1D\, StringS2D\, StringS3D\, StringM\, StringM1D\, StringM2D\, StringM3D Value  }
             @cell{ I }
             @cell{ A string starting with a decimal textual representation of a floating-point or integer number }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, IntM2D\, IntM3D }
             @cell{ O }
             @cell{ The integer representation of the string }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an integer value representing the initial
        part of an ASCII string (up to a white space or a non-numeric character). If an
        array is passed, the function is applied to each element/site of the array and
        the result has the same dimensions and offsets as the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A string starting with a decimal textual representation of a floating-point or integer number. A fault will be set if the numerical representation is out of the range of the return type or if the string is empty. If the string contains a floating-point value\, it will be truncated to the nearest integer not greater in absolute. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The integer representation of the string }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass an empty string.
        - #ERR_PARAMETER_OUT_OF_RANGE - The numerical representation of the string is out of the range of the return type.
        @par Examples
        @code
StringM1D InArr(10);
IntM1D OutArr = CONV.StringToInt(InArr);
        @endcode
        @par See also
        - IntToString() - Converts an integer value to an ASCII string.
        */
        
        static IntS            StringToInt (const StringS& Value);
        /** See @ref StringToInt() */
        static IntS1D          StringToInt (const StringS1D& Value);
        /** See @ref StringToInt() */
        static IntS2D          StringToInt (const StringS2D& Value);
        //            static IntS3D          StringToInt (const StringS3D& Value);
        static IntM            StringToInt (const StringM& Value);
        /** See @ref StringToInt() */
        static IntM1D          StringToInt (const StringM1D& Value);
        /** See @ref StringToInt() */
        static IntM2D          StringToInt (const StringM2D& Value);
        //            static IntM3D          StringToInt (const StringM3D& Value);
                
        /**
        @par Synopsis
        
        - Result = CONV.UnsignedToString (Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS\, unsigned int\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, UnsignedM\, UnsignedM1D\, UnsignedM2D\, UnsignedM3D Value  }
             @cell{ I }
             @cell{ An unsigned integer value }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ StringS\, StringS1D\, StringS2D\, StringS3D\, StringM\, StringM1D\, StringM2D\, StringM3D }
             @cell{ O }
             @cell{ The decimal textual representation of the value }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an ASCII string for a given unsigned
        integer value. If an array is passed, the function is applied to each
        element/site of the array and the result has the same dimensions and offsets as
        the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ An unsigned integer value }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The decimal textual representation of the value }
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
UnsignedM1D InArr(10);
StringM1D OutArr = CONV.UnsignedToString(InArr);
        @endcode
        @par See also
        - StringToUnsigned() - Converts an ASCII string to an unsigned integer value.
        */
        
        static StringS         UnsignedToString (const UnsignedS& Value);
        /** See @ref UnsignedToString() */
        static StringS1D       UnsignedToString (const UnsignedS1D& Value);
        /** See @ref UnsignedToString() */
        static StringS2D       UnsignedToString (const UnsignedS2D& Value);
        //            static StringS3D       UnsignedToString (const UnsignedS3D& Value);
        /** See @ref UnsignedToString() */
        static StringM         UnsignedToString (const UnsignedM& Value);
        /** See @ref UnsignedToString() */
        static StringM1D       UnsignedToString (const UnsignedM1D& Value);
        /** See @ref UnsignedToString() */
        static StringM2D       UnsignedToString (const UnsignedM2D& Value);
        //            static StringM3D       UnsignedToString (const UnsignedM3D& Value);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref UnsignedToString() */
        static StringS         UnsignedToString (unsigned int Value);
        // End.

        /**
        @par Synopsis
        
        - Result = CONV.StringToUnsigned (Value);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ StringS\, StringS1D\, StringS2D\, StringS3D\, StringM\, StringM1D\, StringM2D\, StringM3D Value  }
             @cell{ I }
             @cell{ A string starting with a decimal textual representation of a floating-point or integer number }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, UnsignedM\, UnsignedM1D\, UnsignedM2D\, UnsignedM3D }
             @cell{ O }
             @cell{ The unsigned integer representation of the string }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an unsigned integer value representing the
        initial part of an ASCII string (up to a white space or a non-numeric
        character). If an array is passed, the function is applied to each element/site
        of the array and the result has the same dimensions and offsets as the
        argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A string starting with a decimal textual representation of a floating-point or integer number. A fault will be set if the numerical representation is out of the range of the return type or of the string is empty. If the string contains a floating-point value\, it will be truncated to the nearest integer not greater in absolute. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The unsigned integer representation of the string }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass an empty string.
        - #ERR_PARAMETER_OUT_OF_RANGE - The numerical representation of the string is out of the range of the return type.
        @par Examples
        @code
StringM1D InArr(10);
UnsignedM1D OutArr = CONV.StringToUnsigned(InArr);
        @endcode
        @par See also
        - UnsignedToString() - Converts an unsigned integer value to an ASCII string.
        */
        
        static UnsignedS       StringToUnsigned (const StringS& Value);
        /** See @ref StringToUnsigned() */
        static UnsignedS1D     StringToUnsigned (const StringS1D& Value);
        /** See @ref StringToUnsigned() */
        static UnsignedS2D     StringToUnsigned (const StringS2D& Value);
        //            static UnsignedS3D     StringToUnsigned (const StringS3D& Value);
        /** See @ref StringToUnsigned() */
        static UnsignedM       StringToUnsigned (const StringM& Value);
        /** See @ref StringToUnsigned() */
        static UnsignedM1D     StringToUnsigned (const StringM1D& Value);
        /** See @ref StringToUnsigned() */
        static UnsignedM2D     StringToUnsigned (const StringM2D& Value);
        //            static UnsignedM3D     StringToUnsigned (const StringM3D& Value);
                
        /**
        @par Synopsis
        
        - Result = CONV.FractionalToFloat(Value, Bits);
        - Result = CONV.FractionalToFloat(Value, Bits, ScaleFactor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, IntM2D\, IntM3D\, UnsignedS\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, UnsignedM\, UnsignedM1D\, UnsignedM2D\, UnsignedM3D Value  }
             @cell{ I }
             @cell{ A right-aligned value in 2's complement format }
          @endrow
          @startrow
             @cell{ UnsignedS Bits }
             @cell{ I }
             @cell{ The number of significant bits in the value including the sign }
          @endrow
          @startrow
             @cell{ FloatS ScaleFactor }
             @cell{ I }
             @cell{ An optional scale factor }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ The floating-point representation of the value }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns a floating-point value for a given
        fractional value in 2's complement format. 
        @newline
        If an array is passed, the function
        is applied to each element/site of the array and the result has the same
        dimensions and offsets as the argument. If the scale factor is omitted, 1.0 is
        assumed. The conversion formula is the following.
        @newline
        float_value = (2's comp. integer_value) * ScaleFactor / (2^Bits)
        @newline
        For example, a 20-bit fractional value of 0x80000 will be
        converted to -1.0 assuming the default scale factor and 0x7FFFF will be
        converted to +0.999998. If the ScaleFactor is 5, the output numbers are 5 times bigger.
        @newline
        This routine is useful for interpreting ADC data. Note that if
        the ADC's output is not fractional (i.e. it's offset binary), the integer data
        can simply be converted through the cast operator:@newline
        FloatM1D FloatArr = (FloatM1D)IntArr;
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A right-aligned value in 2's complement format or an array of such values }
          @endrow
          @startrow
             @cell{ Bits }
             @cell{ The number of significant bits in the value including the sign (2..32) }
          @endrow
          @startrow
             @cell{ ScaleFactor }
             @cell{ A scale factor to multiply times the output values. 1.0 is assumed if not specified. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The floating-point representation of the value. It is in the range from -<i>ScaleFactor</i> to +<i>ScaleFactor</i> - 1LSB }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid number of bits is passed.
        @par Examples
        @code
UnsignedM1D InArr(10); 
UnsignedS SBits = 16;
FloatS Scale = 5V;
OutArrFloat = CONV.FractionalToFloat(InArr, SBits, Scale);
        @endcode
        @par See also
        - FloatToFractional() - Converts a floating-point value to 2's complement integer.
        */
        
        static FloatS          FractionalToFloat (const IntS& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatS1D        FractionalToFloat (const IntS1D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatS2D        FractionalToFloat (const IntS2D& Value, const UnsignedS& Bits);
        //            static FloatS3D        FractionalToFloat (const IntS3D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatM          FractionalToFloat (const IntM& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatM1D        FractionalToFloat (const IntM1D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatM2D        FractionalToFloat (const IntM2D& Value, const UnsignedS& Bits);
        //            static FloatM3D        FractionalToFloat (const IntM3D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatS          FractionalToFloat (const IntS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatS1D        FractionalToFloat (const IntS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatS2D        FractionalToFloat (const IntS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatS3D        FractionalToFloat (const IntS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatM          FractionalToFloat (const IntM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatM1D        FractionalToFloat (const IntM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatM2D        FractionalToFloat (const IntM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatM3D        FractionalToFloat (const IntM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatS          FractionalToFloat (const UnsignedS& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatS1D        FractionalToFloat (const UnsignedS1D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatS2D        FractionalToFloat (const UnsignedS2D& Value, const UnsignedS& Bits);
        //            static FloatS3D        FractionalToFloat (const UnsignedS3D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatM          FractionalToFloat (const UnsignedM& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatM1D        FractionalToFloat (const UnsignedM1D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatM2D        FractionalToFloat (const UnsignedM2D& Value, const UnsignedS& Bits);
        //            static FloatM3D        FractionalToFloat (const UnsignedM3D& Value, const UnsignedS& Bits);
        /** See @ref FractionalToFloat() */
        static FloatS          FractionalToFloat (const UnsignedS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatS1D        FractionalToFloat (const UnsignedS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatS2D        FractionalToFloat (const UnsignedS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatS3D        FractionalToFloat (const UnsignedS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatM          FractionalToFloat (const UnsignedM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatM1D        FractionalToFloat (const UnsignedM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FractionalToFloat() */
        static FloatM2D        FractionalToFloat (const UnsignedM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static FloatM3D        FractionalToFloat (const UnsignedM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
                            
        /**
        @par Synopsis
        
        - Result = CONV.FloatToFractionalInt (Value, Bits);
        - Result = CONV.FloatToFractionalInt (Value, Bits, ScaleFactor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ UnsignedS Bits }
             @cell{ I }
             @cell{ The number of significant bits in the value including the sign }
          @endrow
          @startrow
             @cell{ FloatS ScaleFactor }
             @cell{ I }
             @cell{ An optional scale factor }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS\, IntS1D\, IntS2D\, IntS3D\, IntM\, IntM1D\, IntM2D\, IntM3D }
             @cell{ O }
             @cell{ A right-aligned integer value in 2's complement format }
          @endrow
        @endtable
         
        - Result = CONV.FloatToFractionalUnsigned (Value, Bits);
        - Result = CONV.FloatToFractionalUnsigned (Value, Bits, ScaleFactor);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D Value  }
             @cell{ I }
             @cell{ A floating-point value }
          @endrow
          @startrow
             @cell{ UnsignedS Bits }
             @cell{ I }
             @cell{ The number of significant bits in the value including the sign }
          @endrow
          @startrow
             @cell{ FloatS ScaleFactor }
             @cell{ I }
             @cell{ An optional scale factor }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, UnsignedM\, UnsignedM1D\, UnsignedM2D\, UnsignedM3D }
             @cell{ O }
             @cell{ A right-aligned unsigned integer value in 2's complement format }
          @endrow
        @endtable
         
        @par Description
                  
        These routines return a fractional value in 2's complement
        format for a given floating-point value. If an array is passed, the function is
        applied to each element/site of the array and the result has the same
        dimensions and offsets as the argument. If the scale factor is omitted, 1.0 is
        assumed. The conversion formula is the following.@newline
        integer_value = floating_point_value / ScaleFactor * (2^Bits)
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ A floating-point value or an array. The values must be in the range from -<i>ScaleFactor</i> to +<i>ScaleFactor</i> }
          @endrow
          @startrow
             @cell{ Bits }
             @cell{ The number of significant bits in the value including the sign (2..32) }
          @endrow
          @startrow
             @cell{ ScaleFactor }
             @cell{ A scale factor used to divide the input prior to conversion to fractional. 1.0 is assumed if not specified.  }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A right-aligned integer value in 2's complement format or an array of such values }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - Invalid values have been passed.
        @par Examples
        @code
FloatM1D InArr(10);
UnsignedS SBits = 16;
FloatS Scale = 5V;
IntM1D OutArr = CONV.FloatToFractionalInt(InArr, SBits, Scale);
        @endcode
        @par See also
        - FractionalToFloat() - Converts a 2's complement integer to a floating-point value.
        */
                
        static IntS            FloatToFractionalInt (const FloatS& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static IntS1D          FloatToFractionalInt (const FloatS1D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static IntS2D          FloatToFractionalInt (const FloatS2D& Value, const UnsignedS& Bits);
        //            static IntS3D          FloatToFractionalInt (const FloatS3D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static IntM            FloatToFractionalInt (const FloatM& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static IntM1D          FloatToFractionalInt (const FloatM1D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static IntM2D          FloatToFractionalInt (const FloatM2D& Value, const UnsignedS& Bits);
        //            static IntM3D          FloatToFractionalInt (const FloatM3D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static IntS            FloatToFractionalInt (const FloatS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static IntS1D          FloatToFractionalInt (const FloatS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static IntS2D          FloatToFractionalInt (const FloatS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static IntS3D          FloatToFractionalInt (const FloatS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static IntM            FloatToFractionalInt (const FloatM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static IntM1D          FloatToFractionalInt (const FloatM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static IntM2D          FloatToFractionalInt (const FloatM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static IntM3D          FloatToFractionalInt (const FloatM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);

        /** See @ref FloatToFractionalInt() */
        static UnsignedS       FloatToFractionalUnsigned(const FloatS& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static UnsignedS1D     FloatToFractionalUnsigned(const FloatS1D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static UnsignedS2D          FloatToFractionalUnsigned(const FloatS2D& Value, const UnsignedS& Bits);
        //            static UnsignedS3D          FloatToFractionalUnsigned(const FloatS3D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static UnsignedM       FloatToFractionalUnsigned(const FloatM& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static UnsignedM1D     FloatToFractionalUnsigned(const FloatM1D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static UnsignedM2D     FloatToFractionalUnsigned(const FloatM2D& Value, const UnsignedS& Bits);
        //            static UnsignedM3D          FloatToFractionalUnsigned(const FloatM3D& Value, const UnsignedS& Bits);
        /** See @ref FloatToFractionalInt() */
        static UnsignedS       FloatToFractionalUnsigned(const FloatS& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static UnsignedS1D     FloatToFractionalUnsigned(const FloatS1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static UnsignedS2D     FloatToFractionalUnsigned(const FloatS2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static UnsignedS3D          FloatToFractionalUnsigned(const FloatS3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static UnsignedM       FloatToFractionalUnsigned(const FloatM& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static UnsignedM1D     FloatToFractionalUnsigned(const FloatM1D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        /** See @ref FloatToFractionalInt() */
        static UnsignedM2D     FloatToFractionalUnsigned(const FloatM2D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
        //            static UnsignedM3D          FloatToFractionalUnsigned(const FloatM3D& Value, const UnsignedS& Bits, const FloatS& ScaleFactor);
                            
        /** @} CONV */
        /** @addtogroup TRIG Trigonometry
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - Result = CONV.CartesianToPolar (Array);
        - Result = CONV.CartesianToPolar (Array, AngleUnits);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array  }
             @cell{ I }
             @cell{ An array of X and Y Cartesian coordinate pairs }
          @endrow
          @startrow
             @cell{ UnitsTypeS AngleUnits }
             @cell{ I }
             @cell{ #UNITS_DEGREES #UNITS_RADIANS }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D }
             @cell{ O }
             @cell{ An array of polar magnitude and angle pairs }
          @endrow
        @endtable
         
        @par Description
                  
        These routines return an array of polar coordinates for a given array
        of Cartesian coordinates. For one-dimensional arrays the input array order is
        X, Y, X, Y, etc., and the output array order is magnitude, angle, magnitude,
        angle, etc. For two-dimensional arrays the minor index indicates the coordinate
        pair and the major index indicates X/Y and magnitude/angle in the result. This
        function operates on all four quadrants. The result has the same dimensions and
        offsets as the input array.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @startcell 
                A one-dimensional array containing X-Y coordinate pairs or a two-dimensional array consisting of
                one array of X coordinates and another array of Y coordinates. The array size in the former case 
                must be even, otherwise a fault will be generated. 
             @endcell
          @endrow
          @startrow
             @cell{ AngleUnits }
             @cell{ The units for the angle values in the result. Degrees are assumed if this argument is omitted. }
          @endrow
          @startrow
             @cell{ Return }
             @startcell 
                A one-dimensional array containing magnitude-angle coordinate pairs or a two-dimensional array consisting 
                of one array of magnitude coordinates and another array of angle coordinates. The returned angle values are 
                in the range from -PI to +PI. 
             @endcell
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass a one-dimensional array of odd size.
        @par Examples
        @code
FloatM1D InArr(10);
FloatM1D OutArr = CONV.CartesianToPolar(InArr, UNITS_RADIANS);
        @endcode
        @par See also
        - PolarToCartesian() - Converts polar coordinates to Cartesian.
        */
        
        static FloatS1D        CartesianToPolar (const FloatS1D& Array);
        /** See @ref CartesianToPolar() */
        static FloatS2D        CartesianToPolar (const FloatS2D& Array);
        /** See @ref CartesianToPolar() */
        static FloatM1D        CartesianToPolar (const FloatM1D& Array);
        /** See @ref CartesianToPolar() */
        static FloatM2D        CartesianToPolar (const FloatM2D& Array);
        /** See @ref CartesianToPolar() */
        static FloatS1D        CartesianToPolar (const FloatS1D& Array, const UnitsTypeS& AngleUnits);
        /** See @ref CartesianToPolar() */
        static FloatS2D        CartesianToPolar (const FloatS2D& Array, const UnitsTypeS& AngleUnits);
        /** See @ref CartesianToPolar() */
        static FloatM1D        CartesianToPolar (const FloatM1D& Array, const UnitsTypeS& AngleUnits);
        /** See @ref CartesianToPolar() */
        static FloatM2D        CartesianToPolar (const FloatM2D& Array, const UnitsTypeS& AngleUnits);
                            
        /**
        @par Synopsis
        
        - Result = CONV. PolarToCartesian (Array);
        - Result = CONV. PolarToCartesian (Array, AngleUnits);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D Array  }
             @cell{ I }
             @cell{ An array of polar magnitude and angle pairs  }
          @endrow
          @startrow
             @cell{ UnitsTypeS AngleUnits }
             @cell{ I }
             @cell{ #UNITS_DEGREES #UNITS_RADIANS }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatS2D\, FloatM1D\, FloatM2D }
             @cell{ O }
             @cell{ An array of X and Y Cartesian coordinate pairs }
          @endrow
        @endtable
         
        @par Description
                  
        These routines return an array of Cartesian coordinates for a
        given array of polar coordinates. For one-dimensional arrays the input array
        order is magnitude, angle, magnitude, angle, etc., and the output array order
        is X, Y, X, Y, etc. For two-dimensional arrays the minor index indicates the
        coordinate pair and the major index indicates magnitude/angle and X/Y in the
        result. This function operates on all four quadrants. The result has the same
        dimensions and offsets as the input array.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A one-dimensional array containing magnitude-angle coordinate pairs or a two-dimensional array consisting of one array of magnitude coordinates and another array of angle coordinates. The array size in the former case must be even\, otherwise a fault will be generated. }
          @endrow
          @startrow
             @cell{ AngleUnits }
             @cell{ The units for the angle values in the input array. Degrees are assumed if this argument is omitted. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional array containing X-Y coordinate pairs or a two-dimensional array consisting of one array of X coordinates and another array of Y coordinates. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass a one-dimensional array of odd size.
        @par Examples
        @code
FloatM1D InArr(10);
FloatM1D OutArr = CONV.PolarToCartesian(InArr, UNITS_RADIANS);
        @endcode
        @par See also
        - CartesianToPolar() - Converts Cartesian coordinates to Polar.
        */
        
        static FloatS1D        PolarToCartesian (const FloatS1D& Array);
        /** See @ref PolarToCartesian() */
        static FloatS2D        PolarToCartesian (const FloatS2D& Array);
        /** See @ref PolarToCartesian() */
        static FloatM1D        PolarToCartesian (const FloatM1D& Array);
        /** See @ref PolarToCartesian() */
        static FloatM2D        PolarToCartesian (const FloatM2D& Array);
        /** See @ref PolarToCartesian() */
        static FloatS1D        PolarToCartesian (const FloatS1D& Array, const UnitsTypeS& AngleUnits);
        /** See @ref PolarToCartesian() */
        static FloatS2D        PolarToCartesian (const FloatS2D& Array, const UnitsTypeS& AngleUnits);
        /** See @ref PolarToCartesian() */
        static FloatM1D        PolarToCartesian (const FloatM1D& Array, const UnitsTypeS& AngleUnits);
        /** See @ref PolarToCartesian() */
        static FloatM2D        PolarToCartesian (const FloatM2D& Array, const UnitsTypeS& AngleUnits);
        /** @} TRIG */
        /** @addtogroup CONVAPIs
        @{
        @ingroup BIFS
        */
                   
        /**
        @par Synopsis
        
        - Result = CONV.ArrayToList (Array);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D\, StringS1D\, StringM1D Array  }
             @cell{ I }
             @cell{ A one-dimensional array }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntSL\, IntML\, UnsignedSL\, UnsignedML\, FloatSL\, FloatML\, StringSL\, StringML }
             @cell{ O }
             @cell{ A list }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns a list of values for a given array. The
        size of the list is equal to the size of the array and the index operator
        yields the same elements for the array and the list.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A one-dimensional array }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A list }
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
FloatML OutList = CONV.ArrayToList(InArr);
        @endcode
        @par See also
        - ListToArray() - Converts a list to array.
        */
        
        static IntSL           ArrayToList (const IntS1D& Array);
        /** See @ref ArrayToList() */
        static IntML           ArrayToList (const IntM1D& Array);
        /** See @ref ArrayToList() */
        static UnsignedSL      ArrayToList (const UnsignedS1D& Array);
        /** See @ref ArrayToList() */
        static UnsignedML      ArrayToList (const UnsignedM1D& Array);
        /** See @ref ArrayToList() */
        static FloatSL         ArrayToList (const FloatS1D& Array);
        /** See @ref ArrayToList() */
        static FloatML         ArrayToList (const FloatM1D& Array);
        /** See @ref ArrayToList() */
        static StringSL        ArrayToList (const StringS1D& Array);
        /** See @ref ArrayToList() */
        static StringML        ArrayToList (const StringM1D& Array);
        
        /**
        @par Synopsis
        
        - Result = CONV.ListToArray (List);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntSL\, IntML\, UnsignedSL\, UnsignedML\, FloatSL\, FloatML\, StringSL\, StringML List }
             @cell{ I }
             @cell{ A list }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D\, UnsignedS1D\, UnsignedM1D\, FloatS1D\, FloatM1D\, StringS1D\, StringM1D }
             @cell{ O }
             @cell{ A one-dimensional array }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an one-dimensional array for a given list
        of values. The size of the array is equal to the size of the list and the index
        operator yields the same elements for the array and the list.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A list }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional array }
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
FloatML InList(10);
FloatM1D OutArr = CONV.ListToArray (InList);
        @endcode
        @par See also
        - ArrayToList() - Converts an array to list.
        */
        
        static IntS1D          ListToArray (const IntSL& Array);
        /** See @ref ListToArray() */
        static IntM1D          ListToArray (const IntML& Array);
        /** See @ref ListToArray() */
        static UnsignedS1D     ListToArray (const UnsignedSL& Array);
        /** See @ref ListToArray() */
        static UnsignedM1D     ListToArray (const UnsignedML& Array);
        /** See @ref ListToArray() */
        static FloatS1D        ListToArray (const FloatSL& Array);
        /** See @ref ListToArray() */
        static FloatM1D        ListToArray (const FloatML& Array);
        /** See @ref ListToArray() */
        static StringS1D       ListToArray (const StringSL& Array);
        /** See @ref ListToArray() */
        static StringM1D       ListToArray (const StringML& Array);
                            
        
        /** @} CONV */
        /** @addtogroup BITS Bit Manipulation
        @{
        @ingroup MATHAPIs
        These routines allow more complicated bit manipulation than the standard
        bitwise operations ( NumericTypes::Structured_Variable_Bitwise_Operators() ).
        */
        /**
        @par Synopsis
        
        - Result = CONV.FlipBits (Value);
        - Result = CONV.FlipBits (Value, MSB, LSB);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS\, unsigned int\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, UnsignedM\, UnsignedM1D\, UnsignedM2D\, UnsignedM3D Value  }
             @cell{ I }
             @cell{ An integer value }
          @endrow
          @startrow
             @cell{ UnsignedS MSB }
             @cell{ I }
             @cell{ Indicates the MSB number (1..31) }
          @endrow
          @startrow
             @cell{ UnsignedS LSB }
             @cell{ I }
             @cell{ Indicates the LSB number (0..30) }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS\, unsigned int\, UnsignedS1D\, UnsignedS2D\, UnsignedS3D\, UnsignedM\, UnsignedM1D\, UnsignedM2D\, UnsignedM3D }
             @cell{ O }
             @cell{ An integer value where the bits are flipped }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an integer value in which the order of bits
        is reversed. If an array is passed, the function is applied to each
        element/site of the array and the result has the same dimensions and offsets as
        the argument.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Value }
             @cell{ An integer value }
          @endrow
          @startrow
             @cell{ MSB }
             @cell{ An optional MSB boundary. 31 is assumed if this argument is not specified. }
          @endrow
          @startrow
             @cell{ LSB }
             @cell{ An optional LSB boundary. 0 is assumed if this argument is not specified. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An integer value where the order of bits between the MSB and LSB boundaries (boundaries included) is reversed. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - An invalid MSB or LSB value has been passed.
        @par Examples
        @code
UnsignedM1D InArr(10);
UnsignedM1D OutArr = CONV.FlipBits(InArr);
        @endcode
        @par See also
        - MaskBits() - remove bits and optionally compress
        - UTL_MATH::Reverse() - reverse the order of array elements
        */
        static IntS            FlipBits (const IntS& Value);
        /** See @ref FlipBits() */
        static IntS1D          FlipBits (const IntS1D& Value);
        /** See @ref FlipBits() */
        static IntS2D          FlipBits (const IntS2D& Value);
        /** See @ref FlipBits() */
        static IntS3D          FlipBits (const IntS3D& Value);
        /** See @ref FlipBits() */
        static IntM            FlipBits (const IntM& Value);
        /** See @ref FlipBits() */
        static IntM1D          FlipBits (const IntM1D& Value);
        /** See @ref FlipBits() */
        static IntM2D          FlipBits (const IntM2D& Value);
        //            static IntM3D          FlipBits (const IntM3D& Value);
        /** See @ref FlipBits() */
        static UnsignedS       FlipBits (const UnsignedS& Value);
        /** See @ref FlipBits() */
        static UnsignedS1D     FlipBits (const UnsignedS1D& Value);
        /** See @ref FlipBits() */
        static UnsignedS2D     FlipBits (const UnsignedS2D& Value);
        //            static UnsignedS3D     FlipBits (const UnsignedS3D& Value);
        /** See @ref FlipBits() */
        static UnsignedM       FlipBits (const UnsignedM& Value);
        /** See @ref FlipBits() */
        static UnsignedM1D     FlipBits (const UnsignedM1D& Value);
        /** See @ref FlipBits() */
        static UnsignedM2D     FlipBits (const UnsignedM2D& Value);
        //            static UnsignedM3D     FlipBits (const UnsignedM3D& Value);
        /** See @ref FlipBits() */
        static UnsignedS       FlipBits (const UnsignedS& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        /** See @ref FlipBits() */
        static UnsignedS1D     FlipBits (const UnsignedS1D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        /** See @ref FlipBits() */
        static UnsignedS2D     FlipBits (const UnsignedS2D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        //            static UnsignedS3D     FlipBits (const UnsignedS3D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        /** See @ref FlipBits() */
        static UnsignedM       FlipBits (const UnsignedM& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        /** See @ref FlipBits() */
        static UnsignedM1D     FlipBits (const UnsignedM1D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        /** See @ref FlipBits() */
        static UnsignedM2D     FlipBits (const UnsignedM2D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        //            static UnsignedM3D     FlipBits (const UnsignedM3D& Value, const UnsignedS& MSB, const UnsignedS& LSB);
        /** @} BITS */
        /** @addtogroup ARRANGE
        @{
        @ingroup MATHAPIs
        */

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref FlipBits() */
        static unsigned int    FlipBits (unsigned int Value);
        // End.

        /**
        @par Synopsis
        
        - Result = CONV.PackWords (Array);
        - Result = CONV.PackWords (Array, EndianType);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D Value  }
             @cell{ I }
             @cell{ An integer array }
          @endrow
          @startrow
             @cell{ EndianTypeS EndianType }
             @cell{ I }
             @cell{ #BIG_ENDIAN #LITTLE_ENDIAN }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D }
             @cell{ O }
             @cell{ An integer array where the least significant halves of each two elements of the input array are packed into a single element }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an integer array, every element of which is
        composed of the least significant halves of two consecutive elements of the
        input array. The size of the input array must be even and the size of the
        result is half of it.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ An integer array. A fault will be set of its size is not even. }
          @endrow
          @startrow
             @cell{ EndianType }
             @cell{ Indicate the endian type:          
                    - #BIG_ENDIAN - The first of every two words will be 
                     written into the most significant word of the result. 
                     This is the default behavior if the argument is omitted.
                    - #LITTLE_ENDIAN - The second of every two words will be 
                     written into the most significant word of the result.  }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An integer array with packed words. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_INVALID_PARAMETER - An attempt is made to pass an array of odd size.
        @par Examples
        @code
IntM1D InArr(10);
IntM1D OutArr = CONV.PackWords(InArr);
        @endcode
        @par See also
        - UnpackWords() - Unpacks long words into words.
        */
        
        static UnsignedS1D     PackWords (const UnsignedS1D& Array);
        /** See @ref PackWords() */
        static UnsignedM1D     PackWords (const UnsignedM1D& Array);
        /** See @ref PackWords() */
        static UnsignedS1D     PackWords (const UnsignedS1D& Array, const EndianTypeS& EndianType);
        /** See @ref PackWords() */
        static UnsignedM1D     PackWords (const UnsignedM1D& Array, const EndianTypeS& EndianType);
                            
        /**
        @par Synopsis
        
        - Result = CONV.UnpackWords (Array);
        - Result = CONV.UnpackWords (Array, EndianType);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D Value  }
             @cell{ I }
             @cell{ An integer array }
          @endrow
          @startrow
             @cell{ EndianTypeS EndianType }
             @cell{ I }
             @cell{ #BIG_ENDIAN #LITTLE_ENDIAN }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D }
             @cell{ O }
             @cell{ An integer array where the two halves of each element of the input array are placed into two separate elements }
          @endrow
        @endtable
         
        @par Description
                  
        This routine returns an integer array, each element of which
        contains one half word of an element of the input array. The size of the output
        array is twice the size of the input array.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ An integer array }
          @endrow
          @startrow
             @cell{ EndianType }
             @cell{ Indicate the endian type:
                    - #BIG_ENDIAN - The first of every two words in the 
                     output array will hold the most significant half of 
                     the corresponding element (right-aligned) of the input array. 
                     This is the default behavior if the argument is omitted.
                    - #LITTLE_ENDIAN - The second of every two words in 
                     the output array will hold the most significant half
                     of the corresponding element (right-aligned) of the input array.  }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An integer array with unpacked words. }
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
IntM1D InArr(10);
IntM1D OutArr = CONV.UnpackWords(InArr);
        @endcode
        @par See also
        - PackWords() - Packs words into long words.
        */
                
        static UnsignedS1D     UnpackWords (const UnsignedS1D& Array);
        /** See @ref UnpackWords() */
        static UnsignedM1D     UnpackWords (const UnsignedM1D& Array);
        /** See @ref UnpackWords() */
        static UnsignedS1D     UnpackWords (const UnsignedS1D& Array, const EndianTypeS& EndianType);
        /** See @ref UnpackWords() */
        static UnsignedM1D     UnpackWords (const UnsignedM1D& Array, const EndianTypeS& EndianType);
        /** @} ARRANGE */
        /** @defgroup SCALE Signal Array Scaling
        @{
        @ingroup MATHAPIs
        */
        
        /**
        @par Synopsis
        
        - Result = CONV.VoltsTodBm (Volts, Impedance);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D Volts  }
             @cell{ I }
             @cell{ A floating-point value or floating-point array. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Impedance }
             @cell{ I }
             @cell{ A floating-point value. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A floating-point value\, or array of floating points. }
          @endrow
        @endtable
         
        @par Description
                  
        This routine converts the RMS voltage value given in the first
        parameter and the impedance in ohms in the second parameter into a dBm value.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Volts }
             @cell{ A floating-point value or array of values\, representing the voltage (RMS) to be converted. All non-positive voltage values produce an error. }
          @endrow
          @startrow
             @cell{ Impedance }
             @cell{ A floating-point value representing the impedance. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A floating-point value representation of the voltage and impedance in dBm relative to 1mW. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - A negative value has been passed.
        @par Examples
        @code
FloatS1D VoltageArr(10);
FloatS Impedance = 50Ohm;
FloatS1D dBmOutArr = CONV.VoltsTodBm(VoltageArr, Impedance);
        @endcode
        @par See also
        - dBmToVolts() - Converts dBm to volts.
         
        */
        
        static FloatS          VoltsTodBm(const FloatS& Volts, const FloatS& Impedance);
        /** See @ref VoltsTodBm() */
        static FloatS1D        VoltsTodBm(const FloatS1D& Volts, const FloatS& Impedance);
        /** See @ref VoltsTodBm() */
        static FloatS2D        VoltsTodBm(const FloatS2D& Volts, const FloatS& Impedance);
        /** See @ref VoltsTodBm() */
        static FloatS3D        VoltsTodBm(const FloatS3D& Volts, const FloatS& Impedance);
        /** See @ref VoltsTodBm() */
        static FloatM          VoltsTodBm(const FloatM& Volts, const FloatM& Impedance);
        /** See @ref VoltsTodBm() */
        static FloatM1D        VoltsTodBm(const FloatM1D& Volts, const FloatM& Impedance);
        /** See @ref VoltsTodBm() */
        static FloatM2D        VoltsTodBm(const FloatM2D& Volts, const FloatM& Impedance);
        /** See @ref VoltsTodBm() */
        static FloatM3D        VoltsTodBm(const FloatM3D& Volts, const FloatM& Impedance);
                
        /**
        @par Synopsis
        
        - Result = CONV.dBmToVolts (dBm, Impedance);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D dBm  }
             @cell{ I }
             @cell{ A floating-point value or floating-point array. }
          @endrow
          @startrow
             @cell{ FloatS\, FloatM Impedance }
             @cell{ I }
             @cell{ A floating-point value. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A floating-point value\, or array of floating points. }
          @endrow
        @endtable
         
        @par Description
                  
        This routine converts a dBm value, or array of values, and
        impedance into a RMS voltage value or array of RMS voltage values.
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ dBm }
             @cell{ A floating-point value\, or array\, representing the dBm value to be converted. }
          @endrow
          @startrow
             @cell{ Impedance }
             @cell{ A floating-point value representing the impedance. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A floating-point value\, or array\, representation of the RMS voltage. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - A negative value has been passed.
        @par Examples
        @code
FloatS1D InArr(10);
FloatS Impedance;
FloatS1D OutArr = CONV.dBmToVolts(InArr, Impedance);
        @endcode
        @par See also
        - VoltsTodBm() - Converts volts to dBm
        */
        
        static FloatS          dBmToVolts(const FloatS& dBm, const FloatS& Impedance);
        /** See @ref dBmToVolts() */
        static FloatS1D        dBmToVolts(const FloatS1D& dBm, const FloatS& Impedance);
        /** See @ref dBmToVolts() */
        static FloatS2D        dBmToVolts(const FloatS2D& dBm, const FloatS& Impedance);
        /** See @ref dBmToVolts() */
        static FloatS3D        dBmToVolts(const FloatS3D& dBm, const FloatS& Impedance);
        /** See @ref dBmToVolts() */
        static FloatM          dBmToVolts(const FloatM& dBm, const FloatM& Impedance);
        /** See @ref dBmToVolts() */
        static FloatM1D        dBmToVolts(const FloatM1D& dBm, const FloatM& Impedance);
        /** See @ref dBmToVolts() */
        static FloatM2D        dBmToVolts(const FloatM2D& dBm, const FloatM& Impedance);
        /** See @ref dBmToVolts() */
        static FloatM3D        dBmToVolts(const FloatM3D& dBm, const FloatM& Impedance);
            
        /**
        @par Synopsis
        
        - Result = CONV.MagRatioTodB (Volts);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D Volts  }
             @cell{ I }
             @cell{ A floating-point value or floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A floating-point value or array of floating points. }
          @endrow
        @endtable
         
        @par Description
                  
        This routine converts the either a voltage ratio or array of
        voltage ratios into a dB value using the following formula for 
        each ratio value:@newline
            dB = 20 * log(ratio)@newline
        The voltage values in the parameter should be in volts RMS. 
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Volts }
             @cell{ A floating-point value or array representing the magnitude RMS ratio to be converted. All non-positive voltage values produce an error. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A floating-point value or floating-point array representation of the dB value(s). }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - A negative value passed.
        @par Examples
        @code
FloatS1D InArr(10);
FloatS1D OutArr = CONV.MagRatioTodB(InArr);
        @endcode
        @par See also
        - dBToMagRatio() - Converts dB to magnitude RMS ratio.
        - MagRatioTodBc() - Converts a magnitude RMS ratio to dBc.
        */
            
        static FloatS          MagRatioTodB(const FloatS& Ratio);
        /** See @ref MagRatioTodB() */
        static FloatS1D        MagRatioTodB(const FloatS1D& Ratio);
        /** See @ref MagRatioTodB() */
        static FloatS2D        MagRatioTodB(const FloatS2D& Ratio);
        /** See @ref MagRatioTodB() */
        static FloatS3D        MagRatioTodB(const FloatS3D& Ratio);
        /** See @ref MagRatioTodB() */
        static FloatM          MagRatioTodB(const FloatM& Ratio);
        /** See @ref MagRatioTodB() */
        static FloatM1D        MagRatioTodB(const FloatM1D& Ratio);
        /** See @ref MagRatioTodB() */
        static FloatM2D        MagRatioTodB(const FloatM2D& Ratio);
        /** See @ref MagRatioTodB() */
        static FloatM3D        MagRatioTodB(const FloatM3D& Ratio);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref MagRatioTodB() */
        static double		   MagRatioTodB(double Ratio);
        // End.

        /**
        @par Synopsis
        
        - Result = CONV.dBToMagRatio (dB);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D dB }
             @cell{ I }
             @cell{ A floating-point value or floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A floating-point value\, or array of floating points. }
          @endrow
        @endtable
         
        @par Description
                  
        This function converts either a floating-point value or array of
        floating-point values into a magnitude RMS ratio using the following formula
        for each dB value:@newline
        ratio = 10 ^ (dB/20)
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ dB }
             @cell{ A floating-point value or array of floating-point values representing the dB value(s) to be converted. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A floating-point value or floating-point array representation of the magnitude RMS ratio. }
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
FloatS1D InArr(10);
FloatS1D OutArr = CONV.dBToMagRatio(InArr);
        @endcode
        @par See also
        - MagRatioTodB() - Converts magnitude RMS ratio to dB.
        */
        
        static FloatS          dBToMagRatio(const FloatS& dB);
        /** See @ref dBToMagRatio() */
        static FloatS1D        dBToMagRatio(const FloatS1D& dB);
        /** See @ref dBToMagRatio() */
        static FloatS2D        dBToMagRatio(const FloatS2D& dB);
        /** See @ref dBToMagRatio() */
        static FloatS3D        dBToMagRatio(const FloatS3D& dB);
        /** See @ref dBToMagRatio() */
        static FloatM          dBToMagRatio(const FloatM& dB);
        /** See @ref dBToMagRatio() */
        static FloatM1D        dBToMagRatio(const FloatM1D& dB);
        /** See @ref dBToMagRatio() */
        static FloatM2D        dBToMagRatio(const FloatM2D& dB);
        /** See @ref dBToMagRatio() */
        static FloatM3D        dBToMagRatio(const FloatM3D& dB);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref dBToMagRatio() */
        static double		   dBToMagRatio(double dB);
        // End.

        /**
        @par Synopsis
        
        - Result = CONV.MagRatioTodBc (Volts);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D Volts  }
             @cell{ I }
             @cell{ A floating-point value or floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A floating-point value or array of floating points. }
          @endrow
        @endtable
         
        @par Description
                  
        This routine converts the either a voltage ratio or array of
        voltage ratios into a dBc value, referenced to the largest value, using the
        following formula for each ratio value:@newline
            dB = 20 * log(ratio/max(ratios))@newline
        The voltage values in the parameter should be in volts RMS. 
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Volts }
             @cell{ A floating-point value or array representing the magnitude RMS ratio to be converted. All non-positive voltage values produce an error. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A floating-point value or floating-point array representation of the dBc value(s). }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - A negative value passed.
        @par Examples
        @code
FloatS1D InArr(10);
FloatS1D OutArr = CONV.MagRatioTodBc(InArr);
        @endcode
        @par See also
        - dBToMagRatio() - Converts dB to magnitude RMS ratio.
        - MagRatioTodB() - Converts magnitude RMS ratio to dB.
        */
                
        static FloatS          MagRatioTodBc(const FloatS& Ratio);
        /** See @ref MagRatioTodBc() */
        static FloatS1D        MagRatioTodBc(const FloatS1D& Ratio);
        /** See @ref MagRatioTodBc() */
        static FloatS2D        MagRatioTodBc(const FloatS2D& Ratio);
        /** See @ref MagRatioTodBc() */
        static FloatS3D        MagRatioTodBc(const FloatS3D& Ratio);
        /** See @ref MagRatioTodBc() */
        static FloatM          MagRatioTodBc(const FloatM& Ratio);
        /** See @ref MagRatioTodBc() */
        static FloatM1D        MagRatioTodBc(const FloatM1D& Ratio);
        /** See @ref MagRatioTodBc() */
        static FloatM2D        MagRatioTodBc(const FloatM2D& Ratio);
        /** See @ref MagRatioTodBc() */
        static FloatM3D        MagRatioTodBc(const FloatM3D& Ratio);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref MagRatioTodBc() */
        static double		   MagRatioTodBc(double Ratio);
        // End.

        /**
        @par Synopsis
        
        - Result = CONV.PowerRatioTodB (Ratio);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D FloatM2D\, FloatM3D Ratio }
             @cell{ I }
             @cell{ A floating-point value or floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A floating-point value or array of floating points. }
          @endrow
        @endtable
         
        @par Description
                  
        This function converts either a floating-point value or array of
        floating-point values into a dB value using the following formula for each
        ratio value:@newline
        dB = 10 * log(ratio)
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Ratio }
             @cell{ A floating-point value or array of floating-point values representing the power ratio to be converted. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A floating-point value or floating-point array representation of the dB value(s). }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - A negative value passed.
        @par Examples
        @code
FloatS1D InArr(10);
FloatS1D OutArr = CONV.PowerRatioTodB(InArr);
        @endcode
        @par See also
        - dBToPowerRatio() - Converts dB to power ratio.
        */
        
        static FloatS          PowerRatioTodB(const FloatS& Ratio);
        /** See @ref PowerRatioTodB() */
        static FloatS1D        PowerRatioTodB(const FloatS1D& Ratio);
        /** See @ref PowerRatioTodB() */
        static FloatS2D        PowerRatioTodB(const FloatS2D& Ratio);
        /** See @ref PowerRatioTodB() */
        static FloatS3D        PowerRatioTodB(const FloatS3D& Ratio);
        /** See @ref PowerRatioTodB() */
        static FloatM          PowerRatioTodB(const FloatM& Ratio);
        /** See @ref PowerRatioTodB() */
        static FloatM1D        PowerRatioTodB(const FloatM1D& Ratio);
        /** See @ref PowerRatioTodB() */
        static FloatM2D        PowerRatioTodB(const FloatM2D& Ratio);
        /** See @ref PowerRatioTodB() */
        static FloatM3D        PowerRatioTodB(const FloatM3D& Ratio);

        // New functions which should exclude ambiguous calls. Start.
        /** See @ref PowerRatioTodB() */
        static double		   PowerRatioTodB(double Ratio);
        // End.

        /**
        @par Synopsis
        
        - Result = CONV.dBToPowerRatio (dB);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D dB }
             @cell{ I }
             @cell{ A floating-point value or floating-point array. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS\, double\, FloatS1D\, FloatS2D\, FloatS3D\, FloatM\, FloatM1D\, FloatM2D\, FloatM3D }
             @cell{ O }
             @cell{ A floating-point value or array of floating points. }
          @endrow
        @endtable
         
        @par Description
                  
        This Function converts either a floating-point value or array of
        floating-point values into a power ratio using the following formula for each
        dB value:@newline
        ratio = 10 ^ (dB/10)
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ dB }
             @cell{ A floating-point value or array of floating-point values representing the dB value to be converted. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A floating-point value or floating-point array representation of the power ratio. }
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
FloatS1D InArr(10);
FloatS1D OutArr = CONV.dBToPowerRatio(InArr);
        @endcode
        @par See also
         - PowerRatioTodB() - Converts power ratio to dB.
        */
        
        static FloatS          dBToPowerRatio(const FloatS& dB);
        /** See @ref dBToPowerRatio() */
        static FloatS1D        dBToPowerRatio(const FloatS1D& dB);
        /** See @ref dBToPowerRatio() */
        static FloatS2D        dBToPowerRatio(const FloatS2D& dB);
        /** See @ref dBToPowerRatio() */
        static FloatS3D        dBToPowerRatio(const FloatS3D& dB);
        /** See @ref dBToPowerRatio() */
        static FloatM          dBToPowerRatio(const FloatM& dB);
        /** See @ref dBToPowerRatio() */
        static FloatM1D        dBToPowerRatio(const FloatM1D& dB);
        /** See @ref dBToPowerRatio() */
        static FloatM2D        dBToPowerRatio(const FloatM2D& dB);
        /** See @ref dBToPowerRatio() */
        static FloatM3D        dBToPowerRatio(const FloatM3D& dB);
        /** See @ref dBToPowerRatio() */
        static double		   dBToPowerRatio(double dB);
        /** @} SCALE */
        /** @addtogroup ARRANGE
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - Result = CONV.Gather1D (Array2D, Index);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS2D\, UnsignedS2D\, FloatS2D\, BoolS2D\, StringS2D\, IntM2D\, UnsignedM2D\, FloatM2D\, BoolM2D\, StringM2D Array2D  }
             @cell{ I }
             @cell{ A two-dimensional array }
          @endrow
          @startrow
             @cell{ UnsignedS Index }
             @cell{ I }
             @cell{ An integer index for the minor dimension of Array2D }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, BoolS1D\, StringS1D\, IntM1D\, UnsignedM1D\, FloatM1D\, BoolM1D\, StringM1D }
             @cell{ O }
             @cell{ A one-dimensional array. }
          @endrow
        @endtable
         
        @par Description
                  
        Gathers elements from Array2D[ ? , Index] and returns a one-dimensional
        array. A slice of the first dimension can be obtained by passing a slice to
        Gather1D. For example:@newline
        arr_out = Gather1D(arr.Slice(4,6), 3) returns a one-dimensional,
        3 element array equivalent to performing: @newline
         arr_out[0] = arr[4][3]; @newline
         arr_out[1] = arr[5][3]; @newline
         arr_out[2] = arr[6][3];
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array2D }
             @cell{ An two- dimensional array from which elements will be gathered.  }
          @endrow
          @startrow
             @cell{ Index }
             @cell{ An integer that specifies the minor index. An error occurs if Index is out of bounds. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A one-dimensional array with the gathered elements. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - Index is out of bounds.
        @par Examples
        @code
FloatS2D InArr(10, 10);
FloatS1D OutArr = CONV.Gather1D(InArr, 3);
        @endcode
        @par See also
        - Scatter1D() - Scatters elements from a one-dimensional array into a two-dimensional array.
        */
            
        static IntS1D          Gather1D(const IntS2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static StringS1D       Gather1D(const StringS2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static IntM1D          Gather1D(const IntM2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static UnsignedS1D     Gather1D(const UnsignedS2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static FloatS1D        Gather1D(const FloatS2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static UnsignedM1D     Gather1D(const UnsignedM2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static BoolS1D         Gather1D(const BoolS2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static FloatM1D        Gather1D(const FloatM2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static BoolM1D         Gather1D(const BoolM2D& Array2D, const UnsignedS& Index);
        /** See @ref Gather1D() */
        static StringM1D       Gather1D(const StringM2D& Array2D, const UnsignedS& Index);
            
        /**
        @par Synopsis
        
        - CONV.Scatter1D (Array1D, Array2D, Index);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, UnsignedS1D\, FloatS1D\, BoolS1D\, StringS1D\, IntM1D\, UnsignedM1D\, FloatM1D\, BoolM1D\, StringM1D Array1D }
             @cell{ I }
             @cell{ A one-dimensional array. }
          @endrow
          @startrow
             @cell{ IntS2D\, UnsignedS2D\, FloatS2D\, BoolS2D\, StringS2D\, IntM2D\, UnsignedM2D\, FloatM2D\, BoolM2D\, StringM2D Array2D  }
             @cell{ I }
             @cell{ A two-dimensional array. }
          @endrow
          @startrow
             @cell{ UnsignedS Index }
             @cell{ I }
             @cell{ Index of the minor dimension of the second array }
          @endrow
        @endtable
         
        @par Description
                  
        Scatters elements from Array1D into Array2D[?, Index]. 
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array1D  }
             @cell{ A one-dimensional array which contain elements to be scattered. }
          @endrow
          @startrow
             @cell{ Array2D }
             @cell{ A two-dimensional array into which elements from Array1D will be scattered. }
          @endrow
          @startrow
             @cell{ Index }
             @cell{ An integer specifying the minor index to scatter elements into. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - Index is out of bounds or the number of elements in Array1D is not equal to the size of the first dimension of Array2D.
        @par Examples
        @code
FloatS1D   InArr(10, 9.5V);
FloatS2D ScArray(10, 7, 3.5V);
CONV.Scatter1D(InArr, ScArray, 3);
        @endcode
        @par See also
        - Gather1D() - Gathers elements from two-dimensional array and returns a one-dimensional array.
        */
            
        static void            Scatter1D(const IntS1D& Array1D, IntS2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const UnsignedS1D& Array1D, UnsignedS2DRef Array2D, const UnsignedS& Index);    
        /** See @ref Scatter1D() */
        static void            Scatter1D(const FloatS1D& Array1D, FloatS2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const BoolS1D& Array1D, BoolS2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const StringS1D& Array1D, StringS2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const IntM1D& Array1D, IntM2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const UnsignedM1D& Array1D, UnsignedM2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const FloatM1D& Array1D, FloatM2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const BoolM1D& Array1D, BoolM2DRef Array2D, const UnsignedS& Index);
        /** See @ref Scatter1D() */
        static void            Scatter1D(const StringM1D& Array1D, StringM2DRef Array2D, const UnsignedS& Index);
                
        /** @} ARRANGE */
        /** @addtogroup BITS
        @{
        @ingroup MATHAPIs
        */
        /**
        @par Synopsis
        
        - CONV.MaskBits (InArray, %Mask, MaskLen, Incr1, OutArray, Start2, Incr2, Len);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D InArray }
             @cell{ I }
             @cell{ An unsigned integer array. }
          @endrow
          @startrow
             @cell{ UnsignedS %Mask }
             @cell{ I }
             @cell{ An unsigned integer value. }
          @endrow
          @startrow
             @cell{ UnsignedS MaskLen }
             @cell{ I }
             @cell{ An unsigned integer value. }
          @endrow
          @startrow
             @cell{ UnsignedS Incr1 }
             @cell{ I }
             @cell{ An unsigned integer value. }
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D OutArray }
             @cell{ I }
             @cell{ An unsigned integer array. }
          @endrow
          @startrow
             @cell{ UnsignedS Start2 }
             @cell{ I }
             @cell{ An unsigned integer value }
          @endrow
          @startrow
             @cell{ UnsignedS Incr2 }
             @cell{ I }
             @cell{ An unsigned integer value. }
          @endrow
          @startrow
             @cell{ UnsignedS Len }
             @cell{ I }
             @cell{ An unsigned integer value. }
          @endrow
        @endtable
         
        @par Description

        The MaskBits procedure
        performs a bit masking and compressing operation on InArray according to %Mask and
        MaskLen parameters. Results of this operation are written to consecutive
        elements of output array OutArray according to Start2 and Incr2.

        The masking and compressing algorithm is based on dividing the
        input array into Len frames of MaskLen bits length, starting from the low
        element of the array. The input array is treated as a single contiguous data
        stream, disregarding input array element boundaries. For each frame, MaskBits deletes bits in the frame
        corresponding to 0's in the %Mask value. 

        Frame data bits corresponding to 1's in
        the %Mask are preserved. Results of each iteration are compressed according to
        the %Mask value to the low order bits. If, for example, the 5th bit of %Mask is
        0 (and the 6th bit is 1), the 5th bit is skipped and the next bit from the
        input data is placed into the 5th bit position of the corresponding element in
        the output array.

        The Incr1 argument sets the stride, in MaskLen-bits-wide frames,
        used to stride through the input data.@newline 

        The MaskBits
        procedure fills OutArray in one of two ways, either Per-Element Output
        Mode or Bit Stream Output mode. The value of Incr2 defines which mode will be
        activated. 
        - If Incr2 is equal to zero, Bit Stream Output mode will be active.
        - If Incr2 is greater than zero, Per-Element Output mode will be active.
        
        @par Per-Element Output Mode
        In Per-Element Output Mode (Incr2 &gt; 0), masking and
        compressing algorithms are applied on the input array, for every frame of
        MaskLen bits. The results of consecutive iterations are placed into low order
        bits of consecutive elements of the output array OutArray. Start position
        Start2 and increment Incr2 denote which elements of OutArray will be set with
        the values of each frame. 
        @newline
        The size of OutArray must be large enough to
        accommodate Len elements starting at Start2 and stride of Incr2 i.e., equal to or
        greater than (Len - 1)*Incr2 + Start2.

        @par Bit Stream Output Mode
        In the Bit Stream Output Mode
        (Incr2 == 0), masking and compressing are executed as in Per- Element
        Output Mode. However, results are written to the output array as another bit
        stream. Parameter Start2 is ignored, the output stream always starts in the
        first output array element. In this mode, the length of OutArray must be large
        enough to hold Len * number of 1-bits in %Mask (where each OutArray element
        holds 32 bits).


        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ InArray }
             @cell{ Array of unsigned integers which this BIF performs a bit masking and compressing on according to %Mask and MaskLen. }
          @endrow
          @startrow
             @cell{ %Mask }
             @cell{ Unsigned integer specifying the mask to be used. }
          @endrow
          @startrow
             @cell{ MaskLen }
             @cell{ Unsigned integer value corresponding to the length (in bits) of each frame. Must not be greater than 32 and not less than 0. If the values 0 if given\, the value of 32 will be applied. }
          @endrow
          @startrow
             @cell{ Incr1 }
             @cell{ Unsigned integer value that sets the stride\, in MaskLen-bits-wide frames. }
          @endrow
          @startrow
             @cell{ OutArray }
             @cell{ Unsigned integer array in which the results of the mask are written to according to Start2 and Incr2. This array is filled in Per-Element Output Mode or Bit Stream Output Mode depending on the value of Incr2. }
          @endrow
          @startrow
             @cell{ Start2 }
             @cell{ Unsigned integer specifying which OutArray element contains the first result of the mask.}
          @endrow
          @startrow
             @cell{ Incr2 }
             @cell{ Unsigned integer value defining which mode to activate. If equal to 0 then Bit Stream Output mode will be activated. If greater than 0 Per-Element Output mode will be active. }
          @endrow
          @startrow
             @cell{ Len }
             @cell{ Unsigned integer value determining the number of frames the input array is to be divided. }
          @endrow
        @endtable
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - A parameter exceeds limits.
  
        @par Per-Element Output Mode Examples
                  
        @code
UnsignedS1D InArr(10);
InArr[0] = 0xAAFFBBFF;
InArr[1] = 0xCCFFDD67;
InArr[2] = 0xEEFF77FF;
InArr[3] = 0x11FF22FF;
UnsignedS1D OutArray(10);
CONV.MaskBits(InArr, 0xFF00, 16, 1, OutArray, 0, 1, 4);
// results are: 0xBB, 0xAA, 0xDD, 0xCC

// Change output start and stride:
CONV.MaskBits(InArr, 0xFF00, 16, 1, OutArray, 2, 2, 4);
// OutArray[2] = 0xBB, OutArray[4] = 0xAA,
// OutArray[6] = 0xDD, OutArray[8] = 0xCC
// All other elements set to 0.

// Change input stride to 2, skips alternate input frames:
CONV.MaskBits(InArr, 0xFF00, 16, 2, OutArray, 0, 1, 4);
// OutArray[0] = 0xBB, OutArray[1] = 0xDD,
// OutArray[2] = 0x77, OutArray[3] = 0x22

// User has data captured in a stream of contiguous data,
// and wants to divide it into array elements of 12 bits each:
InArr[0] = 0xAAFFBBFF; 
InArr[1] = 0xCCFFDD67;
CONV.MaskBits(InArr, 0xFFF, 12, 1, OutArray, 0, 1, 4);
// OutArray[0] = 0xBFF, OutArray[1] = 0xFFB,
// OutArray[2] = 0x7AA, OutArray[3] = 0xDD6
// Note that the third output result shows how the third bit-stream frame straddles
// the first and second input array elements.

// I-Q data, in which the I and Q data bits from the device
// output land in alternate positions in the data stream:
CONV.MaskBits(inputs,0xaaaaaaaa, 32, 1, I_data,0,1, len); 
CONV.MaskBits(inputs,0x55555555, 32, 1, Q_data,0,1, len);
        @endcode
        
        @par Per-Element Output Mode Examples
        
        @code
UnsignedS1D InArr(10);
InArr[0] = 0xAAFFBBFF;
InArr[1] = 0xCCFFDD67;
UnsignedS1D OutArray(10);
CONV.MaskBits(InArr, 0xFF00, 16, 1, OutArray, 0, 0, 4);
// OutArray[0] = 0xCCDDAABB, OutArray[1] = 0x0,
// OutArray[2] = 0x0, OutArray[3] = 0x0
        @endcode
        
        @par See also
        
        - FlipBits() - reverse the bit order
        */

        static void            MaskBits(const UnsignedS1D& InArray, const UnsignedS& Mask, const UnsignedS& MaskLen, const UnsignedS& Incr1, UnsignedS1DRef OutArray, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);
	    /** See @ref MaskBits() */
        static void            MaskBits(const UnsignedM1D& InArray, const UnsignedS& Mask, const UnsignedS& MaskLen, const UnsignedS& Incr1, UnsignedM1DRef OutArray, const UnsignedS& Start2, const UnsignedS& Incr2, const UnsignedS& Len);
        /** @} BITS */
    };
    extern UTL_CONV CONV;       /**< Instantiated class for @ref CONVAPIs "CONV.*" built-in math conversion functions */
}        

