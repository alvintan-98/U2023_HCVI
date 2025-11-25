// ***************************************************************************** 
// XS_DmsdExecTPA.cpp
//
// Former TPA code in FX_DmsdExec.cxx that has been ported to the X-Series physical driver
//
// ***************************************************************************** 
// Force code to be compiled with TPA defined.  There are no #if defined(TPA) sections in this file, but the definition
// effects certain included header files which contain #if defined(TPA) sections.
#ifndef TPA
#define TPA
#endif


// the following are needed if UTL_CommonPatExec.h is included instead of pattern_exec.hxx

#include <rtts_stubs.h>			// has #if defined(TPA) section
#include <tpa_stage3.h>
#include <tpa_context.h>

#include <XS_ExecSupport.h>

#include "XS_ResourceAllocator.h"

extern bool XS_NeedsModulo8AddressAlignment();

//=============================================================================================
// Start of former FX_DmsdExec.cxx #if defined(TPA) code
//=============================================================================================

boolean XS_FX_PatternBurstExecObject::
ExecPrep(int slice_id)
{
    boolean return_result = TRUE;
    if (ThreadReloadId != -1)
 	PatternManagement::EnsureThreadInMemory(ThreadReloadId);

    {
        XS::SliceSegContext slice_cxt{UTLDigitalSlice(slice_id)};
        EVP_ExecutionMode VSegmentExecMode = EVP_ExecuteNormal;
        XS_TS_ExecFlags_t TSValidFlags = AdjustedExec.GetStatus();
        if (TSValidFlags & XS_TS_InAnyDVMMode) {
#if ENABLE_HFM
            if (TSValidFlags & XS_TS_DVM4Mode)
                VSegmentExecMode = EVP_ExecuteDVM4;
            else if (TSValidFlags & XS_TS_DVM3Mode)
                VSegmentExecMode = EVP_ExecuteDVM3;
            else if (TSValidFlags & XS_TS_DVM2Mode)
                VSegmentExecMode = EVP_ExecuteDVM2;
            else 
#endif
                VSegmentExecMode = EVP_ExecuteDVM;
        }
        cxt -> SetVSegmentExecMode(slice_id, VSegmentExecMode);
        return_result &= AdjustedExec.ExecPrep();
        PatternManagement::ReportDefaultDlogMode(ThreadReloadId, AdjustedExec.GetPMDGSetting(), slice_id);
    }
    return return_result;
}

/* ***************************************************************************** */

void XS_FX_PatternBurstExecObject::
StuffAdjustedExec (XS_FX_PatExec_t &exec_obj, int ignore_count, int stop_count)
{
    memcpy(reinterpret_cast<void*>(&AdjustedExec), &exec_obj, sizeof(XS_FX_PatExec_t));
    int *control = AdjustedExec.GetControlWord ();
    XS_pattern_label_t *if_info = AdjustedExec.GetFailInfo();
    if (ignore_count > 0) {
        AdjustedExec.SetStatus(XS_TS_IFailCntV);
	*control |= (EVr_AC_IGNCNT_ON | EVr_AC_IGNADD_OFF);
	if_info -> SetType (XSL_CountMode);
	if_info -> SetCount(ignore_count);
    }
    else
        *control |= (EVr_AC_IGNCNT_OFF | EVr_AC_IGNADD_OFF);
    XS_pattern_label_t *sc_info = AdjustedExec.GetStopInfo();
    if (stop_count > 0) {
        AdjustedExec.SetStatus(XS_TS_StopCntV);
	*control |= (EVr_AC_STPCNT_ON | EVr_AC_STPADD_OFF);
	sc_info -> SetType (XSL_CountMode);
	sc_info -> SetCount(stop_count);
    }
    else
        *control |= (EVr_AC_STPCNT_OFF | EVr_AC_STPADD_OFF);

    AdjustedExec.SetDSPPins (DSPPins);
    AdjustedExec.SetHasDspSendStrIncr ( HasDspSendStrIncr () );
}

//=============================================================================================
// End of former FX_DmsdExec.cxx #if defined(TPA) code
//=============================================================================================

//====================================================================================================
// Start of former file /vobs/src/4gl/class/pattern_exec/FX1/FX1_DmsdExec.cxx
//====================================================================================================

