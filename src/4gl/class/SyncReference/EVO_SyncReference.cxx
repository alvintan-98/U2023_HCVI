////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala (niraj)
// Module:      EVO_SyncReference.cxx
// Created:     Thursday October 04, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/04/07       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////
//
// Header: /vobs/src/include/EVO_SyncReference.hxx
//
////////////////////////////////////////////////////////////////////////////////

#include <EVO_SyncReference.hxx>
#ifndef TESTPROG_HXX
#endif

#ifndef EVITERATOR_HXX
#include <evIterator.hxx>
#endif

#ifndef TRIGGERREFID_HXX
#include <TriggerRefId.hxx>
#endif


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// Static data structures and methods used by SyncReference object
// ---------------------------------------------------------------------------

struct ev_sr_col_token_details {
    const char *token_string;
    const int   token_value;
};

static ev_sr_col_token_details SyncRefTokens[] = {
    //token_string,       token_value
    //-----------------   ---------------
    { "NoConnect",        EVSR_NoConnect  },
    { "Pin",              EVSR_Pin        },
    { "Pattern",          EVSR_Pattern    }
};

struct ev_sr_col_token_data {
    const int                total_num_tokens;
    const char *             token_prefix;
    ev_sr_col_token_details *token_details;
};

static ev_sr_col_token_data SyncRefTypeTokenData = { (sizeof (SyncRefTokens) / sizeof (ev_sr_col_token_details)), EVs_SYNC_REF_TYPE_NAME, SyncRefTokens };

// WARNING: This array should always be in sync with enum EV_SR_Col_DataFields defined in EVO_SyncReference.hxx
static ev_sr_col_token_data *sr_token_details_array[EV_SR_COL_LAST_DATA_FIELD] = { // indexed by EV_SR_Col_DataFields
    NULL,			// EV_SR_COL_NAME
    &SyncRefTypeTokenData,	// EV_SR_COL_SOURCE_TYPE
    NULL,			// EV_SR_COL_SOURCE_PIN
    NULL,			// EV_SR_COL_DESTINATION_PINS
    NULL,			// EV_SR_COL_GLOBAL_FLAG
    NULL			// EV_SR_COL_GROUP_ID
};

// ---------------------------------------------------------------------------
// Static method to submit the SyncRef expression enum to the expression processor
// ---------------------------------------------------------------------------
void EVO_SyncReference::
InitializeEnum (void)
{
    for (int column = (int)EV_SR_COL_NAME; column < (int)EV_SR_COL_LAST_DATA_FIELD; ++column) {
	ev_sr_col_token_data *col_token_data = sr_token_details_array[column];
	if (col_token_data != NULL) {
	    int num_tokens = col_token_data -> total_num_tokens;
	    const char *col_token_prefix = col_token_data -> token_prefix;
            ev_sr_col_token_details *col_token_details = col_token_data -> token_details;
	    if ((num_tokens > 0) && (col_token_prefix != NULL) && (col_token_details != NULL)) {
		char buff[256];
		sprintf (buff, "%s:", EV_NS(col_token_prefix));
		int EnumIndex = ev_EnumCreateType (buff, num_tokens, SystemDefined);
		tr_assert (EnumIndex >= 0);
		for (int col_token_index = 0; col_token_index < num_tokens; ++col_token_index) {
		    ev_EnumAddElement (EnumIndex, col_token_details[col_token_index].token_string, col_token_details[col_token_index].token_value);
		} // for (int col_token_index = 0; ...)
	    } // if ((num_tokens > 0) && ...)
	} // if (col_token_data != NULL)
    } // for (int column = (int)EV_SR_COL_NAME; ...)
} // EVO_SyncReference::InitializeEnum

// ---------------------------------------------------------------------------
// Static method to return the number of valid tokens for given column.
// ---------------------------------------------------------------------------
int EVO_SyncReference::
GetNumTokens (EV_SR_Col_DataFields column)
{
    int return_value = 0;
    if ((column >= EV_SR_COL_NAME) && (column < EV_SR_COL_LAST_DATA_FIELD)) {
	ev_sr_col_token_data *col_token_data = sr_token_details_array[(int)column];
	if (col_token_data != NULL) {
	    return_value = col_token_data -> total_num_tokens;
	} // if (col_token_data != NULL)
    } // if ((column >= EV_SR_COL_NAME) && ...)
    return (return_value);
} // EVO_SyncReference::GetNumTokens

// ---------------------------------------------------------------------------
// Static method to return the prefix for given column.
// ---------------------------------------------------------------------------
const char *EVO_SyncReference::
GetPrefixTokenString (EV_SR_Col_DataFields column)
{
    const char *return_value = NULL;
    if ((column >= EV_SR_COL_NAME) && (column < EV_SR_COL_LAST_DATA_FIELD)) {
	ev_sr_col_token_data *col_token_data = sr_token_details_array[(int)column];
	if (col_token_data != NULL) {
	    return_value = col_token_data -> token_prefix;
	} // if (col_token_data != NULL)
    } // if ((column >= EV_SR_COL_NAME) && ...)
    return (return_value);
} // EVO_SyncReference::GetPrefixTokenString

// ---------------------------------------------------------------------------
// Static method to return the various tokens for given column.
// ---------------------------------------------------------------------------
const char *EVO_SyncReference::
GetTokenString (EV_SR_Col_DataFields column, int token_index)
{
    const char *return_value = NULL;
    if ((column >= EV_SR_COL_NAME) && (column < EV_SR_COL_LAST_DATA_FIELD)) {
	ev_sr_col_token_data *col_token_data = sr_token_details_array[(int)column];
	if (col_token_data != NULL) {
            ev_sr_col_token_details *col_token_details = col_token_data -> token_details;
	    int num_tokens = col_token_data -> total_num_tokens;
	    if ((token_index >= 0) && (token_index < num_tokens) && (col_token_details != NULL)) {
		return_value = col_token_details[token_index].token_string;
	    } // if ((token_index >= 0) && ...)
	} // if (col_token_data != NULL)
    } // if ((column >= EV_SR_COL_NAME) && ...)
    return (return_value);
} // EVO_SyncReference::GetTokenString


// ---------------------------------------------------------------------------
// Static method to convert the token string to enum value for given column.
// ---------------------------------------------------------------------------
const char *EVO_SyncReference::
ConvertValueToToken (EV_SR_Col_DataFields column, int token_value)
{
    const char *return_value = NULL;
    if ((column >= EV_SR_COL_NAME) && (column < EV_SR_COL_LAST_DATA_FIELD)) {
	ev_sr_col_token_data *col_token_data = sr_token_details_array[(int)column];
	if (col_token_data != NULL) {
            ev_sr_col_token_details *col_token_details = col_token_data -> token_details;
	    if (col_token_details != NULL) {
		int col_num_tokens = col_token_data -> total_num_tokens;
		for (int col_token_index = 0; col_token_index < col_num_tokens; ++col_token_index) {
		    if (token_value == col_token_details[col_token_index].token_value) {
			return_value = col_token_details[col_token_index].token_string;
			break; // out of for (int col_token_index = 0; ...) loop
		    } // if (strcmp (token_string, ...))
		} // for (int col_token_index = 0; ...)
	    } // if (col_token_details != NULL)
	} // if (col_token_data != NULL)
    } // if ((column >= EV_SR_COL_NAME) && ...)
    return (return_value);
} // EVO_SyncReference::ConvertValueToToken

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ===========================================================================
// Definition for class : EV_SyncRefRow
// ===========================================================================

