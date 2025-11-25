/* ***************************************************************************** */
// Vx6_ExecSupport.cxx
// This file holds all the common pattern execution services
// for both the VX6 SVM and DVM pattern execs.
/* ***************************************************************************** */
#include <string.h>
#include <alloca.h>
#include <sched.h>
#ifndef RUNTIMEDATA_HXX
#endif
#include "Vx6_PatternExec.hxx"
#include "string.h"
#include "UTL_CommonPatExec.h"
#include <tpa_stage3.h>
#if defined(TPA)
#include <reg_exceptions.h>
#include <byteswap.h>
#else			/* #if defined(TPA) */
#include <TestProg_TRIL.hxx>
#endif			/* #else .. #if defined(TPA) */
/* ***************************************************************************** */

#define EVP_FS_INST_FAIL	0x20000		/* TSFS Instruction Fail */
#define EVP_MAX_TSSOF		0xFFFF		/* maximum TSSOF setting */
#define EVP_BoardBitMask	(NumberOfBitsPerUnsigned32 - 1)

#if defined(TPA)
#define EV_FLAG_PIPE_STAGES 40
#define EV_FLAG_PIPE_DELAY  (EV_FLAG_PIPE_STAGES * 10e-6)

/* ***************************************************************************** */
/* New Execute methods and its support method                                    */
/* ***************************************************************************** */

static ev_PackedSiteInfo ev_Vx6_EntryActiveSites;



boolean lGlobalCheckEarlySegmentStop = FALSE;
int lFastTSSMODERead = -1;
ev_GlobalAllPinReadStruct evTSSMODE_AllPinReadStruct = { TSSMODE, ev_ReadAllInstancePerSystem, { TSSTAT, FIRST_REG } };
extern const int32 EV_FX1_PATGEN_DISCREPANCY_BIT = 0x10000000;	// Used by FX1_ev_tester_config.cxx
int32 EV_FX1_patgen_discrepancy_data = 0x0;	                // Used by FX1_ev_tester_config.cxx


