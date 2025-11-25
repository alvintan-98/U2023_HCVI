/* *****************************************************************************
   File:	        Segments_Stage3.cxx
   Created:	        04-15-2003  Henk Zantman
   Purpose:	        Source file for Segment related objects

   ***************************************************************************** */

#include <memory.h>
#include <Segments.hxx>

#if !defined (TPA)
#include <TriggerRefId.hxx>
#endif

#if defined (PHASE_EXEC_LIB)
#endif

#ifndef TESTER_CONFIG_H
#include <tester_config.h>
#endif

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// Class : ev_SegmentConfig (Tester specific method implementation) definitions
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

/* ***************************************************************************** */

ev_SegmentConfig::
ev_SegmentConfig (int *channels, int num, int id):
  Site(0),
  ContainsMsd(FALSE)
{
    SetVirtualSegmentID (id);
    int ii = 0;
    for (ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] = 0;
    
    if (channels != NULL) {
	boolean already_set[ev_MaxSegmentBits];
	memset (already_set, (char)FALSE, sizeof(already_set));
	for (ii=0; ii<num; ii++) {
	    if (channels[ii] >= 0) {
		int card = channels[ii] / MIN_PINS_PER_SEGMENT;
		// Note : Map the boards for upper tester channel (>= 512) to corresponding boards of lower tester channels (tch -= 512)
		//        This is needed since there are no physical boards for the upper tester channels. They are same as corresponding lower tester channel boards.
		card &= FX1_32PEC_MASK;
		if (card < ev_MaxSegmentBits) {
		    if (!(already_set[card])) {
			Set (card);
			already_set[card] = TRUE;
		    }
		}
	    }
	}
    }
}

/* ***************************************************************************** */

boolean ev_SegmentConfig::
ContainsChannel (int ch) const
{
    int card = ch / MIN_PINS_PER_SEGMENT;
    // Note : Map the boards for upper tester channel (>= 512) to corresponding boards of lower tester channels (tch -= 512)
    //        This is needed since there are no physical boards for the upper tester channels. They are same as corresponding lower tester channel boards.
    card &= FX1_32PEC_MASK;
    return Get (card);
}

/* ***************************************************************************** */

void ev_SegmentConfig::
AddChannel (int ch)
{
    int card = ch / MIN_PINS_PER_SEGMENT;
    // Note : Map the boards for upper tester channel (>= 512) to corresponding boards of lower tester channels (tch -= 512)
    //        This is needed since there are no physical boards for the upper tester channels. They are same as corresponding lower tester channel boards.
    card &= FX1_32PEC_MASK;
    Set (card);
}

/* ***************************************************************************** */

void ev_SegmentConfig::
SetData (int *channels, int num, int vsegment_id, int site)
{
    int ii = 0;
    for ( ii=0; ii<ev_NumSegmentWords; ii++)
	data[ii] = 0;
    
    if (channels != NULL) {
	boolean already_set[ev_MaxSegmentBits];
	memset (already_set, (char)FALSE, sizeof(already_set));
	for (ii=0; ii<num; ii++) {
	    if (channels[ii] >= 0) {
		int card = channels[ii] / MIN_PINS_PER_SEGMENT;
		// Note : Map the boards for upper tester channel (>= 512) to corresponding boards of lower tester channels (tch -= 512)
		//        This is needed since there are no physical boards for the upper tester channels. They are same as corresponding lower tester channel boards.
		card &= FX1_32PEC_MASK;
		if (card < ev_MaxSegmentBits) {
		    if (!(already_set[card])) {
			Set (card);
			already_set[card] = TRUE;
		    }
		}
	    }
	}
    }
    SetVirtualSegmentID (vsegment_id);
    SetSite (site);
}

/* ***************************************************************************** */

//==============================================================================================
//==============================================================================================
//==============================================================================================
#if !defined (TPA)

//==============================================================================================
// EV_TriggerReferenceSet - This object contains trigger reference information.
//		      
//==============================================================================================
	
//--------------------------------------------------------------------
// Create a ev_TriggerReferenceSet
//--------------------------------------------------------------------
ev_TriggerReferenceSet::
ev_TriggerReferenceSet () :
    BaseSharedObject (),
    ReferenceSet (),
    ReferenceCount (0),
    DirtyFlag (true)
{
    // No additional code at present
}