EV_SyncRefRow::
EV_SyncRefRow (const EVO_SyncReference *parent) :
    BaseSharedObject (),
    Parent (*parent),
    Name (),
    TypeExpr (),
    SourcePinExpr (),
    DestinationPinExpr (),
    GlobalFlag (false),
    GroupId (EVs_SYNC_REF_DEFAULT_GROUP_ID),
    SRStatusFlags (EV_SR_STATUS_VIRGIN),
    HasRTVPins(-1)
{
    if (parent != NULL) {
	// Mark the parent SyncTable to update its Line information
	((EVO_SyncReference *)parent) -> SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (parent != NULL)
} // EV_SyncRefRow::EV_SyncRefRow

// ---------------------------------------------------------------------------

EV_SyncRefRow::
EV_SyncRefRow (const EVO_SyncReference *parent, const EV_SyncRefRow &other) :
    BaseSharedObject (),
    Parent (*parent),
    Name (),
    TypeExpr (),
    SourcePinExpr (),
    DestinationPinExpr (),
    GlobalFlag (other.GlobalFlag),
    GroupId (other.GroupId),
    SRStatusFlags (other.SRStatusFlags),
    HasRTVPins(other.HasRTVPins)
{
    SetName (other.GetName ());
    const Expr *other_type_expr = other.GetTypeExpr ();
    if (other_type_expr != NULL) {
	Expr *type_expr = new (BASE_SHARED_SHMINFO) Expr (*other_type_expr);
	TypeExpr = *type_expr;
    } // if (other_type_expr != NULL)
    const Expr *other_source_pin_expr = other.GetSourcePinExpr ();
    if (other_source_pin_expr != NULL) {
	Expr *source_pin_expr = new (BASE_SHARED_SHMINFO) Expr (*other_source_pin_expr);
	SourcePinExpr = *source_pin_expr;
    } // if (other_source_pin_expr != NULL)
    const Expr *other_destination_pin_expr = other.GetDestinationPinExpr ();
    if (other_destination_pin_expr != NULL) {
	Expr *destination_pin_expr = new (BASE_SHARED_SHMINFO) Expr (*other_destination_pin_expr);
	DestinationPinExpr = *destination_pin_expr;
    } // if (other_destination_pin_expr != NULL)
    if (parent != NULL) {
	// Mark the parent SyncTable to update its Line information
	((EVO_SyncReference *)parent) -> SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (parent != NULL)
    SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
} // EV_SyncRefRow::EV_SyncRefRow

// ---------------------------------------------------------------------------

EV_SyncRefRow::
~EV_SyncRefRow (void)
{
    // Mark the parent SyncTable to update its Line information
    EVO_SyncReference *parent = Parent.dref ();
    if (parent != NULL) {
	parent -> SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (parent != NULL)
    const char *sync_ref_name = Name.dref ();
    if (sync_ref_name != NULL) {
	Name.free ();
	Name.SetNull ();
    } // if (sync_ref_name != NULL)
    Expr *type_expr = TypeExpr.dref ();
    if (type_expr != NULL) {
	delete type_expr;
	type_expr = NULL;
	TypeExpr.Zap ();
    } // if (type_expr != NULL)
    Expr *source_pin_expr = SourcePinExpr.dref ();
    if (source_pin_expr != NULL) {
	delete source_pin_expr;
	source_pin_expr = NULL;
	SourcePinExpr.Zap ();
    } // if (source_pin_expr != NULL)
    Expr *destination_pin_expr = DestinationPinExpr.dref ();
    if (destination_pin_expr != NULL) {
	delete destination_pin_expr;
	destination_pin_expr = NULL;
	DestinationPinExpr.Zap ();
    } // if (destination_pin_expr != NULL)
    GlobalFlag = false;
    GroupId = EVs_SYNC_REF_DEFAULT_GROUP_ID;
    SRStatusFlags = EV_SR_STATUS_VIRGIN;

    // Clear the parent pointer
    Parent.SetNull ();
} // EV_SyncRefRow::~EV_SyncRefRow

// ---------------------------------------------------------------------------

void EV_SyncRefRow::
SetName (const char *name)
{
    bool changed = false;
    const char *sync_ref_name = Name.dref ();
    if ((name != NULL) && (name[0] != '\0')) {
	if ((sync_ref_name == NULL) || (strcmp (sync_ref_name, name) != 0)) {
	    Name.strcpy (name, BASE_SHARED_SHMINFO);
	    changed = true;
	} // if ((sync_ref_name != NULL) && ...)
    } // if ((name != NULL) && ...)
    else {
	// Delete the TypeExpr, as no longer needed
	if ((sync_ref_name != NULL) && (sync_ref_name[0] != '\0')) {
	    Name.strcpy ("", BASE_SHARED_SHMINFO);
	    changed = true;
	} // if ((sync_ref_name != NULL) && ...)
    } // else part of if ((sync_ref_name != NULL) && ...)
    if (changed == true) {
	SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (changed == true)
} // EV_SyncRefRow::SetName

// ---------------------------------------------------------------------------

void EV_SyncRefRow::
SetType (const char *type)
{
    bool changed = false;
    Expr *type_expr = TypeExpr.dref ();
    if ((type != NULL) && (type[0] != '\0')) {
	// Create the TypeExpr, if it does not exist
	if (type_expr == NULL) {
	    type_expr = ObtainTypeExpr ();
	} // if (type_expr == NULL)
	if (type_expr != NULL) {
	    type_expr -> Change (type);
	    changed = true;
	} // if (type_expr != NULL)
    } // if ((type != NULL) && ...)
    else {
	// Delete the TypeExpr, as no longer needed
	if (type_expr != NULL) {
	    delete type_expr;
	    type_expr = NULL;
	    TypeExpr.Zap ();
	    changed = true;
	} // if (type_expr != NULL)
    } // else part of if ((type != NULL) && ...)
    if (changed == true) {
	SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (changed == true)
} // EV_SyncRefRow::SetType

// ---------------------------------------------------------------------------

void EV_SyncRefRow::
SetSourcePin (const char *source)
{
    bool changed = false;
    Expr *source_pin_expr = SourcePinExpr.dref ();
    if ((source != NULL) && (source[0] != '\0')) {
	// Create the SourcePinExpr, if it does not exist
	if (source_pin_expr == NULL) {
	    source_pin_expr = ObtainSourcePinExpr ();
	} // if (source_pin_expr == NULL)
	if (source_pin_expr != NULL) {
	    source_pin_expr -> Change (source);
	    changed = true;
	} // if (source_pin_expr != NULL)
    } // if ((source != NULL) && ...)
    else {
	// Delete the SourcePinExpr, as no longer needed
	if (source_pin_expr != NULL) {
	    delete source_pin_expr;
	    source_pin_expr = NULL;
	    SourcePinExpr.Zap ();
	    changed = true;
	} // if (source_pin_expr != NULL)
    } // else part of if ((source != NULL) && ...)
    if (changed == true) {
	HasRTVPins = hasRTVPins() ? 1 : 0;
	SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (changed == true)
} // EV_SyncRefRow::SetSourcePin

// ---------------------------------------------------------------------------

void EV_SyncRefRow::
SetDestinationPin (const char *destination)
{
    bool changed = false;
    Expr *destination_pin_expr = DestinationPinExpr.dref ();
    if ((destination != NULL) && (destination[0] != '\0')) {
	// Create the DestinationPinExpr, if it does not exist
	if (destination_pin_expr == NULL) {
	    destination_pin_expr = ObtainDestinationPinExpr ();
	} // if (destination_pin_expr == NULL)
	if (destination_pin_expr != NULL) {
	    destination_pin_expr -> Change (destination);
	    changed = true;
	} // if (destination_pin_expr != NULL)
    } // if ((destination != NULL) && ...)
    else {
	// Delete the DestinationPinExpr, as no longer needed
	if (destination_pin_expr != NULL) {
	    delete destination_pin_expr;
	    destination_pin_expr = NULL;
	    DestinationPinExpr.Zap ();
	    changed = true;
	} // if (destination_pin_expr != NULL)
    } // else part of if ((destination != NULL) && ...)
    if (changed == true) {
	HasRTVPins = hasRTVPins() ? 1 : 0;
	SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (changed == true)
} // EV_SyncRefRow::SetDestinationPin

// ---------------------------------------------------------------------------

void EV_SyncRefRow::
SetGlobalFlag (bool flag)
{
    if (GlobalFlag != flag) {
	GlobalFlag = flag;
	SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (GlobalFlag != flag)
} // EV_SyncRefRow::SetGlobalFlag

// ---------------------------------------------------------------------------

bool EV_SyncRefRow::
SetGroupId (const char *groupId)
{
    bool return_value = true;
    unsigned8 groupIdChar = EVs_SYNC_REF_DEFAULT_GROUP_ID;
    if ((groupId != NULL) && (groupId[0] != '\0')) {
	groupIdChar = groupId[0];
	if ((groupIdChar != ' ') && ((groupIdChar < 'A') || (groupIdChar > 'Z'))) {
	    groupIdChar = EVs_SYNC_REF_DEFAULT_GROUP_ID;
	    return_value = false;
	    const EVO_SyncReference *parentSyncReference = GetParent ();
	    EV_String errorStr;
	    errorStr.sprintf ("Error trying to set GroupId '%s' for SyncRow '%s' in SyncTable '%s'. Valid GroupIds are single upper case letters 'A' to 'Z' and ' '. Defaulting to GroupId '%c'.", EV_NS(groupId), EV_NS(GetName ()), EV_NS((parentSyncReference != NULL) ? parentSyncReference -> GetName () : "Unknown"), EVs_SYNC_REF_DEFAULT_GROUP_ID);
	    tr_error_handler (ERR_ADVISORY, WFCOMPILER, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__, errorStr.getString ());
	} // if ((groupIdChar != ' ') && ...)
    } // if (groupId != NULL)
    else {
	// No need to give error message, when setting to default value (since input is NULL)
	groupIdChar = EVs_SYNC_REF_DEFAULT_GROUP_ID;
    } // if (groupId != NULL)
    if (GroupId != groupIdChar) {
	GroupId = groupIdChar;
	SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (GroupId != groupId)
    return (return_value);
} // EV_SyncRefRow::SetGroupId

// ---------------------------------------------------------------------------

const char *EV_SyncRefRow::
GetName (evPS_CellStatus *statusPtr) const
{
    const char *return_value = Name.dref ();
    if (statusPtr != NULL) {
	if ((return_value != NULL) && (return_value[0] != '\0')) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_USER_DEFINED);
	} // if ((return_value != NULL) && ...)
    } // if (statusPtr != NULL)
    return (return_value);
} // EV_SyncRefRow::GetName

// ---------------------------------------------------------------------------

ev_SyncRefTypes EV_SyncRefRow::
GetType (void) const
{
    ev_SyncRefTypes return_value = EVSR_NoConnect;
    const Expr *type_expr = TypeExpr.dref ();
    if (type_expr != NULL) {
	return_value = (ev_SyncRefTypes)(type_expr -> GetIntValue ());
    } // if (type_expr != NULL)
    return (return_value);
} // EV_SyncRefRow::GetType

// ---------------------------------------------------------------------------

EV_Pgid EV_SyncRefRow::
GetSourcePgid () const
{
    EV_Pgid return_value = EV_Pgid::NIL;
    const Expr *source_pins_ee = GetSourcePinExpr ();
    if (source_pins_ee != NULL) {
	return_value = source_pins_ee -> GetPgid ();
    } // if (source_pins_ee != NULL)
    return (return_value);
} // EV_SyncRefRow::GetSourcePgid

// ---------------------------------------------------------------------------

EV_Pgid EV_SyncRefRow::
GetDestinationPgid () const
{
    EV_Pgid return_value = EV_Pgid::NIL;
    const Expr *destination_pins_ee = GetDestinationPinExpr ();
    if (destination_pins_ee != NULL) {
	return_value = destination_pins_ee -> GetPgid ();
    } // if (destination_pins_ee != NULL)
    return (return_value);
} // EV_SyncRefRow::GetDestinationPgid


bool EV_SyncRefRow::
GetGlobalFlag (evPS_CellStatus *statusPtr) const
{
    bool return_value = GlobalFlag;
    if (statusPtr != NULL) {
	if (return_value != false) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_USER_DEFINED);
	} // if (return_value != false)
    } // if (statusPtr != NULL)
    return (return_value);
} // EV_SyncRefRow::GetGlobalFlag

// ---------------------------------------------------------------------------

const char *EV_SyncRefRow::
GetGroupId (evPS_CellStatus *statusPtr) const
{
    const char *return_value = NULL;
    // Convert the groupId character to string for returning
    char buff[2];
    buff[0] = GroupId;
    buff[1] = '\0';
    return_value = EV_Buffer::Submit (buff);
    if (statusPtr != NULL) {
	if (GroupId != EVs_SYNC_REF_DEFAULT_GROUP_ID) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_USER_DEFINED);
	} // if (return_value != EVs_SYNC_REF_DEFAULT_GROUP_ID)
    } // if (statusPtr != NULL)
    return (return_value);
} // EV_SyncRefRow::GetGroupId

// ---------------------------------------------------------------------------

unsigned8 EV_SyncRefRow::
GetGroupIdValue () const
{
    return (GroupId);
} // EV_SyncRefRow::GetGroupIdValue

// ---------------------------------------------------------------------------

const Expr *EV_SyncRefRow::
GetTypeExpr (evPS_CellStatus *statusPtr) const
{
    const Expr *return_value = TypeExpr.dref ();
    if (statusPtr != NULL) {
	if (return_value != NULL) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_USER_DEFINED);
	} // if (return_value != NULL)
    } // if (statusPtr != NULL)
    return (return_value);
} // EV_SyncRefRow::GetTypeExpr

// ---------------------------------------------------------------------------

const Expr *EV_SyncRefRow::
GetSourcePinExpr (evPS_CellStatus *statusPtr) const
{
    const Expr *return_value = SourcePinExpr.dref ();
    if (statusPtr != NULL) {
	if (return_value != NULL) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_USER_DEFINED);
	} // if (return_value != NULL)
	if (GetType () == EVSR_Pattern) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_NONEDITABLE);
	} // if (GetType () == EVSR_Pattern)
    } // if (statusPtr != NULL)
    return (return_value);
} // EV_SyncRefRow::GetSourcePinExpr

