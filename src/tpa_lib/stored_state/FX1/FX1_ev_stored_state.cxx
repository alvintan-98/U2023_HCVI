#include <string.h>

#ifndef RTTS_STUBS_H
#include <rtts_stubs.h>
#endif

#ifndef PATTERN_LOAD_H
#endif

#ifndef EV_STORED_STATE_H
#endif

#ifndef FX1_EV_STORED_STATE_H
#include <FX1_ev_stored_state.h>
#endif

#ifndef ev_GetTime_hxx
#endif

#include <tpa_test_context.h>

/* ***************************************************************************** */

void ev_StoredState::
WriteDigSS (reg_names reg, int32 instance, unsigned32 data)
{
    if (DigSS == NULL){
	DigSS = new ev_FX1_DPM_SS;
    }
    DigSS -> Write (reg, instance, data);
}

/* ***************************************************************************** */

// Stored States for the FX1 utilize new hardware that reads stored state data from/to DPM memory
// and writes the data to/from the hardware registers via holding registers in the BIBB. Unlike
// VX4 where the transfer was controlled by the software, on FX1 transfer is constrolled by the
// State Machine running inside the BIBB.
//
// Unlike previous stored state software, the DPM stored state data are not organized as an address/data
// pairs in DPM memory. Instead, only the data are stored in DPM and the register names for the data are
// in fixed order (coded by BIBB). Software provides a list of timesets to be saved/restored and
// DPM address. It is important to maintain the same timeset list for both Save/Restore to function
// correctly. This list is stored as part of StoredState object.
//
//----------------------------------------------------------------------------------------------------
//
// ParseArray Generalized Format
//
//
//    +-------------------------+
//    | FATSPTR - TS: 0         |    Only Timesets and TG's with programmed data are entered
//    +-------------------------+    into the ParseArray
//    | TGD1 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD2 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD3 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD4 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD12EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGD34EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGR1 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR2 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR3 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR4 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGR12EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGR34EV - TS: 0, CH: 0  |
//    +-------------------------+
//    | TGD1 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD2 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD3 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD4 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGD12EV - TS: 0, CH: 1  |
//    +-------------------------+
//    | TGD34EV - TS: 0, CH: 1  |
//    +-------------------------+
//    | TGR1 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR2 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR3 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR4 - TS: 0, CH: 1     |
//    +-------------------------+
//    | TGR12EV - TS: 0, CH: 1  |
//    +-------------------------+
//    | TGR34EV - TS: 0, CH: 1  |
//    +-------------------------+
//    |        -----            |
//    +-------------------------+
//    | FATSPTR - TS: 1         |
//    +-------------------------+
//    | TGD1 - TS: 0, CH: 0     |
//    +-------------------------+
//    | TGD2 - TS: 0, CH: 0     |
//    +-------------------------+
//    |        -----            |
//    +-------------------------+
//    |
//    +-------------------------+
//    |
//    +----------
//

const int NUM_SS_TIMESET_REG = 12;
// The number of storage words is divided by 3 (DPM regs: SQSA, SQSO, SQCN)
#define NUM_DPM_VECTORS_FOR_HW_SS(NUM_TS_USED) (((((NUM_TS_USED) * (NUM_SS_TIMESET_REG * PINS_PER_PATI)) + 2) / 3) * 4);

ev_DigSS_Cache *ev_FX1_DPM_SS::Cache = NULL;
VIntArray ev_FX1_DPM_SS::HwTimingSSPatId (-1, 32, 32);	// Contents are PatId, Index by FlowNodeId
int32 ev_FX1_DPM_SS::LastHwTimingSSPatAddress = -1;

/* ***************************************************************************** */

ev_FX1_DPM_SS::
ev_FX1_DPM_SS () :
    ev_Digital_SS (),
    DPM_Pid (-1),
    DPMLoadAddr (-1),
    SoftwareSS (NULL),
    NumSoftwareSSPairs (0)
{
    if (ValidCache ()) {	// Clear the global cache for current StoreState object
	Cache -> Init ();
    }
    memset (CHPatGenTSEnables, 0, sizeof (CHPatGenTSEnables));
    memset (CTPatGenTSEnables, 0, sizeof (CTPatGenTSEnables));
}

/* ***************************************************************************** */

ev_FX1_DPM_SS::
~ev_FX1_DPM_SS ()
{
    /* Delete the DPM memory allocated */
    if (DPM_Pid > 0) {
	ev_FX1_DPM_SS::ClearHwTimingSSPatId (DPM_Pid);
        ev_PT_dealloc (DPM_Pid);
	DPM_Pid = -1;
	DPMLoadAddr = -1;
    }
    if (SoftwareSS != NULL) {
        delete []SoftwareSS;
	NumSoftwareSSPairs = 0;
    }
}

/* ***************************************************************************** */

boolean ev_FX1_DPM_SS::
Write (reg_names reg, int32 t_pin, unsigned32 data)
{
    if (ValidCache (TRUE)) {
	return (Cache -> Write (reg, t_pin, data));
    }
    return FALSE;
}