static int Get_TS_DVM_Mode_Divisor (XS_TS_ExecFlags_t ValidFlags)
{
    int divisor = 1;
    if (ValidFlags & XS_TS_InAnyDVMMode) {
        if (ValidFlags & XS_TS_DVM4Mode) {
            divisor = 8;
        }
        else if (ValidFlags & XS_TS_DVM3Mode) {
            divisor = 6;
        }
        else if (ValidFlags & XS_TS_DVM2Mode) {
            divisor = 4;
        }
        else {  /* ValidFlags & XS_TS_DVMMode */
            divisor = 2;
        }
    }
    return (divisor);
}


boolean XS_FX_PatExec_t::
ExecPrep ()
{
//     UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
     int vsegid = 0;
     if (ValidFlags == XS_TS_NoAction)
 	return FALSE;
     if (ValidFlags & XS_TS_HasKeepAlive)
     	EVt_DPR_NAME->ExecComm.SetGenFlag(evE_KAPExecution);
     else
     	EVt_DPR_NAME->ExecComm.ResetGenFlag(evE_KAPExecution);

     if ((ValidFlags & XS_TS_MicroInst_LCR) == XS_TS_MicroInst_LCR) {
 	// Setup load speed mode for reloading counter to
 	// original value at terminal count.
 	evReg.Write (IGTSMD, 0, 0x30000);
     }
     else /* if ((ValidFlags & XS_TS_MicroInst_LC) == XS_TS_MicroInst_LC) */ {
 	// If LCRn is not present, unconditionally reset it for LCn micro-instruction
 	// Setup default load speed mode for not reloading counter to
 	// original value at terminal count.
 	evReg.Write (IGTSMD, 0, 0x20000);
     }
    
     if (ValidFlags & XS_TS_SequenceStartV) { 
 	int sequence_addr = PatternManagement::GetPidAddr (SequenceStart.GetPid ());
 	EV_ASSERT1 (sequence_addr != -1, "Non loaded sequence (SequenceSid = %d) used as thread sequence table location!", 
 		    SequenceStart.GetPid());
 	sequence_addr += SequenceStart.GetOffset();
        evReg.Write (SQST, 0, sequence_addr);           /* sets location of thread sequence table for this execution */
// fprintf(stdout, "              this 0x%08X, PID %d: Setting SQST to %d\n", this, SequenceStart.GetPid(), sequence_addr);
    
     }
     else {
 	return FALSE;
     }

     if (ValidFlags & XS_TS_SequenceStopV) { 
         int sequence_addr = PatternManagement::GetPidAddr (SequenceStop.GetPid ());
         if (sequence_addr != -1) {
             sequence_addr += SequenceStop.GetOffset();
 	    evReg.Write (SQSP, 0, sequence_addr);
         }
     }

     evReg.Write (PMDG, 0, GetPMDGSetting());

     if (ValidFlags & XS_TS_ControlWordV) {
 	evReg.Write (CPATM1, 0, ControlWord);
     }

    if (ValidFlags & XS_TS_IFailCntV) {
        int cpaifc_value = IFailInfo.GetCount ();
        if (ValidFlags & XS_TS_InAnyDVMMode) {
            int divisor = Get_TS_DVM_Mode_Divisor(ValidFlags);
            cpaifc_value = (cpaifc_value + divisor - 1) / divisor;
        }
        evReg.Write (CPAIFC, 0, cpaifc_value);
    }

    if (ValidFlags & XS_TS_StopCntV) {
        int cpasoc_value = StopInfo.GetCount ();
        if (ValidFlags & XS_TS_InAnyDVMMode) {
            int divisor = Get_TS_DVM_Mode_Divisor(ValidFlags);
            cpasoc_value = (cpasoc_value + divisor - 1) / divisor;
        }
        evReg.Write (CPASOC, 0, cpasoc_value);
    }

     if (ValidFlags & XS_TS_InAnyDVMMode) {
 	evReg.Write (EXECMODE, 0, EVr_EXECMD_WP | 0x1);                // Tell the HWP software which mode we're in
     }
     else {
 	evReg.Write (EXECMODE, 0, EVr_EXECMD_WP);                // Tell the HWP software which mode we're in
     }
     // clear out PMDP and use sequence table instead
     evReg.Write (CBALL, 0, 3);
     evReg.Write (PMDP, 0, 0x4);				// reset "digital send" and "pattern incr." modes
     // program reg_cap control register for SVM/DVM mode
     // fix this brian
     if (ValidFlags & XS_TS_InAnyDVMMode) {
 	evReg.Write (CAPCNL, 0, EVr_CAPCNL_DVM_MODE);
 	evReg.Write (REGCNL, 0, EVr_REGCNL_DVM_MODE);
     }
     else {
 	evReg.Write (CAPCNL, 0, EVr_CAPCNL_SVM_MODE);
 	evReg.Write (REGCNL, 0, EVr_REGCNL_SVM_MODE);
     }
     evReg.Write (CBALL, 0, 2);

//     /* Setup the FX2-DVM Fails cache for active section */
//     ev_PT_fx2_dvm_fail_info &fx2_dvm_fail_info = GlobalSectionInfo.GetFx2DvmFailCheckInfo ();
//     fx2_dvm_fail_info.CurrentExecMode = (ValidFlags & XS_TS_InAnyDVMMode) ? EVP_Execute_evX2 : EVP_ExecuteNormal;

    return TRUE;
}



