/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File: FX1_ev_patt_manage.cxx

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
#include <reg_exceptions.h>

#ifndef TPA_TEST_CONTEXT_H
#endif

#ifndef ev_GetTime_hxx
#endif

/* ***************************************************************************** */

void OverlayDataBlock::
UpdateAllCache (boolean lSetAutoIncr)
{
    TR_DEBUG4 (EV_PT_ALLOC, BIT_26, FALSE, "Enter of UpdateAllCache(lSetAutoIncr = %d) with ParentGpid = %d, LoadAddress = %d, CpmMemMapIndex = %d", lSetAutoIncr, ParentGpid, LoadAddress, CpmMemMapIndex);
    // Get the Tcid of the current OverlayDataBlock
    GpidObject *GpidParentPtr = (GpidObject *) GpidObject::GpidPtrArray()[ParentGpid];
    tr_assert (GpidParentPtr != NULL);
    if (1) {
      if (tr_sp->hwp_to_hw || (TR_DEBUG_PROD (FLOW_SUPPORT, BIT_31, FALSE))) {
	// Set the current VirtualSegmentId for active segment or global segment (if GetVSegmentId() == -1)
	evReg.Write (VSEGEN, 0, GpidParentPtr -> GetVSegmentId ());
	int dvm_flag = (int)(GpidParentPtr->GetExecMode() >= EVP_ExecuteDVM);
	int32 cpm_load_address = LoadAddress;
	int32 dpm_load_address = OverlayPidAddress;	// PatternManagement::GetPidAddr (OverlayPid);
	TR_DEBUG4 (EV_PT_ALLOC, BIT_30, FALSE, "Store Overlay Data in UpdateAllCache with LoadAddress = %d, dpm_load_address = %d, CpmMemMapIndex = %d, VSegid = %d", LoadAddress, dpm_load_address, CpmMemMapIndex, GpidParentPtr -> GetVSegmentId ());
	if (dpm_load_address != -1) {	// do the cpm overlay processing for valid dpm address
	    // Support for doing profile of CPM overlay
	    volatile double start_time;
	    if (TR_DEBUG (EV_PT_EXEC_LOAD, BIT_27, FALSE)) {
		start_time = ev_GetTime ();
	    }
	    // need to save the SQST register since it is incremented when autoincrementing
	    int32 saved_sqst = evReg.Read (SQST, 0);
	    evReg.Write (CPMPTR,  0, cpm_load_address);	// set CPM pointer
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);	// Disable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    evReg.Write (DPASTR,  0, dpm_load_address);	// set DPM pointer
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);	// Enable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    int num_cpm_vecs = (BlockVecs + 3) & ~0x3;	// Make it multiple of 4 vectors
	    int num_igen_vecs = ((dvm_flag == TRUE) ? (num_cpm_vecs >> 1) : num_cpm_vecs);	// set IGEN Num Vectors
	    int32 PEBIBBMD_cmd = ((EVr_PEBIBBMD_CPM_OVERLAY_VECCNT_WP | ((num_cpm_vecs << 16) & EVr_PEBIBBMD_CPM_OVERLAY_VECCNT_MASK)) |
				  ((dvm_flag == TRUE) ? EVr_PEBIBBMD_CPM_OVERLAY_DVM_MODE : EVr_PEBIBBMD_CPM_OVERLAY_SVM_MODE) |
				  (EVr_PEBIBBMD_MODE_WP | EVr_PEBIBBMD_MODE_CPM_OVERLAY_SAVE));
	    evReg.Write (CBALL, 0, 3);     // set all pin mode
	    evReg.Write (PEBIBBMD, 0, PEBIBBMD_cmd);	// do the CPM overlay save (to DPM memory)
	    // Poll the status until overlay is done or a timeout (100ms) happens.
	    // The actual time should be less than 25mS (max for 4k overlay), but as not sure how the
	    // ev_GetTime () function will be ported to Windows, so giving it some slack.
	    double timeout_time = ev_GetTime () + 100e-3;
	    // Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
	    while ((evReg.Read (PEBIBBMD, 0) & EVr_PEBIBBMD_MODE_MASK) != EVr_PEBIBBMD_MODE_NON_BUSY_DONE) {	// Has Mode been reset to 0
		if (ev_GetTime () > timeout_time) {
		    TR_DEBUG0 (EV_PT_ALLOC, BIT_26, FALSE, "Inside UpdateAllCache (...) timeout happened!!");
		    break;	// out of while loop (timeout happened!!)
		}
	    }
	    evReg.Write (CBALL, 0, 2);     // reset all pin mode
	    // restore SQST register with saved value
	    evReg.Write (SQST, 0, saved_sqst);
	    if (TR_DEBUG (EV_PT_EXEC_LOAD, BIT_27, FALSE)) {
		volatile double end_time = ev_GetTime ();
		fprintf (stderr, "UpdateAllCache (), (end_time - start_time) = %sS, start_time = %f, end_time = %f\n",
			 EV_NS (feng (end_time - start_time)), start_time, end_time);
	    }
	    // Restore back the current segment enable setting
	    evReg.Write (VSEGEN, 0, EVr_PT_INVALID_VSEGID);
	}
      }
    }
    TR_DEBUG4 (EV_PT_ALLOC, BIT_26, FALSE, "Exit  of UpdateAllCache(lSetAutoIncr = %d) with ParentGpid = %d, LoadAddress = %d, CpmMemMapIndex = %d", lSetAutoIncr, ParentGpid, LoadAddress, CpmMemMapIndex);
}

