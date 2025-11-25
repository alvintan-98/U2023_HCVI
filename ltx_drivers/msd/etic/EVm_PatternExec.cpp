#include "EVm_PatternExec.h"
#include "msd/etic/EVm_Trace.h"
#include "EVm_WriteReg.h"
#include "EVm_ReadReg.h"
#include "EVm_Clocks.h"
#include "FXPatternLoadData.h"
#include <FXInstrumentShadow.h>
#include <algorithm>
// SetCurrent - ForceIdle + DoSetCurrent
// BurstEnable - ForceIdle + [DoSetCurrent] + DoBurstEnable
static int g_cageChannels[Num_MSD_Backplanes] = {-1, -1, -1, -1};

const int32 MSD_EXECMD_WRITE_BIT = 0x10;
const int32 MSD_EXECMD_SVM = 0x00;
const int32 MSD_EXECMD_DVM = 0x01;

const int32 MSD_PMDG_MODE_WRITE_BIT = 0x80;
const int32 MSD_PMDG_DVM_BIT = 0x40;

const int32 MSD_CAPCNL_DVM_WRITE_BIT = 0x08;
const int32 MSD_CAPCNL_DVM_BIT = 0x04;

const int32 MSD_REGCNL_DVM_WRITE_BIT = 0x08;
const int32 MSD_REGCNL_DVM_BIT = 0x04;

const int32 MSD_TSSTAT_KA_BUSY_BIT = 0x2000000;
const int32 MSD_TSSTAT_BUSY_BIT = 0x01;

const int32 MSD_IGTSMD_LC_RELOAD_BIT = 0x00010000;
const int32 MSD_IGTSMD_LC_RELOAD_WRITE_BIT = 0x00020000;

const int32 MSD_DLOGB = 0x00000100;
const int32 MSD_DLOG_WRITE_BIT = 0x00002000;
const int32 MSD_DLOG_NO_WRAP = 0x00080000;
const int32 MSD_DLOG_NO_WRAP_WRITE_BIT = 0x00100000;
const int32 MSD_DLOG_FAIL_ONLY_WRITE_BIT = 0x00000020;
const int32 MSD_DLOG_SSEL_0 = 0x00200000;
const int32 MSD_DLOG_SSEL_0_WRITE_BIT = 0x00400000;

MSD_STATUS EVm_UpdateDSPSend();


MSD_ETIC_API MSD_STATUS EVm_SwitchToMSD()
{
    msd_write_int(CBALL, 0x03);
    msd_write_int(TGMODE, TCH(0), MSD_TGMODE);
    msd_write_int(PMDG, MSD_DLOGB | MSD_DLOG_WRITE_BIT |
		  MSD_DLOG_NO_WRAP | MSD_DLOG_NO_WRAP_WRITE_BIT |
		  MSD_DLOG_SSEL_0 | MSD_DLOG_SSEL_0_WRITE_BIT |
		  MSD_DLOG_FAIL_ONLY_WRITE_BIT);
    msd_write_int(PSTT, MSD_ENABLE_PREV_TIMING_SET);
    msd_write_int(CBALL, 0x02);

    // TSSOF is not used in MSD. Needs to be set 1.
    msd_write_int(TSSOF, 0x1);

    return MSD_OK;
}


MSD_ETIC_API MSD_STATUS EVm_CPMDebugBurstEnable(const char* startLabel, const bool extTriggerEnable)
{
    /*
        BurstEnable needs to do the following:
        1. Find pattern label and address it is pointing to
        2. Find sequence entry for the address
        3. If label is in CPM vector block and the offset in the block
           is not 0, patch the starting address (SQCN) in the sequence table.
        4. If label is the first vector in DPM block, and this DPM block
           is not the first block in the pattern, patch preceding sequence table entry
           with ILDA sequence entry.
        5. Set SQST register to the sequence entry address
        6. Write EVr_AC_PATT_EXEC (TR bit [bit 0]) to TSSMODE register to start the pattern 
    */

    FXPatternList* pl = MSDPatternList();
    const FXPatternLoadData* pf = (const FXPatternLoadData*)pl->CurPatternFile();

    if (pf == NULL) {
        sprintf(traceBuf, "Current pattern is not set.");
        TraceError(traceBuf);
        return MSD_ERROR;
    }

    const Pattern* p = pf->GetPattern();
    if (p == NULL) {
        sprintf(traceBuf, "Current pattern is not loaded completely.");
        TraceError(traceBuf);
        return MSD_ERROR;
    }

    PatternSequence* ps = (PatternSequence*) pf->GetPatternSequence();
    if (NULL == ps) {
        sprintf(traceBuf, "Current pattern is not loaded completely. No pattern sequence.");
        TraceError(traceBuf);
        return MSD_ERROR;
    }

    // Update the timing set periods if necessary:
    MSD_STATUS sts = EVm_UpdateTiming();
    if (sts != MSD_OK)
        return sts;
    
    ps->SetPatternStartLabel(startLabel);

    // Enable debug mode for pattern burst (avoids using DPM)
    msd_write_int(PSTT, 0x18000000);

    ps->WritePatternStartData();
    msd_write_int(TSSMODE, EVr_AC_PATT_EXEC);
    EVm_SetShadowPatternAborted(false);

    return MSD_OK;
}

MSD_ETIC_API MSD_STATUS EVm_SetShadowPatternAborted(bool patternAborted)
{
    fx_inst_shadow().System().SetPatternAborted(patternAborted);
    return MSD_OK;
}

MSD_ETIC_API MSD_STATUS EVm_ForceIdle()
{
    // Write EVr_AC_PATT_ABORT (clear TR and RS bits [bits 0 and 2]) to TSSMODE register to start the pattern 
    msd_write_int(TSSMODE, EVr_AC_PATT_ABORT);

    // When the period is slow, it goes to next pattern before the current
    // busy pattern stops completely. This corrupts the dpm pattern.
    // Need to verify the pattern stopped completely.
    while (msd_read_int(TSSMODE) & EVr_AC_BUSY_BIT);

    EVm_SetShadowPatternAborted(true);
    return MSD_OK;
}


// Deprecated, use set_cont_flag and get_cont_flag etics
// 
// update cont bit of igtsmd register
//
//#define FLAG_CONT 5
//
//MSD_STATUS EVm_SetContFlag(bool cont_flag)
//{
//    int flag_data = (cont_flag | 0x2) << (FLAG_CONT - 1) * 2;
//    msd_write_int(IGTSMD, flag_data);
//    return MSD_OK;
//}
//
//int EVm_GetContFlag()
//{
//    int flag_data = msd_read_int(IGTSMD);
//    flag_data = flag_data >> ((FLAG_CONT - 1) * 2);
//    return (flag_data & 0x1);
//}