int32 XS_FX_PatExec_t::
GetPMDGSetting () const
{
    if (ValidFlags & XS_TS_InAnyDVMMode) {
	return (0xC0 | 0x2300);		/* Set to DVM mode, DLOGD log mode */
    }
    return (0x80 | 0x2300); 		/* Set to SVM mode, DLOGD log mode */
}

//====================================================================================================
// End of former file /vobs/src/4gl/class/pattern_exec/FX1/FX_DmsdExec.cxx
//====================================================================================================

//====================================================================================================
// Start of code moved from EVe_MSDIPatternBurst.cxx
//====================================================================================================

boolean XS_FX_PatternBurstStruct::
TSPatternExecExecute (int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, unsigned32 IFail, XS_ExecPhase Phase) const
{
//+     UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
    evd_ChangeContext Context = EVD_CONTEXT_MSD;
    if ((ExecObj.size() > 0) && (ExecObj.begin() -> second.GetStatus() & XS_TS_HardwareMultisite)) {
        Context = (evd_ChangeContext)(Context | EVD_HARDWARE_MULTISITE);
    } // if (ExecObj.GetStatus () & XS_TS_HardwareMultisite)
    XS_FX_PatternBurstStruct* non_const_this = (XS_FX_PatternBurstStruct*) this;
    return XS_PatExecExecute (BurstID, PatExecMode, DLogCount, Result, Context, IFail, Phase, non_const_this);
}

boolean XS_FX_PatternBurstStruct::
TSPatternExecWait (int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, XS_ExecPhase /* Phase */) const
{
//+     UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " This function has not been updated for UDIG.", NULL, __FILE__, __LINE__);
    XS_FX_PatternBurstStruct* non_const_this = (XS_FX_PatternBurstStruct*) this;
    return XS_PatExecWait (BurstID, PatExecMode, DLogCount, Result, XS_EXEC_PHASE_3, non_const_this);
}

//====================================================================================================
// End of code moved from EVe_MSDIPatternBurst.cxx
//====================================================================================================

//====================================================================================================
// Start of code moved from FX1_PatternExec.cxx
//====================================================================================================

#define EVe_MAX_AG_RPT		65535
#define EVP_IFAIL_ON_MODE   	0x0300
#define EVP_IFAIL_OFF_MODE  	0x0200
#define EVP_PIPELINE_RPT	63
#define EVP_AGEN_END_RPT        128
#define EVe_DPM_USE_AGEN       -2
#define EVe_NO_AGEN            -1
#define EVP_APG_FLAG           0x10
#define EVP_UNSET_APG_FLAG     0x20
#define EVP_DEFAULT_START_ADDR 0
#define EVP_DEFAULT_STOP_ADDR  128

