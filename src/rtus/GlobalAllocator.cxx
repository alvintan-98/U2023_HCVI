/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: GlobalAllocator.cxx

	Created: 02-07-30 .Niraj.

	Purpose:

	History:

 ***************************************************************************/

#ifndef GLOBALALLOCATOR_HXX
#endif

#ifndef PATTERN_LOAD_H
#endif

#ifndef TESTER_CONFIG_H
#endif

#ifndef TPA_CONTEXT_H
#include <tpa_context.h>
#endif

#ifndef TPA_TEST_CONTEXT_H
#endif

/* ***************************************************************************** */

int32 GlobalAllocator::NewPatternId = -1;
int32 GlobalAllocator::NewContigPatternId = 5;
boolean GlobalAllocator::ContextPidCache = TRUE;
VIntArray GlobalAllocator::PidBoardIdArray (BASE_SHMINFO, -1, 32);
VIntArray GlobalAllocator::ContigPidBoardIdArray (BASE_SHMINFO, -1, 32);
BoardAllocator *GlobalAllocator::DummyCpmBoardAllocator = NULL;
BoardAllocator *GlobalAllocator::DummyDpmBoardAllocator = NULL;
BoardAllocatorArray *GlobalAllocator::DpmBoardArray = NULL;
ev_SegmentConfig GlobalAllocator::GlobalAllocSegmentConfig;	// Global SegmetConfig based on which allocation happens
ev_SegmentConfig GlobalAllocator::AllBoardSegmentConfig;
ev_SegmentConfig *GlobalAllocator::CurrentAllocSegmentConfigPtr = NULL;
boolean GlobalAllocator::MultiSegmentAllocator = FALSE;		// By default its a single segment/board allocator

/* ***************************************************************************** */

void GlobalAllocator::CheckPointers()
{
    if (DummyCpmBoardAllocator == NULL) {
	DummyCpmBoardAllocator = new(BASE_SHMINFO) BoardAllocator();
	DummyDpmBoardAllocator = new(BASE_SHMINFO) BoardAllocator();
	DpmBoardArray = new(BASE_SHMINFO) BoardAllocatorArray(BASE_SHMINFO, 32, 32);
	for (int ii = 0; ii < MAX_DPM_BOARDS; ii++)
	    (*DpmBoardArray)[ii] = *(new(BASE_SHMINFO) BoardAllocator());
    }
}

/* ***************************************************************************** */

ev_BoardsAllocatorIterator::
ev_BoardsAllocatorIterator (ev_SegmentConfig *seg_config_ptr) :
    Valid ((seg_config_ptr != NULL) ? true : false),
    StartIndex (0),
    CurrentIndex (0),
    NumSegmentBits (0)
{
    SegmentBitArray[0] = ev_NoMoreBoards;	// By default set the 1st element to invalid
    if (seg_config_ptr != NULL) {
	seg_config_ptr -> GetNumSegmentBits (SegmentBitArray, NumSegmentBits);
    }
}

// ---------------------------------------------------------------------------

ev_BoardsAllocatorIterator::
ev_BoardsAllocatorIterator (const ev_SegmentConfig &seg_config) :
    Valid (true),
    StartIndex (0),
    CurrentIndex (0),
    NumSegmentBits (0)
{
    SegmentBitArray[0] = ev_NoMoreBoards;	// By default set the 1st element to invalid
    seg_config.GetNumSegmentBits (SegmentBitArray, NumSegmentBits);
}

// ---------------------------------------------------------------------------

ev_BoardsAllocatorIterator::
~ev_BoardsAllocatorIterator ()
{
    // Intentionally left blank
    // Do not waste time in doing any clean-up, as object is temp.
}

// ---------------------------------------------------------------------------

int ev_BoardsAllocatorIterator::
Start ()
{
    if (Valid == true) {
	StartIndex = 0;
	CurrentIndex = 0;
	if (NumSegmentBits > 0) {
	    return (SegmentBitArray[0]);
	}
    }
    return (ev_NoMoreBoards);
}

// ---------------------------------------------------------------------------

int ev_BoardsAllocatorIterator::
Next ()
{
    if (NumSegmentBits > 0) {
	// Increment the CurrentIndex
	CurrentIndex++;
	if (CurrentIndex >= NumSegmentBits) {
	    CurrentIndex = 0;
	}
	if (CurrentIndex != StartIndex) {
	    return (SegmentBitArray[CurrentIndex]);
	}
    }
    return (ev_NoMoreBoards);
}

// ---------------------------------------------------------------------------

void ev_BoardsAllocatorIterator::
SetCurrentIndexAsStartIndex ()
{
    StartIndex = CurrentIndex;
}

// ---------------------------------------------------------------------------

const int *ev_BoardsAllocatorIterator::
GetBoardsData (int &num_boards) const
{
    num_boards = NumSegmentBits;
    return (SegmentBitArray);
}

/* ***************************************************************************** */

// GlobalAllocator::
// GlobalAllocator ()
// {
//     // Set the BoardId and MaxSize for DPM pattern allocators (one for each board)
//     for (short int board = 0; board < MAX_DPM_BOARDS; board++) {
// 	DpmBoardArray[board].SetBoardId (board);
// 	DpmBoardArray[board].SetTotalMemorySize (ev_conf.GetMaxDPM ());
//     }
//     // Set the BoardId and MaxSize for CPM pattern allocator
//     DummyCpmBoardAllocator.SetBoardId (MAX_DPM_BOARDS + 1);	// Mark its ID as one bigger than DpmBoardsIds
//     DummyCpmBoardAllocator.SetTotalMemorySize (ev_conf.GetMaxCPM ());
// }

// /* ***************************************************************************** */

// GlobalAllocator::
// ~GlobalAllocator ()
// {
// }

/* ***************************************************************************** */

