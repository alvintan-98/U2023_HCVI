////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:  SyncTable.h
// Created: Thursday December 10, 2009
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2009/12/10       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

#pragma once

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
#include "UnisonVars.h"

// UTL namespace
namespace UTL
{


    // ENUM DECLARATIONS *******************************************************
    enum SYNC_REF_TYPE
    {
        SYNC_REF_PIN,       // Pin based sync reference.
        SYNC_REF_PATTERN,   // Pattern based sync reference.
        SYNC_REF_NO_CONNECT // No connect sync reference
    };

    typedef EnumS<SYNC_REF_TYPE> SyncRefTypeS;

    // STRUCT DECLARATIONS *****************************************************
    struct SyncTableRowInfo
    {
        StringS SyncRefName;      // Name of the sync reference.
        SyncRefTypeS Type;        // The type of sync reference.
        PinML SourcePin;          // Pin designated as the trigger source.
        PinML DestinationPins;    // Pin or Pins designated to receive the trigger.
        bool GlobalFlag;          /* @brief Make a trigger connection from the SyncBus into the digital hardware.
                                       Supported on X-Series only. */
        char GroupId;             /* @brief Character to indicate common SyncBus latency
                                   requirements across different sync references.
                                   Supported on X-Series only. */
    };

    // CONSTANT DECLARATION ****************************************************

    // CLASS DECLARATION *******************************************************

    class SyncTable : public Object
    {
        public:

            SyncTable();
            SyncTable( const Object & );
            SyncTable( const SyncTable & );
            explicit SyncTable( const MagicVar & );
            SyncTable( const StringS & );
            SyncTable( const char * );
            ~SyncTable();

            SyncTable & operator= ( const Object & );
            SyncTable & operator= ( const SyncTable & );
            OA_INHERIT_ASSIGN(Object);


            static SyncTable Find( const StringS & ); // finds an object by name
            static SyncTable Find( const char * );    // finds an object by name


            int GetIdentifier() const;

            int GetNumberOfRows() const;

            SyncTableRowInfo GetRowInfo(int) const;
        private:
    };

} // namespace UTL
//------------------------------------------------------------------------------