//--------------------------------------------------------------------
// Destructor
//--------------------------------------------------------------------
ev_TriggerReferenceSet::
~ev_TriggerReferenceSet ()
{
    // No additional code at present
}

//--------------------------------------------------------------------
// copy constructor
//--------------------------------------------------------------------
ev_TriggerReferenceSet::
ev_TriggerReferenceSet (const ev_TriggerReferenceSet &other) :
    BaseSharedObject (),
    ReferenceSet (other.ReferenceSet),
    ReferenceCount (other.ReferenceCount),
    DirtyFlag (other.DirtyFlag)
{
    // No additional code at present
}

//--------------------------------------------------------------------
// Set the bit in the ReferenceSet
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
SetTriggerReference (int trigger_id)
{
    bool new_trigger_id = false;
    if (ReferenceSet.TestBit (trigger_id) == false) {
	ReferenceSet.SetBit (trigger_id);
	ReferenceCount++;
	new_trigger_id = true;
    }
    return new_trigger_id;
}

//--------------------------------------------------------------------
// Returns true, if trigger_id is set
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
HasTriggerReference (int trigger_id) const
{
    return (ReferenceSet.TestBit (trigger_id));
}

//--------------------------------------------------------------------
// Returns true, if any of Action TriggerRefIds is set (1..8)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
HasActionTriggerReference () const
{
    int next_bit = ReferenceSet.GetNextBit (0);
    if ((next_bit != -1) && (next_bit < GlobalTriggerRefStartValue)) {
	return true;
    }
    return false;
}

//--------------------------------------------------------------------
// Returns true, if User defined TriggerRefIds is set (> GlobalTriggerRefStartValue)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
HasUserTriggerReference () const
{
    int next_bit = ReferenceSet.GetNextBit (GlobalTriggerRefStartValue - 1);
    if (next_bit != -1) {
	return true;
    }
    return false;
}

//--------------------------------------------------------------------
// return Trigger Reference Ids in the given array
// returns the number of entries filled in the array
//--------------------------------------------------------------------
int ev_TriggerReferenceSet::
GetTriggerReferenceIds (int max_entries, VIntArray &trig_ids, unsigned int start_trig_id) const
{
    return (ReferenceSet.ConvertBitFieldsToNumber (max_entries, trig_ids, start_trig_id));
}

//--------------------------------------------------------------------
// return ReferenceCount
//--------------------------------------------------------------------
unsigned32 ev_TriggerReferenceSet::
NumReferenceBitsSet (unsigned int start_trig_id) const
{
    if (start_trig_id == 0) {
	return ReferenceCount;
    }
    else {
	return ReferenceSet.NumBitsSet (start_trig_id);
    }
}

//--------------------------------------------------------------------
// Set/Reset the DirtyFlag
//--------------------------------------------------------------------
void ev_TriggerReferenceSet::
SetDirtyFlag (bool flag)
{
    DirtyFlag = flag;
}

//--------------------------------------------------------------------
// operator = (assignment)
//--------------------------------------------------------------------
ev_TriggerReferenceSet &ev_TriggerReferenceSet::
operator = (const ev_TriggerReferenceSet &other)
{
    ReferenceSet = other.ReferenceSet;
    ReferenceCount = other.ReferenceCount;
    DirtyFlag = other.DirtyFlag;
    return *this;
}

//--------------------------------------------------------------------
// operator & (AND)
//--------------------------------------------------------------------
ev_TriggerReferenceSet ev_TriggerReferenceSet::
operator & (const ev_TriggerReferenceSet &other) const
{
    ev_TriggerReferenceSet rval;
    rval.ReferenceSet = ReferenceSet;
    rval.ReferenceSet &= other.ReferenceSet;
    rval.ReferenceCount = rval.ReferenceSet.NumBitsSet ();
    rval.DirtyFlag = DirtyFlag | other.DirtyFlag;
    return rval;
}

