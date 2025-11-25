/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File: ev_patt_manage.cxx

    Created:  Mark Deome,  Date 11-26-90

    Purpose: Pattern management functions.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	01-25-94  vas  Changed function calls GetMaxWCM() and GetMaxTSSM() to GetMaxMem1() and GetMaxMem2()
	06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
	03-15-00  vas  Revised for MUX head split memory (SPR LTXun09930)
	03-16-00  vas  Fix coding error for MUX head split memory (SPR LTXun09930)
	12-20-02  vas  Delete obsolete hardware (SPR LTXun23525)

   ***************************************************************************** */
#include <stdlib.h>
#include <rtts_stubs.h>
#include <reg_exceptions.h>
#include "Vx6_PatternExec.hxx"
#include "string.h"
#include "UTL_CommonPatExec.h"
#include "UTLCommonDigitalSupport.h"

#ifndef TPA_TEST_CONTEXT_H
#endif

int32 PatternManagement::CurrentLoadedThreadReloadId = -1;
int32 PatternManagement::CurrentExecuteThreadReloadId = -1;
int32 PatternManagement::LastEnsurePid = -1;
int32 PatternManagement::LastEnsureThreadId = -1;
VIntArray PatternManagement::DproLogModes(-1, 40, 40);
ev_SegmentConfig PatternManagement::init_dcl_SegmentConfig;
int32 PatternManagement::NumAdditionalBoardsToCheck = 0;
int32 PatternManagement::AdditionalBoardsToCheck[MAX_CPM_BOARDS];
VIntArray PatternManagement::DSPSendSelectLocs (-1, 40, 40);
int32 HalfCpmOverlayMemoryMap[EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE][MAX_CPM_BOARDS];	// used to track evX2 OIDs since the instructions are at half of the data
	
PointerKeeper<GpidObject> my_GpidPtrAry( PointerKeeper<GpidObject>::NO_DELETE, "GpidObject::GpidPtrArray" );
ltxzip PatternManagement::ltx_zip;

extern int32 ev_first_pid;	// Defined and assigned in $ms/rtts/pattern/management/ev_pt_reset.cxx

using namespace UTL;


/* ***************************************************************************** */
ltx_char original_data1[] = {  0,  1,  2,  3,  4,  5,  6,  7,  8,  9,
			      10, 11, 12, 13, 14, 15, 16, 17, 18, 19 };
ltx_char original_data2[] = {  0,
			       1,
			       2, 2,
			       3, 3, 3,
			       4, 4, 4, 4,
			       5, 5, 5, 5, 5,
			       6, 6, 6, 6, 6, 6,
			       7, 7, 7, 7, 7, 7, 7,
			       8, 8, 8, 8, 8, 8, 8, 8,
			       9, 9, 9, 9, 9, 9, 9, 9, 9 };
ltx_byte *compressed_data;
ltx_char global_uncompressed_data [global_uncompressed_size];
/* ***************************************************************************** */


/* ***************************************************************************** */

void 
ev_PT_dump ()
{
}

/* ***************************************************************************** */


/* ***************************************************************************** */

int32 ev_PT_alloc_internal (int32 vsegid, int32 patt_type, int32 patt_size, boolean from_top, int modulo, ev_PT_patt_load_phases loadPhase, int32 exec_mode)
{

    int pid = GlobalAllocator::AllocatePattern (vsegid, (ev_PT_patt_types)(patt_type % EVr_MAX_PTYPE), patt_size, EVr_PT_NO_PMID, exec_mode, from_top, modulo);
    int32 PatternAddress = -1;
    if ((cxt != NULL) && ((patt_type % EVr_MAX_PTYPE) == EVr_CPM)) {
	// update the local table of pid to gpid mapping
	cxt -> GpidArray [pid] = GpidObject::AllocateNewGpid (vsegid, cxt -> TCID (), pid, PatternAddress, patt_size, loadPhase, exec_mode);
    }
    return pid;
}


int32 ev_PT_pattern_size (int32 pid)
{
    if (EVr_VALID_PID (pid)) {

	return (GlobalAllocator::GetPidSize (pid));
    }
    return 0;
}

/* ***************************************************************************** */

void 
ev_PT_config_update ()
{

    GlobalAllocator::SetMaxPatternSize (EVr_CPM, ev_conf.GetMaxCPM ());
    GlobalAllocator::SetMaxPatternSize (EVr_DPM, ev_conf.GetMaxDPM ());
}


/* ***************************************************************************** */

boolean 
ev_pt_reverse_lookup (ev_PT_patt_types p_type, int32 addr, int32 * pid, int32 * offset, int32 vsegment_id)
{
    int32 exec_mode;
    return ev_pt_reverse_lookup_execmode (vsegment_id, p_type, addr, pid, offset, &exec_mode);
}

/* ***************************************************************************** */

boolean 
ev_pt_reverse_lookup_execmode (int32 vsegment_id, ev_PT_patt_types p_type, int32 addr, int32 * pid, int32 * offset, int32 * exec_mode)
{

    tr_assert (pid != NULL);
    tr_assert (offset != NULL);
    tr_assert (exec_mode != NULL);
    int32 dummy_start_addr, dummy_end_addr;
    return (GlobalAllocator::GetPidDetailsFromAddr (vsegment_id, p_type, addr, *pid, dummy_start_addr, dummy_end_addr, *offset, *exec_mode));
}
/* ***************************************************************************** */

#define SDB  0
#define SDB2 0

void xx_DumpOverlay(int last_block = 3)
{
    fprintf(stdout, "--- --%02d-", 0);
    for (int bd = 1; bd < 16; bd++) 
        fprintf(stdout, " --%02d-", bd);
    fprintf(stdout, "\n");
    for (int ii = 0; ii <= last_block; ii++) {
        fprintf(stdout, "%2d: %02d:%02d", ii, CpmOverlayMemoryMap[ii][0], HalfCpmOverlayMemoryMap[ii][0]);
        for (int bd = 1; bd < 16; bd++) 
            fprintf(stdout, " %02d:%02d", CpmOverlayMemoryMap[ii][bd], HalfCpmOverlayMemoryMap[ii][bd]);
        fprintf(stdout, "\n");
    }
}

/* ***************************************************************************** */
/* Definition of class : GpidObject                                              */
/* ***************************************************************************** */

GpidObject::
GpidObject (int32 vsegid, int32 new_tcid, int32 new_pid, int32 new_gpid, int start_addr, int size, ev_PT_patt_load_phases loadPhase, int32 exec_mode) :
    StartAddr (start_addr),
    BlockSize (size),
    ContigBlockSize (size),
    LoadPhase (loadPhase),
    tcid (new_tcid),
    pid (new_pid),
    gpid (new_gpid),
    ExecMode (exec_mode),
    VSegmentId (vsegid),
    UIRefs (),
    OverlayIds (BASE_SHMINFO, DEFAULT_OVERLAY_ID, 32, 32)
{
    UTLDigitalSlice slice(vsegid);
    if (slice.GetDataRatio() == 2)
        ExecMode = EVP_Execute_evX2;
}

/* ***************************************************************************** */

GpidObject::
~GpidObject ()
{
    int num_overlays = GetNumOverlayIds ();
    // Start deallocating individual overlay id (start from the upper end,
    // since RemoveOverlayId(...) squeeze the element from OverlayIds.
    for (int ii = num_overlays - 1; ii >= 0; ii--) {
	int oid = OverlayIds[ii];
	// Remove/Deallocate the overlay id : oid
	RemoveOverlayId (oid);
    }

   my_GpidPtrAry.nullout_pointer_address( this );
}

/* ***************************************************************************** */

int GpidObject::
GetStartAddr () const
{
    return StartAddr;
}

/* ***************************************************************************** */

void GpidObject::
SetStartAddr (int addr)
{
    // set the new start address
    StartAddr = addr;
}

/* ***************************************************************************** */

int GpidObject::
GetSize () const
{
    return BlockSize;
}

/* ***************************************************************************** */

void GpidObject::
SetSize (int size)
{
    // set the new start address
    BlockSize = size;
}

/* ***************************************************************************** */

int GpidObject::
GetContigSize () const
{
    return ContigBlockSize;
}

/* ***************************************************************************** */

int32 GpidObject::
GetTcid () const
{
    return tcid;
}

/* ***************************************************************************** */

int32 GpidObject::
GetPid () const
{
    return pid;
}

/* ***************************************************************************** */

int32 GpidObject::
GetExecMode () const
{
    return ExecMode;
}

/* ***************************************************************************** */

boolean GpidObject::
IsValidLoadPhase (ev_PT_patt_load_phases loadPhase) const
{
    return (((LoadPhase & loadPhase) != 0) ? TRUE : FALSE);
}

/* ***************************************************************************** */

int GpidObject::
GetNumOverlayIds () const
{
    return (OverlayIds.LargestDefined () + 1);
}

#ifdef DEBUG2
static int GetOidForDataBlock(const OverlayDataBlock *ptr)
{
    if (ptr != NULL) {
        GpidObject *parent = ptr -> GetParentGpidPtr();
        if (parent != NULL) {
            int num_index = parent -> GetNumOverlayIds();
            for (int ii = 0; ii < num_index; ii++) {
                int oid = parent -> GetOverlayId(ii);
                if (((OverlayDataBlock *)OverlayDataBlock::OverlayPtrArray()[oid]) == ptr)
                    return oid; 
            }
        }
    }
    return -1;
}
#endif // DEBUG2

/* ***************************************************************************** */

