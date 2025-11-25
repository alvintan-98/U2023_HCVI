
/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.

    File: ev_patt_alloc.cxx

    Created:  Mark Deome,  Date 1-25-91

    Purpose: RTTS routine for ev_PT_alloc().

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3-10-93   vas   Revised TPA number type
	3-09-00   vas   Revised for MUX head split memory (SPR LTXun09930)

   ***************************************************************************** */
#include <stdlib.h>
#include "tpa_stage3.h"
#include "rtts_stubs.h"
#include "MemoryDescriptor.hxx"
#include "UTLErrorHandler.hxx"


/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
int32 
ev_PT_alloc (tr_tpa_number tpa, int32 patt_type, int32 patt_size, int32 pmid, int32 load_phase, int32 exec_mode)
{
    boolean from_top = FALSE;
    int32 pid = 0, ii = 0;

    RTTS_TRACE4 (EV_PT_ALLOC, "ev_PT_alloc(%d, %d, %d, %d)", patt_type, patt_size, pmid, load_phase);

    int32 orig_patt_type = patt_type;
    // KAP patterns are allocated/loaded in DPM memory
    if (patt_type == EVr_KAP) patt_type = EVr_DPM;
    // EVr_AUTO_GEN patterns are allocated/loaded in CPM memory
    else if (patt_type == EVr_AUTO_GEN) patt_type = EVr_CPM;
    // EVr_SEQ_TABLE patterns are allocated/loaded in DPM memory
    else if (patt_type == EVr_SEQ_TABLE) patt_type = EVr_DPM;

    // use last exec_mode (out of range) to indicate load from top - reset to normal
    if (patt_type == EVr_DPM && exec_mode >= EVP_END_EXECUTE_MODE) {
        from_top = TRUE;
	exec_mode = exec_mode - EVP_END_EXECUTE_MODE;
    }

    if (pmid == EVr_PT_APS_ALLOC_WF) {
        char *dpr_buff = (char *) &(EVt_DPR_NAME -> returns.attr);
        pid = evW_APS_ReloadId::AllocateId (dpr_buff);
    }
    else if (pmid == EVr_PT_APS_SHARE_WF) {
        char *dpr_buff = (char *) &(EVt_DPR_NAME -> returns.attr);
        pid = evW_APS_ReloadId::FindId (dpr_buff);
    }

    else if (pmid == EVr_PT_MULTI_SEGMENT_UPDATE) {
        // PAR UDIG - NOT USED, we are always multi segment
	int32 VSegId = load_phase;
	if ((cxt != NULL) && (VSegId != EVr_PT_INVALID_VSEGID) && (patt_size != 0)) {
	    ev_SegmentConfig SegConfig;
	    for (short int board = 0; board < MAX_CPM_BOARDS; board++) {
		SegConfig.Set (board);
	    }
	    cxt -> SetSegmentConfig (VSegId, SegConfig);
	}
    }
    else if (pmid == EVr_PT_CPM_MEM_ADDR) {
	/* pattern id is passed via tpa,
	   address is passed via patt_type and
	   size is passed via patt_size.
	*/
	pid = tpa;
	if ((cxt != NULL) && (EVr_VALID_PID (pid))) {
	    int gpid = cxt -> GpidArray [pid];
	    EV_ASSERT0 (gpid != 0, "Gpid == 0");
	    GpidObject *gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[gpid];
	    EV_ASSERT0 (gpidPtr != NULL, "GpidPtr == NULL");
	    if (gpidPtr -> GetStartAddr () != -1) {
		// Remove the current pattern from the existing memory locations
		gpidPtr -> RemoveFromMemory ();
	    }
	    gpidPtr -> SetStartAddr (patt_type);
	    gpidPtr -> SetSize (patt_size);
	}
    }
    else if (pmid == EVr_PT_OVERLAY_PAT_LOAD) {
	/*
	  patt_size = threadReloadId
	*/
	int32 threadReloadId = patt_size;
	int32 num_extra_vectors = 0; 
	if (threadReloadId >= 0) {
	    num_extra_vectors = PatternManagement::StartOfPatternLoad (threadReloadId, (ev_PT_patt_load_phases) load_phase);
	    if (num_extra_vectors > 0)
	      // set bit 32 to tell the caller that there was an error, and the number of vectors
	      // that were not able to be allocated.
	      pid = num_extra_vectors | 0x80000000;
	}
	else {
	    PatternManagement::EndOfPatternLoad (-1, (ev_PT_patt_load_phases) load_phase);
	}
    }
    else if ((pmid == EVr_PT_NO_PMID) || (pmid == EVr_PT_DPM_MEM_ADDR)) {      /* non contiguous block */
	int original_pattern_size = patt_size;
	if ((pmid != EVr_PT_DPM_MEM_ADDR) && (cxt != NULL) && ((patt_type % EVr_MAX_PTYPE) == EVr_CPM)) {
	    /* allocate CPM pattern of 1 byte only. This will ensure that it would
	       not run out of CPM memory space and later TC will modify the actual
	       size and address.
	    */
	    patt_size = 1;
	}
	if (pmid == EVr_PT_DPM_MEM_ADDR) { 	/* Diags are setting the address directly */
	    /* address is passed via  patt_type */

	    int32 vsegid = tpa;		// VSegmentId passed though 'tpa' variable
	    pid = GlobalAllocator::AllocatePattern (vsegid, EVr_DPM, patt_size, pmid, exec_mode, TRUE, 1, patt_type);
	    patt_type = EVr_DPM;
	}
	else {

	  int modulo;
	  if ((patt_type % EVr_MAX_PTYPE) == EVr_DPM) {
	      if (ev_conf.GetSystemTestChAttr().IsAttrFlagSet(evAttr_MD32CH))
		  modulo = 8;
	      else
		  modulo = 4;
	  }
	  else
	      modulo = 1;
	  int32 vsegid = tpa;		// VSegmentId passed though 'tpa' variable
	  pid = GlobalAllocator::AllocatePattern (vsegid, (ev_PT_patt_types)(patt_type % EVr_MAX_PTYPE), patt_size, pmid, exec_mode, from_top, modulo);
	  // Allocate the GpidObject to represent current pid
	  if ((cxt != NULL) && ((patt_type % EVr_MAX_PTYPE) == EVr_CPM)) {
          if (pid == EVe_PT_MEM_FULL)
            UTL_ReportError( UTL_ERR_INSUFFICIENT_CRITICAL_MEMORY, "CPM Memory Full", NULL, __FILE__, __LINE__ );
	      // update the local table of pid to gpid mapping
	      cxt -> GpidArray [pid] = GpidObject::AllocateNewGpid (vsegid, cxt -> TCID (), pid, -1, original_pattern_size, (ev_PT_patt_load_phases) load_phase, exec_mode);
	  }
	}

    }
    else {			       /* part of contiguous block */

	int32 vsegid = tpa;		// VSegmentId passed though 'tpa' variable
	pid = GlobalAllocator::AllocatePattern (vsegid, (ev_PT_patt_types)(patt_type % EVr_MAX_PTYPE), patt_size, pmid, exec_mode, from_top, 1);
    }

    if (pid > 0) {

	RTTS_TRACE3 (EV_PT_ALLOC, "ev_PT_alloc complete - ID = %d @ %d of type %d",
		 pid, PatternManagement::GetPidAddr (pid), PatternManagement::GetPidType (pid));
    }
    return (pid);
}