void GlobalAllocator::
SetMaxPatternSize (ev_PT_patt_types pat_type, int32 max_pattern_size)
{
    // Set to use only the Board 0 (1st board) for DPM pattern allocation by default for GlobalAllocation
    CheckPointers();
    GlobalAllocator::GlobalAllocSegmentConfig.Set (0);
    switch (pat_type) {
	case EVr_CPM: {
	    // Set the MaxSize for CPM pattern allocators (dummy allocattor)
	    DummyCpmBoardAllocator -> SetTotalMemorySize (max_pattern_size *8 );
	    // Also update the BoardId
	    DummyCpmBoardAllocator -> SetBoardId (MAX_DPM_BOARDS + 1);
	}
	break;
	case EVr_DPM: {
	    // Set the MaxSize for DPM pattern allocators (one for each board)
	    for (short int board = 0; board < MAX_DPM_BOARDS; board++) {
		(*DpmBoardArray)[board].dref() -> SetTotalMemorySize (max_pattern_size);
		// Also update the BoardId
		(*DpmBoardArray)[board].dref() -> SetBoardId (board);
	    }
	    // Set the MaxSize for DPM pattern allocators (dummy allocattor)
	    // Note : Multiply by 2 is arbitary, if needed it can be increased
	    //        Its to take in accout that all VSegId which doesn't have
	    //        any boards associated to them, uses this dummy board allocator
	    DummyDpmBoardAllocator -> SetTotalMemorySize (max_pattern_size * 2);
	    // Also update the BoardId
	    DummyDpmBoardAllocator -> SetBoardId (MAX_DPM_BOARDS + 2);
	}
	break;
	default: {	// Only Cpm and Dpm pattern types are supported
	    // tr_assert (TRUE);
	}
	break;
    }
}

/* ***************************************************************************** */

int32 GlobalAllocator::
CheckUnusedMemory (ev_PT_patt_types pat_type, int32 size, short contig_patid, short exec_mode, boolean from_top, int32 modulo, int32 GlobalAddress)
{
    TR_DEBUG6 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::CheckUnusedMemory (size = %d, contig_patid = %d, exec_mode = %d, from_top = %d, modulo = %d, GlobalAddress = %d)", size, contig_patid, exec_mode, from_top, modulo, GlobalAddress);
    CheckPointers();
    switch (pat_type) {
	case EVr_CPM: {
	    if (GlobalAddress == -1) {
		GlobalAddress = ((from_top == TRUE) ? ev_conf.GetMaxCPM() : 0);
	    }
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), GlobalAddress = %d", GlobalAddress);
	    int32 free_block_index = -1;
	    int32 board_address = DummyCpmBoardAllocator -> CheckUnusedMemory (GlobalAddress, size, contig_patid, exec_mode, from_top, modulo, free_block_index);
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), FreeSpaceAddress = %d", board_address);
	    if (board_address == EVe_PT_MEM_FULL) {
		GlobalAddress = EVe_PT_MEM_FULL;
	    }
	    else {
		if ((from_top == FALSE) && (board_address > GlobalAddress)) {
		    GlobalAddress = board_address;
		    TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), Updating GlobalAddress to %d", GlobalAddress);
		}
		else if ((from_top == TRUE) && (board_address < GlobalAddress)) {
		    GlobalAddress = board_address;
		    TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), Updating GlobalAddress to %d", GlobalAddress);
		}
	    }
	}
	break;
	case EVr_DPM: {
	    if (GlobalAddress == -1) {
		GlobalAddress = ((from_top == TRUE) ? ev_conf.GetMaxDPM() : 0);
	    }
	    TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), GlobalAddress = %d", GlobalAddress);
	    boolean BoardsChecked = FALSE;
	    ev_BoardsAllocatorIterator CheckBoardIter (*GlobalAllocator::CurrentAllocSegmentConfigPtr);
	    for (int32 board_id = CheckBoardIter.Start (); board_id != ev_NoMoreBoards; board_id = CheckBoardIter.Next ()) {
		BoardsChecked = TRUE;
		int32 free_block_index = -1;
		int32 board_address = (*DpmBoardArray)[board_id].dref() -> CheckUnusedMemory (GlobalAddress, size, contig_patid, exec_mode, from_top, modulo, free_block_index);
		TR_DEBUG2 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), Board = %d, FreeSpaceAddress = %d", board_id, board_address);
		if (board_address == EVe_PT_MEM_FULL) {
		    GlobalAddress = EVe_PT_MEM_FULL;
		    break;
		}
		else {
		    if ((from_top == FALSE) && (board_address > GlobalAddress)) {
			GlobalAddress = board_address;
			CheckBoardIter.SetCurrentIndexAsStartIndex ();
			TR_DEBUG2 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), Updating GlobalAddress to %d, due to Board %d", GlobalAddress, board_id);
		    }
		    else if ((from_top == TRUE) && (board_address < GlobalAddress)) {
			GlobalAddress = board_address;
			CheckBoardIter.SetCurrentIndexAsStartIndex ();
			TR_DEBUG2 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), Updating GlobalAddress to %d, due to Board %d", GlobalAddress, board_id);
		    }
		}
	    }
	    if (BoardsChecked == FALSE) {
		int32 free_block_index = -1;
		int32 board_address = DummyDpmBoardAllocator -> CheckUnusedMemory (GlobalAddress, size, contig_patid, exec_mode, from_top, modulo, free_block_index);
		TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), FreeSpaceAddress = %d", board_address);
		if (board_address == EVe_PT_MEM_FULL) {
		    GlobalAddress = EVe_PT_MEM_FULL;
		}
		else {
		    if ((from_top == FALSE) && (board_address > GlobalAddress)) {
			GlobalAddress = board_address;
			TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), Updating GlobalAddress to %d", GlobalAddress);
		    }
		    else if ((from_top == TRUE) && (board_address < GlobalAddress)) {
			GlobalAddress = board_address;
			TR_DEBUG1 (EV_PT_ALLOC, BIT_10, 0, "Inside   GA::CheckUnusedMemory (...), Updating GlobalAddress to %d", GlobalAddress);
		    }
		    else {
			GlobalAddress = EVe_PT_MEM_FULL;
		    }
		}
	    }
	}
	break;
	default: {	// Only Cpm and Dpm pattern types are supported
	    // tr_assert (TRUE);
	}
	break;
    }
    TR_DEBUG6 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::CheckUnusedMemory (size = %d, contig_patid = %d, exec_mode = %d, from_top = %d, modulo = %d, ...) = %d)", size, contig_patid, exec_mode, from_top, modulo, GlobalAddress);
    return (GlobalAddress);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