// Pass address of memory whose overlay object needs to be created and
// new the Overlay Object. Stuff it up and assign unique overlay id
int GpidObject::
AddOverlayId (int32 start_addr, boolean lCacheNow, int block_vecs)
{
    int oid = -1;
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of AddOverlayId(start_addr = %d, lCacheNow = %d)", start_addr, lCacheNow);
    int overlay_ok = TRUE;
    static OverlayDataBlock* olay_block_ptr = NULL;
    olay_block_ptr = new OverlayDataBlock (gpid, start_addr, block_vecs, GetVSegmentId (), (EVP_ExecutionMode) GetExecMode ());
    if ((olay_block_ptr == NULL) || ((olay_block_ptr != NULL) && (olay_block_ptr -> GetOverlayPidAddress () < 0))) {
	overlay_ok = FALSE;
	oid = ((olay_block_ptr != NULL) ? olay_block_ptr -> GetOverlayBlockStorage () : OverlayDataBlock::ComputeOverlayBlockStorage (block_vecs, (EVP_ExecutionMode) GetExecMode ())) * 4;
	oid |= 0x80000000;
      }
    tr_assert (olay_block_ptr != NULL);
    if (overlay_ok) {
	oid = OverlayDataBlock::OverlayPtrArray().FindEmpty (1);	// Do not use Oid == 0 (invalid Oid)
	OverlayDataBlock::OverlayPtrArray()[oid] = reinterpret_cast<uintptr_t>(olay_block_ptr); // 32_to_64_porting
	OverlayIds.StickIt (oid);
if (SDB2) fprintf(stdout, "    AddOverlayId(%d, %s, %d), Pid %d, Adding oid %d\n", start_addr, lCacheNow ? "true" : "false", block_vecs, pid, oid);
	if (lCacheNow == TRUE) {
	  // Cache the various data into the OverlayDataBlock
	  olay_block_ptr -> UpdateAllCache ();
#ifdef DEBUG2
if (SDB2) fprintf(stdout, "Saving overlay to DPM for load address %d, oid %d\n", olay_block_ptr -> GetLoadAddress(), GetOidForDataBlock(olay_block_ptr));
#endif // DEBUG2
          UIRefs.SetCachedPidAddress (GetPid(), GetStartAddr());
	}
      }
    else {
	delete olay_block_ptr;
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of AddOverlayId(start_addr = %d, lCacheNow = %d)", start_addr, lCacheNow);
    return (oid);
}

/* ***************************************************************************** */

int GpidObject::
GetOverlayId (int index) const
{
    if ((index >= 0) && (index < GetNumOverlayIds ())) {
	return (OverlayIds[index]);
    }
    return (-1);
}
/* ***************************************************************************** */

void GpidObject::
RemoveOverlayId (int32 oid)
{
if (SDB2) fprintf(stdout, "    RemoveOverlayId(%d), Pid %d\n", oid, pid);
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of RemoveOverlayId(oid = %d)", oid);
    int index = OverlayIds.FindValue (oid);	// Find the instance of the oid
    if (index >= 0) {
	// Deallocate the memory pointed by oid
	OverlayDataBlock *olay_block_ptr = NULL;
	if ((olay_block_ptr = (OverlayDataBlock *)OverlayDataBlock::OverlayPtrArray()[oid]) != NULL) {
	    delete olay_block_ptr;	// Free all the memory allocated by the block
	    OverlayDataBlock::OverlayPtrArray().Zap (oid);	// Reset to default value
	}
	// Squeeze the array, by removing the index'th entry
	OverlayIds.Squeeze (index);
    }
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of RemoveOverlayId(oid = %d)", oid);
}

/* ***************************************************************************** */

int GpidObject::
CheckAndCreateOverlayIds ()
{
    int num_extra_vectors = 0;
    boolean overlayid_created = TRUE;
    int start_loc = EVr_BLOCK_NUM(GetStartAddr ());
    int stop_loc  = EVr_BLOCK_NUM(GetStartAddr () + GetSize () - 1);
    ev_SegmentConfig *segment_config_ptr = ((cxt != NULL) && (GetVSegmentId() != EVr_PT_INVALID_VSEGID)) ? cxt -> GetSegmentConfig(GetVSegmentId ()) : GlobalAllocator::GetAllBoardSegmentConfig();
    ev_BoardsAllocatorIterator BoardIter (segment_config_ptr);
    int num_board_ids = 0;
    const int *board_id_array = BoardIter.GetBoardsData (num_board_ids);
    // make sure we are not stomping on other memory
    if (stop_loc >= (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE))
	stop_loc = (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE) - 1;

    std::map<int, int> overlay_ids;
    std::map<int, OverlayDataBlock *> overlay_objs;
    int num_current_overlay_ids = GetNumOverlayIds ();
    OverlayDataBlock *olay_block_ptr = NULL;
	// Find existing OverloadDataBlocks
    for (int jj = 0; jj < num_current_overlay_ids; jj++) {
	int oid = GetOverlayId(jj);
	if (oid >= 0) {
	    olay_block_ptr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[oid];
	    tr_assert (olay_block_ptr != NULL);
            int map_index = olay_block_ptr -> GetOverlayMemMapIndex();
            if ((map_index >= start_loc) && (map_index <= stop_loc)) {
                overlay_ids[map_index] = oid;
                overlay_objs[map_index] = olay_block_ptr;
            }
            else 		// clean up issue
                RemoveOverlayId(oid);
        }
    }
	// Create any needed OverloadDataBlocks
    for (int loc = start_loc; loc <= stop_loc; loc++) {
        if (overlay_ids.find(loc) == overlay_ids.end()) {
            int oid = AddOverlayId(loc * OVERLAY_BLOCK_SIZE, FALSE);
            if (oid >= 0) {
                overlay_ids[loc] = oid;
	        olay_block_ptr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[oid];
                tr_assert(olay_block_ptr != NULL);
                overlay_objs[loc] = olay_block_ptr;
            }
            else
                num_extra_vectors += (oid & 0x7FFFFFFF);	// returns vector shortage to caller so they can error
        }
    }
    
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of CheckAndCreateOverlayIds() with start_loc = %d, stop_loc = %d", start_loc, stop_loc);
    for (int ii = start_loc; ii <= stop_loc; ii++) {
	int32 board_id = board_id_array[0];
        int loaded_oid = CpmOverlayMemoryMap[ii][board_id];

        int oid = overlay_ids[ii];
        GpidObject *gpidobj = overlay_objs[ii] -> GetParentGpidPtr();
        int half_loc = ((gpidobj != NULL) && (gpidobj -> GetExecMode() == EVP_Execute_evX2)) ? ii / 2 : ii;
	if ((loaded_oid != oid) || (HalfCpmOverlayMemoryMap[half_loc][board_id] != oid)) {
		// use the existing overlay id and mark for recaching after the load
            overlay_objs[ii] -> RestoreAllMemory();
if (SDB2) fprintf(stdout, "CheckAndCreateOverlayIds() restoring OID %d\n", oid);
	}
	// Update the MemoryMap table
	if (num_extra_vectors == 0) {
	    for (int board_id_index = 0; board_id_index < num_board_ids; board_id_index++) {
		board_id = board_id_array[board_id_index];
		CpmOverlayMemoryMap[ii][board_id] = oid;
		HalfCpmOverlayMemoryMap[half_loc][board_id] = oid;
	    }
	    // Need to update all the boards which are enabled by current SEGEN setting and not part of board_id_array
            GpidUsageInfo guinfo(oid, 0);
	    PatternManagement::UpdateCpmOverlayMemoryMap (ii, guinfo, segment_config_ptr);
if (SDB2) xx_DumpOverlay();
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of CheckAndCreateOverlayIds() with start_loc = %d, stop_loc = %d", start_loc, stop_loc);
    return num_extra_vectors;
}

/* ***************************************************************************** */

void GpidObject::
EnsureInMemory () const
{
    Region_Timer rt("EnsureInMemory", __FILE__, __LINE__, 0);
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of EnsureInMemory()");
    bool any_overlays_restored = false;
    ev_SegmentConfig *segment_config_ptr = ((cxt != NULL) && (GetVSegmentId() != EVr_PT_INVALID_VSEGID)) ? cxt -> GetSegmentConfig(GetVSegmentId ()) : GlobalAllocator::GetAllBoardSegmentConfig();
    ev_BoardsAllocatorIterator BoardIter(segment_config_ptr);
    int num_board_ids = 0;
    const int *board_id_array = BoardIter.GetBoardsData (num_board_ids);

    // Dref the OverlayPtrArray, so as we do not have to call the [] operator again and again
    OverlayDataBlock **optr_array = (OverlayDataBlock **)(OverlayDataBlock::OverlayPtrArray().GetArray ());
    int *overlayids_array = OverlayIds.GetArray ();

    int num_overlays = GetNumOverlayIds ();
if (SDB) fprintf(stdout, "            EnsureInMemory(), Pid %d, num_overlays %d\n", pid, num_overlays);
    for (int ii = 0; ii < num_overlays; ii++) {
	int oid = overlayids_array[ii];
	// Visit the OverlayId table and check that it's available in CpmOverlayMemoryMap
	OverlayDataBlock *optr = optr_array[oid];
        bool need_reload = false;
	if (optr != NULL) {
	    // Make sure the CpmOverlayMemMap contain current oid
	    int32 map_index = optr -> GetOverlayMemMapIndex ();
	    int32 *CpmOverlayMemoryMapArray = CpmOverlayMemoryMap[map_index];
            int half_loc = (GetExecMode() == EVP_Execute_evX2) ? map_index / 2 : map_index;
	    int32 *HalfCpmOverlayMemoryMapArray = HalfCpmOverlayMemoryMap[half_loc];
	    for (int board_id_index = 0; board_id_index < num_board_ids; board_id_index++) {
		int board_id = board_id_array[board_id_index];
                if ((CpmOverlayMemoryMapArray[board_id] != oid) || (HalfCpmOverlayMemoryMapArray[board_id] != oid)) {
                    need_reload = true;
                    break;
                }
	    }
	    if (need_reload) {
if (SDB2) xx_DumpOverlay();
		// Simply restore the data from the backup overlay record to memory
		optr -> RestoreAllMemory ();
                any_overlays_restored = true;
if (SDB2) fprintf(stdout, "                Reloading oid %d\n", oid);
		for (int board_id_index = 0; board_id_index < num_board_ids; board_id_index++) {
		    int board_id = board_id_array[board_id_index];
		    CpmOverlayMemoryMapArray[board_id] = oid;
		    HalfCpmOverlayMemoryMapArray[board_id] = oid;
		}
		// Need to update all the boards which are enabled by current SEGEN setting and not part of board_id_array
                GpidUsageInfo guinfo(oid, 0);
		PatternManagement::UpdateCpmOverlayMemoryMap(map_index, guinfo, segment_config_ptr);
if (SDB2) xx_DumpOverlay();
	    }
	}
	else {
	    EV_ASSERT2 (FALSE, "OverlayId : %d\tPid : %d\tOverlayDataBlock = NULL !!!", oid, pid);
	}
    }
    if (any_overlays_restored == true) {
	// Update all the micro-instruction references
	UIRefs.UpdateUIRefs (GetVSegmentId (), GetPid ());
    } // if (any_overlays_restored == true)
    // Restore back the current segment enable setting
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of EnsureInMemory()");
}

/* ***************************************************************************** */

void GpidObject::
RemoveFromMemory ()
{
    int num_current_overlay_ids = GetNumOverlayIds ();
	// Find existing OverloadDataBlocks
    std::set<int> oids;
    for (int jj = 0; jj < num_current_overlay_ids; jj++) {
	int oid = GetOverlayId(jj);
	if (oid >= 0) {
            oids.insert(oid);
            RemoveOverlayId(oid);
        }
    }
    for (int ii = 0; ii < (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE); ii++) {
        for (int bd = 0; bd < MAX_CPM_BOARDS; bd++) {
            if (oids.find(CpmOverlayMemoryMap[ii][bd]) != oids.end())
                CpmOverlayMemoryMap[ii][bd] = 0;
            if (oids.find(HalfCpmOverlayMemoryMap[ii][bd]) != oids.end())
                HalfCpmOverlayMemoryMap[ii][bd] = 0;
        }
    }
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of RemoveFromMemory()");
}

/* ***************************************************************************** */

void GpidObject::
DebugDump (int indent, int level) const
{
    fprintf (stderr, "\n%sGpidObject (this = %p)", ev_Indent (indent), this);
    fprintf (stderr, "\n%sStartAddr = %d\tSize = %d\tContigSize = %d\tLoadPhase = 0x%x\tTcid = %d\tPid = %d\tExecMode = %d",
	     ev_Indent (indent), GetStartAddr (), GetSize (), GetContigSize (), (int32) LoadPhase, GetTcid (), GetPid (), GetExecMode ());

    fprintf (stderr, "\n%sVSegmentId = %d", ev_Indent (indent), GetVSegmentId ());
    int num_overlay_ids = GetNumOverlayIds ();
    fprintf (stderr, "\n%sNum Overlay IDs : %d", ev_Indent (indent), num_overlay_ids);
    for (int ii = 0; ii < num_overlay_ids; ii++) {
	int oid = OverlayIds[ii];
	fprintf(stderr, "\n%sOverlayId [%d] = %d", ev_Indent (indent + 1), ii, oid);
	if (level > 0) {
	    OverlayDataBlock *olay_block_ptr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[oid];
	    if (olay_block_ptr != NULL) {
		olay_block_ptr -> DebugDump (indent + 2);
	    }
	}
    }

    UIRefs.DebugDump (indent);
    fprintf(stderr, "\n");
}

/* ***************************************************************************** */
int GpidObject::
AllocateNewGpid (int32 vsegid, int32 Tcid, int Pid, int start_addr, int size, ev_PT_patt_load_phases loadPhase, int32 exec_mode)
{
    TR_DEBUG7 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of AllocateNewGpid(vsegid = %d, Tcid = %d, Pid = %d, start_addr = %d, size = %d, loadPhase = %d, exec_mode = %d)", vsegid, Tcid, Pid, start_addr, size, loadPhase, exec_mode);
    int num_gpids = GpidPtrArray().LargestDefined() + 1;
    // Start allocating gpid from 1 onwards, since 0 is invalid Gpid.
    int ii =1;
    for (ii = 1 ; ii < num_gpids; ii++) {
	if (GpidPtrArray()[ii] == 0)
	    break;
    }
    // Allocate new GpidObject and store it's referance in GpidPtrArray
if (SDB) fprintf(stdout, "AllocateNewGpid(%d, tcid %d, Pid %d, start_addr %d, exec_mode %d)\n", vsegid, Tcid, Pid, start_addr, exec_mode);
    my_GpidPtrAry.insert_pointer_address( ii, new GpidObject (vsegid, cxt -> TCID (), Pid, ii, start_addr, size, loadPhase, exec_mode));
    GpidPtrArray()[ii] = reinterpret_cast<uintptr_t>(my_GpidPtrAry[ii]); // 32_to_64_porting
    TR_DEBUG8 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of AllocateNewGpid(vsegid = %d, Tcid = %d, Pid = %d, start_addr = %d, size = %d, loadPhase = %d, exec_mode = %d) with Gpid = %d", vsegid, Tcid, Pid, start_addr, size, loadPhase, exec_mode, ii);
    return (ii);
}

/* ***************************************************************************** */

//
// Static method to recache overlay IDs between given start and end address
// If there is no overlay, do nothing, else add the ID to PostProcessOverlayIds array.
// 
void GpidObject::
CacheOidForPostProcess (int32 start_addr, int size, int32 pid, int32 vsegid)
{
if (SDB2) fprintf(stdout, "CacheOidForPostProcess(%d, %d, %d, %d)\n", start_addr, size, pid, vsegid);
    TR_DEBUG4 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of CacheOidForPostProcess(start_addr = %d, size = %d, pid = %d, vsegid = %d)", start_addr, size, pid, vsegid);
    int start_loc = EVr_BLOCK_NUM(start_addr);
    int stop_loc  = EVr_BLOCK_NUM(start_addr + size - 1);
    ev_SegmentConfig *segment_config_ptr = ((cxt != NULL) && (vsegid != EVr_PT_INVALID_VSEGID)) ? cxt -> GetSegmentConfig(vsegid) : GlobalAllocator::GetAllBoardSegmentConfig();
    ev_BoardsAllocatorIterator BoardIter (segment_config_ptr);
    int num_board_ids = 0;
    const int *board_id_array = BoardIter.GetBoardsData (num_board_ids);
    // make sure we are not stomping on other memory
    if (stop_loc >= (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE))
	stop_loc = (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE) - 1;

    int num_post_process_oids = OverlayDataBlock::PostProcessOverlayIds.LargestDefined() + 1;
    for (int ii = start_loc; ii <= stop_loc; ii++) {

	if ((cxt != NULL) && (pid != -1)) {
	    if (EVr_VALID_PID (pid) && (cxt -> GpidArray [pid] != 0)) {
		/* it's CPM pattern */
		GpidObject *gpidPtr = (GpidObject *)GpidPtrArray()[cxt -> GpidArray [pid]];
		tr_assert (gpidPtr != NULL);
		// If vsegid provided, ensure we are checking GpidObject of that vsegid
		if ((vsegid == gpidPtr -> GetVSegmentId ()) || (vsegid == EVr_PT_INVALID_VSEGID)) {
		    int num_overlay_blocks = gpidPtr -> GetNumOverlayIds ();
		    for (int jj = 0; jj < num_overlay_blocks; jj++) {
			int Oid = gpidPtr -> GetOverlayId (jj);
			if (Oid >= 0) {
			    OverlayDataBlock *olay_block_ptr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[Oid];
			    tr_assert (olay_block_ptr != NULL);
			    if (olay_block_ptr -> GetOverlayMemMapIndex () == ii) {
				// Add to the post process list only if not already present
				if (OverlayDataBlock::PostProcessOverlayIds.FindValue (Oid) == -1) {
				    TR_DEBUG2 (EV_PT_ALLOC, BIT_25, FALSE, "  num_post_process_oids = %d, Oid = %d", num_post_process_oids, Oid);
				    OverlayDataBlock::PostProcessOverlayIds[num_post_process_oids++] = Oid;
if (SDB2) fprintf(stdout, "     Adding oid %d for post process rebuild\n", Oid);
				}
				else {
				    // TR_DEBUG1 (EV_PT_ALLOC, BIT_25, FALSE, "  Oid = %d already marked for PostProcess", Oid);
				}
			    }
			}
		    }
		}
	    }
	}
	else {
	    // This will work for VX4 only if at the given address there is no overlay of patterns
	    int32 board_id = board_id_array[0];
            int oid = CpmOverlayMemoryMap[ii][board_id];
	    // All cpm data is cached for VX4
            if (oid > 0) {
		// Add to the post process list only if not already present
		if (OverlayDataBlock::PostProcessOverlayIds.FindValue(oid) == -1) {
		    TR_DEBUG2 (EV_PT_ALLOC, BIT_25, FALSE, "  num_post_process_oids = %d, oid = %d", num_post_process_oids, oid);
		    OverlayDataBlock::PostProcessOverlayIds[num_post_process_oids++] = oid;
		}
		else {
		    // TR_DEBUG1 (EV_PT_ALLOC, BIT_25, FALSE, "  oid = %d already marked for PostProcess", oid);
		}
	    }
	}
    }
    TR_DEBUG4 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of CacheOidForPostProcess(start_addr = %d, size = %d, pid = %d, vsegid = %d)", start_addr, size, pid, vsegid);
}

/* ***************************************************************************** */




void GpidObject::
UpdateStartAddr (int32 addr)
{
    int32 diff = 0;
    if ((StartAddr != -1) && (StartAddr != addr)) {
	diff = addr - StartAddr;	// Difference of New Address to that of Old address
    }
if ((SDB2) && (diff != 0)) fprintf(stdout, "    GpidObject::UpdateStartAddr(%d), Pid %d, size %d (%d), diff = %d\n", addr, pid, BlockSize, ContigBlockSize, diff);
    SetStartAddr (addr);
    if (diff != 0) {	// Could be either +ve or -ve
	// Update all the Overlay objects to reflect the new address
	int num_current_overlay_ids = GetNumOverlayIds ();
	for (int jj = 0; jj < num_current_overlay_ids; jj++) {
	    int used_oid = GetOverlayId (jj);
	    if (used_oid >= 0) {
if (SDB) fprintf(stdout, "        index %d, oid %d being updated\n", jj, used_oid);
		OverlayDataBlock *olay_block_ptr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[used_oid];
		tr_assert (olay_block_ptr != NULL);
		olay_block_ptr -> UpdateLoadAddress (diff);
	    }
	}
	// Restore the pattern in memory at the new address
	EnsureInMemory ();
	PatternManagement::SetLastEnsurePid (GetPid());
    }
}

/* ***************************************************************************** */

void GpidObject::
ZapUIReferences ()
{
    UIRefs.Zap ();
}

/* ***************************************************************************** */

int GpidObject::
AddUIReference (int32 f_offset, int32 t_pid, int32 t_offset)
{
    return UIRefs.AddReferences (f_offset, t_pid, t_offset);
}

/* ***************************************************************************** */

void GpidObject::
RemoveUIRefs (int32 other_pid)
{
    UIRefs.RemoveUIRefs (other_pid);
}

/* ***************************************************************************** */

int32 GpidObject::
GetVSegmentId () const
{
    return VSegmentId;
}

/* ***************************************************************************** */

/* ***************************************************************************** */
/* Definition of class : UIReferences                                            */
/* ***************************************************************************** */

UIReferences::
UIReferences () :
    PatternOffsets (BASE_SHMINFO,0, 10),
    TargetPids (BASE_SHMINFO,0, 10),
    TargetOffsets (BASE_SHMINFO,0, 10),
    NumUIRefs (0),
    UniqueTargetPidsArray (BASE_SHMINFO, 0, 10),
    UniqueTargetPidsAddressArray (BASE_SHMINFO, 0, 10),
    NumUniqueTargetPids (0)
{
}

/* ***************************************************************************** */

UIReferences::
~UIReferences ()
{
    NumUIRefs = 0;
    NumUniqueTargetPids = 0;
}

/* ***************************************************************************** */

void UIReferences::
Zap ()
{
    // PatternOffsets.Zap ();
    // TargetPids.Zap ();
    // TargetOffsets.Zap ();
    NumUIRefs = 0;
    // Note: No need to clear UniqueTargetPidsArray and UniqueTargetPidsAddressArray
    // UniqueTargetPidsArray.Zap ();
    // UniqueTargetPidsAddressArray.Zap ();
    NumUniqueTargetPids = 0;
}

/* ***************************************************************************** */

int UIReferences::
AddReferences (int32 f_offset, int32 t_pid, int32 t_offset)
{
    PatternOffsets[NumUIRefs] = f_offset;
    TargetPids    [NumUIRefs] = t_pid;
    TargetOffsets [NumUIRefs] = t_offset;

    // Check if the t_pid is present in Unique Pid Array, if not found, add it to the array
    if (UniqueTargetPidsArray.FindValue (t_pid) == -1) {
	UniqueTargetPidsArray[NumUniqueTargetPids] = t_pid;
	UniqueTargetPidsAddressArray[NumUniqueTargetPids] = PatternManagement::GetPidAddr (t_pid);
	NumUniqueTargetPids++;
    } // if (UniqueTargetPidsArray.FindValue (t_pid) == -1)

    return (++NumUIRefs);
}

/* ***************************************************************************** */

void UIReferences::
UpdateUIRefs (int32 vsegid, int32 pid) const
{
    if ((NumUIRefs > 0) && (HasAnyPidAddressChanged () == true)) {
	tr_int_array f_offsets = (tr_int_array)PatternOffsets.GetArray ();
	tr_int_array t_pids    = (tr_int_array)TargetPids.GetArray ();
	tr_int_array t_offsets = (tr_int_array)TargetOffsets.GetArray ();
	// call with p_size = t_size = -1, to indicate calling from Overlay restore
	//
if (SDB2)
  for (int ii = 0; ii < NumUIRefs; ii++)
    fprintf(stdout, "        %3d: pid %3d, f_off %4d, t_pid %4d, t_off %4d\n", ii, pid, f_offsets[ii], t_pids[ii], t_offsets[ii]);
	ev_PT_ucode_resolve (vsegid, pid, f_offsets, NumUIRefs, t_pids, -1, t_offsets, -1);
    } // if ((NumUIRefs > 0) && ...)
} // UIReferences::UpdateUIRefs ()

/* ***************************************************************************** */

void UIReferences::
RemoveUIRefs (int32 other_pid)
{
    for (int ii=0; ii<NumUIRefs; ii++) {
	if (TargetPids[ii] == other_pid) {
	    Zap();
            break;  // break because Zap() removes all UIRefs
	}
    }
}

/* ***************************************************************************** */

bool UIReferences::
HasAnyPidAddressChanged () const
{
    bool any_pid_address_changed = false;
    if (NumUniqueTargetPids > 0) {
	tr_int_array t_unique_pids         = (tr_int_array)UniqueTargetPidsArray.GetArray ();
	tr_int_array t_unique_pids_address = (tr_int_array)UniqueTargetPidsAddressArray.GetArray ();
	for (int ii = 0; ii < NumUniqueTargetPids; ii++) {
	    if (t_unique_pids_address[ii] != PatternManagement::GetPidAddr (t_unique_pids[ii])) {
		// Note : Do not update the UniqueTargetPidsAddressArray with new address, since
		//        as part of CPM overlay restore, it would restore back the UIRefs,
		//        and our cache would be incorrect.
		//        Hence only check whether its different from the original address when pattern
		//        was loaded, and if so take the hit of reloading the UIRefs.
		any_pid_address_changed = true;
		break;
	    } // if (t_unique_pids_address[ii] != PatternManagement::GetPidAddr (t_unique_pids[ii]))
	} // for (int ii = 0; ...)
    } // if (NumUniqueTargetPids > 0)
    return (any_pid_address_changed);
} // UIReferences::HasAnyPidAddressChanged ()

/* ***************************************************************************** */

void UIReferences::
SetCachedPidAddress (int32 pid, int32 address)
{
    if (NumUniqueTargetPids > 0) {
	tr_int_array t_unique_pids         = (tr_int_array)UniqueTargetPidsArray.GetArray ();
	tr_int_array t_unique_pids_address = (tr_int_array)UniqueTargetPidsAddressArray.GetArray ();
	for (int ii = 0; ii < NumUniqueTargetPids; ii++) {
	    if (t_unique_pids[ii] == pid) {
		t_unique_pids_address[ii] = address;
		break;
	    } // if (t_unique_pids[ii] == pid)
	} // for (int ii = 0; ...)
    } // if (NumUniqueTargetPids > 0)
    return;
} // UIReferences::SetCachedPidAddress ()

/* ***************************************************************************** */

void UIReferences::
DebugDump (int indent) const
{
    fprintf (stderr, "\n%sUIReferences (this = %p)", ev_Indent (indent), this);
    fprintf (stderr, "\n%sNumUIRefs = %d", ev_Indent (indent), NumUIRefs);
    if (NumUIRefs > 0) {
	tr_int_array f_offsets = (tr_int_array)PatternOffsets.GetArray ();
	tr_int_array t_pids    = (tr_int_array)TargetPids.GetArray ();
	tr_int_array t_offsets = (tr_int_array)TargetOffsets.GetArray ();
	for (int ii = 0; ii < NumUIRefs; ii++) {
	    fprintf (stderr, "\n%s[%4d] f_offsets = %10d, t_pid = %4d, t_offset = %4d", ev_Indent (indent + 1), ii, f_offsets[ii], t_pids[ii], t_offsets[ii]);
	} // for (int ii = 0; ...)
    } // if (NumUIRefs > 0)
    if (NumUniqueTargetPids > 0) {
	fprintf (stderr, "\n%sNumUniqueTargetPids = %d", ev_Indent (indent), NumUniqueTargetPids);
	tr_int_array t_unique_pids         = (tr_int_array)UniqueTargetPidsArray.GetArray ();
	tr_int_array t_unique_pids_address = (tr_int_array)UniqueTargetPidsAddressArray.GetArray ();
	for (int ii = 0; ii < NumUniqueTargetPids; ii++) {
	    fprintf (stderr, "\n%s[%4d] t_unique_pids = %4d, t_unique_pids_address = %4d", ev_Indent (indent + 1), ii, t_unique_pids[ii], t_unique_pids_address[ii]);
	} // for (int ii = 0; ...)
    } // if (NumUniqueTargetPids > 0)
} // UIReferences::DebugDump ()

/* ***************************************************************************** */


/* ***************************************************************************** */

/* ***************************************************************************** */
/* Definition of class : OverlayDataBlock                                        */
/* ***************************************************************************** */

OverlayDataBlock::
OverlayDataBlock(int gpid, int start_addr, int block_vecs, int32 vsegid, EVP_ExecutionMode GpidExecMode) :
    ParentGpid (gpid),
    LoadAddress (start_addr),
    CpmMemMapIndex (EVr_BLOCK_NUM(start_addr)),
    BlockVecs(block_vecs),
    BlockStorage (0),
    OverlayPid(-1),
    OverlayPidAddress (-1)
{
    // CPM overlay data stored in DPM memory
    // allocate memory block for overlay
    int32 allocate_from_top_or_bottom = EVP_END_EXECUTE_MODE + GpidExecMode;  // allocate block from top of memory
    if (tr_sp->hwp_to_hw == 0) {
    // force loading from the bottom when using flow support on the simulator
    // in order to have possibility of examining DPM memory without overlap as well
    // as check CPM memory restored from overlay
    	if (TR_DEBUG_PROD (FLOW_SUPPORT, BIT_30, FALSE)) {
	    TR_DEBUG0 (FLOW_SUPPORT, BIT_30, FALSE, "Force load from bottom of DPM");
	    allocate_from_top_or_bottom = EVP_ExecuteNormal;
	}
    }

    BlockStorage = OverlayDataBlock::ComputeOverlayBlockStorage (BlockVecs, GpidExecMode);
    OverlayPid = ev_PT_alloc (vsegid, EVr_SEQ_TABLE, BlockStorage*4, EVr_PT_NO_PMID, 0, allocate_from_top_or_bottom);
    if ((OverlayPid < 1) && (start_addr == 0)) {		// Reserved block
        OverlayPid = 0;
        OverlayPidAddress = 0;
    }
    else
        OverlayPidAddress = PatternManagement::GetPidAddr (OverlayPid);

}

/* ***************************************************************************** */

OverlayDataBlock::
~OverlayDataBlock()
{
    CpmMemMapIndex = LoadAddress = -1;
    ParentGpid = BlockVecs = 0;
    BlockStorage = 0;
    // deallocate memory block for overlay
    ev_PT_dealloc(OverlayPid);
    OverlayPid = -1;
    OverlayPidAddress = -1;
}

/* ***************************************************************************** */
// this block is modified for VX6 and subsequent testers and can be found in the 
// <tester>_ev_pt_manage.cxx files.


/* ***************************************************************************** */

void OverlayDataBlock::
UpdateLoadAddress(int32 diff)
{
if (SDB) fprintf(stdout, "UpdateLoadAddress(diff %d), LoadAddress %d, CpmMemMapIndex %d\n", diff, LoadAddress, CpmMemMapIndex);
    LoadAddress += diff;	// Diff could be either +ve or -ve
    GpidObject *gpid_obj = GetParentGpidPtr();
    tr_assert(gpid_obj != NULL);
    int vsegid = gpid_obj -> GetVSegmentId();
    std::set<int> oids;
    int noids = gpid_obj -> GetNumOverlayIds();
    for (int ii = 0; ii < noids; ii++)
        oids.insert(gpid_obj -> GetOverlayId(0));

    ev_SegmentConfig *segment_config_ptr = ((cxt != NULL) && (vsegid != EVr_PT_INVALID_VSEGID)) ? cxt -> GetSegmentConfig(vsegid) : GlobalAllocator::GetAllBoardSegmentConfig();
    ev_BoardsAllocatorIterator BoardIter(segment_config_ptr);
    int num_board_ids = 0;
    const int *board_id_array = BoardIter.GetBoardsData(num_board_ids);
    int32 board_id = board_id_array[0];
    int orig_map_index = CpmMemMapIndex;
    int orig_half_loc = (gpid_obj -> GetExecMode() == EVP_Execute_evX2) ? CpmMemMapIndex / 2 : CpmMemMapIndex;
    CpmMemMapIndex = EVr_BLOCK_NUM(LoadAddress);
    int half_loc = (gpid_obj -> GetExecMode() == EVP_Execute_evX2) ? CpmMemMapIndex / 2 : CpmMemMapIndex;

    // Also move the usage information from original CpmMemMapIndex to new CpmMemMapIndex as needed
    for (int board_id_index = 0; board_id_index < num_board_ids; board_id_index++) {
	board_id = board_id_array[board_id_index];
        if (oids.find(CpmOverlayMemoryMap[orig_map_index][board_id]) != oids.end()) 
            CpmOverlayMemoryMap[orig_map_index][board_id] = 0;
        if (oids.find(HalfCpmOverlayMemoryMap[orig_half_loc][board_id]) != oids.end()) 
            HalfCpmOverlayMemoryMap[orig_half_loc][board_id] = 0;
        CpmOverlayMemoryMap[CpmMemMapIndex][board_id] = 0;	// make sure it reloads
        HalfCpmOverlayMemoryMap[half_loc][board_id] = 0;	// make sure it reloads
    }
}



/* ***************************************************************************** */

int OverlayDataBlock::
GetOverlayMemMapIndex () const
{
    return CpmMemMapIndex;
}

/* ***************************************************************************** */

int OverlayDataBlock::
GetParentGpid () const
{
    return ParentGpid;
}

/* ***************************************************************************** */

GpidObject *OverlayDataBlock::
GetParentGpidPtr () const
{
    return ((GpidObject *) GpidObject::GpidPtrArray()[GetParentGpid ()]);
}

/* ***************************************************************************** */

void OverlayDataBlock::
PostProcessReloading ()
{
    int num_ids = OverlayDataBlock::PostProcessOverlayIds.LargestDefined() + 1;
if (SDB2) fprintf(stdout, "PostProcessReloading() - num_ids = %d\n", num_ids);
    TR_DEBUG1 (EV_PT_ALLOC, BIT_26, FALSE, "Enter of PostProcessReloading() with num_ids = %d", num_ids);
    for (int ii = 0; ii < num_ids; ii++) {
	int rid = OverlayDataBlock::PostProcessOverlayIds[ii];
	TR_DEBUG1 (EV_PT_ALLOC, BIT_27, FALSE, "  Processing rid = %d", rid);
	OverlayDataBlock *olay_block_ptr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[rid];
	tr_assert (olay_block_ptr != NULL);
	olay_block_ptr -> UpdateAllCache ();
#ifdef DEBUG2
if (SDB2) fprintf(stdout, "Saving overlay to DPM for load address %d, oid %d\n", olay_block_ptr -> GetLoadAddress(), GetOidForDataBlock(olay_block_ptr));
#endif // DEBUG2
	// Zap/Remove the ii'th entry from OverlayDataBlock::PostProcessOverlayIds array
	OverlayDataBlock::PostProcessOverlayIds.Zap(ii);
    }
    TR_DEBUG1 (EV_PT_ALLOC, BIT_26, FALSE, "Exit  of PostProcessReloading() with num_ids = %d", num_ids);
}

/* ***************************************************************************** */

void OverlayDataBlock::
DebugDump (int indent) const
{
    fprintf (stderr, "\n%sOverlayDataBlock (this = %p)", ev_Indent (indent), this);
    fprintf (stderr, "\n%sLoadAddress : 0x%x\tCpmMemMapIndex = %d",
	     ev_Indent (indent), LoadAddress, CpmMemMapIndex);

    fprintf (stderr, "\n%sOverlayPid = %d,\tOverlayPidAddress = %12d (0x%08x)",
	     ev_Indent (indent), OverlayPid, OverlayPidAddress, OverlayPidAddress);
}

/* ***************************************************************************** */

//
// Static method to return the address of the given pid.
// If pid is not valid, it would return -1 as error code.
// 
int32 PatternManagement::
GetPidAddr (int32 pid)
{

    return (GlobalAllocator::GetPidAddr (pid));
}

/* ***************************************************************************** */
//
// Static method to return the size of the given pid (Number of Vectors)
// If pid is not valid, it would return -1 as error code.
// 
int32 PatternManagement::
GetPidSize (int32 pid)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of GetPidSize(pid = %d)", pid);
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of GetPidSize(pid = %d)", pid);
    return ev_PT_pattern_size (pid);
}

/* ***************************************************************************** */

//
// Static method to return the PatternType of the given pid.
// If pid is not valid, it would return EVr_MAX_PTYPE as error code.
// 
ev_PT_patt_types PatternManagement::
GetPidType (int32 pid)
{

    return (GlobalAllocator::GetPidType (pid));
}

/* ***************************************************************************** */

//
// Static method to return the Pmid (ContigPatternId) of the given pid.
// If pid is not valid, it would return EVr_PT_NO_PMID as error code.
// 
int32 PatternManagement::
GetPidPmid (int32 pid)
{

    return (GlobalAllocator::GetPidPmid (pid));
}

/* ***************************************************************************** */

//
// Static method to flag start of loading of given threadId's all patterns
// The return value is the number of extra vectors which could not have overlayids
// created in memory. This will occurr if the memory used for DPM patterns colides
// with the memory used for CPM overlays.  If all overlayids were created the
// return value will be 0.
// 
int32 PatternManagement::
StartOfPatternLoad (int32 threadReloadId, ev_PT_patt_load_phases loadPhase)
{
    int num_extra_vectors = 0;
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of StartOfPatternLoad(threadReloadId = %d, loadPhase = %d)", threadReloadId, loadPhase);
    ev_CheckToStopPattern (true);  // Stop the pattern system if not KAP
    if (threadReloadId != -1) {
if (SDB) fprintf(stdout, "    StartOfPatternLoad(%d, %d)\n", threadReloadId, loadPhase);
	tr_assert (cxt != NULL);
	if (loadPhase == EVr_LOAD_KA_TRANSITION)
	    PatternManagement::EnsureThreadInMemory(threadReloadId);
	// Clear the array, before starting processing for current thread : threadReloadId
	OverlayDataBlock::PostProcessOverlayIds.Zap ();
	VIntArray &Pids = cxt -> ThreadIdPatIdArray [threadReloadId];
	int numPids = Pids.LargestDefined () + 1;

	VIntArray &PidAddrs = cxt -> ThreadIdPatIdAddressArray [threadReloadId];
	int numPidAddrs = PidAddrs.LargestDefined () + 1;
	tr_assert (numPids == numPidAddrs);
	PatternManagement::CurrentLoadedThreadReloadId = threadReloadId;
	for (int ii = 0; ii < numPids; ii++) {
	    if ((EVr_VALID_PID (Pids[ii])) && (cxt -> GpidArray [Pids[ii]] != 0)) {
		/* it's CPM pattern */
		GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [Pids[ii]]];
		tr_assert (gpidPtr != NULL);

		// Update the start address of the Pattern for the current ThreadReloadId
		gpidPtr -> UpdateStartAddr (PidAddrs[ii]);
		// Only if current GpidObject is of the current LoadPhase,
		// we process further, otherwise skip current GpidObject
		if (gpidPtr -> IsValidLoadPhase (loadPhase) == TRUE) {
		    num_extra_vectors += gpidPtr -> CheckAndCreateOverlayIds ();
		}
	    }
	}
    }
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of StartOfPatternLoad(threadReloadId = %d, loadPhase = %d)", threadReloadId, loadPhase);
    return num_extra_vectors;
}

/* ***************************************************************************** */

//
// Static method to flag end of loading of given threadId's all patterns
// If threadId is not valid or it's patternId is not valid, it would return -1 as error code.
// 
int32 PatternManagement::
EndOfPatternLoad (int32 /* threadReloadId */, ev_PT_patt_load_phases /* loadPhase */)
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of EndOfPatternLoad()");
    int return_code = 0;
    tr_assert (cxt != NULL);
    OverlayDataBlock::PostProcessReloading ();
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of EndOfPatternLoad()");
    return return_code;
}