/* ***************************************************************************** */

void ev_FX1_DPM_SS::
Open ()
{
    // Nothing to do at present
}

/* ***************************************************************************** */

boolean ev_FX1_DPM_SS::
Close ()
{
    if (ValidCache ()) {
        if (TR_DEBUG (EV_STORED_STATE, BIT_18, 0)) {
	    Cache -> Dump (stderr);      // Dump TimeSet Data Array
	}
	// Process the data in the TimeSet data array to produce the ParseArray
        int array_size = 0;
	ev_AddrDataFlags *ptr = Cache -> Parse (array_size);
	int num_entries = array_size;	/* num_entries is the number of addr/data pairs */
	if (num_entries > 0) {
	    // calculate amount of DPM memory required
	    int dpm_size = CalcDPMSize (ptr, num_entries);
	    if (TR_DEBUG (EV_STORED_STATE, BIT_18, 0)) {
		Verify ();  // Display the CHPatGenTSEnables, CTPatGenTSEnables
	    }
	    // Deallocate the previously allocated pattern (if any)
	    if (DPM_Pid > 0) {
		ev_FX1_DPM_SS::ClearHwTimingSSPatId (DPM_Pid);
		ev_PT_dealloc (DPM_Pid);
		DPM_Pid = -1;
		DPMLoadAddr = -1;
	    }

	    ev_VX6_DigSS_Cache *FX1_Cache = (ev_VX6_DigSS_Cache *) Cache;
	    if (FX1_Cache -> IsEMRUsed ()) {
		DPM_Pid = EVe_PT_MEM_FULL;	// Flow nodes which use EMR are forced to Software Stored State
	    }
	    if (TR_DEBUG (EV_STORED_STATE, BIT_26, FALSE)) {
		DPM_Pid = EVe_PT_MEM_FULL;	// Force the switch to Software Stored State
	    }

	    boolean NewPatternAllocated = FALSE;
	    // allocate the stored state memory in DPM
	    if (DPM_Pid != EVe_PT_MEM_FULL) {
		int current_flow_node_id = -1;
		if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) {
		    current_flow_node_id = Current_SS_Open -> GetFlowNodeID ();
		    if (current_flow_node_id > 0) {	// Valid FlowNodeIds starts at 1
			DPM_Pid = ev_FX1_DPM_SS::GetHwTimingSSPatId (current_flow_node_id);
		    }
		}
		if (DPM_Pid != -1) {
		    // Ensure the DPM_Pid is of the same size as current dpm_size
		    int current_pid_size = PatternManagement::GetPidSize (DPM_Pid);
		    if (current_pid_size != dpm_size) {
			DPM_Pid = -1;	// Allocate a new one
		    }
		}
		if (DPM_Pid == -1) {
		    NewPatternAllocated = TRUE;
		    DPM_Pid = ev_PT_alloc (EVr_PT_INVALID_VSEGID, EVr_SEQ_TABLE, dpm_size, EVr_PT_NO_PMID, EVr_LOAD_NONE, EVP_END_EXECUTE_MODE);
		    if ((DPM_Pid != EVe_PT_MEM_FULL) && (current_flow_node_id > 0)) {	// Valid FlowNodeIds starts at 1
			ev_FX1_DPM_SS::SetHwTimingSSPatId (current_flow_node_id, DPM_Pid);
		    }
		}
	    }
	    // Need to switch OFF the Stored State, so as any write done here (LoadHW ()) to initiate
	    // the Hardware Stored State does not get stored as part of Stored State object
	    bool switch_back_to_ss = false;
	    if (evInStoredState () == TRUE) {
		switch_back_to_ss = true;
		ev_SwitchToNormal ();	// switch to Normal mode (Non Stored State)
	    } // if (evInStoredState () == TRUE)
	    if (DPM_Pid != EVe_PT_MEM_FULL) {
		DPMLoadAddr = PatternManagement::GetPidAddr (DPM_Pid);
		if (NewPatternAllocated == TRUE) {
		    LoadHW (ptr, array_size, num_entries, DPM_SS_LOAD_FROM_HW);
		}
		else {
		    if (DPMLoadAddr == ev_FX1_DPM_SS::GetHwTimingSSPatAddress ()) {
			LoadHW (ptr, array_size, num_entries, DPM_SS_LOAD_FROM_HW);
		    }
		    else {
			// Overwrite current Stored State at previously allocated DPM pattern (from Cache)
			LoadHW (ptr, array_size, num_entries, DPM_SS_LOAD_FROM_CACHE);
		    }
		}
	    }
	    else {	/* Out of DPM SS Memory, must use SoftwareSS */
	        DPM_Pid = -1;	// invalid pid
	        if (SoftwareSS != NULL) {
		    delete []SoftwareSS;
		    NumSoftwareSSPairs = 0;
		}
		NumSoftwareSSPairs = CalcSoftwareUsage (ptr, num_entries);
		SoftwareSS = new unsigned32 [NumSoftwareSSPairs * 2];	// Allocate memory for storing Addr/Data pairs
		if (SoftwareSS != NULL) {
		    LoadHW (ptr, array_size, num_entries, DPM_SS_USE_SW_SS);
		}
	    }
	    if (switch_back_to_ss == true) {
		ev_SwitchToSS ();	// Switch back to Stored State
	    } // if (switch_back_to_ss == true)
	}
	return TRUE;
    }
    return FALSE;
}