AllocatePattern (int vsegid, ev_PT_patt_types pat_type, int32 size, short contig_patid, short exec_mode, boolean from_top, int32 modulo, int32 start_address)
{
    TR_DEBUG6 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::AllocatePattern (size = %d, contig_patid = %d, exec_mode = %d, from_top = %d, modulo = %d, start_address = %d)", size, contig_patid, exec_mode, from_top, modulo, start_address);
    CheckPointers();
    // Reset the AllocatorSegmentConfig to be used
    GlobalAllocator::CurrentAllocSegmentConfigPtr = NULL;
    if ((vsegid != EVr_PT_INVALID_VSEGID) && (vsegid != EVr_PT_SINGLE_SEGMENT_VSEGID) && (cxt != NULL)) {
	// Set the AllocatorSegmentConfig to be used for current VSegmentId
	GlobalAllocator::CurrentAllocSegmentConfigPtr = cxt -> GetSegmentConfig (vsegid);
    }
    // If AllocatorSegmentconfig is still NULL (invalid vsegid), use the static GlobalAllocSegmentConfig
    if (GlobalAllocator::CurrentAllocSegmentConfigPtr == NULL) {
	GlobalAllocator::CurrentAllocSegmentConfigPtr = &GlobalAllocator::GlobalAllocSegmentConfig;
    }
    int32 return_pid = EVe_PT_MEM_FULL;
    int32 GlobalAddress = CheckUnusedMemory (pat_type, size, contig_patid, exec_mode, from_top, modulo, start_address);
    if (((contig_patid == EVr_PT_DPM_MEM_ADDR) || (contig_patid == EVr_PT_CPM_MEM_ADDR)) && (GlobalAddress != start_address)) {
	// Could not force/allocate the pattern memory at the specified location
	return_pid = EVe_PT_MEM_FULL;
    }
    else if (GlobalAddress != EVe_PT_MEM_FULL) {
	// Increment the PatternId or ContigPatternId counter value
	if (contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) {
	    return_pid = GlobalAllocator::GetNewContigPatternId ();
	    // Set the global variables CurrentContigPatternId and CurrentPatternId of BoardAllocator
	    BoardAllocator::SetContigPatternId (return_pid);
	    BoardAllocator::SetPatternId (-1);
	}
	else {
	    return_pid = GlobalAllocator::GetNewPatternId ();
	    // Set the global variables CurrentContigPatternId and CurrentPatternId of BoardAllocator
	    BoardAllocator::SetContigPatternId (contig_patid);
	    BoardAllocator::SetPatternId (return_pid);
	}
	// Initialize to invalid/default value
	int32 FirstAllocatorBoardId = GlobalAllocator::PidBoardIdArray.GetDefault ();
	switch (pat_type) {
	    case EVr_CPM: {
		int32 board_pid = DummyCpmBoardAllocator -> AllocatePattern (vsegid, GlobalAddress, size, contig_patid, exec_mode, from_top, modulo);
		FirstAllocatorBoardId = DummyCpmBoardAllocator -> GetBoardId ();
	    }
	    break;
	    case EVr_DPM: {
		boolean BoardsChecked = FALSE;
		// Allocate the memory across all the boards starting from GlobalAddress
		ev_BoardsAllocatorIterator AllocBoardIter (*GlobalAllocator::CurrentAllocSegmentConfigPtr);
		for (int32 board_id = AllocBoardIter.Start (); board_id != ev_NoMoreBoards; board_id = AllocBoardIter.Next ()) {
		    BoardsChecked = TRUE;
		    int32 board_pid = (*DpmBoardArray)[board_id].dref() -> AllocatePattern (vsegid, GlobalAddress, size, contig_patid, exec_mode, from_top, modulo);
		    if (FirstAllocatorBoardId == -1) {
			FirstAllocatorBoardId = (*DpmBoardArray)[board_id].dref() -> GetBoardId ();
		    }
		}
		if (BoardsChecked == FALSE) {
		    int32 board_pid = DummyDpmBoardAllocator -> AllocatePattern (vsegid, GlobalAddress, size, contig_patid, exec_mode, from_top, modulo);
		    FirstAllocatorBoardId = DummyDpmBoardAllocator -> GetBoardId ();
		}
	    }
	    break;
	    default: {	// Only Cpm and Dpm pattern types are supported
		// tr_assert (TRUE);
	    }
	    break;
	}
	// Update the global Pid/ContigPid BoardIdArray for faster reverse lookup
	if (FirstAllocatorBoardId != -1) {
	    if (contig_patid == EVr_PT_ALLOCATE_CONTIG_PATTERN_ID) {
		GlobalAllocator::ContigPidBoardIdArray [return_pid] = BUILD_BOARDID_WITH_INDEX(FirstAllocatorBoardId, BoardAllocator::GetCachedLastUsedBlockIndex ());
		if (cxt != NULL) cxt -> AddContextContigPid(return_pid);
	    }
	    else {
		GlobalAllocator::PidBoardIdArray [return_pid] = BUILD_BOARDID_WITH_INDEX(FirstAllocatorBoardId, BoardAllocator::GetCachedLastUsedBlockIndex ());
		if (cxt != NULL) cxt -> AddContextPid(return_pid);
	    }
	}
    }
    TR_DEBUG7 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::AllocatePattern (size = %d, contig_patid = %d, exec_mode = %d, from_top = %d, modulo = %d, start_address = %d) = %d", size, contig_patid, exec_mode, from_top, modulo, start_address, return_pid);
    return (return_pid);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
TotalFreeSpace (int32 vsegment_id, ev_PT_patt_types pat_type)
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::TotalFreeSpace (vsegment_id = %d, pat_type = %d)", vsegment_id, pat_type);
    CheckPointers();
    int32 free_space = 0;
    switch (pat_type) {
	case EVr_CPM: {
	    free_space = ev_conf.GetMaxCPM() - RESERVED_CPM_SIZE;
	    // free_space = DummyCpmBoardAllocator -> GetTotalFreeSpace ();
	}
	break;
	case EVr_DPM: {
	    // Reset the AllocatorSegmentConfig to be used
	    GlobalAllocator::CurrentAllocSegmentConfigPtr = NULL;
	    if ((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id != EVr_PT_SINGLE_SEGMENT_VSEGID) && (cxt != NULL)) {
		// Set the AllocatorSegmentConfig to be used for current VSegmentId
		GlobalAllocator::CurrentAllocSegmentConfigPtr = cxt -> GetSegmentConfig (vsegment_id);
	    }
	    // If AllocatorSegmentconfig is still NULL (invalid vsegment_id), use the static GlobalAllocSegmentConfig
	    if (GlobalAllocator::CurrentAllocSegmentConfigPtr == NULL) {
		GlobalAllocator::CurrentAllocSegmentConfigPtr = &GlobalAllocator::GlobalAllocSegmentConfig;
	    }
	    ev_BoardsAllocatorIterator AllocBoardIter (*GlobalAllocator::CurrentAllocSegmentConfigPtr);
	    // Find the largest DPM free space on all the boards
	    for (int32 board_id = AllocBoardIter.Start (); board_id != ev_NoMoreBoards; board_id = AllocBoardIter.Next ()) {
		int32 board_free_space = (*DpmBoardArray)[board_id].dref() -> GetTotalFreeSpace ();
		if (board_free_space > free_space) {
		    free_space = board_free_space;
		}
	    }
	    // Update the total DPM free space, from the Dummy DPM allocator (if it has less memory available)
	    if (DummyDpmBoardAllocator -> GetTotalFreeSpace () < free_space) {
		free_space = DummyDpmBoardAllocator -> GetTotalFreeSpace ();
	    }
	}
	break;
	default: {	// Only Cpm and Dpm pattern types are supported
	    // tr_assert (TRUE);
	}
	break;
    }
    TR_DEBUG3 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::TotalFreeSpace (vsegment_id = %d, pat_type = %d) = %d", vsegment_id, pat_type, free_space);
    return (free_space);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
LargestContigFreeSpace (int32 vsegment_id, ev_PT_patt_types pat_type)
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::LargestContigFreeSpace (vsegment_id = %d, pat_type = %d)", vsegment_id, pat_type);
    CheckPointers();
    int32 largest_free_space = 0;
    switch (pat_type) {
	case EVr_CPM: {
	    largest_free_space = ev_conf.GetMaxCPM() - RESERVED_CPM_SIZE;
	    // largest_free_space = DummyCpmBoardAllocator -> GetLargestFreeSpace ();
	}
	break;
	case EVr_DPM: {
	    // Reset the AllocatorSegmentConfig to be used
	    GlobalAllocator::CurrentAllocSegmentConfigPtr = NULL;
	    if ((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id != EVr_PT_SINGLE_SEGMENT_VSEGID) && (cxt != NULL)) {
		// Set the AllocatorSegmentConfig to be used for current VSegmentId
		GlobalAllocator::CurrentAllocSegmentConfigPtr = cxt -> GetSegmentConfig (vsegment_id);
	    }
	    // If AllocatorSegmentconfig is still NULL (invalid vsegment_id), use the static GlobalAllocSegmentConfig
	    if (GlobalAllocator::CurrentAllocSegmentConfigPtr == NULL) {
		GlobalAllocator::CurrentAllocSegmentConfigPtr = &GlobalAllocator::GlobalAllocSegmentConfig;
	    }
	    ev_BoardsAllocatorIterator AllocBoardIter (*GlobalAllocator::CurrentAllocSegmentConfigPtr);
	    // Find the largest DPM free space on all the boards
	    for (int32 board_id = AllocBoardIter.Start (); board_id != ev_NoMoreBoards; board_id = AllocBoardIter.Next ()) {
		int32 board_largest_free_space = (*DpmBoardArray)[board_id].dref() -> GetLargestFreeSpace ();
		if (board_largest_free_space > largest_free_space) {
		    largest_free_space = board_largest_free_space;
		}
	    }
	    // Update the largest DPM free space, from the Dummy DPM allocator (if it has less memory available)
	    if (DummyDpmBoardAllocator -> GetLargestFreeSpace () < largest_free_space) {
		largest_free_space = DummyDpmBoardAllocator -> GetLargestFreeSpace ();
	    }
	}
	break;
	default: {	// Only Cpm and Dpm pattern types are supported
	    // tr_assert (TRUE);
	}
	break;
    }
    TR_DEBUG3 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::LargestContigFreeSpace (vsegment_id = %d, pat_type = %d) = %d", vsegment_id, pat_type, largest_free_space);
    return (largest_free_space);
}

