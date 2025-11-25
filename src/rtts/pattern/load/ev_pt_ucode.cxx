/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_ucode_resolve.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
       06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)

   ***************************************************************************** */
#include "rtts_stubs.h"
#include "reg_exceptions.h"

#define EVr_CPA_PNTR_REG	IGSTART

#define EVr_FAST_WRITE(reg, instance, value)	(evReg.Write (reg, instance, (value)))

/* ***************************************************************************** */
/* Micromaster RTTS */
/* ***************************************************************************** */
void ev_PT_ucode_resolve (int32 vsegid, int32 pid, tr_int_array f_offs, int32 f_size, tr_int_array t_pids, int32 p_size, tr_int_array t_offs, int32 t_size)
{
    int32 ii, vector, cpm_data, dpm_data, d_code, t_pid_address;

    RTTS_TRACE8 (EV_PT_UCODE_RESOLVE, "ev_PT_ucode_resolve(%d, %d, 0x%X, %d, 0x%X, %d, 0x%X, %d)",
		 vsegid, pid, f_offs, f_size, t_pids, p_size, t_offs, t_size);

    EV_ASSERT1 (EVr_VALID_PID (pid), "Invalid PID (%d) passed to ev_PT_ucode_resolve()", pid);

    boolean lCalledFromOverlayRestore = FALSE;
    if ((p_size == -1) && (t_size == -1)) {
	// Called from restore of Overlay memory for a pattern
	// Update the UI references, stored for pid object
	lCalledFromOverlayRestore = TRUE;
    }
    else {
	EV_ASSERT2 ((f_size == p_size), "Different sized arrays passed to ev_PT_ucode_resolve() - %d & %d", f_size, p_size);
	EV_ASSERT2 ((f_size == t_size), "Different sized arrays passed to ev_PT_ucode_resolve() - %d & %d", f_size, t_size);
    }

    int ShiftValue = 0;

    if (PatternManagement::GetExecMode (pid) >= EVP_ExecuteDVM) {
	ShiftValue = 1;
    }
    int original_pat_start = PatternManagement::GetPidAddr (pid);
    int pat_start = original_pat_start >> ShiftValue;
    if (PatternManagement::GetPidType (pid) == EVr_APG) {
	// Not valid type in present system
    }
    else {
	if ((EVr_VALID_PID (pid)) &&

	    (lCalledFromOverlayRestore == FALSE) &&
	    (cxt -> GpidArray [pid] != 0)) {
	    /* its CPM pattern */
	    // Find lowest and highest vector address of current CPM pattern getting
	    // modified and mark that range of Oid's for recache.
	    int32 lower_addr = 0, upper_addr = 0;
	    boolean lFirst = TRUE;
	    for (ii = 0; ii < f_size; ii++) {

		vector = original_pat_start + ((f_offs[ii] & 0xFFFFFFF) << ShiftValue);
		if (lFirst == TRUE) {
		    lFirst = FALSE;
		    lower_addr = upper_addr = vector;
		}
		else {
		    if (vector < lower_addr) {
			lower_addr = vector;
		    }
		    if (vector > upper_addr) {
			upper_addr = vector;
		    }
		}
	    }
	    /* There exist at least one address referance */
	    if (lFirst == FALSE) {
		GpidObject::CacheOidForPostProcess (lower_addr, upper_addr - lower_addr + 1, pid, vsegid);
	    }
	}

	GpidObject *gpidPtr = NULL;
	if (lCalledFromOverlayRestore == FALSE) {
	    gpidPtr = (GpidObject *)GpidObject::GpidPtrArray()[cxt -> GpidArray [pid]];
	    if (gpidPtr != NULL) {
		gpidPtr -> ZapUIReferences ();
	    }
	}
	for (ii = 0; ii < f_size; ii++) {
	    EV_ASSERT2 (EVr_VALID_PID (t_pids[ii]),
		 "Invalid PID (%d) passed to ev_PT_ucode_resolve() - element %d", t_pids[ii], ii);
	    vector = pat_start + (f_offs[ii] & 0xFFFFFFF);
	    t_pid_address = PatternManagement::GetPidAddr (t_pids[ii]);

	    if (gpidPtr != NULL) {
		gpidPtr -> AddUIReference (f_offs[ii], t_pids[ii], t_offs[ii]);
	    }
	    cpm_data = (t_pid_address >> ShiftValue) + t_offs[ii];
	    dpm_data = t_pid_address + (t_offs[ii] << ShiftValue);
	    evReg.Write (EVr_CPA_PNTR_REG, 0, vector);
	    if (PatternManagement::GetPidType (t_pids[ii]) == EVr_CPM) {
		evReg.Write (IGDAT, 0, cpm_data);
	    }
	    else {

		int32 dpacm_vector = original_pat_start + ((f_offs[ii] & 0xFFFFFFF) << ShiftValue);
	        evReg.Write (CPMPTR, 0, dpacm_vector);
		d_code = evReg.Read (DPACM, 0);
		d_code &= 0xF0000000;
		if (d_code & EVr_LDA_CODE)
		    evReg.Write (DPACM, 0, dpm_data | d_code);

		// Under DVM mode, update both even as well as odd vectors (as both are loaded with same value)
		// (Note : Even used by tester, but HardwareTool uses the odd for display)
		if (ShiftValue == 1) {
		    evReg.Write (CPMPTR, 0, dpacm_vector + 1);
		    d_code = evReg.Read (DPACM, 0);
		    d_code &= 0xF0000000;
		    if (d_code & EVr_LDA_CODE)
			evReg.Write (DPACM, 0, dpm_data | d_code);
		}
	    }
	}
    }


    RTTS_TRACE0 (EV_PT_UCODE_RESOLVE, "ev_PT_ucode_resolve() complete");
}
