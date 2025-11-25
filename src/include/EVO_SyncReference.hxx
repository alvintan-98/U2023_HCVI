#pragma once
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala (niraj)
// Module:      EVO_SyncReference.hxx
// Created:     Thursday October 04, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/04/07       Initial implementation
//______________________________________________________________________________
//
// Definition for member functions for class:
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/4gl/class/SyncReference/EVO_SyncReference.cxx
//
////////////////////////////////////////////////////////////////////////////////
    
// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#ifndef SYMTAB_HXX
#include <symtab.hxx>
#endif

#ifndef EV_DIGITALBASE_HXX
#include <EV_DigitalBase.hxx>
#endif

enum EV_SYNCREF_CADENCE_Status {
    EV_SRC_STATUS_GOOD             = 0x0000,
    EV_SRC_STATUS_NO_CONNECT       = 0x0001,
    EV_SRC_STATUS_BAD_SYNCREF_NAME = 0x0002,
    EV_SRC_STATUS_BAD_SYNCREF_PGID = 0x0004,
    EV_SRC_STATUS_RESOLVE_ERROR    = 0x0008,
    EV_SRS_STATUS_NO_GLOBAL_FLAG   = 0x0010,
    EV_SRS_STATUS_NO_SYNCREF       = 0x0020,
    EV_SRS_STATUS_NO_PATSETUP      = 0x0040,
    EV_SRS_STATUS_NO_SRNAME_IN_PAT = 0x0080,
    EV_SRC_DIGITAL_FAULT_ERROR     = 0x0100
};

// CONSTANT DECLARATION ********************************************************

#define EVs_SYNC_REF_TYPE_NAME "SyncType"
#define EVs_SYNC_REF_DEFAULT_GROUP_ID ' '
#define EVSR_TR_ROW_INDEX -2

enum ev_SyncRefTypes {	// Bit-Field enumeration
    EVSR_NoConnect     = 0x0001,	// No connection
    EVSR_Pin           = 0x0002,	// Pin controlled connection
    EVSR_Pattern       = 0x0004,	// Pattern controlled connection
    EVSR_SkipRTVRows   = 0x0008,	// Skip syncrefs with runtime-variant pins (e.g. RF32 pins)
    EVSR_OnlyRTVRows   = 0x0010,	// Only syncrefs with runtime-variant pins (e.g. RF32 pins)
    EVSR_AllTypes      = (EVSR_NoConnect | EVSR_Pin | EVSR_Pattern),
    EVSR_AllValidTypes = (EVSR_Pin | EVSR_Pattern)
};

enum EV_SR_Col_DataFields {	// used to identify the different data fields of the SyncRef container object
    EV_SR_COL_NAME,		// addresses the SyncRefName
    EV_SR_COL_SOURCE_TYPE,	// addresses the SourceType
    EV_SR_COL_SOURCE_PIN,	// addresses the SourcePin
    EV_SR_COL_DESTINATION_PINS,	// addresses the Destination Pins
    EV_SR_COL_GLOBAL_FLAG,	// addresses the Global Flag
    EV_SR_COL_GROUP_ID,		// addresses the GroupId
    EV_SR_COL_LAST_DATA_FIELD
};

enum EV_SR_Status_Flags {
    EV_SR_STATUS_VIRGIN                      = 0x0000,
    EV_SR_STATUS_INITIAL_STATE               = 0x0001,
    EV_SR_STATUS_INCREMENTAL_CHANGE          = 0x0002,
    EV_SR_STATUS_ERROR_STATE                 = 0x1000
};

// CLASS DECLARATION ***********************************************************

class EV_SyncRefRow : public BaseSharedObject
{
public:
    EV_SyncRefRow (const EVO_SyncReference *parent);
    EV_SyncRefRow (const EVO_SyncReference *parent, const EV_SyncRefRow &other);
    ~EV_SyncRefRow (void);

    // Set methods for the class members
    void SetName (const char *name);
    void SetType (const char *type);
    void SetSourcePin (const char *source);
    void SetDestinationPin (const char *destination);
    void SetGlobalFlag (bool flag);
    bool SetGroupId (const char *groupId);