/* ***************************************************************************** */

void OverlayDataBlock::
RestoreAllMemory (boolean lSetAutoIncr)
{
    TR_DEBUG4 (EV_PT_ALLOC, BIT_26, FALSE, "Enter of RestoreAllMemory(lSetAutoIncr = %d) with ParentGpid = %d, LoadAddress = %d, CpmMemMapIndex = %d", lSetAutoIncr, ParentGpid, LoadAddress, CpmMemMapIndex);
    // Get the Tcid of the current OverlayDataBlock
    GpidObject *GpidParentPtr = (GpidObject *) GpidObject::GpidPtrArray()[ParentGpid];
    tr_assert (GpidParentPtr != NULL);
    if (1) {
      if (tr_sp->hwp_to_hw || (TR_DEBUG_PROD (FLOW_SUPPORT, BIT_31, FALSE))) {
	// Set the current VirtualSegmentId for active segment or global segment (if GetVSegmentId() == -1)
	evReg.Write (VSEGEN, 0, GpidParentPtr -> GetVSegmentId ());
	int dvm_flag = (int)(GpidParentPtr->GetExecMode() >= EVP_ExecuteDVM);
	int32 cpm_load_address = LoadAddress;
	int32 dpm_load_address = OverlayPidAddress;	// PatternManagement::GetPidAddr (OverlayPid);
	TR_DEBUG4 (EV_PT_ALLOC, BIT_30, FALSE, "Restore Overlay Data in RestoreAllMemory with LoadAddress = %d, dpm_load_address = %d, CpmMemMapIndex = %d, VSegId = %d", LoadAddress, dpm_load_address, CpmMemMapIndex, GpidParentPtr -> GetVSegmentId ());
	if (dpm_load_address != -1) {	// do the cpm overlay processing for valid dpm address
	    // Support for doing profile of CPM overlay
	    volatile double start_time;
	    if (TR_DEBUG (EV_PT_EXEC_LOAD, BIT_27, FALSE)) {
		start_time = ev_GetTime ();
	    }
	    // need to save the SQST register since it is incremented when autoincrementing
	    int32 saved_sqst = evReg.Read (SQST, 0);
	    evReg.Write (CPMPTR,  0, cpm_load_address);	// set CPM pointer
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);	// Disable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    evReg.Write (DPASTR,  0, dpm_load_address);	// set DPM pointer
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);	// Enable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    int num_cpm_vecs = (BlockVecs + 3) & ~0x3;	// Make it multiple of 4 vectors
	    int num_igen_vecs = ((dvm_flag == TRUE) ? (num_cpm_vecs >> 1) : num_cpm_vecs);	// set IGEN Num Vectors
	    int32 PEBIBBMD_cmd = ((EVr_PEBIBBMD_CPM_OVERLAY_VECCNT_WP | ((num_cpm_vecs << 16) & EVr_PEBIBBMD_CPM_OVERLAY_VECCNT_MASK)) |
				  ((dvm_flag == TRUE) ? EVr_PEBIBBMD_CPM_OVERLAY_DVM_MODE : EVr_PEBIBBMD_CPM_OVERLAY_SVM_MODE) |
				  (EVr_PEBIBBMD_MODE_WP | EVr_PEBIBBMD_MODE_CPM_OVERLAY_RESTORE));
	    evReg.Write (CBALL, 0, 3);     // set all pin mode
	    evReg.Write (PEBIBBMD, 0, PEBIBBMD_cmd);	// do the CPM overlay restore (from DPM memory)
	    // Poll the status until overlay is done or a timeout (100ms) happens.
	    // The actual time should be less than 25mS (max for 4k overlay), but as not sure how the
	    // ev_GetTime () function will be ported to Windows, so giving it some slack.
	    double timeout_time = ev_GetTime () + 100e-3;
	    // Read of PEBIBBMD does AllPin read (which reads first instance of PEBIBBMD or each active segments)
	    while ((evReg.Read (PEBIBBMD, 0) & EVr_PEBIBBMD_MODE_MASK) != EVr_PEBIBBMD_MODE_NON_BUSY_DONE) {	// Has Mode been reset to 0
		if (ev_GetTime () > timeout_time) {
		    TR_DEBUG0 (EV_PT_ALLOC, BIT_26, FALSE, "Inside RestoreAllMemory (...) timeout happened!!");
		    break;	// out of while loop (timeout happened!!)
		}
	    }
	    evReg.Write (CBALL, 0, 2);     // reset all pin mode
	    // restore SQST register with saved value
	    evReg.Write (SQST, 0, saved_sqst);
	    if (TR_DEBUG (EV_PT_EXEC_LOAD, BIT_27, FALSE)) {
		volatile double end_time = ev_GetTime ();
		fprintf (stderr, "RestoreAllMemory (), (end_time - start_time) = %sS, start_time = %f, end_time = %f\n",
			 EV_NS (feng (end_time - start_time)), start_time, end_time);
	    }
	    // Restore back the current segment enable setting
	    evReg.Write (VSEGEN, 0, EVr_PT_INVALID_VSEGID);
	}
      }
    }
    TR_DEBUG4 (EV_PT_ALLOC, BIT_26, FALSE, "Exit  of RestoreAllMemory(lSetAutoIncr = %d) with ParentGpid = %d, LoadAddress = %d, CpmMemMapIndex = %d", lSetAutoIncr, ParentGpid, LoadAddress, CpmMemMapIndex);
}