#define EVP_DPACM_LDA           0x80000000
#define EVP_DPACM_SDP           0x40000000
#define EVP_SWCCPM              0x80
#define EVP_SWCDPM              0x40
#define EVP_CPM_MODE 		0x0040
#define EVP_AG_RPT  		0x8
#define EVP_CPM_JMP  		0x2004
#define EVP_CPM_JSR  		0x2006
#define EVP_CPM_RET  		0x3000
#define EVP_FS_INST_FAIL	0x20000   /* TSFS Instruction Fail */
#define EVP_MAX_LAUNCH_SIZE	1024

/* ***************************************************************************** */
/* XS_AG_load_t class TPA code */
/* ***************************************************************************** */
/*
 * Note, any changes to any of the following micro instructions should by
 * sync-ed up with those in EVP_GenerateInstr also.
 */
#define EVP_CPM_LC1  		0x00000180
#define EVP_CPM_LC2  		0x00000280
#define EVP_CPM_LC3  		0x00000480
#define EVP_CPM_COND 		0x00000001
#define EVP_CPM_COND_C1    	0x4
#define EVP_CPM_COND_C2    	0x5
#define EVP_CPM_COND_C3    	0x6
#define EVP_CPM_CJMP  		0x00000004
#define EVP_CPM_DC1  		0x00000100
#define EVP_CPM_DC2  		0x00000200
#define EVP_CPM_DC3  		0x00000400

/* ***************************************************************************** */


/* ***************************************************************************** */

inline bool xs_InDVMMode(EVP_ExecutionMode mode)
{
    return (mode >= EVP_Execute_evX2) ? true : false;
}

static bool xs_needs_to_restore_dpm_restart_vectors = false;

