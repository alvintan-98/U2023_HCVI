/*
 *XS_ExecSupport.cpp
 *
 *  Created on: Feb 24, 2011
 *      Author: cjones
 */
// The following define is required to pick up the right set of register names from the following include files.
// In legacy Envision, this value was set in /vobs/src/4gl/class/pattern_exec/FX1/ST_Makefile.

#ifdef PHASE_EXEC_LIB
#undef PHASE_EXEC_LIB
#endif

#ifdef EXEC_LIB
#undef EXEC_LIB
#endif

#ifndef TPA
#define TPA    1
#endif

#ifndef PHASE_TPA
#define PHASE_TPA 1
#endif
//#include "tester_config.h"

#include <string.h>
#include <alloca.h>
#include <sched.h>
#ifndef RUNTIMEDATA_HXX
#endif
#include <tpa_stage3.h>
#include <rtts_stubs.h>

#include <reg_exceptions.h>
#include <byteswap.h>

#include <XS_ExecSupport.h>
#include "XS_WFCompiler.h"
#include "UTLErrorHandler.hxx"
#include "XS_Utilities.h"

static struct {
    char Token;
    ev_RTLS_func_results EnumVal;
} evFailChars[] = {
{       '.',    FR_DONT_CARE              },    // 0
{       '.',    PASS_ACTIVE_WINDOW_LOW    },
{       '.',    PASS_ACTIVE_WINDOW_HI     },
{       '.',    PASS_EDGE_LOW_FLOAT       },
{       '.',    PASS_EDGE_HI_FLOAT        },
{       '.',    PASS_EDGE_LOW             },    // 5
{       '.',    PASS_EDGE_HI              },
{       '.',    PASS_EDGE_FLOAT           },
{       '.',    PASS_FLOAT_WINDOW         },
{       '.',    PASS_VALID_LEVEL          },
{       '.',    PASS_EDGE_VALID           },    // 10
{       'F',    FAIL_ACTIVE_WINDOW_LOW    },
{       'F',    FAIL_ACTIVE_WINDOW_HI     },
{       'F',    FAIL_EDGE_LOW             },
{       'F',    FAIL_EDGE_LOW_FLOAT       },
{       'F',    FAIL_EDGE_HI              },    // 15
{       'F',    FAIL_EDGE_HI_FLOAT        },
{       'F',    FAIL_EDGE_FLOAT           },
{       'F',    FAIL_FLOAT_WINDOW         },
{       'F',    FAIL_VALID_LEVEL          },
{       'F',    FAIL_EDGE_VALID           },    // 20
{       'F',    FR_INVALID_RESULT         },
{       'F',    MULTIPLE_STROBES_FAILED   },
{       '.',    MULTIPLE_STROBES_PASSES   },
{       '.',    PASS_NONDETERMINISTIC     },
{       'F',    FAIL_NONDETERMINISTIC     },    // 25
{       'F',    FAIL_LEVEL_HI_THAN_CVL    },
{       'F',    FAIL_LEVEL_LOW_THAN_CVH   },
{       'F',    FAIL_TRISTROBE_LEVEL_HI_THAN_CVH  },
{       'F',    FAIL_TRISTROBE_LEVEL_LOW_THAN_CVL }
};

static int g_BurstId = -1;

/* ***************************************************************************** */

#define EV_FLAG_PIPE_STAGES 40
#define EV_FLAG_PIPE_DELAY  (EV_FLAG_PIPE_STAGES * 10e-6)

static bool xs_ExecuteInSim = false;

void XS_SetExecuteInSim(bool ena)
{
    xs_ExecuteInSim = ena;
}

// ***************************************************************************** 
// The following class is used to remove segment 15 from SEGEN when starting a
// pattern execution. The boards in segment 15 must be enabled but we do not want
// them executing during the burst. They are available for non pattern execution.

class xs_SegmentScope
{
public:
    xs_SegmentScope();
    ~xs_SegmentScope();
private:
    int cached_value;
};

xs_SegmentScope::xs_SegmentScope() : cached_value(ev_conf.GetCachedSEGEN())
{
    evReg.Write(SEGEN, 0, 0x10000 | (cached_value & 0x7FFF));
}

xs_SegmentScope::~xs_SegmentScope()
{
    evReg.Write(SEGEN, 0, 0x10000 | cached_value);
}

/* ***************************************************************************** */
/* New Execute methods and its support method                                    */
/* ***************************************************************************** */
EVP_ExecutionMode GetExecutionMode(const UTLDigitalSlice& digSlice)
{
    return (digSlice.GetDataRatio() == 2) ? EVP_Execute_evX2 : EVP_ExecuteNormal;
}

static int SavedDLogCount = 0;

static UTL::Sites ev_EntryActiveSites;

static void ev_CaptureActiveSites()
{
    ev_EntryActiveSites = ActiveSites;
}

static boolean ev_RestoreActiveSites()
{
    if (ActiveSites != ev_EntryActiveSites) {
        RunTime.SetActiveSites(ev_EntryActiveSites);
        return TRUE;
    }
    return FALSE;
}

/* XS_SyncToActiveSites is defined in pattern_exec.hxx and used elsewhere. */
void XS_SyncToActiveSites(boolean IsEntry)
{
	// The PatternSetup PinMode panel and DIGITAL.SetCompareMode driver call manipulate the compare mask bits in FAFMTMD. The rule between the two is last executed wins.
	// SyncToActiveSites and the user SetActivePins service manipulate FAPFM. So the compare mask StoredState masks all pins of the PatternSetup using FAPFM
	// and the sites are re-enabled by calling the active PatternSetup SetActivePins service directly. That way the user defined pin scope is used to re-enabled sites.
    ev_PackedSiteInfo &LastActiveSites = GlobalSectionInfo.GetActiveSectionLastActiveSites(); /* Get LastActiveSites for the active section (AS) */
    ev_SiteInfo &ActiveSites = cxt->ActiveSites;
    ev_SiteInfo AddSites = ActiveSites;
    AddSites &= (~LastActiveSites);
    ev_SiteInfo DelSites = LastActiveSites;
    DelSites &= (~ActiveSites);

    ev_PT_section_ssid& AS_ssid = GlobalSectionInfo.GetActiveSectionSSID(); /* Operate on the ssids for active section */
    int32 *EV_PT_cmp_ssids = AS_ssid.EV_PT_cmp_ssids;
    int32 *EV_PT_cmp_off_ssids = AS_ssid.EV_PT_cmp_off_ssids;
    bool pat_setup_context = (AS_ssid.DigitalControllerType == ev_Dig_PatSetup) ? true : false;

    if (DelSites.NumberOfSites() > 0) {
        ev_SiteIterator Iter(DelSites);
        for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (UTL_DRIVER_MANAGER::isSimulator() == false) {
                if (EV_PT_cmp_off_ssids[site] != EV_SS_ID_INVALID)
                    ev_ss_execute(EV_PT_cmp_off_ssids[site]);
            }
            if (pat_setup_context == true) {
                ev_PT_fx2_dvm_fail_info &fx2_dvm_fail_info = GlobalSectionInfo.GetFx2DvmFailCheckInfo(); /* Operate on the FX2-DVM Fails for active section */
                fx2_dvm_fail_info.SetSiteExecMode(site);
            } // if (pat_setup_context == true)
        }
        cxt -> GetSiteManager().DisableSharedPins(DelSites);
    }

    if ((AddSites.NumberOfSites() > 0) && (pat_setup_context == true)) {
        ev_PT_fx2_dvm_fail_info &fx2_dvm_fail_info = GlobalSectionInfo.GetFx2DvmFailCheckInfo(); /* Operate on the FX2-DVM Fails for active section */
        ev_SiteIterator Iter(AddSites);
        for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            if (UTL_DRIVER_MANAGER::isSimulator() == false) {
                if (EV_PT_cmp_ssids[site] != EV_SS_ID_INVALID)
                    ev_ss_execute(EV_PT_cmp_ssids[site]);
            }
            fx2_dvm_fail_info.SetSiteExecMode(site, EVP_ExecuteNormal);
        }
    }
    if (pat_setup_context == true) {
        ev_PT_fx2_dvm_fail_info &fx2_dvm_fail_info = GlobalSectionInfo.GetFx2DvmFailCheckInfo(); /* Operate on the FX2-DVM Fails for active section */
        fx2_dvm_fail_info.CheckAndUpdateMsfmm();
    }
    if ((DelSites.NumberOfSites() > 0) || (AddSites.NumberOfSites() > 0)) {
        int activeDigitalId = UTLTestProgSupport::GetActiveDigitalID();
        XS::WFCompiler *ActiveWFC = XS::WFCompilerManager::instance() -> GetWFCompiler(activeDigitalId, false);
        if (ActiveWFC != NULL)
            ActiveWFC -> ProcessTestPins();				// This will re-enable any sites that were previously disabled to the last user definition
    }
    LastActiveSites = ActiveSites;
}

void XS_ExecutePatterns(unsigned32 pmdg_value, unsigned32 tssof_value, unsigned tssmode_value)
{
    xs_SegmentScope segscope;
    Region_Timer rt( "XS_ExecutePatterns", __FILE__, __LINE__, 0);
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();
    if (EVt_DPR_NAME->ExecComm.GenericFlags & evE_KAPExecution) {
        /* If they are running a KAP pattern, we want to assert running to the end
         and the use of FOM. Be careful adding more functionality here in that
         the logical OR of bits has to over-write the preceeding condition otherwise
         you have to use RMW techniques. */
        tssmode_value |= EVr_SET_IGN_FAIL_TO_SHUTDOWN;
        if (ev_ExecCache.IsMsdiMode() == false) // msdi does not want to force fail only mode so patterndebug will work
            pmdg_value |= (EVr_DNT_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF);
    }
    if (ev_ExecCache.NeedExecCache())
        ev_ExecCache.CacheExec(pmdg_value, tssof_value, tssmode_value);
    // Program PMDG (Fail Only Mode, Log wrap, ...)
    if (pmdg_value != 0)
        evReg.Write(PMDG, 0, pmdg_value);
    // Program TSSOF (Stop On Fail counter value)
    if (tssof_value != 0)
        evReg.Write(TSSOF, 0, tssof_value);
    // Program TSSMODE (Ignore Fail to Shutdown, Ignore All Fail, ...)
    if (tssmode_value != 0)
        evReg.Write(TSSMODE, 0, tssmode_value);

    // set the DPRO4 Logging modes if they exist and DPRO is enabled, has to be after setup of PMDG
    PatternManagement::SetUpDproLogModes(pmdg_value);

    // Re-enable the FOM FailsCache before the re-execution
    if (cxt != NULL) {
        if ((pmdg_value & EVr_DNT_FAIL_ONLY_MODE) == EVr_DNT_FAIL_ONLY_MODE) {
            cxt->GetFailsCache().SetDirty(true);
        } // if ((pmdg_value & EVr_DNT_FAIL_ONLY_MODE) == EVr_DNT_FAIL_ONLY_MODE)
        else {
            cxt->GetFailsCache().SetDirty(false);
        } // else part of if ((pmdg_value & EVr_DNT_FAIL_ONLY_MODE) == EVr_DNT_FAIL_ONLY_MODE)
    } // if (cxt != NULL)

    // Check whether we are in KeepAliveLoop
    unsigned32 BusyWord = evReg.Read(TSSMODE, 0);
    if (BusyWord & EVr_AC_KAP_BUSY) {
        ev_ExecCache.WasInKeepAlive(TRUE);
        evReg.Write(TSSMODE, 0, EVr_AC_KAP_EXEC); /* Causes pattern execution after KAP finishes */
    }
    else {
        ev_ExecCache.WasInKeepAlive(FALSE);
        evReg.Write(TSSMODE, 0, EVr_AC_PATT_EXEC); /* Causes pattern execution */
    }
}

// ev_GlobalAllPinReadStruct evTSSMODE_AllPinReadStruct = { TSSMODE, ev_ReadAllInstancePerSystem, { TSSTAT, FIRST_REG } };
//
extern const int32 EV_FX1_PATGEN_DISCREPANCY_BIT = 0x10000000; // Used by FX1_ev_tester_config.cxx
int32 EV_FX1_patgen_discrepancy_data = 0x0; // Used by FX1_ev_tester_config.cxx

static bool evTSSMODEBusyCallBackCheck(unsigned32 BusyWord)
{
    bool not_done = true;
    /* if busy off or in continuous or keep alive on with reg lock off, we are done executing */
    if ((!(BusyWord & EVr_AC_BUSY_BIT)) || ((BusyWord & EVr_AC_KAP_BUSY) && !(BusyWord & EVr_AC_KAP_REG_LOCK)))
        not_done = false;
    return (not_done);
}

double ev_GetTime();

static boolean XS_ResolveBusyLoop(unsigned32 &BusyWord, unsigned32 &IgtsmdVal, ev_multi_int32 &fail_word, boolean lCheckEarlySegmentStop = FALSE, int32 timeout = 0)
{
    int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport burst(burstId);
    if(!burst.Valid())
        return false;
    
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();
    if (ev_ExecCache.NeedBusyCache())
        ev_ExecCache.CacheBusy(TR_NO_FLOAT, lCheckEarlySegmentStop);
    double timeout_per = ev_ExecCache.GetTimeout();

    boolean check_for_timeout = FALSE;
    if (timeout_per != TR_NO_FLOAT) {
        check_for_timeout = TRUE;
    }

    Region_Timer rt("XS_ResolveBusyLoop", __FILE__, __LINE__, 0);
    ev_ExecCache.ClearDiscrepancyCounter();
    BusyWord = evReg.Read(TSSMODE, 0); /* Prime one time */
    IgtsmdVal = evReg.Read(IGTSMD, 0); /* Prime one time */
    boolean not_done = TRUE;
    int32 counter = 0;
    double start_time = 0.0;
    metrics_comm_struct& metrics_comm = GetMetricsComm();
    if (metrics_comm.NeedsMeasurement() == TRUE || check_for_timeout)
        start_time = ev_GetTime();
    while (not_done) {
        if (UTL_DRIVER_MANAGER::isSimulator()) {
            BusyWord = 0;
        }
        else {
                BusyWord = evReg.Read(TSSMODE, 0); /* Poll flag to test if pattern had stopped */
                IgtsmdVal = evReg.Read(IGTSMD, 0); /* Poll flag to test if continous loop started */
            }
        /* if busy off or in continuous or keep alive on with reg lock off, we are done executing */
        not_done = evTSSMODEBusyCallBackCheck(BusyWord);

        if (IgtsmdVal & EVr_AC_CONT_FLAG) {
            if (timeout < 0) {
                evReg.Write(IGTSMD, 0, EVr_AC_RESET_CONT_FLAG);
                ev_delay(500e-6);
            }
            else
                not_done = FALSE;
        }
        if (ev_tpa_pause_flag || (EVt_DPR_NAME->ExecComm.SoftReset)) { /* reset was hit */
            evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT); /* Jam busy off */
            ev_PackedSiteIterator Iter(cxt -> ActiveSites);
            for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
                /* mark all sites as failed, as execution did not complete */
                fail_word[site] = XS_PATTERN_EXECUTION_FAIL;
            }
            return FALSE;
        }
        if (not_done && check_for_timeout) {
            double current_time = ev_GetTime();
            if ((current_time - start_time) > timeout_per) {
                not_done = FALSE;
		ev_PackedSiteIterator Iter(cxt -> ActiveSites);
		for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
		    fail_word[site] = XS_PATTERN_EXECUTION_TIMEOUT; // mark all sites timed out
		}
                evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT); /* Jam busy off */
                evReg.Write(IGTSMD, 0, EVr_AC_RESET_CONT_FLAG);
            }
        }
        if ((timeout > 0) && (counter >= timeout))
            evReg.Write(TSSMODE, 0, EVr_AC_PATT_ABORT); /* Jam busy off */
        counter++;
        sched_yield(); /* SPR125005, don't hog the CPU */
    }
    if (metrics_comm.NeedsMeasurement() == TRUE) {
        metrics_comm.SetWaitTime(ev_GetTime() - start_time + metrics_comm.GetWaitTime());
    }
    if (IgtsmdVal & EVr_AC_CONT_FLAG) {
        EVt_DPR_NAME->ExecComm.RunningContinousPattern = TRUE;
        /* CONT flag beats busy by a few pipes so wait and see if busy goes down */
        ev_delay(20e-6);
        BusyWord = evReg.Read(TSSMODE, 0);
    }
    return TRUE;
}

/* XS_ResolveBusyLoop is defined in pattern_exec.hxx and used elsewhere. */
boolean XS_ResolveBusyLoop()
{
    unsigned32 BusyWord = 0;
    unsigned32 IgtsmdVal = 0;
    ev_multi_int32 fail_word;
    return XS_ResolveBusyLoop(BusyWord, IgtsmdVal, fail_word, FALSE);
}

/* XS_RestoreExecution is defined in pattern_exec.hxx and used elsewhere. */
void XS_RestoreExecution()
{
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();
    XS_ExecutePatterns(ev_ExecCache.PMDGReg, ev_ExecCache.TSSOFReg, ev_ExecCache.TSSMODEReg);
    unsigned32 BusyWord = 0, IgtsmdVal = 0;
    ev_multi_int32 fail_word;
    (void) XS_ResolveBusyLoop(BusyWord, IgtsmdVal, fail_word, ev_ExecCache.DRet, ev_ExecCache.SegStop);
}

/* XS_CheckToStopPattern is defined in pattern_exec.hxx and used elsewhere. */
ev_PattSysStatus XS_CheckToStopPattern(bool)
{
    ev_PattSysStatus ret = EVp_PAT_STOPPED;
    bool hwms_cxt = false;
    int32 tssmode = evReg.Read(TSSMODE, 0);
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
    return ret;
}

/* ***************************************************************************** */

// This enum is started from 1 on purpose
enum DvmModeCyclePhase {
    ev_Cycle_A = 1, ev_Cycle_B = 2, ev_Cycle_C = 3, ev_Cycle_D = 4, ev_Cycle_E = 5, ev_Cycle_F = 6, ev_Cycle_G = 7, ev_Cycle_H = 8, ev_Cycle_Invalid = 9
};

enum ev_CollectFailSiteStatus {
    ev_AllSitePassed, ev_SingleSiteFail, ev_MultiSiteFail
};

inline bool xs_InDVMMode(EVP_ExecutionMode mode)
{
    return (mode >= EVP_Execute_evX2) ? true : false;
}

#if ENABLE_HFM

struct StartStopPhaseDetails {
    DvmModeCyclePhase StartCyclePhase;
    DvmModeCyclePhase StopCyclePhase;
} HFMModeStartStopCyclePhases[] = {
/*        Start Phase   Stop Phase  */
/* SVM */{ ev_Cycle_A, ev_Cycle_A }, /* Not used */
/* DVM */{ ev_Cycle_A, ev_Cycle_B }, /* Not used */
/* DVM2 */{ ev_Cycle_A, ev_Cycle_D },
/* DVM3 */{ ev_Cycle_A, ev_Cycle_F },
/* DVM4 */{ ev_Cycle_A, ev_Cycle_H } };

struct ExecModeStartStop {
    struct StartStopPhaseDetails LogStartStop[2];
} HFMExecModeStartStop[] = {
/*                For Log Index (Even)        For Log Index (Odd) */
/* SVM */{ { { ev_Cycle_A, ev_Cycle_A }, { ev_Cycle_A, ev_Cycle_A } } }, /* Not used */
/* DVM */{ { { ev_Cycle_A, ev_Cycle_A }, { ev_Cycle_B, ev_Cycle_B } } }, /* Not used */
/* DVM2 */{ { { ev_Cycle_A, ev_Cycle_B }, { ev_Cycle_C, ev_Cycle_D } } },
/* DVM3 */{ { { ev_Cycle_A, ev_Cycle_C }, { ev_Cycle_D, ev_Cycle_F } } },
/* DVM4 */{ { { ev_Cycle_A, ev_Cycle_D }, { ev_Cycle_E, ev_Cycle_H } } } };

static unsigned evHFMLogMasks[][4] = { { 0xFFFFFFFF, 0x00000000, 0x00000000, 0x00000000 }, /* DVM */
{ 0x33333333, 0xCCCCCCCC, 0x00000000, 0x00000000 }, /* DVM2 */
{ 0x11111111, 0x22222222, 0x44444444, 0x00000000 }, /* DVM3 */
{ 0x11111111, 0x22222222, 0x44444444, 0x88888888 }, /* DVM4 */
};

static int evHFMLogMaskIndex(EVP_ExecutionMode mode)
{
    switch (mode) {
        case EVP_ExecuteDVM2:
            return 1;
        case EVP_ExecuteDVM3:
            return 2;
        case EVP_ExecuteDVM4:
            return 3;
        default:
            break;
    }
    return 0;
}

static unsigned32 GetHFMDLog8MaskForCyclePhase(unsigned32 dlog8_mask, DvmModeCyclePhase Cycle, EVP_ExecutionMode HfmExecMode)
{
    switch (HfmExecMode) {
        case EVP_ExecuteDVM2:
            switch (Cycle) {
                case ev_Cycle_A:
                case ev_Cycle_C:
                    return (dlog8_mask & 0x33333333);
                case ev_Cycle_B:
                case ev_Cycle_D:
                    return (dlog8_mask & 0xCCCCCCCC);
            }
            break;
        case EVP_ExecuteDVM3:
            switch (Cycle) {
                case ev_Cycle_A:
                case ev_Cycle_D:
                    return (dlog8_mask & 0x11111111);
                case ev_Cycle_B:
                case ev_Cycle_E:
                    return (dlog8_mask & 0x22222222);
                case ev_Cycle_C:
                case ev_Cycle_F:
                    return (dlog8_mask & 0x44444444);
            }
            break;
        case EVP_ExecuteDVM4:
            switch (Cycle) {
                case ev_Cycle_A:
                case ev_Cycle_E:
                    return (dlog8_mask & 0x11111111);
                case ev_Cycle_B:
                case ev_Cycle_F:
                    return (dlog8_mask & 0x22222222);
                case ev_Cycle_C:
                case ev_Cycle_G:
                    return (dlog8_mask & 0x44444444);
                case ev_Cycle_D:
                case ev_Cycle_H:
                    return (dlog8_mask & 0x88888888);
            }
            break;
    }
    return 0;
}

#endif

// Quick static lookup table converter between FAPFM and FAILS8 (for 4 pins together, 8 bits of FAPFM)
struct PINMASK_FAPFM_FAILS8 {
    unsigned32 PinMask_00_03;
    unsigned32 PinMask_04_07;
} FAPFM_to_FAILS8_Lookup[] = { /* Size = 0xFF (256) */
/* FAPFM Value  { Lower   Upper      } */
/* (use as index)   { FAILS8  FAILS8     } */
/* ------------       ------  ----------   */
/* 0x00 to 0x07 */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0x08 to 0x0F */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0x10 to 0x17 */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0x18 to 0x1F */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0x20 to 0x27 */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0x28 to 0x2F */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0x30 to 0x37 */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0x38 to 0x3F */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0x40 to 0x47 */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0x48 to 0x4F */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0x50 to 0x57 */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 },
/* 0x58 to 0x5F */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 },
/* 0x60 to 0x67 */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0x68 to 0x6F */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0x70 to 0x77 */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 },
/* 0x78 to 0x7F */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 },
/* 0x80 to 0x87 */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0x88 to 0x8F */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0x90 to 0x97 */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0x98 to 0x9F */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0xA0 to 0xA7 */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0xA8 to 0xAF */{ 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x0000, 0x00000000 }, { 0x000F, 0x000F0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 }, { 0x00F0, 0x00F00000 }, { 0x00FF, 0x00FF0000 },
/* 0xB0 to 0xB7 */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0xB8 to 0xBF */{ 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0F00, 0x0F000000 }, { 0x0F0F, 0x0F0F0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 }, { 0x0FF0, 0x0FF00000 }, { 0x0FFF, 0x0FFF0000 },
/* 0xC0 to 0xC7 */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0xC8 to 0xCF */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0xD0 to 0xD7 */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 },
/* 0xD8 to 0xDF */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 },
/* 0xE0 to 0xE7 */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0xE8 to 0xEF */{ 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF000, 0xF0000000 }, { 0xF00F, 0xF00F0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 }, { 0xF0F0, 0xF0F00000 }, { 0xF0FF, 0xF0FF0000 },
/* 0xF0 to 0xF7 */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 },
/* 0xF8 to 0xFF */{ 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFF00, 0xFF000000 }, { 0xFF0F, 0xFF0F0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, { 0xFFF0, 0xFFF00000 }, { 0xFFFF, 0xFFFF0000 }, };

static unsigned32 ConvertFAPFM_to_FAILS8(unsigned16 fapfm_mask)
{
    unsigned8 fapfm_mask_00_03 = fapfm_mask & 0xFF;
    unsigned8 fapfm_mask_04_07 = (fapfm_mask >> 8) & 0xFF;

    return (FAPFM_to_FAILS8_Lookup[fapfm_mask_04_07].PinMask_04_07 | FAPFM_to_FAILS8_Lookup[fapfm_mask_00_03].PinMask_00_03);
}

#if ENABLE_HFM

// Note : Caller of this function must ensure setting of LGPTR to LogIndex, as current
//        function doesn't change the LGPTR location
static DvmModeCyclePhase GetFirstFailingCycleInHFM(PSeqBoardsPerSiteSegment &BdRec, EVP_ExecutionMode HfmExecMode, int Bd, int LogIndex)
{
    //Region_Timer rt( "GetFirstFailingCycleInHFM", __FILE__, __LINE__, 0);
    int32 tc = Bd * PINS_PER_PE;
    // FailingCyclePhase defaulted to invalid, unless any fail found on current board
    DvmModeCyclePhase FailingCyclePhase = ev_Cycle_Invalid;
    // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
    unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
    unsigned32 BdMask_00_07 = BdRec.GetFails8Mask(Bd, tc);
    unsigned32 BdMask_08_15 = BdRec.GetFails8Mask(Bd, tc + 8);
    unsigned32 Fails8_data_tch_00_07 = 0;
    unsigned32 Fails8_data_tch_08_15 = 0;
    // Update the FAPFM setting with mask setting for current site from PSeqBoardPerSiteSegment
    if (BdMask_00_07 != 0) {
        unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
        BdMask_00_07 &= pin_mask_00_07; // Update BdMask with pin_mask
        if (BdMask_00_07 != 0) {
            Fails8_data_tch_00_07 = evReg.Read(FAILSD8, tc);
        }
    }
    if (BdMask_08_15 != 0) {
        unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
        BdMask_08_15 &= pin_mask_08_15; // Update BdMask with pin_mask
        if (BdMask_08_15 != 0) {
            Fails8_data_tch_08_15 = evReg.Read(FAILSD8, tc + 8);
        }
    }
    // Set Start and Stop Cycle based on the LogIndex (Even cycle or Odd cycle)
    DvmModeCyclePhase StartCyclePhase = HFMExecModeStartStop[HfmExecMode].LogStartStop[LogIndex & 0x1].StartCyclePhase;
    DvmModeCyclePhase StopCyclePhase = HFMExecModeStartStop[HfmExecMode].LogStartStop[LogIndex & 0x1].StopCyclePhase;
    for (int CyclePhase = StartCyclePhase; CyclePhase <= StopCyclePhase; CyclePhase++) {
        if (Fails8_data_tch_00_07 != 0) {
            unsigned32 log_mask_tch_00_07 = GetHFMDLog8MaskForCyclePhase(BdMask_00_07, (DvmModeCyclePhase) CyclePhase, HfmExecMode);
            if ((Fails8_data_tch_00_07 & log_mask_tch_00_07) != 0) {
                FailingCyclePhase = (DvmModeCyclePhase) CyclePhase;
                break; // Out of the for loop, as found 1st failing cycle phase
            }
        }
        if (Fails8_data_tch_08_15 != 0) {
            unsigned32 log_mask_tch_08_15 = GetHFMDLog8MaskForCyclePhase(BdMask_08_15, (DvmModeCyclePhase) CyclePhase, HfmExecMode);
            if ((Fails8_data_tch_08_15 & log_mask_tch_08_15) != 0) {
                FailingCyclePhase = (DvmModeCyclePhase) CyclePhase;
                break; // Out of the for loop, as found 1st failing cycle phase
            }
        }
    }
    return (FailingCyclePhase);
}

#endif

static int32 ev_GetNumDVMCycleStates(EVP_ExecutionMode DvmExecMode)
{
    switch (DvmExecMode) {
        case EVP_ExecuteDVM:
            return 2;
#if ENABLE_HFM
        case EVP_ExecuteDVM2:
            return 4;
        case EVP_ExecuteDVM3:
            return 6;
        case EVP_ExecuteDVM4:
            return 8;
#endif
    }
    return (1);
}

static int32 ev_GetDVMAddrOffset(EVP_ExecutionMode DvmExecMode, DvmModeCyclePhase CyclePhase)
{
    switch (DvmExecMode) {
        case EVP_ExecuteDVM:
            switch (CyclePhase) {
                case ev_Cycle_A:
                    return 0;
                case ev_Cycle_B:
                    return 1;
            }
            break;
#if ENABLE_HFM
        case EVP_ExecuteDVM2:
            switch (CyclePhase) {
                case ev_Cycle_A:
                case ev_Cycle_B:
                    return 0;
                case ev_Cycle_C:
                case ev_Cycle_D:
                    return 1;
            }
            break;
        case EVP_ExecuteDVM3:
            switch (CyclePhase) {
                case ev_Cycle_A:
                case ev_Cycle_B:
                case ev_Cycle_C:
                    return 0;
                case ev_Cycle_D:
                case ev_Cycle_E:
                case ev_Cycle_F:
                    return 1;
            }
            break;
        case EVP_ExecuteDVM4:
            switch (CyclePhase) {
                case ev_Cycle_A:
                case ev_Cycle_B:
                case ev_Cycle_C:
                case ev_Cycle_D:
                    return 0;
                case ev_Cycle_E:
                case ev_Cycle_F:
                case ev_Cycle_G:
                case ev_Cycle_H:
                    return 1;
            }
            break;
#endif
    }
    return (0);
}

#if ENABLE_HFM

static int32 ev_GetHFMLogLocForCount(EVP_ExecutionMode HfmExecMode, int32 HFMCount)
{
    int32 LogIndex = HFMCount - 1;
    switch (HfmExecMode) {
        case EVP_ExecuteDVM2:
        case EVP_ExecuteDVM3:
        case EVP_ExecuteDVM4:
            LogIndex = (HFMCount - 1) / (ev_GetNumDVMCycleStates(HfmExecMode) >> 1);
            break;
    }
    return (LogIndex);
}

#endif



