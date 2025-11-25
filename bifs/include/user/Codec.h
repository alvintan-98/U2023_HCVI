// Container class for the Codec BIFs.

#pragma once

#include "UnisonVars.h"



namespace UTL
{
    /** @file
    @brief Defines @ref CODECAPIs "CODEC.*" built-in math functions */
    /** @brief Class for @ref CODECAPIs "CODEC.*" built-in math functions */

    enum FORMAT10b
    {
        ONE_SYMBOL,          ///< write/read to/from 10bit array as 1 symbol per array element 
        TWO_SYMBOL          ///< write/read to/from 10bit array  as 2 symbols per array element
    };
    typedef EnumS<FORMAT10b>       Format10bS;
    
    enum RUNNING_DISPARITY
    {
        POS_DISPARITY = -1,   ///<  for the first symbol of the array used RD(running disparity) = -1 (pos disparity +2)
        NEG_DISPARITY = +1,   ///< for the first symbol of the array used RD = +1 (neg disparity -2)
        FORCE_POS_DISPARITY = 0   ///< for all symbols of the array used RD = -1
    };
    typedef EnumS<RUNNING_DISPARITY>       RunnnigDisparityS;

    class UTL_CODEC
    {
    public:

    /** @defgroup CODECAPIs CODEC Math
    @{
    @ingroup MATHAPIs
    @par Overview

    The following built-in functions are available for CODEC companding
    and decompanding.
            
    See also @ref UTL_MATH::Cpcm() "Cpcm" and @ref UTL_MATH::Ppcm() "Ppcm" CODEC filtering routines.
    */

	// *********************************************************************
	// *********************************************************************
	// S1D Signatures
	// *********************************************************************
	// *********************************************************************

        /**
        @par Synopsis
        
        - Results = CODEC.ACode(Array)
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array }
             @cell{ I }
             @cell{ An array containing the numeric expression of a test signal or other data. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D }
             @cell{ O }
             @cell{ The input array encoded according to the A-law CODEC encoding law. }
          @endrow
        @endtable
         
        @par Description
                  
        The ACode function returns the value of Array encoded
        according to the A-law CODEC encoding law, represented as an array of integer
        type. Array is an array of float type. This function is typically
        used when the input array is the numeric expression of a test signal and the
        desired output is a sequence of codes for input into the decoder side of an
        A-law CODEC under test.@newline
        In order to facilitate comparison between A-law and mu-law
        devices, this function uses an A-law table in which the quanta values are twice
        those of a standard A-law table. For this reason, when the ACode function
        is executed, the values in the argument array must be twice those of standard
        A-law quanta. Likewise, when Unison decodes according to A-law using the ADec
        function, the resulting quanta values returned to the array elements are
        twice those of standard A-law specifications.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A single-site or multi-site float array containing the numeric expression of a test signal or other data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An integer array containing the input data encoded according to the A-law CODEC encoding law. }
          @endrow
        @endtable
         
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        No errors reported.
        @par Examples
        @code
FloatM1D InArr(1024);
IntM1D Results = CODEC.ACode (InArr);
        @endcode
        @par See also
        - ADecode() - Decode the data produced by ACode. 
        */
        static IntS1D ACode( const FloatS1D& expression );

        /**
        @par Synopsis
        
        - Results = CODEC.ADecode(Array)
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D Array }
             @cell{ I }
             @cell{ An array containing output from the encoder side of an A-law CODEC under test. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ The input array decoded according to the A-law CODEC decoding law. }
          @endrow
        @endtable
         
        @par Description
                  
        The ADecode function returns the value of Array decoded
        according to the A-law decoding law, represented as an array of float type.
        Array is an array of integer type. This function is typically used when the
        input array is read in from the encoder side of an A-law CODEC under test, and
        linear output is desired.@newline
        As noted with the ACode function, when Unison decodes according
        to A-law using the ADecode function, the resulting quanta values returned to
        the array elements are twice those of standard A-law specifications.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A single-site or multi-site integer array containing output from an A-law CODEC. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A float array containing the input data decoded according to the A-law CODEC decoding law. }
          @endrow
        @endtable
         
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - The parameter Array contains a code
        that is outside of the range 0..255.
        @par Examples
        @code
IntM1D DataIn(1024);
FloatM1D AnalogResults = CODEC.ADecode(DataIn);
        @endcode
        @par See also
        - ACode()
        */
        static FloatS1D ADecode( const IntS1D& expression );
        /** See @ref ADecode() */
        static FloatS1D ADecode( const UnsignedS1D& expression );