/* ***************************************************************************** */

int ev_FX1_DPM_SS::
CalcSoftwareUsage (ev_AddrDataFlags *ptr, int array_size)
{
    if (ptr == NULL) {
	return 0;
    }
    int num_entries = array_size;
    boolean allpin_state = FALSE;
    for (int ii = 0; ii < array_size; ii++) {
	if (ptr[ii].Flags & EV_DIGSS_ALLPIN) {
	    if (allpin_state == FALSE) {	/* Need to add allpin write on */
		num_entries++;
		allpin_state = TRUE;
	    }
	}
	else if (!(ptr[ii].Flags & EV_DIGSS_ALLPIN)) {
	    if (allpin_state == TRUE) {		/* Need to add allpin write off */
		num_entries++;
		allpin_state = FALSE;
	    }
	}
	if (((ii + 1) == array_size) && (allpin_state == TRUE)) {
	    num_entries++;
	}
    }
    return num_entries;
}

/* ***************************************************************************** */

int ev_FX1_DPM_SS::
CalcDPMSize (ev_AddrDataFlags *parse_array, int num_entries)
{
    int parse_index = 0;  // Index into the ParseArray
    int num_ts_used = 0;

    bool has_msd = false;
    int t_pin;
    TPAChannelIterator Loop (cxt->init_dcl_pins, TRUE);
    while ((t_pin = Loop.Next()) != TR_NULL_PIN) {
        if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS) && (evReg.Read(TGMODE, t_pin) & 0x8000)) {
            has_msd = true;
            break; 
        }
    }

    // reset the CHPatGenTSEnables and CTPatGenTSEnables, before filling them
    memset (CHPatGenTSEnables, 0, sizeof (CHPatGenTSEnables));
    memset (CTPatGenTSEnables, 0, sizeof (CTPatGenTSEnables));
    while (num_entries > 0) {
        // first get the time set associated with the pointer register
        if (parse_array[parse_index].Addr == FATSPTR) {
	    // get the timeset
	    int ts = parse_array[parse_index].Data & 0x7F;
	    if (IsCHPatGenTSEnable (ts) == FALSE) {
		SetCHPatGenTSEnable (ts);
                if (ts >= num_ts_used)
		    num_ts_used++;
		// The hardware chaching machine must include all physical timesets. Since bits 5 and 6 are
		// swapped in MSD mode, if any pins are in MSD we need to also cache
                if (has_msd && (ts >= 32) && (ts < 96)) {
                    int internal_ts = (ts < 64) ? ts + 32 : ts - 32;
                    if (IsCHPatGenTSEnable (internal_ts) == FALSE) {
                        SetCHPatGenTSEnable (internal_ts);
                        if (internal_ts >= num_ts_used)
                            num_ts_used = (internal_ts + 1);
                    }
                }
	    }
	}
	parse_index++;
	num_entries--;
    }
    // number of DPM vectors needed for stored states
    int DPM_size = NUM_DPM_VECTORS_FOR_HW_SS(num_ts_used);
    return (DPM_size);
}

/* ***************************************************************************** */

boolean ev_FX1_DPM_SS::
ValidCache (boolean create)
{
    if (Cache != NULL) {
	return TRUE;
    }
    else if (create) {
	Cache = new ev_VX6_DigSS_Cache;
	return (Cache != NULL);
    }
    return FALSE;
}

/* ***************************************************************************** */

extern unsigned32 ev_GetRegAddress (reg_names reg_name, int instance);
extern void SaveRestoreSQSTPerSegment (boolean SaveOrRestore);	// Defined in $ms/hw_primitives/tpa_primitives/FX1/FX1_hwp.cxx

reg_names CHPatGenTSEnableRegs[NUM_CH_PATGEN_ENABLES] = {
    SSCHTSA1,
    SSCHTSA2,
    SSCHTSA3,
    SSCHTSA4
};

reg_names CTPatGenTSEnableRegs[NUM_CT_PATGEN_ENABLES] = {
    SSCTTSA1,
    SSCTTSA2,
    SSCTTSA3,
    SSCTTSA4
};

extern const unsigned32 EV_DIGSS_DEF_VALUE;	// Defined in ev_stored_stage.cxx
const int EV_HWSS_NUM_DESTINATION_REGS = 3;
const int EV_HWSS_NUM_DPM_ROWS_PER_TS = ((NUM_SS_TIMESET_REG * PINS_PER_PATI) + 2) / 3;
const int EV_HWSS_NUM_DPM_MEMORY_PER_ROW = 4;
const int EV_HWSS_NUM_DPM_MEMORY_PER_TS = EV_HWSS_NUM_DPM_ROWS_PER_TS * EV_HWSS_NUM_DPM_MEMORY_PER_ROW;

