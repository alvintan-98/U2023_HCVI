/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_load_flat.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      05-01-00  vas  Revised call of ev_PT_flat_vecs() for VX500 (SPR LTXun1606)
      05-12-00  vas  Revised call of ev_PT_flat_words() for VX500 (SPR LTXun1606)
      11-17-00  vas  Added APG memory types for TSI500 registers (SPR LTXun14439).
      10-29-01  vas  Added CPM/DPM all-pin-write (SPR LTXun18941).

   ***************************************************************************** */
#include "rtts_stubs.h"
#include "reg_exceptions.h"


void
ev_PT_load_flat (int32 super, 
		 int32 pid, 
		 int32 mem_type, 
		 int32 offset, 
		 int32 vec_count, 
		 void *vectors, 
		 int32 v_size, 
		 int32 exec_mode,
		 int32 HDcard)
/* ***************************************************************************** */
/* Fusion HF RTTS */
/* ***************************************************************************** */

{
    RTTS_TRACE8 (EV_PT_LOAD_FLAT, "ev_PT_load_flat(%d, %d, %d, %d, %d, 0x%X, %d, %d)",
		 super, pid, mem_type, offset, vec_count, vectors, v_size, exec_mode);


    int32 cached_SEGEN = 0;
    boolean hd_data = FALSE;

    switch (mem_type) {
    case EVr_APG:		       /* APG vector data */
    case EVr_EFM:
    case EVr_DPM:		       /* DPM vector data */
    case EVr_CPM:		       /* CPM vector data */
    case EVr_DPM_APW:		       /* DPM vector data - all-pin-write mode */
    case EVr_CPM_APW:		       /* CPM vector data - all-pin-write mode */
	if (EVr_VALID_PID (pid)) {
	    EV_ASSERT2 ((mem_type == PatternManagement::GetPidType (pid)),
		    "Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
		    PatternManagement::GetPidType (pid), mem_type);
	}
	ev_PT_flat_vecs ((boolean) super, pid, mem_type, offset, vec_count, (char *) vectors, v_size, exec_mode, HDcard);
	break;
    case EVr_DPM_1:                    /* DPM vector data bit 1*/
    case EVr_DPM_2:                    /* DPM vector data bit 2*/
    case EVr_CPM_1:                    /* CPM vector data bit 1*/
    case EVr_CPM_2:                    /* CPM vector data bit 2*/
        ev_PT_flat_vecs ((boolean) super, pid, mem_type, offset, vec_count, (char *) vectors, v_size, exec_mode, HDcard);
	break;
    case EVr_DPM_WID:  hd_data = HDcard; /* DPM WID pointers */
    case EVr_DPM_SSYNC:		         /* DPM Sync pointers */
    case EVr_DPM_INST:		         /* DPM micro instructions */
	if (EVr_VALID_PID (pid)) {

	    // UDIG tmp remove comments when pattern allocater is done
	    /*


	    EV_ASSERT3 (((PatternManagement::GetPidType (pid) == EVr_DPM) || (PatternManagement::GetPidType (pid) == EVr_EFM)),
		    "Wrong pattern type in ev_PT_load_flat() - expect %d or %d - got %d",
		    EVr_DPM, EVr_EFM, PatternManagement::GetPidType (pid));
	    */
	}

	// Save the current segment enable setting
	cached_SEGEN = evReg.Read (SEGEN, 0) & EVr_SEGEN_DATA_MASK;
	// Set the current VirtualSegmentId for active segment (passed as super)
	evReg.Write (VSEGEN, 0, super);
	ev_PT_flat_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, super, hd_data);

	// Restore back the current segment enable setting
	evReg.Write (SEGEN, 0, cached_SEGEN | EVr_SEGEN_WRITE_BIT);
	break;
    case EVr_CPM_WID: hd_data = HDcard;/* CPM WID pointers */
    case EVr_CPM_SSYNC:		       /* CPM Sync pointers */
    case EVr_CPM_DATA:		       /* CPM micro instruction data */
    case EVr_CPM_INST:		       /* CPM micro instructions */
    case EVr_APG_PERIOD:	       /* Period LTSA APG vector data */
    case EVr_APG_SYNC:		       /* Scope Sync APG vector data */
	if (EVr_VALID_PID (pid)) {

	    // UDIG tmp remove comments when pattern allocater is done
	    /*

	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_CPM),
		    "Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
		    EVr_CPM, PatternManagement::GetPidType (pid));
	    */
	}

	// Save the current segment enable setting
	cached_SEGEN = evReg.Read (SEGEN, 0) & EVr_SEGEN_DATA_MASK;
	// Set the current VirtualSegmentId for active segment (passed as super)
	evReg.Write (VSEGEN, 0, super);
	ev_PT_flat_words (pid, mem_type, offset, vec_count, vectors, v_size, exec_mode, super, hd_data);

	// Restore back the current segment enable setting
	evReg.Write (SEGEN, 0, cached_SEGEN | EVr_SEGEN_WRITE_BIT);
	break;

    case EVr_PTSSM:		       /* period TSSM data */
    case EVr_PWTM:
	if (EVr_VALID_PID (pid)) {
	    // UDIG tmp remove comments when pattern allocater is done
	    /*

	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_TSSM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_TSSM, PatternManagement::GetPidType (pid));
	    */
	    ev_PT_flat_words (pid, mem_type, offset, vec_count, vectors, v_size, super, exec_mode);
	}
	break;

    case EVr_FWCM:		       /* format WCM data */
    case EVr_RWCM:		       /* response WCM data */
	if (EVr_VALID_PID (pid)) {
	    // UDIG tmp remove comments when pattern allocater is done
	    /*
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_WCM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_WCM, PatternManagement::GetPidType (pid));
	    */
	}
	break;

    case EVr_FTSSM:		       /* format TSSM data */
    case EVr_RTSSM:		       /* response TSSM data */
    case EVr_WTM:
	if (EVr_VALID_PID (pid)) {
	    // UDIG tmp remove comments when pattern allocater is done
	    /*

	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_TSSM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_TSSM, PatternManagement::GetPidType (pid));
	    */
	}
	break;

    case EVr_PSEL:		       /* pattern select data */
    case EVr_EMM:		       /* Error mask memory */
	if (EVr_VALID_PID (pid)) {
	    // UDIG tmp remove comments when pattern allocater is done
	    /*

	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == EVr_WCM),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			EVr_WCM, PatternManagement::GetPidType (pid));
	    */
	}
	break;
    case EVr_DIAG_REGSEND:             /* RegSend memory */
	if (EVr_VALID_PID (pid)) {
	    // UDIG tmp remove comments when pattern allocater is done
	    /*
	    EV_ASSERT2 ((PatternManagement::GetPidType (pid) == mem_type),
			"Wrong pattern type in ev_PT_load_flat() - expect %d - got %d",
			PatternManagement::GetPidType (pid), mem_type);
	    */
	}
	ev_PT_flat_words (pid, mem_type, offset, vec_count, vectors, v_size, super, exec_mode);
        break;
    default:
	break;
    }

    RTTS_TRACE0 (EV_PT_LOAD_FLAT, "ev_PT_load_flat complete");
}