        /**
        @par Synopsis
        
        - Results = CODEC.MuCode(Array)
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D Array }
             @cell{ I }
             @cell{ An array containing the numeric expression of a test signal or other data. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D }
             @cell{ O }
             @cell{ The input array encoded according to the mu-law CODEC encoding law. }
          @endrow
        @endtable
         
        @par Description
                  
        The mucode function returns the value of Array encoded according
        to the mu255 CODEC encoding law, represented as an array of word type. Array is an
        array of float type. This function is typically used when the input array is
        the numeric representation of a test signal and the desired output is a
        sequence of codes for input into the decoder side of a m-law CODEC under test.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A single-site or multi-site float array containing the numeric expression of a test signal or other data. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ An integer array containing the input data encoded according to the mu-law CODEC encoding law. }
          @endrow
        @endtable
         
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        No errors reported.
        @par Examples
        @code
FloatM1D InArr(1024);
IntM1D Results = CODEC.MuCode (InArr);
        @endcode
        @par See also
        - MuDecode() - Decode the data produced by MuCode. 
        */
        static IntS1D MuCode( const FloatS1D& expression );

        /**
        @par Synopsis
        
        - Results = CODEC.MuDecode(Array)
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
          @endrow
          @startrow
             @cell{ IntS1D\, IntM1D Array }
             @cell{ I }
             @cell{ An array containing output from the encoder side of a mu-law CODEC under test. }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ FloatS1D\, FloatM1D }
             @cell{ O }
             @cell{ The input array decoded according to the mu-law CODEC decoding law. }
          @endrow
        @endtable
         
        @par Description
                  
        The MuDecode function returns the value of Array decoded
        according to the mu255 CODEC decoding law, represented as an array of float
        type. Array is an array of integer type. This function is typically used when
        the input array is read in from the encoder side of a mu-law CODEC under test,
        and linear output is desired.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Array }
             @cell{ A single-site or multi-site integer array containing output from a mu-law CODEC. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A float array containing the input data decoded according to the mu-law CODEC decoding law. }
          @endrow
        @endtable
         
        @par Context
        Not context dependent.
        @par Restrictions
        No restrictions apply.
        @par Errors
        - #ERR_PARAMETER_OUT_OF_RANGE - The input parameter Array contains a
        code that is outside of the range 0..255.
        @par Examples
        @code
IntM1D DataIn(1024);
FloatM1D AnalogResults = CODEC.MuDecode(DataIn);
        @endcode
        @par See also
        - MuCode()
        */
        static FloatS1D MuDecode( const IntS1D& expression );
        /** See @ref MuDecode() */
        static FloatS1D MuDecode( const UnsignedS1D& expression );

	// *********************************************************************
	// *********************************************************************
	// M1D Signatures
	// *********************************************************************
	// *********************************************************************

        /** See @ref ACode() */
        static IntM1D ACode( const FloatM1D& expression );

        /** See @ref ADecode() */
        static FloatM1D ADecode( const IntM1D& expression );
        /** See @ref ADecode() */
        static FloatM1D ADecode( const UnsignedM1D& expression );

        /** See @ref MuCode() */
        static IntM1D MuCode( const FloatM1D& expression );

        /** See @ref MuDecode() */
        static FloatM1D MuDecode( const IntM1D& expression );
        /** See @ref MuDecode() */
        static FloatM1D MuDecode( const UnsignedM1D& expression );