/* ***************************************************************************** */

enum TypeOfPATGEN {
    evControlPATGEN = 0,
    evChannelPATGEN = 1,
    evMaxPATGENType = 2
};

#define EV_MAX_CPM_OVERLAY_DATABASE_REG 64

struct CpmOverlayDatabase {
    reg_names reg;		// regiser which needs to be saved/restored
    int32 vec_per_word;		// number of user vectors saved per word
    int32 num_instance;		// number of instances to be saved (e.g., in case of FACPM its 4 tester channels)
} CpmOverlayStorageDatabase[evMaxPATGENType][EVP_ExecuteDVM + 1][EV_MAX_CPM_OVERLAY_DATABASE_REG] = {
    {
	{	// [evControlPATGEN][EVP_ExecuteNormal] = [0][0]
	    //      reg,  vec_per_word,  num_instance
	    {     IGINS,             2,             1 },	// Note : vec_per_word = 2, since IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     IGDAT,             2,             1 },	// Note : vec_per_word = 2, since IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     DPACM,             1,             1 },
	    {   TSCLTSA,             4,             1 },
	    {    CTCCON,             4,             1 },
	    { FIRST_REG,            -1,            -1 }
	},
	{	// [evControlPATGEN][EVP_ExecuteDVM] = [0][1]
	    //      reg,  vec_per_word,  num_instance
	    {     IGINS,             4,             1 },	// Note : vec_per_word = 4, since there are only half IGINS under DVM mode and IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     IGDAT,             4,             1 },	// Note : vec_per_word = 4, since there are only half IGDAT under DVM mode and IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     DPACM,             1,             1 },
	    {   TSCLTSA,             4,             1 },
	    {    CTCCON,             4,             1 },
	    { FIRST_REG,            -1,            -1 }
	}
    },
    {
	{	// [evChannelPATGEN][EVP_ExecuteNormal] = [1][0]
	    //      reg,  vec_per_word,  num_instance
	    {     IGINS,             2,             1 },	// Note : vec_per_word = 2, since IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     IGDAT,             2,             1 },	// Note : vec_per_word = 2, since IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     FACPM,             4,             4 },
	    {    APGINS,             2,             1 },
	    { FIRST_REG,            -1,            -1 }
	},
	{	// [evChannelPATGEN][EVP_ExecuteDVM] = [1][1]
	    //      reg,  vec_per_word,  num_instance
	    {     IGINS,             4,             1 },	// Note : vec_per_word = 4, since there are only half IGINS under DVM mode and IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     IGDAT,             4,             1 },	// Note : vec_per_word = 4, since there are only half IGDAT under DVM mode and IGINS (int16) and IGDAT (int16) gets compressed to single int32 word
	    {     FACPM,             4,             4 },
	    {    APGINS,             2,             1 },
	    { FIRST_REG,            -1,            -1 }
	}
    }
};