//--------------------------------------------------------------------
// operator &= (AND EQUAL)
//--------------------------------------------------------------------
ev_TriggerReferenceSet &ev_TriggerReferenceSet::
operator &= (const ev_TriggerReferenceSet &other)
{
    ReferenceSet &= other.ReferenceSet;
    ReferenceCount = ReferenceSet.NumBitsSet ();
    DirtyFlag |= other.DirtyFlag;
    return *this;
}

//--------------------------------------------------------------------
// operator | (OR)
//--------------------------------------------------------------------
ev_TriggerReferenceSet ev_TriggerReferenceSet::
operator | (const ev_TriggerReferenceSet &other) const
{
    ev_TriggerReferenceSet rval;
    rval.ReferenceSet = ReferenceSet;
    rval.ReferenceSet |= other.ReferenceSet;
    rval.ReferenceCount = rval.ReferenceSet.NumBitsSet ();
    rval.DirtyFlag = DirtyFlag | other.DirtyFlag;
    return rval;
}

//--------------------------------------------------------------------
// operator |= (OR EQUAL)
//--------------------------------------------------------------------
ev_TriggerReferenceSet &ev_TriggerReferenceSet::
operator |= (const ev_TriggerReferenceSet &other)
{
    ReferenceSet |= other.ReferenceSet;
    ReferenceCount = ReferenceSet.NumBitsSet ();
    DirtyFlag |= other.DirtyFlag;
    return *this;
}

//--------------------------------------------------------------------
// operator == (COMPARE EQUAL)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
operator == (const ev_TriggerReferenceSet &other) const
{
    bool same = false;
    if (ReferenceCount == other.ReferenceCount) {
	same = ((ReferenceSet == other.ReferenceSet) ? true : false);
    }
    return same;
}

//--------------------------------------------------------------------
// operator != (COMPARE NOT EQUAL)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
operator != (const ev_TriggerReferenceSet &other) const
{
    return ((*this == other) ? false : true);
}

//--------------------------------------------------------------------
// operator < (SUBSET PROPER: this SUBSET OF other)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
operator < (const ev_TriggerReferenceSet &other) const
{
    bool result = false;
    if (ReferenceCount < other.ReferenceCount) {
	result = ReferenceSet.SubSetOf (other.ReferenceSet);
    }
    return result;
}

//--------------------------------------------------------------------
// operator <= (SUBSET IMPROPER: this SUBSET OF other)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
operator <= (const ev_TriggerReferenceSet &other) const
{
    bool result = false;
    if (ReferenceCount <= other.ReferenceCount) {
	result = ReferenceSet.SubSetOf (other.ReferenceSet);
    }
    return result;
}

//--------------------------------------------------------------------
// operator > (SUPERSET PROPER: other SUBSET OF this)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
operator > (const ev_TriggerReferenceSet &other) const
{
    bool result = false;
    if (ReferenceCount > other.ReferenceCount) {
	result = ReferenceSet.SuperSetOf (other.ReferenceSet);
    }
    return result;
}

//--------------------------------------------------------------------
// operator >= (SUPERSET IMPROPER: other SUBSET OF this)
//--------------------------------------------------------------------
bool ev_TriggerReferenceSet::
operator >= (const ev_TriggerReferenceSet &other) const
{
    bool result = false;
    if (ReferenceCount >= other.ReferenceCount) {
	result = ReferenceSet.SuperSetOf (other.ReferenceSet);
    }
    return result;
}

//--------------------------------------------------------------------
// Get trigger refs as a vector
//--------------------------------------------------------------------
void ev_TriggerReferenceSet::
GetVector(std::vector<int>& vec) const
{
    vec.clear();
    int next_bit = -1;
    int current_word = 0;
    while ((next_bit = ReferenceSet.GetNextBit (next_bit)) != -1) {
        vec.push_back (next_bit);
    }
}

//--------------------------------------------------------------------
// DebugDump
//--------------------------------------------------------------------
void ev_TriggerReferenceSet::
DebugDump (FILE *fout, int indent) const
{
    fprintf (fout, "%sev_TriggerReferenceSet - ReferenceCount=%d, DirtyFlag=%s\n",
	     EV_NS(ev_Indent (indent)), ReferenceCount, DirtyFlag ? "true" : "false");
    fprintf (fout, "%sReferenceSet: ", EV_NS(ev_Indent (indent+1)));
    ReferenceSet.DebugDump (fout, indent + 1);
}