/* ***************************************************************************** */
static void ev_SetContinousMode(ev_ExecInfoData &Info)
{
    Info.EStatus = TRUE;
    Info.FailWord = XS_PATTERN_IN_CONTINUOUS_MODE;
    Info.CpmAddr = -1;
    Info.DpmAddr = -1;
    Info.Count = 0;
}

static boolean ev_GetStopFromSeqTable(ev_ExecInfoData &Info)
{
    if ((UTL_DRIVER_MANAGER::isSimulator() == false) || xs_ExecuteInSim) {
        int32 tc = ((Info.Bd >= 0) ? Info.Bd : 0) * PINS_PER_PE;
        int32 seq_sp = 0;
        seq_sp = evReg.Read(_SQSTOP16, tc);
        evReg.Write(FADPST, tc, seq_sp);
        int32 sqsa = evReg.Read(_SQSA16, tc);
        int32 sqso = evReg.Read(_SQSO16, tc);
        int pat_type = (sqso >> 29) & 7;
        if ((sqsa & 0x80000000) || (pat_type == 3)) { /* END or KAP */
            if (pat_type == 3) {
                int offs = 4;
                XS_FX_PatternExec *pat_exec = XS_PatternExecMgr::Instance() -> GetActivePatternExec();
                if ((pat_exec != NULL) && pat_exec -> IsStopKAUsed())
                    offs += 4;			// go over the DPM pattern that is the first loop of KA after STOP_KA 
                evReg.Write(FADPST, tc, seq_sp - offs);
                sqso = evReg.Read(_SQSO16, tc);
		pat_type = (sqso >> 29) & 7;
            }
            int32 sqcn = evReg.Read(_SQCN16, tc);
            switch (pat_type) {
                case 0: /* CPM */
                case 1: /* CPMK */
                    Info.DpmAddr = -1;
                    Info.CpmAddr = (sqcn >> 16) & 0xFFF; /* 4K CPM memory */
                    if (Info.ExecMode != EVP_ExecuteNormal)
                        Info.CpmAddr *= 2;
                    break;
                case 2: /* DPM */
                case 5: /* DPMOS */
                    Info.CpmAddr = -1;
                    Info.DpmAddr = sqso & 0xFFFFFFF;
                    break;
                default:
                    break;
            }
            return TRUE;
        }
        return FALSE;
    }
    else {
        Info.DpmAddr = -1;
        Info.CpmAddr = -1;
        return TRUE;
    }
}

/* ev_GetExecInfoSS_SVM - Single Site, SVM mode.
 Find the earliest failing board given the site,
 PSeqId, and VSegmentId. Collect the CPM, DPM,
 and count information from that board. */

static ev_ExecStatusPolicy ev_GetExecInfoSS_SVM(ev_ExecInfoData &Info)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            Info.Bd = BdRec -> NextUsedNonDproBd(-1);
            if (Info.Bd >= 0) {
                Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE);
                if (ev_GetStopFromSeqTable(Info))
                    return ev_SingleSiteUsage;
            }
        }
        else {
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount < RefCount) {
                        RefCount = BdCount;
                        Info.Bd = Bd;
                    }
                }
            }
            if (Info.Bd >= 0) {
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.Count = RefCount;
                Info.CpmAddr = evReg.Read(CPMALD, tc) & 0xFFF;
                Info.DpmAddr = evReg.Read(DPMALD, tc) & 0xFFFFFFF;
                return ev_SingleSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0);
    return ev_ErrorCondition;
}

/* ev_GetExecInfoSS_DVM - Single Site, DVM mode.
 Find the earliest failing board given the site,
 PSeqId, and VSegmentId. Collect the CPM, DPM,
 and count information from that board. The
 earliest board needs to be tested for A or B
 fail and the count and addresses computed
 accordingly. */

static ev_ExecStatusPolicy ev_GetExecInfoSS_DVM(ev_ExecInfoData &Info)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            Info.Bd = BdRec -> NextUsedNonDproBd(-1);
            if (Info.Bd >= 0) {
                Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * 2;
                if (ev_GetStopFromSeqTable(Info)) {
                    return ev_SingleSiteUsage;
                }
            }
        }
        else {
            unsigned32 BdList[MAX_CPM_BOARDS];
            int NBds = 0;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            /* First find the earliest SVM counts */
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount <= RefCount) {
                        if (BdCount < RefCount) {
                            RefCount = BdCount;
                            NBds = 0;
                        }
                        BdList[NBds++] = Bd;
                    }
                }
            }
            for (int ii = 0; ii < NBds; ii++) {
                int32 tc = BdList[ii] * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 fails = 0;
                if (pin_mask_00_07 != 0) {
                    fails = evReg.Read(FAILSD8, tc) & pin_mask_00_07;
                }
                if (fails == 0) { // No fails in the lower 8 pins.
                    unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                    if (pin_mask_08_15 != 0) {
                        fails = evReg.Read(FAILSD8, tc + 8) & pin_mask_08_15;
                    }
                }
                if (fails != 0) {
                    Info.Bd = BdList[ii];
                    Info.Count = (RefCount * 2) - 1;
                    Info.CpmAddr = (evReg.Read(CPMALD, tc) & 0xFFF) * 2;
                    Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF);
                    return ev_SingleSiteUsage;
                }
            }
            if (NBds > 0) {
                Info.Bd = BdList[0];
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.Count = (RefCount * 2);
                Info.CpmAddr = ((evReg.Read(CPMALD, tc) & 0xFFF) * 2) + 1;
                Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF) + 1;
                return ev_SingleSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * 2;
    return ev_ErrorCondition;
}

/*
 ev_GetExecInfoSS_HFM - Single Site, HFM modes (DVM2, DVM3 and DVM4).
 Find the earliest failing board given the site, PSeqId, and VSegmentId.
 Collect the CPM, DPM, and count information from that board.
 The earliest board needs to be tested for A, B, C, D, E, F, G or H
 fail and the count and addresses computed accordingly to HFM mode.
 */

#if ENABLE_HFM
static ev_ExecStatusPolicy ev_GetExecInfoSS_HFM(ev_ExecInfoData &Info)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            Info.Bd = BdRec -> NextUsedNonDproBd(-1);
            if (Info.Bd >= 0) {
                Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * ev_GetNumDVMCycleStates(Info.ExecMode);
                if (ev_GetStopFromSeqTable(Info)) {
                    return ev_SingleSiteUsage;
                }
            }
        }
        else {
            unsigned32 BdList[MAX_CPM_BOARDS];
            int NBds = 0;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0); // Set LGPTR, before calling GetFirstFailingCycleInHFM ()
            /* First find the earliest SVM counts */
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                evReg.Write(LGPTR, tc, (EVP_LGPTR_USE_FOM | 0));
                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount <= RefCount) {
                        if (BdCount < RefCount) {
                            RefCount = BdCount;
                            NBds = 0;
                        }
                        BdList[NBds++] = Bd;
                    }
                }
            }
            /* Second find the earliest cycle at RefCount counts */
            if (NBds > 0) {
                // Default to fail on last cycle phase
                DvmModeCyclePhase RefCountCyclePhase = (DvmModeCyclePhase) ev_GetNumDVMCycleStates(Info.ExecMode);
                DvmModeCyclePhase StartOfBCyclePhase = HFMExecModeStartStop[Info.ExecMode].LogStartStop[1].StartCyclePhase;
                // Default earliest fail on 1st board
                int32 RefBd = BdList[0];
                for (int ii = 0; ii < NBds; ii++) {
                    int32 tc1 = BdList[ii] * PINS_PER_PE;
                    evReg.Write(LGPTR, tc1, (EVP_LGPTR_USE_FOM | 0)); // Set LGPTR, before calling GetFirstFailingCycleInHFM ()
                    DvmModeCyclePhase BoardFailCyclePhase = GetFirstFailingCycleInHFM(*BdRec, Info.ExecMode, BdList[ii], 0);
                    if (BoardFailCyclePhase < RefCountCyclePhase) {
                        RefCountCyclePhase = BoardFailCyclePhase;
                        RefBd = BdList[ii];
                        if (BoardFailCyclePhase == ev_Cycle_A) {
                            break; // Found board with fail on first cycle phase
                        }
                    }
                    // Check for B-Cycle fails only if current RefCountCyclePhase is in B-Cycle
                    if (RefCountCyclePhase > StartOfBCyclePhase) {
                        evReg.Write(LGPTR, tc1, (EVP_LGPTR_USE_FOM | 1)); // Set LGPTR, before calling GetFirstFailingCycleInHFM ()
                        BoardFailCyclePhase = GetFirstFailingCycleInHFM(*BdRec, Info.ExecMode, BdList[ii], 1);
                        if (BoardFailCyclePhase < RefCountCyclePhase) {
                            RefCountCyclePhase = BoardFailCyclePhase;
                            RefBd = BdList[ii];
                        }
                        evReg.Write(LGPTR, 0, 0); // Restore back LGPTR to LogIndex, before calling next GetFirstFailingCycleInHFM ()
                    }
                }
                // Update ExecInfoData record with earliest fail information
                Info.Bd = RefBd;
                Info.Count = ((RefCount - 1) * ev_GetNumDVMCycleStates(Info.ExecMode)) + (int) RefCountCyclePhase;
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.CpmAddr = ((evReg.Read(CPMALD, tc) & 0xFFF) * 2) + ev_GetDVMAddrOffset(Info.ExecMode, RefCountCyclePhase);
                Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF) + ev_GetDVMAddrOffset(Info.ExecMode, RefCountCyclePhase);
                return ev_SingleSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * ev_GetNumDVMCycleStates(Info.ExecMode);
    return ev_ErrorCondition;
}
#endif

static ev_ExecStatusPolicy ev_GetExecInfoMS_SVM(ev_ExecInfoData &Info)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            Info.Bd = BdRec -> NextUsedNonDproBd(-1);
            if (Info.Bd >= 0) {
                Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE);
                if (ev_GetStopFromSeqTable(Info))
                    return ev_MultiSiteUsage;
            }
        }
        else {
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;
                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > EV_MAX_LOG_SIZE_VALID) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board */
                        return ev_SerializeSites;	// Only do this if we have filled the log memory
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount < RefCount) {
                        RefCount = BdCount;
                        Info.Bd = Bd;
                    }
                }
            }
            if (Info.Bd >= 0) {
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.Count = RefCount;
                Info.CpmAddr = evReg.Read(CPMALD, tc) & 0xFFF;
                Info.DpmAddr = evReg.Read(DPMALD, tc) & 0xFFFFFFF;
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0);
    return ev_ErrorCondition;
}

static ev_ExecStatusPolicy ev_GetExecInfoMS_SVM(ev_ExecInfoData &Info, ev_ExecInfoData &PassCache, bool &IsValidCache)
{
    //Region_Timer rt( "ev_GetExecInfoMS_SVM(Non HW-MS)", __FILE__, __LINE__, 0);
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            if (IsValidCache){  /* stop conditions are same for all sites within the same segment- read it from HW first time and cache it for subsequent sites */
                Info.Bd = BdRec -> NextUsedNonDproBd(-1);
                Info.Count = PassCache.Count;
                Info.CpmAddr = PassCache.CpmAddr;
                Info.DpmAddr = PassCache.DpmAddr;
                return ev_MultiSiteUsage;
            }
            else {
                Info.Bd = BdRec -> NextUsedNonDproBd(-1);
                if (Info.Bd >= 0) {
                    Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE);
                    if (ev_GetStopFromSeqTable(Info)){
                        PassCache.Bd = Info.Bd;
                        PassCache.Count = Info.Count;
                        PassCache.CpmAddr = Info.CpmAddr;
                        PassCache.DpmAddr = Info.DpmAddr;
                        IsValidCache = true;
                        return ev_MultiSiteUsage;
                    }
                }
            }
        }
        else {
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;

                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > EV_MAX_LOG_SIZE_VALID) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board */
                        return ev_SerializeSites;
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount < RefCount) {
                        RefCount = BdCount;
                        Info.Bd = Bd;
                    }
                }
            }
            if (Info.Bd >= 0) {
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.Count = RefCount;
                Info.CpmAddr = evReg.Read(CPMALD, tc) & 0xFFF;
                Info.DpmAddr = evReg.Read(DPMALD, tc) & 0xFFFFFFF;
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0);
    return ev_ErrorCondition;
}

static ev_ExecStatusPolicy ev_GetExecInfoMS_DVM(ev_ExecInfoData &Info)
{
    //Region_Timer rt( "ev_GetExecInfoMS_DVM", __FILE__, __LINE__, 0);
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            Info.Bd = BdRec -> NextUsedNonDproBd(-1);
            if (Info.Bd >= 0) {
                Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * 2;
                if (ev_GetStopFromSeqTable(Info)) {
                    return ev_MultiSiteUsage;
                }
            }
        }
        else {
            unsigned32 BdList[MAX_CPM_BOARDS];
            int NBds = 0;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            /* First find the earliest SVM counts */
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;

                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > (EV_MAX_LOG_SIZE_VALID / 2)) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board */
                        return ev_SerializeSites;		// Only do this if the log is full
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount <= RefCount) {
                        if (BdCount < RefCount) {
                            RefCount = BdCount;
                            NBds = 0;
                        }
                        BdList[NBds++] = Bd;
                    }
                }
            }
            for (int ii = 0; ii < NBds; ii++) {
                int32 tc = BdList[ii] * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 fails = 0;
                if (pin_mask_00_07 != 0) {
                    fails = evReg.Read(FAILSD8, tc) & pin_mask_00_07;
                }
                if (fails == 0) { // No fails in the lower 8 pins.
                    unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                    if (pin_mask_08_15 != 0) {
                        fails = evReg.Read(FAILSD8, tc + 8) & pin_mask_08_15;
                    }
                }
                if (fails != 0) {
                    Info.Bd = BdList[ii];
                    Info.Count = (RefCount * 2) - 1;
                    Info.CpmAddr = (evReg.Read(CPMALD, tc) & 0xFFF) * 2;
                    Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF);
                    return ev_MultiSiteUsage;
                }
            }
            if (NBds > 0) {
                Info.Bd = BdList[0];
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.Count = (RefCount * 2);
                Info.CpmAddr = ((evReg.Read(CPMALD, tc) & 0xFFF) * 2) + 1;
                Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF) + 1;
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * 2;
    return ev_ErrorCondition;
}

static ev_ExecStatusPolicy ev_GetExecInfoMS_DVM(ev_ExecInfoData &Info, ev_ExecInfoData &PassCache, bool &IsValidCache)
{
    //Region_Timer rt( "ev_GetExecInfoMS_DVM(Non HW-MS)", __FILE__, __LINE__, 0);
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            if (IsValidCache){  /* stop conditions are same for all sites within the same segment- read it from HW first time and cache it for subsequent sites */
                Info.Bd = BdRec -> NextUsedNonDproBd(-1);
                Info.Count = PassCache.Count;
                Info.CpmAddr = PassCache.CpmAddr;
                Info.DpmAddr = PassCache.DpmAddr;
                return ev_MultiSiteUsage;
            }
            else {
                Info.Bd = BdRec -> NextUsedNonDproBd(-1);
                if (Info.Bd >= 0) {
                    Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * 2;
                    if (ev_GetStopFromSeqTable(Info)){
                        PassCache.Bd = Info.Bd;
                        PassCache.Count = Info.Count;
                        PassCache.CpmAddr = Info.CpmAddr;
                        PassCache.DpmAddr = Info.DpmAddr;
                        IsValidCache = true;
                        return ev_MultiSiteUsage;
                    }
                }
            }
        }
        else {
            unsigned32 BdList[MAX_CPM_BOARDS];
            int NBds = 0;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            /* First find the earliest SVM counts */
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;

                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > (EV_MAX_LOG_SIZE_VALID / 2)) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board */
                        return ev_SerializeSites;
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount <= RefCount) {
                        if (BdCount < RefCount) {
                            RefCount = BdCount;
                            NBds = 0;
                        }
                        BdList[NBds++] = Bd;
                    }
                }
            }
            for (int ii = 0; ii < NBds; ii++) {
                int32 tc = BdList[ii] * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 fails = 0;
                if (pin_mask_00_07 != 0) {
                    fails = evReg.Read(FAILSD8, tc) & pin_mask_00_07;
                }
                if (fails == 0) { // No fails in the lower 8 pins.
                    unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                    if (pin_mask_08_15 != 0) {
                        fails = evReg.Read(FAILSD8, tc + 8) & pin_mask_08_15;
                    }
                }
                if (fails != 0) {
                    Info.Bd = BdList[ii];
                    Info.Count = (RefCount * 2) - 1;
                    Info.CpmAddr = (evReg.Read(CPMALD, tc) & 0xFFF) * 2;
                    Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF);
                    return ev_MultiSiteUsage;
                }
            }
            if (NBds > 0) {
                Info.Bd = BdList[0];
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.Count = (RefCount * 2);
                Info.CpmAddr = ((evReg.Read(CPMALD, tc) & 0xFFF) * 2) + 1;
                Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF) + 1;
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * 2;
    return ev_ErrorCondition;
}

#if ENABLE_HFM
static ev_ExecStatusPolicy ev_GetExecInfoMS_HFM(ev_ExecInfoData &Info)
{
    //Region_Timer rt( "ev_GetExecInfoMS_HFM", __FILE__, __LINE__, 0);
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            Info.Bd = BdRec -> NextUsedNonDproBd(-1);
            if (Info.Bd >= 0) {
                Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * ev_GetNumDVMCycleStates(Info.ExecMode);
                if (ev_GetStopFromSeqTable(Info)) {
                    return ev_MultiSiteUsage;
                }
            }
        }
        else {
            unsigned32 BdList[MAX_CPM_BOARDS];
            int NBds = 0;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            /* First find the earliest SVM counts */
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                evReg.Write(LGPTR, tc, (EVP_LGPTR_USE_FOM | 0));
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;

                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > (EV_MAX_LOG_SIZE_VALID / 2)) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board */
                        return ev_SerializeSites;
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount <= RefCount) {
                        if (BdCount < RefCount) {
                            RefCount = BdCount;
                            NBds = 0;
                        }
                        BdList[NBds++] = Bd;
                    }
                }
            }
            /* Second find the earliest cycle at RefCount counts */
            if (NBds > 0) {
                // Default to fail on last cycle phase
                DvmModeCyclePhase RefCountCyclePhase = (DvmModeCyclePhase) ev_GetNumDVMCycleStates(Info.ExecMode);
                DvmModeCyclePhase StartOfBCyclePhase = HFMExecModeStartStop[Info.ExecMode].LogStartStop[1].StartCyclePhase;
                // Default earliest fail on 1st board
                int32 RefBd = BdList[0];
                for (int ii = 0; ii < NBds; ii++) {
                    int32 tc1 = BdList[ii] * PINS_PER_PE;
                    evReg.Write(LGPTR, tc1, (EVP_LGPTR_USE_FOM | 0)); // Set LGPTR, before calling GetFirstFailingCycleInHFM ()
                    DvmModeCyclePhase BoardFailCyclePhase = GetFirstFailingCycleInHFM(*BdRec, Info.ExecMode, BdList[ii], 0);
                    if (BoardFailCyclePhase < RefCountCyclePhase) {
                        RefCountCyclePhase = BoardFailCyclePhase;
                        RefBd = BdList[ii];
                        if (BoardFailCyclePhase == ev_Cycle_A) {
                            break; // Found board with fail on first cycle phase
                        }
                    }
                    // Check for B-Cycle fails only if current RefCountCyclePhase is in B-Cycle
                    if (RefCountCyclePhase > StartOfBCyclePhase) {
                        evReg.Write(LGPTR, tc1, (EVP_LGPTR_USE_FOM | 1)); // Set LGPTR, before calling GetFirstFailingCycleInHFM ()
                        BoardFailCyclePhase = GetFirstFailingCycleInHFM(*BdRec, Info.ExecMode, BdList[ii], 1);
                        if (BoardFailCyclePhase < RefCountCyclePhase) {
                            RefCountCyclePhase = BoardFailCyclePhase;
                            RefBd = BdList[ii];
                        }
                        evReg.Write(LGPTR, 0, 0); // Restore back LGPTR to LogIndex, before calling next GetFirstFailingCycleInHFM ()
                    }
                }
                // Update ExecInfoData record with earliest fail information
                Info.Bd = RefBd;
                Info.Count = ((RefCount - 1) * ev_GetNumDVMCycleStates(Info.ExecMode)) + (int) RefCountCyclePhase;
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.CpmAddr = ((evReg.Read(CPMALD, tc) & 0xFFF) * 2) + ev_GetDVMAddrOffset(Info.ExecMode, RefCountCyclePhase);
                Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF) + ev_GetDVMAddrOffset(Info.ExecMode, RefCountCyclePhase);
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * ev_GetNumDVMCycleStates(Info.ExecMode);
    return ev_ErrorCondition;
}
#endif

#if ENABLE_HFM
static ev_ExecStatusPolicy ev_GetExecInfoMS_HFM(ev_ExecInfoData &Info, ev_ExecInfoData &PassCache, bool &IsValidCache)
{
    //Region_Timer rt( "ev_GetExecInfoMS_HFM(Non HW-MS)", __FILE__, __LINE__, 0);
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if (Info.EStatus) { /* passing condition, get stop conditions for SequenceTable */
            if (IsValidCache){  /* stop conditions are same for all sites within the same segment- read it from HW first time and cache it for subsequent sites */
                Info.Bd = BdRec -> NextUsedNonDproBd(-1);
                Info.Count = PassCache.Count;
                Info.CpmAddr = PassCache.CpmAddr;
                Info.DpmAddr = PassCache.DpmAddr;
                return ev_MultiSiteUsage;
            }
            else {
                Info.Bd = BdRec -> NextUsedNonDproBd(-1);
                if (Info.Bd >= 0) {
                    Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * ev_GetNumDVMCycleStates(Info.ExecMode);
                    if (ev_GetStopFromSeqTable(Info)){
                        PassCache.Bd = Info.Bd;
                        PassCache.Count = Info.Count;
                        PassCache.CpmAddr = Info.CpmAddr;
                        PassCache.DpmAddr = Info.DpmAddr;
                        IsValidCache = true;
                        return ev_MultiSiteUsage;
                    }
                }
            }
        }
        else {
            unsigned32 BdList[MAX_CPM_BOARDS];
            int NBds = 0;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            /* First find the earliest SVM counts */
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                evReg.Write(LGPTR, tc, (EVP_LGPTR_USE_FOM | 0));
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;

                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > (EV_MAX_LOG_SIZE_VALID / 2)) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board */
                        return ev_SerializeSites;
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount <= RefCount) {
                        if (BdCount < RefCount) {
                            RefCount = BdCount;
                            NBds = 0;
                        }
                        BdList[NBds++] = Bd;
                    }
                }
            }
            /* Second find the earliest cycle at RefCount counts */
            if (NBds > 0) {
                // Default to fail on last cycle phase
                DvmModeCyclePhase RefCountCyclePhase = (DvmModeCyclePhase) ev_GetNumDVMCycleStates(Info.ExecMode);
                DvmModeCyclePhase StartOfBCyclePhase = HFMExecModeStartStop[Info.ExecMode].LogStartStop[1].StartCyclePhase;
                // Default earliest fail on 1st board
                int32 RefBd = BdList[0];
                for (int ii = 0; ii < NBds; ii++) {
                    int32 tc1 = BdList[ii] * PINS_PER_PE;
                    evReg.Write(LGPTR, tc1, (EVP_LGPTR_USE_FOM | 0)); // Set LGPTR, before calling GetFirstFailingCycleInHFM ()
                    DvmModeCyclePhase BoardFailCyclePhase = GetFirstFailingCycleInHFM(*BdRec, Info.ExecMode, BdList[ii], 0);
                    if (BoardFailCyclePhase < RefCountCyclePhase) {
                        RefCountCyclePhase = BoardFailCyclePhase;
                        RefBd = BdList[ii];
                        if (BoardFailCyclePhase == ev_Cycle_A) {
                            break; // Found board with fail on first cycle phase
                        }
                    }
                    // Check for B-Cycle fails only if current RefCountCyclePhase is in B-Cycle
                    if (RefCountCyclePhase > StartOfBCyclePhase) {
                        evReg.Write(LGPTR, tc1, (EVP_LGPTR_USE_FOM | 1)); // Set LGPTR, before calling GetFirstFailingCycleInHFM ()
                        BoardFailCyclePhase = GetFirstFailingCycleInHFM(*BdRec, Info.ExecMode, BdList[ii], 1);
                        if (BoardFailCyclePhase < RefCountCyclePhase) {
                            RefCountCyclePhase = BoardFailCyclePhase;
                            RefBd = BdList[ii];
                        }
                        evReg.Write(LGPTR, 0, 0); // Restore back LGPTR to LogIndex, before calling next GetFirstFailingCycleInHFM ()
                    }
                }
                // Update ExecInfoData record with earliest fail information
                Info.Bd = RefBd;
                Info.Count = ((RefCount - 1) * ev_GetNumDVMCycleStates(Info.ExecMode)) + (int) RefCountCyclePhase;
                int32 tc = Info.Bd * PINS_PER_PE;
                Info.CpmAddr = ((evReg.Read(CPMALD, tc) & 0xFFF) * 2) + ev_GetDVMAddrOffset(Info.ExecMode, RefCountCyclePhase);
                Info.DpmAddr = (evReg.Read(DPMALD, tc) & 0xFFFFFFF) + ev_GetDVMAddrOffset(Info.ExecMode, RefCountCyclePhase);
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * ev_GetNumDVMCycleStates(Info.ExecMode);
    return ev_ErrorCondition;
}
#endif

/* Will figure out the pass fail condition and fill out
 the needed execution information.  */

void XS_GetExecInfo_global(ev_ExecInfoData &Info, int32 &Igtsmd, int32 &Tssmode)
{
    //Region_Timer rt( "XS_GetExecInfo_global", __FILE__, __LINE__, 0);

    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();

    boolean hwms_mode = ev_ExecCache.IsHWMSMode();
//+     if (!hwms_mode)
//+         evReg.Write (SEGEN, 0, 0x10001); //ssss

    evReg.Write(CBALL, 0, 3);
    if (Info.ExecMode >= EVP_ExecuteDVM2 && Info.ExecMode <= EVP_ExecuteDVM4) {
        // write PEBIBBMD to fix FAFPIN and TSFS register data because of the FX2 patgen bug.
        evReg.Write(PEBIBBMD, 0, 0x3150);
        ev_delay(5e-6);
    } // if (Info.ExecMode >= EVP_ExecuteDVM2 && ...)
    else {
        // Reset the PEBIBBMD fix bit for FAFPIN and TSFS register, as its not needed for Non-HFM modes
        evReg.Write(PEBIBBMD, 0, 0x2000);
    } // else part of if (Info.ExecMode >= EVP_ExecuteDVM2 &&...)
    Info.TSFSReg = evReg.Read(TSFS, 0);
    Igtsmd = evReg.Read(IGTSMD, 0);
    Tssmode = evReg.Read(TSSMODE, 0);
    evReg.Write(CBALL, 0, 2);

    cxt -> GetSiteManager().GetSiteFails(Info.SiteFails);
//+     if (!hwms_mode)
//+         evReg.Write(VSEGEN, 0, -1);

    /* If FAFFLG / FAFPIN shows a pass but TSFS shows a fail, something is wrong
     with the tester. Rather than let a bad part pass, we issue a fault. */
    if (Info.SiteFails.Empty() && (Info.TSFSReg & EVr_AC_GLOBAL_F_BIT)) {
        Info.SiteFails.SetAllBits(); /* force failure to all sites */
    }
}

ev_ExecStatusPolicy XS_GetExecInfo_persite(ev_ExecInfoData &Info, int32 &Igtsmd, int32 &Tssmode, ev_ExecInfoData &PassCache, bool &IsValidCache)
{
    //Region_Timer rt( "XS_GetExecInfo_persite", __FILE__, __LINE__, 0);

    if (cxt->ActiveSites.NumberOfSites() > 1) {
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            // Note : If we are in Continous Loop, do not serialize sites
            return ev_MultiSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                return ev_GetExecInfoMS_DVM(Info, PassCache, IsValidCache);
#if ENABLE_HFM
            case EVP_ExecuteDVM2:
            case EVP_ExecuteDVM3:
            case EVP_ExecuteDVM4:
                return ev_GetExecInfoMS_HFM(Info, PassCache, IsValidCache);
#endif
            case EVP_ExecuteNormal:
                return ev_GetExecInfoMS_SVM(Info, PassCache, IsValidCache);
            default:
                break;
        }
    }
    else { /* Single site operation */
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            return ev_SingleSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                return ev_GetExecInfoSS_DVM(Info);
#if ENABLE_HFM
            case EVP_ExecuteDVM2:
            case EVP_ExecuteDVM3:
            case EVP_ExecuteDVM4:
                return ev_GetExecInfoSS_HFM(Info);
#endif
            case EVP_ExecuteNormal:
                return ev_GetExecInfoSS_SVM(Info);
            default:
                break;
        }
    }
    return ev_ErrorCondition;
}

ev_ExecStatusPolicy XS_GetExecInfo(ev_ExecInfoData &Info)
{
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();

    boolean hwms_mode = ev_ExecCache.IsHWMSMode();
    evReg.Write(CBALL, 0, 3);

    if (Info.ExecMode >= EVP_ExecuteDVM2 && Info.ExecMode <= EVP_ExecuteDVM4) {
        // write PEBIBBMD to fix FAFPIN and TSFS register data because of the FX2 patgen bug.
        evReg.Write(PEBIBBMD, 0, 0x3150);
        ev_delay(5e-6);
    } 
    else 	// Reset the PEBIBBMD fix bit for FAFPIN and TSFS register, as its not needed for Non-HFM modes
        evReg.Write(PEBIBBMD, 0, 0x2000);
    Info.TSFSReg = evReg.Read(TSFS, 0);
    int32 Igtsmd = evReg.Read(IGTSMD, 0);
    int32 Tssmode = evReg.Read(TSSMODE, 0);
    evReg.Write(CBALL, 0, 2);

    cxt -> GetSiteManager().GetSiteFails(Info.SiteFails);

    /* If FAFFLG / FAFPIN shows a pass but TSFS shows a fail, something is wrong
     with the tester. Rather than let a bad part pass, we issue a fault. */
    if (Info.SiteFails.Empty() && (Info.TSFSReg & EVr_AC_GLOBAL_F_BIT))
        Info.SiteFails.SetAllBits(); /* force failure to all sites */

    if (cxt->ActiveSites.NumberOfSites() > 1) {
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            // Note : If we are in Continous Loop, do not serialize sites
            return ev_MultiSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                return ev_GetExecInfoMS_DVM(Info);
#if ENABLE_HFM
            case EVP_ExecuteDVM2:
            case EVP_ExecuteDVM3:
            case EVP_ExecuteDVM4:
                return ev_GetExecInfoMS_HFM(Info);
#endif
            case EVP_ExecuteNormal:
            default:
                return ev_GetExecInfoMS_SVM(Info);
                break;
        }
    }
    else { /* Single site operation */
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            return ev_SingleSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                return ev_GetExecInfoSS_DVM(Info);
#if ENABLE_HFM
            case EVP_ExecuteDVM2:
            case EVP_ExecuteDVM3:
            case EVP_ExecuteDVM4:
                return ev_GetExecInfoSS_HFM(Info);
#endif
            case EVP_ExecuteNormal:
            default:
                return ev_GetExecInfoSS_SVM(Info);
                break;
        }
    }
    return ev_ErrorCondition;
}