/* ***************************************************************************** */

boolean GlobalAllocator::
GetPidDetailsFromAddr (int32 vsegment_id, ev_PT_patt_types pat_type, int32 addr, int32 &pat_id, int32 &start_addr, int32 &end_addr, int32 &offset, int32 &exec_mode)
{
    // Do not bother to look for invalid address
    if (addr < 0) {
	return (FALSE);
    }
    CheckPointers();
    switch (pat_type) {
	case EVr_CPM: {
	    if (cxt == NULL) {	// Protection for cxt not being set yet
		if (DummyCpmBoardAllocator -> GetPidDetailsFromAddr (vsegment_id, addr, pat_id, start_addr, end_addr, offset, exec_mode) == TRUE) {
		    return (TRUE);
		}
		return FALSE;
	    }
	    int map_index = EVr_BLOCK_NUM(addr);
	    if ((map_index < (RESERVED_CPM_SIZE/OVERLAY_BLOCK_SIZE)) || (map_index >= EV_DIM (CpmOverlayMemoryMap)))
		return FALSE;
	    ev_SegmentConfig *segment_config_ptr = NULL;
	    if ((cxt != NULL) && (vsegment_id != EVr_PT_INVALID_VSEGID)) {
		// Set the SegmentConfig to be used for current VSegmentId
		segment_config_ptr = cxt -> GetSegmentConfig (vsegment_id);
	    }
	    // If Segmentconfig is still NULL (invalid vsegid), use the static AllBoardSegmentConfig
	    if (segment_config_ptr == NULL) {
		segment_config_ptr = GlobalAllocator::GetAllBoardSegmentConfig ();
	    }
	    ev_BoardsAllocatorIterator BoardIter (segment_config_ptr);
	    int32 board_id = BoardIter.Start ();
            int oid = CpmOverlayMemoryMap[map_index][board_id];
	    GpidObject *existing_gpidptr = NULL;
	    // All patterns are cached for VX4
	    if (oid > 0) {
		/* It's Oid */
		OverlayDataBlock *existing_optr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[oid];
		// tr_assert (existing_optr != NULL);
		existing_gpidptr = (existing_optr != NULL) ? existing_optr -> GetParentGpidPtr () : NULL;
		// tr_assert (existing_gpidptr != NULL);
	    }
	    if (existing_gpidptr != NULL) {
		int existing_GpidObject_start_addr = existing_gpidptr -> GetStartAddr ();
		int existing_GpidObject_end_addr   = existing_gpidptr -> GetStartAddr () + existing_gpidptr -> GetSize () - 1;
		if ((addr >= existing_GpidObject_start_addr) && (addr <= existing_GpidObject_end_addr) && (((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id == existing_gpidptr -> GetVSegmentId ())) || (vsegment_id == EVr_PT_INVALID_VSEGID))) {
		    pat_id     = existing_gpidptr -> GetPid ();
		    start_addr = existing_GpidObject_start_addr;
		    end_addr   = existing_GpidObject_end_addr;
		    offset     = addr - existing_GpidObject_start_addr;
		    exec_mode  = existing_gpidptr -> GetExecMode ();
		    return (TRUE);
		}
		else {
		    // First search for next GpidObject which is part of current thread definition
		    if ((PatternManagement::GetCurrentLoadedThreadReloadId () != -1) && (cxt != NULL)) {
			VIntArray &Pids = cxt -> ThreadIdPatIdArray [PatternManagement::GetCurrentLoadedThreadReloadId ()];
			int numPids = Pids.LargestDefined () + 1;
			for (int jj = 0; jj < numPids; jj++) {
			    if ((EVr_VALID_PID (Pids[jj])) && (cxt -> GpidArray [Pids[jj]] != 0)) {
				/* it's CPM pattern */
				GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [Pids[jj]]];
				// tr_assert (gpidPtr != NULL);
				if (gpidPtr != NULL) {
				    int GpidObject_start_addr = gpidPtr -> GetStartAddr ();
				    int GpidObject_end_addr   = gpidPtr -> GetStartAddr () + gpidPtr -> GetSize () - 1;
				    if ((addr >= GpidObject_start_addr) && (addr <= GpidObject_end_addr) && (((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id == gpidPtr -> GetVSegmentId ())) || (vsegment_id == EVr_PT_INVALID_VSEGID))) {
					pat_id     = gpidPtr -> GetPid ();
					start_addr = GpidObject_start_addr;
					end_addr   = GpidObject_end_addr;
					offset     = addr - GpidObject_start_addr;
					exec_mode  = gpidPtr -> GetExecMode ();
					return (TRUE);
				    }
				}
			    }
			}
		    }
		    // If still not found, search all GpidObject to find first GpidObject at given address
		    int num_gpids = GpidObject::GpidPtrArray().LargestDefined() + 1;
		    GpidObject *local_gpidptr = NULL;
		    int local_gpid_index = 0;
		    while (TRUE) {
			// Get the next valid GpidObject index
			do {
			    local_gpid_index++;
			} while ((local_gpid_index < num_gpids) && (GpidObject::GpidPtrArray()[local_gpid_index] == 0));
			// Verify that we have not reached to the end
			if ((local_gpid_index >= num_gpids) || (GpidObject::GpidPtrArray()[local_gpid_index] == 0))
			    break;	// Break out of the infinite loop. Error condition.
			local_gpidptr = (GpidObject *)GpidObject::GpidPtrArray()[local_gpid_index];
			int local_GpidObject_start_addr = local_gpidptr -> GetStartAddr ();
			int local_GpidObject_end_addr   = local_gpidptr -> GetStartAddr () + local_gpidptr -> GetSize () - 1;
			if ((addr >= local_GpidObject_start_addr) && (addr <= local_GpidObject_end_addr) && (((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id == local_gpidptr -> GetVSegmentId ())) || (vsegment_id == EVr_PT_INVALID_VSEGID))) {
			    pat_id     = local_gpidptr -> GetPid ();
			    start_addr = local_GpidObject_start_addr;
			    end_addr   = local_GpidObject_end_addr;
			    offset     = addr - local_GpidObject_start_addr;
			    exec_mode  = local_gpidptr -> GetExecMode ();
			    return (TRUE);
			}
		    }
		}
	    }
	}
	break;
	case EVr_DPM: {
	    // Reset the AllocatorSegmentConfig to be used
	    GlobalAllocator::CurrentAllocSegmentConfigPtr = NULL;
	    if ((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id != EVr_PT_SINGLE_SEGMENT_VSEGID) && (cxt != NULL)) {
		GlobalAllocator::CurrentAllocSegmentConfigPtr = cxt -> GetSegmentConfig (vsegment_id);
	    }
	    // If AllocatorSegmentconfig is still NULL (invalid vsegment_id), use the static GlobalAllocSegmentConfig
	    if (GlobalAllocator::CurrentAllocSegmentConfigPtr == NULL) {
		GlobalAllocator::CurrentAllocSegmentConfigPtr = &GlobalAllocator::GlobalAllocSegmentConfig;
	    }
	    boolean BoardsChecked = FALSE;
	    // Go though all the DPM allocators for current segment config and return first Pid at that address
	    ev_BoardsAllocatorIterator AllocBoardIter (*GlobalAllocator::CurrentAllocSegmentConfigPtr);
	    for (int32 board_id = AllocBoardIter.Start (); board_id != ev_NoMoreBoards; board_id = AllocBoardIter.Next ()) {
		BoardsChecked = TRUE;
		if ((*DpmBoardArray)[board_id].dref() -> GetPidDetailsFromAddr (vsegment_id, addr, pat_id, start_addr, end_addr, offset, exec_mode) == TRUE) {
		    return (TRUE);
		}
		else if (vsegment_id == EVr_PT_SINGLE_SEGMENT_VSEGID) {
		    break; // out of for (int32 board_id = AllocBoardIter.Start (); ...) loop
		}
	    }
	    if (BoardsChecked == FALSE) {
		// If we are here, it means none of the boards used that address, check with Dummy DPM allocator
		if (DummyDpmBoardAllocator -> GetPidDetailsFromAddr (vsegment_id, addr, pat_id, start_addr, end_addr, offset, exec_mode) == TRUE) {
		    return (TRUE);
		}
	    }
	    if ((vsegment_id != EVr_PT_INVALID_VSEGID) && (vsegment_id != EVr_PT_SINGLE_SEGMENT_VSEGID) && (cxt != NULL)) {
		// If we are here, it means something is not correct. Look at all the boards, irrespective of segment config.
		// Go though all the DPM allocators and return first Pid at that address
		for (short int board = 0; board < MAX_DPM_BOARDS; board++) {
		    if ((*DpmBoardArray)[board].dref() -> GetPidDetailsFromAddr (vsegment_id, addr, pat_id, start_addr, end_addr, offset, exec_mode) == TRUE) {
			return (TRUE);
		    }
		}
	    }
	    // If we are here, it means none of the boards used that address, check with Dummy DPM allocator
	    if (DummyDpmBoardAllocator -> GetPidDetailsFromAddr (vsegment_id, addr, pat_id, start_addr, end_addr, offset, exec_mode) == TRUE) {
		return (TRUE);
	    }
	}
	break;
	default: {	// Only Cpm and Dpm pattern types are supported
	    // tr_assert (TRUE);
	}
	break;
    }
    return (FALSE);
}