reg_names CHPatGenDestinationReg [EV_HWSS_NUM_DESTINATION_REGS] = {
    _SQSA4, _SQSO4, _SQCN4
};

struct FX1_HW_Timing_SS_DPM_ROW {
    int       Mod4TCh [EV_HWSS_NUM_DESTINATION_REGS];
    reg_names Regs    [EV_HWSS_NUM_DESTINATION_REGS];
};
/* ************************************************************************************************ */
/* This is used for a temporarily work around for a FX2 pincard BIBB problem.                       */ 
/* It forces the wait of 2ms after the stored state feature being utilized.                         */
/* The work around will only be invoked whenever the environment variable FX2_SS_WORKAROUND is set. */

static int evFX2SSWorkAround = -1;

inline boolean evFX2_SSWA()
{
    if (evFX2SSWorkAround < 0) {
        if (getenv("FX2_SS_WORKAROUND") != NULL)
            evFX2SSWorkAround = 1;
        else
            evFX2SSWorkAround = 0;
    }
    return (evFX2SSWorkAround == 0) ? false : true;
}



FX1_HW_Timing_SS_DPM_ROW CHPatGenRegisterRows [EV_HWSS_NUM_DPM_ROWS_PER_TS] = {
                                                    //      _SQSA4         _SQSO4        _SQCN4
                                                    // ------------  ------------  ------------
    {{ 0, 0, 0 }, {    TGD1,    TGD2,    TGD3 }},   //      TGD1-P0       TGD2-P0       TGD3-P0
    {{ 0, 1, 1 }, {    TGD4,    TGD1,    TGD2 }},   //      TGD4-P0       TGD1-P1       TGD2-P1
    {{ 1, 1, 2 }, {    TGD3,    TGD4,    TGD1 }},   //      TGD3-P1       TGD4-P1       TGD1-P2
    {{ 2, 2, 2 }, {    TGD2,    TGD3,    TGD4 }},   //      TGD2-P2       TGD3-P2       TGD4-P2
    {{ 3, 3, 3 }, {    TGD1,    TGD2,    TGD3 }},   //      TGD1-P3       TGD2-P3       TGD3-P3
    {{ 3, 0, 0 }, {    TGD4,    TGR1,    TGR2 }},   //      TGD4-P3       TGR1-P0       TGR2-P0
    {{ 0, 0, 1 }, {    TGR3,    TGR4,    TGR1 }},   //      TGR3-P0       TGR4-P0       TGR1-P1
    {{ 1, 1, 1 }, {    TGR2,    TGR3,    TGR4 }},   //      TGR2-P1       TGR3-P1       TGR4-P1
    {{ 2, 2, 2 }, {    TGR1,    TGR2,    TGR3 }},   //      TGR1-P2       TGR2-P2       TGR3-P2
    {{ 2, 3, 3 }, {    TGR4,    TGR1,    TGR2 }},   //      TGR4-P2       TGR1-P3       TGR2-P3
    {{ 3, 3, 0 }, {    TGR3,    TGR4, TGD12EV }},   //      TGR3-P3       TGR4-P3    TGD12EV-P0
    {{ 0, 0, 0 }, { TGR12EV, TGD34EV, TGR34EV }},   //   TGR12EV-P0    TGD34EV-P0    TGR34EV-P0
    {{ 1, 1, 1 }, { TGD12EV, TGR12EV, TGD34EV }},   //   TGD12EV-P1    TGR12EV-P1    TGD34EV-P1
    {{ 1, 2, 2 }, { TGR34EV, TGD12EV, TGR12EV }},   //   TGR34EV-P1    TGD12EV-P2    TGR12EV-P2
    {{ 2, 2, 3 }, { TGD34EV, TGR34EV, TGD12EV }},   //   TGD34EV-P2    TGR34EV-P2    TGD12EV-P3
    {{ 3, 3, 3 }, { TGR12EV, TGD34EV, TGR34EV }}    //   TGR12EV-P3    TGD34EV-P3    TGR34EV-P3
};

