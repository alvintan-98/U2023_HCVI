/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: FailInfoDatabase.cxx

	Created: 02-11-08 .Niraj.

	Purpose:

	History:

 ***************************************************************************/

#include <FailInfoDatabase.hxx>

/* ***************************************************************************** */

void ev_pattern_exec_comm_struct::
Reset ()
{
    Abort = FALSE;
    SoftReset = FALSE;
    TPAFlag = evE_NOP;
    TCFlag = evE_NOP;		/* Should the TPA reset these flags? */
}

/* ***************************************************************************** */

void ev_pattern_exec_comm_struct::
ReadyExec (ev_Exec_SyncFlag tpa_flag, ev_Exec_SyncFlag tc_flag, boolean running_cont_pattern, int cxt)
{
    DLTransaction = 0;
    PatternReExecuted = FALSE;
    RunningContinousPattern = running_cont_pattern;
    PatExecCxt = cxt;
    if (tpa_flag != evE_NoSyncFlag)
	TPAFlag = tpa_flag;
    if (tc_flag != evE_NoSyncFlag)
	TCFlag = tc_flag;
}

/* ***************************************************************************** */
/*                            class FailInfoSiteRecord                           */
/* ***************************************************************************** */

FailInfoSiteRecord::
FailInfoSiteRecord () :
    Site (ev_NoSite),
    VSegmentId (EVr_PT_INVALID_VSEGID),
    FailCounts (BASE_SHMINFO,0, 10, 10),
    BoardFailLogIndex (BASE_SHMINFO,-1, 10, 10, MAX_CPM_BOARDS, MAX_CPM_BOARDS),
    NeedSorting (FALSE),
    Available (TRUE)
{
}

/* ***************************************************************************** */

int32 FailInfoSiteRecord::
GetIndexForCount (int32 Count, boolean CreateIfNotFound) const
{
    int32 return_index = FailCounts.FindValue (Count);
    if ((return_index == -1) && (CreateIfNotFound == TRUE)) {
	FailInfoSiteRecord *non_const_this = (FailInfoSiteRecord *) this;
	return_index = non_const_this->FailCounts.FindEmpty ();
	tr_assert (return_index >= 0);
	// Add the new Count in database
	non_const_this -> NeedSorting = TRUE;
	(*non_const_this).FailCounts [return_index] = Count;
	// Also clear the BoardFailLogIndex for current Count to default value
	((*non_const_this).BoardFailLogIndex) [return_index].Zap ();
    }
    return (return_index);
}

/* ***************************************************************************** */

void FailInfoSiteRecord::
SortDatabaseByCount ()
{
    if (NeedSorting == TRUE) {
	int TotalCounts = NumFailCounts ();
	int *FailCountsArray = FailCounts.GetArray();
	VIntArray **BoardFailLogIndexArray = BoardFailLogIndex.GetArray ();
	for (int32 ii = 0; ii < (TotalCounts - 1); ii++) {
	    int32 SmallestCountValue = FailCountsArray[ii];
	    int32 SmallestCountIndex = ii;
	    for (int32 jj = ii + 1; jj < TotalCounts; jj++) {
		if (FailCountsArray[jj] < SmallestCountValue) {
		    SmallestCountValue = FailCountsArray[jj];
		    SmallestCountIndex = jj;
		}
	    }
	    if (SmallestCountIndex != ii) {
		// Swap ii'th element with SmallestCountIndex'th element
		FailCountsArray[SmallestCountIndex] = FailCountsArray[ii];
		FailCountsArray[ii] = SmallestCountValue;
		VIntArray *tempSwapPtr = BoardFailLogIndexArray[SmallestCountIndex];
		BoardFailLogIndexArray[SmallestCountIndex] = BoardFailLogIndexArray[ii];
		BoardFailLogIndexArray[ii] = tempSwapPtr;
	    }
	}
	NeedSorting = FALSE;
    }
}

/* ***************************************************************************** */

void FailInfoSiteRecord::
Clear ()
{
    FailCounts.Zap ();	// Clears to default value
    // No need to clear the BoardFailLogIndex, as it would be cleared as
    // and when new Counts are added to it (cleared by GetIndexForCount ()).
    NeedSorting = FALSE;
}

