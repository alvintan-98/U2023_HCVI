// Container class for the Codec BIFs.

#pragma once

#include "UnisonVars.h"



namespace UTL
{


    enum FORMAT10b
    {
        ONE_SYMBOL,          // write/read to/from 10bit array as 1 symbol per array element 
        TWO_SYMBOL          // write/read to/from 10bit array  as 2 symbols per array element
    };
    typedef EnumS<FORMAT10b>       Format10bS;
    
    enum RUNNING_DISPARITY
    {
        POS_DISPARITY = -1,   //  for the first symbol of the array used RD(running disparity) = -1 (pos disparity +2)
        NEG_DISPARITY = +1,   // for the first symbol of the array used RD = +1 (neg disparity -2)
        FORCE_POS_DISPARITY = 0   // for all symbols of the array used RD = -1
    };
    typedef EnumS<RUNNING_DISPARITY>       RunnnigDisparityS;

    class UTL_CODEC
    {
    public:



	// *********************************************************************
	// *********************************************************************
	// S1D Signatures
	// *********************************************************************
	// *********************************************************************


        static IntS1D ACode( const FloatS1D& expression );


        static FloatS1D ADecode( const IntS1D& expression );
        static FloatS1D ADecode( const UnsignedS1D& expression );


        static IntS1D MuCode( const FloatS1D& expression );


        static FloatS1D MuDecode( const IntS1D& expression );
        static FloatS1D MuDecode( const UnsignedS1D& expression );

	// *********************************************************************
	// *********************************************************************
	// M1D Signatures
	// *********************************************************************
	// *********************************************************************

        static IntM1D ACode( const FloatM1D& expression );

        static FloatM1D ADecode( const IntM1D& expression );
        static FloatM1D ADecode( const UnsignedM1D& expression );

        static IntM1D MuCode( const FloatM1D& expression );

        static FloatM1D MuDecode( const IntM1D& expression );
        static FloatM1D MuDecode( const UnsignedM1D& expression );


        static UnsignedS1D Encode8b10b(const UnsignedS1D& InputArray8b, const UnsignedS2D& CtrlSymbArray,
                                       Format10bS ArrFormat = ONE_SYMBOL, RunnnigDisparityS RD = POS_DISPARITY);
        static UnsignedM1D Encode8b10b(const UnsignedM1D& InputArray8b, const UnsignedM2D& CtrlSymbArray,
                                       Format10bS ArrFormat = ONE_SYMBOL, RunnnigDisparityS RD = POS_DISPARITY);

        static UnsignedS1D Decode10b8b(const UnsignedS1D& InputArray10b, UnsignedS2DRef CtrlSymbArray,
                                       UnsignedS& Error, Format10bS ArrFormat = ONE_SYMBOL);
        static UnsignedM1D Decode10b8b(const UnsignedM1D& InputArray10b, UnsignedM2DRef CtrlSymbArray,
                                       UnsignedM& Error, Format10bS ArrFormat = ONE_SYMBOL);


    }; // class UTL_CODEC

    extern UTL_CODEC CODEC;     /* Instantiated class for "CODEC.*" built-in math functions */
} // namespace UTL