void ev_FX1_DPM_SS::
LoadHW (ev_AddrDataFlags *ptr, int array_size, int /* num_entries */, ev_DPM_SS_Load hw_load_mode)
{
    if (hw_load_mode == DPM_SS_USE_SW_SS) {		// DPM memory was not available for Stored States
	TR_DEBUG3 (EV_STORED_STATE, BIT_18, 0, "ev_FX1_DPM_SS::LoadHW SoftwareSS = %d (0x%08x), array_size = %d", SoftwareSS, SoftwareSS, array_size);
	if (SoftwareSS != NULL) {
	    // Support for doing profile of CPM overlay
	    volatile double start_time;
	    if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
		start_time = ev_GetTime ();
	    }
	    unsigned32 *ssmem = SoftwareSS;
	    unsigned32 addr_offset = 0;
	    addr_offset = (unsigned32) ev_TPAT_Register_Pointer;	/* Need to compensate for physical address */
	    for (int ii = 0; ii < array_size; ii++) {
		// FATSPTR entries are always "all-pin-write"
		if (ptr[ii].Addr == FATSPTR) { 
		    /* add allpin write on */
		    *ssmem++ = ev_GetRegAddress (CBALL, 0) + addr_offset;
		    *ssmem++ = 0x3;
		    /* write FATSPTR */
		    unsigned32 reg_addr = ev_GetRegAddress (FATSPTR, 0); 
		    *ssmem++ = reg_addr + addr_offset;
		    *ssmem++ = ptr[ii].Data;
		    /* add allpin write off */
		    *ssmem++ = ev_GetRegAddress (CBALL, 0) + addr_offset;
		    *ssmem++ = 0x2;
		}
		else {
		    // timeset data are reg_name, data and TS number + channel
		    unsigned32 reg_addr = ev_GetRegAddress ((reg_names) ptr[ii].Addr, ptr[ii].Flags & 0xFFFF); 
		    *ssmem++ = reg_addr + addr_offset;
		    *ssmem++ = ptr[ii].Data;
		}
	    }
	    if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
		volatile double end_time = ev_GetTime ();
		fprintf (stderr, "ev_FX1_DPM_SS::LoadHW (DPM_SS_USE_SW_SS), (end_time - start_time) = %sS, start_time = %f, end_time = %f\n",
			 EV_NS (feng (end_time - start_time)), start_time, end_time);
	    }
	}
    } else if (hw_load_mode == DPM_SS_LOAD_FROM_HW) {	// store data in DPM stored state memory directly from hardware
	TR_DEBUG2 (EV_STORED_STATE, BIT_18, 0, "ev_FX1_DPM_SS::LoadHW DPMLoadAddr = %d (0x%08x)", DPMLoadAddr, DPMLoadAddr);
	if (DPMLoadAddr != -1) {	// do the hardware stored state processing for valid dpm address
	    // Support for doing profile of CPM overlay
	    volatile double start_time;
	    if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
		start_time = ev_GetTime ();
	    }
	    // This section is used to load timing to DPM.
	    // need to save the SQST register since it is incremented when autoincrementing
	    SaveRestoreSQSTPerSegment (0);	// 0 = Save
	    for (int ii = 0; ii < NUM_CH_PATGEN_ENABLES; ii++) {
		evReg.Write (CHPatGenTSEnableRegs[ii], 0, CHPatGenTSEnables[ii]);	// Program the TimeSet Enable setting for CH PATGEN

	    }
	    for (int jj = 0; jj < NUM_CT_PATGEN_ENABLES; jj++) {
		evReg.Write (CTPatGenTSEnableRegs[jj], 0, CTPatGenTSEnables[jj]);	// Program the TimeSet Enable setting for CT PATGEN
	    }
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);	// Disable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    evReg.Write (DPASTR, 0, DPMLoadAddr);	// Set the DPM address, where to save the TimeSet data
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);	// Enable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    evReg.Write (CBALL, 0, 0x3);		// Set "all-pin" mode
	    evReg.Write (PEBIBBMD, 0, 0x00000130);	// Start the Stored State Save (to DPM memory) state machine
	    // Poll the status until overlay is done or a timeout (200ms) happens.
	    // The actual time should be less than 40mS (max for 128 TS overlay), but as not sure how the
	    // ev_GetTime () function will be ported to Windows, so giving it some slack.
	    double timeout_time = ev_GetTime () + 200e-3;
	    // Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
 	    while (((evReg.Read (PEBIBBMD, 0) & EVr_PEBIBBMD_MODE_MASK) != EVr_PEBIBBMD_MODE_NON_BUSY_DONE) || (evFX2_SSWA() ? (ev_GetTime () < timeout_time) : false)) {	// Has Mode been reset to 0
		if (ev_GetTime () > timeout_time) {
		    TR_DEBUG0 (EV_PT_ALLOC, BIT_26, FALSE, "Inside ev_FX1_DPM_SS::LoadHW (DPM_SS_LOAD_FROM_HW) timeout happened!!");
		    break;	// out of while loop (timeout happened!!)
		}
	    }
	    evReg.Write (CBALL, 0, 2);		// Reset "all pin" mode
	    // restore SQST register with saved value;
	    SaveRestoreSQSTPerSegment (1);	// 1 = Restore
	    ev_FX1_DPM_SS::SetHwTimingSSPatAddress (DPMLoadAddr);	// Save the DPMLoadAddr of the HW Timing SS last executed/loaded
	    if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
		volatile double end_time = ev_GetTime ();
		fprintf (stderr, "ev_FX1_DPM_SS::LoadHW (DPM_SS_LOAD_FROM_HW), (end_time - start_time) = %sS, start_time = %f, end_time = %f\n",
			 EV_NS (feng (end_time - start_time)), start_time, end_time);
	    }
	}
    } else if (hw_load_mode == DPM_SS_LOAD_FROM_CACHE) {	// store data in DPM stored state memory directly from cache
	TR_DEBUG2 (EV_STORED_STATE, BIT_18, 0, "ev_FX1_DPM_SS::LoadHW (From Cache) DPMLoadAddr = %d (0x%08x)", DPMLoadAddr, DPMLoadAddr);
	if ((DPMLoadAddr != -1) && (Cache != NULL)) {	// do the LoadFromCache stored state processing for valid dpm address
	    // Support for doing profile of CPM overlay
	    volatile double start_time;
	    if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
		start_time = ev_GetTime ();
	    }
	    int num_ts_loaded = 0;
	    ev_VX6_DigSS_Cache *FX1_Cache = (ev_VX6_DigSS_Cache *) Cache;
	    for (int ts = 0; ts < TOTAL_WAVEFORM_SETS; ts++) {
		if (FX1_Cache -> GetNumEntries (ts) > 0) {
		    int current_ts_dpm_address = DPMLoadAddr + (EV_HWSS_NUM_DPM_MEMORY_PER_TS * num_ts_loaded);
		    for (int row = 0; row < EV_HWSS_NUM_DPM_ROWS_PER_TS; row++) {
			// Start loading current ts from current_ts_dpm_address to current_ts_dpm_address+63
			evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);	// Disable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
			evReg.Write (DPASTR, 0, (current_ts_dpm_address + row * EV_HWSS_NUM_DPM_MEMORY_PER_ROW));	// Set the DPM address, where to save the TimeSet data
			evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);	// Enable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
			for (int tch = 0; tch < MAX_TESTER_PINS; tch++) {
			    if (FX1_Cache -> IsTGTChUsed (tch) == TRUE) {
				for (int col = 0; col < EV_HWSS_NUM_DESTINATION_REGS; col++) {
				    if (CHPatGenRegisterRows[row].Mod4TCh[col] == (tch & 0x3)) {
					int tg_data = FX1_Cache -> GetTGData (tch, ts, CHPatGenRegisterRows[row].Regs[col], TRUE);
					if (tg_data != EV_DIGSS_DEF_VALUE) {
					    // Write the data to correponding destination register
					    evReg.Write (CHPatGenDestinationReg[col], tch, tg_data);
					}
				    }
				}
			    }
			}
		    }
		    num_ts_loaded++;
		}
	    }
	    ev_FX1_DPM_SS::SetHwTimingSSPatAddress (DPMLoadAddr);	// Save the DPMLoadAddr of the HW Timing SS last executed/loaded
	    if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
		volatile double end_time = ev_GetTime ();
		fprintf (stderr, "ev_FX1_DPM_SS::LoadHW (DPM_SS_LOAD_FROM_CACHE), (end_time - start_time) = %sS, start_time = %f, end_time = %f\n",
			 EV_NS (feng (end_time - start_time)), start_time, end_time);
	    }
	}
    }
}