// May be called by external functions
boolean XS_CollectFailsSVM(ev_ExecInfoData &Info, int DLogCount)
{
    //Region_Timer rt( "XS_CollectFailsSVM", __FILE__, __LINE__, 0);

    if (Info.EStatus == FALSE) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
        if ((BdRec != NULL) && (FRec != NULL)) {

            FRec -> Clear();
 
            int32 Bd = -1;
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc) & pin_mask_00_07;
                unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc + 8) & pin_mask_08_15;

                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {

                    int32 NFails = evReg.Read(BFCNT, tc);
                    if (NFails > EV_MAX_LOG_SIZE_VALID)
                        NFails = EV_MAX_LOG_SIZE_VALID;
                    int NRecFails = 0;

                    for (int ii = 0; ii < NFails; ii++) {
                        evReg.Write(LGPTR, 0, ii);
                        unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                        if (BdMask_00_07 != 0) {
                            FBits_00_07 = evReg.Read(FAILSD8, tc) & BdMask_00_07;
                        }
                        if (BdMask_08_15 != 0) {
                            FBits_08_15 = evReg.Read(FAILSD8, tc + 8) & BdMask_08_15;
                        }
                        if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                            int32 Count = xs_ExecuteInSim ? ii + 1 : evReg.Read(FCNTLD, tc);
                            FRec -> AddFail(Count, Bd, ii);
                            NRecFails++;
                            // If are done having needed fails for current board, break out
                            if (NRecFails >= DLogCount)
                                break;
                        }
                    }
                }
            }
            return TRUE;
        }
    }
    FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
    if (FRec != NULL)
        FRec -> Clear();
    return FALSE;
}

// May be called by external functions
boolean XS_CollectFailsDVM(ev_ExecInfoData &Info, int DLogCount)
{
    if (Info.EStatus == FALSE) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
        if ((BdRec != NULL) && (FRec != NULL)) {
            FRec -> Clear();

            int32 Bd = -1;
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc) & pin_mask_00_07;
                unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc + 8) & pin_mask_08_15;

                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {
                    int32 NFails = evReg.Read(BFCNT, tc);
                    if (NFails > (EV_MAX_LOG_SIZE_VALID / 2))
                        NFails = (EV_MAX_LOG_SIZE_VALID / 2);
                    int NRecFails = 0;
                    int lgptr = 0;
                    for (int ii = 0; ii < NFails; ii++) {
                        for (int ab = 1; ab >= 0; ab--) {
                            evReg.Write(LGPTR, 0, lgptr);
                            unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                            if (BdMask_00_07 != 0) {
                                FBits_00_07 = evReg.Read(FAILSD8, tc) & BdMask_00_07;
                            }
                            if (BdMask_08_15 != 0) {
                                FBits_08_15 = evReg.Read(FAILSD8, tc + 8) & BdMask_08_15;
                            }
                            if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                                int32 Count = xs_ExecuteInSim ? ii + 1 : (evReg.Read(FCNTLD, tc) * 2) - ab;
                                FRec -> AddFail(Count, Bd, lgptr);
                                NRecFails++;
                                // If are done having needed fails for current board, break out
                                if (NRecFails >= DLogCount)
                                    break;
                            }
                            lgptr++;
                        }
                        // If are done having needed fails for current board, break out
                        if (NRecFails >= DLogCount)
                            break;
                    }
                }
            }
            return TRUE;
        }
    }
    FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
    if (FRec != NULL)
        FRec -> Clear();
    return FALSE;
}

#if ENABLE_HFM
// May be called by external functions
boolean XS_CollectFailsHFM(ev_ExecInfoData &Info, int DLogCount)
{
    if (Info.EStatus == FALSE) {
        int DoubleDlogCount = DLogCount * 2;
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
        if ((BdRec != NULL) && (FRec != NULL)) {
            FRec -> Clear();

            int32 Bd = -1;
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc) & pin_mask_00_07;
                unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc + 8) & pin_mask_08_15;
                // If there is failure on current site and any pins used (determined mask != 0)
                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {
                    int32 NFails = evReg.Read(BFCNT, tc);
                    if (NFails > (EV_MAX_LOG_SIZE_VALID / 2))
                        NFails = (EV_MAX_LOG_SIZE_VALID / 2);
                    int NRecFails = 0;
                    int lgptr = 0;
                    for (int ii = 0; ii < NFails; ii++) {
                        for (int LogPair = 0; LogPair < 2; LogPair++) {
                            evReg.Write(LGPTR, tc, (EVP_LGPTR_USE_FOM | lgptr));
                            unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                            if (BdMask_00_07 != 0) {
                                FBits_00_07 = evReg.Read(FAILSD8, tc) & BdMask_00_07;
                            }
                            if (BdMask_08_15 != 0) {
                                FBits_08_15 = evReg.Read(FAILSD8, tc + 8) & BdMask_08_15;
                            }
                            if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                                DvmModeCyclePhase StartCyclePhase = HFMExecModeStartStop[Info.ExecMode].LogStartStop[lgptr & 0x1].StartCyclePhase;
                                DvmModeCyclePhase StopCyclePhase = HFMExecModeStartStop[Info.ExecMode].LogStartStop[lgptr & 0x1].StopCyclePhase;
                                for (int CyclePhase = StartCyclePhase; CyclePhase <= StopCyclePhase; CyclePhase++) {
                                    // Needed to avoid multiple additions to FRec, if both upper and lower eight pins
                                    // have failure at same count. Although there will not be duplicate entries, but
                                    // NRecFails would be incremented extra. Hence as soon as lower 8 pins have fail
                                    // on that cycle phase, no need to check for upper 8 pins (for same cycle phase)
                                    boolean lCheckUpper8Pins = TRUE;
                                    if (FBits_00_07 != 0) {
                                        unsigned32 log_mask_tch_00_07_for_cycle = GetHFMDLog8MaskForCyclePhase(BdMask_00_07, (DvmModeCyclePhase) CyclePhase, Info.ExecMode);
                                        if ((FBits_00_07 & log_mask_tch_00_07_for_cycle) != 0) {
                                            lCheckUpper8Pins = FALSE;
                                            int32 Count = ((evReg.Read(FCNTLD, tc) - 1) * ev_GetNumDVMCycleStates(Info.ExecMode)) + CyclePhase;
                                            FRec -> AddFail(Count, Bd, lgptr);
                                            NRecFails++;
                                            // If are done having needed fails for current board, break out
                                            if (NRecFails >= DoubleDlogCount)
                                                break;
                                        }
                                    }
                                    if ((FBits_08_15 != 0) && (lCheckUpper8Pins == TRUE)) {
                                        unsigned32 log_mask_tch_08_15_for_cycle = GetHFMDLog8MaskForCyclePhase(BdMask_08_15, (DvmModeCyclePhase) CyclePhase, Info.ExecMode);
                                        if ((FBits_08_15 & log_mask_tch_08_15_for_cycle) != 0) {
                                            int32 Count = ((evReg.Read(FCNTLD, tc) - 1) * ev_GetNumDVMCycleStates(Info.ExecMode)) + CyclePhase;
                                            FRec -> AddFail(Count, Bd, lgptr);
                                            NRecFails++;
                                            // If are done having needed fails for current board, break out
                                            if (NRecFails >= DoubleDlogCount)
                                                break;
                                        }
                                    }
                                }
                                // If are done having needed fails for current board, break out
                                if (NRecFails >= DoubleDlogCount)
                                    break;
                            }
                            lgptr++;
                        }
                        // If are done having needed fails for current board, break out
                        if (NRecFails >= DoubleDlogCount)
                            break;
                    }
                }
            }
            return TRUE;
        }
    }
    FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
    if (FRec != NULL)
        FRec -> Clear();
    return FALSE;
}
#endif

// May be called by external functions
boolean XS_CollectFails(ev_ExecInfoData &Info, int32 DLogCount)
{
    switch (Info.ExecMode) {
        case EVP_ExecuteDVM:
            return XS_CollectFailsDVM(Info, DLogCount);
#if ENABLE_HFM
        case EVP_ExecuteDVM2:
        case EVP_ExecuteDVM3:
        case EVP_ExecuteDVM4:
            return XS_CollectFailsHFM(Info, DLogCount);
#endif
        case EVP_ExecuteNormal:
            return XS_CollectFailsSVM(Info, DLogCount);
        default:
            break;
    }
    return (FALSE);
}

/* ***************************************************************************** */
/* The following set of evCollectFails are used by utilities such as PatternDebugTool
 to collect an array of failing count, pin pairs. It works on a single segment and
 site at a time. The pins should be sorted by channel for that site so the actual
 pin (pgid) can be looked up based on the channel. The array should have a -1 in
 all unused channels. */

// May be called by external functions
unsigned32 XS_CollectFailsSVM(ev_ExecInfoData &Info, int32 nfails, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done)
{
    //Region_Timer rt( "XS_CollectFailsSVM", __FILE__, __LINE__, 0);

    Done = TRUE;
    if (Info.EStatus == FALSE) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        if ((BdRec == NULL) && (Info.Site == 0)) /* FLMYRes pin */
            BdRec = cxt -> GetPSeqBoards(Info.SeqId, 1, Info.VSeg);
        if (BdRec != NULL) {
            int32 Bd = -1;
            unsigned32 num_ret = 0;
            unsigned32 offs = 0;
            int *pins = Pins.GetArray();
            int npins = Pins.GetSize();
            int32 *EndCounts = (int32 *) Counts.GetArray();
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                if (EndCounts[Bd << 1] == 0)
                    continue;
		int32 NRemaining = (EndCounts[(Bd << 1) + 1] < 0) ? nfails : (nfails - EndCounts[(Bd << 1) + 1]);
                if (NRemaining < 1)
                    continue;
                int32 tc0 = Bd * PINS_PER_PE;
                bool bd_used_l = false, bd_used_h = false;
                for (int zz = 0; zz < PINS_PER_PE / 2; zz++) {
                    int chan = tc0 + zz;
                    if ((chan < npins) && (pins[chan] >= 0))
                        bd_used_l = true;
                    chan += 8;
                    if ((chan < npins) && (pins[chan] >= 0))
                        bd_used_h = true;
                    if (bd_used_l && bd_used_h)
                        break;
                }
                if ((bd_used_l == false) && (bd_used_h == false))
                    continue;
                EndCounts[Bd << 1] = evReg.Read(_TSTCA16, tc0);

                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1)) {
                    TR_DEBUG5(PAT_SIM, BIT_4, FALSE, "Ch: %d - Requested Fails: %d, Previously Collected: %d(CPAIFC: %d), Remaining: %d", tc0, nfails, EndCounts[(Bd << 1) + 1], evReg.Read(CPAIFC, tc0), NRemaining);
                    int32 NFails = evReg.Read(BFCNT, tc0);
                    if (NFails >= EV_MAX_LOG_SIZE_VALID) {
                        NFails = EV_MAX_LOG_SIZE_VALID;
			// execution stopped because number of fails collected reached the max. 
			// So, there could be more fails that have not been reached.
			// This function only has number of fails collected per board. 
			// It can't tell if fails across boards has reached the user asked max cycles.
			// But if this borad by itself has collected the numer of cycles that user wanted,
			// we know for sure it is done.
			if (NFails < NRemaining)
			    Done = FALSE;
                        TR_DEBUG1(PAT_SIM, BIT_4, FALSE, "Reduced NFails to %d", NFails);
                    }

                    // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                    unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc0) & 0x55555555);
                    unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                    unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                    unsigned32 BdMask_00_07 = bd_used_l ? BdRec -> GetFails8Mask(Bd, tc0) & pin_mask_00_07 : 0;
                    unsigned32 BdMask_08_15 = bd_used_h ? BdRec -> GetFails8Mask(Bd, tc0 + 8) & pin_mask_08_15 : 0;
                    unsigned32 fails_rec = 0;
                    for (int ii = 0; ii < NFails; ii++) {
                        evReg.Write(LGPTR, 0, ii);
                        unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                        if (BdMask_00_07 != 0) {
                            FBits_00_07 = evReg.Read(FAILSD8, tc0) & BdMask_00_07;
                        }
                        if (BdMask_08_15 != 0) {
                            FBits_08_15 = evReg.Read(FAILSD8, tc0 + 8) & BdMask_08_15;
                        }

                        if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                            int32 Count = evReg.Read(FCNTLD, tc0);
                            if (Count > EndCounts[Bd << 1]) {
                                // This board has accumulated fails beyond the TSTCA count, hence we are done for the currrent board
                                break;
                            }
// fprintf(stdout, "        Bd %d, lgptr %4d, Count %4d, FBits_00_07 0x%08X, FBits_08_15 0x%08X\n", Bd, lgptr, Count, FBits_00_07, FBits_08_15);
                            unsigned32 orig_offs = offs;
                            for (int tc = 0; tc < PINS_PER_PE / 2; tc++) {
                                if (FBits_00_07 & (0xF << (tc * 4))) {
                                    int chan = tc0 + tc;
                                    if ((chan < npins) && (pins[chan] >= 0)) {
                                        fails[offs++] = Count;
                                        fails[offs++] = pins[chan];
                                        TR_DEBUG2(PAT_SIM, BIT_5, FALSE, "Ch: %d, Count: %d", pins[chan], Count);
                                        num_ret++;
                                    }
                                }

                                if (FBits_08_15 & (0xF << (tc * 4))) {
                                    int chan = tc0 + tc + 8;
                                    if ((chan < npins) && (pins[chan] >= 0)) {
                                        fails[offs++] = Count;
                                        fails[offs++] = pins[chan];
                                        TR_DEBUG2(PAT_SIM, BIT_5, FALSE, "Ch: %d, Count: %d", pins[chan], Count);
                                        num_ret++;
                                    }
                                }
                            }
                            if (offs > orig_offs)
                                fails_rec++;
                            if (fails_rec >= NRemaining) {
                                EndCounts[Bd << 1] = 0;
                                break;
                            }

                        }
                    }
                    if (EndCounts[(Bd << 1) + 1] < 0)
                        EndCounts[(Bd << 1) + 1] = fails_rec;
                    else
                        EndCounts[(Bd << 1) + 1] += fails_rec;
                    TR_DEBUG3(PAT_SIM, BIT_4, FALSE, "Board: %d - LastFailingCycle: %d, NumFailsCollected: %d", Bd, EndCounts[Bd << 1], EndCounts[(Bd << 1) + 1]);
                }
            }
            return num_ret;
        }
    }
    else {
        unsigned32 ret = evReg.Read(TSTCA, 0);
        return ret;
    }
    return 0;
}

// May be called by external functions
unsigned32 XS_CollectFailsDVM(ev_ExecInfoData &Info, int32 nfails, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done)
{
    //Region_Timer rt( "XS_CollectFailsDVM", __FILE__, __LINE__, 0);
    Done = TRUE;
    if (Info.EStatus == FALSE) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        if ((BdRec == NULL) && (Info.Site == 0)) /* FLMYRes pin */
            BdRec = cxt -> GetPSeqBoards(Info.SeqId, 1, Info.VSeg);
        if (BdRec != NULL) {
            int32 Bd = -1;
            unsigned32 num_ret = 0;
            unsigned32 offs = 0;
            int *pins = Pins.GetArray();
            int npins = Pins.GetSize();
            int32 *EndCounts = (int32 *) Counts.GetArray();
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                if (EndCounts[Bd << 1] == 0)
                    continue;
                int32 NRemaining = (EndCounts[(Bd << 1) + 1] < 0) ? nfails : (nfails - EndCounts[(Bd << 1) + 1]);
                if (NRemaining < 1)
                    continue;
                int32 tc0 = Bd * PINS_PER_PE;
                bool bd_used_l = false, bd_used_h = false;
                for (int zz = 0; zz < PINS_PER_PE / 2; zz++) {
                    int chan = tc0 + zz;
                    if ((chan < npins) && (pins[chan] >= 0))
                        bd_used_l = true;
                    chan += 8;
                    if ((chan < npins) && (pins[chan] >= 0))
                        bd_used_h = true;
                    if (bd_used_l && bd_used_h)
                        break;
                }
                if ((bd_used_l == false) && (bd_used_h == false))
                    continue;
                EndCounts[Bd << 1] = evReg.Read(_TSTCA16, tc0) * 2;
                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1)) {
                    TR_DEBUG5(PAT_SIM, BIT_4, FALSE, "Ch: %d - Requested Fails: %d, Previously Collected: %d(CPAIFC: %d), Remaining: %d", tc0, nfails, EndCounts[(Bd << 1) + 1], evReg.Read(CPAIFC, tc0), NRemaining);
                    int32 NFails = evReg.Read(BFCNT, tc0);
                    if (NFails > (EV_MAX_LOG_SIZE_VALID / 2)) {
                        NFails = EV_MAX_LOG_SIZE_VALID / 2;
			if (NFails < NRemaining)
			    Done = FALSE;
                        TR_DEBUG1(PAT_SIM, BIT_4, FALSE, "Reduced NFails to %d", NFails);
                    }
                    // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                    unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc0) & 0x55555555);
                    unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                    unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                    unsigned32 BdMask_00_07 = bd_used_l ? BdRec -> GetFails8Mask(Bd, tc0) & pin_mask_00_07 : 0;
                    unsigned32 BdMask_08_15 = bd_used_h ? BdRec -> GetFails8Mask(Bd, tc0 + 8) & pin_mask_08_15 : 0;
                    int lgptr = 0;
                    unsigned32 fails_rec = 0;
                    for (int ii = 0; ii < NFails; ii++) {
                        for (int ab = 1; ab >= 0; ab--) {
                            evReg.Write(LGPTR, 0, lgptr);
                            unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                            if (BdMask_00_07 != 0) {
                                FBits_00_07 = evReg.Read(FAILSD8, tc0) & BdMask_00_07;
                            }
                            if (BdMask_08_15 != 0) {
                                FBits_08_15 = evReg.Read(FAILSD8, tc0 + 8) & BdMask_08_15;
                            }
                            if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                                int32 HWCount = evReg.Read(FCNTLD, tc0);
                                int32 Count = (HWCount * 2) - ab;
                                if (Count > EndCounts[Bd << 1]) {
                                    // This board has accumulated fails beyond the TSTCA count, hence we are done for the currrent board
                                    break;
                                }
// fprintf(stdout, "        Bd %d, lgptr %4d, Count %4d, FBits_00_07 0x%08X, FBits_08_15 0x%08X\n", Bd, lgptr, Count, FBits_00_07, FBits_08_15);
                                unsigned32 orig_offs = offs;
                                for (int tc = 0; tc < PINS_PER_PE / 2; tc++) {
                                    if (FBits_00_07 & (0xF << (tc * 4))) {
                                        int chan = tc0 + tc;
                                        if ((chan < npins) && (pins[chan] >= 0)) {
                                            fails[offs++] = Count;
                                            fails[offs++] = pins[chan];
                                            TR_DEBUG2(PAT_SIM, BIT_5, FALSE, "Ch: %d, Count: %d", pins[chan], Count);
                                            num_ret++;
                                        }
                                    }
                                    if (FBits_08_15 & (0xF << (tc * 4))) {
                                        int chan = tc0 + tc + 8;
                                        if ((chan < npins) && (pins[chan] >= 0)) {
                                            fails[offs++] = Count;
                                            fails[offs++] = pins[chan];
                                            TR_DEBUG2(PAT_SIM, BIT_5, FALSE, "Ch: %d, Count: %d", pins[chan], Count);
                                            num_ret++;
                                        }
                                    }
                                }
                                if (offs > orig_offs)
                                    fails_rec++;
                            }
                            lgptr++;
                        }
                        if (fails_rec >= NRemaining) {
                            EndCounts[Bd << 1] = 0;
                            break;
                        }
                    }
                    if (EndCounts[(Bd << 1) + 1] < 0)
                        EndCounts[(Bd << 1) + 1] = fails_rec;
                    else
                        EndCounts[(Bd << 1) + 1] += fails_rec;
                    TR_DEBUG3(PAT_SIM, BIT_4, FALSE, "Board: %d - LastFailingCycle: %d, NumFailsCollected: %d", Bd, EndCounts[Bd << 1], EndCounts[(Bd << 1) + 1]);
                }
            }
            return num_ret;
        }
    }
    else {
        //evReg.Write (SEGEN, 0, 0x10001); //ssss
        ///evReg.Write(VSEGEN, 0, Info.VSeg);
        unsigned32 ret = evReg.Read(TSTCA, 0) * 2;
        //evReg.Write (SEGEN, 0, 0x10001); //ssss
        ///evReg.Write(VSEGEN, 0, -1);
        return ret;
    }
    return 0;
}

#if ENABLE_HFM
// May be called by external functions
unsigned32 XS_CollectFailsHFM(ev_ExecInfoData &Info, int32 numf, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done)
{
    //Region_Timer rt( "XS_CollectFailsHFM", __FILE__, __LINE__, 0);
    Done = TRUE;
    if (Info.EStatus == FALSE) {
        int nfails = (numf <= 512) ? numf * 2 : int(numf * 1.5);
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        if ((BdRec == NULL) && (Info.Site == 0)) /* FLMYRes pin */
            BdRec = cxt -> GetPSeqBoards(Info.SeqId, 1, Info.VSeg);
        if (BdRec != NULL) {

            boolean IsVX5 = (ev_conf.GetSysType() == EVX_VX5) ? TRUE : FALSE;
            const ev_SourceSyncMode *ss_modes = (ev_SourceSyncMode *) ev_conf.GetSSDataMode();
            if (ss_modes == NULL)
                return 0;

            int32 Bd = -1;
            int mm = evHFMLogMaskIndex(Info.ExecMode);
            int multi = ev_GetNumDVMCycleStates(Info.ExecMode);
            int multi_half = multi >> 1;
            unsigned32 num_ret = 0;
            unsigned32 offs = 0;
            int *pins = Pins.GetArray();
            int npins = Pins.GetSize();
            int32 *EndCounts = (int32 *) Counts.GetArray();
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                if (EndCounts[Bd << 1] == 0)
                    continue;
                int32 NRemaining = (EndCounts[(Bd << 1) + 1] < 0) ? nfails : (nfails - EndCounts[(Bd << 1) + 1]);
                if (NRemaining < 1)
                    continue;
                int32 tc0 = Bd * PINS_PER_PE;
                int32 tc8 = tc0 + 8;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc0) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc0) & pin_mask_00_07;
                unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc0 + 8) & pin_mask_08_15;
                unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                // If there is failure on current site and any pins used (determined mask != 0)
		EndCounts[Bd << 1] = evReg.Read(_TSTCA16, tc0) * 2;
                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {
                    TR_DEBUG5(PAT_SIM, BIT_4, FALSE, "Ch: %d - Requested Fails: %d, Previously Collected: %d(CPAIFC: %d), Remaining: %d", tc0, nfails, EndCounts[(Bd << 1) + 1], evReg.Read(CPAIFC, tc0), NRemaining);
                    int32 NFails = evReg.Read(BFCNT, tc0);
                    if (NFails > (EV_MAX_LOG_SIZE_VALID / 2)) {
                        NFails = EV_MAX_LOG_SIZE_VALID / 2;
			if (NFails < NRemaining)
			    Done = FALSE;
                        TR_DEBUG1(PAT_SIM, BIT_4, FALSE, "Reduced NFails to %d", NFails);
                    }
                    int NRecFails = 0;
                    int lgptr = 0;
                    unsigned32 fails_rec = 0;
                    for (int ii = 0; ii < NFails; ii++) {
                        for (int ab = 0; ab < 2; ab++) {
                            evReg.Write(LGPTR, tc0, (EVP_LGPTR_USE_FOM | lgptr));
                            FBits_00_07 = (BdMask_00_07 != 0) ? evReg.Read(FAILSD8, tc0) & BdMask_00_07 : 0;
                            FBits_08_15 = (BdMask_08_15 != 0) ? evReg.Read(FAILSD8, tc8) & BdMask_08_15 : 0;
                            if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                                int32 HWCount = evReg.Read(FCNTLD, tc0);
                                int32 Count = ((HWCount - 1) * multi) + (ab * multi_half);
                                int phase_fails = 0, phase_mask = 0;
                                if (FBits_00_07 != 0) {
                                    for (int phase = 0; phase < multi_half; phase++) {
                                        unsigned32 phbits = FBits_00_07 & evHFMLogMasks[mm][phase];
                                        if (phbits != 0) {
                                            for (int tc = 0; tc < 8; tc++) {
                                                if (phbits & (0xF << (tc * 4))) {
                                                    int chan = tc0 + tc;

                                                    if ((IsVX5 == TRUE) && ((ss_modes[chan] & EVs_SS_ADJ_M3M4) != 0))
                                                        // report the fail on the true Source Sync pin
                                                        chan = chan ^ 0x1;

                                                    if ((chan < npins) && (pins[chan] >= 0)) {
                                                        fails[offs++] = Count + phase + 1;
                                                        fails[offs++] = pins[chan];
                                                        if (((1 << phase) & phase_mask) == 0) {
                                                            phase_mask |= (1 << phase);
                                                            phase_fails++;
                                                        }
                                                        TR_DEBUG2(PAT_SIM, BIT_5, FALSE, "Ch: %d, Count: %d", pins[chan], Count);
                                                        num_ret++;
                                                    }
                                                }
                                            }
                                            EndCounts[Bd << 1] = HWCount;
                                        }
                                    }
                                }
                                if (FBits_08_15 != 0) {
                                    for (int phase = 0; phase < multi_half; phase++) {
                                        unsigned32 phbits = FBits_08_15 & evHFMLogMasks[mm][phase];
                                        if (phbits != 0) {
                                            for (int tc = 0; tc < 8; tc++) {
                                                if (phbits & (0xF << (tc * 4))) {
                                                    int chan = tc8 + tc;

                                                    if ((IsVX5 == TRUE) && ((ss_modes[chan] & EVs_SS_ADJ_M3M4) != 0))
                                                        // report the fail on the true Source Sync pin
                                                        chan = chan ^ 0x1;

                                                    if ((chan < npins) && (pins[chan] >= 0)) {
                                                        fails[offs++] = Count + phase + 1;
                                                        fails[offs++] = pins[chan];
                                                        if (((1 << phase) & phase_mask) == 0) {
                                                            phase_mask |= (1 << phase);
                                                            phase_fails++;
                                                        }
                                                        TR_DEBUG2(PAT_SIM, BIT_5, FALSE, "Ch: %d, Count: %d", pins[chan], Count);
                                                        num_ret++;
                                                    }
                                                }
                                            }
                                            EndCounts[Bd << 1] = HWCount;
                                        }
                                    }
                                }
                                fails_rec += phase_fails;
                            }
                            lgptr++;
                        }
                        if (fails_rec >= NRemaining) {
                            EndCounts[Bd << 1] = 0;
                            break;
                        }
                    }
                    if (EndCounts[(Bd << 1) + 1] < 0)
                        EndCounts[(Bd << 1) + 1] = fails_rec;
                    else
                        EndCounts[(Bd << 1) + 1] += fails_rec;
                    TR_DEBUG3(PAT_SIM, BIT_4, FALSE, "Board: %d - LastFailingCycle: %d, NumFailsCollected: %d", Bd, EndCounts[Bd << 1], EndCounts[(Bd << 1) + 1]);

                }
            }
            return num_ret;
        }
    }
    else {
        int multi = ev_GetNumDVMCycleStates(Info.ExecMode);
        //evReg.Write (SEGEN, 0, 0x10001); //ssss
        ///evReg.Write(VSEGEN, 0, Info.VSeg);
        unsigned32 ret = evReg.Read(TSTCA, 0) * multi;
        //evReg.Write (SEGEN, 0, 0x10001); //ssss
        ///evReg.Write(VSEGEN, 0, -1);
        return ret;
    }
    return 0;
}
#endif

// May be called by external functions
unsigned32 XS_CollectFails(ev_ExecInfoData &Info, int32 nfails, const VIntArray &Pins, VIntArray &Counts, VIntArray &fails, boolean &Done)
{
    switch (Info.ExecMode) {
        case EVP_ExecuteNormal:
            return XS_CollectFailsSVM(Info, nfails, Pins, Counts, fails, Done);
        case EVP_ExecuteDVM:
            return XS_CollectFailsDVM(Info, nfails, Pins, Counts, fails, Done);
#if ENABLE_HFM
        case EVP_ExecuteDVM2:
        case EVP_ExecuteDVM3:
        case EVP_ExecuteDVM4:
            return XS_CollectFailsHFM(Info, nfails, Pins, Counts, fails, Done);
#endif
        default:
            break;
    }
    Done = TRUE;
    return 0;
}


/* ***************************************************************************** */

static int EVe_GetTPAScanBit (int test_count, int32 addr, int32 tc, UTLDigitalSlice slice)
{
    // Get Scan Shift Count for current test_count
    int lg_addr = 0;

    evReg.Write (LGPTR, 0, lg_addr);
    int32 cpmald_data = evReg.Read (CPMALD, tc);
    int32 scan_bit = (cpmald_data >> 12) & 0x3F;

    int32 dpm_log = addr;
    int32 dpm_pid = 0, dpm_offs = 0;
    if (!ev_pt_reverse_lookup (EVr_DPM, dpm_log, &dpm_pid, &dpm_offs)) {
	dpm_pid = -1;
	dpm_offs = 0;
    }

    if (dpm_pid > 0) {
        int ScanBit = -1, ScanRegister = -1;
        if (XS_Pattern::GetScanInfo(dpm_pid, dpm_offs, test_count, ScanBit, ScanRegister, slice))
            scan_bit = ScanBit;
        else
            scan_bit = EVe_NO_SCAN;  // no shd and scan bit zero means 
    }
    else if (scan_bit == 0) {
	// Get Scan Shift Count for next test_count
	    evReg.Write (LGPTR, 0, lg_addr+1);
	    int32 cpmald_data_next_count = evReg.Read (CPMALD, 0);
	    int32 scan_bit_next_count = (cpmald_data_next_count >> 12) & 0x3F;
	    if (scan_bit == scan_bit_next_count) {
		scan_bit = EVe_NO_SCAN;
	    }
    }
    return (scan_bit);
}
 