// ---------------------------------------------------------------------------

const Expr *EV_SyncRefRow::
GetDestinationPinExpr (evPS_CellStatus *statusPtr) const
{
    const Expr *return_value = DestinationPinExpr.dref ();
    if (statusPtr != NULL) {
	if (return_value != NULL) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_USER_DEFINED);
	} // if (return_value != NULL)
    } // if (statusPtr != NULL)
    return (return_value);
} // EV_SyncRefRow::GetDestinationPinExpr

// ---------------------------------------------------------------------------

Expr *EV_SyncRefRow::
ObtainTypeExpr (void)
{
    Expr *type_expr = TypeExpr.dref ();
    // Create the TypeExpr, if it does not exist
    if (type_expr == NULL) {
	type_expr = new (BASE_SHARED_SHMINFO) Expr ();
	if (type_expr != NULL) {
	    char buff[64];
	    sprintf (buff, "%s:", EV_NS (EVs_SYNC_REF_TYPE_NAME));
	    type_expr -> FixType (buff);
	    TypeExpr = *type_expr;
	    // Set the default value of NoConnect
	    sprintf (buff, "%s:NoConnect", EV_NS (EVs_SYNC_REF_TYPE_NAME));
	    type_expr -> Change (buff);
	} // if (type_expr != NULL)
    } // if (type_expr == NULL)
    return (type_expr);
} // EV_SyncRefRow::ObtainTypeExpr

// ---------------------------------------------------------------------------

Expr *EV_SyncRefRow::
ObtainSourcePinExpr (void)
{
    Expr *source_pin_expr = SourcePinExpr.dref ();
    // Create the SourcePinExpr, if it does not exist
    if (source_pin_expr == NULL) {
	source_pin_expr = new (BASE_SHARED_SHMINFO) Expr ();
	if (source_pin_expr != NULL) {
	    source_pin_expr -> FixType (EXPR_PIN);
	    SourcePinExpr = *source_pin_expr;
	} // if (source_pin_expr != NULL)
    } // if (source_pin_expr == NULL)
    return (source_pin_expr);
} // EV_SyncRefRow::ObtainSourcePinExpr

// ---------------------------------------------------------------------------

Expr *EV_SyncRefRow::
ObtainDestinationPinExpr (void)
{
    Expr *destination_pin_expr = DestinationPinExpr.dref ();
    // Create the DestinationPinExpr, if it does not exist
    if (destination_pin_expr == NULL) {
	destination_pin_expr = new (BASE_SHARED_SHMINFO) Expr ();
	if (destination_pin_expr != NULL) {
	    destination_pin_expr -> FixType (EXPR_PIN);
	    DestinationPinExpr = *destination_pin_expr;
	} // if (destination_pin_expr != NULL)
    } // if (destination_pin_expr == NULL)
    return (destination_pin_expr);
} // EV_SyncRefRow::ObtainDestinationPinExpr

// ---------------------------------------------------------------------------