/* ***************************************************************************** */

void ev_FX1_DPM_SS::
Execute ()
{
    if (DPMLoadAddr != -1) {	// do the hardware stored state processing for valid dpm address
	TR_DEBUG2 (EV_STORED_STATE, BIT_18, 0, "ev_FX1_DPM_SS::Execute DPMLoadAddr = %d (0x%08x)", DPMLoadAddr, DPMLoadAddr);
	// Support for doing profile of CPM overlay
	volatile double start_time;
	if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
	    start_time = ev_GetTime ();
	}
	if (TR_DEBUG (EV_STORED_STATE, BIT_18, 0)) {
	    Verify ();  // Display the CHPatGenTSEnables, CTPatGenTSEnables
	}
	// need to save the SQST register since it is incremented when autoincrementing
	SaveRestoreSQSTPerSegment (0);	// 0 = Save
	for (int ii = 0; ii < NUM_CH_PATGEN_ENABLES; ii++) {
	    evReg.Write (CHPatGenTSEnableRegs[ii], 0, CHPatGenTSEnables[ii]);	// Program the TimeSet Enable setting for CH PATGEN

	}
	for (int jj = 0; jj < NUM_CT_PATGEN_ENABLES; jj++) {
	    evReg.Write (CTPatGenTSEnableRegs[jj], 0, CTPatGenTSEnables[jj]);	// Program the TimeSet Enable setting for CT PATGEN
	}
	evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);	// Disable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	evReg.Write (DPASTR, 0, DPMLoadAddr);	// Set the DPM address, where to save the TimeSet data
	evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);	// Enable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	evReg.Write (CBALL, 0, 0x3);		// Set "all-pin" mode
	evReg.Write (PEBIBBMD, 0, 0x00000140);	// Start the Stored State Restore (from DPM memory) state machine
	// Poll the status until overlay is done or a timeout (200ms) happens.
	// The actual time should be less than 40mS (max for 128 TS overlay), but as not sure how the
	// ev_GetTime () function will be ported to Windows, so giving it some slack.
	double timeout_time = ev_GetTime () + 200e-3;
	// Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
	while (((evReg.Read (PEBIBBMD, 0) & EVr_PEBIBBMD_MODE_MASK) != EVr_PEBIBBMD_MODE_NON_BUSY_DONE) || (evFX2_SSWA() ? (ev_GetTime () < timeout_time) : false)) {	// Has Mode been reset to 0
	    if (ev_GetTime () > timeout_time) {
		TR_DEBUG0 (EV_PT_ALLOC, BIT_26, FALSE, "Inside ev_FX1_DPM_SS::Execute (DPM_SS_LOAD_FROM_HW) timeout happened!!");
		break;	// out of while loop (timeout happened!!)
	    }
	}
	evReg.Write (CBALL, 0, 2);		// Reset "all pin" mode
	// restore SQST register with saved value;
	SaveRestoreSQSTPerSegment (1);	// 1 = Restore
	ev_FX1_DPM_SS::SetHwTimingSSPatAddress (DPMLoadAddr);	// Save the DPMLoadAddr of the HW Timing SS last executed/loaded
	if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
	    volatile double end_time = ev_GetTime ();
	    fprintf (stderr, "ev_FX1_DPM_SS::Execute (DPM_SS_LOAD_FROM_HW), (end_time - start_time) = %sS, start_time = %f, end_time = %f\n",
		     EV_NS (feng (end_time - start_time)), start_time, end_time);
	}
    }
    else if (SoftwareSS != NULL) {
	TR_DEBUG3 (EV_STORED_STATE, BIT_18, 0, "ev_FX1_DPM_SS::Execute SoftwareSS = %d (0x%08x), NumSoftwareSSPairs = %d", SoftwareSS, SoftwareSS, NumSoftwareSSPairs);
	// Support for doing profile of CPM overlay
	volatile double start_time;
	if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
	    start_time = ev_GetTime ();
	}