static void ev_StuffResults(EVe_TestPatternsResult &Results, ev_ExecInfoData &Info, int VSeg, boolean DoMS = FALSE)
{
     int32 CpmPid = 0, CpmOffs = 0;
     int32 DpmPid = 0, DpmOffs = 0;
     if (Info.FailWord != XS_PATTERN_IN_CONTINUOUS_MODE) {
         if (!ev_pt_reverse_lookup(EVr_CPM, Info.CpmAddr, &CpmPid, &CpmOffs, VSeg)) {
             CpmPid = -1;
             CpmOffs = 0;
         }
         if (!ev_pt_reverse_lookup(EVr_DPM, Info.DpmAddr, &DpmPid, &DpmOffs, VSeg)) {
             DpmPid = -1;
             DpmOffs = 0;
         }
     }
     if (DoMS) {
         UTL_ReportError (UTL_ERR_GENERIC_ADVISORY, " Hardware Multisite needs updated for UDIG. (ev_StuffResults())", NULL, __FILE__, __LINE__);
#if 0
	// This was stripped out of /vobs/src/4gl/class/PatSetup/Vx6_ExecSupport.cxx. Needs to be considered when
	// Hardware Multsite is turned back on. .MED.
         MultiSegmentResultRecord &msRecord = Results.GetMultiSegmentResultRecord(Info.Site, VSeg, TRUE);
         msRecord.PatternCount = Info.Count;
         msRecord.CpmPid = CpmPid;
         msRecord.CpmOffset = CpmOffs;
         msRecord.DpmPid = DpmPid;
         msRecord.DpmOffset = DpmOffs;
#endif
     }
     else {
         Results.pattern_pid[CONTROL_PATTERN][Info.Site] = CpmPid;
         Results.pattern_offs[CONTROL_PATTERN][Info.Site] = CpmOffs;
         Results.pattern_pid[DATA_PATTERN][Info.Site] = DpmPid;
         Results.pattern_offs[DATA_PATTERN][Info.Site] = DpmOffs;
         Results.pattern_count[TEST_COUNT][Info.Site] = Info.Count;
         Results.pattern_count[INHIBIT_COUNT][Info.Site] = 0; /* HELP? how do I get this? */
         Results.segments[Info.Site] = VSeg;
     }
     if (Results.fail_word[Info.Site] != XS_PATTERN_EXECUTION_TIMEOUT)  // no update on timed out
         Results.fail_word[Info.Site] = Info.FailWord;
     Results.info.scan_bit = EVe_GetTPAScanBit(Info.Count, Info.DpmAddr, ((Info.Bd >= 0) ? Info.Bd : 0) * PINS_PER_PE, VSeg); /* note: - no multi-site support, no FOM support for 1st scan bit */
}

static boolean ev_ProcessExecResultsSS(EVe_TestPatternsResult *Results = NULL, int32 DLogCount = 0, boolean cont = FALSE)
{
    int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport burst(burstId);
    if(!burst.Valid())
        return false;

    boolean status = TRUE;
    
    int32 SeqId = UTLTestProgSupport::GetActiveDigitalID();

    //Get Site
    int site = ActiveSites.GetLargestSite();
    //Get Slices Number
    int NSlices = burst.GetDigitalSliceIter().GetNumSlices();
    //int slice_n = 0;
    UTLDigitalSliceIter sl_iter = burst.GetDigitalSliceIter();
    
#if ENABLE_MTD
    if (NSlices > 1) {
        ev_ExecInfoData *Infos = (ev_ExecInfoData *) alloca(NSlices * sizeof(ev_ExecInfoData));
        int NumFailingSegs = 0;
        int FailingSeg = 0;
        for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter) {
            XS::SliceSegContext segcxt(*sl_iter);
            
            slice_n = (*sl_iter).GetSliceIndex();
            
            int32 VSeg = (int)(*sl_iter);
            EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);
            Infos[slice_n].Init(VSegExecMode, site, VSeg, SeqId);
            ev_ExecStatusPolicy policy = XS_GetExecInfo(Infos[slice_n]);
            if (Infos[slice_n].EStatus == FALSE) {
                NumFailingSegs++;
                FailingSeg = slice_n;
            }
        }
        status = (NumFailingSegs > 0) ? FALSE : TRUE;
        if (Results != NULL) {
            if (NumFailingSegs < 2)
                ev_StuffResults(*Results, Infos[FailingSeg], Infos[FailingSeg].VSeg);
            else {
                UTLDigitalSliceIter sl_iter = burst.GetDigitalSliceIter();
                for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter) {
                    XS::SliceSegContext segcxt(*sl_iter);
                    
                    slice_n = (*sl_iter).GetSliceIndex();
                    if (Infos[slice_n].EStatus == FALSE)
                        ev_StuffResults(*Results, Infos[slice_n], Infos[slice_n].VSeg, TRUE);
                }
            }
        }
        if (DLogCount > 0) { /* Collect the board fail info for the datalogger */
            for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter) {
                XS::SliceSegContext segcxt(*sl_iter);
                
                slice_n = (*sl_iter).GetSliceIndex();
                XS_CollectFails(Infos[slice_n], DLogCount);
                XS_PatExecComm::GetXSComm().DoDataLog(site - 1, *sl_iter, cont, DLogCount, *Results);
            }
        }
    }
    else {
#else
    { 
#endif
        sl_iter.Begin(); //the first and the only slice
        XS::SliceSegContext segcxt(*sl_iter);
        //slice_n = (*sl_iter).GetSliceIndex();
        int32 VSeg = (int)(*sl_iter);
        ev_ExecInfoData Info;
        EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);
        Info.Init(VSegExecMode, site, VSeg, SeqId);
        ev_ExecStatusPolicy policy = XS_GetExecInfo(Info);
        status = Info.EStatus;
        if (Results != NULL) /* Stuff the result into result data structure */
            ev_StuffResults(*Results, Info, VSeg);
        if (DLogCount > 0) { /* Collect the board fail info for the datalogger */
            XS_CollectFails(Info, DLogCount);
            XS_PatExecComm::GetXSComm().DoDataLog(site - 1, *sl_iter, cont, DLogCount, *Results);
        }
    }
    return status;
}

static ev_SiteMaskT ev_ProcessPartialResultsMS(boolean &status, EVe_TestPatternsResult *Results = NULL, int32 DLogCount = 0)
{
    int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport burst(burstId);
    if(!burst.Valid())
        return false;
    
    int32 SeqId = UTLTestProgSupport::GetActiveDigitalID();
    int NSlices = burst.GetDigitalSliceIter().GetNumSlices();
    //unsigned32 cached_SEGEN_value;
    if (burst.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE)  //if HWMS)
        /*cached_SEGEN_value =*/ evReg.Read(SEGEN, 0); // Save the SEGEN context information
    ev_SiteMaskT ProcessSites;
    ev_SiteMaskT DeferedSites;
    ev_SiteIterator Iter(cxt -> ActiveSites);
    int NumSites = cxt->ActiveSites.NumberOfSites();
    //int slice_n = 0;
    UTLDigitalSliceIter sl_iter = burst.GetDigitalSliceIter();

    if (burst.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE) { //if HWMS)
        ///// Needs performance review when HWMS mode is supported
        for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            evReg.Write(VSITEEN, 0, site); // Set the segment enable for current site
            ProcessSites.SetBit(site - 1);
#if ENABLE_MTD
            if (NSlices > 1) { /* Multi segment service */
                boolean RemoveSite = FALSE;
                ev_ExecInfoData *Infos = (ev_ExecInfoData *) alloca(NSlices * sizeof(ev_ExecInfoData));
                int seg_n = 0;
                int NumFailingSegs = 0;
                int FailingSeg = 0;
                for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter) {
                    XS::SliceSegContext segcxt(*sl_iter);
                    
                    slice_n = (*sl_iter).GetSliceIndex();
                    int32 VSeg = (int)(*sl_iter);
                    if (DLogCount > 0) {
                        UTLDigitalDlogSliceCache* dlogSliceCache = UTLDigitalDlogCache::instance() -> GetDriverCache(XS::WFCompilerManager::instance() -> GetHardwareType(), UTLDigitalSlice(VSeg));
                        tr_assert(dlogSliceCache != NULL);
                        dlogSliceCache->Initialize();
                    }
                    EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);
                    Infos[slice_n].Init(VSegExecMode, site, VSeg, SeqId);
                    ev_ExecStatusPolicy policy = XS_GetExecInfo(Infos[slice_n]);
                    if (policy == ev_SerializeSites) {
                        RemoveSite = TRUE;
                        break;
                    }
                    else if (Infos[slice_n].EStatus == FALSE) {
                        NumFailingSegs++;
                        FailingSeg = slice_n;
                    }
                }
                if (RemoveSite) {
                    ProcessSites.ResetBit(site - 1);
                    DeferedSites.SetBit(site - 1);
                }
                else {
                    if (NumFailingSegs > 0)
                        status = FALSE;
                    if (Results != NULL) {
                        if (NumFailingSegs < 2)
                            ev_StuffResults(*Results, Infos[FailingSeg], Infos[FailingSeg].VSeg);
                        else {
                            for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter) {
                                XS::SliceSegContext segcxt(*sl_iter);
                                
                                slice_n = (*sl_iter).GetSliceIndex();
                                if (Infos[slice_n].EStatus == FALSE)
                                    ev_StuffResults(*Results, Infos[slice_n], Infos[slice_n].VSeg, TRUE);
                            }
                        }
                    }
                    if (DLogCount > 0) { /* Collect the board fail info for the datalogger */
                        for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter) {
                            XS::SliceSegContext segcxt(*sl_iter);
                            
                            slice_n = (*sl_iter).GetSliceIndex();
                            XS_CollectFails(Infos[slice_n], DLogCount);
                            if(ProcessSites.Empty() == false)
                                XS_PatExecComm::GetXSComm().DoDataLog(ProcessSites, *sl_iter, (DeferedSites.Empty() == false) ? true : false, DLogCount, *Results);
                        }
                    }
                }
            }   
            else { /* Single segment service */
#else
            {
#endif
                sl_iter.Begin();
                XS::SliceSegContext segcxt(*sl_iter);
                //slice_n = (*sl_iter).GetSliceIndex();
                int32 VSeg = (int)(*sl_iter);
                if (DLogCount > 0) {
                    UTLDigitalDlogSliceCache* dlogSliceCache = UTLDigitalDlogCache::instance() -> GetDriverCache(XS::WFCompilerManager::instance() -> GetHardwareType(), UTLDigitalSlice(VSeg));
                    tr_assert(dlogSliceCache != NULL);
                    dlogSliceCache->Initialize();
                }
                ev_ExecInfoData Info;
                EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);
                Info.Init(VSegExecMode, site, VSeg, SeqId);
                ev_ExecStatusPolicy policy = XS_GetExecInfo(Info);
                if (policy == ev_SerializeSites) {
                    ProcessSites.ResetBit(site - 1);
                    DeferedSites.SetBit(site - 1);
                }
                else {
                    if (Info.EStatus == FALSE)
                        status = FALSE;
                    if (Results != NULL) /* Stuff the result into result data structure */
                        ev_StuffResults(*Results, Info, VSeg);
                    if (DLogCount > 0) { /* Collect the board fail info for the datalogger */
                        XS_CollectFails(Info, DLogCount);
                        if(ProcessSites.Empty() == false)
                            XS_PatExecComm::GetXSComm().DoDataLog(ProcessSites, *sl_iter, (DeferedSites.Empty() == false) ? true : false, DLogCount, *Results);
                    }
                }
            }  // segment 
        } // site
    }	// HWMS mode
#if ENABLE_MTD
    else if (NSlices > 1) {	// Non HWMS mode - Multi segment service
        for (sl_iter.Begin(); !sl_iter.End(); ++sl_iter) {
            XS::SliceSegContext segcxt(*sl_iter);
            
            slice_n = (*sl_iter).GetSliceIndex();
            int32 VSeg = (int)(*sl_iter);
            if (DLogCount > 0) {
                UTLDigitalDlogSliceCache* dlogSliceCache = UTLDigitalDlogCache::instance() -> GetDriverCache(XS::WFCompilerManager::instance() -> GetHardwareType(), UTLDigitalSlice(VSeg));
                tr_assert(dlogSliceCache != NULL);
                dlogSliceCache->Initialize();
            }
            EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);

            ev_ExecInfoData InfoGlobal; 
            InfoGlobal.Init(VSegExecMode, 0, VSeg, SeqId);
            int32 Igtsmd, Tssmode;
            XS_GetExecInfo_global(InfoGlobal, Igtsmd, Tssmode);

            ev_ExecInfoData PassCache;   // KK - to cache Pass info for all sites in the same segment
            PassCache.Init(VSegExecMode, 0, VSeg, SeqId);
            bool IsValidCache = false;

            ev_ExecInfoData *Infos = (ev_ExecInfoData *) alloca(NumSites * sizeof(ev_ExecInfoData));
            int site_n = 0;
            for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) { 
                Infos[site_n].Init(VSegExecMode, site, VSeg, SeqId);
                Infos[site_n].TSFSReg = InfoGlobal.TSFSReg;
                Infos[site_n].SiteFails = InfoGlobal.SiteFails;

                ProcessSites.SetBit(site - 1);
                ev_ExecStatusPolicy policy = XS_GetExecInfo_persite(Infos[site_n], Igtsmd, Tssmode, PassCache, IsValidCache);

                if (policy == ev_SerializeSites) {
                    ProcessSites.ResetBit(site - 1);
                    DeferedSites.SetBit(site - 1);
                }
                else {
                    if (Infos[site_n].EStatus == FALSE) 
                        status = FALSE;
                    if (Results != NULL && Infos[site_n].EStatus == FALSE) /* Stuff the result into result data structure */		    
                        ev_StuffResults(*Results, Infos[site_n], Infos[site_n].VSeg, TRUE);
                    if (DLogCount > 0)  {/* Collect the board fail info for the datalogger */
                        XS_CollectFails(Infos[site_n], DLogCount);
                }
                }
                site_n++; //???? Non HWMS mode
            } // site
            //fails for current slice's all sites are collected 
            //so we can DataLog fails for current slice's all sites
            if ((DLogCount > 0) && (ProcessSites.Empty() == false))
                XS_PatExecComm::GetXSComm().DoDataLog(ProcessSites, *sl_iter, (DeferedSites.Empty() == false) ? true : false, DLogCount, *Results);
        }	// segment
    }
    else {	 // Non HWMS mode - Single segment service
#else
    {
#endif
        sl_iter.Begin();
        XS::SliceSegContext segcxt(*sl_iter);
        //slice_n = (*sl_iter).GetSliceIndex();
        int32 VSeg = (int)(*sl_iter);
        if (DLogCount > 0) {
            UTLDigitalDlogSliceCache* dlogSliceCache = UTLDigitalDlogCache::instance() -> GetDriverCache(XS::WFCompilerManager::instance() -> GetHardwareType(), UTLDigitalSlice(VSeg));
            tr_assert(dlogSliceCache != NULL);
            dlogSliceCache->Initialize();
        }
        EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);

        ev_ExecInfoData InfoGlobal; 
        InfoGlobal.Init(VSegExecMode, 0, VSeg, SeqId);	// KK passing dummy site
        int32 Igtsmd, Tssmode;
        XS_GetExecInfo_global(InfoGlobal, Igtsmd, Tssmode);

        ev_ExecInfoData PassCache;   // KK - to cache Pass info for all sites in the same segment
        PassCache.Init(VSegExecMode, 0, VSeg, SeqId);	// KK passing dummy site
        bool IsValidCache = false;
                    
        ev_ExecInfoData *Infos = (ev_ExecInfoData *) alloca(NumSites * sizeof(ev_ExecInfoData));
        int site_n = 0;
        for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()){ 
            XS::SliceSegContext segcxt(*sl_iter, (UTL::SITE)site);
            
            Infos[site_n].Init(VSegExecMode, site, VSeg, SeqId);
            Infos[site_n].TSFSReg = InfoGlobal.TSFSReg;
            Infos[site_n].SiteFails = InfoGlobal.SiteFails;
            ProcessSites.SetBit(site - 1);
            ev_ExecStatusPolicy policy = XS_GetExecInfo_persite(Infos[site_n], Igtsmd, Tssmode, PassCache, IsValidCache);
            if (policy == ev_SerializeSites) {                        
                ProcessSites.ResetBit(site - 1);
                DeferedSites.SetBit(site - 1);
            }
            else {                      
                if (Infos[site_n].EStatus == FALSE)
                        status = FALSE;
                if (Results != NULL) 	/* Stuff the result into result data structure */
                        ev_StuffResults(*Results, Infos[site_n], VSeg);
                    if (DLogCount > 0) {	/* Collect the board fail info for the datalogger */
                        XS_CollectFails(Infos[site_n], DLogCount);
                    }
            }
            site_n++;
        } // site
        //fails for the only slice's all sites are collected 
        //so we can DataLog fails for this slice's all sites
        if ((DLogCount > 0) && (ProcessSites.Empty() == false))
            XS_PatExecComm::GetXSComm().DoDataLog(ProcessSites, *sl_iter, (DeferedSites.Empty() == false) ? true : false, DLogCount, *Results);
    }	// Non HWMS mode

    return DeferedSites;
}

static boolean ev_ProcessExecResultsMS(EVe_TestPatternsResult *Results = NULL, int32 DLogCount = 0)
{
    Region_Timer rt( "ev_ProcessExecResultsMS", __FILE__, __LINE__, 0);
    boolean status = TRUE;
    ev_SiteMaskT RemSites = ev_ProcessPartialResultsMS(status, Results, DLogCount);
    if (RemSites.Empty() == false) { /* Need to serialize all remaining sites */
        ev_SiteInfo SInfo;
        unsigned32 BusyWord = 0, IgtsmdVal = 0;
        unsigned32 pmdg_value = EVr_DNT_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF;
        unsigned32 tssof_value = (DLogCount > 1) ? DLogCount : 1;
        unsigned32 tssmode_value = EVr_RST_IGN_ALL_FAIL | EVr_RST_IGN_FAIL_TO_SHUTDOWN;
        ev_multi_int32 fail_word;
        int site = 0;
        int last_site = 0;
        for (site = ev_MaxSite; site > 0; site--) { /* calculate last site */
            if (RemSites.IsBitSet(site - 1)) {
                last_site = site;
                break;
            }
        }

        for (site = 1; site <= ev_MaxSite; site++) {
            if (RemSites.IsBitSet(site - 1)) {
// fprintf(stdout, "Mode 0 re-execute pattern for site %d\n", site);
                SInfo.SetSite(site);
                RunTime.SetActiveSites(SITE(site));
                XS_SyncToActiveSites(); /* will enable this site and remove all others */
                XS_ExecutePatterns(pmdg_value, tssof_value, tssmode_value);
                boolean stat = XS_ResolveBusyLoop(BusyWord, IgtsmdVal, fail_word, 0.0);
                if (stat == FALSE)
                    return FALSE;
                EVt_DPR_NAME->ExecComm.PatternReExecuted = TRUE;
		if (fail_word[site] == XS_PATTERN_EXECUTION_TIMEOUT)
		    Results -> fail_word[site] = XS_PATTERN_EXECUTION_TIMEOUT;
                if (ev_ProcessExecResultsSS(Results, DLogCount, (site == last_site) ? FALSE : TRUE) == FALSE)
                    status = FALSE;
            }
        }
    }
    return status;
}

/* ***************************************************************************** */

#define eve_ExecuteCont    5
#define eve_ExecuteSOF     6

/* ***************************************************************************** */

static boolean ev_PatExec_M0_xDMS(int DLogCount, EVe_TestPatternsResult &Result, unsigned32, XS_ExecPhase Phase)
{
    Region_Timer rt( "ev_PatExec_M0_xDMS", __FILE__, __LINE__, 0);
    //      - FOM (if DLogCount > 0, for datalog), NFOM so logs show last 1024 cycles for debug
    //      - TSSOF = max
    //      - TSSMODE = 0x300 (Ignore Fail to Shutdown, Run entire pattern)
    //      - Check TSFS for Stop/Continous mode
    //      - Get Pass/Fail information from FAFFLG for active sites
    //      - If only one site failing,
    //          - Cpm/Dpm/Count information available at log index 0
    //          - Look for smallest Count on all the board used for
    //            current site
    //      - If more than one sites failing,
    //          - read _FAFFLG16 for each failing sites and find how
    //            many sites are failing on each board
    //          - If all boards have only one site failing,
    //              - Cpm/Dpm/Count information available at log
    //                index 0
    //              - Look for smallest Count on all the board
    //                used for current site
    //          - If any board has more than one site failing,
    //              - Faster coding HACK here (can be optimized)
    //              - Execute each failing sites one at a time
    //                like SDSS
    //              - Get the results from multiple execution
    //                merged
    boolean status = TRUE;
    ev_SiteNumber site;
    ev_PackedSiteIterator Iter(cxt -> ActiveSites);
    Result.fail_word = XS_PATTERN_EXECUTION_FAIL; /* default all sites to FAIL condition */
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        Result.fail_word[site] = XS_PATTERN_EXECUTION_PASS; /* default active sites to PASS condition */
    }
    if ((Phase == XS_EXEC_PHASE_1) || (Phase == XS_EXEC_ALL_PHASES)) {
        /* Set logs to not wrap and fail only mode */
        unsigned32 pmdg_value = EVr_DNT_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF;
        if (DLogCount == 0)
            pmdg_value = EVr_DNT_NON_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_ON;
        /* No need to program TSSOF, as TSSMODE will be set to Ignore Fail to Shutdown */
        unsigned32 tssof_value = EVP_MAX_TSSOF;
        /* Ignore All Fail (OFF), Ignore Fail to Shutdown (ON) */
        unsigned32 tssmode_value = EVr_RST_IGN_ALL_FAIL | EVr_SET_IGN_FAIL_TO_SHUTDOWN;
        XS_ExecutePatterns(pmdg_value, tssof_value, tssmode_value);
        // After firing the execution, do prime the TSSMODE, otherwise it creates CH PATI hang when segment is changed
        if (Phase == XS_EXEC_PHASE_1) {
            volatile unsigned32 temp_BusyWord = evReg.Read(TSSMODE, 0); /* Prime one time */
        }
    }
    if ((Phase == XS_EXEC_PHASE_3) || (Phase == XS_EXEC_ALL_PHASES)) {
        unsigned32 BusyWord = 0;
        unsigned32 IgtsmdVal = 0;
        status = XS_ResolveBusyLoop(BusyWord, IgtsmdVal, Result.fail_word);
        if (status == FALSE) {
            return (status);
        }
        SavedDLogCount = (IgtsmdVal & EVr_AC_CONT_FLAG) ? DLogCount : 0;
        DLogCount = (IgtsmdVal & EVr_AC_CONT_FLAG) ? 0 : DLogCount;
        Result.info.result_size = 0;
        // Collect Pass/Fail status and Count information actoss all sites and segments
        status = ev_ProcessExecResultsMS(&Result, DLogCount);
    }
    return (status);
}

/* ***************************************************************************** */

typedef boolean (*evPExecPtr)(int, EVe_TestPatternsResult &, unsigned32, XS_ExecPhase);
boolean ev_PatExec_M1_xDMS(int DLogCount, EVe_TestPatternsResult &Result, unsigned32, XS_ExecPhase Phase);

//                            Mode1 non MTD,      Mode1 MTD,          Mode0 non MTD,      Mode0 MTD
evPExecPtr XS_ExecFuncs[] = { ev_PatExec_M1_xDMS, ev_PatExec_M1_xDMS, ev_PatExec_M0_xDMS, ev_PatExec_M0_xDMS };

boolean XS_PatExecExecute(int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, evd_ChangeContext Cxt, unsigned32 IFail, XS_ExecPhase Phase, XS_FX_PatternBurstStruct* exec_obj)
{
    if ((Result == NULL) || (exec_obj == NULL)) {
        throw std::runtime_error("Internal issue 1 in XS_PatExecExecute"); 
        return FALSE;
    }
    g_BurstId = BurstID;
    int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport burst(burstId);
    
    boolean status = TRUE;
    TR_DEBUG2(EV_TEST_4GL_PATTERN, BIT_0, 0, "Enter ev_Vx6_PatExecExecute (%d, %d)", PatExecMode, DLogCount);
    ev_delay_wait();
    boolean running_cont_pattern = ((PatExecMode == XS_TS_ContinuousPF) || (PatExecMode == XS_TS_ContinuousFull)) ? TRUE : FALSE;
    EVt_DPR_NAME->ExecComm.ReadyExec(evE_Active, evE_NoSyncFlag, FALSE, Cxt);
    ev_CaptureActiveSites(); /* Will capture entering site setup */
    XS_SyncToActiveSites ( TRUE); /* Will establish the correct site setup */
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();
    if ((Phase == XS_EXEC_PHASE_1) || (Phase == XS_EXEC_ALL_PHASES))
        ev_ExecCache.SetCache();
    ev_ExecCache.SetMsdiMode((Cxt & EVD_CONTEXT_MSD) ? true : false);
    ev_ExecCache.SetHWMSMode((Cxt & EVD_HARDWARE_MULTISITE) ? true : false);
    ev_ExecCache.SetTimeout(exec_obj->GetTimeout()); // store timeout for use in busy loop

    //Get Sites Number
    int32 NSites = ActiveSites.GetLargestSite();//ssss //+ 1;
    //Get Slices Number
    int NSlices = burst.GetDigitalSliceIter().GetNumSlices();
    
    // ExecSel will be:
    //     0: Single slice
    //     1: MTD
    int ExecSel((NSlices > 1) ? 1 : 0);
    ev_ExecCache.SetFractionalBusMode((NSlices > 1) ? true : false);
    switch (PatExecMode) {
        case XS_TS_ExecFullCONT:    /* Do MSDI execution, continue at fail, and process datalog */
            status = XS_ExecFuncs[ExecSel](DLogCount, *Result, eve_ExecuteCont, Phase);
            break;
        case XS_TS_ExecFullSOF:     /* Do MSDI execution, stop at fail, and process datalog */
        case XS_TS_DatalogOnly:     /* Only do datalog - no execution */
        case XS_TS_ExecPreload:     /* Used to generate stored states */
        case XS_TS_ExecLastPF:      /* Repeat the last execution */
        case XS_TS_ExecPF:          /* Do execution and return Pass / Fail status */
        case XS_TS_ExecLastFull:    /* Repeat the last execution and process datalog info */
        case XS_TS_ExecFull:        /* Do execution and process datalog info */
        case XS_TS_ExecOnly:        /* Only do execution - no results */
        case XS_TS_ExecOnlyOF:      /* Only do execution - overide fails */
        case XS_TS_ExecNoPolling:   /* Start a pattern and return control right away */
        case XS_TS_ContinuousPF:    /* Test pattern continue in Pass / Fail mode */
        case XS_TS_ContinuousFull:  /* Test pattern continue in datalog mode */
        default:
            { throw std::runtime_error("Internal issue 1 in XS_PatExecExecute"); }
            break;
    }
    if (ev_RestoreActiveSites()) /* Will restore to entering site setup */
        XS_SyncToActiveSites(); /* Will restored the correct site setup */
    if (EVt_DPR_NAME->ExecComm.PatternReExecuted == TRUE)
        XS_RestoreExecution(); /* Will restore original execution */

    ev_ExecCache.ResetTimeout(); // reset timeout value to be sure no value is left over

    TR_DEBUG1(EV_TEST_4GL_PATTERN, BIT_0, 0, "Exit  ev_Vx6_PatExecExecute () = %s", BooleanName(status));
    return status;
}

// This entry point into the execution logic is to facilitate the wait cadence syntax for msdi
// This will only be called during phase 3
boolean XS_PatExecWait(int BurstID, XS_TS_ExecMode PatExecMode, int DLogCount, EVe_TestPatternsResult *Result, XS_ExecPhase Phase, XS_FX_PatternBurstStruct* exec_obj)
{
    if ((Result == NULL) || (exec_obj == NULL)) {
        throw std::runtime_error("Internal issue 1 in XS_PatExecWait"); 
        return FALSE;
    }
    g_BurstId = BurstID;
    int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport burst(burstId);
    
    boolean status = TRUE;
    TR_DEBUG2(EV_TEST_4GL_PATTERN, BIT_0, 0, "Enter ev_Vx6_PatExecWait (%d, %d)", PatExecMode, DLogCount);
    //boolean running_cont_pattern = ((PatExecMode == XS_TS_ContinuousPF) || (PatExecMode == XS_TS_ContinuousFull)) ? TRUE : FALSE;
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();
    evd_ChangeContext context = EVD_CONTEXT_MSD;
    ev_CaptureActiveSites(); /* Will capture entering site setup */
    if (ev_ExecCache.IsHWMSMode())
        context = (evd_ChangeContext)(context | EVD_HARDWARE_MULTISITE);
    EVt_DPR_NAME->ExecComm.ReadyExec(evE_Active, evE_NoSyncFlag, FALSE, context);

    if (Phase != XS_EXEC_PHASE_3)
        return FALSE;

    ev_ExecCache.SetTimeout(exec_obj -> GetTimeout()); // store timeout for use in busy loop

    int32 NSites = cxt->ActiveSites.NumberOfSites(); // compute NSites before reducing context for hwms
    // so that multisite driver will be used.
    UTL::Sites cached_sites_for_hwms; // cache of original active sites to be restored later
    boolean sites_cached = FALSE;
    if (ev_ExecCache.IsHWMSMode() && exec_obj->AreSitesValid()) {
        // cache active sites and set active sites to user selected context
        Sites hwms_sites = exec_obj->GetUserSites();
        if (hwms_sites != ActiveSites) {
            cached_sites_for_hwms = ActiveSites;
            RunTime.SetActiveSites(hwms_sites);
            sites_cached = TRUE;
        }
    }
//+     ev_VSegmentInfo_struct *seg_cxt = cxt -> GetSegmentContext();
//+     int NSegs = (seg_cxt != NULL) ? seg_cxt -> NumVSegmentIds() : 1;
    int NSegs = burst.GetDigitalSliceIter().GetNumSlices();
    int ExecSel((NSegs > 1) ? 1 : 0);
    switch (PatExecMode) {
        case XS_TS_ExecFullCONT: /* Do MSDI execution, continue at fail, and process datalog */
            status = XS_ExecFuncs[ExecSel](DLogCount, *Result, eve_ExecuteCont, Phase);
            break;
        default:
            break;
    }

    ev_SiteIterator Iter(cxt -> ActiveSites);
    // gather tssmode data for each site for setting stopped flag based on wait mode
    ev_multi_int32 tssmode_val = 0;
    if (ev_ExecCache.IsHWMSMode()) {
        ev_CacheSegEnableContext SegEnCxt; // Save[/Restore] the SEGEN context upon construction[/destruction]
        for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            // Set the segment enable for current site
            evReg.Write(VSITEEN, 0, site); // Set the segment enable for current site
            tssmode_val[site] = evReg.Read(TSBUSY, 0);
        }
    }
    else {
        tssmode_val = evReg.Read(TSBUSY, 0);
    }

    // set stopped flag based on condition of tssmode and wait mode
    boolean *Stopped_Flag = exec_obj->GetStoppedFlag();
    for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        if (Result->fail_word[site] != XS_PATTERN_IN_CONTINUOUS_MODE) {
            if (tssmode_val[site] & EVr_AC_BUSY_BIT) {
                if ((exec_obj->GetWaitMode() & EV_MSDIBURST_WAIT_KA) && (tssmode_val[site] & EVr_AC_KAP_BUSY)) {
                    Stopped_Flag[site] = TRUE; // pattern is running, but in ka
                }
            }
            else {
                Stopped_Flag[site] = TRUE; // pattern has stopped
            }
        }
    }
    if (ev_RestoreActiveSites()) /* Will restore to entering site setup */
        XS_SyncToActiveSites(); /* Will restored the correct site setup */
    if (sites_cached) {
        RunTime.SetActiveSites(cached_sites_for_hwms);
    }
    ev_ExecCache.ResetTimeout(); // reset timeout value to be sure no value is left over

    TR_DEBUG1(EV_TEST_4GL_PATTERN, BIT_0, 0, "Exit  ev_Vx6_PatExecWait () = %s", BooleanName(status));
    return status;
}

