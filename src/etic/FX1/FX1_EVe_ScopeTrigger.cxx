/****************************************************************************
  
   Created:   Dinesh Kumar
   
   Module: VX6_EVe_ScopeTrigger.cxx

   Description:

   History:
    
******************************************************************************/
#include <etic/EVe_ScopeTrigger.hxx>
#include <FX1_tester_specific.hxx>
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "include/rtts_stubs.h"
#ifdef TPA
#include <tpa_context.h>
 
#define TG1HI_TG2ON   0x00250023  // TG1 to HIGH, TG2 to ON
#define TG1HI_TG2OFF  0x00240023  // TG1 to HIGH, TG2 to OFF
#define TG3TG4_NOACT  0x00200020  // TG3, TG4 to NoAction

#endif

#if defined (PHASE_EXEC_LIB)
#include <RunTimeData.hxx>
#endif

EVe_ScopeTrigger::
EVe_ScopeTrigger (evE_LoadPids *load_pids, 
		  int num_pids,
		  int t_pin, 
		  int trigger_offset,
		  tr_float_t phase_offset,
		  int vseg_id, 
		  const ev_MinorId& minor_id,
		  const char *file,
		  unsigned32 line)
  : EVe_BaseEtic (TPA_EticId, LocalEticName, file, line, minor_id),
    LoadPids (load_pids),
    NumPids (num_pids),
    TPin (t_pin),
    TriggerOffset (trigger_offset),
    PhaseOffset (phase_offset),
    TCSyncFlag (CLEAR),
    TPASyncFlag (CLEAR),
#if !TPA
    DisplayableSite (EV_CURTP -> GetDisplayableSite ()),
#else
    DisplayableSite (),
#endif
    NumPidsProcessed (0),
    VSegmentId (vseg_id)
{
    SetStatusBits (EVe_BaseEtic::InternalEtic);				/* Makes it work like an RTUS */
    
    /*
     * If users pick a tester channel other than the TSINT scope sync channel, need to zero out the pattern
     * memory except for the vector that the trigger is on. We figure out which patterns to zero out based
     * on the PIDs collected earlier in evE_StuffThreadPattern ().
     * If the scope sync channel is selected, the pattern should have already been loaded during
     * micro instruction load (this is a result of the need to handle the TR instruction).
     */
    int32 copy_size = NumPids > EVE_TC_TPA_BUFF_SIZE ? EVE_TC_TPA_BUFF_SIZE : NumPids;
    NumPidsProcessed = copy_size;
    /*
     * Copy the pids into the common buffer so that the TPA can see them.
     */
    memcpy (PidsToProcess, LoadPids, copy_size * sizeof (evE_LoadPids));

    COPY_ETIC_DATA(EVe_ScopeTrigger);

#if defined (PHASE_EXEC_LIB)

    // Find out if the segment object can support scope triggers
    //int32 tr_resource = -1;
    if (VSegmentId != EVr_PT_INVALID_VSEGID) {
	EV_SegmentObj *segobj = EV_CURTP -> Stage2 () -> GetSegmentObj (VSegmentId, TRUE); // get default segment
	/*if (segobj != NULL) {
	    tr_resource = segobj -> GetTRChan ();
	}*/
    }
    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
//     if (tr_resource == -1) {
//         EVO_PSeq *seq = ev_RunTime.GetPSeq (0);
// 	EVO_Thread *thread = NULL;
// 	if (seq != NULL) {
// 	    thread = seq -> GetThread (seq -> GetActiveThreadIndex ());
// 	}
// 	char buff1[BUFSIZ];
// 	char buff2[BUFSIZ];
// 	char buff3[BUFSIZ];
// 	sprintf (buff1, "Cannot add scope trigger to this segment of thread %s\n", 
// 		 (thread != NULL) ? EV_NS(thread->GetName()) : "NULL");
// 	sprintf (buff2, "This segment needs %d digital boards to support scope triggers.\n",
// 		 EVST_TRTrigBrd + 1);
// 	sprintf (buff3, "Scope trigger will not be loaded in the hardware.\n");
// 	tr_error_handler (ERR_ADVISORY, PATTERN_LV, ERR_TR, "ERROR_3_STR", 0, __FILE__, __LINE__, buff1, buff2, buff3); 
//     }
#endif
}


#if TPA

static int CPSyncAddr = -1;  // cache copy of CPSYNC address.
static int DPSyncAddr = -1;  // cache copy of DPSYNC address.

