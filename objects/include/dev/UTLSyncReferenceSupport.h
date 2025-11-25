/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include "dev/UTL_BaseWrapper.h"

/// @file
/// @brief Extended SyncTable object APIs
/// @defgroup SyncSupport Extended SyncTable support
/// @ingroup ModelSupport
/// @par Description
/// This file supplies extended services for managing trigger assignments and connections. The user 
/// object is the UTL::SyncTable object. The remainder of the support is found in the generic driver 
/// statements for most of the instruments.
///
/// @{


/// @brief Sync Reference Support
/// @par
/// The UTLSyncReferenceSupport object is derived from UTLBaseWrapper and contains extended services for
/// interfacing with the SyncTable object.

class UTLSyncReferenceSupport : public UTLBaseWrapper
{
  public:
    UTLSyncReferenceSupport (); ///< Constructor
    UTLSyncReferenceSupport (
                             const unsigned int ///< Object ID
                             ); ///< Constructor
    UTLSyncReferenceSupport (const UTLSyncReferenceSupport &); ///< Copy constructor
    ~UTLSyncReferenceSupport (); ///< Destructor

    UTLSyncReferenceSupport &operator = (const UTLSyncReferenceSupport &); ///< Assignment operator

    /////////////////////////////////
    /// This enum describes the type of a sync row
    /////////////////////////////////
    enum SyncType {
        InvalidSyncType,	///< Invalid type returned from GetType
        NoConnectType,		///< No connect - SyncTable does not want it connected
        PinSyncType,		///< Pin connection type (Pin Trigger)
        PatSyncType,		///< Pattern connection type (Pattern Trigger)
        AnySyncType,		///< Type doesn't matter, used for query
        AnyValidSyncType	///< Any valid type (not invalid or no connect)
    };

//////////////////////////////////////////////////
/// Get the sync table name.
//////////////////////////////////////////////////
    UTL::StringS GetSyncTableName() const;

//////////////////////////////////////////////////
/// Get the number of sync table rows.
//////////////////////////////////////////////////
    int GetNumSyncRefRows() const;

//////////////////////////////////////////////////
/// Get the sync name for a row.
//////////////////////////////////////////////////
    UTL::StringS GetSyncRefName(
        int rowIdx ///< sync table row index
        ) const;

//////////////////////////////////////////////////
/// Get the sync type for a row.
//////////////////////////////////////////////////
    SyncType GetSyncType(
        int rowIdx ///< sync table row index
        ) const;

//////////////////////////////////////////////////
/// Get the sync source pin for a row.
//////////////////////////////////////////////////
    UTL::PinML GetSourcePins(
        int rowIdx ///< sync table row index
        ) const;

//////////////////////////////////////////////////
/// Get the sync destination pins for a row.
//////////////////////////////////////////////////
    UTL::PinML GetDestinationPins(
        int rowIdx ///< sync table row index
        ) const;

//////////////////////////////////////////////////
/// Get the global flag for a row.
//////////////////////////////////////////////////
    bool GetGlobalFlag(
        int rowIdx ///< sync table row index
        ) const;

//////////////////////////////////////////////////
/// Get the group name for a row.
//////////////////////////////////////////////////
    UTL::StringS GetGroupName(
        int rowIdx ///< sync table row index
        ) const;

//////////////////////////////////////////////////
/// Get the group Id for a row.
//////////////////////////////////////////////////
    int GetGroupId(
        int rowIdx ///< sync table row index
        ) const;

//////////////////////////////////////////////////
/// Lookup the row for the given global syncref. Returns -1 if not found
//////////////////////////////////////////////////
    int GetSyncRefRowIndex (
        int globalSyncRefId ///< Global syncref ID number
        ) const;

//////////////////////////////////////////////////
/// Validate a sync name / sync type within the current sync table context
//////////////////////////////////////////////////
    static bool IsValidSyncName(
        const UTL::StringS& syncName, ///< SyncReference row name
        SyncType syncType ///< SyncReference type
        );

//////////////////////////////////////////////////
/// Get the type of the named sync within the current sync table context
//////////////////////////////////////////////////
    static UTLSyncReferenceSupport::SyncType GetSyncType(
        const UTL::StringS& syncName ///<  SyncReference row name
        );

//////////////////////////////////////////////////
/// Get the source pins of the named sync within the current sync table context
//////////////////////////////////////////////////
    static UTL::PinML GetSourcePins(
        const UTL::StringS& syncName ///<  SyncReference row name
        );

//////////////////////////////////////////////////
/// Get the destination pins of the named sync within the current sync table context
//////////////////////////////////////////////////
    static UTL::PinML GetDestinationPins(
        const UTL::StringS& syncName ///<  SyncReference row name
        );

//////////////////////////////////////////////////
/// Get the ID of the currently registered sync table
//////////////////////////////////////////////////
    static int GetCurrentSyncReferenceId();
};

/// @}