/* ***************************************************************************** */

static DvmModeCyclePhase ev_GetCyclePhaseFromCount(EVP_ExecutionMode DvmExecMode, int32 DvmCount)
{
    DvmModeCyclePhase CyclePhase = ev_Cycle_A; // Default to 1st cycle (Cycle A)
    if (DvmCount > 0) {
        DvmCount -= 1; // In order to use mod using bit-wise & operator or % operator
        switch (DvmExecMode) {
            case EVP_ExecuteDVM:
                switch (DvmCount & 0x1) { // Use & 0x1 instead of % 2
                    case 0: return ev_Cycle_A;
                    case 1: return ev_Cycle_B;
                }
                break;
#if ENABLE_HFM
            case EVP_ExecuteDVM2:
                switch (DvmCount & 0x3) { // Use & 0x3 instead of % 4
                    case 0: return ev_Cycle_A;
                    case 1: return ev_Cycle_B;
                    case 2: return ev_Cycle_C;
                    case 3: return ev_Cycle_D;
                }
                break;
            case EVP_ExecuteDVM3:
                switch (DvmCount % 6) { // Can not use &, as its not binary modulo
                    case 0: return ev_Cycle_A;
                    case 1: return ev_Cycle_B;
                    case 2: return ev_Cycle_C;
                    case 3: return ev_Cycle_D;
                    case 4: return ev_Cycle_E;
                    case 5: return ev_Cycle_F;
                }
                break;
            case EVP_ExecuteDVM4:
                switch (DvmCount & 0x7) { // Use & 0x7 instead of % 8
                    case 0: return ev_Cycle_A;
                    case 1: return ev_Cycle_B;
                    case 2: return ev_Cycle_C;
                    case 3: return ev_Cycle_D;
                    case 4: return ev_Cycle_E;
                    case 5: return ev_Cycle_F;
                    case 6: return ev_Cycle_G;
                    case 7: return ev_Cycle_H;
                }
                break;
#endif
        }
    }
    return (CyclePhase);
}

static int32 ev_GetDVMAddrOffsetFromCount(EVP_ExecutionMode DvmExecMode, int32 DvmCount)
{
    int32 AddrOffset = 0;
    switch (DvmExecMode) {
        case EVP_ExecuteDVM:
        case EVP_ExecuteDVM2:
        case EVP_ExecuteDVM3:
        case EVP_ExecuteDVM4:
            DvmModeCyclePhase CyclePhase = ev_GetCyclePhaseFromCount(DvmExecMode, DvmCount);
            AddrOffset = ev_GetDVMAddrOffset(DvmExecMode, CyclePhase);
            break;
    }
    return (AddrOffset);
}

/* ***************************************************************************** */
/* Datalog service routines */

static ev_RTLS_func_results evPassFailEnums[16][2] = {
/* Pass *//* Fail */
FR_DONT_CARE, FR_DONT_CARE, /* EV_NOA       0  */
PASS_EDGE_FLOAT, FAIL_EDGE_FLOAT, /* EV_ES_FLOAT  1  */
PASS_EDGE_LOW, FAIL_EDGE_LOW, /* EV_ES_LOW    2  */
PASS_EDGE_HI, FAIL_EDGE_HI, /* EV_ES_HIGH   3  */
PASS_VALID_LEVEL, FAIL_VALID_LEVEL, /* EV_OW_VALID  4  */
PASS_FLOAT_WINDOW, FAIL_FLOAT_WINDOW, /* EV_OW_FLOAT  5  */
PASS_ACTIVE_WINDOW_LOW, FAIL_ACTIVE_WINDOW_LOW, /* EV_OW_LOW    6  */
PASS_ACTIVE_WINDOW_HI, FAIL_ACTIVE_WINDOW_HI, /* EV_OW_HIGH   7  */
PASS_EDGE_VALID, FAIL_EDGE_VALID, /* EV_ES_VALID  8  */
FR_INVALID_RESULT, FR_INVALID_RESULT, /* INVALID      9  */
FR_INVALID_RESULT, FR_INVALID_RESULT, /* INVALID      10 */
FR_INVALID_RESULT, FR_INVALID_RESULT, /* INVALID      11 */
FR_DONT_CARE, FR_DONT_CARE, /* EV_WIN       12 */
FR_INVALID_RESULT, FR_INVALID_RESULT, /* INVALID      13 */
FR_INVALID_RESULT, FR_INVALID_RESULT, /* EV_ESHI      14 */
FR_INVALID_RESULT, FR_INVALID_RESULT, /* EV_ESLI      15 */
};

static ev_RTLS_func_results evPassFailEnumsWin[4] = { FR_DONT_CARE, FAIL_ACTIVE_WINDOW_LOW, FAIL_ACTIVE_WINDOW_HI, FAIL_FLOAT_WINDOW };

static boolean EVe_HasFail(ev_RTLS_func_results fail_status)
{
    if ((fail_status >= FAIL_ACTIVE_WINDOW_LOW) && (fail_status < FR_INVALID_RESULT))
        return TRUE;
    return FALSE;
}

static boolean EVe_Passes(ev_RTLS_func_results fail_status)
{
    if ((fail_status > FR_DONT_CARE) && (fail_status < FAIL_ACTIVE_WINDOW_LOW))
        return TRUE;
    return FALSE;
}

#define EVP_SEQ_CPM_PATSEL_MASK 0xC0000000

static boolean ev_IsDspSendPin(int32 t_pin)
{
    // vlsi mode uses PMDP register to indicate DSP Send
    if ((evReg.Read(PMDP, t_pin) & 1) == 1)
        return TRUE;

    // msdi mode uses pattern select bits in SQCN register to indicate DSP send.
    // assumes only one sequence table entry which is true for MSDI at this time.
    int32 tgmode = evReg.Read(TGMODE, t_pin);
    bool in_msd_mode = ((tgmode & 0x00008000) != 0) ? true : false;
    int32 pat_select = 0;
    if (in_msd_mode) {
        int32 sqst = evReg.Read(_SQST16, t_pin);
        evReg.Write(FADPST, t_pin, sqst);
        int32 sqcn = evReg.Read(_SQCN4, t_pin);
        pat_select = sqcn & EVP_SEQ_CPM_PATSEL_MASK;
        if (pat_select == EVP_SEQ_CPM_PATSEL_DSP)
            return TRUE;
    }
    return FALSE;
}

inline bool evIsFX2Chip(int t_pin)
{
    return ((ev_conf.GetFXBoardChanMap(t_pin) == EVb_PECHS) || (ev_conf.GetFXBoardChanMap(t_pin) == EVb_PECFX2)) ? true : false;
}

inline void evCheckMasterMask(int32 t_pin, int32 &FailBits)
{
    if (evReg.Read(FAPFMSK, t_pin) & 1)
        FailBits = 0;
}

static bool evSubDoubleStrobe(int32 *TGEv, ev_RTLS_func_results *TGstat, ev_RTLS_func_results s1, ev_RTLS_func_results s2, int m1, int m2, int nmk = 4)
{
    int nfound = 0;
    int ii = 0;
    for (ii = 0; ii < nmk; ii++)
        if ((TGEv[ii] == m1) || (TGEv[ii] == m2))
            nfound++;
    if (nfound == 2) {
        bool first = true;
        for (ii = 0; ii < nmk; ii++) {
            if ((TGEv[ii] == m1) || (TGEv[ii] == m2)) {
                if (first) {
                    TGstat[ii] = s1;
                    first = false;
                }
                else
                    TGstat[ii] = s2;
            }
        }
        return true;
    }
    return false;
}

static ev_RTLS_func_results evPinDLEnumBase_VLSI16(int32 t_pin, int32 FailBits, int32 ltsa, bool from_msd = false)
{
    ev_RTLS_func_results ret = FR_DONT_CARE;
    evCheckMasterMask(t_pin, FailBits);
    // vlsi mode
    evReg.Write(FATSPTR, t_pin, EVr_FATSPTR_WP | ltsa);
    unsigned32 TG12EV = evReg.Read(TGR12EV, t_pin);
    unsigned32 TG34EV = evReg.Read(TGR34EV, t_pin);
    int32 TGEv[4];
    TGEv[0] = TG12EV & 0xF;
    TGEv[1] = (TG12EV & 0xF0000) >> 16;
    TGEv[2] = TG34EV & 0xF;
    TGEv[3] = (TG34EV & 0xF0000) >> 16;
    /* Separate out the ES3 events */
    char TGFail[4];
    int ii = 0;
    for (ii = 0; ii < 4; ii++)
        TGFail[ii] = (FailBits & (0x1 << ii)) ? 1 : 0;

    ev_RTLS_func_results TGstat[4];
    for (ii = 0; ii < 4; ii++)
        TGstat[ii] = evPassFailEnums[TGEv[ii]][TGFail[ii]];

    // When there is a window failure there are two bits returned for TG12 or TG34.
    // Use these bits to determine failure state. TG2 or TG4 must be window close (EV_CW) so the fail status
    // will be put on that TG. The status of TG1 or TG3 will be set to FR_DONT_CARE since it is not known.
    // EV_WIN or EV_CW is action 12
    if (FailBits != 0) {
        int fail_bits = FailBits & 0x3;
        if (TGEv[1] == EVr_DNT_TGEV_WIN && fail_bits) {
            TGstat[0] = FR_DONT_CARE;
            TGstat[1] = evPassFailEnumsWin[fail_bits];
            if (fail_bits == 0x1 && TGEv[0] == EVr_DNT_TGEV_OW_VALID)
                TGstat[1] = FAIL_VALID_LEVEL;
        }
        fail_bits = (FailBits >> 2) & 0x3;
        if (TGEv[3] == EVr_DNT_TGEV_WIN && fail_bits) {
            TGstat[2] = FR_DONT_CARE;
            TGstat[3] = evPassFailEnumsWin[fail_bits];
            if (fail_bits == 0x1 && TGEv[2] == EVr_DNT_TGEV_OW_VALID)
                TGstat[3] = FAIL_VALID_LEVEL;
        }
    }
    TR_DEBUG4(EV_GET_ERROR_LOG, BIT_4, 0, "    TG stats: %3d, %3d, %3d, %3d", TGstat[0], TGstat[1], TGstat[2], TGstat[3]);

    if (FailBits != 0) {
        if (from_msd) {
            if (!evSubDoubleStrobe(TGEv, TGstat, FR_DONT_CARE, FAIL_FLOAT_WINDOW, EVr_DNT_TGEV_ES2_FLOAT, EVr_DNT_TGEV_ES2_FLOAT))
                evSubDoubleStrobe(TGEv, TGstat, FR_DONT_CARE, FAIL_VALID_LEVEL, EVr_DNT_TGEV_ES2_VALID, EVr_DNT_TGEV_ES2_VALID);
        }
        int nfails = 0;
        for (ii = 0; ii < 4; ii++)
            if (TGFail[ii] = EVe_HasFail(TGstat[ii]))
                nfails++;
        if (nfails > 1)
            ret = MULTIPLE_STROBES_FAILED;
        else if (nfails == 1) {
            for (ii = 0; ii < 4; ii++) {
                if (TGFail[ii]) {
                    ret = TGstat[ii];
                    break;
                }
            }
        }
        else
            ret = FR_INVALID_RESULT;
    }
    else { /* passing pin */
        if (from_msd) {
            if (!evSubDoubleStrobe(TGEv, TGstat, FR_DONT_CARE, PASS_FLOAT_WINDOW, EVr_DNT_TGEV_ES2_FLOAT, EVr_DNT_TGEV_ES2_FLOAT))
                evSubDoubleStrobe(TGEv, TGstat, FR_DONT_CARE, PASS_VALID_LEVEL, EVr_DNT_TGEV_ES2_VALID, EVr_DNT_TGEV_ES2_VALID);
        }
        int npass = 0;
        for (ii = 0; ii < 4; ii++)
            if (TGFail[ii] = EVe_Passes(TGstat[ii]))
                npass++;
        if (npass > 1)
            ret = MULTIPLE_STROBES_PASSES;
        else if (npass == 1) {
            for (ii = 0; ii < 4; ii++) {
                if (TGFail[ii]) {
                    ret = TGstat[ii];
                    break;
                }
            }
        }
    }
    return ret;
}

// The first two versions of the FX2 TGEN will output junk on the marker events that are masked by
// selection of the drive / compare marker allocation in the SETUP register (bits 26 and 27). Once
// the version for the FX2 TGEN (due in summer of 2008) is release and all the original TGENs are
// filtered out, the definition can be set to zero to save a bit of run time execution time. .MED.
#define TGEN_READ_NOT_MASKING 1

static ev_RTLS_func_results evPinDLEnumBase_MSD16(int32 t_pin, int32 FailBits, int32 ltsa, int32 vector_data, int32 mask_data)
{
    ev_RTLS_func_results ret = FR_DONT_CARE;
    evCheckMasterMask(t_pin, FailBits);
    evReg.Write(FATSPTR, t_pin, EVr_FATSPTR_WP | ltsa);
    unsigned32 TG12EV = evReg.Read(TGR12EV, t_pin);
    unsigned32 TG34EV = evReg.Read(TGR34EV, t_pin);
    int32 TGEv[4];
    TGEv[0] = TG12EV & 0xF;
    TGEv[1] = (TG12EV & 0xF0000) >> 16;
    TGEv[2] = TG34EV & 0xF;
    TGEv[3] = (TG34EV & 0xF0000) >> 16;
    unsigned32 MSFMM_mask = evReg.Read(MSFMM, t_pin);
    unsigned32 MSFMM_CT_mask = (MSFMM_mask >> ((mask_data * 8) + 4)) & 0xF;
    // Remove the TG events based on the mask setting
    switch (mask_data) {
        case 0x2: // Its 'L' or 'H'
        case 0x3: // Its 'M' or 'V'
            if (MSFMM_CT_mask & 0x1) {
                TGEv[0] = 0;
            }
            if (MSFMM_CT_mask & 0x2) {
                TGEv[1] = 0;
            }
            if (MSFMM_CT_mask & 0x4) {
                TGEv[2] = 0;
            }
            if (MSFMM_CT_mask & 0x8) {
                TGEv[3] = 0;
            }
            break;
        default: // Its a drive event
            TGEv[0] = TGEv[1] = TGEv[2] = TGEv[3] = 0;
            break;
    }
    /* Separate out the ES3 events */

    char TGFail[4];
    int ii = 0;
    for (ii = 0; ii < 4; ii++)
        TGFail[ii] = (FailBits & (0x1 << ii)) ? 1 : 0;

    ev_RTLS_func_results TGstat[4];
    for (ii = 0; ii < 4; ii++)
        TGstat[ii] = evPassFailEnums[TGEv[ii]][TGFail[ii]];

    // When there is a window failure there are two bits returned for TG12 or TG34.
    // Use these bits to determine failure state. TG2 or TG4 must be window close (EV_CW) so the fail status
    // will be put on that TG. The status of TG1 or TG3 will be set to FR_DONT_CARE since it is not known.
    // EV_WIN or EV_CW is action 12
    if (FailBits != 0) {
        int fail_bits = FailBits & 0x3;
        if (TGEv[1] == EVr_DNT_TGEV_WIN && fail_bits) {
            TGstat[0] = FR_DONT_CARE;
            TGstat[1] = evPassFailEnumsWin[fail_bits];
            if (fail_bits == 0x1 && TGEv[0] == EVr_DNT_TGEV_OW_VALID)
                TGstat[1] = FAIL_VALID_LEVEL;
        }
        fail_bits = (FailBits >> 2) & 0x3;
        if (TGEv[3] == EVr_DNT_TGEV_WIN && fail_bits) {
            TGstat[2] = FR_DONT_CARE;
            TGstat[3] = evPassFailEnumsWin[fail_bits];
            if (fail_bits == 0x1 && TGEv[2] == EVr_DNT_TGEV_OW_VALID)
                TGstat[3] = FAIL_VALID_LEVEL;
        }
    }
    TR_DEBUG4(EV_GET_ERROR_LOG, BIT_4, 0, "    TG stats: %3d, %3d, %3d, %3d", TGstat[0], TGstat[1], TGstat[2], TGstat[3]);

    if (FailBits != 0) {
        int nfails = 0;
        if ((mask_data == 3) && (TGEv[2] != 0) && (TGEv[2] == TGEv[3])) { // double strobes - convert to window
            TGstat[2] = FR_DONT_CARE;
            TGstat[3] = ((TGEv[3] == EVr_DNT_TGEV_ES2_VALID) || (TGEv[3] == EVr_DNT_TGEV_ES1_VALID)) ? FAIL_VALID_LEVEL : FAIL_FLOAT_WINDOW;
        }
        for (ii = 0; ii < 4; ii++)
            if (TGFail[ii] = EVe_HasFail(TGstat[ii]))
                nfails++;
        if (mask_data == 0 && vector_data == 1)
            ret = FAIL_NONDETERMINISTIC;
        else if (nfails > 1)
            ret = MULTIPLE_STROBES_FAILED;
        else if (nfails == 1) {
            for (ii = 0; ii < 4; ii++) {
                if (TGFail[ii]) {
                    ret = TGstat[ii];
                    break;
                }
            }
        }
        else
            ret = FR_INVALID_RESULT;
    }
    else { /* passing pin */
        int npass = 0;
        if ((mask_data == 3) && (TGEv[2] != 0) && (TGEv[2] == TGEv[3])) { // double strobes - convert to window
            TGstat[2] = FR_DONT_CARE;
            TGstat[3] = ((TGEv[3] == EVr_DNT_TGEV_ES2_VALID) || (TGEv[3] == EVr_DNT_TGEV_ES1_VALID)) ? PASS_VALID_LEVEL : PASS_FLOAT_WINDOW;
        }
        for (ii = 0; ii < 4; ii++)
            if (TGFail[ii] = EVe_Passes(TGstat[ii]))
                npass++;
        if (mask_data == 0 && vector_data == 1)
            ret = PASS_NONDETERMINISTIC;
        else if (npass > 1)
            ret = MULTIPLE_STROBES_PASSES;
        else if (npass == 1) {
            for (ii = 0; ii < 4; ii++) {
                if (TGFail[ii]) {
                    ret = TGstat[ii];
                    break;
                }
            }
        }
    }
    return ret;
}

static ev_RTLS_func_results evPinDLEnumBase_MSD32(int32 t_pin, int32 FailBits, int32 ltsa, int32 vector_data, int32 mask_data)
{
    ev_RTLS_func_results ret = FR_DONT_CARE;
    evCheckMasterMask(t_pin, FailBits);
    evReg.Write(FATSPTR, t_pin, EVr_FATSPTR_WP | ltsa);
    unsigned32 TG12EV = evReg.Read(TGR12EV, t_pin);
    int32 TGEv[2];
    TGEv[0] = TG12EV & 0xF;
    TGEv[1] = (TG12EV & 0xF0000) >> 16;
    // Remove the TG events based on the mask setting
    if (mask_data < 2)
        TGEv[0] = TGEv[1] = 0;

#if TGEN_READ_NOT_MASKING
    int LSMask = (evReg.Read(SETUP, t_pin) >> 26) & 3; // D2R2, D3R1, D4R0, D3R1B
    switch (LSMask) {
        case 1: // D3R1
            TGEv[0] = 0;
            break;
        case 2: // D4R0
            TGEv[0] = TGEv[1] = 0;
            break;
        case 3: // D3R1B
            TGEv[1] = 0;
            break;
        default:
        case 0: // D2R2
            break;
    }
#endif
    /* Separate out the ES3 events */

    char TGFail[2];
    int ii = 0;
    for (ii = 0; ii < 2; ii++)
        TGFail[ii] = (FailBits & (0x1 << ii)) ? 1 : 0;

    ev_RTLS_func_results TGstat[2];
    for (ii = 0; ii < 2; ii++)
        TGstat[ii] = evPassFailEnums[TGEv[ii]][TGFail[ii]];

    // When there is a window failure there are two bits returned for TG12.
    // Use these bits to determine failure state. TG2 must be window close (EV_CW) so the fail status
    // will be put on that TG. The status of TG1 will be set to FR_DONT_CARE since it is not known.
    // EV_WIN or EV_CW is action 12
    if (FailBits != 0) {
        int fail_bits = FailBits & 0x3;
        if (TGEv[1] == EVr_DNT_TGEV_WIN && fail_bits) {
            TGstat[0] = FR_DONT_CARE;
            TGstat[1] = evPassFailEnumsWin[fail_bits];
            if (fail_bits == 0x1 && TGEv[0] == EVr_DNT_TGEV_OW_VALID)
                TGstat[1] = FAIL_VALID_LEVEL;
        }
    }
    TR_DEBUG2(EV_GET_ERROR_LOG, BIT_4, 0, "    TG stats: %3d, %3d", TGstat[0], TGstat[1]);

    if (FailBits != 0) {
        int nfails = 0;
        if ((mask_data == 3) && (TGEv[0] != 0) && (TGEv[0] == TGEv[1])) { // double strobes - convert to window
            TGstat[0] = FR_DONT_CARE;
            TGstat[1] = ((TGEv[1] == EVr_DNT_TGEV_ES2_VALID) || (TGEv[1] == EVr_DNT_TGEV_ES1_VALID)) ? FAIL_VALID_LEVEL : FAIL_FLOAT_WINDOW;
        }
        for (ii = 0; ii < 2; ii++)
            if (TGFail[ii] = EVe_HasFail(TGstat[ii]))
                nfails++;
        if (mask_data == 0 && vector_data == 1)
            ret = FAIL_NONDETERMINISTIC;
        else if (nfails > 1)
            ret = MULTIPLE_STROBES_FAILED;
        else if (nfails == 1) {
            for (ii = 0; ii < 2; ii++) {
                if (TGFail[ii]) {
                    ret = TGstat[ii];
                    break;
                }
            }
        }
        else
            ret = FR_INVALID_RESULT;
    }
    else { /* passing pin */
        int npass = 0;
        if ((mask_data == 3) && (TGEv[0] != 0) && (TGEv[0] == TGEv[1])) { // double strobes - convert to window
            TGstat[0] = FR_DONT_CARE;
            TGstat[1] = ((TGEv[1] == EVr_DNT_TGEV_ES2_VALID) || (TGEv[1] == EVr_DNT_TGEV_ES1_VALID)) ? PASS_VALID_LEVEL : PASS_FLOAT_WINDOW;
        }
        for (ii = 0; ii < 2; ii++)
            if (TGFail[ii] = EVe_Passes(TGstat[ii]))
                npass++;
        if (mask_data == 0 && vector_data == 1)
            ret = PASS_NONDETERMINISTIC;
        else if (npass > 1)
            ret = MULTIPLE_STROBES_PASSES;
        else if (npass == 1) {
            for (ii = 0; ii < 2; ii++) {
                if (TGFail[ii]) {
                    ret = TGstat[ii];
                    break;
                }
            }
        }
    }
    return ret;
}

static ev_RTLS_func_results evPinDLEnum_FX2_QCM(int32 t_pin, int32 FailBits, int32 ltsa, int32 CpmLog)
{
    // quad mux mode
    evCheckMasterMask(t_pin, FailBits);
    int32 pltsa = (CpmLog >> 18) & 0x2F;
    int32 orig_ltsa = ltsa;
    // 4bits pltsa + 3bits ltsa
    int32 vector_data = ltsa & 0x7;
    ltsa = ((pltsa & 0xF) << 3) | vector_data;
    // compute the tg where the timing event exists for this channel (channel C)
    int tg_needed = t_pin & 0x3;
    int data_pin = (t_pin & ~0x3) | 0x2;
    evReg.Write(FATSPTR, data_pin, EVr_FATSPTR_WP | ltsa);
    unsigned32 TGreg;
    if (tg_needed < 2)
        TGreg = evReg.Read(TGR12EV, data_pin);
    else
        TGreg = evReg.Read(TGR34EV, data_pin);

    unsigned32 TGev;
    if (tg_needed & 0x1)
        TGev = (TGreg & 0xF0000) >> 16;
    else
        TGev = TGreg & 0xF;

    char TGFail;
    TGFail = (FailBits) ? 1 : 0;

    ev_RTLS_func_results TGstat;
    TGstat = evPassFailEnums[TGev][TGFail];
    return TGstat;
}

// FX2 MSDI can be in MSD hardware mode or in VLSI hardware mode due to QCM
static ev_RTLS_func_results evPinDLEnum_FX2_MSD16(int32 t_pin, int32 FailBits, int32 ltsa, int32 CpmLog)
{
    if (evReg.Read(PSTMUX, t_pin) & 0x10000000) // quad mux mode
        return evPinDLEnum_FX2_QCM(t_pin, FailBits, ltsa, CpmLog);
    int32 pltsa = (CpmLog >> 18) & 0x2F;
    int32 vector_data = ltsa & 0x1;
    int32 mask_data = (ltsa >> 1) & 0x3;
    int32 rltsa = (pltsa << 1) | vector_data;
    return evPinDLEnumBase_MSD16(t_pin, FailBits, rltsa, vector_data, mask_data);
}

static ev_RTLS_func_results evPinDLEnum_FX2_MSD32(int32 t_pin, int32 FailBits, int32 ltsa, int32 CpmLog)
{
    int32 pltsa = (CpmLog >> 18) & 0x1E;
    int32 vector_data = ltsa & 0x1;
    int32 mask_data = (ltsa >> 1) & 0x3;
    int32 rltsa = (pltsa << 1) | (ltsa & 3);
    return evPinDLEnumBase_MSD32(t_pin, FailBits, rltsa, vector_data, mask_data);
}

// FX1 MSDI can be in MSD hardware mode or in VLSI hardware mode due to EMR - FX1 is always 16 pin
static ev_RTLS_func_results evPinDLEnum_FX1_MSD(int32 t_pin, int32 FailBits, int32 ltsa, int32 CpmLog)
{
    if ((evReg.Read(TGMODE, t_pin) & 0x8000) == 0) // VLSI mode
        return evPinDLEnumBase_VLSI16(t_pin, FailBits, ltsa, true);
    int32 pltsa = (CpmLog >> 18) & 0x2F;
    int32 vector_data = ltsa & 0x1;
    int32 mask_data = (ltsa >> 1) & 0x3;
    int32 rltsa = (pltsa << 1) | vector_data;
    return evPinDLEnumBase_MSD16(t_pin, FailBits, rltsa, vector_data, mask_data);
}

#if ENABLE_HFM
static int32 evPinGetCareMask_HFM(int32 t_pin, int32 ltsa, EVP_ExecutionMode exec_mode, DvmModeCyclePhase phase)
{
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
        evReg.Write(FATSPTR, t_pin, EVr_FATSPTR_WP | ltsa);
        unsigned32 TG12EV = evReg.Read(TGR12EV, t_pin);
        unsigned32 TG34EV = evReg.Read(TGR34EV, t_pin);
        int32 Mask = 0;
        switch (exec_mode) {
            case EVP_ExecuteDVM2:
                switch (phase) {
                    case ev_Cycle_A:
                    case ev_Cycle_C:
                        if ((TG12EV & 0xF) > 0)
                            Mask |= 0x1;
                        if (((TG12EV & 0xF0000) >> 16) > 0)
                            Mask |= 0x2;
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_D:
                        if ((TG34EV & 0xF) > 0)
                            Mask |= 0x1;
                        if (((TG34EV & 0xF0000) >> 16) > 0)
                            Mask |= 0x2;
                        break;
                }
                break;
            case EVP_ExecuteDVM3:
                switch (phase) {
                    case ev_Cycle_A:
                    case ev_Cycle_D:
                        if ((TG12EV & 0xF) > 0)
                            Mask = 1;
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_E:
                        if (((TG12EV & 0xF0000) >> 16) > 0)
                            Mask = 1;
                        break;
                    case ev_Cycle_C:
                    case ev_Cycle_F:
                        if ((TG34EV & 0xF) > 0)
                            Mask = 1;
                        break;
                }
                break;
            case EVP_ExecuteDVM4:
                switch (phase) {
                    case ev_Cycle_A:
                    case ev_Cycle_E:
                        if ((TG12EV & 0xF) > 0)
                            Mask = 1;
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_F:
                        if (((TG12EV & 0xF0000) >> 16) > 0)
                            Mask = 1;
                        break;
                    case ev_Cycle_C:
                    case ev_Cycle_G:
                        if ((TG34EV & 0xF) > 0)
                            Mask = 1;
                        break;
                    case ev_Cycle_D:
                    case ev_Cycle_H:
                        if (((TG34EV & 0xF0000) >> 16) > 0)
                            Mask = 1;
                        break;
                }
        }
        return Mask;
    }
    return 0;
}
#endif