#if 1		/* only for real TPA stuff */
	for (int ii = 0; ii < NumSoftwareSSPairs; ii++) {
	    EVr_PT_WRITE (FIRST_REG, 0, SoftwareSS[ii * 2], SoftwareSS[(ii * 2) + 1]);
	}
#endif
	if (TR_DEBUG (EV_STORED_STATE, BIT_27, FALSE)) {
	    volatile double end_time = ev_GetTime ();
	    fprintf (stderr, "ev_FX1_DPM_SS::Execute (DPM_SS_USE_SW_SS), (end_time - start_time) = %sS, start_time = %f, end_time = %f\n",
		     EV_NS (feng (end_time - start_time)), start_time, end_time);
	}
    }
}

/* ***************************************************************************** */

void ev_FX1_DPM_SS::
SetCHPatGenTSEnable (int ts)
{
    if ((ts >=0) && (ts < TOTAL_WAVEFORM_SETS)) {
	int PatGenTSEnableIndex = ts / NUM_BITS_PER_VARIABLE;
	unsigned32 PatGenTSEnableBit = 0x1 << (ts % NUM_BITS_PER_VARIABLE);
	CHPatGenTSEnables[PatGenTSEnableIndex] |= PatGenTSEnableBit;
    }
}

/* ***************************************************************************** */

boolean ev_FX1_DPM_SS::
IsCHPatGenTSEnable (int ts) const
{
    boolean status = FALSE;
    if ((ts >=0) && (ts < TOTAL_WAVEFORM_SETS)) {
	int PatGenTSEnableIndex = ts / NUM_BITS_PER_VARIABLE;
	unsigned32 PatGenTSEnableBit = 0x1 << (ts % NUM_BITS_PER_VARIABLE);
	status = ((CHPatGenTSEnables[PatGenTSEnableIndex] & PatGenTSEnableBit) != 0) ? TRUE : FALSE;
    }
    return (status);
}

/* ***************************************************************************** */

void ev_FX1_DPM_SS::
Verify ()
{
    if (ValidCache ()) {
        // Dump out Stored State data list for DPM
	for (int ii = 0; ii < NUM_CH_PATGEN_ENABLES; ii++) {
	    fprintf (stderr, "CHPatGenTSEnables[%d] : 0x%08X\n", ii, CHPatGenTSEnables[ii]);

	}
	for (int jj = 0; jj < NUM_CT_PATGEN_ENABLES; jj++) {
	    fprintf (stderr, "CTPatGenTSEnables[%d] : 0x%08X\n", jj, CTPatGenTSEnables[jj]);
	}
    }
}

/* ***************************************************************************** */

int ev_FX1_DPM_SS::
GetHwTimingSSPatId (int flow_node_id)
{
    int return_pid = -1;
    if (flow_node_id > 0) {	// Valid FlowNodeIds starts at 1
	// Use the HwTimingSSPatId, if ForceCreateNewTimingSSPattern == FALSE
	if (ev_FX1_ForceCreateNewTimingSSPattern::GetForceCreateNewTimingSSPattern () == FALSE) {
	    return_pid = ev_FX1_DPM_SS::HwTimingSSPatId [flow_node_id];
	}
    }
    return (return_pid);
}

/* ***************************************************************************** */