void XS_AG_load_t::
Load (int vsegid, int cpm_address, int &num_cpm_vecs, int dpm_address, int &num_dpm_vecs)
{
    RTTS_TRACE2 (PSEQ_SUPPORT, "Enter XS_AG_load_t::Load (CPMaddr: %d, DPMaddr: %d)", cpm_address, dpm_address);
    int NumCpmUsed = 0;
    int NumDpmUsed = 0;
    boolean status = TRUE;

    int32 SqsoBuff[EVP_MAX_LAUNCH_SIZE];
    int32 SqsaBuff[EVP_MAX_LAUNCH_SIZE];
    int32 SqcnBuff[EVP_MAX_LAUNCH_SIZE];
    char  TrigBuff[EVP_MAX_LAUNCH_SIZE];
    char  WFSourceSelBuff[EVP_MAX_LAUNCH_SIZE];
    char  UseKAlive[EVP_MAX_LAUNCH_SIZE];

    (void) memset (SqsoBuff,  (char) 0, sizeof (SqsoBuff));
    (void) memset (SqsaBuff,  (char) 0, sizeof (SqsaBuff));
    (void) memset (SqcnBuff,  (char) 0, sizeof (SqcnBuff));
    (void) memset (TrigBuff, (char) 0, sizeof (TrigBuff));
    (void) memset (WFSourceSelBuff, (char) 0, sizeof (WFSourceSelBuff));
    (void) memset (UseKAlive, char (FALSE), sizeof (UseKAlive));

    boolean DualVectorMode = FALSE;
    int32 ShiftVal = 0;
    int32 PatSelect = 0;
    int ExecMode = EVP_ExecuteNormal;
    int Pid = 0;
    int Offset = 0;
    if (+LType & EVE_SQ_MASK) {
	int32 cpm_addr = PatternManagement::GetPidAddr (SeqTable.CPMStart.GetPid ());
	ExecMode = PatternManagement::GetExecMode (SeqTable.CPMStart.GetPid ());
	DualVectorMode = xs_InDVMMode ((EVP_ExecutionMode) ExecMode);
	if (DualVectorMode)
	    ShiftVal = 1;
	int patsel_ltype = +LType & EVE_SQ_PATSEL_MASK;
	switch (patsel_ltype) {
	    case EVE_SQ_PATSEL_DSP:
		PatSelect = EVP_SEQ_CPM_PATSEL_DSP;
		break;
	    case EVE_SQ_PATSEL_DXS:
		PatSelect = EVP_SEQ_CPM_PATSEL_DXS;
		break;
	    case EVE_SQ_PATSEL_APG:
	    default:
		PatSelect = EVP_SEQ_CPM_PATSEL_APG;
		break;
	}
    }

    int ToAddr = 0;


    switch (+LType & EVE_SQ_MASK) {
	case EVE_SQ_CPM: {           	/* CPM pattern                            */
	    int cpm_start = (SeqTable.CPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.CPMStart.GetPid ()) >> ShiftVal) + (SeqTable.CPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int cpm_stop  = (SeqTable.CPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.CPMStop.GetPid ())  >> ShiftVal) + (SeqTable.CPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_CPM_PAT | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = dpm_start & EVP_SEQ_DPM_MASK;
	    SqcnBuff[NumDpmUsed++] = (cpm_start & EVP_SEQ_CPM_MASK) | ((cpm_stop & EVP_SEQ_CPM_MASK) << 16) | PatSelect;
	    break;
	}
        case EVE_SQ_CPM_END: {         	/* CPM pattern, last pattern in execution */
	    int cpm_start = (SeqTable.CPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.CPMStart.GetPid ()) >> ShiftVal) + (SeqTable.CPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int cpm_stop  = (SeqTable.CPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.CPMStop.GetPid ())  >> ShiftVal) + (SeqTable.CPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_CPM_PAT | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = EVP_SEQ_END_BIT | (dpm_start & EVP_SEQ_DPM_MASK);
	    SqcnBuff[NumDpmUsed++] = (cpm_start & EVP_SEQ_CPM_MASK) | ((cpm_stop & EVP_SEQ_CPM_MASK) << 16) | PatSelect;
	    break;
	}
        case EVE_SQ_CPMK: {          	/* CPM pattern, followed by a KAP pattern */
	    int cpm_start = (SeqTable.CPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.CPMStart.GetPid ()) >> ShiftVal) + (SeqTable.CPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int cpm_stop  = (SeqTable.CPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.CPMStop.GetPid ())  >> ShiftVal) + (SeqTable.CPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_CPMK_PAT | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = dpm_start & EVP_SEQ_DPM_MASK;
	    SqcnBuff[NumDpmUsed++] = (cpm_start & EVP_SEQ_CPM_MASK) | ((cpm_stop & EVP_SEQ_CPM_MASK) << 16) | PatSelect;
	    break;
	}
        case EVE_SQ_DPM: {          	/* DPM pattern                            */
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_DPM_PAT | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = dpm_start & EVP_SEQ_DPM_MASK;
	    int dpm_cnt = GetDPMCount();
	    SqcnBuff[NumDpmUsed++] = dpm_cnt;
	    break;
	}
        case EVE_SQ_DPM_END: {         	/* DPM pattern, last pattern in execution */
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_DPM_PAT | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = EVP_SEQ_END_BIT | (dpm_start & EVP_SEQ_DPM_MASK);
	    int dpm_cnt = GetDPMCount();
	    SqcnBuff[NumDpmUsed++] = dpm_cnt;
	    break;
	}
        case EVE_SQ_KAP: {          	/* KAP pattern                            */
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_KAP_PAT | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = dpm_start & EVP_SEQ_DPM_MASK; //KAP should NOT have EVP_SEQ_END_BIT
	    int dpm_cnt = GetDPMCount();
	    //int dpm_cnt = dpm_stop - dpm_start + 1; //dpm_cnt; //should move to EvaluateSlice
	    SqcnBuff[NumDpmUsed++] = dpm_cnt;
	    break;
	}
	case EVE_SQ_PKAP: {          	/* PKAP pattern  (dummy pattern)                          */
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_DPM_PAT | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = dpm_start & EVP_SEQ_DPM_MASK;
	    int dpm_cnt = GetDPMCount();
	    SqcnBuff[NumDpmUsed++] = dpm_cnt;
	    break;
	}
        case EVE_SQ_ILDA: {          	/* ILDA pattern flag                      */
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = 0;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_ILDA | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = dpm_start & EVP_SEQ_DPM_MASK;
	    SqcnBuff[NumDpmUsed++] = 0;
	    break;
	}
        case EVE_SQ_DPMOS: {          	/* DPMOS pattern                            */
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_DPMOS | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = dpm_start & EVP_SEQ_DPM_MASK;
	    int dpm_cnt = GetDPMCount();
	    SqcnBuff[NumDpmUsed++] = dpm_cnt;
	    break;
	}
        case EVE_SQ_DPMOS_END: {         	/* DPM pattern, last pattern in execution */
	    int dpm_start = (SeqTable.DPMStart.GetType() == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStart.GetPid ())) + (SeqTable.DPMStart.GetOffset ())) : EVP_DEFAULT_START_ADDR;
	    int dpm_stop  = (SeqTable.DPMStop.GetType()  == XSL_LabelMode) ? ((PatternManagement::GetPidAddr (SeqTable.DPMStop.GetPid ()))  + (SeqTable.DPMStop.GetOffset ()))  : EVP_DEFAULT_STOP_ADDR;
	    SqsoBuff[NumDpmUsed] = EVP_SEQ_DPMOS | (dpm_stop & EVP_SEQ_DPM_MASK);
	    SqsaBuff[NumDpmUsed] = EVP_SEQ_END_BIT | (dpm_start & EVP_SEQ_DPM_MASK);
	    int dpm_cnt = GetDPMCount();
	    SqcnBuff[NumDpmUsed++] = dpm_cnt;
	    break;
	}
	default:
	    break;
    }


    /* write the sequence table vectors */
    if (NumDpmUsed > 0) {
	int ptr = dpm_address;
	for (int ii=0; ii<NumDpmUsed; ii++) {
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_DISABLE_DPASTR_FIX);	// Disable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    evReg.Write (DPASTR, 0, ptr);					// Write the DPASTR, which can be modulo 4
	    evReg.Write (WFCPSYNC, 0, EVr_WFCPSYNC_FX2_ENABLE_DPASTR_FIX);	// Enable the DPASTR fix to set modulo 8 address for FX2 CH Patgen in MD8CH
	    evReg.Write (SQSO, 0, SqsoBuff[ii]);
	    evReg.Write (SQSA, 0, SqsaBuff[ii]);
	    evReg.Write (SQCN, 0, SqcnBuff[ii]);
	    ptr += 4;
	}
    }

    num_cpm_vecs = NumCpmUsed << ShiftVal;    /* need to multiply NumCpmUsed by 2 for DVM */
    num_dpm_vecs = NumDpmUsed * 4;  /* four DPM vector locations for each sequence table entry */

    RTTS_TRACE4 (PSEQ_SUPPORT, "Exit  XS_AG_load_t::Load (CPMaddr: %d (%d), DPMaddr: %d (%d))", 
		 cpm_address, NumCpmUsed, dpm_address, NumDpmUsed);
}