#if ENABLE_HFM
static ev_RTLS_func_results evPinDatalogEnum_HFM(int32 t_pin, int32 FailBits, int32 ltsa, EVP_ExecutionMode VSegExecMode, DvmModeCyclePhase CyclePhase)
{
    ev_RTLS_func_results ret = FR_DONT_CARE;
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
        TR_DEBUG5(EV_GET_ERROR_LOG, BIT_4, 0, "Pin Datalog Enum: Channel %4d, FailBits %d, LTSA %d, VSegExecMode %d, CyclePhase %d", t_pin, FailBits, ltsa, VSegExecMode, CyclePhase);
        int32 MasterMask = evReg.Read(FAPFMSK, t_pin);
        if (MasterMask == 1)
            FailBits = 0;
        evReg.Write(FATSPTR, t_pin, EVr_FATSPTR_WP | ltsa);
        unsigned32 TG12EV = evReg.Read(TGR12EV, t_pin);
        unsigned32 TG34EV = evReg.Read(TGR34EV, t_pin);
        int32 TGEv[4];
        TGEv[0] = TGEv[1] = TGEv[2] = TGEv[3] = 0;
        switch (VSegExecMode) {
            case EVP_ExecuteDVM2:
                switch (CyclePhase) {
                    case ev_Cycle_A:
                    case ev_Cycle_C:
                        TGEv[0] = TG12EV & 0xF;
                        TGEv[1] = (TG12EV & 0xF0000) >> 16;
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_D:
                        TGEv[2] = TG34EV & 0xF;
                        TGEv[3] = (TG34EV & 0xF0000) >> 16;
                        break;
                }
                break;
            case EVP_ExecuteDVM3:
                switch (CyclePhase) {
                    case ev_Cycle_A:
                    case ev_Cycle_D:
                        TGEv[0] = TG12EV & 0xF;
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_E:
                        TGEv[1] = (TG12EV & 0xF0000) >> 16;
                        break;
                    case ev_Cycle_C:
                    case ev_Cycle_F:
                        TGEv[2] = TG34EV & 0xF;
                        break;
                }
                break;
            case EVP_ExecuteDVM4:
                switch (CyclePhase) {
                    case ev_Cycle_A:
                    case ev_Cycle_E:
                        TGEv[0] = TG12EV & 0xF;
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_F:
                        TGEv[1] = (TG12EV & 0xF0000) >> 16;
                        break;
                    case ev_Cycle_C:
                    case ev_Cycle_G:
                        TGEv[2] = TG34EV & 0xF;
                        break;
                    case ev_Cycle_D:
                    case ev_Cycle_H:
                        TGEv[3] = (TG34EV & 0xF0000) >> 16;
                        break;
                }
                break;
        }
        /* Separate out the ES3 events - Not supported in VX6
         if ((TGEv[0] >= 25) && (TGEv[0] <= 27)) TGEv[0] += 4;
         if ((TGEv[2] >= 25) && (TGEv[2] <= 27)) TGEv[2] += 4;
         */
        char TGFail[4];
        int ii;
        for (ii = 0; ii < 4; ii++)
            TGFail[ii] = (FailBits & (0x1 << ii)) ? 1 : 0;
        ev_RTLS_func_results TGstat[4];
        for (ii = 0; ii < 4; ii++)
            TGstat[ii] = evPassFailEnums[TGEv[ii]][TGFail[ii]];
        TR_DEBUG4(EV_GET_ERROR_LOG, BIT_4, 0, "    TG stats: %3d, %3d, %3d, %3d", TGstat[0], TGstat[1], TGstat[2], TGstat[3]);

        if (FailBits != 0) {
            int nfails = 0;
            for (ii = 0; ii < 4; ii++)
                if (TGFail[ii] = EVe_HasFail(TGstat[ii]))
                    nfails++;
            if (nfails > 1)
                ret = MULTIPLE_STROBES_FAILED;
            else if (nfails == 1) {
                for (ii = 0; ii < 4; ii++) {
                    if (TGFail[ii]) {
                        ret = TGstat[ii];
                        break;
                    }
                }
            }
            else
                ret = FR_INVALID_RESULT;
        }
        else { /* passing pin */
            int npass = 0;
            for (ii = 0; ii < 4; ii++)
                if (TGFail[ii] = EVe_Passes(TGstat[ii]))
                    npass++;
            if (npass > 1)
                ret = MULTIPLE_STROBES_PASSES;
            else if (npass == 1) {
                for (ii = 0; ii < 4; ii++) {
                    if (TGFail[ii]) {
                        ret = TGstat[ii];
                        break;
                    }
                }
            }
        }
    }
    return ret;
}
#endif

static void evCalcSourcePattern(int seg, int32 t_pin, int32 CpmLog, int32 CpmAddr, int32 DpmAddr, int &Pid, int &Offs)
{
    int cpm_pid = 0, cpm_offs = 0;
    int dpm_pid = 0, dpm_offs = 0;
    if (CpmAddr > 1)
        ev_pt_reverse_lookup(EVr_CPM, CpmAddr, &cpm_pid, &cpm_offs, seg);
    ev_pt_reverse_lookup(EVr_DPM, DpmAddr, &dpm_pid, &dpm_offs, seg);
    if (cpm_pid > 0) {
        Pid = cpm_pid;
        Offs = cpm_offs;
        if (dpm_pid > 0) { /* both patterns active, check to see if CPM is the master */
            evReg.Write(_CPMPTR16, t_pin, CpmLog);
            int32 pltsa = evReg.Read(_TSCLTSA16, t_pin);
            SWAP_4_BYTES(pltsa);
            int32 ltsa = ((unsigned8 *) &pltsa)[CpmLog & 0x3];
            if (((CpmLog >> 18) & 0x3F) != ltsa) {
                Pid = dpm_pid;
                Offs = dpm_offs;
            }
        }
    }
    else if (dpm_pid > 0) {
        Pid = dpm_pid;
        Offs = dpm_offs;
    }
    TR_DEBUG7(EV_GET_ERROR_LOG, BIT_12, 0, "evCalcSourcePattern(%d, %d, %d, %d, %d): Pid %d, Offset %d", seg, t_pin, CpmLog, CpmAddr, DpmAddr, Pid, Offs);
}

static int32 evGetLtsa(int32 t_pin, int32 CpmAddr, int32 DpmAddr, int32 PatData, int Pid)
{
    int32 Vec = 0;
    XS_PatternLV * xspat = XS_PatternLVManager::Instance()->GetPatternPid(Pid);

    bool is_dpmos = xspat ? xspat->IsScanPatternType() : false;
    if (is_dpmos) {
        bool isScanChannel = false;
        utl_IPinML iPinML = UTL_GetInternalPinML(xspat->GetScanPins());
        for (utl_IPinMLIter pinItr = iPinML.Begin(); !pinItr.End(); pinItr++)
        {
            if (pinItr->GetInstance() == t_pin)
            {
                isScanChannel = true;
                break;
            }
        }
        evReg.Write(FADPST, t_pin, DpmAddr); 
        int32 Dpaim1Word = evReg.Read(_DPAIM116, t_pin);
        SWAP_4_BYTES(Dpaim1Word);
        int shift_bit = ((unsigned8 *) &Dpaim1Word)[DpmAddr & 0x3] & 0x20;
        if (shift_bit) {
            // the Dpm Address is a scan vector so retrieve the background vector data
            int32 bg_addr = xspat->GetBackgroundVectorAddress(DpmAddr);
            if (bg_addr >= 0) {
                evReg.Write(FADPST, t_pin, bg_addr);
                int32 BackgroundWord = evReg.Read(FADPM, t_pin);
                SWAP_4_BYTES(BackgroundWord);
                Vec = ((unsigned8 *) &BackgroundWord)[bg_addr & 0x3];
            }

            if (isScanChannel) {
                // merge the base scan timeset into the data
                Vec = (Vec & 0x3C) | (PatData & 0x3);
            }
        }
        else {
            // non scan vector in DPMOS pattern
            evReg.Write(FADPST, t_pin, DpmAddr);
            int32 PatWord = evReg.Read(FADPM, t_pin);
            SWAP_4_BYTES(PatWord);
            Vec = ((unsigned8 *) &PatWord)[DpmAddr & 0x3];
        }
    }
    else {
        // non dpmos pattern
        evReg.Write(CPMPTR, t_pin, CpmAddr);
        int32 PatWord = evReg.Read(FACPM, t_pin);
        SWAP_4_BYTES(PatWord);
        Vec = ((unsigned8 *) &PatWord)[CpmAddr & 0x3];
        int32 SS = (Vec >> 6) & 0x3;
        switch (SS) {
            case 1: /* DPM */
                if (ev_IsDspSendPin(t_pin) == FALSE) {
                    evReg.Write(FADPST, t_pin, DpmAddr);
                    PatWord = evReg.Read(FADPM, t_pin);
                    SWAP_4_BYTES(PatWord);
                    Vec = ((unsigned8 *) &PatWord)[DpmAddr & 0x3];
                    return (Vec & 0x3F);
                }
                /* if we get to here, it's DSP send */
            case 3: /* APG */
                Vec = (Vec & 0x3E) + (PatData & 1);
                return Vec;
            case 2: /* Scan */
                Vec = (Vec & 0x3C) + (PatData & 3);
                return Vec;
            case 0: /* CPM */
            default:
                break;
        }
    } //end if (is_dpmos)
    return (Vec & 0x3F);
}

#if ENABLE_HFM
static int32 evGetLtsa_HFM(int32 t_pin, int32 CpmLog, int32 CpmAddr, int32 DpmAddr, EVP_ExecutionMode VSegExecMode, DvmModeCyclePhase CyclePhase, int Pid)
{
    int32 Vec = evGetLtsa(t_pin, CpmAddr, DpmAddr, 0, Pid);
    // Compute LTSA by taking 4 bits from PLTSA and 2 bits from Pattern (Vec)
    int32 ptsa_4_bits = (CpmLog >> 16) & 0x7C; // Shift right 2 bits less, so as don't have to shift left again
    int32 pattern_2_bits = 0;
    switch (VSegExecMode) {
        case EVP_ExecuteDVM2:
            switch (CyclePhase) {
                case ev_Cycle_A:
                case ev_Cycle_C:
                    pattern_2_bits = ((Vec >> 2) & 0x2) | (Vec & 0x1);
                    break;
                case ev_Cycle_B:
                case ev_Cycle_D:
                    pattern_2_bits = ((Vec >> 4) & 0x2) | ((Vec >> 2) & 0x1);
                    break;
            }
            break;
        case EVP_ExecuteDVM3:
            switch (CyclePhase) {
                case ev_Cycle_A:
                case ev_Cycle_D:
                    pattern_2_bits = ((Vec >> 2) & 0x2) | (Vec & 0x1);
                    break;
                case ev_Cycle_B:
                case ev_Cycle_E:
                    pattern_2_bits = ((Vec >> 3) & 0x2) | ((Vec >> 1) & 0x1);
                    break;
                case ev_Cycle_C:
                case ev_Cycle_F:
                    pattern_2_bits = ((Vec >> 4) & 0x2) | ((Vec >> 2) & 0x1);
                    break;
            }
            break;
        case EVP_ExecuteDVM4: {
            int32 VecE = 0, VecO = 0;
            if ((t_pin & 0x1) == 0) { // Even tester channel
                VecO = evGetLtsa(t_pin + 1, CpmAddr, DpmAddr, 0, Pid);
                VecE = Vec;
                switch (CyclePhase) {
                    case ev_Cycle_A:
                    case ev_Cycle_E:
                        pattern_2_bits = ((VecE >> 3) & 0x2) | (VecE & 0x1);
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_F:
                        pattern_2_bits = ((VecE >> 4) & 0x2) | ((VecE >> 1) & 0x1);
                        break;
                    case ev_Cycle_C:
                    case ev_Cycle_G:
                        pattern_2_bits = ((VecO >> 3) & 0x2) | ((VecE >> 2) & 0x1);
                        break;
                    case ev_Cycle_D:
                    case ev_Cycle_H:
                        pattern_2_bits = ((VecO >> 4) & 0x2) | ((VecE >> 3) & 0x1);
                        break;
                }
            }
            else { // Odd tester channel
                VecO = Vec;
                VecE = evGetLtsa(t_pin - 1, CpmAddr, DpmAddr, 0, Pid);
                switch (CyclePhase) {
                    case ev_Cycle_A:
                    case ev_Cycle_E:
                        pattern_2_bits = ((VecE >> 3) & 0x2) | (VecO & 0x1);
                        break;
                    case ev_Cycle_B:
                    case ev_Cycle_F:
                        pattern_2_bits = ((VecE >> 4) & 0x2) | ((VecO >> 1) & 0x1);
                        break;
                    case ev_Cycle_C:
                    case ev_Cycle_G:
                        pattern_2_bits = ((VecO >> 3) & 0x2) | ((VecO >> 2) & 0x1);
                        break;
                    case ev_Cycle_D:
                    case ev_Cycle_H:
                        pattern_2_bits = ((VecO >> 4) & 0x2) | ((VecO >> 3) & 0x1);
                        break;
                }
            }
        }
            break;
    }
    return (ptsa_4_bits | pattern_2_bits);
}
#endif

// *****************************************************************************
#if ENABLE_HFM
int XS_PatExecComm::ProcessPhantomCycle(int site, int seg, int count, int32 cpm_log, int32 dpm_addr)
{

    ev_SegPhantomInfo PInfo;
    ev_FailsCache& fails_cache = cxt->GetFailsCache();
    if (fails_cache.GetPhantomInfo(seg, count, PInfo, site) > 0) {
        int nchans = PInfo.PhantomPins.size();
        if (nchans > 0) {
            std::vector<int> Mask(nchans, 0);
            EVP_ExecutionMode exec_mode = cxt -> GetVSegmentExecMode(seg);
            DvmModeCyclePhase phase = ev_GetCyclePhaseFromCount(exec_mode, count);
            for (int tc = 0; tc < nchans; tc++) {
                if (PInfo.PhantomPins[tc] >= 0) {
                    int t_pin = PInfo.PhantomPins[tc];
                    int ltsa = evGetLtsa_HFM(t_pin, cpm_log, cpm_log & 0xFFFF, dpm_addr, exec_mode, phase, 0);
                    Mask[tc] = evPinGetCareMask_HFM(t_pin, ltsa, exec_mode, phase);
                }
            }
            if (fails_cache.RemoveFakeFails(seg, count, (exec_mode == EVP_ExecuteDVM2) ? true : false, PInfo.PhantomPins, Mask, site) == 0)
                count = 0; // tells ev_tc that this cycle needs to be removed
        }
    }

    return count;
}
#endif

/* ***************************************************************************** */

inline void ev_AdjustForDVM(EVP_ExecutionMode mode, int32 count, int32 &CpmAddr, int32 &DpmAddr)
{
    if (mode == EVP_ExecuteDVM) {
        CpmAddr *= 2;
        if ((count & 1) == 0) { /* B address */
            CpmAddr += 1;
            DpmAddr += 1;
        }
    }
}

#if ENABLE_HFM
static void ProcessFails_HFM(proc_fails_struct &pf, VIntArray &Pids, VIntArray &Offs)
{

    boolean RegCapOnlyFail = FALSE;
    ev_FailsCache &failsCache = cxt->GetFailsCache();

    if ((pf.bdmaska != 0) || (pf.bdmaskb != 0)) {
        if ((pf.attr != NULL) && (pf.bd_tch >= 0) && (pf.count >= 0)) {
            evReg.Write(LGPTR, pf.bd_tch, (EVP_LGPTR_USE_FOM | pf.bdinfo));
            if ((pf.exec_mode == EVP_ExecuteDVM4 || pf.exec_mode == EVP_ExecuteDVM2) && failsCache.GetLGPTR(pf.bd_tch) < 0)
                RegCapOnlyFail = TRUE;

            unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, pf.bd_tch) & 0x55555555);
            unsigned32 failword_00_07 = evReg.Read(FAILSD8, pf.bd_tch) & ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
            unsigned32 failword_08_15 = evReg.Read(FAILSD8, pf.bd_tch + 8) & ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
            // Update the failword for current cycle phase based on count
            DvmModeCyclePhase CountCyclePhase = ev_GetCyclePhaseFromCount(pf.exec_mode, pf.count);
            failword_00_07 &= GetHFMDLog8MaskForCyclePhase(pf.bdmaska, CountCyclePhase, pf.exec_mode);
            failword_08_15 &= GetHFMDLog8MaskForCyclePhase(pf.bdmaskb, CountCyclePhase, pf.exec_mode);
            int32 CpmAddr = 0;
            int32 DpmAddr = 0;
            int32 CpmLog = 0;
            if (RegCapOnlyFail == FALSE) {
                // The fail is a fail logged by the PatGen, read the CPM and DPM address from the log.
                CpmLog = evReg.Read(CPMALD, pf.bd_tch);
                DpmAddr = evReg.Read(DPMALD, pf.bd_tch) & 0xFFFFFFF;
                CpmAddr = (CpmLog & 0xFFF) * 2;

                if (ev_GetDVMAddrOffsetFromCount(pf.exec_mode, pf.count)) { /* Odd Log address */
                    CpmAddr += 1;
                    DpmAddr += 1;
                }
            }
            else {
                CpmLog = pf.cpm_log;
                CpmAddr = (CpmLog & 0xFFF) * 2;
                if (ev_GetDVMAddrOffsetFromCount(pf.exec_mode, pf.count)) /* Odd Log address */
                    CpmAddr += 1;
                DpmAddr = pf.dpm_addr;
            }

            for (int ch = 0; ch < (PINS_PER_CPM / 2); ch++) {
                if (failword_00_07 != 0) {
                    int t_pin = pf.bd_tch + ch;
                    unsigned32 FailBits = (failword_00_07 >> (ch << 2)) & 0xF;
                    if (FailBits > 0) {
                        if (Pids[pf.seg_n] < 1)
                            evCalcSourcePattern(pf.seg, pf.bd_tch, CpmLog, CpmAddr, DpmAddr, Pids[pf.seg_n], Offs[pf.seg_n]);
                        int ltsa = evGetLtsa_HFM(t_pin, CpmLog, CpmAddr, DpmAddr, pf.exec_mode, CountCyclePhase, Pids[pf.seg_n]);
                        pf.attr[t_pin] = evPinDatalogEnum_HFM(t_pin, FailBits, ltsa, pf.exec_mode, CountCyclePhase);
                    }

                    pf.num_chans++;
                }
                if (failword_08_15 != 0) {
                    int t_pin = pf.bd_tch + 8 + ch;
                    unsigned32 FailBits = (failword_08_15 >> (ch << 2)) & 0xF;
                    if (FailBits > 0) {
                        if (Pids[pf.seg_n] < 1)
                            evCalcSourcePattern(pf.seg, pf.bd_tch + 8, CpmLog, CpmAddr, DpmAddr, Pids[pf.seg_n], Offs[pf.seg_n]);
                        int ltsa = evGetLtsa_HFM(t_pin, CpmLog, CpmAddr, DpmAddr, pf.exec_mode, CountCyclePhase, Pids[pf.seg_n]);
                        pf.attr[t_pin] = evPinDatalogEnum_HFM(t_pin, FailBits, ltsa, pf.exec_mode, CountCyclePhase);
                        pf.num_chans++;
                    }
                }
            }
        }
    }
}
#endif

// assumes MSDI usage and PEC in FX1, MSD, VLSI hardware mode, or VLSI four way mux
static void ProcessFails_MSD16_FX1(proc_fails_struct &pf, VIntArray &Pids, VIntArray &Offs)
{
    if ((pf.attr != NULL) && (pf.bd_tch >= 0) && (pf.count >= 0)) {
        if (pf.bdmaska != 0) {
            evReg.Write(LGPTR, 0, pf.bdinfo);
            unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, pf.bd_tch) & 0x55555555);
            int32 failword_00_07 = evReg.Read(FAILSD8, pf.bd_tch) & ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
            int32 failword_08_15 = evReg.Read(FAILSD8, pf.bd_tch + 8) & ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
            char is_4mux_mode[4];
            for (int mx = 0; mx < 4; mx++) {
                is_4mux_mode[mx] = ((evReg.Read(PSTMUX, pf.bd_tch + mx * 4) & 0x10000000) >> 28);
            }
            int32 patdata = evReg.Read(PLOGD16, pf.bd_tch);
            int32 CpmLog = evReg.Read(CPMALD, pf.bd_tch);
            int32 CpmAddr = CpmLog & 0xFFF;
            int32 DpmAddr = evReg.Read(DPMALD, pf.bd_tch) & 0xFFFFFFF;
            ev_AdjustForDVM(pf.exec_mode, pf.count, CpmAddr, DpmAddr);
            for (int ch = 0; ch < PINS_PER_CPM / 2; ch++) {
                int32 FailBits = 0;
                if (failword_00_07 != 0) {
                    if (is_4mux_mode[ch >> 2])
                        FailBits = (failword_00_07 >> ((ch & 0x4) * 4 + 8)) & (0x1 << (ch & 0x3));
                    else
                        FailBits = (failword_00_07 >> (ch << 2)) & 0xF;
                    if (FailBits > 0) {
                        if (Pids[pf.seg_n] < 1)
                            evCalcSourcePattern(pf.seg, pf.bd_tch, CpmLog, CpmAddr, DpmAddr, Pids[pf.seg_n], Offs[pf.seg_n]);
                        int t_pin = pf.bd_tch + ch;
                        int ltsa = evGetLtsa(t_pin, CpmAddr, DpmAddr, (patdata >> (ch << 1)) & 0x3, Pids[pf.seg_n]);
                        pf.attr[t_pin] = evPinDLEnum_FX1_MSD(t_pin, FailBits, ltsa, CpmLog);
                        pf.num_chans++;
                    }
                }
                if (failword_08_15 != 0) {
                    if (is_4mux_mode[ch >> 2])
                        FailBits = (failword_08_15 >> ((ch & 0x4) * 4 + 8)) & (0x1 << (ch & 0x3));
                    else
                        FailBits = (failword_08_15 >> (ch << 2)) & 0xF;
                    if (FailBits > 0) {
                        if (Pids[pf.seg_n] < 1)
                            evCalcSourcePattern(pf.seg, pf.bd_tch + 8, CpmLog, CpmAddr, DpmAddr, Pids[pf.seg_n], Offs[pf.seg_n]);
                        int t_pin = pf.bd_tch + 8 + ch;
                        int ltsa = evGetLtsa(t_pin, CpmAddr, DpmAddr, (patdata >> ((ch + 8) << 1)) & 0x3, Pids[pf.seg_n]);
                        pf.attr[t_pin] = evPinDLEnum_FX1_MSD(t_pin, FailBits, ltsa, CpmLog);
                        pf.num_chans++;
                    }
                }
            }
        }
    }
}

// assumes MSDI usage and PEC in 32 pin (HD) mode, processed as two 16 pin halfs from below
static void ProcessFails_MSD16_FX2(proc_fails_struct &pf, VIntArray &Pids, VIntArray &Offs)
{
    if ((pf.attr != NULL) && (pf.bd_tch >= 0) && (pf.count >= 0)) {
        if (pf.bdmaska != 0) {
            evReg.Write(LGPTR, 0, pf.bdinfo);
            int32 CpmLog = evReg.Read(CPMALD, pf.bd_tch);
            unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, pf.bd_tch) & 0x55555555);
	    unsigned32 pin_masks[2];
            pin_masks[0] = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
            pin_masks[1] = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
            for (int gr = 0; gr < 2; gr++) {
                int32 gr_off = gr * (PINS_PER_CPM / 2);
                int32 failword = evReg.Read(FAILSD8, pf.bd_tch + gr_off) & pin_masks[gr];
                if (failword != 0) {
                    if (Pids[pf.seg_n] < 1) {
                        int32 CpmAddr = CpmLog & 0xFFF;
                        int32 DpmAddr = evReg.Read(DPMALD, pf.bd_tch) & 0xFFFFFFF;
                        ev_AdjustForDVM(pf.exec_mode, pf.count, CpmAddr, DpmAddr);
                        evCalcSourcePattern(pf.seg, pf.bd_tch, CpmLog, CpmAddr, DpmAddr, Pids[pf.seg_n], Offs[pf.seg_n]);
                    }
                    for (int b4 = 0; b4 < PINS_PER_CPM / 8; b4++) {
                        int b4_off = b4 * 4;
                        int32 patdata = evReg.Read(PLOGD4, pf.bd_tch + gr_off + b4_off);
                        for (int ch = 0; ch < PINS_PER_CPM / 4; ch++) {
                            int32 FailBits = (failword >> ((b4_off + ch) << 2)) & 0xF;
                            if (FailBits > 0) {
                                int32 ltsa = (patdata >> (ch << 3)) & 0x7;
                                int32 t_pin = pf.bd_tch + gr_off + b4_off + ch;
                                pf.attr[t_pin] = evPinDLEnum_FX2_MSD16(t_pin, FailBits, ltsa, CpmLog);
                                pf.num_chans++;
                            }
                        }
                    }
                }
            }
        }
    }
}

// assumes MSDI usage and PEC in 32 pin (HD) mode, processed as two 16 pin halfs from below
static void ProcessFails_MSD32(proc_fails_struct &pf, VIntArray &Pids, VIntArray &Offs)
{
    if ((pf.attr != NULL) && (pf.bd_tch >= 0) && (pf.count >= 0)) {
        if (pf.bdmaska != 0) {
            unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, pf.bd_tch) & 0x55555555);
	    pin_mask_tch_00_15 |= (pin_mask_tch_00_15 << 1);
            evReg.Write(LGPTR, 0, pf.bdinfo);
            int32 CpmLog = evReg.Read(CPMALD, pf.bd_tch);
            int32 failword = evReg.Read(FAILSD16, pf.bd_tch) & pin_mask_tch_00_15;
            if (failword != 0) {
                for (int gr = 0; gr < 2; gr++) {
                    int32 gr_off = gr * (PINS_PER_CPM / 2);
                    if (Pids[pf.seg_n] < 1) {
                        int32 CpmAddr = CpmLog & 0xFFF;
                        int32 DpmAddr = evReg.Read(DPMALD, pf.bd_tch) & 0xFFFFFFF;
                        ev_AdjustForDVM(pf.exec_mode, pf.count, CpmAddr, DpmAddr);
                        evCalcSourcePattern(pf.seg, pf.bd_tch, CpmLog, CpmAddr, DpmAddr, Pids[pf.seg_n], Offs[pf.seg_n]);
                    }
                    for (int b4 = 0; b4 < PINS_PER_CPM / 8; b4++) {
                        int b4_off = b4 * 4;
                        int32 patdata = evReg.Read(PLOGD4, pf.bd_tch + gr_off + b4_off);
                        for (int ch = 0; ch < PINS_PER_CPM / 4; ch++) {
                            int32 FailBits = (failword >> ((gr_off + b4_off + ch) << 1)) & 0x3;
                            if (FailBits > 0) {
                                int32 ltsa = (patdata >> (ch << 3)) & 0x7;
                                int32 t_pin = pf.bd_tch + gr_off + b4_off + ch;
                                pf.attr[t_pin] = evPinDLEnum_FX2_MSD32(t_pin, FailBits, ltsa, CpmLog);
                                pf.num_chans++;
                            }
                        }
                    }
                }
            }
        }
    }
}

// *****************************************************************************

XS_PatExecComm &XS_PatExecComm::GetXSComm()
{
    tr_assert(sizeof(XS_PatExecComm) == sizeof(ev_pattern_exec_comm_struct));
    return *((XS_PatExecComm *) &EVt_DPR_NAME->ExecComm);
} // XS_PatExecComm::GetXSComm ()

// *****************************************************************************

boolean XS_PatExecComm::AddFails(int site, 
                                 const UTLDigitalSlice &slice,
                                 UTLDigitalDlogSiteCache* dlogSiteCache, 
                                 VIntArray &segs, 
                                 VIntArray &Info, 
                                 int NSegs, 
                                 const EVe_TestPatternsResult *res, 
                                 VIntArray &cache, 
                                 VIntArray& Addrs)
{
    //Region_Timer rt( "AddFails", __FILE__, __LINE__, 0);

    int seg_list[128];
    int count_list[128];
    int cpm_log_list[128];
    int dpm_addr_list[128];
    int nsegs = 0;
    int ii = 0;
    ev_SegDlogSetup *dlsetup = (ev_SegDlogSetup *) Info.GetArray();
    if (dlsetup == NULL)
        return TRUE;

    int32* addrs = Addrs.GetArray();
    if (addrs == NULL)
        return TRUE;

    boolean DoCache = (TriggerFlags & ev_VX6_collect_all) ? TRUE : FALSE;
    EVe_TestPatternsResult *Res = (EVe_TestPatternsResult *) res;

    if (DoCache)
        cache.PreSize(MAX_TESTER_PINS - 1);

    for (ii = 0; ii < NSegs; ii++) {
        if (dlsetup[ii].Status == FALSE) {
            count_list[nsegs] = dlsetup[ii].Count;
            cpm_log_list[nsegs] = addrs[ii * 2];
            dpm_addr_list[nsegs] = addrs[ii * 2 + 1];
            seg_list[nsegs++] = segs[ii];
        }
    }

    if (nsegs > 0) {
        UTLDigitalSetupSupport setup(UTLTestProgSupport::GetActiveDigitalID());
        UTL::PinML patsetup_pinlist = setup.GetPins(slice);
        utl_IPinML iPinML = UTL_GetInternalPinML(patsetup_pinlist);
        iPinML.SetFilter(XS::WFCompilerManager::GetHardwareTypes()); 

        // Clear the attr before filling with new fail information
        memset(attr, FR_DONT_CARE, sizeof(attr));

        proc_fails_struct pf;
        pf.attr = attr;
        pf.site = site;
        pf.nsegs = nsegs;

        pf.num_chans = 0;
        VIntArray Pids;
        Pids.PreSize(pf.nsegs);
        VIntArray Offs;
        Offs.PreSize(pf.nsegs);

        for (pf.seg_n = 0; pf.seg_n < pf.nsegs; pf.seg_n++) {

            pf.seg = seg_list[pf.seg_n];
            pf.count = count_list[pf.seg_n];
            pf.cpm_log = cpm_log_list[pf.seg_n];
            pf.dpm_addr = dpm_addr_list[pf.seg_n];

            FailInfoSiteRecord *Rec = cxt -> GetFailInfoSiteRecord(pf.site, pf.seg);
            PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(UTLTestProgSupport::GetActiveDigitalID(), pf.site, pf.seg);
            pf.exec_mode = cxt -> GetVSegmentExecMode(pf.seg);
            if ((Rec != NULL) && (BdRec != NULL) && (pf.count >= 0)) {
                const int32 *BdInfo = Rec -> GetFailIndexes(pf.count);
                int32 CIndex = Rec -> GetIndexForCount(pf.count);
                if ((CIndex >= 0) && (BdInfo != NULL)) {
                    for (int iii = 0; iii < MAX_CPM_BOARDS; iii++) {
                        if (BdInfo[iii] >= 0) {
                            pf.bd_tch = iii * PINS_PER_CPM;
                            pf.bdinfo = BdInfo[iii];
                            switch (pf.exec_mode) {
#if ENABLE_HFM
                                case EVP_ExecuteDVM2:
                                case EVP_ExecuteDVM3:
                                case EVP_ExecuteDVM4: {
                                    pf.bdmaska = BdRec -> GetFails8Mask(iii, pf.bd_tch);
                                    pf.bdmaskb = BdRec -> GetFails8Mask(iii, pf.bd_tch + 8);
                                    ProcessFails_HFM(pf, Pids, Offs);
                                }
                                    break;
#endif
                                case EVP_ExecuteNormal:
                                case EVP_ExecuteDVM: {
                                    pf.bdmaska = BdRec -> GetFails16Mask(iii);
                                    if (pf.bdmaska != 0) {
                                        bool HDmode = ev_conf.FXSlot32ModeChanMap[iii & FX1_32PEC_MASK];
                                        if (HDmode)
                                            ProcessFails_MSD32(pf, Pids, Offs);
                                        else if (evIsFX2Chip(pf.bd_tch))
                                            ProcessFails_MSD16_FX2(pf, Pids, Offs);
                                        else
                                            ProcessFails_MSD16_FX1(pf, Pids, Offs);
                                    }
                                }
                                    break;
                                default:
                                    break;
                            }// end of switch
                        }
                    } // end of for
                }
            }
        } // end of for - pf.seg_n

        if (pf.num_chans > 0 &&  DoCache) { /* if everything was successful then
         our data will be in the attr array */
            for (int ii = 0; ii < NSegs; ii++) {
            if (patsetup_pinlist.GetNumPins() > 0) {		// can be UTL_VOID
                    for (utl_IPinMLIter it1 = iPinML.Begin((UTL::SITE) site); !it1.End(); ++it1) {
                        int t_pin = (*it1).GetInstance();
                    	if ((t_pin >= 0) && (t_pin < MAX_TESTER_PINS)) {
                            int enum_val = attr[t_pin];
                            if ((enum_val > FR_DONT_CARE) && (enum_val < EV_DIM(evFailChars))) {
                            	// cache to Unison datalog
                                dlogSiteCache->SetPinFail((*it1).GetPgid(), evFailChars[enum_val].Token);
                            	if (DoCache)
                                    cache[t_pin] = enum_val;
			    }
                        }
                    }
                }
            }
        }
    }
    return FALSE;
}