/* ev_CheckToStopPattern is defined in pattern_exec.hxx and used elsewhere. */
ev_PattSysStatus ev_CheckToStopPattern (bool lCheckHWMSCxt)
{
    ev_PattSysStatus ret = EVp_PAT_STOPPED;
    bool hwms_cxt = false;
    if (lCheckHWMSCxt == true) {
	int active_SegmentContextId = cxt -> GetSegmentContextId ();
	if (active_SegmentContextId > 0) {
	    ev_VSegmentInfo_struct *info = cxt -> GetSegmentContext (active_SegmentContextId);
	    if (info != NULL) {
		hwms_cxt = info -> HasHardwareMultisite ();
	    } // if (info != NULL)
	} // if (active_SegmentContextId > 0)
    } // if (lCheckHWMSCxt == true)
    if (hwms_cxt == false) {
	int32 tssmode = evReg.Read (TSSMODE, 0);
	if (tssmode & EVr_AC_BUSY_BIT) { // pattern system is still running
	    if (tssmode & EVr_AC_KAP_BUSY) {
		ret = EVp_PAT_KAP_RUNNING;
		return ret;
	    }
	    // Force the pattern to stop
	    ret = EVp_PAT_UNABLE_FORCE_STOP;
	    evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT);
	    for (int ii = 0; ii < 1000; ii++) {
		tssmode = evReg.Read(TSSMODE, 0);
		if ((tssmode & EVr_AC_BUSY_BIT) == 0) {
		    ret = EVp_PAT_FORCE_STOP;
		    break;
		}
	    }
	    evReg.Write(IGTSMD, 0, EVr_AC_RESET_CONT_FLAG); // reset CONT ON Flag.
	}
    } // if (hwms_cxt == false)
    else {
	enum ev_busy_status {
	    ev_virgin_busy_status     = 0x0,
	    ev_pattern_not_running    = 0x1,
	    ev_keep_alive_running     = 0x2,
	    ev_non_keep_alive_running = 0x4
	};
	ev_busy_status busy_status = ev_virgin_busy_status;
	{ // Start of contex to save the SEGEN value
	    ev_CacheSegEnableContext SegEnCxt; // Save[/Restore] the SEGEN context upon construction[/destruction]
	    ev_SiteIterator loaded_sites_iter (cxt -> GetLoadedSites ());
	    for (int site = loaded_sites_iter.Start(); !loaded_sites_iter.Done(); site = loaded_sites_iter.Next()) {
		// Set the segment enable for current site
		evReg.Write (VSITEEN, 0, site);
		int32 tssmode = evReg.Read (TSSMODE, 0);
		if (tssmode & EVr_AC_BUSY_BIT) { // pattern system is still running
		    if (tssmode & EVr_AC_KAP_BUSY) {
			busy_status = (ev_busy_status)(busy_status | ev_keep_alive_running);
		    } // if (tssmode & EVr_AC_KAP_BUSY)
		    else {
			busy_status = (ev_busy_status)(busy_status | ev_non_keep_alive_running);
		    } // else part of if (tssmode & EVr_AC_KAP_BUSY)
		} // if (tssmode & EVr_AC_BUSY_BIT)
		else {
		    busy_status = (ev_busy_status)(busy_status | ev_pattern_not_running);
		} // else part of if (tssmode & EVr_AC_BUSY_BIT)
	    } // for (site = loaded_sites_iter.Start(); ...)
	} // End of context to restore the SEGEN value
	// Step 2: If any site was running KeepAlive, set the return status to that (to start with)
	if (busy_status & ev_keep_alive_running) {
	    ret = EVp_PAT_KAP_RUNNING;
	} // if (busy_status & ev_keep_alive_running)
	// Step 3 : Identify whether there is different busy status per site or not
	int num_different_busy_status = 0;
	if (busy_status & ev_pattern_not_running) num_different_busy_status++;
	if (busy_status & ev_keep_alive_running) num_different_busy_status++;
	if (busy_status & ev_non_keep_alive_running) num_different_busy_status++;
	// Step 4 : Check whether there is any change between previous pattern burst and current pattern burst
	bool lChangeInPatternBurstMode = false;
	if (num_different_busy_status <= 1) {
	    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup ();
	    if (ev_ExecCache.IsHWMSMode () != ev_ExecCache.WasHWMSMode ()) {
		lChangeInPatternBurstMode = true;
	    } // if (ev_ExecCache.IsHWMSMode () != ev_ExecCache.WasHWMSMode ())
	} // if (num_different_busy_status <= 1)
	// Step 5 : If any non KeepAlive was found OR mix of busy status was found, abort the pattern system
	if ((busy_status & ev_non_keep_alive_running) || (num_different_busy_status > 1) || (lChangeInPatternBurstMode == true)) {
	    // Force the pattern to stop
	    ret = EVp_PAT_UNABLE_FORCE_STOP;
	    evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT);
	    for (int ii = 0; ii < 1000; ii++) {
		int32 tssmode = evReg.Read(TSSMODE, 0);
		if ((tssmode & EVr_AC_BUSY_BIT) == 0) {
		    ret = EVp_PAT_FORCE_STOP;
		    break;
		} // if ((tssmode & EVr_AC_BUSY_BIT) == 0)
	    } // for (int ii = 0; ...)
	    evReg.Write(IGTSMD, 0, EVr_AC_RESET_CONT_FLAG); // reset CONT ON Flag.
	} // if ((busy_status & ev_non_keep_alive_running) || ...)
    } // else part of if (hwms_cxt == false)
    return ret;   
} // ev_CheckToStopPattern (...)

/* ***************************************************************************** */