void EVe_ScopeTrigger::
Execute()
{
    int cpm_start = evReg.Read (IGSTART, 0);
    if (TPin != -1) {
	/*
	 * Set up low speed.
	 */
	evTestCh trig_pin = TPin;
	evWrite ((reg_names) EVp_TCHI, trig_pin, 3.5, 0);
	evWrite ((reg_names) EVp_TCLO, trig_pin, -0.5, 0);
	evWrite ((reg_names) EVp_VIL,  trig_pin, 0.0, 0);
	evWrite ((reg_names) EVp_VIH,  trig_pin, 3.0, 0);
	evWrite ((reg_names) EVp_VOL,  trig_pin, 0.0, 0);
	evWrite ((reg_names) EVp_VOH,  trig_pin, 0.0, 0);
	evWrite ((reg_names) EVp_IOH,  trig_pin, 2e-6, 0);
	evWrite ((reg_names) EVp_IOL,  trig_pin, 2e-6, 0);
	evWrite ((reg_names) EVp_VREF, trig_pin, 1.5, 0);

	evReg.Write (PEPINFUN, trig_pin, 0x30);				/* DCL relay on */
	evReg.Write (FAFMTMD, trig_pin, 0x230000);				/* Mask Fails */
	evReg.Write (VXSCMD, trig_pin, 0x400);				/* No Sync Clock */

	/*
	 * Users can specify an offset in time. Otherwise, the pulse will be generated at T0.
	 */
	tr_float_t offset_val = (PhaseOffset == TR_NO_FLOAT) ? 0.0 : PhaseOffset;
	if (offset_val < 0.0) {
	    offset_val = 0.0;
	}

	/*
	 * Set up the timeset ram. Only two timesets are needed for the data 0 and data 1.
	 */

	evReg.Write (FATSPTR, trig_pin, EVr_FATSPTR_WP);
	evWrite (FATG1_ON, trig_pin, offset_val);
	evWrite (FATG2_L, trig_pin, offset_val);

	evReg.Write (FATSPTR, trig_pin, 0x81);

	evWrite (FATG1_ON, trig_pin, offset_val);
	evWrite (FATG2_H, trig_pin, offset_val);		// NRZ 1 on the vector where trigger is set.

	/*
	 * Set up the trigger channel to be loaded.
	 */
	int tr_pin = (int) TCH (TPin);
	ev_PT_pins (FALSE, &tr_pin, 1, DisplayableSite);

	/*
	 * The TPA listens to the TC in terms of whether there are any more patterns to be loaded.
	 * See TriggerAfterHook ().
	 */
	while (TPASyncFlag != DONE) {
	    TPASyncFlag = CLEAR;
	    int num_pids = (NumPidsProcessed - 1) % EVE_TC_TPA_BUFF_SIZE;
	    for (int pid_idx = 0; pid_idx <= num_pids; pid_idx++) {

		int pid = PidsToProcess[pid_idx].Pids;
		ev_PT_patt_types patt_type = PidsToProcess[pid_idx].PatType;
		EVP_ExecutionMode patt_mode = PidsToProcess[pid_idx].PatMode;
		int remaining_vecs = PidsToProcess[pid_idx].NumVecs;
		int offset = 0;
		while (remaining_vecs > 0) {				// load zeroed vectors to buffer
		    int32 pat_buff[EVr_MAX_PATT_SECTOR];
		    (void) memset (pat_buff, (char) 0, EVr_MAX_PATT_SECTOR * sizeof (int));
		    int num_vecs = ((remaining_vecs < EVr_MAX_PATT_SECTOR) ? remaining_vecs : EVr_MAX_PATT_SECTOR);
		    /*
		     * Use the waveform select to load up the scope sync channel's pattern select.
		     */
		    if (patt_type == EVr_CPM) {
		        int32 tsint_num = 0;  // default tsint number
			(void) ev_PT_get_flat (TPA_0, FALSE, pid, EVr_WFSRC_SEL, offset, 
				num_vecs, (void *)pat_buff, EVr_MAX_PATT_SECTOR*sizeof(int), (int)patt_mode, tsint_num);
		    }

		    /* if TOGGLE, set alternating data pattern instead of all zeroes */
		    if (TriggerOffset == -2)
		        for (int buff_index = 0; buff_index < EVr_MAX_PATT_SECTOR; buff_index++)
			    pat_buff[buff_index] |= 0x01000100;

		    /*
		     * Load the initialized pattern data
		     */
		    ev_PT_load_flat (FALSE, pid, patt_type, offset, num_vecs, (void *)pat_buff, EVr_MAX_PATT_SECTOR * sizeof (int), (int)patt_mode, FALSE);
		    remaining_vecs -= EVr_MAX_PATT_SECTOR;
		    offset += EVr_MAX_PATT_SECTOR;
		}
		/*
		 * If not TOGGLE, put a 1 in the trigger vector (TRIGGER) or clear the previous trigger vector (CLEAR).
		 * Again, preserving the pattern select intention by reading the waveform select.
		 */
		if (TriggerOffset != -2) {
		    int trig_offset = PidsToProcess[pid_idx].TriggerOffsets;
		    if (trig_offset >= 0) {
		        int temp = 0;
			if (patt_type == EVr_CPM) {  // check for pattern select and modify accordingly
			    int32 tsint_num = 0;  // default tsint number
			    (void) ev_PT_get_flat (TPA_0, FALSE, pid, EVr_WFSRC_SEL, trig_offset, 1, (void *)&temp,
						   sizeof (int), (int)patt_mode, tsint_num);
			}

			if (TriggerOffset != -1)  // if not CLEAR, set trigger vector
			    temp |= 0x1 << (3 - trig_offset % 4) * 8;

			ev_PT_load_flat (FALSE, pid, patt_type, trig_offset, 1, (void *)&temp, sizeof (int), (int)patt_mode, FALSE);
		    }
		}
	    }
	    TCSyncFlag = READY;                                         // Tell TC to start processing the data.
	    while (TPASyncFlag == CLEAR) {                              // Wait for TC to process the data in the fifo
		TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_31, 0, "Blocked by TC");
		if (ev_tpa_pause_flag) {                                // Reset was hit
		    TR_DEBUG0 (EV_TEST_4GL_PATTERN, BIT_13, 0, "Reset was hit");
		    TPASyncFlag = CLEAR;
		    return;
		}
	    }
	}
    } else {
	/*
	 * No pattern loading is necessary, other than to erase the old trigger point and load in the new one.
	 * Scope sync channel pattern was loaded during micro instruction load.
	 */
	/*
	 * Set new trigger location. Old trigger position will be erased by writing a new value to CPMTRIG/DPMTRIG.
	 */

	int32 phys_addr = PatternManagement::GetPidAddr (PidsToProcess[0].Pids);
	int32 new_trigger_offset = (TriggerOffset >= 0) ? (PidsToProcess[0].TriggerOffsets + phys_addr) : TriggerOffset;
	EVP_ExecutionMode patt_mode = PidsToProcess[0].PatMode;

	// For FX1 program CTCCON for CPM patterns and DPREC for DPM Patterns.
	// Keep a cached copy of where the trigger is placed so the next time
	// we can delete the old trigger and program the new trigger.

	// Currently there isn't a way to program a delay of when the trigger comes
	// out.  There's chips on the FACB which allow for 5ns delay (programmable)
	// but it isn't implelented yet.  jcp 6-6-03
	// Temporary code - This need to be updated for FX1

	// Get the resource to connect to sync bus
	int32 tr_resource = -1;
	ev_SegmentTrigObj *seg_trig = cxt -> GetSegmentTrigObj (VSegmentId);  
	if (seg_trig != NULL) {
	    tr_resource = seg_trig -> GetTrigChan (EVST_TRTrigBrd);
	}

	int32 scope_sync_data;
	
	if (tr_resource != -1) {
	    unsigned32 cache_segen = evReg.Read (SEGEN, 0) & EVr_SEGEN_DATA_MASK;
	    evReg.Write (VSEGEN, 0, VSegmentId);
	    if (PidsToProcess[0].PatType == EVr_CPM) {
		if (CPSyncAddr >= 0) {					/* Remove old trigger value */
		    evReg.Write (CPMPTR, 0, CPSyncAddr);		// Setup memory pointer to start address.
		    scope_sync_data = evReg.Read (CTCCON, tr_resource);	// Read the old data in the start address area.
		    char *old_data = (char *) &scope_sync_data;
		    old_data[CPSyncAddr % 4] = 0x00;      /* reset to time set LTSA 0 */
		    evReg.Write (CTCCON, tr_resource, scope_sync_data);
		}
		CPSyncAddr = new_trigger_offset;
		if (CPSyncAddr >= 0) {
		    evReg.Write (CPMPTR, 0, CPSyncAddr);
		    scope_sync_data = evReg.Read (CTCCON, tr_resource);
		    char *old_data = (char *) &scope_sync_data;
		    if (patt_mode >= EVP_ExecuteDVM) { // TR goes on even vector
			CPSyncAddr &= ~1;
		    }
		    old_data[CPSyncAddr % 4] = 0x8;         /* set BIT_3 for trigger */
		    evReg.Write (CTCCON, tr_resource, scope_sync_data);
		}
	    }
	    else if (PidsToProcess[0].PatType == EVr_DPM){
		if (DPSyncAddr >= 0) {					/* Remove old trigger value */
		    evReg.Write (DPASTR, 0, DPSyncAddr);		// Setup memory pointer to start address.
		    scope_sync_data = evReg.Read (DPREC, tr_resource);	// Read the old data in the start address area.
		    char *old_data = (char *) &scope_sync_data;
		    old_data[DPSyncAddr % 4] = 0x00;      /* reset to time set LTSA 0 */
		    evReg.Write (DPREC, tr_resource, scope_sync_data);
		}
		DPSyncAddr = new_trigger_offset;
		if (DPSyncAddr >= 0) {
		    evReg.Write (DPASTR, 0, DPSyncAddr);
		    scope_sync_data = evReg.Read (DPREC, tr_resource);
		    char *old_data = (char *) &scope_sync_data;
		    if (patt_mode >= EVP_ExecuteDVM) { // TR goes on even vector
			DPSyncAddr &= ~1;
		    }
		    old_data[DPSyncAddr % 4] = 0x20;         /* set BIT_5 for trigger */
		    evReg.Write (DPREC, tr_resource, scope_sync_data);
		}
	    }
	    evReg.Write (SEGEN, 0, cache_segen | EVr_SEGEN_WRITE_BIT);
	}
    }
    evReg.Write (IGSTART, 0, cpm_start);
    TCSyncFlag = READY;                                         
}
#endif