void EV_SyncRefRow::
SetStatusFlag (EV_SR_Status_Flags flag)
{
    SRStatusFlags = (EV_SR_Status_Flags)(SRStatusFlags | flag);
    EVO_SyncReference *parentSyncReference = Parent.dref ();
    if (parentSyncReference != NULL) {
	// Mark the parent SyncTable to update its Line information
	parentSyncReference -> SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
    } // if (parentSyncReference != NULL)
} // EV_SyncRefRow::SetStatusFlag

// ---------------------------------------------------------------------------

const EVO_SyncReference *EV_SyncRefRow::
GetParent () const
{
    return (Parent.dref ());
} // EV_SyncRefRow::GetParent

// ---------------------------------------------------------------------------

void EV_SyncRefRow::
DebugDump (FILE *fout, int indent) const
{
    evPS_CellStatus name_status = EV_PS_CELL_VIRGIN;
    const char *name = GetName (&name_status);
    fprintf (fout, "%sName: %s (Status = 0x%08x)\n", EV_NS(Indent(indent)), ((name != NULL) ? name : "Null"), name_status);
    evPS_CellStatus type_status = EV_PS_CELL_VIRGIN;
    const Expr *type_ee = GetTypeExpr (&type_status);
    fprintf (fout, "%sType: %s (Status = 0x%08x)\n", EV_NS(Indent(indent)), ((type_ee != NULL) ? type_ee -> Id () : "Null"), type_status);
    evPS_CellStatus source_pin_status = EV_PS_CELL_VIRGIN;
    const Expr *source_pin_ee = GetSourcePinExpr (&source_pin_status);
    fprintf (fout, "%sSourcePin: %s (Status = 0x%08x)\n", EV_NS(Indent(indent)), ((source_pin_ee != NULL) ? source_pin_ee -> Id () : "Null"), source_pin_status);
    evPS_CellStatus destination_pin_status = EV_PS_CELL_VIRGIN;
    const Expr *destination_pin_ee = GetDestinationPinExpr (&destination_pin_status);
    fprintf (fout, "%sDestinationPin: %s (Status = 0x%08x)\n", EV_NS(Indent(indent)), ((destination_pin_ee != NULL) ? destination_pin_ee -> Id () : "Null"), destination_pin_status);
    evPS_CellStatus global_flag_status = EV_PS_CELL_VIRGIN;
    bool global_flag = GetGlobalFlag (&global_flag_status);
    fprintf (fout, "%sGlobalFlag: %s (Status = 0x%08x)\n", EV_NS(Indent(indent)), (global_flag == true) ? "true" : "false", global_flag_status);
    evPS_CellStatus group_id_status = EV_PS_CELL_VIRGIN;
    const char *group_id = GetGroupId (&group_id_status);
    fprintf (fout, "%sGroupId: %s (Status = 0x%08x)\n", EV_NS(Indent(indent)), EV_NS(group_id), group_id_status); 
    fprintf (fout, "%sHasRTVPins: %d\n", EV_NS(Indent(indent)), HasRTVPins); 
    fprintf (fout, "%sSRStatusFlags: 0x%08x\n", EV_NS(Indent(indent)), SRStatusFlags);
} // EV_SyncRefRow::DebugDump

// ---------------------------------------------------------------------------

// public
bool EV_SyncRefRow::
HasRuntimeVariantPins () const
{
    if (HasRTVPins < 0)
        ((EV_SyncRefRow *)this)->HasRTVPins = hasRTVPins() ? 1 : 0;
    return (HasRTVPins > 0);
} // EV_SyncRefRow::HasRuntimeVariantPins()

// ---------------------------------------------------------------------------