#endif  // #if !defined (TPA)
//==============================================================================================
//==============================================================================================
//==============================================================================================


//==============================================================================================
// ev_SegmentTrigObj - This object contains the trigger setups assigned for this segment
//		       based on segid.
//==============================================================================================

// Class members (static member initialization)
int32 ev_SegmentTrigObj::CacheTriggerBrds[EVST_MAX_TRIGGER] = {
    EVST_INVALID_TRIG_BOARD,	/* EVST_VxTrigBrd,    EVST_Usr04TrigBrd */
    EVST_INVALID_TRIG_BOARD,	/* EVST_Act01TrigBrd, EVST_Usr01TrigBrd */
    EVST_INVALID_TRIG_BOARD,	/* EVST_Act02TrigBrd, EVST_Usr02TrigBrd */
    EVST_INVALID_TRIG_BOARD,	/* EVST_Act03TrigBrd, EVST_Usr03TrigBrd */
    EVST_INVALID_TRIG_BOARD	/* EVST_TRTrigBrd                       */
};
evST_trigger_type_t ev_SegmentTrigObj::CacheTriggerBrdsType[EVST_MAX_TRIGGER] = {
    EVST_NoTrigger,		/* EVST_VxTrigBrd,    EVST_Usr04TrigBrd */
    EVST_NoTrigger,		/* EVST_Act01TrigBrd, EVST_Usr01TrigBrd */
    EVST_NoTrigger,		/* EVST_Act02TrigBrd, EVST_Usr02TrigBrd */
    EVST_NoTrigger,		/* EVST_Act03TrigBrd, EVST_Usr03TrigBrd */
    EVST_NoTrigger		/* EVST_TRTrigBrd                       */
};
ev_TrigAddrCacheObj ev_SegmentTrigObj::TrigAddrCache[EVST_MAX_TRIGGER];
#if defined (TPA)
VInt2dArray         ev_SegmentTrigObj::PeriodPerTimesetCache (0, 1, 1, EVST_MAX_PERIODS, EVST_MAX_PERIODS);
#endif

//--------------------------------------------------------------------
// Create a SegmentTrigObj.
//--------------------------------------------------------------------
ev_SegmentTrigObj::
ev_SegmentTrigObj ()
{
    Zap ();
}

//--------------------------------------------------------------------
// Create a SegmentTrigObj with the specified vsegment_id.
//--------------------------------------------------------------------
ev_SegmentTrigObj::
ev_SegmentTrigObj (int vsegment_id)
{
    Zap ();
    VSegmentId = vsegment_id;
}

//--------------------------------------------------------------------
// Destruct the SegmentTrigObj.
//--------------------------------------------------------------------
ev_SegmentTrigObj::
~ev_SegmentTrigObj ()
{
    Zap ();
}

//--------------------------------------------------------------------
// Copy constructor
//--------------------------------------------------------------------
ev_SegmentTrigObj::
ev_SegmentTrigObj (const ev_SegmentTrigObj &other) {
    VSegmentId 	= other.VSegmentId;

    int ii = 0;
    for (ii = 0; ii < EVST_MAX_TRIGGER; ii++) {
	TriggerBrds[ii] = other.TriggerBrds[ii];
	TriggerBrdsType[ii] = other.TriggerBrdsType[ii];
    }
}

//--------------------------------------------------------------------
// operator = function (Assignment operator)
//--------------------------------------------------------------------
ev_SegmentTrigObj &ev_SegmentTrigObj::
operator = (const ev_SegmentTrigObj &other) {
    VSegmentId 	= other.VSegmentId;

    int ii = 0;
    for (ii = 0; ii < EVST_MAX_TRIGGER; ii++) {
	TriggerBrds[ii] = other.TriggerBrds[ii];
	TriggerBrdsType[ii] = other.TriggerBrdsType[ii];
    }
    return *this;
}