// *****************************************************************************

static void ev_ClearPtrArrays(VirtVPtrArray &ptr1, VirtVPtrArray &ptr2)
{
    int ii = 0;
    int num = ptr1.LargestDefined() + 1;
    for (ii = 1; ii < num; ii++) {
        VInt2dArray *arr = (VInt2dArray *) ptr1[ii].dref();
        if (arr != NULL) {
            delete arr;
            ptr1[ii] = NULL;
        }
    }
    num = ptr2.LargestDefined() + 1;
    for (ii = 1; ii < num; ii++) {
        VInt2dArray *arr = (VInt2dArray *) ptr2[ii].dref();
        if (arr != NULL) {
            delete arr;
            ptr2[ii] = NULL;
        }
    }
}

boolean XS_PatExecComm::evLogPosFailing(int NSegs, VIntArray &FailS)
{
    ev_SegDlogSetup *dlsetup = (ev_SegDlogSetup *) FailS.GetArray();
    for (int ii = 0; ii < NSegs; ii++)
        if (dlsetup[ii].Status == FALSE)
            return TRUE;
    return FALSE;
}

boolean XS_PatExecComm::DoDataLog(const ev_SiteMaskT &sitemask,
                                  const UTLDigitalSlice& digSlice,
                                  bool /* cont */, 
                                  int DLogCount, 
                                  const EVe_TestPatternsResult &res)
{
    UTLBurstExecSupport burst(g_BurstId);
    if (burst.GetActiveDatalogMode() == DIGITAL_COLLECT_SCAN)
        return TRUE;			// Scan datalog is handled at the end

    UTLDigitalDlogSliceCache* dlogSliceCache = UTLDigitalDlogCache::instance() -> GetDriverCache(XS::WFCompilerManager::instance() -> GetHardwareType(), digSlice);
    tr_assert(dlogSliceCache != NULL);

    TriggerFlags = 0;
    if (dlogSliceCache->GetCollectMode() == UTL::DIGITAL_COLLECT_PIN_FAILS) {
        TriggerFlags = ev_VX6_collect_fail |  ev_VX6_dlog_fail;
    }
    else if (dlogSliceCache->GetCollectMode() == UTL::DIGITAL_COLLECT_ALL_PINS) {
        TriggerFlags = ev_VX6_collect_all | ev_VX6_dlog_all;
    }

    boolean FailOnlyMode = (TriggerFlags & (ev_VX6_collect_data | ev_VX6_dlog_data)) ? FALSE : TRUE;

    ev_SiteIterator Iter(cxt->GetActiveSites());
    //boolean HasFailing[ev_MaxSite + 1];
    //boolean OneFails = FALSE;
    int site;
    int MaxSite = cxt->GetActiveSites().GetMaxSite();
    ((ev_SiteMaskT &) SiteMask) = sitemask;

    DatalogCount = DLogCount; // Assign to member variable - max number of data logs

    VirtVPtrArray FailInfo;
    FailInfo.PreSize(MaxSite);
    VirtVPtrArray FailCache;
    FailCache.PreSize(MaxSite);
    VIntArray DDlogs;
    DDlogs.PreSize(MaxSite);
    VIntArray NSegs;
    NSegs.PreSize(MaxSite);
    VInt2dArray SegList(BASE_SHMINFO, -1);
    (void) SegList[MaxSite];
    VInt2dArray Addrs(BASE_SHMINFO, 0); // contains the CPM and DPM address per fail.

    int seg_n = digSlice.GetSliceIndex();
    int seg_id = (int)digSlice;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site = *siteItr;
        if (((ev_SiteMaskT &) SiteMask).IsBitSet(site - 1) == false) /* This site isn't being processed right now */
            continue;

        XS::SliceSegContext segcxt(digSlice, (UTL::SITE)site);
        // Get number of segments
        int NSlices = burst.GetNumDigitalSlices();
        NSegs[site] = NSlices;
        if (NSegs[site] < 1)
            return TRUE; // failed

        /* Collect all the fail info */
        SegList[site].PreSize(NSegs[site] - 1);
        VIntArray NumFails(BASE_SHMINFO, 0);
        NumFails.PreSize(NSegs[site] - 1);
        VInt2dArray FailCounts(BASE_SHMINFO, -1);
        (void) FailCounts[NSegs[site] - 1];

        bool ProcessClear = false;
//---------------------        
        SegList[site][seg_n] = seg_id;
        FailInfoSiteRecord *FailRecord = cxt -> GetFailInfoSiteRecord(site, seg_id);
        int NFails = (FailRecord != NULL) ? FailRecord -> NumFailCounts() : 0;
        if (NFails > EV_MAX_LOG_SIZE_VALID) {
            NFails = EV_MAX_LOG_SIZE_VALID;
            dlogSliceCache -> SetFailOverflow(site);
        }
        if (NFails > DLogCount)
            NFails = DLogCount;
            NumFails[seg_n] = NFails;
            if (NFails > 0) {
                FailCounts[seg_n].PreSize(NFails - 1);
                ProcessClear = true;
                memcpy(FailCounts[seg_n].GetArray(), FailRecord->GetFailCountsArray(), NFails * sizeof(int32));
            }

        if (ProcessClear)
            memset(attr, FR_DONT_CARE, sizeof(attr));

        /* Compute the datalog usage */
        VInt2dArray *FailS = new VInt2dArray(BASE_SHMINFO, 0);
        FailInfo[site] = FailS;

        // Calculate number datalog entries to collect
        DDlogs[site] = NumFails[0]; //0 - single slice. Should support multi-slice 
        Addrs.PreSize(DDlogs[site], NSegs[site] * 2);
        FailS->PreSize(DDlogs[site], NSegs[site] * EV_SEGDLOG_SIZE);

        
        VInt2dArray *FailC = new VInt2dArray(BASE_SHMINFO, 0);
        FailCache[site] = FailC;
        /* Now process the datalogs */
        //HasFailing[site] = FALSE;

        if(DDlogs[site] == 0) //no error
        {
            UTLDigitalDlogSiteCache* dlogSiteCache = dlogSliceCache->GetSiteRecord((UTL::SITE) site, 0);
            if(dlogSiteCache == NULL)
                ev_ClearPtrArrays(FailInfo, FailCache); // Free memory
            tr_assert(dlogSiteCache != NULL);
            
            ev_SegDlogSetup *dlsetup = (ev_SegDlogSetup *) (*FailS)[0].GetArray();
            int fc = FailCounts[seg_n][0];
            dlsetup[0].Count = fc;
            if (GenHeader(g_BurstId, 
                          site, 
                          dlogSiteCache, 
                          SegList[site], 
                          (*FailS)[0], 
                          Addrs[0], 
                          NSegs[site]) == false) {
                ev_ClearPtrArrays(FailInfo, FailCache); // Free memory
                return TRUE;
            }
        }
        else
        {
            for (int ii = 0; ii < DDlogs[site]; ii++) {
                UTLDigitalDlogSiteCache* dlogSiteCache = dlogSliceCache->GetSiteRecord((UTL::SITE) site, ii);
                if(dlogSiteCache == NULL)
                    ev_ClearPtrArrays(FailInfo, FailCache); // Free memory
                tr_assert(dlogSiteCache != NULL);
                
            // if we are collecting log data, then always collect pattern info
                ev_SegDlogSetup *dlsetup = (ev_SegDlogSetup *) (*FailS)[ii].GetArray();
                int fc = FailCounts[seg_n][ii];
                dlsetup[0].Count = fc;
                if (GenHeader(g_BurstId, 
                              site, 
                              dlogSiteCache, 
                              SegList[site], 
                              (*FailS)[ii], 
                              Addrs[ii], 
                              NSegs[site]) == false) {
                    ev_ClearPtrArrays(FailInfo, FailCache); // Free memory
                    return TRUE;
                }

                if (dlogSliceCache->GetCollectMode() == UTL::DIGITAL_COLLECT_PIN_FAILS || dlogSliceCache->GetCollectMode() == UTL::DIGITAL_COLLECT_ALL_PINS) {
                if (evLogPosFailing(NSegs[site], (*FailS)[ii])) {
                    //HasFailing[site] = TRUE;
                    //OneFails = TRUE;
                        if (AddFails(site, 
                                     digSlice,
                                     dlogSiteCache, 
                                     SegList[site], 
                                     (*FailS)[ii], 
                                     NSegs[site], 
                                     &res, 
                                     (*FailC)[ii], 
                                     Addrs[ii])) {
                            ev_ClearPtrArrays(FailInfo, FailCache);
                            return TRUE; // failed
                        }
                    }
                }
            }
        }
    } // for

    if (dlogSliceCache->GetCollectMode() == UTL::DIGITAL_COLLECT_ALL_PINS) { /* Full datalog */
        for (site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            XS::SliceSegContext segcxt(digSlice, (UTL::SITE)site);
            
            if (((ev_SiteMaskT &) SiteMask).IsBitSet(site - 1) == false) /* This site isn't being processed right now */
                continue;
        } // for
    }

    ev_ClearPtrArrays(FailInfo, FailCache);

    return FALSE;
}

static const int TSFS_STOP_IDLE_BIT =   0x80000;
static const int TSFS_STOP_FAIL_BIT =   EVP_FS_INST_FAIL;

static bool xs_CheckForStop(int seg, int tc, int &cpm_pid, int &cpm_offs)
{
    XS_FX_PatternExec *pat_exec = XS_PatternExecMgr::Instance() -> GetActivePatternExec();
    bool stopFound = false;
    if ((pat_exec != NULL) && (pat_exec -> GetExecPolicy(seg) != XS_EXEC_AS_BURST)) {
        int tsfs_val = evReg.Read(TSFS, tc);
        int tssmode_val = evReg.Read(TSSMODE, tc);
            			// calculate stop type from TSFS (STOP and IFAIL) and TSSMODE (KAP).
        XSStopType stop_type = (tsfs_val & TSFS_STOP_IDLE_BIT) ? XS_STOP_IDLE_TYPE : (tsfs_val & TSFS_STOP_FAIL_BIT) ? XS_STOP_FAIL_TYPE : XS_STOP_KA_TYPE;
        if (stop_type < XS_STOP_NONE) {
            int offs = pat_exec -> GetStopLocation(seg, stop_type);
            int s_pid = pat_exec -> GetStopPid(seg, stop_type);
            if ((offs >= 0) && (s_pid > 0)) {
                cpm_offs = offs;
                cpm_pid = s_pid;
                stopFound = true;
            }
            else if (pat_exec -> IsStopKAUsed()) {
                int offs = pat_exec -> GetStopLocation(seg, XS_STOP_KA_TYPE);
                int s_pid = pat_exec -> GetStopPid(seg, XS_STOP_KA_TYPE);
                if ((offs >= 0) && (s_pid > 0)) {
                    cpm_offs = offs;
                    cpm_pid = s_pid;
                    stopFound = true;
                }
            }
        }
    }
    return stopFound;
}

 boolean XS_PatExecComm::ProcessHeader(ev_DpmCpmInfo &dcInfo, int site, int seg, int count, int32 cpm_log, int32 dpm_addr, int& dataRatio)
{
    ev_VSegmentInfo_struct *seg_cxt = cxt -> GetSegmentContext();
    EVP_ExecutionMode VSegExecMode = cxt -> GetVSegmentExecMode(seg);
    dataRatio = 1;
    if (xs_InDVMMode(VSegExecMode))
        dataRatio = VSegExecMode;
    FailInfoSiteRecord *Rec = cxt -> GetFailInfoSiteRecord(site, seg);
    if (Rec != NULL) {
        if (count >= 0) { /* Failing */
 	    dcInfo.generic = false;
            const int32 *BdInfo = Rec -> GetFailIndexes(count);
            int32 CIndex = Rec -> GetIndexForCount(count);
            if ((CIndex >= 0) && (BdInfo != NULL)) {
                int bd = 0, loc = 0;
                for (int ii = 0; ii < MAX_CPM_BOARDS; ii++) {
                    if (BdInfo[ii] >= 0) {
                        bd = ii;
                        loc = BdInfo[ii];
                        break;
                    }
                }
                int tc = bd * PINS_PER_CPM;
                int32 fail_stat = evReg.Read(TSFS, tc);
                int32 cpm_pid = 0, cpm_offs = 0;
                if (VSegExecMode != EVP_ExecuteDVM4 && VSegExecMode != EVP_ExecuteDVM2) {
                    evReg.Write(LGPTR, 0, loc);
                    cpm_log = evReg.Read(CPMALD, tc);
                }

                if (xs_InDVMMode(VSegExecMode)) {
                    cpm_log *= 2; /* CPM address is half of what it really is */
                    cpm_log += ev_GetDVMAddrOffsetFromCount(VSegExecMode, count);
                }

                if (!ev_pt_reverse_lookup(EVr_CPM, cpm_log & 0xFFF, &cpm_pid, &cpm_offs, seg)) {
                    cpm_pid = -1;
                    cpm_offs = 0;
                }
                bool stopFound = xs_CheckForStop(seg, tc, cpm_pid, cpm_offs);
                if (stopFound && xs_InDVMMode(VSegExecMode))
                    cpm_offs *=2;
                dcInfo.cpmPid = cpm_pid;
                dcInfo.cpmOffs = cpm_offs;
                int32 dpm_pid = 0, dpm_offs = 0;
                if (VSegExecMode != EVP_ExecuteDVM4 && VSegExecMode != EVP_ExecuteDVM2) {
                    dpm_addr = evReg.Read(DPMALD, tc) & 0xFFFFFFF;
                    if (xs_InDVMMode(VSegExecMode)) {
                        dpm_addr += ev_GetDVMAddrOffsetFromCount(VSegExecMode, count);
                    }
                }

                if (!ev_pt_reverse_lookup(EVr_DPM, dpm_addr, &dpm_pid, &dpm_offs, seg)) {
                    dpm_pid = -1;
                    dpm_offs = 0;
                }

                if ((cpm_pid > 0) && (dpm_pid > 0)) {
                    evReg.Write(CPMPTR, 0, cpm_log & 0xFFF);
                    if (evReg.Read(DPACM, 0) & 0x40000000) {		// if SDP is on the CPM vector then we are sourcing from DPM
                        cpm_pid = -1;
                        cpm_offs = 0;
                    }
                    else {
                        dpm_pid = -1;
                        dpm_offs = 0;
                    }
                }
                dcInfo.dpmPid = dpm_pid;
                dcInfo.dpmOffs = dpm_offs;
                dcInfo.count = count;
                dcInfo.inhibitCount = 0;
                /* 7 - Fail Type */
                int32 igtsmd = evReg.Read(_IGTSMD16, tc);
                int32 fail_type = XS_PATTERN_EXECUTION_FAIL;
                if (igtsmd & 0x100)
                    fail_type = XS_CONTINUOUS_MODE_FAIL;
                else if (fail_stat & TSFS_STOP_FAIL_BIT)
                    fail_type = XS_STOP_MICRO_INST_FAIL;
                dcInfo.failType = fail_type;
                // FX1 patgen has a bug that prevents it from logging the scan bit correctly in the first
                // scan vector, so we aren't going to use it. 
                // Reference SPR100471: PATGEN: Scan Bit does not log correctly in the first scan vector.
                // int32 scan_bit = (cpm_log >> 12) & 0x3F; // scan bit may be incorrect due to hardware error
                return FALSE;
            }
        }
    }
    /* Passing */
    int32 cpm_pid = -2, cpm_offs = 0;
    int32 dpm_pid = -2, dpm_offs = 0;
    int32 tstca = -2, tstcb = -2, scan_bit = -1;
    int32 fail_type = XS_PATTERN_EXECUTION_PASS;

    // for the passing pattern we will first attempt to get the Last vector information 
    // from the segment lookup. This will handle the stop micro instruction properly. 
    // If the segment lookup fails (pattern has cpu loop, infinite loop, match loop)
    // we will get the end info from the sequence table data (this will be wrong but
    // it will be close.

    bool generic_data_valid = false;
    int source_line = 0;
    unsigned32 end_count = 0;
    unsigned32 inhibited_count = 0;
    int offset = 0;
    int patid = -1;
    //    generic_data_valid = UTLDmsdBurstSupport::GetLastVectorInfo(end_count, inhibited_count, patid, offset, source_line);
    if (generic_data_valid) {
        cpm_pid = patid;
	cpm_offs = offset;
	tstca  = end_count;
	tstcb  = end_count - inhibited_count;
    }


    if (((UTL_DRIVER_MANAGER::isSimulator() == false) || xs_ExecuteInSim) && (generic_data_valid == false)) { 
        /* On PATIQT the fail only mode does not show us the
         CPM, DPM, scan, and counts on a passing pattern. So
         until the fix comes in on the PATIQT2, we'll go infer
         this from the sequence table and the setup of the
         tester.  */
        /* Figure out first board of the segment */
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(UTLTestProgSupport::GetActiveDigitalID(), site, seg);
        if (BdRec != NULL) {
            int bd = BdRec -> NextUsedNonDproBd(-1); // just to tidy up if no DPRO in use
            if (bd >= 0) {
                int tc = bd * PINS_PER_CPM;
                int32 igtsmd = evReg.Read(_IGTSMD16, tc);
                if (igtsmd & 0x100) {
                    fail_type = XS_PATTERN_IN_CONTINUOUS_MODE;
                    cpm_pid = 0;
                    dpm_pid = 0;
                    tstca = 0;
                }
                else {
                    int32 fail_stat = evReg.Read(TSFS, tc);
                    if (fail_stat & EVP_FS_INST_FAIL)
                        fail_type = XS_STOP_MICRO_INST_FAIL;

                    ev_ExecInfoData Info;
                    Info.Bd = bd;
                    Info.ExecMode = VSegExecMode;
                    Info.CpmAddr = Info.DpmAddr = -1;
                    if (ev_GetStopFromSeqTable(Info)) {
                        if (Info.CpmAddr >= 0) {
                            if (!ev_pt_reverse_lookup(EVr_CPM, Info.CpmAddr, &cpm_pid, &cpm_offs, seg)) {
                                cpm_pid = -1;
                                cpm_offs = 0;
                            }
                            bool stopFound = xs_CheckForStop(seg, tc, cpm_pid, cpm_offs);
                            if (stopFound && xs_InDVMMode(VSegExecMode))
                                cpm_offs *=2;
                            
                        }
                        else
                            cpm_pid = -1;
                        if (Info.DpmAddr >= 0) {
                            if (!ev_pt_reverse_lookup(EVr_DPM, Info.DpmAddr, &dpm_pid, &dpm_offs, seg)) {
                                dpm_pid = -1;
                                dpm_offs = 0;
                            }
                        }
                        else
                            dpm_pid = -1;
                    }
                    tstca = evReg.Read(_TSTCA16, tc);
                    tstcb = evReg.Read(_TSTCB16, tc);
                    if (tstcb < 0)
                        tstcb = 0;
                    if (xs_InDVMMode(VSegExecMode)) {
                        tstca *= ev_GetNumDVMCycleStates(VSegExecMode);
                        tstcb *= ev_GetNumDVMCycleStates(VSegExecMode);
                    }
                }
            }
        }
    }

    dcInfo.cpmPid = cpm_pid;
    dcInfo.cpmOffs = cpm_offs;
    dcInfo.dpmPid = dpm_pid;
    dcInfo.dpmOffs = dpm_offs;
    dcInfo.count =  tstcb;     // count not including the ihibited counts
    dcInfo.inhibitCount = tstca - tstcb; // number of counts inhibited.
    dcInfo.failType = fail_type;
    dcInfo.scanBit = scan_bit;
    dcInfo.generic = generic_data_valid;
    dcInfo.source_line = source_line;

    return FALSE;
}

// ----------------------------------------------------------------------------------------------
// Start of Mode1 (M1) code
// ----------------------------------------------------------------------------------------------

struct ev_FailCounterStruct {
    bool Enabled;
    unsigned32 ValidFailCounts[PINS_PER_TPA / 32];
    unsigned32 CachedFailCounts[PINS_PER_TPA];

    ev_FailCounterStruct();
    void Reset();
    void SetupFailCache();
};

ev_FailCounterStruct::ev_FailCounterStruct() : Enabled(false)
{
}

void ev_FailCounterStruct::Reset()
{
    Enabled = false;
}

void ev_FailCounterStruct::SetupFailCache()
{
    memset(&ValidFailCounts, char(0), sizeof(ValidFailCounts));
    ev_SiteIterator Iter(cxt -> ActiveSites);
    for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
        for (int bd = 0; bd < (PINS_PER_TPA / PINS_PER_CPM); bd++) {
            unsigned32 site_mask = cxt -> GetSiteManager().GetChannelMask(site, bd);
            if (site_mask != 0) {
                int tc = bd * PINS_PER_PE;
                Enabled = true;
                for (int ii = 0; ii < PINS_PER_PE; ii++) {
                    if (site_mask & (1 << ii)) {
                        CachedFailCounts[tc + ii] = evReg.Read(PFCNT, tc + ii);
                        ValidFailCounts[(tc + ii) >> 5] |= (1 << ((tc + ii) & 0x1F));
                    }
                }
            }
        }
    }
}

static ev_FailCounterStruct ev_FailCounterCache;

void xs_ReadFailCounters(const utl_IPinML &pins, UnsignedM1D &value)
{
    if (ev_FailCounterCache.Enabled == false)
        evRead(PFCNT, pins, value);
    else {
        int npins = pins.GetNumPins();
        if (value.GetSize() != npins)
            value.Resize(npins, 0, SV_CONTENT_LOSE);
        utl_IPinMLIter piter;
        utl_IRWUnsignedM1DIter diter(value, piter);
        for (piter = pins.Begin(); !piter.End(); ++piter) {
            int t_pin = (*piter).GetInstance();
            if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
                if (ev_FailCounterCache.ValidFailCounts[t_pin >> 5] & (1 << (t_pin & 0x1F)))
                    *diter = ev_FailCounterCache.CachedFailCounts[t_pin];
                else
                    *diter = evReg.Read(PFCNT, t_pin);
            }
        }
    }
}

static unsigned32 evSiteMask2FAILS8[] = {
    0x0000,
    0x000F,
    0x00F0,
    0x00FF,
    0x0F00,
    0x0F0F,
    0x0FF0,
    0x0FFF,
    0xF000,
    0xF00F,
    0xF0F0,
    0xF0FF,
    0xFF00,
    0xFF0F,
    0xFFF0,
    0xFFFF
};

static unsigned32 ev_ConvertSiteMask_to_FAILS8(unsigned32 site_mask)
{
    unsigned32 ret = evSiteMask2FAILS8[site_mask & 0xF];
    ret |= (evSiteMask2FAILS8[(site_mask >> 4) & 0xF] << 16);
    return ret;
}

// When multiple sites are failing on the same board, determine if the specified
// site has enough fail information to properly render datalog. This is called only
// when there are fails from multiple sites on this board. We return true if the Datalog
// can be satisfied with what is in the log, false if not (which then will cause a
// a re-execution on the specified site)..
static boolean XS_AreFailsCompleteSVM_M1(ev_ExecInfoData &Info, int Bd, int DLogCount)
{
    if ((DLogCount > 0) && (Info.EStatus == FALSE)) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        unsigned32 site_mask = cxt -> GetSiteManager().GetChannelMask(Info.Site, Bd);
        if ((BdRec != NULL) && (site_mask != 0)) {
            int32 tc = Bd * PINS_PER_PE, ii = 0;
            // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
            unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
            unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
            unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
            unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc) & pin_mask_00_07 & ev_ConvertSiteMask_to_FAILS8(site_mask & 0xFF);
            unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc + 8) & pin_mask_08_15 & ev_ConvertSiteMask_to_FAILS8((site_mask >> 8) & 0xFF);

            if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {
                // If we find the DLogCount worth of fails or if we exhaust all the fails on the care pins then
                // we have sufficient information to satisfy the datalog. This can still trigger a false need for
                // re-execution because the Datalog count represents this for all boards and this algorithm works
                // for this single board of fails because another board could have captured enough earlier fails to
                // satisfy the Datalog meaning the need for Datalog was not needed on this board.

                int32 chans[PINS_PER_PE];
                int32 pfails[PINS_PER_PE];
                int32 nchans = 0;
                for (ii = 0; ii < 8; ii++) {
                    if (BdMask_00_07 & (0xF << (ii * 4))) {
                        chans[nchans] = ii;
                        pfails[nchans] = evReg.Read(PFCNT, tc + ii);
                        if (pfails[nchans] > 0)
                            nchans++;
                    }
                    if (BdMask_08_15 & (0xF << (ii * 4))) {
                        chans[nchans] = ii + 8;
                        pfails[nchans] = evReg.Read(PFCNT, tc + ii + 8);
                        if (pfails[nchans] > 0)
                            nchans++;
                    }
                }
                if (nchans > 0) {
                    int32 NFails = evReg.Read(BFCNT, tc);
                    if (NFails > EV_MAX_LOG_SIZE_VALID)
                        NFails = EV_MAX_LOG_SIZE_VALID;
                    int NRecFails = 0;
                    int chans_done = 0;

                    for (int fi = 0; fi < NFails; fi++) {
                        bool is_fail = false;
                        evReg.Write(LGPTR, 0, fi);
                        unsigned32 FBits_00_07 = BdMask_00_07 != 0 ? evReg.Read(FAILSD8, tc) & BdMask_00_07 : 0;
                        unsigned32 FBits_08_15 = BdMask_08_15 != 0 ? evReg.Read(FAILSD8, tc + 8) & BdMask_08_15 : 0;
                        if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                            for (ii = 0; ii < nchans; ii++) {
                                if (pfails[ii] > 0) {
                                    unsigned32 mask = 0xF << ((chans[ii] & 0x7) * 4);
                                    unsigned32 fail = (chans[ii] > 7) ? FBits_08_15 & mask : FBits_00_07 & mask;
                                    if (fail != 0) {
                                        pfails[ii]--;
                                        if (pfails[ii] == 0) {
                                            chans_done++;
                                            if (chans_done >= nchans)
                                                return TRUE;		// We have processed all fails for this site on this board
                                        }
                                        is_fail = true;
                                    }
                                }
                            }
                            if (is_fail) {
                                NRecFails++;
                                if (NRecFails >= DLogCount)
                                    return TRUE;                            // We have processed enough fails for the Datalog
                            }
                        }
                    }
                    return FALSE;					// We have exhausted all fails and have not completed this site
                }
            }
            return TRUE;
        }
        
    }
    return TRUE;
}

static boolean XS_AreFailsCompleteDVM_M1(ev_ExecInfoData &Info, int Bd, int DLogCount)
{
    if ((DLogCount > 0) && (Info.EStatus == FALSE)) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        unsigned32 site_mask = cxt -> GetSiteManager().GetChannelMask(Info.Site, Bd);
        if ((BdRec != NULL) && (site_mask != 0)) {
            int32 tc = Bd * PINS_PER_PE, ii = 0;
            // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
            unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
            unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
            unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
            unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc) & pin_mask_00_07 & ev_ConvertSiteMask_to_FAILS8(site_mask & 0xFF);
            unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc + 8) & pin_mask_08_15 & ev_ConvertSiteMask_to_FAILS8((site_mask >> 8) & 0xFF);

            if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {
                // If we find the DLogCount worth of fails or if we exhaust all the fails on the care pins then
                // we have sufficient information to satisfy the datalog. This can still trigger a false need for
                // re-execution because the Datalog count represents this for all boards and this algorithm works
                // for this single board of fails because another board could have captured enough earlier fails to
                // satisfy the Datalog meaning the need for Datalog was not needed on this board.

                int32 chans[PINS_PER_PE];
                int32 pfails[PINS_PER_PE];
                int32 nchans = 0;
                for (ii = 0; ii < 8; ii++) {
                    if (BdMask_00_07 & (0xF << (ii * 4))) {
                        chans[nchans] = ii;
                        pfails[nchans] = evReg.Read(PFCNT, tc + ii);
                        if (pfails[nchans] > 0)
                            nchans++;
                    }
                    if (BdMask_08_15 & (0xF << (ii * 4))) {
                        chans[nchans] = ii + 8;
                        pfails[nchans] = evReg.Read(PFCNT, tc + ii + 8);
                        if (pfails[nchans] > 0)
                            nchans++;
                    }
                }
                if (nchans > 0) {
                    int32 NFails = evReg.Read(BFCNT, tc);
                    if (NFails > EV_MAX_LOG_SIZE_VALID)
                        NFails = EV_MAX_LOG_SIZE_VALID;
                    int NRecFails = 0;
                    int chans_done = 0;

                    for (int fi = 0; fi < NFails; fi++) {
                        for (int ab = 0; ab < 2; ab++) {
                            bool is_fail = false;
                            evReg.Write(LGPTR, 0, (fi * 2) + ab);
                            unsigned32 FBits_00_07 = BdMask_00_07 != 0 ? evReg.Read(FAILSD8, tc) & BdMask_00_07 : 0;
                            unsigned32 FBits_08_15 = BdMask_08_15 != 0 ? evReg.Read(FAILSD8, tc + 8) & BdMask_08_15 : 0;
                            if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                                for (ii = 0; ii < nchans; ii++) {
                                    if (pfails[ii] > 0) {
                                        unsigned32 mask = 0xF << ((chans[ii] & 0x7) * 4);
                                        unsigned32 fail = (chans[ii] > 7) ? FBits_08_15 & mask : FBits_00_07 & mask;
                                        if (fail != 0) {
                                            pfails[ii]--;
                                            if (pfails[ii] == 0) {
                                                chans_done++;
                                                if (chans_done >= nchans)
                                                    return TRUE;		// We have processed all fails for this site on this board
                                            }
                                            is_fail = true;
                                        }
                                    }
                                }
                                if (is_fail) {
                                    NRecFails++;
                                    if (NRecFails >= DLogCount)
                                        return TRUE;                            // We have processed enough fails for the Datalog
                                }
                            }
                        }
                    }
                    return FALSE;					// We have exhausted all fails and have not completed this site
                }
            }
            return TRUE;
        }
        
    }
    return TRUE;
}