// Copy of IsDVMExecMode defined in EV_Attr.cxx (not available on TPA)
boolean TPA_IsDVMExecMode (EVP_ExecutionMode mode)
{
    boolean status = FALSE;
    switch (mode) {
	case EVP_Execute_evX2:
	case EVP_Execute_evX4:
	case EVP_Execute_evX6:
	case EVP_Execute_evX8:
	    status = TRUE;
	    break;
	case EVP_ExecuteNormal:
	default:
	    break;
    }
    return (status);
}



/* ***************************************************************************** */

#define eve_ExNorm	2
#define eve_ExOF	3
#define eve_ExNB	4

#define eve_ExecuteCont    5
#define eve_ExecuteSOF     6

/* ***************************************************************************** */


#endif			/* #if defined(TPA) */

/* ***************************************************************************** */
/*                    Class : PSeqBoardsPerSiteSegment                           */
/* ***************************************************************************** */

PSeqBoardsPerSiteSegment::
PSeqBoardsPerSiteSegment () :
    PSeqId (-1),
    Site (ev_NoSite),
    NumBoardsUsed (0),
    VSegmentId (EVr_PT_INVALID_VSEGID)
{
    memset (BoardsData,       0, sizeof (BoardsData));
    memset (DproBoards,       0, sizeof (DproBoards));
    memset (Fails16Mask,      0, sizeof (Fails16Mask));
    memset (Fails8_00_07Mask, 0, sizeof (Fails8_00_07Mask));
    memset (Fails8_08_15Mask, 0, sizeof (Fails8_08_15Mask));
}

/* ***************************************************************************** */

PSeqBoardsPerSiteSegment &PSeqBoardsPerSiteSegment::
operator= (const PSeqBoardsPerSiteSegment &other)
{
    PSeqId        = other.PSeqId;
    Site          = other.Site;
    VSegmentId    = other.VSegmentId;
    NumBoardsUsed = other.NumBoardsUsed;
    memcpy (BoardsData,       other.BoardsData,       sizeof (BoardsData));
    memcpy (DproBoards,       other.DproBoards,       sizeof (DproBoards));
    memcpy (Fails16Mask,      other.Fails16Mask,      sizeof (Fails16Mask));
    memcpy (Fails8_00_07Mask, other.Fails8_00_07Mask, sizeof (Fails8_00_07Mask));
    memcpy (Fails8_08_15Mask, other.Fails8_08_15Mask, sizeof (Fails8_08_15Mask));

    return (*this);
}

/* ***************************************************************************** */

int32 PSeqBoardsPerSiteSegment::
GetPSeqId () const
{
    return (PSeqId);
}

/* ***************************************************************************** */

ev_SiteNumber PSeqBoardsPerSiteSegment::
GetSiteNumber () const
{
    return (Site);
}

/* ***************************************************************************** */

int32 PSeqBoardsPerSiteSegment::
GetVSegmentId () const
{
    return (VSegmentId);
}

/* ***************************************************************************** */

boolean PSeqBoardsPerSiteSegment::
IsBoardUsed (int32 board_index) const
{
    boolean return_value = FALSE;
    if ((board_index >= 0) && (board_index < MAX_CPM_BOARDS)) {
	int32 BoardsDataIndex = board_index / NumberOfBitsPerUnsigned32;
	int32 BitPosition     = board_index & EVP_BoardBitMask;
	return_value = (BoardsData[BoardsDataIndex] & (0x1 << BitPosition)) ? TRUE : FALSE;
    }
    return (return_value);
}

/* ***************************************************************************** */

boolean PSeqBoardsPerSiteSegment::
IsBoardDpro (int32 board_index) const
{
    boolean return_value = FALSE;
    if ((board_index >= 0) && (board_index < MAX_CPM_BOARDS)) {
	int32 BoardsDataIndex = board_index / NumberOfBitsPerUnsigned32;
	int32 BitPosition     = board_index & EVP_BoardBitMask;
	return_value = (DproBoards[BoardsDataIndex] & (0x1 << BitPosition)) ? TRUE : FALSE;
    }

    return (return_value);
}