// private
bool EV_SyncRefRow::
hasRTVPins () const
{
    // look for runtime variant pins in the SyncRef source pins
    const Expr *source_pins_ee = GetSourcePinExpr ();
    if (source_pins_ee != NULL) {
        EV_Pgid pgid = source_pins_ee -> GetPgid ();
	evPinIterator PIter (pgid);
	for (EV_Pgid pin = PIter.Next (); !PIter.Done (); pin = PIter.Next ()) {
	    if (pin.GetPinType() == RF_PORT_PIN) {
	        return true;
	    }
	}
    }
    
    // look for runtime variant pins in the SyncRef destination pins
    const Expr *dest_pins_ee = GetDestinationPinExpr ();
    if (dest_pins_ee != NULL) {
        EV_Pgid pgid = dest_pins_ee -> GetPgid ();
	evPinIterator PIter (pgid);
	for (EV_Pgid pin = PIter.Next (); !PIter.Done (); pin = PIter.Next ()) {
	    if (pin.GetPinType() == RF_PORT_PIN) {
	        return true;
	    }
	}
    }

    return false;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// ===========================================================================
// Definition for class : EV_SyncRefRows
// ===========================================================================

EV_SyncRefRows::
EV_SyncRefRows (const EVO_SyncReference *parent) :
    BaseSharedObject (),
    Parent (*parent),
    SyncRefRowArray (BASE_SHARED_SHMINFO, 8)
{
    // Intentionally kept blank
} // EV_SyncRefRows::EV_SyncRefRows

// ---------------------------------------------------------------------------

EV_SyncRefRows::
EV_SyncRefRows (const EVO_SyncReference *parent, const EV_SyncRefRows &other) :
    BaseSharedObject (),
    Parent (*parent),
    SyncRefRowArray (BASE_SHARED_SHMINFO, 8)
{
    int num_other_rows = other.NumSyncRows ();
    for (int row_index = 0; row_index < num_other_rows; ++row_index) {
	EV_SyncRefRow *OtherSyncRowPtr = other.SyncRefRowArray[row_index].dref ();
	if (OtherSyncRowPtr != NULL) {
	    EV_SyncRefRow *SyncRefPtr = new (BASE_SHARED_SHMINFO) EV_SyncRefRow (GetParent (), *OtherSyncRowPtr);
	    if (SyncRefPtr != NULL) {
		SyncRefRowArray[row_index] = *SyncRefPtr;
	    } // if (SyncRefPtr != NULL)
	} // if (OtherSyncRowPtr != NULL)
    } // for (int row_index = 0; ...)
} // EV_SyncRefRows::EV_SyncRefRows

// ---------------------------------------------------------------------------

EV_SyncRefRows::
~EV_SyncRefRows (void)
{
    int num_rows = SyncRefRowArray.LargestDefined () + 1;
    for (int row_index = 0; row_index < num_rows; ++row_index) {
	EV_SyncRefRow *SyncRowPtr = SyncRefRowArray[row_index].dref ();
	if (SyncRowPtr != NULL) {
	    delete SyncRowPtr;
	    SyncRowPtr = NULL;
	    SyncRefRowArray[row_index].SetNull ();
	} // if (SyncRowPtr != NULL)
    } // for (int row_index = 0; ...)
} // EV_SyncRefRows::~EV_SyncRefRows

// ---------------------------------------------------------------------------

const EVO_SyncReference *EV_SyncRefRows::
GetParent (void) const
{
    return (Parent.dref ());
} // EV_SyncRefRows::GetParent

// ---------------------------------------------------------------------------

int EV_SyncRefRows::
NumSyncRows (void) const
{
    return (SyncRefRowArray.LargestDefined () + 1);
} // EV_SyncRefRows::NumSyncRows

// ---------------------------------------------------------------------------

const EV_SyncRefRow *EV_SyncRefRows::
GetSyncRow (int row_index) const
{
    const EV_SyncRefRow *return_SyncRefPtr = NULL;
    if ((row_index >= 0) && (row_index < NumSyncRows ())) {
	return_SyncRefPtr = SyncRefRowArray[row_index].dref ();
    } // if ((row_index >= 0) && ...)
    return (return_SyncRefPtr);
} // EV_SyncRefRows::GetSyncRow

// ---------------------------------------------------------------------------

EV_SyncRefRow *EV_SyncRefRows::
ObtainSyncRow (int row_index)
{
    EV_SyncRefRow *return_SyncRefPtr = NULL;
    if (row_index >= 0) {
	return_SyncRefPtr = SyncRefRowArray[row_index].dref ();
	if (return_SyncRefPtr == NULL) {
	    const EVO_SyncReference *parent = GetParent ();
	    return_SyncRefPtr = new (BASE_SHARED_SHMINFO) EV_SyncRefRow (parent);
	    if (return_SyncRefPtr != NULL) {
		SyncRefRowArray[row_index] = *return_SyncRefPtr;
		if (parent != NULL) {
		    parent -> UINotify (row_index);
		} // if (parent != NULL)
	    } // if (return_SyncRefPtr != NULL)
	} // if (return_SyncRefPtr == NULL)
    } // if (row_index >= 0)
    return (return_SyncRefPtr);
} // EV_SyncRefRows::ObtainSyncRow

// ---------------------------------------------------------------------------

EV_SyncRefRow *EV_SyncRefRows::
InsertSyncRow (int row_index)
{
    EV_SyncRefRow *return_SyncRefPtr = NULL;
    if (row_index >= 0) {
	SyncRefRowArray.Skootch (row_index);
	return_SyncRefPtr = ObtainSyncRow (row_index);
    } // if (row_index >= 0)
    return (return_SyncRefPtr);
} // EV_SyncRefRows::InsertSyncRow

// ---------------------------------------------------------------------------

bool EV_SyncRefRows::
DeleteSyncRow (int row_index)
{
    bool return_value = false;
    if ((row_index >= 0) && (row_index < NumSyncRows ())) {
	return_value = true;
	EV_SyncRefRow *SyncRefPtr = SyncRefRowArray[row_index].dref ();
	if (SyncRefPtr != NULL) {
	    delete SyncRefPtr;
	    SyncRefPtr = NULL;
	} // if (SyncRefPtr != NULL)
	SyncRefRowArray.Squeeze (row_index);
	const EVO_SyncReference *parent = GetParent ();
	if (parent != NULL) {
	    parent -> UINotify (row_index);
	} // if (parent != NULL)
    } // if ((row_index >= 0) && ...)
    return (return_value);
} // EV_SyncRefRows::DeleteSyncRow

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// ===========================================================================
// Definition for class : EV_SyncRefIterator
// ===========================================================================

EV_SyncRefIterator::
EV_SyncRefIterator (const EVO_SyncReference *SyncRefTablePtr, ev_SyncRefTypes filter) :
    ParentPtr (SyncRefTablePtr),
    NumSyncRows (0),
    CurrentRow (-1),
    Filter (filter)
{
    Reset ();
} // EV_SyncRefIterator::EV_SyncRefIterator

// ---------------------------------------------------------------------------

EV_SyncRefIterator::
~EV_SyncRefIterator (void)
{
    // Intentionally kept blank
} // EV_SyncRefIterator::~EV_SyncRefIterator

// ---------------------------------------------------------------------------
// Get the next SyncRefRow which matches the filter
const EV_SyncRefRow *EV_SyncRefIterator::
Next (void)
{
    const EV_SyncRefRow *return_value = NULL;
    while (CurrentRow < NumSyncRows) {
	++CurrentRow;
	if (ParentPtr != NULL) {
	    const EV_SyncRefRow *nextRowPtr = ParentPtr -> GetSyncRefRow (CurrentRow);
	    if (nextRowPtr != NULL) {
		ev_SyncRefTypes syncType = nextRowPtr -> GetType ();
	        if ((syncType & (EVSR_AllTypes & Filter)) != 0) {
		    if (((Filter & EVSR_SkipRTVRows) != 0) && (nextRowPtr -> HasRuntimeVariantPins() == true))
		        continue;
		    else if (((Filter & EVSR_OnlyRTVRows) != 0) && (nextRowPtr -> HasRuntimeVariantPins() == false))
		        continue;
		    else {
			return_value = nextRowPtr;
			break; // out of while (CurrentRow < NumSyncRows) loop
		    } // if ((syncType & EVSR_SkipRTVRows) == 0)
		} // if ((syncType & Filter) != 0)
	    } // if ((nextRowPtr != NULL) && ...)
	} // if (ParentPtr != NULL)
    } // while (CurrentRow < NumSyncRows)
    return (return_value);
} // EV_SyncRefIterator::Next

// ---------------------------------------------------------------------------

// Reset the iterator to start at the beginning
void EV_SyncRefIterator::
Reset (void)
{
    NumSyncRows = (ParentPtr != NULL) ? ParentPtr -> NumSyncRefRows () : 0;
    CurrentRow = -1;
} // EV_SyncRefIterator::Reset

// ---------------------------------------------------------------------------

// Returns the current SyncRefRow index
int EV_SyncRefIterator::
GetCurrentRow (void) const
{
    return (CurrentRow);
} // EV_SyncRefIterator::GetCurrentRow

// ---------------------------------------------------------------------------


// ===========================================================================
// Definition for class : EVO_SyncReference
// ===========================================================================

// ---------------------------------------------------------------------------
// Default constructor for SyncReference object
// ---------------------------------------------------------------------------
EVO_SyncReference::
EVO_SyncReference (void) :
    BaseSymbol (EV_SYNC_REFERENCE),
    m_statusFlags(EV_SR_STATUS_INITIAL_STATE),
    SyncRefRows (this),
    SyncReferenceID(EV_CURTP -> AllocateObjectId(*this))
{
    TR_DEBUG1 (SYNC_REFERENCE, BIT_1, 0, "EVO_SyncReference constructor (%s)", EV_NS(GetName ()));
} // EVO_SyncReference::EVO_SyncReference

// ---------------------------------------------------------------------------
// Constructor to create a named SyncReference object
// ---------------------------------------------------------------------------
EVO_SyncReference::
EVO_SyncReference (const char *the_name) :
    BaseSymbol (the_name, EV_SYNC_REFERENCE),
    m_statusFlags(EV_SR_STATUS_INITIAL_STATE),
    SyncRefRows (this),
    SyncReferenceID(EV_CURTP -> AllocateObjectId(*this))
{
    TR_DEBUG1 (SYNC_REFERENCE, BIT_1, 0, "EVO_SyncReference constructor (%s)", EV_NS(GetName ()));
} // EVO_SyncReference::EVO_SyncReference

// ---------------------------------------------------------------------------
// Copy constructor for SyncReference object
// ---------------------------------------------------------------------------
EVO_SyncReference::
EVO_SyncReference (const EVO_SyncReference &other) :
    BaseSymbol (EV_SYNC_REFERENCE),
    m_statusFlags(EV_SR_STATUS_INITIAL_STATE),
    SyncRefRows (this, other.SyncRefRows),
    SyncReferenceID(EV_CURTP -> AllocateObjectId(*this))
{
    TR_DEBUG1 (SYNC_REFERENCE, BIT_1, 0, "EVO_SyncReference copy constructor (%s)", EV_NS(GetName ()));
} // EVO_SyncReference::EVO_SyncReference

// ---------------------------------------------------------------------------
// Destructor
// ---------------------------------------------------------------------------
EVO_SyncReference::
~EVO_SyncReference (void)
{
} // EVO_SyncReference::~EVO_SyncReference

// ---------------------------------------------------------------------------
// API for UI to get the expression for the given row, col
// Note: Valid only on column which have expression under them (e.g., SourceType, SourcePin, DesgitnationPins)
//       Returns NULL, if called on the wrong column or if there is no expression found,
//       Returns the CellStatus information in the statusPtr if not NULL.
// ---------------------------------------------------------------------------
const Expr *EVO_SyncReference::
GetCellExpr (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr) const
{
    const Expr *return_value = NULL;
    if (statusPtr != NULL) {
	*statusPtr = EV_PS_CELL_VIRGIN; // set the default value
    } // if (statusPtr != NULL)
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	switch (column) {
	    case EV_SR_COL_NAME:             break; // String behind the column
	    case EV_SR_COL_SOURCE_TYPE:      return_value = GetSyncRefTypeExpr (sync_row_index, statusPtr); break;
	    case EV_SR_COL_SOURCE_PIN:       return_value = GetSyncRefSourcePinExpr (sync_row_index, statusPtr); break;
	    case EV_SR_COL_DESTINATION_PINS: return_value = GetSyncRefDestinationPinExpr (sync_row_index, statusPtr); break;
	    case EV_SR_COL_GLOBAL_FLAG:      break; // boolean behind the column
	    case EV_SR_COL_GROUP_ID:         break; // String/Char behind the column
	    default:                         break; // Unknown column
	} // switch (column)
    } // if (SyncRowPtr != NULL)
    else {
	// Add the non-editable status, if its not the Name column
	if ((statusPtr != NULL) && (column != EV_SR_COL_NAME)) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_NONEDITABLE);
	} // if ((statusPtr != NULL) && ...)
    } // else part of if (SyncRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetCellExpr

// ---------------------------------------------------------------------------
// API for UI to get the char string (without the prefix) for the given row, col.
// Note: Valid only for column which have built-in type expression under them (e.g., SourceType).
//       For columns which have regular expression behind them, it would return expression string (e.g., SourcePin, DesgitnationPins)
//       For columns which have string behind them, it would return the string (e.g., SyncRefName)
//       Could return NULL, if expression is not there.
//       Returns the CellStatus information in the statusPtr, if its not NULL.
// ---------------------------------------------------------------------------
const char *EVO_SyncReference::
GetCellCharWithoutPrefix (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr) const
{
    const char *return_value = NULL;
    if (statusPtr != NULL) {
	*statusPtr = EV_PS_CELL_VIRGIN; // set the default value
    } // if (statusPtr != NULL)
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	const Expr *return_expr = NULL;
	switch (column) {
	    case EV_SR_COL_NAME: // String behind the column
		return_value = GetSyncRefName (sync_row_index, statusPtr);
		break;
	    case EV_SR_COL_SOURCE_TYPE: { // Expression with inbuilt type behind the column
		return_expr = GetSyncRefTypeExpr (sync_row_index, statusPtr);
		if (return_expr != NULL) {
		    if (return_expr -> GetString () != NULL) {
			int column_value = return_expr -> GetIntValue ();
			return_value = EVO_SyncReference::ConvertValueToToken (column, column_value);
		    } // if (return_expr -> GetString () != NULL)
		    else {
			return_value = "";
		    } // else part of if (return_expr -> GetString () != NULL)
		} // if (return_expr != NULL)
	    } // case EV_SR_COL_SOURCE_TYPE
	    break;
	    case EV_SR_COL_SOURCE_PIN: // Expression behind the column
		return_expr = GetSyncRefSourcePinExpr (sync_row_index, statusPtr);
		if (return_expr != NULL) {
		    return_value = return_expr -> GetString ();
		} // if (return_expr != NULL)
		break;
	    case EV_SR_COL_DESTINATION_PINS: // Expression behind the column
		return_expr = GetSyncRefDestinationPinExpr (sync_row_index, statusPtr);
		if (return_expr != NULL) {
		    return_value = return_expr -> GetString ();
		} // if (return_expr != NULL)
		break;
	    case EV_SR_COL_GLOBAL_FLAG: // boolean behind the column
		break;
	    case EV_SR_COL_GROUP_ID: // String/Char behind the column
		return_value = GetGroupId (sync_row_index, statusPtr);
		break;
	    default: // Unknown column
		break;
	} // switch (column)
    } // if (SyncRowPtr != NULL)
    else {
	// Add the non-editable status, if its not the Name column
	if ((statusPtr != NULL) && (column != EV_SR_COL_NAME)) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_NONEDITABLE);
	} // if ((statusPtr != NULL) && ...)
    } // else part of if (SyncRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetCellCharWithoutPrefix

// ---------------------------------------------------------------------------
// API for UI to get the char string for the given row, col.
// Note: Valid only for column which have string under them (e.g., SyncRefName).
//       Could return NULL, if string is not there.
//       Returns the CellStatus information in the statusPtr, if its not NULL.
// ---------------------------------------------------------------------------
const char *EVO_SyncReference::
GetCellChar (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr) const
{
    const char *return_value = NULL;
    if (statusPtr != NULL) {
	*statusPtr = EV_PS_CELL_VIRGIN; // set the default value
    } // if (statusPtr != NULL)
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	switch (column) {
	    case EV_SR_COL_NAME:             return_value = GetSyncRefName (sync_row_index, statusPtr); break;
	    case EV_SR_COL_SOURCE_TYPE:      break; // Expression behind the column
	    case EV_SR_COL_SOURCE_PIN:       break; // Expression behind the column
	    case EV_SR_COL_DESTINATION_PINS: break; // Expression behind the column
	    case EV_SR_COL_GLOBAL_FLAG:      break; // boolean behind the column
	    case EV_SR_COL_GROUP_ID:         return_value = GetGroupId (sync_row_index, statusPtr); break;
	    default:                         break; // Unknown column
	} // switch (column)
    } // if (SyncRowPtr != NULL)
    else {
	// Add the non-editable status, if its not the Name column
	if ((statusPtr != NULL) && (column != EV_SR_COL_NAME)) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_NONEDITABLE);
	} // if ((statusPtr != NULL) && ...)
    } // else part of if (SyncRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetCellChar

// ---------------------------------------------------------------------------
// API for UI to get the bool value for the given row, col.
// Note: Valid only for column which have boolean under them (e.g., GlobalFlag).
//       Would return FALSE, if called on column with no boolean under them.
//       Returns the CellStatus information in the statusPtr, if its not NULL.
// ---------------------------------------------------------------------------
const bool EVO_SyncReference::
GetCellBool (int sync_row_index, EV_SR_Col_DataFields column, evPS_CellStatus *statusPtr) const
{
    bool return_value = false;
    if (statusPtr != NULL) {
	*statusPtr = EV_PS_CELL_VIRGIN; // set the default value
    } // if (statusPtr != NULL)
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	switch (column) {
	    case EV_SR_COL_NAME:             break; // String behind the column
	    case EV_SR_COL_SOURCE_TYPE:      break; // Expression behind the column
	    case EV_SR_COL_SOURCE_PIN:       break; // Expression behind the column
	    case EV_SR_COL_DESTINATION_PINS: break; // Expression behind the column
	    case EV_SR_COL_GLOBAL_FLAG:      return_value = SyncRowPtr -> GetGlobalFlag (statusPtr);
	    case EV_SR_COL_GROUP_ID:         break; // String/Char behind the column
	    default:                         break; // Unknown column
	} // switch (column)
    } // if (SyncRowPtr != NULL)
    else {
	// Add the non-editable status, if its not the Name column
	if ((statusPtr != NULL) && (column != EV_SR_COL_NAME)) {
	    *statusPtr = (evPS_CellStatus)((*statusPtr) | EV_PS_CELL_NONEDITABLE);
	} // if ((statusPtr != NULL) && ...)
    } // else part of if (SyncRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetCellBool

// ---------------------------------------------------------------------------
// API for UI to set the new string value for the given row, col.
// Note: Valid only for column which take string input (e.g., SyncRefName, SourceType, SourcePin, DesgitnationPins).
// Returns true for sucess and false for failure.
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetCellChar (int sync_row_index, EV_SR_Col_DataFields column, const char *new_string)
{
    bool return_value = false;
    switch (column) {
	case EV_SR_COL_NAME:
	    return_value = SetSyncRefName (sync_row_index, new_string);
	    break;
	case EV_SR_COL_SOURCE_TYPE:
	    return_value = SetSyncRefType (sync_row_index, new_string);
	    break;
	case EV_SR_COL_SOURCE_PIN:
	    return_value = SetSyncRefSourcePin (sync_row_index, new_string);
	    break;
	case EV_SR_COL_DESTINATION_PINS:
	    return_value = SetSyncRefDestinationPin (sync_row_index, new_string);
	    break;
	case EV_SR_COL_GLOBAL_FLAG: // boolean behind the column
	    break;
	case EV_SR_COL_GROUP_ID:
	    return_value = SetGroupId (sync_row_index, new_string);
	    break;
	default: // Unknown column
	    break;
    } // switch (column)
    UINotify (sync_row_index, column);
    return (return_value);
} // EVO_SyncReference::SetCellChar

// ---------------------------------------------------------------------------
// API for UI to set the new boolean value for the given row, col.
// Note: Valid only for column which take boolean input (e.g., GlobalFlag).
// Returns true for sucess and false for failure.
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetCellBool (int sync_row_index, EV_SR_Col_DataFields column, bool new_value)
{
    bool return_value = false;
    switch (column) {
	case EV_SR_COL_NAME:             break; // string behind the column
	case EV_SR_COL_SOURCE_TYPE:      break; // string/Expr behind the column
	case EV_SR_COL_SOURCE_PIN:       break; // string/Expr behind the column
	case EV_SR_COL_DESTINATION_PINS: break; // string/Expr behind the column
	case EV_SR_COL_GLOBAL_FLAG:      return_value = SetSyncRefGlobalFlag (sync_row_index, new_value); break;
	case EV_SR_COL_GROUP_ID:         break; // String/Char behind the column
	default:                         break; // Unknown column
    } // switch (column)
    UINotify (sync_row_index, column);
    return (return_value);
} // EVO_SyncReference::SetCellBool