/* ***************************************************************************** */

//
// Static method to put back original cpm instructions on the last vector executed.
// 

#define EV_STOP_INST	0x40
#define EV_STOP_DATA	0x8000

int32 PatternManagement::
RestoreOrigCpmInstr ()
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of RestoreOrigCpmInstr()");
    int return_code = 0;
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of RestoreOrigCpmInstr()");
    return return_code;
}



/* ***************************************************************************** */

//
// Static method to capture original cpm instructions on the last vector executed.
// Also wtie STOP instruction at this location.
// 
int32 PatternManagement::
CaptureOrigCpmInstr (int32 /*stopAddr*/)
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of CaptureOrigCpmInstr()");
    int return_code = 0;
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of CaptureOrigCpmInstr()");
    return return_code;
}




/* ***************************************************************************** */
//
// Static method to cache LLA locations for 3GL DSPSend.
// It's in PatternManagement to make sure that the correct CPM pattern is loaded
// and then the LLA's are added.
//

int32 PatternManagement::
CacheDSPSendSelect (int32 vsegid, int32 pgid, int32 cpmPid, int32 cpmOffset, int32 dpmPid)
{
    int32 return_code = 0; 

    // Store all three variables in the next locations of DSPSendSelectLocs
    // First is vsegid, then is cpmPid, third is cpmOffset, and fourth is dpmPid.
   
    int cur_index = DSPSendSelectLocs.LargestDefined () + 1;
    
    DSPSendSelectLocs[cur_index + 0] = vsegid;
    DSPSendSelectLocs[cur_index + 1] = pgid;
    DSPSendSelectLocs[cur_index + 2] = cpmPid;
    DSPSendSelectLocs[cur_index + 3] = cpmOffset;
    DSPSendSelectLocs[cur_index + 4] = dpmPid;
    
    return return_code;
}

