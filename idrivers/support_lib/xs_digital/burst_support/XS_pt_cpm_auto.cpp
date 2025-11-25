// A copy of /vobs/src/rtts/pattern/load/ev_pt_cpm_auto.cxx is moved here because it
// is really part of the X-Series physical driver.

// Since Unison does not support tester types earlier than FX/VX6, all #if defined(VxN)
// code has been removed and only the code that supports FX/VX6 remains.

/* *****************************************************************************
    Copyright (C) LTX 1991.  All rights reserved.      

    File: 

    Created:  Mark Deome,  Date 8-13-91

    Purpose: RTTS routine for ev_PT_cpm_auto. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
	3=10-93   vas   Revised TPA number type

   ***************************************************************************** */

// Force code to be compiled with TPA defined.  There are no #if defined(TPA) sections in this file, but the definition
// effects certain included header files which contain #if defined(TPA) sections.
#ifndef TPA
#define TPA
#endif


#include "reg_exceptions.h"

#include <pattern_exec.hxx>

#include <XS_PatternExec.h>



int32 XS_PT_cpm_auto(tr_tpa_number vsegid, int32 pid, int32 sid, int32 SidOffset, void *Data, tr_send_block_size DataSize)
{
    // Save the current segment enable setting
//+     int32 cached_SEGEN = evReg.Read (SEGEN, 0) & EVr_SEGEN_DATA_MASK;
    // Set the current VirtualSegmentId for active segment
//+     evReg.Write (VSEGEN, 0, vsegid);

    int CpmAddress = -1;
    int DpmAddress = -1;

    if (EVr_VALID_PID (pid))    /* CPM autogen */
	CpmAddress = PatternManagement::GetPidAddr (pid);

    if (EVr_VALID_PID (sid)) {   /* DPM Seq data */
	DpmAddress = PatternManagement::GetPidAddr (sid) + (SidOffset * 4);	// 4 vectors as single SequenceTable entry
    }
    else {
	// Restore back the current segment enable setting
//+ 	evReg.Write (SEGEN, 0, cached_SEGEN | EVr_SEGEN_WRITE_BIT);
      	return EVe_PT_BAD_ID;
    }

    // restore reserved cpm in case hardware decompression has corrupted dpm select
    PatternManagement::EnsureReservedCpmInMemory ();

    int num_cpm_vecs = XS_AG_load_t::LoadArray (vsegid, CpmAddress, DpmAddress, Data, DataSize);

    if ((EVr_VALID_PID (pid)) && (num_cpm_vecs > 0)) 
	GpidObject::CacheOidForPostProcess (CpmAddress, num_cpm_vecs, pid, vsegid);

    // Restore back the current segment enable setting
//+     evReg.Write (SEGEN, 0, cached_SEGEN | EVr_SEGEN_WRITE_BIT);
    return num_cpm_vecs;
}

int32 XS_PT_exec_load(tr_tpa_number /* tpa */, int32 ThreadId, int32 VSegmentId, int32 ExecMode, int32 FirstExecSetup, int32 TotalExecSetup, int32 CurrentStartingExecSetup, void *PatternExecSetups, tr_send_block_size PatternExecSetupsSize)
{
    //    UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
     tr_assert (cxt != NULL);
     tr_assert (ThreadId != -1);
     ExecSetupPerSegments *MSExecSetupPtr = (ExecSetupPerSegments *) (cxt -> ExecSetupArrayPerThreadId [ThreadId]);
     if (MSExecSetupPtr == NULL) {
 	// If doesn't exist, create it
 	MSExecSetupPtr = new ExecSetupPerSegments ((XS_ExecutionMode) ExecMode);
 	tr_assert (MSExecSetupPtr != NULL);
    // 32_to_64_porting
 	cxt -> ExecSetupArrayPerThreadId [ThreadId] =  reinterpret_cast<intptr_t>(MSExecSetupPtr);
     }
     else if (FirstExecSetup == TRUE) {
 	MSExecSetupPtr -> Zap ();
     }
     // Copy the exec setups for the current segments
     int32 ExecRowSize = (ExecMode == XS_ExecuteNormal) ? sizeof (EVP_ExecType) : sizeof (EVP_X2ExecType);
     VFlatArray *ExecSetups = MSExecSetupPtr -> GetExecSetupForVSegment (VSegmentId, TRUE);
     tr_assert (ExecSetups != NULL);
     ExecSetups -> PreSize (TotalExecSetup);	// Presize to MaxSetups
     void *ExecSetupArray = (void *)(ExecSetups -> GetArray ());
     tr_assert (ExecSetupArray != NULL);
     // Update the ExecSetupArray by CurrentStartingExecSetup index
     ExecSetupArray = ((char *)ExecSetupArray) + (CurrentStartingExecSetup * ExecRowSize);
     // Copy the exec setups for current segment
     memcpy (ExecSetupArray, PatternExecSetups, PatternExecSetupsSize);
    return TRUE;
}