/* ***************************************************************************** */

int XS_AG_load_t::
LoadArray (int vsegid, int cpm_address, int dpm_address, void *Data, int DataSize)
{
    int NumCells = DataSize / sizeof (XS_AG_load_t);
    XS_AG_load_t *aGen = (XS_AG_load_t *) Data;
    int CPMAddress = cpm_address;
    int DPMAddress = dpm_address;
    int num_cpm_vecs = 0;
    int num_dpm_vecs = 0;
    xs_needs_to_restore_dpm_restart_vectors = true;
    /* load arrays into memory */
    for (int ii = 0; ii < NumCells; ii++) {
	aGen[ii].Load (vsegid, CPMAddress, num_cpm_vecs, DPMAddress, num_dpm_vecs);
        CPMAddress += num_cpm_vecs;
        DPMAddress += num_dpm_vecs;
    }
    return CPMAddress - cpm_address;
}

// ***************************************************************************** 

void xs_update_sot(int segid, XS_AG_load_t *data, int pid, int row_offset, int num_rows)
{
    int dpm_addr = PatternManagement::GetPidAddr(pid) + (row_offset * 4);
    int ncpm = 0, ndpm = 0;
    for (int ii = 0; ii < num_rows; ii++) {
        data[row_offset + ii].Load(segid, -1, ncpm, dpm_addr, ndpm);
        dpm_addr += ndpm;
    }
}

//====================================================================================================
// End of code moved from FX1_PatternExec.cxx
//====================================================================================================