/* ***************************************************************************** */
//
// Static method to update the patSelect for dsp pins to make sure the patSelect is
// set to CPM. Both pins of the dsp pin pair need to have patSelect CPM on the location where
// the SELECT statement is located.
//

void PatternManagement::
UpdateDspPatSelect(int32 cpmPid, int32 pgid, std::vector<int32> dspSelectLocs)
{
    if (cpmPid >= 0) {
        
        VIntArray PgidChannels (-1, 32, 32);
        TPAChannelIterator ChanIter (pgid, TRUE);
        int num_channels_to_check = 0;
        int channel;

        // Identify the tester channels whose PatSelect needs to be reset
        EV_Pgid pgroup(pgid);
        PinML pinMLPins = UTL_GetPinMLFromPgid(pgroup);
        utl_IPinML ipins = UTL_GetInternalPinML(pinMLPins);

        for ( SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr ) {
            for ( utl_IPinMLIter pinItr = ipins.Begin(*siteItr); !pinItr.End(); pinItr++ ) {
                const utl_PinSRec& pinRec = (*pinItr);
                unsigned int channel = pinRec.GetInstance();
                if (PgidChannels.FindValue (channel) == -1) {
                    // Add both even and odd channels
                    int even_channel = channel & ~0x1;
                    int odd_channel  = channel | 0x1;
                    PgidChannels[num_channels_to_check++] = even_channel;
                    PgidChannels[num_channels_to_check++] = odd_channel;

                    // Check whether the given channel is in 32TCH mode, in which case add the coresponding upper/lower channel pair as well
                    evTestChAttr *TestChAttrPtr = ev_conf.GetTesterChannelAttr (channel);
                    if ((TestChAttrPtr != NULL) && (TestChAttrPtr -> IsAttrFlagSet (evAttr_MD32CH) == true)) {
                        int alternate_even_channel = (even_channel < FX1_MAX_TESTER_PINS) ? (even_channel + FX1_MAX_TESTER_PINS) : (even_channel - FX1_MAX_TESTER_PINS);
                        int alternate_odd_channel  = ( odd_channel < FX1_MAX_TESTER_PINS) ? ( odd_channel + FX1_MAX_TESTER_PINS) : ( odd_channel - FX1_MAX_TESTER_PINS);
                        PgidChannels[num_channels_to_check++] = alternate_even_channel;
                        PgidChannels[num_channels_to_check++] = alternate_odd_channel;
                    }
                } // if (PgidChannels)
            } // for (pinItr)
        } // for (siteItr)


        int32 cpmLoadAddr  = PatternManagement::GetPidAddr (cpmPid);

        std::vector<int32>::iterator selectItr;
        for (selectItr = dspSelectLocs.begin(); selectItr != dspSelectLocs.end(); selectItr++) {
            int32 selectOffset = *selectItr;
            int32 cpmSelectLoc = cpmLoadAddr + selectOffset;

            evReg.Write (CPMPTR, 0, cpmSelectLoc);
            unsigned32 facpm_pat_select_mask = ~(0x3 << (((4 - (cpmSelectLoc & 0x3)) * 8) - 2));

            // Now reset the PatSelect for PgidChannelsArray channels
            int *PgidChannelsArray = PgidChannels.GetArray ();

            for (int ii = 0; ii < num_channels_to_check; ii++) {
                int tch_ii = PgidChannelsArray[ii];
                unsigned32 facpm_ii = evReg.Read (FACPM, tch_ii);

                // Apply the mask to remove the PatSelect before writing it back
                unsigned32 masked_facpm_ii = facpm_ii & facpm_pat_select_mask;

                if (facpm_ii != masked_facpm_ii) {
                    evReg.Write (FACPM, tch_ii, masked_facpm_ii);
                    TR_DEBUG4 (EV_PT_ALLOC, BIT_19, FALSE, "UpdateDspPatSelect () : FACPM.%3d at location %4d changed from 0x%08X to 0x%08X", tch_ii, cpmSelectLoc, facpm_ii, masked_facpm_ii);
                }
                else {
                    TR_DEBUG3 (EV_PT_ALLOC, BIT_18, FALSE, "UpdateDspPatSelect () : FACPM.%3d at location %4d is OK (0x%08X)", tch_ii, cpmSelectLoc, facpm_ii);
                }
            } // for (ii)
        } // for (selectItr)
    } // if ( cpmPid >=  0 )
}