void ev_FX1_DPM_SS::
SetHwTimingSSPatId (int flow_node_id, int dpm_pid)
{
    if (flow_node_id > 0) {	// Valid FlowNodeIds starts at 1
	// Save the dpm_pid, if ForceCreateNewTimingSSPattern == FALSE
	if (ev_FX1_ForceCreateNewTimingSSPattern::GetForceCreateNewTimingSSPattern () == FALSE) {
	    ev_FX1_DPM_SS::HwTimingSSPatId [flow_node_id] = dpm_pid;
	}
    }
}

/* ***************************************************************************** */

int ev_FX1_DPM_SS::
ClearHwTimingSSPatId (int dpm_pid)
{
    int index = ev_FX1_DPM_SS::HwTimingSSPatId.FindValue (dpm_pid);
    if (index != -1) {
	HwTimingSSPatId.Zap (index);	// Reset to default value
    }
    return (index);
}

/* ***************************************************************************** */

int ev_FX1_DPM_SS::
GetHwTimingSSPatAddress ()
{
    return (LastHwTimingSSPatAddress);
}

/* ***************************************************************************** */

void ev_FX1_DPM_SS::
SetHwTimingSSPatAddress (int32 dpm_pattern_addr)
{
    LastHwTimingSSPatAddress = dpm_pattern_addr;
}

/* ***************************************************************************** */

boolean ev_FX1_DPM_SS::
GenerateSoftwareTGStoredState (int NumWS, int /* NumTCh */)
{
    // Note: During the performance evaluation it was discovered that Software TG Stored State
    //       is better from Execution point of view only when NumTCh < 8. For most of the
    //       application that is not the case, hence logic does not look at NumTCh
    //       to determine whether to use S/W or H/W (using DPM memory) stored state.
    boolean sw_tg_ss = FALSE; // by default try to use H/W stored state
    // number of DPM vectors needed for stored states
    int DPM_size = NUM_DPM_VECTORS_FOR_HW_SS(NumWS);
    int largest_dpm_free_block_size = ev_PT_size (EVr_PT_INVALID_VSEGID, EVr_LARGEST_CONTIG, EVr_SEQ_TABLE, NULL, NULL);
    if (DPM_size > largest_dpm_free_block_size) {
	// If not enough DPM memory, use S/W stored state
	sw_tg_ss = TRUE;
    }
    if (TR_DEBUG (EV_STORED_STATE, BIT_26, FALSE)) {
	sw_tg_ss = TRUE;
    }
    return (sw_tg_ss);
}

/* ***************************************************************************** */
void ev_FX1_DPM_SS::
Dump (FILE *fp)
{
    fprintf (fp, "Begin Dump of ev_FX1_DPM_SS: DPM_Pid = %d, DPMLoadAddr = %d\n", DPM_Pid, DPMLoadAddr);
    Verify ();  // Display the CHPatGenTSEnables, CTPatGenTSEnables
    if (SoftwareSS != NULL) {
        fprintf (fp, "SoftwareSS = 0x%0*tX, Size = %d\n", int(sizeof(unsigned32*)<<1), (uintptr_t)SoftwareSS, (NumSoftwareSSPairs * 2));	// 32_to_64_porting
	for (int ii = 0; ii < NumSoftwareSSPairs; ii++) {
	    fprintf (fp, "0x%0*tX:A: 0x%08X\n", int(sizeof(unsigned32*)<<1), (uintptr_t)&SoftwareSS[ii * 2], SoftwareSS[ii * 2]);	        // 32_to_64_porting
	    fprintf (fp, "0x%0*tX:D: 0x%08X\n", int(sizeof(unsigned32*)<<1), (uintptr_t)&SoftwareSS[(ii * 2) + 1], SoftwareSS[(ii * 2) + 1]);	// 32_to_64_porting
	}
    }
    if (ValidCache ()) {
	Cache -> Dump (fp);
    }
    fprintf (fp, "End   Dump of ev_FX1_DPM_SS:\n");
}

/* ***************************************************************************** */

boolean ev_FX1_ForceCreateNewTimingSSPattern::ForceCreateNewTimingSSPattern = FALSE;

ev_FX1_ForceCreateNewTimingSSPattern::
ev_FX1_ForceCreateNewTimingSSPattern (boolean lForce)
{
    // Save the current setting of ForceCreateNewTimingSSPattern, before updating it
    CachedForceStatus = ForceCreateNewTimingSSPattern;
    ForceCreateNewTimingSSPattern = lForce;
}

/* ***************************************************************************** */

ev_FX1_ForceCreateNewTimingSSPattern::
~ev_FX1_ForceCreateNewTimingSSPattern ()
{
    // Restore the original setting of ForceCreateNewTimingSSPattern (when current object got constructed)
    ForceCreateNewTimingSSPattern = CachedForceStatus;
}

/* ***************************************************************************** */

boolean ev_FX1_ForceCreateNewTimingSSPattern::
GetForceCreateNewTimingSSPattern ()
{
    return ForceCreateNewTimingSSPattern;
}

/* ***************************************************************************** */