/* ***************************************************************************** */

boolean GlobalAllocator::
DeletePattern (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::DeletePattern (pat_id = %d)", pat_id);
    CheckPointers();
    // If any of the board has that pat_id, return TRUE, else FALSE
    boolean return_status = FALSE;
    if (EVr_VALID_PID (pat_id)) {
	int32 board_id = GET_BOARDID(GlobalAllocator::PidBoardIdArray [pat_id]);
	if (board_id == MAX_DPM_BOARDS + 1) {			// Its a Cpm pattern
	    return_status |= DummyCpmBoardAllocator -> DeletePattern (pat_id);
	}
	else if ((board_id >= 0) && (board_id <= MAX_DPM_BOARDS)) {	// Its a Dpm pattern
            ev_BoardsAllocatorIterator AllocBoardIter (*GlobalAllocator::CurrentAllocSegmentConfigPtr);
            for (int32 board = AllocBoardIter.Start (); board != ev_NoMoreBoards; board = AllocBoardIter.Next ()) {
		return_status |= (*DpmBoardArray)[board].dref() -> DeletePattern (pat_id);
	    }
	}
	else if (board_id == MAX_DPM_BOARDS + 2) {			// Its a dummy Dpm pattern
	    return_status |= DummyDpmBoardAllocator -> DeletePattern (pat_id);
	}
	else {	// Its invalid pat_id
	    // tr_assert (TRUE);
	}

	if ((cxt != NULL) && (return_status == TRUE)) {
	    GlobalAllocator::PidBoardIdArray.Zap (pat_id);	// Zap to default value, as pat_id is no longer valid
	    cxt -> RemoveContextPid (pat_id);
	}
    }

    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::DeletePattern (pat_id = %d) = %d", pat_id, return_status);
    return (return_status);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
GetPidAddr (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::GetPidAddr (pat_id = %d)", pat_id);
    CheckPointers();
    // If any of the board has that pat_id, return pat_id's address, else -1
    int return_addr = -1;
    if (EVr_VALID_PID (pat_id)) {
	int32 board_id_with_block_index = GlobalAllocator::PidBoardIdArray [pat_id];
	int32 board_id = GET_BOARDID(board_id_with_block_index);
	int32 block_index = GET_BLOCK_INDEX(board_id_with_block_index);
	if (board_id == MAX_DPM_BOARDS + 1) {			// Its a Cpm pattern
	    if ((cxt != NULL) && (pat_id > 0)) {
		GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [pat_id]];
		// tr_assert (gpidPtr != NULL);
		if (gpidPtr != NULL) {
		    return_addr = gpidPtr -> GetStartAddr ();
		}
	    }
	    else {	// Protection for cxt not being set yet
		return_addr = DummyCpmBoardAllocator -> GetPidAddress (pat_id, block_index);
	    }
	}
	else if ((board_id >= 0) && (board_id <= MAX_DPM_BOARDS)) {	// Its a Dpm pattern
	    // Check in the the 1st board (board_id)
	    return_addr = (*DpmBoardArray)[board_id].dref() -> GetPidAddress (pat_id, block_index);
	}
	else if (board_id == MAX_DPM_BOARDS + 2) {			// Its a dummy Dpm pattern
	    // Check in the dummy DPM board (MAX_DPM_BOARDS + 2)
	    return_addr = DummyDpmBoardAllocator -> GetPidAddress (pat_id, block_index);
	}
	else {	// Its invalid pat_id
	    // tr_assert (TRUE);
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::GetPidAddr (pat_id = %d) = %d", pat_id, return_addr);
    return (return_addr);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
GetPidSize (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::GetPidSize (pat_id = %d)", pat_id);
    CheckPointers();
    // If any of the board has that pat_id, return pat_id's size, else 0
    int return_size = 0;
    if (EVr_VALID_PID (pat_id)) {
	int32 board_id_with_block_index = GlobalAllocator::PidBoardIdArray [pat_id];
	int32 board_id = GET_BOARDID(board_id_with_block_index);
	int32 block_index = GET_BLOCK_INDEX(board_id_with_block_index);
	if (board_id == MAX_DPM_BOARDS + 1) {			// Its a Cpm pattern
	    if ((cxt != NULL) && (pat_id > 0)) {
		GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [pat_id]];
		// tr_assert (gpidPtr != NULL);
		if (gpidPtr != NULL) {
		    return_size = gpidPtr -> GetSize ();
		}
	    }
	    else {	// Protection for cxt not being set yet
		return_size = DummyCpmBoardAllocator -> GetPidSize (pat_id, block_index);
	    }
	}
	else if ((board_id >= 0) && (board_id <= MAX_DPM_BOARDS)) {	// Its a Dpm pattern
	    // Check in the the 1st board (board_id)
	    return_size = (*DpmBoardArray)[board_id].dref() -> GetPidSize (pat_id, block_index);
	}
	else if (board_id == MAX_DPM_BOARDS + 2) {			// Its a dummy Dpm pattern
	    // Check in the dummy DPM board (MAX_DPM_BOARDS + 2)
	    return_size = DummyDpmBoardAllocator -> GetPidSize (pat_id, block_index);
	}
	else {	// Its invalid pat_id
	    // tr_assert (TRUE);
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::GetPidSize (pat_id = %d) = %d", pat_id, return_size);
    return (return_size);
}

/* ***************************************************************************** */

ev_PT_patt_types GlobalAllocator::
GetPidType (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::GetPidType (pat_id = %d)", pat_id);
    CheckPointers();
    // If any of the board has that pat_id, return pat_id's type, else EVr_MAX_PTYPE
    ev_PT_patt_types return_type = EVr_MAX_PTYPE;
    if (EVr_VALID_PID (pat_id)) {
	int32 board_id = GET_BOARDID(GlobalAllocator::PidBoardIdArray [pat_id]);
	if (board_id == MAX_DPM_BOARDS + 1) {			// Its a Cpm pattern
	    return_type = EVr_CPM;
	}
	else if ((board_id >= 0) && (board_id <= MAX_DPM_BOARDS)) {	// Its a Dpm pattern
	    return_type = EVr_DPM;
	}
	else if (board_id == MAX_DPM_BOARDS + 2) {			// Its a dummy Dpm pattern
	    return_type = EVr_DPM;
	}
	else {	// Its invalid pat_id
	    // tr_assert (TRUE);
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::GetPidType (pat_id = %d) = %d", pat_id, return_type);
    return (return_type);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
GetPidPmid (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::GetPidPmid (pat_id = %d)", pat_id);
    CheckPointers();
    // If any of the board has that pat_id, return pat_id's type, else EVr_PT_NO_PMID
    int return_pmid = EVr_PT_NO_PMID;
    if (EVr_VALID_PID (pat_id)) {
	int32 board_id_with_block_index = GlobalAllocator::PidBoardIdArray [pat_id];
	int32 board_id = GET_BOARDID(board_id_with_block_index);
	int32 block_index = GET_BLOCK_INDEX(board_id_with_block_index);
	if (board_id == MAX_DPM_BOARDS + 1) {			// Its a Cpm pattern
	    // No Pmid used for CPM patterns at present.
	}
	else if ((board_id >= 0) && (board_id <= MAX_DPM_BOARDS)) {	// Its a Dpm pattern
	    return_pmid = (*DpmBoardArray)[board_id].dref() -> GetPidPmid (pat_id, block_index);
	}
	else if (board_id == MAX_DPM_BOARDS + 2) {			// Its a dummy Dpm pattern
	    return_pmid = DummyDpmBoardAllocator -> GetPidPmid (pat_id, block_index);
	}
	else {	// Its invalid pat_id
	    // tr_assert (TRUE);
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::GetPidPmid (pat_id = %d) = %d", pat_id, return_pmid);
    return (return_pmid);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
GetPidExecMode (int32 pat_id)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::GetPidExecMode (pat_id = %d)", pat_id);
    CheckPointers();
    // If any of the board has that pat_id, return pat_id's exec_mode, else EVP_END_EXECUTE_MODE
    int return_mode = EVP_END_EXECUTE_MODE;
    if (EVr_VALID_PID (pat_id)) {
	int32 board_id_with_block_index = GlobalAllocator::PidBoardIdArray [pat_id];
	int32 board_id = GET_BOARDID(board_id_with_block_index);
	int32 block_index = GET_BLOCK_INDEX(board_id_with_block_index);
	if (board_id == MAX_DPM_BOARDS + 1) {			// Its a Cpm pattern
	    if ((cxt != NULL) && (pat_id > 0)) {
		GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [pat_id]];
		// tr_assert (gpidPtr != NULL);
		if (gpidPtr != NULL) {
		    return_mode = gpidPtr -> GetExecMode ();
		}
	    }
	    else {	// Protection for cxt not being set yet
		return_mode = DummyCpmBoardAllocator -> GetPidExecMode (pat_id, block_index);
	    }
	}
	else if ((board_id >= 0) && (board_id <= MAX_DPM_BOARDS)) {	// Its a Dpm pattern
	    return_mode = (*DpmBoardArray)[board_id].dref() -> GetPidExecMode (pat_id, block_index);
	}
	else if (board_id == MAX_DPM_BOARDS + 2) {			// Its a dummy Dpm pattern
	    return_mode = DummyDpmBoardAllocator -> GetPidExecMode (pat_id, block_index);
	}
	else {	// Its invalid pat_id
	    // tr_assert (TRUE);
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::GetPidExecMode (pat_id = %d) = %d", pat_id, return_mode);
    return (return_mode);
}

/* ***************************************************************************** */

boolean GlobalAllocator::
DeleteContigPattern (short contig_patid)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::DeleteContigPattern (contig_patid = %d)", contig_patid);
    CheckPointers();
    // If any of the board has that contig_patid, return TRUE, else FALSE
    boolean return_status = FALSE;
    if (contig_patid >= 0) {
	int32 board_id = GET_BOARDID(GlobalAllocator::ContigPidBoardIdArray [contig_patid]);
	if (board_id == MAX_DPM_BOARDS + 1) {			// Its a Cpm pattern
	    return_status |= DummyCpmBoardAllocator -> DeleteContigPattern (contig_patid);
	}
	else if ((board_id >= 0) && (board_id <= MAX_DPM_BOARDS)) {	// Its a Dpm pattern
	    // Start from the 1st board (board_id)
	    for (short int board = board_id; board < MAX_DPM_BOARDS; board++) {
		return_status |= (*DpmBoardArray)[board].dref() -> DeleteContigPattern (contig_patid);
	    }
	}
	else if (board_id == MAX_DPM_BOARDS + 2) {			// Its a dummy Dpm pattern
	    return_status |= DummyDpmBoardAllocator -> DeleteContigPattern (contig_patid);
	}
	else {	// Its invalid pat_id
	    // tr_assert (TRUE);
	}

	if ((cxt != NULL) && (return_status == TRUE)) {
	    GlobalAllocator::ContigPidBoardIdArray.Zap (contig_patid);	// Zap to default value, as contig_patid is no longer valid
	    cxt -> RemoveContextContigPid(contig_patid);
	}
    }

    TR_DEBUG2 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::DeleteContigPattern (contig_patid = %d) = %d", contig_patid, return_status);
    return (return_status);
}

/* ***************************************************************************** */

void GlobalAllocator::
DebugDump (FILE *fp, int32 indent)
{
    CheckPointers();
    fprintf (fp, "%sDebugDump of DPM GlobalAllocator :\n", EV_NS(ev_Indent (indent)));
    for (int32 board_id = 0; board_id < MAX_DPM_BOARDS; board_id++) {
	(*DpmBoardArray)[board_id].dref() -> DebugDump (fp, indent + 1);
    }
    fprintf (fp, "%sDebugDump of dummy DPM GlobalAllocator :\n", EV_NS(ev_Indent (indent)));
    DummyDpmBoardAllocator -> DebugDump (fp, indent + 1);
    fprintf (fp, "%sDebugDump of CPM GlobalAllocator :\n", EV_NS(ev_Indent (indent)));
    DummyCpmBoardAllocator -> DebugDump (fp, indent + 1);
    fprintf (fp, "%sStatic class variables :\n", EV_NS(ev_Indent (indent)));
    fprintf (fp, "%sBoardAllocator::CurrentPatternId         : %d\n", EV_NS(ev_Indent (indent + 1)), BoardAllocator::CurrentPatternId);
    fprintf (fp, "%sBoardAllocator::CurrentContigPatternId   : %d\n", EV_NS(ev_Indent (indent + 1)), BoardAllocator::CurrentContigPatternId);
    fprintf (fp, "%sBoardAllocator::CachedLastUsedBlockIndex : %d\n", EV_NS(ev_Indent (indent + 1)), BoardAllocator::CachedLastUsedBlockIndex);
    fprintf (fp, "%sGlobalAllocator::NewPatternId            : %d\n", EV_NS(ev_Indent (indent + 1)), GlobalAllocator::NewPatternId);
    fprintf (fp, "%sGlobalAllocator::NewContigPatternId      : %d\n", EV_NS(ev_Indent (indent + 1)), GlobalAllocator::NewContigPatternId);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
GetNewPatternId ()
{
    NewPatternId++;
    PidBoardIdArray.PreSize (NewPatternId);
    return (NewPatternId);
}

/* ***************************************************************************** */

int32 GlobalAllocator::
GetNewContigPatternId ()
{
    NewContigPatternId++;
    ContigPidBoardIdArray.PreSize (NewContigPatternId);
    return (NewContigPatternId);
}

/* ***************************************************************************** */

boolean GlobalAllocator::
ValidPid (int32 pat_id)
{
    return ((pat_id <= GlobalAllocator::PidBoardIdArray.GetSize ()) &&
	    (GlobalAllocator::PidBoardIdArray[pat_id] != GlobalAllocator::PidBoardIdArray.GetDefault ()));
}
/* ***************************************************************************** */

void GlobalAllocator::
MakeMultiSegmentAllocator ()
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::MakeMultiSegmentAllocator");
    CheckPointers();
    if (GlobalAllocator::MultiSegmentAllocator == FALSE) {
        // Promote to multi-segmented allocator
        BoardAllocator &ReferenceBoardAllocator = *((*DpmBoardArray)[0].dref());
        for (short int board = 1; board < MAX_DPM_BOARDS; board++) {
            // Update all the boards to match Board0
            (*DpmBoardArray)[board].dref() -> AssignmentExceptBoardId (ReferenceBoardAllocator);
            // Also update the GlobalAllocSegmentConfig to include all boards
            GlobalAllocator::GlobalAllocSegmentConfig.Set (board);
        }
        // Update dummy DPM allocator board to match Board0
        DummyDpmBoardAllocator -> AssignmentExceptBoardId (ReferenceBoardAllocator);

	// Update the flag to indicate current allocator status
	GlobalAllocator::MultiSegmentAllocator = TRUE;
    }
    TR_DEBUG0 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::MakeMultiSegmentAllocator");
}

void GlobalAllocator::
InitializeAllBoardSegmentConfig ()
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_11, 0, "Entering GA::InitializeAllBoardSegmentConfig ()");
    for (short int board = 0; board < MAX_DPM_BOARDS; board++) {
        GlobalAllocator::AllBoardSegmentConfig.Set (board);
    }
    TR_DEBUG0 (EV_PT_ALLOC, BIT_11, 0, "Exiting  GA::InitializeAllBoardSegmentConfig ()");
}

ev_SegmentConfig* GlobalAllocator::
GetAllBoardSegmentConfig ()
{
    return &GlobalAllocator::AllBoardSegmentConfig;
}

/* ***************************************************************************** */