extern boolean TPA_IsDVMExecMode (EVP_ExecutionMode mode);	// Defined in Vx6_ExecSupport.cxx

/* ***************************************************************************** */

int OverlayDataBlock::
ComputeOverlayBlockStorage (int BlockVecs, EVP_ExecutionMode exec_mode)
{
    TR_DEBUG2 (EV_PT_ALLOC, BIT_26, FALSE, "Enter of ComputeOverlayBlockStorage (BlockVecs = %d, exec_mode = %d)", BlockVecs, exec_mode);

    int BlockStorage = BlockVecs;
    int VSLIndex = BlockVecs >> 2;	// 4 CPM vectors per index
    bool any_md8ch_usage = ev_conf.GetSystemTestChAttr().IsAttrFlagSet(evAttr_MD32CH);
    int exec_mode_index = TPA_IsDVMExecMode (exec_mode) ? 1 : 0;
    // Mode is (0 - SVM MD4CH, 1 - DVM MD4CH, 2 - SVM MD8CH, 3 - DVM MD8CH)
    int Mode = exec_mode_index + ((any_md8ch_usage == true) ? 2 : 0);

    // if this block has already been calculated then do not bother doing it again.
    if (VectorStorageLookup[Mode][VSLIndex] > 0) {
	BlockStorage = VectorStorageLookup[Mode][VSLIndex];
    }
    else {
	int MaxStorageNeeded = 0;
	// If we have any card operating under MD32CH, the CPM Overlay layout is different
	if (ev_conf.GetSystemTestChAttr().IsAttrFlagSet(evAttr_MD32CH) == true) {
	    // Under MD32CH, the FX2 card needs 10 32-bit storage words for every 4 CPM vectors to overlay (for both SVM and DVM modes)
	    MaxStorageNeeded = (BlockVecs * 10) / 4;
	}
	else {
	    for (int patgen_type = (int)evControlPATGEN; patgen_type < (int)evMaxPATGENType; patgen_type++) {
		int storage_needed = 0;
		for (int reg_index = 0; reg_index < EV_MAX_CPM_OVERLAY_DATABASE_REG; reg_index++) {
		    if (CpmOverlayStorageDatabase[patgen_type][exec_mode_index][reg_index].reg == FIRST_REG) {
			break;	// done with current [patgen_type][exec_mode_index]
		    }
		    storage_needed += ((BlockVecs / CpmOverlayStorageDatabase[patgen_type][exec_mode_index][reg_index].vec_per_word) * CpmOverlayStorageDatabase[patgen_type][exec_mode_index][reg_index].num_instance);
		}
		if (MaxStorageNeeded < storage_needed) {
		    MaxStorageNeeded = storage_needed;
		}
	    }
	}

	// Define number of DPM storage locs (4 vectors each) required for each overlay data block element
	// The number of storage words is divided by 3 (DPM regs: SQSA, SQSO, SQCN)
	BlockStorage = (MaxStorageNeeded + 2) / 3;

	// store block storage for current block size to improve speed
	VectorStorageLookup[Mode][VSLIndex] = BlockStorage;
    }

    TR_DEBUG3 (EV_PT_ALLOC, BIT_26, FALSE, "Exit  of ComputeOverlayBlockStorage (BlockVecs = %d, exec_mode = %d) BlockStorage = %d", BlockVecs, exec_mode, BlockStorage);
    return (BlockStorage);
}