//--------------------------------------------------------------------
// Returns the first board number that is not used.
// priority is to force a card to be switched.
// Do not call this function if the trigger did not change boards.
//--------------------------------------------------------------------
int32 ev_SegmentTrigObj::
SelectUnusedBrd (int *cards, int num_cards, int priority)
{
    int32 brd_num = EVST_INVALID_TRIG_BOARD;
    int ii = 0;  // ii iterates thru cards
    int jj = 0;  // jj iterates thru triggers
    if (num_cards >= EVST_MAX_TRIGGER) { // enough boards so just assign them
	for (ii = 0; ii < num_cards; ii ++) {
	    int brd = cards[ii];
	    boolean brd_used = FALSE;
	    for (jj = 0; jj < EVST_MAX_TRIGGER; jj++) {
		if (brd == TriggerBrds[jj]) {
		    brd_used = TRUE;
		    break;
		}
	    }
	    if (brd_used == FALSE) {
		brd_num = brd;
		break;
	    }
	}
    }
    else {	// not enough boards so assign based on priority
	int32 *cards_used = new int32[num_cards];
	memset (cards_used, EVST_INVALID_TRIG_BOARD, sizeof (int32) * num_cards);
	int MaxTriggerAssigned = EVST_INVALID_TRIG_BOARD;
	for (ii = 0; ii < num_cards; ii++) {
	    int brd = cards[ii];
	    for (jj = 0; jj < EVST_MAX_TRIGGER; jj++) {
		if (brd == TriggerBrds[jj]) {
		    cards_used[ii] = jj;
		    if (jj > MaxTriggerAssigned)
			MaxTriggerAssigned = jj;
		    break;
		}		    
	    }
	}
	// now check each card used and see if it is still usable for the 
	// trigger assigned to it.
	// This function wouldn't get called if the trigger didn't move.
	for (ii = 0; ii < num_cards; ii++) {
	    int used_index = cards_used[ii];
	    if ((used_index >= num_cards) || (used_index == EVST_INVALID_TRIG_BOARD)) {
		// This card no longer supports previous trigger so use it for this trigger
		brd_num = cards[ii];
		break;
	    }
	}
	if ((brd_num == EVST_INVALID_TRIG_BOARD) && (priority < MaxTriggerAssigned)) { 
	    // Still didn't find a brd to use. Replace MaxTriggerAssigned
	    brd_num = MaxTriggerAssigned;
	}
	
	delete []cards_used;
    }

    return brd_num;
}

//--------------------------------------------------------------------
// Add Boards to SegmentTrigObj and define which boards are used for
// which triggers.
//--------------------------------------------------------------------
void ev_SegmentTrigObj::
AddSegmentTriggerBrds (const ev_SegmentConfig &config)
{
    if (config.GetVirtualSegmentID () != VSegmentId)
	return;

    // Get what boards are used for this config.
    int cards[ev_MaxSegmentBits];
    int num_cards = 0;
    config.GetCards (cards, num_cards);

    // Now assign cards to triggers in the following trigger order:
    // VxTrig, Act01, Act02, Act03, TR
    // If the triggers have already been assigned make sure the boards
    // are still present in the config.

    
    if (num_cards >= EVST_MAX_TRIGGER) { // enough brds for all triggers so assign them all
	// ii iterates thru triggers
	for (int ii = 0; ii < EVST_MAX_TRIGGER; ii++) {
	    if (TriggerBrds[ii] == EVST_INVALID_TRIG_BOARD) {
		SetTrigChan ((evST_trigger_t)ii, SelectUnusedBrd (cards, num_cards, ii));
	    }
	    else if (config.ContainsChannel (TriggerBrds[ii]) == FALSE) {
		SetTrigChan ((evST_trigger_t)ii, SelectUnusedBrd (cards, num_cards, ii));
	    }
	}
    }
    else {  // Not enough brds so assign boards to triggers until we run out of brds
	int ii = 0;
	for (ii = 0; ii < num_cards; ii++) {
	    if (TriggerBrds[ii] == EVST_INVALID_TRIG_BOARD) {
		SetTrigChan ((evST_trigger_t)ii, SelectUnusedBrd (cards, num_cards, ii));
	    }
	    else if (config.ContainsChannel (TriggerBrds[ii]) == FALSE) {
		SetTrigChan ((evST_trigger_t)ii, SelectUnusedBrd (cards, num_cards, ii));
	    }
	}
	for (; ii < EVST_MAX_TRIGGER; ii++) {  // set the remaining boards to invalid
	    SetTrigChan ((evST_trigger_t)ii, EVST_INVALID_TRIG_BOARD);
	}
    }
}