/* ***************************************************************************** */
//
// Static method to write the LLA locations for 3GL DSPSend.
// It's in PatternManagement to make sure that the correct CPM pattern is loaded
// and then the LLA's are added.
//

int32 PatternManagement::
LoadDSPSendSelect ()
{
    int32 return_code = 0;

    // Get the data out of the cache
    int max_dsp_select = DSPSendSelectLocs.LargestDefined () + 1;
    
    if (max_dsp_select < 1)
	return return_code;  // return ASAP if nothing to load.

      
    for ( int index = 0; index < max_dsp_select; index += 5) {
	int32 vsegid    = DSPSendSelectLocs[index + 0];
	int32 pgid      = DSPSendSelectLocs[index + 1];
	int32 cpmPid    = DSPSendSelectLocs[index + 2];
	int32 cpmOffset = DSPSendSelectLocs[index + 3];
	int32 dpmPid    = DSPSendSelectLocs[index + 4];

	//Get the CPM Pattern Location and DPM Pattern location to write LLA
	int32 dpmLoc  = PatternManagement::GetPidAddr (dpmPid);
	int32 cpmLoc  = PatternManagement::GetPidAddr (cpmPid);
	int32 cpmAddr = cpmLoc + cpmOffset;

	if ((cpmAddr >= 0) && (cpmAddr < EV_MAX_CPM_SIZE)) {
	    
	    evReg.Write (CPMPTR, 0, cpmAddr);
	    evReg.Write (DPACM, 0, ( dpmLoc >= 0 ) ? (EVr_LLA_CODE | dpmLoc) : 0);   // select or deselect LLA

#if 0
	    printf( "      LLA set at CPM loc %d <%d/%d> to dpm loc %d :vsegid %d : %x\n", 
	    	    cpmAddr, cpmPid, cpmLoc, dpmLoc, vsegid, evReg.Read(DPACM, 0)  );
#endif

	}
    } // (index)


    // Clear the existing array so it's ready for the next set of data.
    DSPSendSelectLocs.Zap ();

    return return_code;
} 