/* ***************************************************************************** */

unsigned32 PSeqBoardsPerSiteSegment::
GetFails16Mask (int32 board_index) const
{
    if ((board_index >= 0) && (board_index < MAX_CPM_BOARDS)) {
	return (Fails16Mask[board_index]);
    }
    return (0);
}

/* ***************************************************************************** */

unsigned32 PSeqBoardsPerSiteSegment::
GetFails8Mask (int32 board_index, int32 TCh) const
{
    if ((board_index >= 0) && (board_index < MAX_CPM_BOARDS)) {
	if (TCh & 0x8) {
	    return (Fails8_08_15Mask[board_index]);
	}
	else {
	    return (Fails8_00_07Mask[board_index]);
	}
    }
    return (0);
}


/* ***************************************************************************** */

int32 PSeqBoardsPerSiteSegment::
NextUsedNonDproBd (int32 start_board_index) const
{
    int32 return_value = -1;
    for (int32 ii = start_board_index + 1; ii < MAX_CPM_BOARDS; ii++) {
	int32 BoardsDataIndex = ii / NumberOfBitsPerUnsigned32;
	int32 BitPosition     = ii & EVP_BoardBitMask;
	if (BoardsData[BoardsDataIndex] & (0x1 << BitPosition) 
		&& ((DproBoards[BoardsDataIndex] & (0x1 << BitPosition)) == 0) ) {
	    return_value = ii;
	    break;
	}
    }
    return (return_value);
}

/* ***************************************************************************** */

void PSeqBoardsPerSiteSegment::
Init (int32 pseq_id, ev_SiteNumber site, int32 vseg_id)
{
    PSeqId     = pseq_id;
    Site       = site;
    VSegmentId = vseg_id;
}

/* ***************************************************************************** */

boolean PSeqBoardsPerSiteSegment::
SetBoardUsed (int32 board_index, unsigned32 f16_mask, unsigned32 f8_00_07mask, unsigned32 f8_08_15mask)
{
    boolean return_value = FALSE;
    if ((board_index >= 0) && (board_index < MAX_CPM_BOARDS)) {
	return_value = TRUE;
	int32 BoardsDataIndex = board_index / NumberOfBitsPerUnsigned32;
	int32 BitPosition     = board_index & EVP_BoardBitMask;
	if ((BoardsData[BoardsDataIndex] & (0x1 << BitPosition)) == 0) {
	    BoardsData[BoardsDataIndex] |= (0x1 << BitPosition);
	    Fails16Mask[board_index] = f16_mask;
	    Fails8_00_07Mask[board_index] = f8_00_07mask;
	    Fails8_08_15Mask[board_index] = f8_08_15mask;
	    NumBoardsUsed++;
	}
	else {
	    Fails16Mask[board_index] |= f16_mask;		// Update the FAILS16 mask
	    Fails8_00_07Mask[board_index] |= f8_00_07mask;	// Update the FAILS8 mask (For lower 8 TCh)
	    Fails8_08_15Mask[board_index] |= f8_08_15mask;	// Update the FAILS8 mask (For upper 8 TCh)
	}
    }
    return (return_value);
}

/* ***************************************************************************** */

boolean PSeqBoardsPerSiteSegment::
SetBoardUsedForTCh (int32 tch_index)
{
    boolean return_value = FALSE;
    if ((tch_index >= 0) && (tch_index < MAX_TESTER_PINS)) {
	int32 BoardIndex = tch_index >> 4;
	unsigned32 f16Mask = 0x3 << ((tch_index & 0xF) << 1);
	unsigned32 f8_00_07Mask = 0, f8_08_15Mask = 0;
	if (tch_index & 0x8) {
	    f8_08_15Mask = 0xF << ((tch_index & 0x7) << 2);
	}
	else {
	    f8_00_07Mask = 0xF << ((tch_index & 0x7) << 2);
	}
	return_value = SetBoardUsed (BoardIndex, f16Mask, f8_00_07Mask, f8_08_15Mask);
    }
    return (return_value);
}