//--------------------------------------------------------------------
// Set the desired trigger resource
//--------------------------------------------------------------------
void ev_SegmentTrigObj::
SetTrigChan (evST_trigger_t trig_type, int32 trig_resource)
{
    int converted_trig_type = ev_SegmentTrigObj::ConvertUserTrigToNonUserTrig (trig_type);
    if ((converted_trig_type >= EVST_VxTrigBrd) && (converted_trig_type < EVST_MAX_TRIGGER)) {
	TriggerBrds[converted_trig_type] = trig_resource;
	TriggerBrdsType[converted_trig_type] = ev_SegmentTrigObj::ConvertTrigToTrigType (trig_type, trig_resource);
    }
}

//--------------------------------------------------------------------
// Return the desired trigger resource
//--------------------------------------------------------------------
int32 ev_SegmentTrigObj::
GetTrigChan (evST_trigger_t trig_type) const
{
    int converted_trig_type = ev_SegmentTrigObj::ConvertUserTrigToNonUserTrig (trig_type);
    if ((converted_trig_type >= EVST_VxTrigBrd) && (converted_trig_type < EVST_MAX_TRIGGER)) {
	return TriggerBrds[converted_trig_type];
    }
    return EVST_INVALID_TRIG_BOARD;
}

//--------------------------------------------------------------------
// Static method to convert the UserTrigger (evST_trigger_t) to its
// corresponding NonUserTriggerType (evST_trigger_t). This method
// is used to get index within the trigger array for both UserTrigger
// and NonUserTrigger.
//--------------------------------------------------------------------
evST_trigger_t ev_SegmentTrigObj::
ConvertUserTrigToNonUserTrig (evST_trigger_t user_trig_type)
{
    evST_trigger_t converted_trig_type = user_trig_type;
    if (user_trig_type & EVST_UsrTrigBrdType) {
	converted_trig_type = (evST_trigger_t)(user_trig_type & EVST_UsrTrigCnvtMsk);
    }
    return (converted_trig_type);
}

//--------------------------------------------------------------------
// Static method to convert the Trigger (evST_trigger_t) to its
// corresponding TriggerType (evST_trigger_type_t)
//--------------------------------------------------------------------
evST_trigger_type_t ev_SegmentTrigObj::
ConvertTrigToTrigType (evST_trigger_t trig, int trig_resource)
{
    // If trigger_resource is valid, convert trigger to its type
    if (trig_resource != EVST_INVALID_TRIG_BOARD) {
	switch (trig) {
	    case EVST_VxTrigBrd:	return EVST_VXTrigger;
	    case EVST_Act01TrigBrd:	return EVST_ActionTrigger;
	    case EVST_Act02TrigBrd:	return EVST_ActionTrigger;
	    case EVST_Act03TrigBrd:	return EVST_ActionTrigger;
	    case EVST_TRTrigBrd:	return EVST_TRTrigger;
	    case EVST_Usr01TrigBrd:	return EVST_UserTrigger;
	    case EVST_Usr02TrigBrd:	return EVST_UserTrigger;
	    case EVST_Usr03TrigBrd:	return EVST_UserTrigger;
	    case EVST_Usr04TrigBrd:	return EVST_UserTrigger;
	}
    }
    return EVST_NoTrigger;
}