/* ***************************************************************************** */

//
// Static method to ensure that for given threadId all it's patterns are loaded in memory
// If threadId is not valid or it's patternId is not valid, it would return -1 as error code.
// 
int32 PatternManagement::
EnsureThreadInMemory (int32 threadReloadId, int32 stopAddr)
{
if (SDB2) fprintf(stdout, "    EnsureThreadInMemory(%d, %d)\n", threadReloadId, stopAddr);
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of EnsureThreadInMemory(threadReloadId = %d)", threadReloadId);
    int return_code = 0;
    tr_assert (cxt != NULL);
    RestoreOrigCpmInstr ();
    VIntArray &Pids = cxt -> ThreadIdPatIdArray [threadReloadId];
    int numPids = Pids.LargestDefined () + 1;

    // cache out any blocks that need saving - before data is corrupted
    // could be redundant with ForceCpmReload, but will take care of dpro cases where they
    // may call this method before overlay blocks are cached.
    OverlayDataBlock::PostProcessReloading();

    if (numPids > 0) {
	// check if current thread is changing from/to DVM
	boolean is_dvm = FALSE;
	if (PatternManagement::CurrentExecuteThreadReloadId >= 0) {
	    boolean is_dvm_past = IsThreadDVM (PatternManagement::CurrentExecuteThreadReloadId);
	    boolean is_dvm_cur = IsThreadDVM(threadReloadId);
	    if ((is_dvm_past || is_dvm_cur) && (is_dvm_past != is_dvm_cur))
		is_dvm = TRUE;
if (SDB2) fprintf(stdout, "    is_dvm %d, is_dvm_past %d, is_dvm_cur %d, thread reload_ids %d %d\n", is_dvm, is_dvm_past, is_dvm_cur, PatternManagement::CurrentExecuteThreadReloadId, threadReloadId);
	}
	else
	    is_dvm = TRUE;

	if (is_dvm && threadReloadId != PatternManagement::CurrentExecuteThreadReloadId) {
	    ForceCpmReload (); /* Reload CPM when thread changes so SVM and DVM are not load at the same time - mask HW bug */
	    PatternManagement::CurrentExecuteThreadReloadId = threadReloadId;
	}
    }

    // Update the start address of all the Pattern of current thread
    VIntArray &PidAddrs = cxt -> ThreadIdPatIdAddressArray[threadReloadId];
    int numPidAddrs = PidAddrs.LargestDefined () + 1;
    tr_assert (numPids == numPidAddrs);
    for (int jj = 0; jj < numPids; jj++) {
	if ((EVr_VALID_PID (Pids[jj])) && (cxt -> GpidArray [Pids[jj]] != 0)) {
	    /* it's CPM pattern */
	    GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [Pids[jj]]];
	    tr_assert (gpidPtr != NULL);
	    // Update the start address of the Pattern for the current ThreadReloadId
	    gpidPtr -> UpdateStartAddr(PidAddrs[jj]);
	}
    }
    // this logic was added to make ensure in memory more efficient.
    // during searches it kept ensuring the thread was in memory which became a time issue
    // after the CpmOverlayMemoryMap was modified to be by board.
    // If reload is not forced and the same thread is being used,
    // then there is no need to check again.