static boolean XS_CollectFailsSVM_M1(ev_ExecInfoData &Info, int DLogCount)
{
    if (Info.EStatus == FALSE) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
        if ((BdRec != NULL) && (FRec != NULL)) {

            FRec -> Clear();
 
            int32 Bd = -1;
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc) & pin_mask_00_07;
                unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc + 8) & pin_mask_08_15;

                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {

                    int32 NFails = evReg.Read(BFCNT, tc);
                    if (NFails > EV_MAX_LOG_SIZE_VALID)
                        NFails = EV_MAX_LOG_SIZE_VALID;
                    int NRecFails = 0;

                    for (int ii = 0; ii < NFails; ii++) {
                        evReg.Write(LGPTR, 0, ii);
                        unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                        if (BdMask_00_07 != 0) {
                            FBits_00_07 = evReg.Read(FAILSD8, tc) & BdMask_00_07;
                        }
                        if (BdMask_08_15 != 0) {
                            FBits_08_15 = evReg.Read(FAILSD8, tc + 8) & BdMask_08_15;
                        }
                        if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                            int32 Count = xs_ExecuteInSim ? ii + 1 : evReg.Read(FCNTLD, tc);
                            FRec -> AddFail(Count, Bd, ii);
                            NRecFails++;
                            // If are done having needed fails for current board, break out
                            if (NRecFails >= DLogCount)
                                break;
                        }
                    }
                }
            }
            return TRUE;
        }
    }
    FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
    if (FRec != NULL)
        FRec -> Clear();
    return FALSE;
}

static boolean XS_CollectFailsDVM_M1(ev_ExecInfoData &Info, int DLogCount)
{
    if (Info.EStatus == FALSE) {
        PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
        FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
        if ((BdRec != NULL) && (FRec != NULL)) {
            FRec -> Clear();

            int32 Bd = -1;
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                // Get the pin fail mask for upper and lower 8 pins (based on FAPFM setting)
                unsigned32 pin_mask_tch_00_15 = ~(evReg.Read(FAPFM, tc) & 0x55555555);
                unsigned32 pin_mask_00_07 = ConvertFAPFM_to_FAILS8(pin_mask_tch_00_15 & 0xFFFF);
                unsigned32 pin_mask_08_15 = ConvertFAPFM_to_FAILS8((pin_mask_tch_00_15 >> 16) & 0xFFFF);
                unsigned32 BdMask_00_07 = BdRec -> GetFails8Mask(Bd, tc) & pin_mask_00_07;
                unsigned32 BdMask_08_15 = BdRec -> GetFails8Mask(Bd, tc + 8) & pin_mask_08_15;

                if (cxt -> GetSiteManager().IsSiteFailing(Bd, Info.Site - 1) && ((BdMask_00_07 != 0) || (BdMask_08_15 != 0))) {
                    int32 NFails = evReg.Read(BFCNT, tc);
                    if (NFails > (EV_MAX_LOG_SIZE_VALID / 2))
                        NFails = (EV_MAX_LOG_SIZE_VALID / 2);
                    int NRecFails = 0;
                    int lgptr = 0;
                    for (int ii = 0; ii < NFails; ii++) {
                        for (int ab = 1; ab >= 0; ab--) {
                            evReg.Write(LGPTR, 0, lgptr);
                            unsigned32 FBits_00_07 = 0, FBits_08_15 = 0;
                            if (BdMask_00_07 != 0) {
                                FBits_00_07 = evReg.Read(FAILSD8, tc) & BdMask_00_07;
                            }
                            if (BdMask_08_15 != 0) {
                                FBits_08_15 = evReg.Read(FAILSD8, tc + 8) & BdMask_08_15;
                            }
                            if ((FBits_00_07 != 0) || (FBits_08_15 != 0)) {
                                int32 Count = xs_ExecuteInSim ? ii + 1 : (evReg.Read(FCNTLD, tc) * 2) - ab;
                                FRec -> AddFail(Count, Bd, lgptr);
                                NRecFails++;
                                // If are done having needed fails for current board, break out
                                if (NRecFails >= DLogCount)
                                    break;
                            }
                            lgptr++;
                        }
                        // If are done having needed fails for current board, break out
                        if (NRecFails >= DLogCount)
                            break;
                    }
                }
            }
            return TRUE;
        }
    }
    FailInfoSiteRecord *FRec = cxt -> GetFailInfoSiteRecord(Info.Site, Info.VSeg, TRUE);
    if (FRec != NULL)
        FRec -> Clear();
    return FALSE;
}

static boolean XS_CollectFails_M1(ev_ExecInfoData &Info, int32 DLogCount)
{
    switch (Info.ExecMode) {
        case EVP_ExecuteDVM:
            return XS_CollectFailsDVM_M1(Info, DLogCount);
        case EVP_ExecuteNormal:
            return XS_CollectFailsSVM_M1(Info, DLogCount);
        default:
            break;
    }
    return (FALSE);
}

static ev_ExecStatusPolicy ev_GetExecInfoSS_SVM_M1(ev_ExecInfoData &Info)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        Info.Bd = BdRec -> NextUsedNonDproBd(-1);
        if (Info.Bd >= 0) {
            Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE);
            if (ev_GetStopFromSeqTable(Info))
                return ev_SingleSiteUsage;
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0);
    return ev_ErrorCondition;
}

static ev_ExecStatusPolicy ev_GetExecInfoSS_DVM_M1(ev_ExecInfoData &Info)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        Info.Bd = BdRec -> NextUsedNonDproBd(-1);
        if (Info.Bd >= 0) {
            Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * 2;
            if (ev_GetStopFromSeqTable(Info)) {
                return ev_SingleSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * 2;
    return ev_ErrorCondition;
}

static void ev_TransferEndInfo(ev_ExecInfoData &Info, ev_ExecInfoData &PassCache, int Bd, int Multi = 1)
{
    if (PassCache.Site == 0) {  
        Info.Bd = Bd;
        Info.Count = PassCache.Count;
        Info.CpmAddr = PassCache.CpmAddr;
        Info.DpmAddr = PassCache.DpmAddr;
    }
    else {
        Info.Bd = Bd;
        if (Info.Bd >= 0) {
            Info.Count = evReg.Read(_TSTCA16, Info.Bd * PINS_PER_PE) * Multi;
            bool stat = ev_GetStopFromSeqTable(Info);
            if (stat) {
                PassCache.CpmAddr = Info.CpmAddr;
                PassCache.DpmAddr = Info.DpmAddr;
            }
            else {
                PassCache.CpmAddr = -1;
                PassCache.DpmAddr = -1;
            }
            PassCache.Bd = Info.Bd;
            PassCache.Count = Info.Count;
            PassCache.Site = 0;
        }
    }
}

static ev_ExecStatusPolicy ev_GetExecInfoMS_SVM_M1(ev_ExecInfoData &Info, ev_ExecInfoData &PassCache, int DLogCount)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if ((Info.EStatus) || (DLogCount == 0)) { 	/* Get stop conditions from SequenceTable */
            int Bd = BdRec -> NextUsedNonDproBd(-1);
            ev_TransferEndInfo(Info, PassCache, Bd);
            return ev_MultiSiteUsage;
        }
        else {
            // Failing condition with Datalog. Need to figure out if enough information is available in this
            // site to stuff the required datalog count and if not, return a status to re-execute the pattern.
            std::vector<int32> IncBds;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;

                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > EV_MAX_LOG_SIZE_VALID) && (DLogCount > 0) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board and datalog is enabled */
                        IncBds.push_back(Bd);
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount < RefCount) {
                        RefCount = BdCount;
                        Info.Bd = Bd;
                    }
                }
            }
            if (Info.Bd >= 0) {
                if (IncBds.empty()) 
                    return ev_MultiSiteUsage;
                // If we get here, we need to see if there are enough fails for this site to satisfy datalog
                for (int bii = 0; bii < IncBds.size(); bii++)
                    if (XS_AreFailsCompleteSVM_M1(Info, IncBds[bii], DLogCount) == FALSE)
                        return ev_SerializeSites;
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0);
    return ev_ErrorCondition;
}

static ev_ExecStatusPolicy ev_GetExecInfoMS_DVM_M1(ev_ExecInfoData &Info, ev_ExecInfoData &PassCache, int DLogCount)
{
    Info.EStatus = (Info.SiteFails.IsBitSet(Info.Site - 1)) ? FALSE : TRUE;
    if (Info.TSFSReg & EVP_FS_INST_FAIL)
        Info.FailWord = XS_STOP_MICRO_INST_FAIL;
    else if (Info.EStatus)
        Info.FailWord = XS_PATTERN_EXECUTION_PASS;
    else
        Info.FailWord = XS_PATTERN_EXECUTION_FAIL;

    PSeqBoardsPerSiteSegment *BdRec = cxt -> GetPSeqBoards(Info.SeqId, Info.Site, Info.VSeg);
    if (BdRec != NULL) {
        if ((Info.EStatus) || (DLogCount == 0)) { 	/* Get stop conditions from SequenceTable */
            int Bd = BdRec -> NextUsedNonDproBd(-1);
            ev_TransferEndInfo(Info, PassCache, Bd, 2);
            return ev_MultiSiteUsage;
        }
        else {
            // Failing condition with Datalog. Need to figure out if enough information is available in this
            // site to stuff the required datalog count and if not, return a status to re-execute the pattern.
            std::vector<int32> IncBds;
            unsigned32 RefCount = 0x7FFFFFFF;
            Info.Bd = -1;
            int32 Bd = -1;
            evReg.Write(LGPTR, 0, 0);
            while ((Bd = BdRec -> NextUsedNonDproBd(Bd)) != -1) {
                int32 tc = Bd * PINS_PER_PE;
                unsigned64 SiteFlag = 1 << (Info.Site - 1);
                ev_SiteMaskT site_fails;

                int32 nfails = evReg.Read(BFCNT, tc);
                if (nfails > 0) {
                    int Num_fail_site = cxt -> GetSiteManager().GetSiteFails(Bd, site_fails);
                    if (((Num_fail_site > 1) || (site_fails.GetLongWord() & ~SiteFlag)) && (nfails > (EV_MAX_LOG_SIZE_VALID / 2)) && (DLogCount > 0) && (EVt_DPR_NAME->ExecComm.RunningContinousPattern == FALSE)) /* multiple sites fail on this board and datalog is enabled */
                        IncBds.push_back(Bd);
                    unsigned32 BdCount = evReg.Read(FCNTLD, tc);
                    if (BdCount < RefCount) {
                        RefCount = BdCount;
                        Info.Bd = Bd;
                    }
                }
            }
            if (Info.Bd >= 0) {
                if (IncBds.empty()) 
                    return ev_MultiSiteUsage;
                // If we get here, we need to see if there are enough fails for this site to satisfy datalog
                for (int bii = 0; bii < IncBds.size(); bii++)
                    if (XS_AreFailsCompleteDVM_M1(Info, IncBds[bii], DLogCount) == FALSE)
                        return ev_SerializeSites;
                return ev_MultiSiteUsage;
            }
        }
    }

    Info.CpmAddr = -1; /* error condition */
    Info.DpmAddr = -1;
    Info.Count = evReg.Read(TSTCA, 0) * 2;
    return ev_ErrorCondition;
}

ev_ExecStatusPolicy XS_GetExecInfo_M1(ev_ExecInfoData &Info, int32 &Igtsmd, int32 &Tssmode, ev_ExecInfoData &PassCache, int DLogCount)
{
    Info.CpmAddr = Info.DpmAddr = -1;
    Info.Count = 0;
    Info.Bd = -1;
    if (cxt->ActiveSites.NumberOfSites() > 1) {
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            return ev_MultiSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                return ev_GetExecInfoMS_DVM_M1(Info, PassCache, DLogCount);
            case EVP_ExecuteNormal:
                return ev_GetExecInfoMS_SVM_M1(Info, PassCache, DLogCount);
            default:
                break;
        }
    }
    else { /* Single site operation */
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            return ev_SingleSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                return ev_GetExecInfoSS_DVM_M1(Info);
            case EVP_ExecuteNormal:
                return ev_GetExecInfoSS_SVM_M1(Info);
            default:
                break;
        }
    }
    return ev_ErrorCondition;
}

ev_ExecStatusPolicy XS_GetExecInfo_M1(ev_ExecInfoData &Info)
{
    Info.CpmAddr = Info.DpmAddr = -1;
    Info.Count = 0;
    Info.Bd = -1;
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();

    boolean hwms_mode = ev_ExecCache.IsHWMSMode();
    evReg.Write(CBALL, 0, 3);

    if (Info.ExecMode >= EVP_ExecuteDVM2 && Info.ExecMode <= EVP_ExecuteDVM4) {
        // write PEBIBBMD to fix FAFPIN and TSFS register data because of the FX2 patgen bug.
        evReg.Write(PEBIBBMD, 0, 0x3150);
        ev_delay(5e-6);
    } 
    else 	// Reset the PEBIBBMD fix bit for FAFPIN and TSFS register, as its not needed for Non-HFM modes
        evReg.Write(PEBIBBMD, 0, 0x2000);
    Info.TSFSReg = evReg.Read(TSFS, 0);
    int32 Igtsmd = evReg.Read(IGTSMD, 0);
    int32 Tssmode = evReg.Read(TSSMODE, 0);
    evReg.Write(CBALL, 0, 2);

    cxt -> GetSiteManager().GetSiteFails(Info.SiteFails);

    /* If FAFFLG / FAFPIN shows a pass but TSFS shows a fail, something is wrong
     with the tester. Rather than let a bad part pass, we issue a fault. */
    if (Info.SiteFails.Empty() && (Info.TSFSReg & EVr_AC_GLOBAL_F_BIT))
        Info.SiteFails.SetAllBits(); /* force failure to all sites */

    if (cxt->ActiveSites.NumberOfSites() > 1) {
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            // Note : If we are in Continous Loop, do not serialize sites
            return ev_MultiSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                ev_GetExecInfoSS_DVM_M1(Info);
                return ev_MultiSiteUsage;
            case EVP_ExecuteNormal:
            default:
                ev_GetExecInfoSS_SVM_M1(Info);
                return ev_MultiSiteUsage;
                break;
        }
    }
    else { /* Single site operation */
        if ((Igtsmd & EVr_AC_CONT_FLAG) && (Tssmode & EVr_AC_BUSY_BIT)) {
            ev_SetContinousMode(Info);
            return ev_SingleSiteUsage;
        }
        switch (Info.ExecMode) {
            case EVP_ExecuteDVM:
                return ev_GetExecInfoSS_DVM(Info);
            case EVP_ExecuteNormal:
            default:
                return ev_GetExecInfoSS_SVM(Info);
                break;
        }
    }
    return ev_ErrorCondition;
}

static boolean ev_ProcessExecResultsSS_M1(EVe_TestPatternsResult &Results, int32 DLogCount, boolean cont = FALSE)
{
    int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport burst(burstId);
    if(!burst.Valid())
        return false;

    boolean status = TRUE;
    int32 SeqId = UTLTestProgSupport::GetActiveDigitalID();

    //Get Site
    int site = ActiveSites.GetLargestSite();
    //Get Slices Number
    int NSlices = burst.GetDigitalSliceIter().GetNumSlices();
//    int slice_n = 0;
    UTLDigitalSliceIter sl_iter = burst.GetDigitalSliceIter();
    
    sl_iter.Begin(); //the first and the only slice
    XS::SliceSegContext segcxt(*sl_iter);
//    slice_n = (*sl_iter).GetSliceIndex();
    int32 VSeg = (int)(*sl_iter);
    ev_ExecInfoData Info;
    EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);
    Info.Init(VSegExecMode, site, VSeg, SeqId);
    ev_ExecStatusPolicy policy = XS_GetExecInfo_M1(Info);
    status = Info.EStatus;
    ev_StuffResults(Results, Info, VSeg);
    if (DLogCount > 0) { /* Collect the board fail info for the datalogger */
        XS_CollectFails_M1(Info, DLogCount);
        XS_PatExecComm::GetXSComm().DoDataLog(site - 1, *sl_iter, cont, DLogCount, Results);
    }
    return status;
}

static ev_SiteMaskT ev_ProcessPartialResultsMS_M1(boolean &status, EVe_TestPatternsResult &Results, int32 DLogCount)
{
    int burstId = UTLBurstExecSupport::GetActiveBurstId();
    UTLBurstExecSupport burst(burstId);
    if(!burst.Valid())
        return false;
    
    int32 SeqId = UTLTestProgSupport::GetActiveDigitalID();
    int NSlices = burst.GetDigitalSliceIter().GetNumSlices();
//    unsigned32 cached_SEGEN_value;
    bool InHWMS = burst.GetBurstStatus() & UTL_PB_HAS_PER_SITE_EXECUTE ? true : false;
//    if (InHWMS)
//        cached_SEGEN_value = evReg.Read(SEGEN, 0); // Save the SEGEN context information
    ev_SiteMaskT ProcessSites;
    ev_SiteMaskT DeferedSites;
    ev_SiteIterator Iter(cxt -> ActiveSites);
    int NumSites = cxt -> ActiveSites.NumberOfSites();

    // If MTD support is turned on then it needs to be put in here and return out of the function
    // before the Single segment code below.
    int num_slice = burst.GetNumDigitalSlices();
    if (num_slice > 1) {
        Results.fail_word = XS_PATTERN_EXECUTION_FAIL; 
        return DeferedSites;
    }

    // Single segment support
//    int slice_n = 0;
    UTLDigitalSliceIter sl_iter = burst.GetDigitalSliceIter();
    sl_iter.Begin();
    int32 VSeg = (int)(*sl_iter);
    XS::SliceSegContext segcxt(*sl_iter);
//    slice_n = (*sl_iter).GetSliceIndex();
    EVP_ExecutionMode VSegExecMode = GetExecutionMode(*sl_iter);
    if (DLogCount > 0) {     // Ready Digital Datalog Cache
        UTLDigitalDlogSliceCache* dlogSliceCache = UTLDigitalDlogCache::instance() -> GetDriverCache(XS::WFCompilerManager::instance() -> GetHardwareType(), UTLDigitalSlice(VSeg));
        tr_assert(dlogSliceCache != NULL);
        dlogSliceCache->Initialize();
    }

    if (InHWMS) {
        // In HWMS mode there is no need for re-execution because each Site is a stand alone tester
        // so we just process the results per site.
        for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            evReg.Write(VSITEEN, 0, site); // Set the segment enable for current site
            ProcessSites.SetBit(site - 1);
            ev_ExecInfoData Info;
            Info.Init(VSegExecMode, site, VSeg, SeqId);
            ev_ExecStatusPolicy policy = XS_GetExecInfo_M1(Info);
            if (policy == ev_SerializeSites) {    // HELP - No need to re-execute for more fails than fit into fail log
                ProcessSites.ResetBit(site - 1);
                DeferedSites.SetBit(site - 1);
            }
            else {
                if (Info.EStatus == FALSE)
                    status = FALSE;
                ev_StuffResults(Results, Info, VSeg);
                if (DLogCount > 0) { /* Collect the board fail info for the datalogger */
                    XS_CollectFails_M1(Info, DLogCount);
                    if(ProcessSites.Empty() == false)
                        XS_PatExecComm::GetXSComm().DoDataLog(ProcessSites, *sl_iter, (DeferedSites.Empty() == false) ? true : false, DLogCount, Results);
                }
            }
        }
    }
    else {
        ev_ExecInfoData InfoGlobal; 
        InfoGlobal.Init(VSegExecMode, 0, VSeg, SeqId);	// KK passing dummy site
        int32 Igtsmd, Tssmode;
        XS_GetExecInfo_global(InfoGlobal, Igtsmd, Tssmode);    // Common routine to M0 (original) and M1

        ev_ExecInfoData PassCache;                                         // Used to cache the pass information once
        PassCache.Init(VSegExecMode, MAX_SUPPORTED_SITES, VSeg, SeqId);	   // passing invalid site to indicate it needs to be stuffed
                    
        ev_ExecInfoData *Infos = (ev_ExecInfoData *) alloca(NumSites * sizeof(ev_ExecInfoData));
        int site_n = 0;
        for (int site = Iter.Start(); !Iter.Done(); site = Iter.Next()) {
            XS::SliceSegContext segcxt(*sl_iter, (UTL::SITE)site);
            
            Infos[site_n].Init(VSegExecMode, site, VSeg, SeqId);
            Infos[site_n].TSFSReg = InfoGlobal.TSFSReg;
            Infos[site_n].SiteFails = InfoGlobal.SiteFails;
            ProcessSites.SetBit(site - 1);
            ev_ExecStatusPolicy policy = XS_GetExecInfo_M1(Infos[site_n], Igtsmd, Tssmode, PassCache, DLogCount);
            if (policy == ev_SerializeSites) {                        
                ProcessSites.ResetBit(site - 1);
                DeferedSites.SetBit(site - 1);
            }
            else {
                if (Infos[site_n].EStatus == FALSE)
                    status = FALSE;
                ev_StuffResults(Results, Infos[site_n], VSeg);
                if (DLogCount > 0) 
                    XS_CollectFails_M1(Infos[site_n], DLogCount);
            }
            site_n++;
        }
        if ((DLogCount > 0) && (ProcessSites.Empty() == false))
            XS_PatExecComm::GetXSComm().DoDataLog(ProcessSites, *sl_iter, (DeferedSites.Empty() == false) ? true : false, DLogCount, Results);
    }
    return DeferedSites;
}

void XS_ExecutePatterns_M1(unsigned32 pmdg_value, unsigned32 tssof_value, unsigned tssmode_value)
{
    xs_SegmentScope segscope;
    Region_Timer rt( "XS_ExecutePatterns", __FILE__, __LINE__, 0);
    ev_CachedExecSetup& ev_ExecCache = GlobalSectionInfo.GetActiveSectionCachedExecSetup();
    if (ev_ExecCache.NeedExecCache())
        ev_ExecCache.CacheExec(pmdg_value, tssof_value, tssmode_value);
    // Program PMDG (Fail Only Mode, Log wrap, ...)
    if (pmdg_value != 0)
        evReg.Write(PMDG, 0, pmdg_value);
    // Program TSSMODE (Ignore Fail to Shutdown, Ignore All Fail, ...)
    if (tssmode_value != 0)
        evReg.Write(TSSMODE, 0, tssmode_value);

    // set the DPRO4 Logging modes if they exist and DPRO is enabled, has to be after setup of PMDG
    PatternManagement::SetUpDproLogModes(pmdg_value);

    // Re-enable the FOM FailsCache before the re-execution
    if (cxt != NULL) 
        cxt->GetFailsCache().SetDirty((pmdg_value & EVr_DNT_FAIL_ONLY_MODE) == EVr_DNT_FAIL_ONLY_MODE ? true : false);

    // Check whether we are in KeepAliveLoop
    unsigned32 BusyWord = evReg.Read(TSSMODE, 0);
    if (BusyWord & EVr_AC_KAP_BUSY) {
        ev_ExecCache.WasInKeepAlive(TRUE);
        evReg.Write(TSSMODE, 0, EVr_AC_KAP_EXEC | EVr_SET_IGN_FAIL_TO_SHUTDOWN); /* Causes pattern execution after KAP finishes */
    }
    else {
        ev_ExecCache.WasInKeepAlive(FALSE);
        evReg.Write(TSSMODE, 0, EVr_AC_PATT_EXEC | EVr_SET_IGN_FAIL_TO_SHUTDOWN); /* Causes pattern execution */
    }
}

static boolean ev_ProcessExecResultsMS_M1(EVe_TestPatternsResult &Results, int32 DLogCount, unsigned32 pmdg_value, unsigned32 tssmode_value)
{
    // This method will figure out the pass/fail status of each site and if Datalog is enabled and
    // any site has incomplete data, will re-execute that site independently to collect the additional 
    // data. The FX digital has a 1024 deep FailLog / PatternLog subsystem. We collect that information
    // in FailOnly mode. If not in HWMS mode, multiple sites can co-exist on any single board, reducing
    // the number of log positions available to any single site. And if one site is failing many cycles
    // on a board earlier in the Burst it can cause the other sites on that board to have incomplete data.
    // At this point in time we do not support more failures than can be read within a single Burst execution
    // which can result in much more failures than the 1024 log because of multiple boards used per site.
    // Conversely this can result in less that 1024 failures per site.
    Region_Timer rt( "ev_ProcessExecResultsMS_M1", __FILE__, __LINE__, 0);
    boolean status = TRUE;
    ev_FailCounterCache.Reset();
    ev_SiteMaskT RemSites = ev_ProcessPartialResultsMS_M1(status, Results, DLogCount);

    if (RemSites.Empty() == false) {      // Found atleast one site with incomplete Datalog information
        ev_SiteInfo SInfo;
        unsigned32 BusyWord = 0, IgtsmdVal = 0;
        ev_multi_int32 fail_word;
        int site = 0, last_site = 0;
        for (site = ev_MaxSite; site > 0; site--) { /* calculate last site */
            if (RemSites.IsBitSet(site - 1)) {
                last_site = site;
                break;
            }
        }

        ev_FailCounterCache.SetupFailCache();   // Must be beofre the SetActiveSites below
        for (site = 1; site <= ev_MaxSite; site++) {
            if (RemSites.IsBitSet(site - 1)) {
// fprintf(stdout, "... Re-Execute Pattern for site %d, Dlog %d, Burst %d, Task %d\n", site, DLogCount, UTLBurstExecSupport::GetActiveBurstId(), UTLBurstExecSupport::GetActiveTask());
                SInfo.SetSite(site);
                RunTime.SetActiveSites(SITE(site));
                XS_SyncToActiveSites(); /* will enable this site and remove all others */
                XS_ExecutePatterns_M1(pmdg_value, EVP_MAX_TSSOF, tssmode_value);
                boolean stat = XS_ResolveBusyLoop(BusyWord, IgtsmdVal, fail_word, 0.0);
                if (stat == FALSE)
                    return FALSE;
                EVt_DPR_NAME->ExecComm.PatternReExecuted = TRUE;
		if (fail_word[site] == XS_PATTERN_EXECUTION_TIMEOUT)
		    Results.fail_word[site] = XS_PATTERN_EXECUTION_TIMEOUT;
                if (ev_ProcessExecResultsSS_M1(Results, DLogCount, (site == last_site) ? FALSE : TRUE) == FALSE)
                    status = FALSE;
            }
        }
    }
    return status;
}

boolean ev_PatExec_M1_xDMS(int DLogCount, EVe_TestPatternsResult &Result, unsigned32, XS_ExecPhase Phase)
{
    // In Mode1 we always run to the end and we do everything we can to not re-execute the Burst
    // On if Datalog information for a site is hidden on one of the boards due to another failing 
    // site on the same board(s) will the Burst be re-executed on the site where the hidden information
    // was detected. For the FX digital, the hidden information is due to the 1024 FailLog (in FailOnly mode)
    // is full, the number of Functional Datalog fails has not been met, and the per pin fail counters indicate
    // there is additional fails for the pins of the site.
    Region_Timer rt( "ev_PatExec_M1_xDMS", __FILE__, __LINE__, 0);
    boolean status = TRUE;
    ev_SiteNumber site;
    ev_PackedSiteIterator Iter(cxt -> ActiveSites);
    Result.fail_word = XS_PATTERN_EXECUTION_FAIL;
    for (site = Iter.Start(); !Iter.Done(); site = Iter.Next())
        Result.fail_word[site] = XS_PATTERN_EXECUTION_PASS;
    /* If Datalog is enabled for the Burst, Set logs to not wrap and fail only mode else Set logs to wrap and non-fail only mode for debug tools */
    unsigned32 pmdg_value = (DLogCount == 0) ? (EVr_DNT_NON_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_ON) : (EVr_DNT_FAIL_ONLY_MODE | EVr_DNT_LOG_WRAP_OFF);
    /* Ignore All Fail (OFF), Ignore Fail to Shutdown (ON) */
    unsigned32 tssmode_value = EVr_RST_IGN_ALL_FAIL | EVr_SET_IGN_FAIL_TO_SHUTDOWN;
    if ((Phase == XS_EXEC_PHASE_1) || (Phase == XS_EXEC_ALL_PHASES)) {
        XS_ExecutePatterns_M1(pmdg_value, EVP_MAX_TSSOF, tssmode_value);
        // After firing the execution, do prime the TSSMODE, otherwise it creates CH PATI hang when segment is changed
        if (Phase == XS_EXEC_PHASE_1) {
            volatile unsigned32 temp_BusyWord = evReg.Read(TSSMODE, 0); /* Prime one time */
        }
    }
    if ((Phase == XS_EXEC_PHASE_3) || (Phase == XS_EXEC_ALL_PHASES)) {
        unsigned32 BusyWord = 0;
        unsigned32 IgtsmdVal = 0;
        status = XS_ResolveBusyLoop(BusyWord, IgtsmdVal, Result.fail_word);
        if (status == FALSE) {
            return (status);
        }
        int dlog_count = (IgtsmdVal & EVr_AC_CONT_FLAG) ? 0 : DLogCount;
        Result.info.result_size = 0;
        // Collect Pass/Fail status and Count information actoss all sites and segments
        status = ev_ProcessExecResultsMS_M1(Result, dlog_count, pmdg_value, tssmode_value);
    }
    return (status);
}
