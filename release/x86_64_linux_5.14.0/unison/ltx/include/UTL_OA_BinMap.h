////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  BinMap.h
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
#include "UnisonVars.h"

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************


    class BinMap : public Object
    {

        public:
            BinMap();

            BinMap( const Object & );
            BinMap( const BinMap & );
            explicit BinMap( const MagicVar & );
            BinMap( const StringS & );
            BinMap( const char * );
            ~BinMap();


            BinMap & operator= ( const Object & );
            BinMap & operator= ( const BinMap & );
            OA_INHERIT_ASSIGN(Object);


            int  GetBinNumber( const Bin& BinObj ) const;

            void SetBinNumber( const Bin& BinObj, int Number );

            void RemoveBinNumber( const Bin& BinObj );


            int GetNumberOfBins() const;

            Bin GetBin( int Index ) const;


            static BinMap Find( const StringS & ); // finds an object by name
            static BinMap Find( const char * );    // finds an object by name

        private:
    };

} // namespace UTL
//------------------------------------------------------------------------------