/* ***************************************************************************** */

void FailInfoSiteRecord::
MarkUsed (ev_SiteNumber site, int32 vsegid)
{
    tr_assert (Available == TRUE);
    Available  = FALSE;
    Site       = site;
    VSegmentId = vsegid;
    Clear ();
}

/* ***************************************************************************** */

ev_SiteNumber FailInfoSiteRecord::
GetSiteNumber () const
{
    return (Site);
}

/* ***************************************************************************** */

int32 FailInfoSiteRecord::
GetVSegmentId () const
{
    return (VSegmentId);
}
/* ***************************************************************************** */

boolean FailInfoSiteRecord::
IsAvailable () const
{
    return (Available);
}

/* ***************************************************************************** */

void FailInfoSiteRecord::
AddFail (int32 Count, int32 BoardId, int32 LogIndex)
{
    if ((BoardId >=0) && (BoardId < MAX_CPM_BOARDS)) {
	int32 CountIndex = GetIndexForCount (Count, TRUE);
	BoardFailLogIndex[CountIndex][BoardId] = LogIndex;
    }
}

/* ***************************************************************************** */

int32 FailInfoSiteRecord::
NumFailCounts () const
{
    return (FailCounts.LargestDefined() + 1);
}

/* ***************************************************************************** */

int32 *FailInfoSiteRecord::
GetFailCountsArray () const
{
    if (NeedSorting == TRUE) {
	FailInfoSiteRecord *non_const_this = (FailInfoSiteRecord *) this;
	non_const_this -> SortDatabaseByCount ();
    }
    return (int32 *)(FailCounts.GetArray ());
}

/* ***************************************************************************** */

const int32 *FailInfoSiteRecord::
GetFailIndexes (int32 Count) const
{
    int32 CountIndex = GetIndexForCount (Count);
    if (CountIndex >= 0)
	return BoardFailLogIndex[CountIndex].GetArray ();
    return NULL;
}

/* ***************************************************************************** */

void FailInfoSiteRecord::
DebugDump (FILE *fp, int32 indent) const
{
    fprintf (fp, "%sDebugDump of FailInfoSiteRecord:\n", EV_NS(ev_Indent (indent)));
    int32 NumTotalFails = NumFailCounts ();
    fprintf (fp, "%sSite = %d, VSegmentId = %d, NeedsSorting = %d, NumFailCounts = %d, Available = %d\n", EV_NS(ev_Indent (indent + 1)), Site, VSegmentId, NeedSorting, NumTotalFails, Available);
    // Display header
    fprintf (fp, "%s%8s ", EV_NS(ev_Indent (indent + 1)), EV_NS("FailCnt"));
    int32 board_index = 0;
    for (board_index = 0; board_index < MAX_CPM_BOARDS; board_index++) {
	fprintf (fp, "%4d ", board_index);
    }
    fprintf (fp, "\n");
    fprintf (fp, "%s%8s ", EV_NS(ev_Indent (indent + 1)), EV_NS("--------"));
    for (board_index = 0; board_index < MAX_CPM_BOARDS; board_index++) {
	fprintf (fp, "%4s ", EV_NS("----"));
    }
    fprintf (fp, "\n");
    // Display data
    int *FailCountsArray = FailCounts.GetArray();
    FailInfoSiteRecord *non_const_this = (FailInfoSiteRecord *) this;
    VIntArray **BoardFailLogIndexArray = non_const_this -> BoardFailLogIndex.GetArray ();
    for (int32 fail_index = 0; fail_index < NumTotalFails; fail_index++) {
	fprintf (fp, "%s%8d ", EV_NS(ev_Indent (indent + 1)), FailCountsArray[fail_index]);
	VIntArray *BoardFailLogIndexArrayForCount = BoardFailLogIndexArray[fail_index];
	int *BoardFailLogIndexs = BoardFailLogIndexArrayForCount -> GetArray ();
	for (board_index = 0; board_index < MAX_CPM_BOARDS; board_index++) {
	    if (BoardFailLogIndexs[board_index] != -1) {
		fprintf (fp, "%4d ", BoardFailLogIndexs[board_index]);
	    }
	    else {
		fprintf (fp, "%4s ", EV_NS(""));
	    }
	}
	fprintf (fp, "\n");
    }
    // Display footer
    fprintf (fp, "%s%8s ", EV_NS(ev_Indent (indent + 1)), EV_NS("--------"));
    for (board_index = 0; board_index < MAX_CPM_BOARDS; board_index++) {
	fprintf (fp, "%4s ", EV_NS("----"));
    }
    fprintf (fp, "\n");
}