    // Get methods for the class members
    const char *GetName (evPS_CellStatus *statusPtr = NULL) const;
    ev_SyncRefTypes GetType (void) const;
    EV_Pgid GetSourcePgid () const;
    EV_Pgid GetDestinationPgid () const;
    bool GetGlobalFlag (evPS_CellStatus *statusPtr = NULL) const;
    const char *GetGroupId (evPS_CellStatus *statusPtr = NULL) const;
    unsigned8 GetGroupIdValue () const;

    // Get methods for the class expressions
    const Expr *GetTypeExpr (evPS_CellStatus *statusPtr = NULL) const;
    const Expr *GetSourcePinExpr (evPS_CellStatus *statusPtr = NULL) const;
    const Expr *GetDestinationPinExpr (evPS_CellStatus *statusPtr = NULL) const;

    // Methods to set/get the status flags
    void SetStatusFlag (EV_SR_Status_Flags flag);

    const EVO_SyncReference *GetParent () const;
    bool HasRuntimeVariantPins () const;

    void DebugDump (FILE *fout, int indent) const;

private:
    EVO_SyncReferencePtr Parent;
    sm_chrptr            Name;
    ExprPtr              TypeExpr;
    ExprPtr              SourcePinExpr;
    ExprPtr              DestinationPinExpr;
    bool                 GlobalFlag;
    unsigned8            GroupId;
    EV_SR_Status_Flags   SRStatusFlags;
    int			 HasRTVPins;

    EV_SyncRefRow (const EV_SyncRefRow &other);			// Copy constructor (not implemented)
    EV_SyncRefRow &operator= (const EV_SyncRefRow &other);	// Assignment operator (not implemented)

    Expr *ObtainTypeExpr (void);
    Expr *ObtainSourcePinExpr (void);
    Expr *ObtainDestinationPinExpr (void);
    EV_SyncLineUsageDataGroup *ObtainLineUsageGroup (ev_SiteNumber site, int contextId);
    bool UpdateTRUsages ();

    bool hasRTVPins () const;

    friend class EVA_SyncReference;
    friend class EV_TestProg;
}; // class EV_SyncRefRow

// CLASS DECLARATION ***********************************************************

class EV_SyncRefRows : public BaseSharedObject
{
public:
    EV_SyncRefRows (const EVO_SyncReference *parent);
    EV_SyncRefRows (const EVO_SyncReference *parent, const EV_SyncRefRows &other);
    ~EV_SyncRefRows (void);

    const EVO_SyncReference *GetParent (void) const;

    int NumSyncRows (void) const;
    const EV_SyncRefRow *GetSyncRow (int row_index) const;
    EV_SyncRefRow *ObtainSyncRow (int row_index);
    EV_SyncRefRow *InsertSyncRow (int row_index);
    bool DeleteSyncRow (int row_index);

private:
    EVO_SyncReferencePtr Parent;
    EV_SyncRefRowArray   SyncRefRowArray;

    EV_SyncRefRows (const EV_SyncRefRows &other);		// Copy constructor (not implemented)
    EV_SyncRefRows &operator= (const EV_SyncRefRows &other);	// Assignment operator (not implemented)
};

// CLASS DECLARATION ***********************************************************
class EV_SyncRefIterator
{
public:
    EV_SyncRefIterator (const EVO_SyncReference *SyncRefTablePtr, ev_SyncRefTypes filter = EVSR_AllTypes);
    ~EV_SyncRefIterator (void);

    const EV_SyncRefRow *Next (void);	// Get the next SyncRefRow which matches the filter
    void Reset (void);			// Reset the iterator to start at the beginning
    int GetCurrentRow (void) const;	// Returns the current SyncRefRow index

private:
    const EVO_SyncReference *ParentPtr;
    int NumSyncRows;
    int CurrentRow;
    ev_SyncRefTypes Filter;

    EV_SyncRefIterator (const EV_SyncRefIterator &other);		// Copy constrictor (not implemeted)
    EV_SyncRefIterator& operator= (const EV_SyncRefIterator &other);	// Assignment opeartor (not implemented)
};

class EVO_SyncReference : public BaseSymbol
{
public:
    // ---------------------------------------------------------------------------
    // Default constructor for SyncReference object
    // ---------------------------------------------------------------------------
    EVO_SyncReference (void);

