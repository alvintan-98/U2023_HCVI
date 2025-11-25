////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  Log.h
// Created: Tuesday January 22, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/22       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "UnisonVars.h"
#include "ObjectEnums.h"

// UTL namespace
typedef  void (*Callback)();
namespace UTL
{


    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************
    struct LogColumnInfo
    {
        StringS  Name;        /* Name or title of column.*/
        VarTypeS Type;        /* Data type of column.*/
        StringS  Units;       /* Expression units of column.*/
        BoolS Siteless;       /* True if siteless variables (versus multisite variables) are used.*/
    };

    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    class Log : public Object
    {
        public:

            Log();
            Log( const Object & );
            Log( const Log & );
            explicit Log( const MagicVar & );
            Log( const StringS & );
            Log( const char * );
            ~Log();

            Log & operator= ( const Object & );
            Log & operator= ( const Log & );
            OA_INHERIT_ASSIGN(Object);


            static Log Find( const StringS & ); // finds an object by name
            static Log Find( const char * );    // finds an object by name


            static Log Create(); // create an anonymous object
            static Log Create( const StringS & ); // create a named object
            static Log Create( const char * );    // create a named object


            StringS GetTitle() const;


            void SetTitle( const char* );
            void SetTitle( const StringS & );


            int            GetNumberOfColumns() const;


            LogColumnInfo GetColumnInfo( int ColIndex ) const;


            void           SetColumnInfo( int                   ColIndex,
                                          const LogColumnInfo& Info );


            int      GetNumberOfRows( int ColIndex ) const;
            int      GetNumberOfRows( SITE Site, int ColIndex ) const;


            int FindRow( int ColIndex, const BasicVar &Value, SITE site = NO_SITES, int Instance = 1 ) const;


            BasicVar GetValue( int ColIndex, int RowIndex ) const;
            FloatM   GetFloatValue( int ColIndex, int RowIndex ) const;
            FloatS   GetFloatValue( SITE site, int ColIndex, int RowIndex ) const;
            IntM     GetIntValue( int ColIndex, int RowIndex ) const;
            IntS     GetIntValue( SITE site, int ColIndex, int RowIndex ) const;
            UnsignedM     GetUnsignedValue( int ColIndex, int RowIndex ) const;
            UnsignedS     GetUnsignedValue( SITE site, int ColIndex, int RowIndex ) const;
            BoolM    GetBoolValue( int ColIndex, int RowIndex ) const;
            BoolS    GetBoolValue( SITE site, int ColIndex, int RowIndex ) const;
            PinML    GetPinValue( int ColIndex, int RowIndex ) const;
            StringM  GetStringValue( int ColIndex, int RowIndex ) const;
            StringS  GetStringValue( SITE site, int ColIndex, int RowIndex ) const;


            void     SetValue( int ColIndex, int RowIndex, const BasicVar& Value );
            void     SetValue( SITE Site, int ColIndex, int RowIndex, const BasicVar& Value );


            void Clear( int ColIndex, int RowIndex );


        private:
    };

    // FUNCTION DECLARATION ****************************************************
    Log CreateLog();
    Log CreateLog( const StringS & );
    Log CreateLog( const char* );

} // namespace UTL
//------------------------------------------------------------------------------