/* ***************************************************************************** */
/*                             class FailInfoDatabase                            */
/* ***************************************************************************** */

FailInfoDatabase::
FailInfoDatabase () :
    FailInfoSiteRecords (BASE_SHMINFO,0, 4, 4)
{
}

/* ***************************************************************************** */

FailInfoDatabase::
~FailInfoDatabase ()
{
    int NumFailRecords = FailInfoSiteRecords.LargestDefined () + 1;
    for (int index = 0; index < NumFailRecords; index++) {
	FailInfoSiteRecord *RecordPtr = (FailInfoSiteRecord *)(FailInfoSiteRecords[index]);
	delete RecordPtr;
	FailInfoSiteRecords.Zap(index);
    }
}

/* ***************************************************************************** */

FailInfoSiteRecord *FailInfoDatabase::
GetFailInfoSiteRecord (ev_SiteNumber site, int32 vsegid, boolean CreateIfNotFound) const
{
    FailInfoSiteRecord *return_ptr = NULL;
    FailInfoDatabase *non_const_this = (FailInfoDatabase *) this;
    int NumFailRecords = FailInfoSiteRecords.LargestDefined () + 1;
    for (int index = 0; index < NumFailRecords; index++) {
	FailInfoSiteRecord *RecordPtr = (FailInfoSiteRecord *)(non_const_this -> FailInfoSiteRecords[index]);
	tr_assert (RecordPtr != NULL);
	if (RecordPtr -> IsAvailable ()) {	// Check for Available first.
	    if (CreateIfNotFound == TRUE) {
		RecordPtr -> MarkUsed (site, vsegid);
		return_ptr = RecordPtr;
	    }
	    break;	// out of the for loop
	}
	else if ((RecordPtr -> GetSiteNumber () == site) && (RecordPtr -> GetVSegmentId () == vsegid)) {
	    if (CreateIfNotFound == TRUE) {
		RecordPtr -> Clear ();	// Only the 1st call is made with CreateIfNotFound = TRUE, hence Clear() the record from last execution
	    }
	    return_ptr = RecordPtr;
	    break;	// out of the for loop
	}
    }
    if ((return_ptr == NULL) && (CreateIfNotFound == TRUE)) {
	FailInfoSiteRecord *RecordPtr = new FailInfoSiteRecord ();
	// 32_to_64_porting
	non_const_this -> FailInfoSiteRecords[NumFailRecords] = reinterpret_cast<intptr_t>(RecordPtr);
	RecordPtr -> MarkUsed (site, vsegid);
	return_ptr = RecordPtr;
    }
    return (return_ptr);
}

/* ***************************************************************************** */

void FailInfoDatabase::
DebugDump (FILE *fp, int32 indent) const
{
    fprintf (fp, "%sDebug dump of FailInfoDatabase:\n", EV_NS(ev_Indent (indent)));
    int NumFailRecords = FailInfoSiteRecords.LargestDefined () + 1;
    fprintf (fp, "%sNumFailRecords = %d\n", EV_NS(ev_Indent (indent + 1)), NumFailRecords);
    for (int index = 0; index < NumFailRecords; index++) {
	FailInfoSiteRecord *RecordPtr = (FailInfoSiteRecord *)(FailInfoSiteRecords[index]);
	tr_assert (RecordPtr != NULL);
	fprintf (fp, "%sFailInfoSiteRecords[%d]:\n", EV_NS(ev_Indent (indent + 1)), index);
	RecordPtr -> DebugDump (fp, indent + 2);
    }
}

/* ***************************************************************************** */