//====================================================================================================
//UDIG+
// UDIG: XS_FX_PatternExec
//====================================================================================================
int XS_FX_PatternExec::
evP_DmsdProcessPattID (int slice, EVP_ExecutionMode mode, int old_pid, int NumVecs, ev_PT_patt_load_phases phase)
{
    UTLBurstExecSupport burstSupport_new(m_burstId);

    if (phase == EVr_LOAD_SEQTABLE) {
        /* DPM Sequence Table */
        int NumDPMVecs = NumVecs * 4;       /* each seq table entry consumes 4 DPM data vectors */
        if (old_pid > 0) {                  /* Check validity & size */
            int pid_size = ev_PT_size (TPA_0, EVr_PID, old_pid, NULL, NULL);
            int pid_addr = 0;
            // check if there is a need for mod 8 boundary and retrieve pid_addr if necessary
            boolean need_mod8_allocation = XS_NeedsModulo8AddressAlignment();
            if (need_mod8_allocation)
                pid_addr = ev_PT_size (TPA_0, EVr_BASE_ADDRESS, old_pid, NULL, NULL);
            // check for increase in size or mod8 boundary requirement change
            if (pid_size < NumDPMVecs || (need_mod8_allocation && pid_addr%8)) {
                if (pid_size < EVe_RTTS_ERRORS) {

                    // Removed for Unison drivers.
                    // Since there are no callers of GetPatternPid() that use the return value as an EVO_PatSetup pointer,
                    // there is no need to store EVO_PatSetup pointers in the PID table under the sequence pid.
                    //
                    // EV_CURTP->ResetPatternPid(seq_pid);
                    // IntArray &deadPids = EV_CURTP -> Stage2 () -> GetDeadPIDs ();
                    // int next_index = deadPids.FindEmpty ();
                    // deadPids[next_index] = seq_pid;

                    ev_PT_dealloc (old_pid);
                }
                old_pid = 0;
            }
        }
        if (old_pid == 0) {
//+             const char *thread_name = burstSupport.GetThreadName();
            StringS temp_thread_name = burstSupport_new.GetName();
            const char *thread_name = temp_thread_name;
            tr_assert (thread_name != NULL);
            char *buff = (char *)&(EVt_DPR_NAME -> returns.attr);
            tr_assert (buff != NULL);
            sprintf (buff, "evSEQ_%s", EV_NS(thread_name));
//+             //old_pid = ev_PT_alloc (0, EVr_SEQ_TABLE, NumDPMVecs, EVr_PT_NO_PMID, (int32) phase, mode);
            old_pid = ev_PT_alloc (slice, EVr_SEQ_TABLE, NumDPMVecs, EVr_PT_NO_PMID, (int32) phase, mode);
            if ((old_pid > 0) && (old_pid < EVe_RTTS_ERRORS)) {

                // Removed for Unison drivers.
                // Since there are no callers of GetPatternPid() that use the return value as an EVO_PatSetup pointer,
                // there is no need to store EVO_PatSetup pointers in the PID table under the sequence pid.
                //
                // EVO_PatSetup* pat_setup = thread->GetPatSetup();
                // EV_CURTP->SetPatternPid(old_pid, pat_setup);
            }
            else {
//+                 evP_ProcessPidError ((ev_tpa_num)0, old_pid, EVr_SEQ_TABLE, NumDPMVecs, thread_name, NULL);
                old_pid = 0;	// Reset the pid, as could not be allocated
            }
        }
    }
    return old_pid;
}
// ***************************************************************************** 

ExecSetupPerSegments::
ExecSetupPerSegments (EVP_ExecutionMode exec_mode) :
    NumVSegments (0),
    ExecMode (exec_mode)
{
    for (int index = 0; index < EV_MAX_VSEGMENTS_PER_THREAD; index++) {
	VSegmentIds [index] = -1;
	ExecSetups [index] = NULL;
    }
}

/* ***************************************************************************** */

ExecSetupPerSegments::
~ExecSetupPerSegments ()
{
    Zap ();
}






/* ***************************************************************************** */

VFlatArray *ExecSetupPerSegments::
GetExecSetupForVSegment (int32 vsegment, boolean lCreateIfNotAvailable) const
{
    VFlatArray *return_addr = NULL;
    int index = FindIndexForVSegment (vsegment);
    if (index != -1) {
	return_addr = ExecSetups[index];
    }
    if ((return_addr == NULL) && (lCreateIfNotAvailable == TRUE)) {
	ExecSetupPerSegments *non_const_this = (ExecSetupPerSegments *) this;
	index = non_const_this -> AddVSegmentId (vsegment);
	if (index != -1) {
	    return_addr = ExecSetups[index];
	}
    }
    return (return_addr);
}

