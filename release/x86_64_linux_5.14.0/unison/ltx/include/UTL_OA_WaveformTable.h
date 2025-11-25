////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  WaveformTable.h
// Created: Wednesday January 23, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/23       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************

#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"

// UTL namespace
namespace UTL
{
    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************



    class WaveformTable : public Object
    {
        public:

            WaveformTable();

            WaveformTable( const Object & );

            WaveformTable( const WaveformTable & );

            explicit WaveformTable( const MagicVar & );

            WaveformTable( const StringS & );

            WaveformTable( const char * );
            ~WaveformTable();

            WaveformTable & operator= ( const Object & );
            WaveformTable & operator= ( const WaveformTable & );
            OA_INHERIT_ASSIGN(Object);


            int    GetIdentifier() const;


            FloatM GetT0PeriodValue() const;
            

            FloatM GetT0FrequencyValue() const;
            

            FloatM GetClockPeriodValue(int clock_number) const;


            FloatM GetClockFrequencyValue(int clock_number) const;


            int              GetNumberOfRows() const;


            int              GetNumberOfSubRows(int main_row_index) const;


            WaveformRowInfo GetRowInfo( int row_index ) const;

            WaveformRowInfo GetRowInfo( int row_index, int sub_row_index ) const;


            static WaveformTable Find( const StringS & ); // finds an object by name

            static WaveformTable Find( const char * );    // finds an object by name


        private:
    };
} // namespace UTL
//------------------------------------------------------------------------------