//--------------------------------------------------------------------
// Static method to return the trigger in string format for display purpose.
//--------------------------------------------------------------------
const char *ev_SegmentTrigObj::
GetTriggerName (evST_trigger_t trig_type)
{
    switch (trig_type) {
	case EVST_VxTrigBrd:    return "EVST_VxTrigBrd";
	case EVST_Act01TrigBrd: return "EVST_Act01TrigBrd";
	case EVST_Act02TrigBrd: return "EVST_Act02TrigBrd";
	case EVST_Act03TrigBrd: return "EVST_Act03TrigBrd";
	case EVST_TRTrigBrd:    return "EVST_TRTrigBrd";
	case EVST_MAX_TRIGGER:  return "EVST_MAX_TRIGGER";
	case EVST_Usr01TrigBrd: return "EVST_Usr01TrigBrd";
	case EVST_Usr02TrigBrd: return "EVST_Usr02TrigBrd";
	case EVST_Usr03TrigBrd: return "EVST_Usr03TrigBrd";
	case EVST_Usr04TrigBrd: return "EVST_Usr04TrigBrd";
    }
    return "InvalidTrigger";
}

//--------------------------------------------------------------------
// Static method to return the trigger_type in string format for display purpose.
//--------------------------------------------------------------------
const char *ev_SegmentTrigObj::
GetTriggerTypeName (evST_trigger_type_t trigger_type)
{
    switch (trigger_type) {
	case EVST_NoTrigger:     return "EVST_NoTrigger";
	case EVST_TRTrigger:     return "EVST_TRTrigger";
	case EVST_VXTrigger:     return "EVST_VXTrigger";
	case EVST_ActionTrigger: return "EVST_ActionTrigger";
	case EVST_UserTrigger:   return "EVST_UserTrigger";
    }
    return "InvalidTriggerType";
}

#if defined (TPA)

#ifndef EV_STORED_STATE_H
#endif

#ifndef __HWP_H__
#endif

union ev_int_float_converter {
    int32	integer_value;
    tr_float_t	floating_value;
};
#endif

//--------------------------------------------------------------------
// Zap of Object
//--------------------------------------------------------------------
void ev_SegmentTrigObj::
Zap ()
{
    VSegmentId = EVr_PT_INVALID_VSEGID;

    int ii = 0;
    for (ii = 0; ii < EVST_MAX_TRIGGER; ii++) {
	SetTrigChan ((evST_trigger_t)ii, EVST_INVALID_TRIG_BOARD);
    }
}

//--------------------------------------------------------------------
// Dump of Object
//--------------------------------------------------------------------
void ev_SegmentTrigObj::
DebugDump (FILE *fout, unsigned int indent) const 
{
    int ii = 0;
    fprintf (fout, "%sev_SegmentTrigObj::DebugDump() VSegmentId=%d (Applicable only on tester with FX digital)\n", 
	     EV_NS(ev_Indent (indent)), VSegmentId); 
    for (ii = 0; ii < EVST_MAX_TRIGGER; ii++) {
	fprintf (fout, "%sTriggerBrds[%d, %20s, %20s]=%d\n", EV_NS(ev_Indent (indent + 1)), ii, ev_SegmentTrigObj::GetTriggerName ((evST_trigger_t) ii), ev_SegmentTrigObj::GetTriggerTypeName (TriggerBrdsType [ii]), TriggerBrds[ii]);
    }
    fprintf (fout, "\n");
}


//==============================================================================================
// EV_TriggerAddrCacheObj - This object caches the trigger pid and offset for a
//		      trigger used in the ev_SegmentTriggerObj
//==============================================================================================


//--------------------------------------------------------------------
// Create a TrigAddrCacheObj.
//--------------------------------------------------------------------
ev_TrigAddrCacheObj::
ev_TrigAddrCacheObj () :
    Pid (EVST_TRIG_ADDR_INVALID),
    Offset (EVST_TRIG_ADDR_INVALID),
    Channel (EVST_TRIG_ADDR_INVALID)
{

}

//--------------------------------------------------------------------
// Destruct a TrigAddrCacheObj.
//--------------------------------------------------------------------
ev_TrigAddrCacheObj::
~ev_TrigAddrCacheObj ()
{
    Pid = EVST_TRIG_ADDR_INVALID;
    Offset = EVST_TRIG_ADDR_INVALID;
    Channel = EVST_TRIG_ADDR_INVALID;
}

//--------------------------------------------------------------------
// Below this are stubs for functions for not supported tester types (VX250, VX500 and VX4).
// These methods are defined for FX1 tester type in File : FX1/FX1_Segments_Stage3.cxx
//--------------------------------------------------------------------