/* ***************************************************************************** */

#if defined(TPA)
void PSeqBoardsPerSiteSegment::
CheckCompletion (int32 pgid)
{
    if ((NumBoardsUsed < 1) && (Site != ev_NoSite) && (VSegmentId != EVr_PT_INVALID_VSEGID) && (PSeqId >= 0)) {
				/* A program without segments will not have segment
				   classes defined by the patterns, thus there will
				   be no board information here. We need to update it
				   to match the pgid */
	int Pin;
	evPin TempPin;
        TPAPinIterator PinLoop (pgid);
	while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
            TempPin.Set (Pin);
            int t_pin = TempPin.MapToTestCh (Site);
	    SetBoardUsedForTCh (t_pin);
	}
	if (cxt -> FLMYRes >= 0)
	    SetBoardUsedForTCh (cxt -> FLMYRes);
    }
}
#endif				/* #if defined(TPA) */

/* ***************************************************************************** */

void PSeqBoardsPerSiteSegment::
DebugDump (FILE *fp, int32 indent) const
{
    fprintf (fp, "%sStart of DebugDump of PSeqBoardsPerSiteSegment :\n", EV_NS(ev_Indent(indent)));
    fprintf (fp, "%sPSeqId (SEGCXT Id) = %d, Site = %d, VSegmentId = %d, NumBoardsUsed = %d\n", EV_NS(ev_Indent(indent + 1)), PSeqId, Site, VSegmentId, NumBoardsUsed);
    fprintf (fp, "%s  666655555555554444444444333333333322222222221111111111           \n", EV_NS(ev_Indent (indent + 1)));
    fprintf (fp, "%s  3210987654321098765432109876543210987654321098765432109876543210 \n", EV_NS(ev_Indent (indent + 1)));
    fprintf (fp, "%s  ", EV_NS(ev_Indent (indent + 1)));
    int ii = 0;
    for (ii = (MAX_CPM_BOARDS - 1); ii >= 0; ii--)
	if (IsBoardUsed (ii))
	    fprintf (fp, "|");
	else
	    fprintf (fp, ".");
    fprintf (fp, "\n");
    fprintf (fp, "%s  ", EV_NS(ev_Indent (indent + 1)));
    for (ii = (MAX_CPM_BOARDS - 1); ii >= 0; ii--)
	if (IsBoardDpro (ii))
	    fprintf (fp, "+");
	else
	    fprintf (fp, ".");
    fprintf (fp, "\n");
    fprintf (fp, "%s%5s | %11s | %16s | %16s\n",
	     EV_NS(ev_Indent(indent + 1)), EV_NS("Board"), EV_NS("Fails16Mask"), EV_NS("Fails8_00_07Mask"), EV_NS("Fails8_08_15Mask"));
    fprintf (fp, "%s%5s | %11s | %16s | %16s\n",
	     EV_NS(ev_Indent(indent + 1)), EV_NS("-----"), EV_NS("-----------"), EV_NS("----------------"), EV_NS("----------------"));
    for (ii = 0; ii < MAX_CPM_BOARDS; ii++) {
	if (Fails16Mask[ii] != 0) {
	    fprintf (fp, "%s%5d |  0x%08X |       0x%08X |       0x%08X\n", EV_NS(ev_Indent(indent + 1)),
		     ii, Fails16Mask[ii], Fails8_00_07Mask[ii], Fails8_08_15Mask[ii]);
	}
    }
    fprintf (fp, "%sEnd of DebugDump of PSeqBoardsPerSiteSegment\n", EV_NS(ev_Indent(indent)));
}

/* ***************************************************************************** */