//    if (PatternManagement::LastEnsureThreadId != threadReloadId) {
        for (int ii = 0; ii < numPids; ii++)
    	    if (PatternManagement::EnsurePatternInMemory(Pids [ii]) == -1)
    	        return_code = -1;
//    }

    PatternManagement::CurrentLoadedThreadReloadId = threadReloadId;
    PatternManagement::LastEnsureThreadId = threadReloadId;
    PatternManagement::LoadDSPSendSelect ();  /* Force load of LLA Locations for 3GL DSPSend. */
    CaptureOrigCpmInstr (stopAddr);

if (SDB2) fprintf(stdout, "    EnsureThreadInMemory(%d) completed\n", threadReloadId);
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of EnsureThreadInMemory(threadReloadId = %d)", threadReloadId);
    return return_code;
}

/* ***************************************************************************** */

//
// Static method to ensure that given CPM Pid, its loaded in memory
// If pid is not valid or it's not a CPM pattern, it would return -1 as error code.
// 
int32 PatternManagement::
EnsurePatternInMemory (int32 pid)
{
    if (pid < 1)
        return -1;
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of EnsurePatternInMemory(pid = %d)", pid);
    int return_code = -1;
    if (EVr_VALID_PID (pid)) {
	if (cxt -> GpidArray[pid] != 0) {
	    /* it's CPM pattern */
	    GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [pid]];
	    tr_assert (gpidPtr != NULL);
	    // We may skip ensuring the pattern if it was the last one processed
if (SDB2) fprintf(stdout, "        EnsurePatternInMemory(%d) - LastEnsurePid = %d\n", pid, PatternManagement::LastEnsurePid);
//	    if (PatternManagement::LastEnsurePid != pid) {
	        gpidPtr -> EnsureInMemory();
	        PatternManagement::LastEnsurePid = pid;
//	    }
	    return_code = 0;
	}
    }
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of EnsurePatternInMemory(pid = %d)", pid);
    return return_code;
}

/* ***************************************************************************** */

//
// Static method to allocate CPM memory from the reserved block of 24 vectors
// starting from vector location EVr_RESTART_NUM_VECS(= 8) till RESERVED_CPM_SIZE(= 32).
// If size requested is larger than 32 - 8 = 24 vectors, return -1 as allocation error.
// 
int32 PatternManagement::
AllocateCpmMemory (int32 size)
{
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of AllocateCpmMemory(size = %d)", size);
    if (size <= (RESERVED_CPM_SIZE - EVr_RESTART_NUM_VECS)) {
	TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of AllocateCpmMemory(size = %d)", size);
	return EVr_RESTART_NUM_VECS;
    }
    TR_DEBUG1 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of AllocateCpmMemory(size = %d) ERROR CODE = -1", size);
    return -1;
}

/* ***************************************************************************** */

// Methods for caching all of CPM memory required for VX4. On VX4 hardware
// decompression overwrites cpm data.
//
// Static method to set flag to reload all cpm overlay blocks.
// 
int32 PatternManagement::
ForceCpmReload (int32 startAddr, int32 endAddr)
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of ForceCpmReload(startAddr = %d, endAddr = %d)", startAddr, endAddr);
    int32 return_code = 0;
    // cache out any blocks that need saving - before data is corrupted
    // this call is needed because cpm and dpm may be loaded in the same thread and the
    // decompression could overwrite cpm data before it is cached.
    OverlayDataBlock::PostProcessReloading ();
    int start_block_index = startAddr / OVERLAY_BLOCK_SIZE;
    int end_block_index   = endAddr   / OVERLAY_BLOCK_SIZE;
	// Protect the start index
    if (start_block_index < 0)
        start_block_index = 0;
	// Protect the end index
    if (end_block_index >= (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE))
        end_block_index = (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE) - 1;
	// Set flag for reload
    for (int ii = start_block_index; ii <= end_block_index; ii++)
        for (int ib = 0; ib < MAX_CPM_BOARDS; ib++)
            CpmOverlayMemoryMap[ii][ib] = 0;
    PatternManagement::LastEnsurePid = -1; // reset last processed so it will be reloaded
    TR_DEBUG2 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of ForceCpmReload(startAddr = %d, endAddr = %d)", startAddr, endAddr);
    return return_code;
}


/* ***************************************************************************** */

//
// Static methods to cache and retrieve CPM reserved memory.
// 
int32 PatternManagement::
CacheReservedCpm ()
{
    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Enter of CacheReservedCpm()");
    int32 return_code = 0;
    if (EVr_VALID_PID (ev_first_pid)) {
	GpidObject *ReservedCpmGpidPtr = (GpidObject *) GpidObject::GpidPtrArray()[cxt -> GpidArray [ev_first_pid]];
	if (ReservedCpmGpidPtr == NULL) {
	    GlobalAllocator::InitializeAllBoardSegmentConfig();
	    // Create GpidObject entry
	    cxt -> GpidArray [ev_first_pid] = GpidObject::AllocateNewGpid (EVr_PT_INVALID_VSEGID, cxt -> TCID (), ev_first_pid, 0, RESERVED_CPM_SIZE, EVr_LOAD_NONE, EVP_ExecuteNormal);
	    ReservedCpmGpidPtr = (GpidObject *) GpidObject::GpidPtrArray()[cxt -> GpidArray [ev_first_pid]];
	    if (ReservedCpmGpidPtr != NULL) {
		// Create overlay ids for the reserved memory
		GlobalAllocator::DisableContextPidCache();
		ReservedCpmGpidPtr -> CheckAndCreateOverlayIds ();
		GlobalAllocator::EnableContextPidCache();
	    } // if (ReservedCpmGpidPtr != NULL)
	} // if (ReservedCpmGpidPtr == NULL)
	else {
	    ev_PT_cpm_overlay_size_check (ev_first_pid);
	    ReservedCpmGpidPtr -> CheckAndCreateOverlayIds ();
	} // else part of if (ReservedCpmGpidPtr == NULL)
    } // if (EVr_VALID_PID (ev_first_pid))
    // cache data
    PatternManagement::SetCurrentLoadedThreadReloadId (-1);
    GpidObject::CacheOidForPostProcess (0, RESERVED_CPM_SIZE);
    OverlayDataBlock::PostProcessReloading ();

    TR_DEBUG0 (EV_PT_ALLOC, BIT_24, FALSE, "Exit  of CacheReservedCpm()");
    return return_code;
}

extern void ev_ProgramDPMRestartVector();		// defined in /vobs/src/rtts/primitives/FX1/FX1_tr_system_reset.cxx

int32 PatternManagement::
EnsureReservedCpmInMemory ()
{
    ev_ProgramDPMRestartVector();
    return 0;
}
//
// Static method to return the ExecMode of the given pid.
// If pid is not valid, it would return EVP_END_EXECUTE_MODE as error code.
// 
int32 PatternManagement::
GetExecMode (int32 pid)
{
    return (GlobalAllocator::GetPidExecMode (pid));
}
boolean PatternManagement::
IsThreadDVM (int32 threadReloadId)
{
    boolean is_dvm = FALSE;
    if (threadReloadId >= 0 && cxt != NULL) {
	VIntArray &Pids = cxt -> ThreadIdPatIdArray [threadReloadId];
	int numPids = Pids.LargestDefined () + 1;

	if (numPids > 0) {
	    int* pids = Pids.GetArray();
	    for (int jj = 0; jj < numPids; jj++) {
		// check if pattern is DVM
		is_dvm = (GetExecMode(pids[jj]) >= EVP_ExecuteDVM);
		if (is_dvm)
		    break;
	    }
	}
    }
    return is_dvm;
}

