////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Bin.h
// Created: Monday January 28, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/28       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
#include <UnisonEnums.h>


// UTL namespace
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************

    // ENUM DECLARATIONS *******************************************************
    enum BIN_STATUS
    {
	PASS_BIN,      /* Passing bin status */
	FAIL_BIN       /* Failing bin status */
    };
    typedef EnumS<BIN_STATUS>   BinStatusS;

    // CLASS DECLARATION *******************************************************
    class Bin : public Object
    {
        public:

            Bin();

            Bin( const Object & );
            Bin( const Bin & );
            explicit Bin( const MagicVar & );
            Bin( const StringS & );
            Bin( const char * );
            ~Bin();


            Bin & operator= ( const Object & );
            Bin & operator= ( const Bin & );
            OA_INHERIT_ASSIGN(Object);


            int  GetBinNumber() const;

            void SetBinNumber( int Number );


            BinStatusS GetBinStatus() const;

            void       SetBinStatus( const BinStatusS& Stat );


            int  GetMaxCount() const;

            void SetMaxCount( int Count );


            int  GetSoftBinNumber() const;

            void SetSoftBinNumber( int Number );
            

            int  GetTotalCount() const;

            IntM GetBinCount() const;



            void Execute(const Sites &);




            static Bin Find( const StringS & ); // finds an object by name
            static Bin Find( const char * );    // finds an object by name

        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