/* ***************************************************************************** */

void ExecSetupPerSegments::
Zap ()
{
    for (int index = 0; index < EV_MAX_VSEGMENTS_PER_THREAD; index++) {
	ZapIndex (index);
    }
    NumVSegments = 0;
}

/* ***************************************************************************** */

void ExecSetupPerSegments::
ZapIndex (int32 index)
{
    if ((index >= 0) && (index < EV_MAX_VSEGMENTS_PER_THREAD)) {
	VSegmentIds[index] = -1;
	if (ExecSetups[index] != NULL) {
	    delete (ExecSetups[index]);
	    ExecSetups[index] = NULL;
	}
    }
}

/* ***************************************************************************** */

int32 ExecSetupPerSegments::
FindIndexForVSegment (int32 vsegment) const
{
    for (int index = 0; index < NumVSegments; index++) {
	if (VSegmentIds[index] == vsegment) {
	    return (index);
	}
    }
    return (-1);
}

/* ***************************************************************************** */

int32 ExecSetupPerSegments::
AddVSegmentId (int32 vsegment)
{
    int index = 0;
    for (index = 0; index < EV_MAX_VSEGMENTS_PER_THREAD; index++) {
	if ((VSegmentIds[index] == -1) || (VSegmentIds[index] == vsegment)) {
	    break;
	}
    }
    // There are no space for adding new VSegmentId
    if (index >= EV_MAX_VSEGMENTS_PER_THREAD) {
	return (-1);
    }
    // Update the NumVSegments, if more virtual segments are created
    if (index >= NumVSegments) {
	NumVSegments = index + 1;
    }
    if (VSegmentIds[index] == vsegment) {
	// Clear the earlier Setup
	ZapIndex (index);
    }
    // Update the VSegmentId and ExecSetups array
    VSegmentIds[index] = vsegment;
    int32 SizeOfObject = (ExecMode == EVP_ExecuteNormal) ? sizeof (EVP_ExecType) : sizeof (EVP_X2ExecType);
    tr_assert (SizeOfObject > 0);
    ExecSetups[index] = new VFlatArray (SizeOfObject);
    tr_assert (ExecSetups[index] != NULL);
    return (index);
}

/* ***************************************************************************** */

void ExecSetupPerSegments::
DebugDump (FILE *fp, int32 indent) const
{
#if 0
    fprintf (fp, "%sDebugDump of ExecSetupPerSegments :\n", EV_NS(ev_Indent (indent)));
    fprintf (fp, "%sNumVSegments = %d\n", EV_NS(ev_Indent (indent)), NumVSegments);
    for (int index = 0; index < EV_MAX_VSEGMENTS_PER_THREAD; index++) {
	VFlatArray *ExecSetup = ExecSetups[index];
	fprintf (fp, "%sVSegmentIds[%2d] = %4d, ExecSetups[%2d] = 0x%08X\n", EV_NS(ev_Indent (indent)), index, VSegmentIds[index], index, ExecSetup);
	if (ExecSetup != NULL) {
	    int NumExecSetups = ExecSetup -> LargestDefined () + 1;
	    fprintf (fp, "%sNumExecSetups = %d\n", EV_NS(ev_Indent (indent)), NumExecSetups);
	    for (int ii = 0; ii < NumExecSetups; ii++) {
		fprintf (fp, "%sTester Specific PatternExecSetup [%d] :\n", EV_NS(ev_Indent (indent + 1)), ii);
		if (ExecMode == EVP_ExecuteNormal) {
		    EVP_ExecType &exec_obj = (EVP_ExecType &)((*ExecSetup)[ii]);
		    exec_obj.DebugDump (fp, indent + 2);
		}
		else {
		    EVP_X2ExecType &exec_obj = (EVP_X2ExecType &)((*ExecSetup)[ii]);
		    exec_obj.DebugDump (fp, indent + 2);
		}
	    }
	}
    }
#endif
}