        /**
       @par Synopsis
       
       - RetArray10b = CODEC.Encode8b10b(InputArray8b, CtrlSymbArray, ArrFormat, RD);
       
       @starttable 
         @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Acceptable Values }
         @endrow
         @startrow
            @cell{ UnsignedS1D\, UnsignedM1D InputArray8b }
            @cell{ I }
            @cell{ Array of 8bit data symbols.}
         @endrow
         @startrow
            @cell{ UnsignedS2D\, UnsignedM2D CtrlSymbArray }
            @cell{ I }
            @cell{ Array of 8bit control symbols and the positions they have in InputArray8b. }
         @endrow
         @startrow
            @cell{ Format10bS ArrFormat }
            @cell{ I }
            @cell{ Enumeration that defines the packing format of RetArray10b array (selection from #FORMAT10b). }
         @endrow
         @startrow
            @cell{ RunningDisparityS RD }
            @cell{ I }
            @cell{ Enumeration that defines a running disparity value for the first or all symbols (selection from #RUNNING_DISPARITY). }
         @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D RetArray10b}
             @cell{ O }
             @cell{ Array of 10bit symbols. (1 or 2 per element) }
       @endtable
       
       @par Description
       
       This function encodes 8 bit data from InputArray8b according to 8b/10b encoding/decoding protocol 
       and writes the results (10 bit data) to RetArray10b. 
       The function inserts control symbols to RetArray10b according to the information stored in CntrlSymbolArray.
       If multiple control symbols are inserted at the same position of InputArray8b, 
       then control symbol positions in CntrlSymbolArray will have the same value (see the example below).
       8b10b standard is using 256 data symbol and 12 control symbols. 
       
       Table of control symbols.
       
       @starttable 
         @startrow
            @header{ K28.0 }
            @header{ K28.1 }
            @header{ K28.2 }
            @header{ K28.3 }
            @header{ K28.4 }
            @header{ K28.5 }
            @header{ K28.6 }
            @header{ K28.7 }
            @header{ K23.7 }
            @header{ K27.7 }
            @header{ K29.7 }
            @header{ K30.7 }
         @endrow
         @startrow
            @cell{ 28 }
            @cell{ 60 }
            @cell{ 92 }
            @cell{ 124 }
            @cell{ 156 }
            @cell{ 188 }
            @cell{ 220 }
            @cell{ 252 }
            @cell{ 247 }
            @cell{ 251 }
            @cell{ 253 }
            @cell{ 254 }
         @endrow
       @endtable
       
       @starttable 
         @startrow
            @header{ Argument }
            @header{ Description }
         @endrow
         @startrow
            @cell{ InputArray8b }
            @cell{ An array of 1 symbol per element. It stores 8bit data symbols. }
         @endrow
         @startrow
            @cell{ CtrlSymbArray }
            @cell{ An array that stores 8bit control symbols and the positions they have in InputArray8b.
                   CntrlSymbArray is a two dimensional array with dimensions [N][2]\, 
                   where information is stored as:       
                    - a[n][0] = position of control symbol in InputArray8b
                    - a[n][1] = control symbol }
         @endrow
         @startrow
            @cell{ ArrFormat }
            @cell{ Enumeration that defines the packing format of the RetArray10b array (selection from #FORMAT10b):
                  - #ONE_SYMBOL each symbol in 0 to 9 bits in each element of RetArray10b (default value).
                  - #TWO_SYMBOL the first symbol in 0 to 9 bits and the second symbol in 16 to 25 bits. }
         @endrow
         @startrow
            @cell{ RD }
            @cell{ RD(running disparity) defines which disparity (positive or negative) should
                    be used for the first or all symbols of InputArray8b (selection from #RUNNING_DISPARITY).
                    - #POS_DISPARITY  pos disparity(+2) for the first symbol (default value).
                    - #NEG_DISPARITY  neg disparity(-2) for the first symbol
                    - #FORCE_POS_DISPARITY pos disparity(+2) for ALL symbols of InputArray8b }
         @endrow
         @startrow
            @cell{ Return }
            @emptycell
         @endrow
         @startrow
            @cell{ RetArray10b }
            @cell{ An unsigned array of 10bit encoded symbols.
                   RetArray10b can be either an array of 1 symbol or 2 symbols per
                   element depending on the value of ArrFormat argument}
         @endrow
       @endtable
       
       @par Context
       
       Not context dependent.
       
       @par Restrictions
       
       No restrictions apply.
       
       @par Errors
       
        - #ERR_PARAMETER_OUT_OF_RANGE.
        - Non valid 8b control symbol occurred during encoding.
        - CtrlSymb position is wrong. It should not be less than previous position and more than InputArray8b size.
       
       @par Examples
       
       @code

UnsignedS1D InputArray(8);
// Assuming InputArray have next values: {data0, data1, data2, data3, data4, data5, data6, data7}
// Assuming that sequence of data in Array10b should be: 
//K28_0, K28_1, data0, data1, data2, 
//                | 
//                |_ Pos 0 in 8bit Array 
//K28_2, K28_3, data3, data4,
//                |
//                |_ Pos 3 in 8bit Array 
//K28_4, K28_5, data5, data6, data7, K28_6
//               |
//               |_ Pos 5 in 8bit Array 
// Filling CntrlSymbolArray
Unsigned21D CntrlSymbolArray(7,2);
CntrlSymbolArray[0][0] = 0; CntrlSymbolArray[0][1] = K28_0;
CntrlSymbolArray[1][0] = 0; CntrlSymbolArray[1][1] = K28_1;
CntrlSymbolArray[2][0] = 3; CntrlSymbolArray[2][1] = K28_2;
CntrlSymbolArray[3][0] = 3; CntrlSymbolArray[3][1] = K28_3;
CntrlSymbolArray[4][0] = 5; CntrlSymbolArray[4][1] = K28_4;
CntrlSymbolArray[5][0] = 5; CntrlSymbolArray[5][1] = K28_5;
CntrlSymbolArray[6][0] = 8; CntrlSymbolArray[6][1] = K28_6;
UnsignedS1D Array10b = CODEC.Encode8b10b(InputArray,CtrlSymbArray,ONE_SYMBOL,POS_DISPARITY);

       @endcode
       
       @par See Also
       
       - Decode10b8b() - decode 10bit data according to 8b/10b encoding/decoding protocol.
       */
        static UnsignedS1D Encode8b10b(const UnsignedS1D& InputArray8b, const UnsignedS2D& CtrlSymbArray,
                                       Format10bS ArrFormat = ONE_SYMBOL, RunnnigDisparityS RD = POS_DISPARITY);
        /** See @ref Encode8b10b() */
        static UnsignedM1D Encode8b10b(const UnsignedM1D& InputArray8b, const UnsignedM2D& CtrlSymbArray,
                                       Format10bS ArrFormat = ONE_SYMBOL, RunnnigDisparityS RD = POS_DISPARITY);
       /**
        @par Synopsis
       
       - RetArray8b = CODEC.Decode10b8b(InputArray10b, CtrlSymbArray, Error, ArrFormat);
       
       @starttable 
         @startrow
            @header{ Argument }
            @header{ In/Out }
            @header{ Acceptable Values }
         @endrow
         @startrow
            @cell{ UnsignedS1D\, UnsignedM1D InputArray10b }
            @cell{ I }
            @cell{ Array of 10bit symbols (1 or 2 per element).}
         @endrow
         @startrow
            @cell{ UnsignedS2D\, UnsignedM2D CtrlSymbArray }
            @cell{ O }
            @cell{ Array of 8bit control symbols and the positions they have in RetArray8b. }
         @endrow
         @startrow
            @cell{ UnsignedS\, UnsignedM Error }
            @cell{ O }
            @cell{ Error decoding type and position index in InputArray10b }
         @endrow
         @startrow
            @cell{ Format10bS ArrFormat }
            @cell{ I }
            @cell{ Enumeration that defines the packing format of the InputArray10b array (selection from #FORMAT10b). }
         @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
          @endrow
          @startrow
             @cell{ UnsignedS1D\, UnsignedM1D RetArray8b}
             @cell{ O }
             @cell{ Array of 8bit symbols.}
       @endtable
       
       @par Description
       
       This function decodes 10 bit data from InputArray10b according to 8b/10b encoding/decoding protocol 
       and writes the decoded data symbols to 8bit data RetArray8b and the decoded control symbols to CntrlSymbolArray.
       8b10b standard is using 256 data symbol and 12 control symbols.\n
       If an error is found (disparity error or non-valid symbol), decoding process is not interrupted and continued 
       until end of input array. Disparity checking in the input array is disabled after an error. The type of an error is reported by Error parameter.
               
       @starttable 
         @startrow
            @header{ Argument }
            @header{ Description }
         @endrow
         @startrow
            @cell{ InputArray10b }
            @cell{ An unsigned array of 10bit symbols (1 or 2 per element).
                   InputArray10b can be either an array of 1 symbol or 2 symbols per
                   element depending on the value of ArrFormat argument.}
         @endrow
         @startrow
            @cell{ CtrlSymbArray }
            @cell{ An array that stores 8bit control symbols and the positions they have in RetArray8b.
                   CntrlSymbArray is a two dimensional array with dimensions [N][2]\, 
                   where information is stored as:       
                    - a[n][0] = position of control symbol in RetArray8b
                    - a[n][1] = control symbol }
         @endrow
         @startrow
            @cell{ Error }
            @cell{ Returns type of the first error and its position in InputArray10b.\n
                    Format: bits 0\,1 showing the error type
                        - 00 - No errors
                        - 01 - disparity of symbol should be 0 or +/-2
                        - 10 - non-valid 10b symbol occurred during decoding\n
                    bits 2-31 - position of error in InputArray10b }
         @endrow
         @startrow
            @cell{ ArrFormat }
            @cell{ Enumeration that defines the packing format of the InputArray10b array (selection from #FORMAT10b):
                  - #ONE_SYMBOL each symbol in 0 to 9 bits in each element of InputArray10b (default value).
                  - #TWO_SYMBOL the first symbol in 0 to 9 bits and the second symbol in 16 to 25 bits.}
         @endrow
         @startrow
            @cell{ Return }
            @emptycell
         @endrow
         @startrow
            @cell{ RetArray8b }
            @cell{ An array of 1 symbol per element. It stores 8bit data symbols. }
         @endrow
       @endtable
       
       @par Context
       
       Not context dependent.
       
       @par Restrictions
       
       No restrictions apply.
       
       @par Errors
       
        - See Error parameter of the function.
       
       @par Examples
       
       @code
UnsignedS1D InputArray10b(15);
UnsignedS2D CntrlSymbolArray;
UnsignedS   Error;
// Assuming that sequence of data in InputArray10b is as follows: 
//K28_0, K28_1, data0, data1, data2, 
//                | 
//                |_ Pos 0 in RetArray8b 
//K28_2, K28_3, data3, data4,
//                |
//                |_ Pos 3 in RetArray8b 
//K28_4, K28_5, data5, data6, data7, K28_6
//               |
//               |_ Pos 5 in RetArray8b 
UnsignedS1D Array8b = CODEC.Decode10b8b(InputArray10b,CtrlSymbArray,Error,ONE_SYMBOL); 
// After decoding CntrlSymbolArray will have the following values: 
//CntrlSymbolArray[0][0] = 0; CntrlSymbolArray[0][1] = K28_0;
//CntrlSymbolArray[1][0] = 0; CntrlSymbolArray[1][1] = K28_1;
//CntrlSymbolArray[2][0] = 3; CntrlSymbolArray[2][1] = K28_2;
//CntrlSymbolArray[3][0] = 3; CntrlSymbolArray[3][1] = K28_3;
//CntrlSymbolArray[4][0] = 5; CntrlSymbolArray[4][1] = K28_4;
//CntrlSymbolArray[5][0] = 5; CntrlSymbolArray[5][1] = K28_5;
//CntrlSymbolArray[6][0] = 8; CntrlSymbolArray[6][1] = K28_6;
// Array8b will have: {data0, data1, data2, data3, data4, data5, data6, data7}
// Check error
if (Error > 0)
{
  UnsignedS ErrorType = Error & 3;
  UnsignedS ErrorIndex = Error >> 2;
  if (ErrorType == 1) 
    // disparity of symbol should be 0 or +/- 2
  if (ErrorType == 2) 
   // non-valid 10b symbol occurred during decoding
}
       @endcode
       
       @par See Also
       
       - Encode8b10b() - encode 8bit data according to 8b/10b encoding/decoding protocol.
       */
        static UnsignedS1D Decode10b8b(const UnsignedS1D& InputArray10b, UnsignedS2DRef CtrlSymbArray,
                                       UnsignedS& Error, Format10bS ArrFormat = ONE_SYMBOL);
        /** See @ref Decode10b8b() */
        static UnsignedM1D Decode10b8b(const UnsignedM1D& InputArray10b, UnsignedM2DRef CtrlSymbArray,
                                       UnsignedM& Error, Format10bS ArrFormat = ONE_SYMBOL);

        /** @} */

    }; // class UTL_CODEC

    extern UTL_CODEC CODEC;     /**< Instantiated class for @ref CODECAPIs "CODEC.*" built-in math functions */
} // namespace UTL