/* ***************************************************************************** */

//
// Static variables/methods to cache Pgid used by DPRO4
//
static int32 ev_NumDPROSettings = 0;		// Number of PMDP settings needed for DPRO
static VInt2dArray FailMaskedPgids (-1, 1, 0);	// set up array of what PGIDs have their pin fail masked so they can be removed later
static VInt2dArray DproModePgids   (-1, 1, 0);	// set up array of what PGIDs have their PMDP set, so they can be removed later
static ev_PackedSiteInfo CachedActiveSites;	// ActiveSites when FailMask and DproMode was set

/* ***************************************************************************** */

static void RemovePinFailMasks (int vsegid)
{
    int numPGIDs = FailMaskedPgids [vsegid].LargestDefined () + 1;

    for (int idx = 0; idx < numPGIDs; idx++) {
	int pgid = FailMaskedPgids [vsegid][idx];
	evWrite (FAPFMSK, pgid, 0);	// clear the pin fail mask
	TR_DEBUG3 (DPRO_SUPPORT, BIT_17, 0, "      Removed vsegid %d entry #%d : pgid %d", vsegid, idx, pgid);
    }
    FailMaskedPgids [vsegid].Zap ();
}

/* ***************************************************************************** */

static void RemoveDproModePins (int vsegid)
{
    int numPGIDs = DproModePgids [vsegid].LargestDefined () + 1;

    for (int idx = 0; idx < numPGIDs; idx++) {
	int pgid = DproModePgids [vsegid][idx];
	evWrite (PMDP, pgid, 0x500);	// reset the FC and CTSEL bits
	TR_DEBUG3 (DPRO_SUPPORT, BIT_17, 0, "      Removed vsegid %d entry #%d : pgid %d", vsegid, idx, pgid);
    }
    DproModePgids [vsegid].Zap ();
}

/* ***************************************************************************** */

static void ev_ResetDPRO ()
{
    TR_DEBUG0 (DPRO_SUPPORT, BIT_16, 0, "      ev_ResetDPRO ()");
    if ((cxt -> DPROIsEnabled ()) || (cxt -> DPROIsPresent ())) {
	cxt -> SetDPROEnabled (FALSE);	// Disable the DPRO Enable
	cxt -> SetDPROPresent (FALSE);	// Disable the DPRO Present
	ev_PackedSiteInfo save_ActiveSites = cxt -> GetActiveSites ();	// Save the active sites
	cxt -> SetActiveSites (CachedActiveSites);
	// Remove the FAPFM Mask from DPRO pins
	int32 numMaskVSegs = FailMaskedPgids.LargestDefined () + 1;
	for (int vsegno = 0; vsegno < numMaskVSegs; vsegno++) {
	    int numPGIDs = FailMaskedPgids [vsegno].LargestDefined () + 1;
	    if (numPGIDs > 0) {
		RemovePinFailMasks (vsegno);	// clear all the segments
	    }
	}
	FailMaskedPgids.Zap ();
	// Remove the PMDP Dpro Mode from DPRO pins
	int32 numDproVSegs = DproModePgids.LargestDefined () + 1;
	for (int vsegno = 0; vsegno < numDproVSegs; vsegno++) {
	    int numPGIDs = DproModePgids [vsegno].LargestDefined () + 1;
	    if (numPGIDs > 0) {
		RemoveDproModePins (vsegno);	// clear all the segments
	    }
	}
	DproModePgids.Zap ();
	cxt -> SetActiveSites (save_ActiveSites);	// Restore back the active sites
    }
    ev_NumDPROSettings = 0;		/* If anything is in que, flush it */
}