Vx6_pat_exec_comm_struct &Vx6_pat_exec_comm_struct::
GetComm ()
{
    tr_assert (sizeof (Vx6_pat_exec_comm_struct) == sizeof (ev_pattern_exec_comm_struct));
    return *((Vx6_pat_exec_comm_struct *) &EVt_DPR_NAME->ExecComm);
}

/* ***************************************************************************** */

#if defined(TPA)


/* ***************************************************************************** */
/* Datalog service routines */

static ev_RTLS_func_results evPassFailEnums[16][2] = {
	/* Pass */		/* Fail */
        FR_DONT_CARE,           FR_DONT_CARE,             /* EV_NOA       0  */ 
	PASS_EDGE_FLOAT,	FAIL_EDGE_FLOAT,	  /* EV_ES_FLOAT  1  */   
	PASS_EDGE_LOW,		FAIL_EDGE_LOW,		  /* EV_ES_LOW    2  */   
	PASS_EDGE_HI,		FAIL_EDGE_HI,		  /* EV_ES_HIGH   3  */   
	PASS_VALID_LEVEL,	FAIL_VALID_LEVEL,	  /* EV_OW_VALID  4  */   
	PASS_FLOAT_WINDOW,	FAIL_FLOAT_WINDOW,	  /* EV_OW_FLOAT  5  */   
	PASS_ACTIVE_WINDOW_LOW,	FAIL_ACTIVE_WINDOW_LOW,	  /* EV_OW_LOW    6  */   
	PASS_ACTIVE_WINDOW_HI,	FAIL_ACTIVE_WINDOW_HI,	  /* EV_OW_HIGH   7  */   
	PASS_EDGE_VALID,	FAIL_EDGE_VALID,	  /* EV_ES_VALID  8  */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      9  */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      10 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      11 */   
	FR_DONT_CARE,   	FR_DONT_CARE,		  /* EV_WIN       12 */   
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* INVALID      13 */ 
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* EV_ESHI      14 */
	FR_INVALID_RESULT,	FR_INVALID_RESULT,	  /* EV_ESLI      15 */
};
static ev_RTLS_func_results evPassFailEnumsWin[4] = {
        FR_DONT_CARE,
	FAIL_ACTIVE_WINDOW_LOW,
	FAIL_ACTIVE_WINDOW_HI,
	FAIL_FLOAT_WINDOW
};


#define EVP_SEQ_CPM_PATSEL_MASK 0xC0000000


inline void evCheckMasterMask(int32 t_pin, int32 &FailBits)
{
    if (evReg.Read (FAPFMSK, t_pin) & 1)
	FailBits = 0;
}

/* ***************************************************************************** */

struct proc_fails_struct {
    int32 seg;
    int32 count;
    int32 site;
    int32 nsegs;
    int num_chans;
    unsigned32 bdmaska;
    unsigned32 bdmaskb;
    int32 bdinfo;
    int32 seg_n;
    EVP_ExecutionMode exec_mode;
    int32 *attr;
    int bd_tch;
    int32 cpm_log;
    int32 dpm_addr;

    proc_fails_struct() :
	seg (ev_MaxSegment),
	count (-1),
	site (ev_MaxSite),
	nsegs (0),
	num_chans (0),
	bdmaska (0),
	bdmaskb (0),
	bdinfo (-1),
	seg_n (-1),
	exec_mode (EVP_END_EXECUTE_MODE),
	attr (NULL),
	bd_tch (-1),
	cpm_log(-1),
	dpm_addr(-1)
    {};
};


void Vx6_pat_exec_comm_struct::
SetFacbResetTime (double early_reset_time)
{
    EarlyFacbResetTime = early_reset_time;
}


#else
/* ***************************************************************************** */
/* Ev_exec code */

#if defined(PHASE_EXEC_LIB)

#include <ev_datalog.hxx>
#endif			/* #else ... #if !defined(PHASE_EXEC_LIB) */

#endif

/* ***************************************************************************** */