    // ---------------------------------------------------------------------------
    // Constructor to create a named SyncReference object
    // ---------------------------------------------------------------------------
    EVO_SyncReference (const char *the_name);

    // ---------------------------------------------------------------------------
    // Copy constructor for SyncReference object
    // ---------------------------------------------------------------------------
    EVO_SyncReference (const EVO_SyncReference &other);

    // ---------------------------------------------------------------------------
    // Destructor for SyncReference object
    // ---------------------------------------------------------------------------
    ~EVO_SyncReference (void);

    // ---------------------------------------------------------------------------
    // API for UI to get the expression for the given row, col.
    // Note: Valid only on column which have expression under them (e.g., SourceType, SourcePin, DesgitnationPins).
    //       Returns NULL, if called on the wrong column or if there is no expression found.
    //       Returns the CellStatus information in the statusPtr, if its not NULL.
    // ---------------------------------------------------------------------------
    const Expr *GetCellExpr (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // API for UI to get the char string (without the prefix) for the given row, col.
    // Note: Valid only for column which have fixed type expression under them (e.g., SourceType).
    //       Could return NULL, if expression is not there.
    //       Returns the CellStatus information in the statusPtr, if its not NULL.
    // ---------------------------------------------------------------------------
    const char *GetCellCharWithoutPrefix (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // API for UI to get the char string for the given row, col.
    // Note: Valid only for column which have string under them (e.g., SyncRefName).
    //       Could return NULL, if string is not there.
    //       Returns the CellStatus information in the statusPtr, if its not NULL.
    // ---------------------------------------------------------------------------
    const char *GetCellChar (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // API for UI to get the bool value for the given row, col.
    // Note: Valid only for column which have boolean under them (e.g., GlobalFlag).
    //       Would return FALSE, if called on column with no boolean under them.
    //       Returns the CellStatus information in the statusPtr, if its not NULL.
    // ---------------------------------------------------------------------------
    const bool GetCellBool (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // API for UI to set the new string value for the given row, col.
    // Note: Valid only for column which take string input (e.g., SyncRefName, SourceType, SourcePin, DesgitnationPins).
    // Returns true for sucess and false for failure.
    // ---------------------------------------------------------------------------
    bool SetCellChar (int sync_row_index, EV_SR_Col_DataFields column, const char *new_string);

    // ---------------------------------------------------------------------------
    // API for UI to set the new boolean value for the given row, col.
    // Note: Valid only for column which take boolean input (e.g., GlobalFlag).
    // Returns true for sucess and false for failure.
    // ---------------------------------------------------------------------------
    bool SetCellBool (int sync_row_index, EV_SR_Col_DataFields column, bool new_value);

    // ---------------------------------------------------------------------------
    // Returns the number of SyncRef rows part of current object
    // ---------------------------------------------------------------------------
    int NumSyncRefRows (void) const;

    // ---------------------------------------------------------------------------
    // Returns the const pointer to SyncRef at sync_row_index.
    // If no SyncRef object exist at sync_row_index, NULL pointer is returned.
    // ---------------------------------------------------------------------------
    const EV_SyncRefRow *GetSyncRefRow (int sync_row_index) const;

    // ---------------------------------------------------------------------------
    // Returns the const pointer to SyncRef for given syncref_name of requested type.
    // If no SyncRef object exist, NULL pointer is returned.
    // ---------------------------------------------------------------------------
    const EV_SyncRefRow *GetSyncRefRow (const char *syncref_name, ev_SyncRefTypes type = EVSR_AllTypes) const;

    // ---------------------------------------------------------------------------
    // Returns the index of the first SyncRefRow matching the GlobalTriggerRefId.
    // Returns -1, if no SyncRefRow is found with GlobalTriggerRefId.
    // ---------------------------------------------------------------------------
    int GetSyncRefRowIndex (int globalSyncRefId) const;

    // ---------------------------------------------------------------------------
    // Returns the const pointer to new SyncRef and inserts it at sync_row_index.
    // All the existing SyncRef starting from sync_row_index are moved down (+1).
    // ---------------------------------------------------------------------------
    const EV_SyncRefRow *InsertSyncRefRow (int sync_row_index);

    // ---------------------------------------------------------------------------
    // Returns the non-const pointer to new SyncRef and inserts it at sync_row_index.
    // All the existing SyncRef starting from sync_row_index are moved down (+1).
    // ---------------------------------------------------------------------------
    EV_SyncRefRow *InsertSyncRefRowNonConst (int sync_row_index);

    // ---------------------------------------------------------------------------
    // Deletes the SyncRef at the sync_row_index.
    // All the sub-sequent SyncRef beyond sync_row_index are moved up (-1).
    // ---------------------------------------------------------------------------
    bool DeleteSyncRefRow (int sync_row_index);

    // ---------------------------------------------------------------------------
    // API for UI Notification of change to all the tools who are listening.
    // ---------------------------------------------------------------------------
    void UINotify (int sync_row_index = 0, EV_SR_Col_DataFields column = EV_SR_COL_LAST_DATA_FIELD, int msg3 = 0) const;

    // ---------------------------------------------------------------------------
    // Static method submit the SyncRef expression enum to the expression processor
    // ---------------------------------------------------------------------------
    static void InitializeEnum (void);

    // ---------------------------------------------------------------------------
    // Static method to return the number of valid tokens for given column.
    // ---------------------------------------------------------------------------
    static int GetNumTokens (EV_SR_Col_DataFields column);
    
    // ---------------------------------------------------------------------------
    // Static method to return the prefix for given column.
    // ---------------------------------------------------------------------------
    static const char *GetPrefixTokenString (EV_SR_Col_DataFields column);

    // ---------------------------------------------------------------------------
    // Static method to return the various tokens for given column.
    // ---------------------------------------------------------------------------
    static const char *GetTokenString (EV_SR_Col_DataFields column, int token_index);

    // ---------------------------------------------------------------------------
    // Static method to convert the token string to enum value for given column.
    // ---------------------------------------------------------------------------
    static int ConvertTokenToValue (EV_SR_Col_DataFields column, const char *token_string);

    // ---------------------------------------------------------------------------
    // Static method to convert the token string to enum value for given column.
    // ---------------------------------------------------------------------------
    static const char *ConvertValueToToken (EV_SR_Col_DataFields column, int token_value);

    // ---------------------------------------------------------------------------
    // API to force SyncTable to resolve all database.
    // Used when the active adapterboard is changed.
    // ---------------------------------------------------------------------------
    void ForceReload ();

    // ---------------------------------------------------------------------------
    // Return a unique ID generated per each EVO_SyncReference
    // ---------------------------------------------------------------------------
    unsigned int GetSyncReferenceID() const;


    // ---------------------------------------------------------------------------
    // Called from within RF.ConnectTrigger() to record user sync parameters.
    // The data is cached for later use when ResolveRFTriggerPins() is called
    // from within the RF.Prepare() API.
    // ---------------------------------------------------------------------------
    bool ReportRFTriggerPins(const UTL::StringS& syncName, const UTL::PinML& rfPins, const UTL::PinML& rfSubstitutePins, bool isSource, int contextId, int transactionCount);

    // ---------------------------------------------------------------------------
    // Called from within RF.Prepare() to allocate RF sync lines and make backplane sync connections.
    // ---------------------------------------------------------------------------
    bool ResolveRFTriggerPins();

    // ---------------------------------------------------------------------------
    // Report a deleted RF Setup.
    // ---------------------------------------------------------------------------
    void ReportDeletedRFSetup(int contextId);

    // ---------------------------------------------------------------------------
    // Run the trigger line allocation report
    // ---------------------------------------------------------------------------
    boolean GetCompileInfo(bool runPatternTriggerReport);
    bool LineAllocationReport();

protected:
    virtual boolean ParseAndLoad__vtl (void);
    virtual void    SetAncChange__vtl (BaseStatusObj *the_obj, const EVO_Status &the_status, EVO_StatusData *the_data);
    virtual void    CustomAction__vtl(ev_ObjectDataTransport &obdt);
    virtual void    DebugDump__vtl (FILE *file = stderr, unsigned int indent = 0, const char *select = NULL) const;

    // ---------------------------------------------------------------------------
    // Method to return the SyncRef Name for the given sync_row_index
    // If no SyncRefRow exist at sync_row_index, NULL is returned.
    // ---------------------------------------------------------------------------
    const char *GetSyncRefName (int sync_row_index, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // Method to return the GroupId for the given sync_row_index
    // If no SyncRefRow exist at sync_row_index, NULL is returned.
    // ---------------------------------------------------------------------------
    const char *GetGroupId (int sync_row_index, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // Method to return the SyncRef Type expression for the given sync_row_index
    // If no SyncRefRow exist at sync_row_index, NULL is returned.
    // ---------------------------------------------------------------------------
    const Expr *GetSyncRefTypeExpr (int sync_row_index, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // Method to return the SyncRef SourcePin expression for the given sync_row_index
    // If no SyncRefRow exist at sync_row_index, NULL is returned.
    // ---------------------------------------------------------------------------
    const Expr *GetSyncRefSourcePinExpr (int sync_row_index, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // Method to return the SyncRef DestinationPin expression for the given sync_row_index
    // If no SyncRefRow exist at sync_row_index, NULL is returned.
    // ---------------------------------------------------------------------------
    const Expr *GetSyncRefDestinationPinExpr (int sync_row_index, evPS_CellStatus *statusPtr = NULL) const;

    // ---------------------------------------------------------------------------
    // Method to set the SyncRef Name for the given sync_row_index
    // New SyncRef object at sync_row_index is created (if needed)
    // ---------------------------------------------------------------------------
    bool SetSyncRefName (int sync_row_index, const char *name);

    // ---------------------------------------------------------------------------
    // Method to set the SyncRef Type for the given sync_row_index
    // New SyncRef object at sync_row_index is created (if needed)
    // ---------------------------------------------------------------------------
    bool SetSyncRefType (int sync_row_index, const char *sync_type);

    // ---------------------------------------------------------------------------
    // Method to set the SyncRef SourcePin for the given sync_row_index
    // New SyncRef object at sync_row_index is created (if needed)
    // ---------------------------------------------------------------------------
    bool SetSyncRefSourcePin (int sync_row_index, const char *source_pin);

    // ---------------------------------------------------------------------------
    // Method to set the SyncRef DestinationPin for the given sync_row_index
    // New SyncRef object at sync_row_index is created (if needed)
    // ---------------------------------------------------------------------------
    bool SetSyncRefDestinationPin (int sync_row_index, const char *destination_pin);

    // ---------------------------------------------------------------------------
    // Method to set the SyncRef GlobalFlag for the given sync_row_index
    // New SyncRef object at sync_row_index is created (if needed)
    // ---------------------------------------------------------------------------
    bool SetSyncRefGlobalFlag (int sync_row_index,  bool new_flag);

    // ---------------------------------------------------------------------------
    // Method to set the GroupId for the given sync_row_index
    // New SyncRef object at sync_row_index is created (if needed)
    // ---------------------------------------------------------------------------
    bool SetGroupId (int sync_row_index, const char *groupId);

    // ---------------------------------------------------------------------------
    // Returns the non-const pointer to SyncRef at sync_row_index.
    // If no SyncRef object exist at sync_row_index, new one created and its pointer returned.
    // ---------------------------------------------------------------------------
    EV_SyncRefRow *ObtainSyncRefRow (int sync_row_index);

private:
    unsigned int m_statusFlags;
    EV_SyncRefRows SyncRefRows;				// Common
    unsigned int SyncReferenceID;			// Common

    // Methods to set/get the status flags
    void SetStatusFlag (EV_SR_Status_Flags flag);
    void ResetStatusFlag (EV_SR_Status_Flags flag);
    bool HasStatusFlag (EV_SR_Status_Flags flag) const;

    // ---------------------------------------------------------------------------
    // Virtual method for doing execution/setup of SyncReference object.
    // ---------------------------------------------------------------------------
    virtual boolean ExecPrep__vtl ();
    virtual boolean Execute__vtl ();

    EVO_SyncReference &operator= (const EVO_SyncReference &other);	// Assignment operator (not implemented)

    friend class EVA_SyncReference;
    friend class EV_SyncRefRow;
}; // class EVO_SyncReference
//---------------------------------------------------------------