/* ***************************************************************************** */

void PatternManagement::
ReportDefaultDlogMode (int32 thread_id, int32 setting, int32 vsegid)
{
    TR_DEBUG3 (DPRO_SUPPORT, BIT_16, 0, "      ReportDefaultDlogMode (thread_id - %d, pmdg - %08x, vsegid - %d)", thread_id, setting, vsegid);

    if (thread_id >= 0) {
	/* If SetDefaultDlogMode was not called since last execution and if
	   SaveDproLogModes was not called since last execution, then this
	   clearing needs to happen */
    	if (cxt -> DPROIsEnabled ()) {	/* Enable flag will be set when DPRO setup was executed */
	    ev_ResetDPRO ();
    	}
    }
}
/* ***************************************************************************** */

boolean PatternManagement::
ContextChangeCleanup ()
{
    TR_DEBUG0 (DPRO_SUPPORT, BIT_16, 0, "      ContextChangeCleanup ()");

    /* cleanup dpro stuff when context changes */
    if ((cxt -> DPROIsEnabled ()) || (cxt -> DPROIsPresent ())) {
    	ev_ResetDPRO ();
    }
    return TRUE;
}
/* ***************************************************************************** */

boolean PatternManagement::
SetUpDproLogModes (int32 pmdg_setting)
{
    TR_DEBUG2 (DPRO_SUPPORT, BIT_16, 0, "      SetUpDproLogModes (pmdg %08x) : ev_NumDPROSettings %d", pmdg_setting, ev_NumDPROSettings);

    if (cxt -> DPROIsPresent () == TRUE) {	/* will be true for the first time through only */
	CachedActiveSites = cxt -> GetActiveSites ();	// Save the active sites (to be used by ev_ResetDPRO () to restore the Mask/PMDP values)
	// Set the FAPFM Mask on Dpro pins
	int32 numMaskVSegs = FailMaskedPgids.LargestDefined () + 1;
	for (int vsegno = 0; vsegno < numMaskVSegs; vsegno++) {
	    int numPGIDs = FailMaskedPgids [vsegno].LargestDefined () + 1;
	    if (numPGIDs > 0) {
		for (int idx = 0; idx < numPGIDs; idx++) {
		    TR_DEBUG1 (DPRO_SUPPORT, BIT_16, 0, "      set FAPFMSK : pgid %d", FailMaskedPgids [vsegno][idx]);
		    evWrite (FAPFMSK, FailMaskedPgids [vsegno][idx], 1);	// set the pin fail mask
		}
	    }
	}
	// Set the PMDP Dpro mode on Dpro pins
	int32 numDproVSegs = DproModePgids.LargestDefined () + 1;
	for (int vsegno = 0; vsegno < numDproVSegs; vsegno++) {
	    int numPGIDs = DproModePgids [vsegno].LargestDefined () + 1;
	    if (numPGIDs > 0) {
		for (int idx = 0; idx < numPGIDs; idx++) {
		    TR_DEBUG1 (DPRO_SUPPORT, BIT_16, 0, "      set PMDP : pgid %d", DproModePgids [vsegno][idx]);
		    evWrite (PMDP, DproModePgids [vsegno][idx], 0x5F0);	// reset the FC bit and set the CTSEL bit
		}
	    }
	}
	cxt -> SetDPROPresent (FALSE);	// Reset the DPRO present, once we have programmed the DPRO pins
	cxt -> SetDPROEnabled (TRUE);	// Set the DPRO enabled, as its been programmed
	return TRUE;
    }
    else {
    	ContextChangeCleanup ();	/* insure we're out of DPRO mode all together */
    }
    return FALSE;
}

/* ***************************************************************************** */


bool XS_NeedsModulo8AddressAlignment()
{
    return ev_conf.GetSystemTestChAttr().IsAttrFlagSet(evAttr_MD32CH);
}