// ---------------------------------------------------------------------------
// Method to set the SyncRef Name for the given sync_row_index
// New SyncRef object at sync_row_index is created (if needed)
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetSyncRefName (int sync_row_index, const char *name)
{
    bool return_value = false;
    EV_SyncRefRow *SyncRefRowPtr = SyncRefRows.ObtainSyncRow (sync_row_index);
    if (SyncRefRowPtr != NULL) {
	return_value = true;
	SyncRefRowPtr -> SetName (name);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::SetSyncRefName

// ---------------------------------------------------------------------------
// Method to set the SyncRef Type for the given sync_row_index
// New SyncRef object at sync_row_index is created (if needed)
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetSyncRefType (int sync_row_index, const char *sync_type)
{
    bool return_value = false;
    EV_SyncRefRow *SyncRefRowPtr = SyncRefRows.ObtainSyncRow (sync_row_index);
    if (SyncRefRowPtr != NULL) {
	return_value = true;
	SyncRefRowPtr -> SetType (sync_type);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::SetSyncRefType

// ---------------------------------------------------------------------------
// Method to set the SyncRef SourcePin for the given sync_row_index
// New SyncRef object at sync_row_index is created (if needed)
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetSyncRefSourcePin (int sync_row_index, const char *source_pin)
{
    bool return_value = false;
    EV_SyncRefRow *SyncRefRowPtr = SyncRefRows.ObtainSyncRow (sync_row_index);
    if (SyncRefRowPtr != NULL) {
	return_value = true;
	SyncRefRowPtr -> SetSourcePin (source_pin);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::SetSyncRefSourcePin

// ---------------------------------------------------------------------------
// Method to set the SyncRef DestinationPin for the given sync_row_index
// New SyncRef object at sync_row_index is created (if needed)
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetSyncRefDestinationPin (int sync_row_index, const char *destination_pin)
{
    bool return_value = false;
    EV_SyncRefRow *SyncRefRowPtr = SyncRefRows.ObtainSyncRow (sync_row_index);
    if (SyncRefRowPtr != NULL) {
	return_value = true;
	SyncRefRowPtr -> SetDestinationPin (destination_pin);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::SetSyncRefDestinationPin

// ---------------------------------------------------------------------------
// Method to set the SyncRef GlobalFlag for the given sync_row_index
// New SyncRef object at sync_row_index is created (if needed)
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetSyncRefGlobalFlag (int sync_row_index, bool new_flag)
{
    bool return_value = false;
    EV_SyncRefRow *SyncRefRowPtr = SyncRefRows.ObtainSyncRow (sync_row_index);
    if (SyncRefRowPtr != NULL) {
	return_value = true;
	SyncRefRowPtr -> SetGlobalFlag (new_flag);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::SetSyncRefGlobalFlag

// ---------------------------------------------------------------------------
// Method to set the GroupId for the given sync_row_index
// New SyncRef object at sync_row_index is created (if needed)
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
SetGroupId (int sync_row_index, const char *groupId)
{
    bool return_value = false;
    EV_SyncRefRow *SyncRefRowPtr = SyncRefRows.ObtainSyncRow (sync_row_index);
    if (SyncRefRowPtr != NULL) {
	return_value = SyncRefRowPtr -> SetGroupId (groupId);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::SetGroupId

// ---------------------------------------------------------------------------
// Method to return the SyncRef Name for the given sync_row_index
// If no SyncRefRow exist at sync_row_index, NULL is returned.
// ---------------------------------------------------------------------------
const char *EVO_SyncReference::
GetSyncRefName (int sync_row_index, evPS_CellStatus *statusPtr) const
{
    const char *return_value = NULL;
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	return_value = SyncRowPtr -> GetName (statusPtr);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetSyncRefName

// ---------------------------------------------------------------------------
// Method to return the GroupId for the given sync_row_index
// If no SyncRefRow exist at sync_row_index, NULL is returned.
// ---------------------------------------------------------------------------
const char *EVO_SyncReference::
GetGroupId (int sync_row_index, evPS_CellStatus *statusPtr) const
{
    const char *return_value = NULL;
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	return_value = SyncRowPtr -> GetGroupId (statusPtr);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetGroupId

// ---------------------------------------------------------------------------
// Method to return the SyncRef Type expression for the given sync_row_index
// If no SyncRefRow exist at sync_row_index, NULL is returned.
// ---------------------------------------------------------------------------
const Expr *EVO_SyncReference::
GetSyncRefTypeExpr (int sync_row_index, evPS_CellStatus *statusPtr) const
{
    const Expr *return_value = NULL;
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	return_value = SyncRowPtr -> GetTypeExpr (statusPtr);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetSyncRefTypeExpr

// ---------------------------------------------------------------------------
// Method to return the SyncRef SourcePin expression for the given sync_row_index
// If no SyncRefRow exist at sync_row_index, NULL is returned.
// ---------------------------------------------------------------------------
const Expr *EVO_SyncReference::
GetSyncRefSourcePinExpr (int sync_row_index, evPS_CellStatus *statusPtr) const
{
    const Expr *return_value = NULL;
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	return_value = SyncRowPtr -> GetSourcePinExpr (statusPtr);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetSyncRefSourcePinExpr

// ---------------------------------------------------------------------------
// Method to return the SyncRef DestinationPin expression for the given sync_row_index
// If no SyncRefRow exist at sync_row_index, NULL is returned.
// ---------------------------------------------------------------------------
const Expr *EVO_SyncReference::
GetSyncRefDestinationPinExpr (int sync_row_index, evPS_CellStatus *statusPtr) const
{
    const Expr *return_value = NULL;
    const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
    if (SyncRowPtr != NULL) {
	return_value = SyncRowPtr -> GetDestinationPinExpr (statusPtr);
    } // if (SyncRefRowPtr != NULL)
    return (return_value);
} // EVO_SyncReference::GetSyncRefDestinationPinExpr

// ---------------------------------------------------------------------------
// Returns the number of SyncRef rows part of current object
// ---------------------------------------------------------------------------
int EVO_SyncReference::
NumSyncRefRows (void) const
{
    return (SyncRefRows.NumSyncRows ());
}

// ---------------------------------------------------------------------------
// Returns the const pointer to SyncRef at sync_row_index.
// If no SyncRef object exist at sync_row_index, NULL pointer is returned.
// ---------------------------------------------------------------------------
const EV_SyncRefRow *EVO_SyncReference::
GetSyncRefRow (int sync_row_index) const
{
    return (SyncRefRows.GetSyncRow (sync_row_index));
} // EVO_SyncReference::GetSyncRefRow

// ---------------------------------------------------------------------------
// Returns the const pointer to SyncRef for given syncref_name of requested type.
// If no SyncRef object exist, NULL pointer is returned.
// ---------------------------------------------------------------------------
const EV_SyncRefRow *EVO_SyncReference::
GetSyncRefRow (const char *syncref_name, ev_SyncRefTypes type) const
{
    const EV_SyncRefRow *return_SyncRefPtr = NULL;
    if (syncref_name != NULL) {
	// Step 1 : Check the syncref_name within the SyncTable for given type
	EV_SyncRefIterator Iterator (this, type);
	while ((return_SyncRefPtr = Iterator.Next ()) != NULL) {
	    const char *SyncRefName = return_SyncRefPtr -> GetName ();
	    if ((SyncRefName != NULL) && (strcmp (syncref_name, SyncRefName) == 0)) {
		break; // out of while ((return_SyncRefPtr = Iterator.Next ()) != NULL) loop
	    } // if ((SyncRefName != NULL) && ...)
	} // while ((return_SyncRefPtr = Iterator.Next ()) != NULL)
    } // if (syncref_name != NULL)
    return (return_SyncRefPtr);
} // EVO_SyncReference::GetSyncRefRow

// ---------------------------------------------------------------------------
// Returns the index of the first SyncRefRow matching the GlobalTriggerRefId.
// Returns -1, if no SyncRefRow is found with GlobalTriggerRefId.
// ---------------------------------------------------------------------------
int EVO_SyncReference::
GetSyncRefRowIndex (int globalSyncRefId) const
{
    int return_value = -1;
    GlobalTriggerRefId GlobalSyncRefId (globalSyncRefId);
    const char *globalSyncRefName = GlobalSyncRefId.GetTriggerRefName ();
    if (globalSyncRefName != NULL) {
        EV_SyncRefIterator Iterator (this, EVSR_AllTypes);
        const EV_SyncRefRow *SyncRowPtr = NULL;
        while ((SyncRowPtr = Iterator.Next ()) != NULL) {
            const char *SyncRefName = SyncRowPtr -> GetName ();
            if ((SyncRefName != NULL) && (strcmp (globalSyncRefName, SyncRefName) == 0)) {
                return_value = Iterator.GetCurrentRow ();
                break; // out of for (SyncRowPtr = Iterator.Start (); ...) loop
            } // if ((SyncRefName != NULL) && ...)
        } // while ((SyncRowPtr = Iterator.Next ()) != NULL)
    } // if (globalSyncRefName != NULL)
    return (return_value);
} // EVO_SyncReference::GetSyncRefRowIndex

//---------------------------------------------------------------------------
// Returns the non-const pointer to SyncRef at sync_row_index.
// If no SyncRef object exist at sync_row_index, new one created and its pointer returned.
// ---------------------------------------------------------------------------
EV_SyncRefRow *EVO_SyncReference::
ObtainSyncRefRow (int sync_row_index)
{
    return (SyncRefRows.ObtainSyncRow (sync_row_index));
} // EVO_SyncReference::ObtainSyncRefRow

// ---------------------------------------------------------------------------
// Returns the non-const pointer to new SyncRef and inserts it at sync_row_index.
// All the existing SyncRef starting from sync_row_index are moved down (+1).
// ---------------------------------------------------------------------------
const EV_SyncRefRow *EVO_SyncReference::
InsertSyncRefRow (int sync_row_index)
{
    return (SyncRefRows.InsertSyncRow (sync_row_index));
} // EVO_SyncReference::InsertSyncRefRow

// ---------------------------------------------------------------------------
// Returns the non-const pointer to new SyncRef and inserts it at sync_row_index.
// All the existing SyncRef starting from sync_row_index are moved down (+1).
// ---------------------------------------------------------------------------
EV_SyncRefRow *EVO_SyncReference::
InsertSyncRefRowNonConst (int sync_row_index)
{
    return (EV_SyncRefRow *)(SyncRefRows.InsertSyncRow (sync_row_index));
} // EVO_SyncReference::InsertSyncRefRow

// ---------------------------------------------------------------------------
// Deletes the SyncRef at the sync_row_index.
// All the sub-sequent SyncRef beyond sync_row_index are moved up (-1).
// ---------------------------------------------------------------------------
bool EVO_SyncReference::
DeleteSyncRefRow (int sync_row_index)
{
    return (SyncRefRows.DeleteSyncRow (sync_row_index));
} // EVO_SyncReference::DeleteSyncRefRow

// ---------------------------------------------------------------------------

void EVO_SyncReference::
SetStatusFlag (EV_SR_Status_Flags flag)
{
    m_statusFlags |= flag;
} // EVO_SyncReference::SetStatusFlag

// ---------------------------------------------------------------------------

void EVO_SyncReference::
ResetStatusFlag (EV_SR_Status_Flags flag)
{
    m_statusFlags &= ~flag;
} // EVO_SyncReference::ResetStatusFlag ()

// ---------------------------------------------------------------------------

bool EVO_SyncReference::
HasStatusFlag (EV_SR_Status_Flags flag) const
{
    return (m_statusFlags & flag);
} // EVO_SyncReference::HasStatusFlag ()

// ---------------------------------------------------------------------------



// ---------------------------------------------------------------------------

// PURPOSE: If the_obj is being removed/overlay, need to modify the member data
void EVO_SyncReference::
SetAncChange__vtl (BaseStatusObj *the_obj, const EVO_Status &the_status, EVO_StatusData *the_data)
{
    TR_DEBUG5 (SYNC_REFERENCE, BIT_1, 0, "Entering EVO_SyncReference::SetAncChange__vtl (the_object = <0x%0*x>, the_status = <%s>, the_data = <0x%0*x>)", int(sizeof(uintptr_t)<<1), the_obj, the_status.Print (), int(sizeof(uintptr_t)<<1), the_data);
    // HELP: Not implemented yet

    if ((the_status.IsChangeBitSet (EVO_Status::DeletedSubObj)) || (the_status.IsChangeBitSet (EVO_Status::ChangedSubObj))) {
	// When doing a destruct (not overlay), the_obj is the object being deleted.
	// However, for overlay, the_obj is a_NullSymbol replacing old object.
	const BaseSymbol* oldobj = (const BaseSymbol *)the_obj;
	//const BaseSymbol* newobj = NULL;
	if (the_data && (the_data -> GetType () == EVO_StatusData::SubObjChange)) {
	    EVO_SubObjChangeData *data = (EVO_SubObjChangeData *)the_data;
	    oldobj = data -> GetOldSymbol ();
	    /*newobj =*/ data -> GetNewSymbol ();
	}

	bool found = false;
	ev_type atype = (oldobj ? oldobj -> GetType () : EV_NOTHING);
	if (atype == EV_NULL_SYMBOL)
	    atype = ((EVO_NullSymbol *)oldobj) -> GetOldType ();
	// Here, implement your member data changes

    } // if overlay or remove

    TR_DEBUG5 (SYNC_REFERENCE, BIT_1, 0, "Exiting EVO_SyncReference::SetAncChange__vtl (the_object = <0x%0*x>, the_status = <%s>, the_data = <0x%0*x>)", int(sizeof(uintptr_t)<<1), the_obj, the_status.Print (), int(sizeof(uintptr_t)<<1), the_data);
} // EVO_SyncReference::SetAncChange__vtl

// ---------------------------------------------------------------------------
// Method to dump the SyncReference object for debug purpose
// ---------------------------------------------------------------------------
void EVO_SyncReference::
DebugDump__vtl (FILE *fout, unsigned int indent, const char *) const
{
    fprintf (fout, "%sDebugDump of %s, %s:\n", EV_NS(Indent (indent)), EV_NS(ev_GetTypeStr (GetType ())), EV_NS(GetName ()));
    BaseSymbol::DebugDump__vtl(fout, (indent + 1));
    fprintf (fout, "%sStart of DebugDump of %s, %s\n", EV_NS(Indent (indent)), EV_NS(ev_GetTypeStr (GetType ())), EV_NS(GetName ()));
    int num_sync_refs = NumSyncRefRows ();
    fprintf (fout, "%sNumSyncRefRows: %d\n", EV_NS(Indent (indent + 1)), num_sync_refs);
    for (int sync_row_index = 0; sync_row_index < num_sync_refs; ++sync_row_index) {
	const EV_SyncRefRow *SyncRowPtr = SyncRefRows.GetSyncRow (sync_row_index);
	if (SyncRowPtr != NULL) {
	    fprintf (fout, "%sSyncRefRows[%d]: %p\n", EV_NS(Indent (indent + 1)), sync_row_index, SyncRowPtr); //SPR 161389 
	    SyncRowPtr -> DebugDump (fout, (indent + 2));
	} // if (SyncRowPtr != NULL)
    } // for (int index = 0; ...)

    fprintf (fout, "%sEnd of DebugDump of %s, %s\n", EV_NS(Indent (indent)), EV_NS(ev_GetTypeStr (GetType ())), EV_NS(GetName ()));
} // EVO_SyncReference::DebugDump__vtl

// ---------------------------------------------------------------------------

boolean EVO_SyncReference::
ParseAndLoad__vtl( void )
{
    // HELP: Not implemented yet
    // Is here just in case, wrapper is not used.
    return FALSE;
} // EVO_SyncReference::ParseAndLoad__vtl

// ---------------------------------------------------------------------------
void EVO_SyncReference::
ForceReload ()
{
    SetStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE);
}

unsigned int EVO_SyncReference::
GetSyncReferenceID() const
{
    return SyncReferenceID;
}