//
// Update all the boards which are enabled for the current SEGEN and not been updated before
//
void PatternManagement::
UpdateCpmOverlayMemoryMap (int map_index, GpidUsageInfo &GUInfo, ev_SegmentConfig *updated_segment_config_ptr)
{
    int oid = GUInfo.GetOid();

    if ((map_index >= 0) && (map_index < (EV_MAX_CPM_SIZE / OVERLAY_BLOCK_SIZE))) {
if (SDB) fprintf(stdout, "    UpdateCpmOverlayMemoryMap(%d, %d)\n", map_index, (int)GUInfo);
	int32 *CpmOverlayMemoryMapArray = CpmOverlayMemoryMap[map_index];
	// Following optimization is done to ensure we do not compute the AdditionalBoardsToCheck again and again for the same updated_segment_config_ptr
	static ev_SegmentConfig last_UpdateCpmOverlayMemoryMap_config;
	ev_SegmentConfig new_UpdateCpmOverlayMemoryMap_config (PatternManagement::init_dcl_SegmentConfig);
	if (updated_segment_config_ptr != NULL) {
	    // Reduce it down to the boards which are not been updated
	    new_UpdateCpmOverlayMemoryMap_config ^= *updated_segment_config_ptr;
	}
	if (new_UpdateCpmOverlayMemoryMap_config != last_UpdateCpmOverlayMemoryMap_config) {
	    // Recreate the boards to check by UpdateCpmOverlayMemoryMap
	    PatternManagement::NumAdditionalBoardsToCheck = 0;
	    // Each segment bit represents physical board
	    new_UpdateCpmOverlayMemoryMap_config.GetNumSegmentBits (PatternManagement::AdditionalBoardsToCheck, PatternManagement::NumAdditionalBoardsToCheck);
	    // Update the last_UpdateCpmOverlayMemoryMap_config with new_UpdateCpmOverlayMemoryMap_config
	    last_UpdateCpmOverlayMemoryMap_config = new_UpdateCpmOverlayMemoryMap_config;
	}
	// Go though the additional boards and check whether they needs update or not based on SEGEN
	int local_SEGEN_value = ev_conf.GetCachedSEGEN ();
	for (int board_index = 0; board_index < PatternManagement::NumAdditionalBoardsToCheck; board_index++) {
	    int board_id = PatternManagement::AdditionalBoardsToCheck[board_index];
	    if (ev_conf.GetCached_SEGEN_PerBoard (board_id) & local_SEGEN_value) {
		CpmOverlayMemoryMapArray[board_id] = oid;
	    }
	}
    }
} 


/* ***************************************************************************** */

// These methods support CPM overlay for MSD applications.  The user will manage
// the CPM data themselves by loading their own pattern and then use the following
// methods to allocate, deallocate, cache and restore the CPM data.


// Generate an Id that can be used by external methods to access the CPM overlay cache.
// The id will be a pid and a GpidObject will be allocated.  This object will be
// destroyed and recreated by ev_MSD_CreateCPMOverlay when the actual size is known.

int32 ev_MSD_AllocCPMOverlayId()
{
    // Before reading/writing from/to hardware for CPM Overlay, ensure no patterns are running
    evReg.Write (SWABORTPAT, 0, 0);
    // Grab a new pid to represent the MSD cpm pattern
    int32 pid = GlobalAllocator::GetNewPatternId ();
    int32 vsegid = 0;
    int32 CPMOverlayId = pid;
    if (cxt != NULL) {
	// Update the vsetid based on currently active context
	int active_SegmentContextId = cxt -> GetSegmentContextId ();
	if (active_SegmentContextId > 0) {
	    ev_VSegmentInfo_struct *info = cxt -> GetSegmentContext (active_SegmentContextId);
	    if (info != NULL) {
		int num_vseg_ids = info -> NumVSegmentIds ();
		if (num_vseg_ids == 1) { // MSD supports only single segment
		    int cxt_VSegId = (*info)[0];
		    if (cxt_VSegId >= 0) {
			vsegid = cxt_VSegId;
		    } // if (cxt_VSegId >= 0)
		} // if (num_vseg_ids == 1)
	    } // if (info != NULL)
	} // if (active_SegmentContextId > 0)
	// update the local table of pid to gpid mapping
	cxt -> GpidArray [pid] = GpidObject::AllocateNewGpid (vsegid, cxt -> TCID (), pid, -1, 0, EVr_LOAD_NONE, EVP_ExecuteNormal);
	return CPMOverlayId;
    }
    return 0;
}

// This is reference from the MSD object structure that is not supported in Unison.
void ev_MSD_DeallocCPMOverlayId(int32 CPMOverlayId)
{
}

// This is reference from the MSD object structure that is not supported in Unison.
boolean ev_MSD_CreateCPMOverlay(int32 CPMOverlayId, int32 FirstAddr, int32 LastAddr, EVP_ExecutionMode exec_mode)
{
    return FALSE;
}


// ---------------------------------------------------------------------------

void ev_PT_cpm_overlay_size_check (int32 pid)
{
    RTTS_TRACE1 (EV_PT_DEALLOC, "ev_PT_cpm_overlay_size_check (%d)", pid);
    if (EVr_VALID_PID (pid)) {
	int32 pattern_type = PatternManagement::GetPidType (pid);
	if (pattern_type == EVr_CPM) {
	    // Get the Pgid for the given pid
	    int gpid = cxt -> GpidArray [pid];
	    // Get the GpidObject pointer for the gpid
	    intptr_t *gpid_ptr_array = reinterpret_cast<intptr_t *>(GpidObject::GpidPtrArray().GetArray());
	    if (gpid_ptr_array != NULL) {
		GpidObject *gpidptr = (GpidObject *) gpid_ptr_array [gpid];
		// Check if the object still exist and is not destroyed yet
		if (gpidptr != NULL) {
		    int num_overlays = gpidptr -> GetNumOverlayIds ();
		    if (num_overlays > 0) {
			int oid_0 = gpidptr -> GetOverlayId (0);
			if (oid_0 >= 0) {
			    EVP_ExecutionMode GpidExecMode = (EVP_ExecutionMode)(gpidptr -> GetExecMode ());
			    OverlayDataBlock *olay_0_block_ptr = (OverlayDataBlock *) OverlayDataBlock::OverlayPtrArray()[oid_0];
			    if (olay_0_block_ptr != NULL) {
				if (olay_0_block_ptr -> GetOverlayBlockStorage () != OverlayDataBlock::ComputeOverlayBlockStorage (olay_0_block_ptr -> GetBlockVecs (), GpidExecMode)) {
				    // Mismatch in the currently allocated overlay object and new overlay object size
				    // Free all the overlays, next load of pattern would recreate them with correct size
				    gpidptr -> RemoveFromMemory ();
				} // if (olay_0_block_ptr -> GetOverlayBlockStorage () != OverlayDataBlock::ComputeOverlayBlockStorage (olay_0_block_ptr -> GetBlockVecs (), GpidExecMode))
			    } // if (olay_0_block_ptr != NULL)
			} // if (oid_0 >= 0)
		    } // if (num_overlays > 0)
		} // if (gpidptr != NULL)
	    } // if (gpid_ptr_array != NULL)
	} // if (pattern_type == EVr_CPM)
    } // if (EVr_VALID_PID (pid))
    RTTS_TRACE0 (EV_PT_DEALLOC, "ev_PT_cpm_overlay_size_check complete");
} // ev_PT_cpm_overlay_size_check ()

// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------


// ---------------------------------------------------------------------------


VIntPtrArray &GpidObject::GpidPtrArray()
{
	static VIntPtrArray *array = new VIntPtrArray;

	return *array;
}


VIntPtrArray &OverlayDataBlock::OverlayPtrArray()
{
	static VIntPtrArray *array = new VIntPtrArray;

	return *array;
}



extern "C" {

void ev_PT_load_bytes_h (tr_tpa_number, int32 type, int32 context_id, int32, int32, void *data, int data_size)
{
    boolean trigger_partial_update = FALSE;	// defaults to no partial updates
    switch ((ev_FunctionDataType) type) {
        /* EV_BOARD_CONFIG_PER_SITE_SEGMENT updates the tpa context with board map for PSeqId, Site, VSegmentId */
        case EV_BOARD_CONFIG_PER_SITE_SEGMENT: {
            if (cxt != NULL) {
                int NumPSeqBoardsRecord = data_size / (sizeof (PSeqBoardsPerSiteSegment));
                PSeqBoardsPerSiteSegment *PSeqBoards = (PSeqBoardsPerSiteSegment *) data;
                for (int ii = 0; ii < NumPSeqBoardsRecord; ii++) {
                    int32 pseq_id      = PSeqBoards[ii].GetPSeqId ();
                    ev_SiteNumber site = PSeqBoards[ii].GetSiteNumber ();
                    int32 vseg_id      = PSeqBoards[ii].GetVSegmentId ();
                    // Get the record for current PSeqId, Site and VSegmentId
                    PSeqBoardsPerSiteSegment *PSeqBoardRecordPtr = cxt -> GetPSeqBoards (pseq_id, site, vseg_id, TRUE);
                    if (PSeqBoardRecordPtr != NULL) {
                        // Update it with latest information passed down
                        (*PSeqBoardRecordPtr) = PSeqBoards[ii];
                        PSeqBoardRecordPtr -> CheckCompletion (cxt -> init_dcl_pins);
                    }
                }
            }
        }
        break;
        /* EV_BOARD_CONFIG updates the tpa context with vsegment to board map */
        case EV_BOARD_CONFIG: {
            if (cxt != NULL) {
                int num_segments = data_size / (sizeof (ev_SegmentConfig));
                ev_SegmentConfig *configs = (ev_SegmentConfig *) data;
                for (int seg = 0; seg < num_segments; seg++) {
                    int vseg_id = configs[seg].GetVirtualSegmentID ();
                    cxt -> SetSegmentConfig (vseg_id, configs[seg], context_id);
                }
            }
        }
        break;
        /* EV_DOMAIN_CONTEXT updates the tpa context with domain_id to vsegments */
        case EV_DOMAIN_CONTEXT: {
            if (cxt != NULL) {
                if (data_size == 0)
                    cxt -> SetSegmentContextId(context_id);
                else
                    cxt -> SetSegmentContext (context_id, *(ev_VSegmentInfo_struct*) data);
            }
        }
        break;
        default:
            break;
    }
}
}

