////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Mark Deome
// Module:  PatSetupSupportTest.cpp
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include "UTL_TimingResolver.h"

#include <unit_test/LtxSutMacros.h>
#include <UTL_ModelInterface.h>
#include "GXModesCache.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "phx_digital/phx_event_folder_manager.h"
#include "PHX_GX1.h"
#include "THCTL.h"
#include "UTLDigitalSupport.h"
#include <stdexcept>
#include "VarInternals.h"
#include "utl_Expression.h"
#include "UTLProgramSection.h"
#include "dev/UTLProgramSectionSupport.h"

// Include valgrind.h so we can skip the gold file check if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"

using namespace std;
using namespace GX;
using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

// ***************************************************************************** 
// GX_WFCompilerTest.ut
// This unit test is designed to verify aspects of the GX_WFCompiler independent of the rest of the software structure. This is accomplished by
// calling the GX_WFCompiler::ProcessEvent method in the same manner that the generic software does in normal usage.
//
// The test environment is done with 64 DUT pins:
// ***************************************************************************** 

const char *SetupNames[] = {
    "HWMSSetup1",
    "MTDSetup1",
    "MTDSetup2",
    "MSPG24Setup",
    "MSPG16Setup",
    "MSPG8Setup",
    "MSPG24MPSetup",
};
const char *ExecSetupNames[] = {
    "HWMSSetup1",
    "MTDSetup2",
    "MSPG24Setup",
    "MSPG16Setup",
    "MSPG8Setup",
    "MSPG24MPSetup",
};
static bool EnaGroup1 = true;
static bool EnaGroup2 = true;
static bool EnaGroup1Neg = false;

	// Note: Setting the DebugDumps variables off will bring the GCOV coverage down. Only remove it is needed for some reason.
const bool DumpTranslationTables = true; 	// Set this to true and recompile to dump translation tables.
const bool DumpDebugDumps = true; 		// Set this to true and recompile to dump WFCompiler and ResourceAllocator DebugDumps


// ***************************************************************************** 
// This routine will break the application world if we let it get out of the
// unit test invironment. If you are doing SUT, EUT, or HUT work you are welcome
// to use this. If you are doing AUT or real application stuff, do not use this
// function. You may think it is working for you but you are in the process of
// blowing your foot off! 11/6/2013 Mark Deome.

bool utl_IllegalExprChange(UTL::Expression &ee, const char *new_string)
{
    if (ee.Valid() && (new_string != NULL)) {
        utl_ObjHdr *hdr = utl_BackDoor::GetHeader(ee);
        if (hdr != NULL) {
            try {
               Expr *internal_ee = utl_Expression::GetExprPtr(*hdr);
               if (internal_ee != NULL)
                   return (internal_ee -> Change(new_string) == TRUE) ? true : false; 
            }
            catch(std::exception & except)
            {
                return false;
            }
        }    
    }
    return false;
}

// ***************************************************************************** 
// This will generate a file called <PatternSetup name>.compile_info and compare it 
// against a gold file called <PatternSetup name>.compile_info.gold. If you change
// the behavior of the PatternSetup or of the CompileInfo utility, a new version 
// of the gold file will have to be created. This should only be done with a full 
// manual inspection of the new file and sign-off from one of the Digital 
// designers since the output of this routine is in the user's model.

bool gx_TestCompileInfoGoldFile(GX::WFCompiler *wfc)
{
    static bool runningOnValgrind(RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"));
    bool status = false;
    UTLWFCompilerSupport wfc1 = (wfc != NULL) ? wfc -> GetGenericCompiler() : UTLWFCompilerSupport();
    const char *ext = "compile_info";
    if (wfc1.Valid() && (ext != NULL)) {
	char buff[4096];
        FILE *save_stdout = stdout;
		// CompileInfo report
        sprintf(buff, "%s.%s", (const char *)wfc1.GetParentName(), ext);
        FILE *fp = fopen(buff, "w");
        if (fp != NULL) {
            stdout = fp;		// redirect stdout
	    wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT);
            stdout = save_stdout;	// restore stdout
            fclose(fp);
            status = true;
            if (runningOnValgrind == false) {
                sprintf(buff, "diff -q %s.%s.gold %s.%s", (const char *)wfc1.GetParentName(), ext, (const char *)wfc1.GetParentName(), ext);
                if (system(buff) != 0)
                    status = false;
            }
        }
    }
    return status;
}

// ***************************************************************************** 
// This will generate a file called <PatternSetup name>.tval and compare it 
// against a gold file called <PatternSetup name>.tval.gold. If you change
// the behavior of the PatternSetup or of the CompileInfo utility, a new version 
// of the gold file will have to be created. This should only be done with a full 
// manual inspection of the new file and sign-off from one of the Digital 
// designers since the output of this routine is in the user's model.

bool gx_TestTimingValidateGoldFile(GX::WFCompiler *wfc, EVO_PatSetup *patsetup)
{
    static bool runningOnValgrind(RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"));
    bool status = false;
    UTLWFCompilerSupport wfc1 = (wfc != NULL) ? wfc -> GetGenericCompiler() : UTLWFCompilerSupport();
    const char *ext = "tval";
    if (wfc1.Valid() && (patsetup != NULL) && (ext != NULL)) {
        char buff[4096];
        sprintf(buff, "%s.%s", (const char *)wfc1.GetParentName(), ext);
        FILE *fp = fopen(buff, "w");
        if (fp != NULL) {
		// This is needed to get the UTL_TimingResolver to cache the Transitions.
		// Since the UTL_GateModelDriverCalls(true) call was done before, the
		// drivers will not be called under that call.
             UTL_TimingResolver *tres = patsetup -> GetTimingResolver();
             if (tres != NULL)
                 tres -> TimingValidate(EVW_TValToAsciiFile, EVC_HEADER_ON, 0);
		// TimingValidate needs to be called before the redirection of stdout because
		// it outputs the data and time which will never diff as equal.
            FILE *save_stdout = stdout;
            stdout = fp;			// redirect stdout
            wfc -> ProcessEvent(UTL_WFC_VALIDATE_EVENT, 1, true);
            stdout = save_stdout;		// restore stdout
            fclose(fp);
            status = true;
            if (runningOnValgrind == false) {
                sprintf(buff, "diff -q %s.%s.gold %s.%s", (const char *)wfc1.GetParentName(), ext, (const char *)wfc1.GetParentName(), ext);
                if (system(buff) != 0)
                    status = false;
            }
        }
    }
    return status;
}

// ***************************************************************************** 
// This routine will create a file called <PatternSetup name>.debug_dump which will contain
// the output of the DebugDump method of the GX::WFCompiler. The routine will also create
// a file called <PatternNamespace name>.debug_dump which will contain the output of the
// DebugDump method of the GX::ResAllocator. These outputs are gated by the DumpDebugDumps
// global variable above.

static void gx_DumpFiles(GX::WFCompiler *wfc, EVO_PatSetup *patsetup)
{
    if (DumpDebugDumps && (wfc != NULL) && (patsetup != NULL)) {
        UTLWFCompilerSupport wfc1 = wfc -> GetGenericCompiler();
        if (wfc1.Valid()) {
		// WFCompiler DebugDump
            char buff[4096];
            sprintf(buff, "%s.debug_dump", (const char *)wfc1.GetParentName());
            FILE *fp = fopen(buff, "w");
            if (fp != NULL) {
                wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp));

                EV_Mcl &setup_mcl = patsetup -> GetMcl();
                setup_mcl.DebugDump(fp, 1);
                fclose(fp);
            }
		// Resource Allocator DebugDump
            UTLPatternNamespaceSupport ns1 = wfc1.GetPatternNameSpace();
            if (ns1.Valid()) {
                GX::ResAllocator *RA = GX::ResAllocatorManager::instance() -> GetResourceAllocator(ns1.GetID());
                if (RA != NULL) {
                    sprintf(buff, "%s.debug_dump", (const char *)ns1.GetName());
                    fp = fopen(buff, "w");
                    if (fp != NULL) {
                        RA -> DebugDump(fp, 0);
                        fclose(fp);
                    }
                }
            }
        }
    }
}

// ***************************************************************************** 

static bool CheckValidPin(int pin)
{
    return ((pin >= 0) && (pin < 64) && (pin != 33) && (pin != 62)) ? true : false;		// pins 33 and 62 are NULL_PINs
}

static int CountValid(const std::vector<int> &data, int min = 0, int max = 255)
{
    int ret = 0;
    std::vector<bool> used(max + 1, false);
    for (int ii = 0; ii < data.size(); ii++) {
        if ((data[ii] >= min) && (data[ii] <= max) && (used[data[ii]] == false)) {
            ret++;
            used[data[ii]] = true;
        }
    }
    return ret;
}

// ***************************************************************************** 

void gx_ClearTiming(const UTL::PinML &pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool status = true;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        for (int ts = 0; ts < 64; ts++) {
            reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE);
            reg.write(TG_DRV, 0);
            reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE);
            reg.write(TG_IOE, 0);
            reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE);
            reg.write(TG_STB, 0);
            reg.write(TG_PERIOD_P, ts);
            reg.write(TG_PERIOD, 1024);
        }
    }
}

// ***************************************************************************** 

unsigned int TG_MODE_DRV_ALL_WE = TG_MODE_DRV_TERM_VTT_WE | TG_MODE_DRV_TERM_RLOAD_WE | TG_MODE_DRV_CLKMODE_WE | TG_MODE_DRV_DRIVER_MODE_WE | TG_MODE_DRV_LJCDIV_WE;
unsigned int TG_MODE_STB_ALL_WE = TG_MODE_STB_STB_WE | TG_MODE_STB_PRE_WE | TG_MODE_STB_STB_SEL_WE | TG_MODE_STB_DDS_STB_WE | TG_MODE_STB_FRCPTR_WE;
unsigned int PSR_MODE_STB_ALL_WE = PSR_MODE_STB_WFCAP_WE | PSR_MODE_STB_SYNC_WE | PSR_MODE_STB_TSU_WE | PSR_MODE_STB_MASK_WE;
unsigned int TG_PEFMT_ALL_WE = TG_PEFMT_SDAT_WE | TG_PEFMT_SIOE_WE | TG_PEFMT_HOLD_WE | TG_PEFMT_FDAT_WE | TG_PEFMT_FIOE_WE;
unsigned int PWRCTL_BITS = PWRCTL_SLEW | PWRCTL_BIAS;

static bool CheckForClock(const UTL::PinM &pinm, const UTL::PinML &clock_pins)
{
    return (clock_pins >= pinm) ? true : false;
}

static bool CheckLS(const UTL::PinML &pins, unsigned int tg_mode_drv, unsigned int tg_mode_stb, unsigned int psr_mode_stb, unsigned int tg_pefmt, unsigned int pwrctl, unsigned int dac_pwrctl, const UTL::PinML &clock_pins, int site_mask = 0xFFFF)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool status = true;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        if ((site_mask & (1 << (*it1).GetSite())) == 0)
            continue;
	reg.setResource((*it1).GetTesterBusResourceItem());
        unsigned int tg_mode_drv_val = reg.read(TG_MODE_DRV);
        unsigned int tg_mode_stb_val = reg.read(TG_MODE_STB);
        unsigned int psr_mode_stb_val = reg.read(PSR_MODE_STB);
        unsigned int tg_pefmt_val = reg.read(TG_PEFMT);
        unsigned int clock_bit = CheckForClock((*it1).GetPinName(), clock_pins) ? TG_MODE_DRV_CLKMODE : 0;
        unsigned int pwrctl_val = reg.read(PWRCTL) & PWRCTL_BITS;
        unsigned int hs_mode_val = reg.read(HS_MODE);
        unsigned int hs_mode = (((pwrctl & PWRCTL_SLEW) >> PWRCTL_SLEW_OFFSET) == 3) ? 1 : 0;
        bool local_status = true;
        if (tg_mode_drv_val != ((tg_mode_drv | clock_bit) & ~TG_MODE_DRV_ALL_WE))
            local_status = false;
        if (tg_mode_stb_val != (tg_mode_stb & ~TG_MODE_STB_ALL_WE))
            local_status = false;
        if (psr_mode_stb_val != (psr_mode_stb & ~PSR_MODE_STB_ALL_WE))
            local_status = false;
        if (tg_pefmt_val != (tg_pefmt & ~TG_PEFMT_ALL_WE))
            local_status = false;
        if (pwrctl_val != (pwrctl & PWRCTL_BITS))
            local_status = false;
        if (hs_mode_val != hs_mode)
            /* local_status = false */;		// This should be uncommented as soon as HS_MODE is fixed
        if (local_status == false) {
            status = false;
            fprintf(stdout, "Pin %4s, Channel %4d: TG_MODE_DRV = 0x%08X (0x%08X), TG_MODE_STB = 0x%08X (0x%08X), PSR_MODE_STB = 0x%08x (0x%08x), TG_PEFMT = 0x%08X (0x%08X), PWRCTL = 0x%08X (0x%08X), HS_MODE = %d (%d)\n",
                (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetInstance(), tg_mode_drv_val, (tg_mode_drv | clock_bit) & ~TG_MODE_DRV_ALL_WE,
                tg_mode_stb_val, tg_mode_stb & ~TG_MODE_STB_ALL_WE, psr_mode_stb_val, psr_mode_stb_val & ~PSR_MODE_STB_ALL_WE,
                tg_pefmt_val, tg_pefmt & ~TG_PEFMT_ALL_WE, pwrctl_val, pwrctl & PWRCTL_BITS, hs_mode_val, hs_mode);
        }
    }
    return status;
}

// *****************************************************************************

static bool CheckDashSetup(const UTL::PinML &pins, bool dash_enabled)
{
    bool status = true, per_err_done = false;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
	reg.setResource((*it1).GetTesterBusResourceItem());
        int pat_sel_cfg = reg.read(PAT_SEL_CFG);
        int dat_sel_cfg = reg.read(DAT_SEL_CFG);
        if (per_err_done == false) {
            if ((pat_sel_cfg & PAT_SEL_CFG_HLD_TSA) != PAT_SEL_CFG_HLD_TSA) {
                status = false;
                per_err_done = true;
                fprintf(stdout, "Channel %4d, Pgid %2d: PAT_SEL_CFG = %d (%d)\n", (*it1).GetInstance(), (*it1).GetPgid(), pat_sel_cfg & PAT_SEL_CFG_HLD_TSA, PAT_SEL_CFG_HLD_TSA);
            }
        }
        int mask = DAT_SEL_CFG_HOLD;
        int expect = dash_enabled ? DAT_SEL_CFG_HOLD : 0;
        if ((dat_sel_cfg & mask) != expect) {
            status = false;
            fprintf(stdout, "Channel %4d, Pgid %2d: DAT_SEL_CFG = %d (%d)\n", (*it1).GetInstance(), (*it1).GetPgid(), dat_sel_cfg & mask, expect);
        }
    }
    return status;
}

// ***************************************************************************** 

static bool CheckCompEnable(const UTL::PinML &pins, bool enabled)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned expect = enabled ? 0 : PSR_MODE_STB_MASK;
    bool status = true;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
	reg.setResource((*it1).GetTesterBusResourceItem());
        unsigned int psr_mode_stb_val = reg.read(PSR_MODE_STB);
        if ((psr_mode_stb_val & PSR_MODE_STB_MASK) != expect) {
            status = false;
            fprintf(stdout, "Pin %4s, Slot %d, Channel %3d: PSR_MODE_STB = %08x, expect %08x\n", (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetBoardSlot(), (*it1).GetBoardChannel(), psr_mode_stb_val & PSR_MODE_STB_MASK, expect);
        }
    }
    return status;
}

// ***************************************************************************** 
static bool CheckPatSelMem(const UTL::PinML &pins, int num, int numP = 0, int numD = 0, int numR = 0, int numS = 0)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool status = true;
    int nreads = (num + 7) / 8;		// 8 locations per read
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        int nP = 0, nD = 0, nR = 0, nS = 0;
        for (int ii = 0; ii < nreads; ii++) {
            reg.write(PAT_SEL_P, ii * 8);
            unsigned int val = reg.read(PAT_SEL);
            int nlocs = ((ii == (nreads - 1)) && (num & 7)) ? num & 0x7 : 8;
            for (int loc = 0; loc < nlocs; loc++) {
                unsigned int sel = (val >> (loc * 4)) & 0xF;
                switch(sel) {
                case 0:
                    nP++;
                    break;
                case 1:
                    nD++;
                    break;
                case 2:
                    nR++;
                    break;
                case 3:
                    nS++;
                    break;
                default:
                    break;
                }
            }
        }
        if ((nP != numP) || (nD != numD) || (nR != numR) || (nS != numS)) {
            status = false;
            fprintf(stdout, "Channel %4d, Pgid %2d: PAT_SEL, PGPG = %d (%d), DSPG1 = %d (%d), RSPG = %d (%d), DSPG2 = %d (%d)\n", (*it1).GetInstance(), (*it1).GetPgid(), nP, numP, nD, numD, nR, numR, nS, numS);
        }
    }
    return status;
}

// ***************************************************************************** 

static bool CheckTiming(const UTL::PinML &pins, int marker, int lts, const UTL::FloatM &fval)
{
    bool status = true;
    unsigned int mk_reg = TG_DRV;
    if (marker == GX::IOE)
        mk_reg = TG_IOE;
    else if (marker == GX::STB)
        mk_reg = TG_STB;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        const std::set<int> &timesets = GX::ResAllocatorManager::GetTimesets(lts);
        for (std::set<int>::const_iterator it2 = timesets.begin(); it2 != timesets.end(); ++it2) {
            reg.write(TG_TIMESET_P, *it2 | TG_TIMESET_P_ADR_WE);
            unsigned int val = reg.read(mk_reg);
            if (fval.Valid()) {
                unsigned int expect = fval[(*it1).GetSite()] / GX::ResAllocatorManager::GetMarkerLSB();
                if ((val < (expect - 1)) || (val > (expect + 1))) {
                    status = false;
                    fprintf(stdout, "Channel %4d: LTS %2d, Marker %d = 0x%08X (0x%08X)\n", (*it1).GetInstance(), *it2, marker, val, expect);
                }
            }
            else if ((val & 0x40000000) == 0) {
                status = false;
                fprintf(stdout, "Channel %4d: LTS %2d, Marker %d should be masked (0x%08X)\n", (*it1).GetInstance(), *it2, marker, val);
            }
        }
    }
    return status;
}

// ***************************************************************************** 

static bool CheckPeriod(const UTL::PinML &pins, int lts, const UTL::FloatM &fval)
{
    bool status = true;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        const std::set<int> &timesets = GX::ResAllocatorManager::GetTimesets(lts);
        for (std::set<int>::const_iterator it2 = timesets.begin(); it2 != timesets.end(); ++it2) {
           reg.write(TG_PERIOD_P, *it2);
           unsigned int val = reg.read(TG_PERIOD);
           unsigned int expect = fval[(*it1).GetSite()] / GX::ResAllocatorManager::GetMarkerLSB();
           if ((val < (expect - 1)) || (val > (expect + 1))) {
               status = false;
               // 32_to_64_porting
               fprintf(stdout, "Channel %4d: PLTS %2d, Period = 0x%08X - %Lfns (0x%08X - %fns)\n", (*it1).GetInstance(), *it2, val, (val * GX::ResAllocatorManager::GetMarkerLSB()) * 1e9, expect, (double)fval[(*it1).GetSite()] * 1e9);
           }
        }
    }
    return status;
}

// *****************************************************************************

bool CheckMSPG(const PinML &pins, const int *mspgids, int len, bool override = false)
{
    if ((mspgids == NULL) || (len < LoadedSites.GetLargestSite())) {
        fprintf(stdout, "CheckMSPG(), mspgids is null or length not long enough\n");
        return false;
    }
    bool status = true;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        unsigned int msp_val = reg.read(MSP_CHN_CFG) & (MSP_CHN_CFG_CHN | MSP_CHN_CFG_MSPID);
        int si = (*it1).GetSite() - 1;
        unsigned int expect = (1 << MSP_CHN_CFG_CHN_OFFSET) | ((override ? ((*it1).GetInstance() / 8) & 0x7 : mspgids[si]) << MSP_CHN_CFG_MSPID_OFFSET);
        if (msp_val != expect) {
            fprintf(stdout, "Pin %s, Site %2d, Slot %2d, Channel %3d: MSP_CHN_CFG 0x%08X (0x%08X)\n", (const char *)pins[(*it1).GetPinIndex()].GetName(), si + 1, (*it1).GetBoardSlot(), (*it1).GetBoardChannel(), msp_val, expect);
            status = false;
        }
    }
    return status;
}

// ***************************************************************************** 

static bool gx_test_fail_regs(const PinML &pins, bool is_hwms)
{
	// The fail bus is composed of an array of 20 crosspoint definitions on the THTCL to interconnect
	// the board slots per IMA and a failbus definition on each board to select 1 of 4 possible fail
	// busses of which the lower 2 become F0 and F1 (respectively) and the upper 2 loop back on themselves.
	// The THTCL registers are F0_MASK0,F0_MASK1,F1_MASK0,F1_MASK1 and the Stinger register is EFAILXP.
	// The order of usage of the F0 and F1 is not important so this code must allow for each external
	// fail connection to be on either F0 or F1.
    bool status = true;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
	// Collect segment groups. This is done intentionlly by slot and channel so the mapping is fully verified
	// from the perspective of the PatternSetup.
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    std::set<int> slots;
    std::map<int, std::map<int, std::set<int> > > fail_map;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        int slot = (*it1).GetBoardSlot();
        int seg = (*it1).GetBoardChannel() / 64;
        int site = (is_hwms) ? (*it1).GetSite() : NO_SITES;
        fail_map[site][slot].insert(seg);
        slots.insert(slot);
    }
	// Read the registers, per slot there is 4 on THTCL and 1 on Stinger
    const std::vector<std::vector<LTXC::Core::Resource> > &all_res = ResAllocatorManager::GetAllGXResources();
    std::map<int, std::vector<unsigned int> > reg_info;
    std::set<int>::iterator it2;
    for (it2 = slots.begin(); it2 != slots.end(); ++it2) {
        std::vector<unsigned int> &regs = reg_info[*it2];
        regs.resize(5);
        std::stringstream slot_str;
        slot_str<<"EVSIMA0_SLOT"<<*it2;
        Core::Resource res(slot_str.str().c_str());
        reg.setResource(res);
        regs[0] = reg.read(THCTL::SEG1::EVS::F0_MASK0);
        regs[1] = reg.read(THCTL::SEG1::EVS::F0_MASK1);
        regs[2] = reg.read(THCTL::SEG1::EVS::F1_MASK0);
        regs[3] = reg.read(THCTL::SEG1::EVS::F1_MASK1);
        reg.setRegisterBus(all_res[*it2][0].getInstrument().getRegisterBusByIndex(0));
        regs[4] = reg.read(PHX_GX1::SEG0::CPIN4::EFAILXP);
// fprintf(stdout, "Slot %d: F0_MASK0:3 = 0x%08X, 0x%08X, 0x%08X, 0x%08X: EFAILXP = 0x%08X\n", *it2, regs[0], regs[1], regs[2], regs[3], regs[4]);
    }
    std::map<int, std::vector<unsigned int> > slot_fmask;
    for (std::map<int, std::map<int, std::set<int> > >::iterator itsite = fail_map.begin(); itsite != fail_map.end(); ++itsite) {
        int site = itsite -> first;
        std::vector<unsigned int> fmask(2, 0);
        std::map<int, std::set<int> >::iterator itslot;
        for (itslot = itsite -> second.begin(); itslot != itsite -> second.end(); ++itslot) {
            int slot = itslot -> first;
            std::vector<bool> fbus_used(4, false);
            int fbus = -1;
            std::vector<unsigned int> &regs = reg_info[slot];
            for (it2 = itslot -> second.begin(); it2 != itslot -> second.end(); ++it2) {
                int seg = *it2;
                int seg_fbus = -1;
                for (int ii = 0; ii < 4; ii++) {
                    if (regs[4] & (1 << ((ii * 8) + seg))) {
                        if (fbus < 0)
                            fbus = ii;
                        if (seg_fbus < 0)
                            seg_fbus = ii;
                        else if (seg_fbus != ii) {
                            fprintf(stdout, "site %d, slot %d, segment %d programmed for f%d and f%d\n", site, slot, seg, seg_fbus, ii);
                            status = false;
                        }
                    }
                }
            }
            if (fbus < 0) {
                fprintf(stdout, "site %d, slot %d, no fail bus found in fail matrix\n", site, slot);
                status = false;
            }
            else if (fbus_used[fbus]) {
                fprintf(stdout, "site %d, slot %d, fbus %d already used by another site\n", site, slot, fbus);
                status = false;
            }
            else {
                fbus_used[fbus] = true;
                if (fbus < 2)
                    fmask[fbus] |= (1 << slot);
            }
        }
        for (itslot = itsite -> second.begin(); itslot != itsite -> second.end(); ++itslot) {
            int slot = itslot -> first;
            int slot_mask = 1 << slot;
            if ((fmask[0] & slot_mask) || (fmask[1] & slot_mask)) {
                int offs = (fmask[0] & slot_mask) ? 0 : 2;
                if (slot_fmask[slot].size() < 4)
                    slot_fmask[slot].resize(4, 0);
                for (int ii = 0; ii < 2; ii++)
                    slot_fmask[slot][offs+ii] |= fmask[ii];
            }
        }
    }
    for (it2 = slots.begin(); it2 != slots.end(); ++it2) {
        int slot = *it2;
        if (slot_fmask.find(slot) != slot_fmask.end()) {                // fmask will be empty if only loopback is used (F2 or F3)
            std::vector<unsigned int> &regs = reg_info[*it2];
            for (int ii = 0; ii < 4; ii++) {
// fprintf(stdout, "            slot %d - F%d_MASK%d 0x%08X (0x%08X)\n", *it2, (ii >> 1) & 1, ii & 1, regs[ii], slot_fmask[*it2][ii]);
                if (regs[ii] != slot_fmask[*it2][ii]) {
                    fprintf(stdout, "slot %d - F%d_MASK%d 0x%08X (0x%08X)\n", *it2, (ii >> 1) & 1, ii & 1, regs[ii], slot_fmask[*it2][ii]);
                    status = false;
                }
            }
        }
    }
    return status;
}

static UTLProgramSection gx_dig_prog_sec, gx_test_group_sec;

static bool CheckFailInterconnect(int patsetup_id, bool gated_on = true)
{
    bool status = true;
    if (gx_dig_prog_sec.Valid() == false) {
        gx_dig_prog_sec.AllocId();
        gx_dig_prog_sec.AddAdditionalUsage();
        gx_dig_prog_sec.SetType(UTLProgramSection::PST_DigitalSetup);
    }
    gx_dig_prog_sec.SetIParam ("DigitalDomainId", patsetup_id);
    if (gx_test_group_sec.Valid() == false) {
        gx_test_group_sec.AllocId();
        gx_test_group_sec.AddAdditionalUsage();
        gx_test_group_sec.SetType(UTLProgramSection::PST_TestGroup);
        gx_test_group_sec.AddSubSection(gx_dig_prog_sec);
    }
    if (gated_on)
        UTL_GateModelDriverCalls(false);
    UTL_ProgramSectionPropertyEvent(UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, gx_dig_prog_sec.GetId());
    UTL_ProgramSectionPropertyEvent(UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, gx_test_group_sec.GetId());
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT, gx_test_group_sec.GetId(), true);

    UTLDigitalSetupSupport dig(patsetup_id);
    if (dig.Valid() == false)
        status = false;
    if (dig.HasHardwareMultisite()) {
        if (gx_test_fail_regs(dig.GetPins(), true) == false)		// by default, HWMS should be PerSiteFail mode
            status = false;
        PhxEventFolderMgr *eventMgr = PhxEventFolderMgr::Instance();
        if (eventMgr -> SetFolderFailType(PhxEventFolderMgr::GlobalFail) == false)	// switch to GlobalFail mode
            status = false;
        if (gx_test_fail_regs(dig.GetPins(), false) == false)
            status = false;
    }
    else if (gx_test_fail_regs(dig.GetPins(), false) == false)
        status = false;
    if (gated_on)
        UTL_GateModelDriverCalls(true);
    return status;
}

static void ClearFailInterconnect(bool gated_on = true)
{
    if (gated_on)
        UTL_GateModelDriverCalls(false);
    if (gx_test_group_sec.Valid())
        UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT, gx_test_group_sec.GetId(), true);
    if (gated_on)
        UTL_GateModelDriverCalls(true);
}

static bool CheckEventSetup(const PinML &pins, unsigned int res_expect)
{
    bool status = true;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        unsigned int res_value = reg.read(RESUME_CSR) & RESUME_CSR_MOON;
// fprintf(stdout, "Slot %d, Seg %d: RESUME_CSR 0x%08X (0x%08X)\n", (*it1).GetBoardSlot(), ((*it1).GetBoardChannel() / 64) + 1, res_value, res_expect);
        if (res_value != res_expect) {
            fprintf(stdout, "Slot %d, Seg %d: RESUME_CSR 0x%08X (0x%08X)\n", (*it1).GetBoardSlot(), ((*it1).GetBoardChannel() / 64) + 1, res_value, res_expect);
            status = false;
        }
    }
    return status;
}

// ***************************************************************************** 
// MTDTest2 test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MTDSetup1
// 	Namespace:		MTD
// 	Patterns:		MTD1.uno, 
// 	WaveformTables:		MTDT0, MTDT1, MTDT2, MTDT3


TEST(MTDTest2)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(MTDTest2)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MTDTest2)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MTDHWMSSite3", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 1, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                EV_Mcl &setup_mcl = patsetup -> GetMcl();
                setup_mcl.Execute();		// should cause timing callback to happen
                CHECK(gx_TestCompileInfoGoldFile(wfc) == true);
                CHECK(gx_TestTimingValidateGoldFile(wfc, patsetup) == true);
                gx_DumpFiles(wfc, patsetup);		// This is gated by DumpDebugDumps global variable
    
                CHECK(CheckFailInterconnect(wfc_id, true));

                GXModesCache *mode_cache = GXModesCache::instance();
                CHECK(mode_cache != NULL);
                if (mode_cache != NULL) {
                    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                    mode_cache -> resolveChanges(hwc);
                }
    		// Test GX::WFCompiler content
                CHECK(wfc -> GetNumPgids() == 64);
                for (pin = 0; pin < 64; pin++)
                    CHECK(wfc -> IsValidPgid(pin) == CheckValidPin(pin));
                CHECK(wfc -> GetNumberLJCSetups() == 0);
                for (pin = 0; pin < 64; pin++)
                    if (CheckValidPin(pin))
                        CHECK(wfc -> GetPinModeRow(pin) != NULL);
                    else
                        CHECK(wfc -> GetPinModeRow(pin) == NULL);
                CHECK(CheckLS("PG1", 0x1D2B, 0x4924, 0xAA, 0x9200, 0xECFC, 0x4BFF, ""));
                CHECK(CheckLS("PG2", 0x1D2B, 0x4924, 0xAA, 0x9200, 0xECFC, 0x4BFF, ""));
                CHECK(CheckLS("PG3", 0x1D2B, 0x4924, 0xAA, 0x9200, 0xECFC, 0x4BFF, ""));
                CHECK(CheckLS("PG4", 0x1D2B, 0x4924, 0xAA, 0x9200, 0xECFC, 0x4BFF, ""));
			// Check Dash setup
                CHECK(CheckDashSetup("DataPins", false));
    			// Test Pattern Select memory
                CHECK(CheckPatSelMem("PG1", 1, 1, 0, 0, 0));
                CHECK(CheckPatSelMem("PG2", 1, 1, 0, 0, 0));
                CHECK(CheckPatSelMem("PG3", 1, 1, 0, 0, 0));
                CHECK(CheckPatSelMem("PG4", 1, 1, 0, 0, 0));
                int nslice = wfc -> GetNumSlices();
                CHECK(nslice == 4);
                for (int sl = 0; sl < nslice; sl++) {
                    int start_pin = sl * 16;
                    GX::WFCompilerSlice *wfc_slice = wfc -> GetSlice(sl);
                    CHECK(wfc_slice != NULL);
                    if (wfc_slice != NULL) {
                        CHECK(wfc_slice -> GetID() == wfc -> GetID());
                        CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                        CHECK(wfc_slice -> GetSlice().GetDomainId() > 0);
                        CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                        CHECK(wfc_slice -> GetSliceIndex() == sl);
                        PinML slice_pins = wfc1.GetPins(wfc_slice -> GetSlice());
                        CHECK(CheckEventSetup(slice_pins, 0) == true);
                        for (pin = 0; pin < 64; pin++)
                            if ((pin >= (sl * 16)) && (pin < ((sl + 1) * 16)))
                                CHECK(wfc_slice -> IsValidPgid(pin) == CheckValidPin(pin));
                            else
                                CHECK(wfc_slice -> IsValidPgid(pin) == false);
                        for (pin = 0; pin < 64; pin++)
                            if (CheckValidPin(pin) && (pin >= (sl * 16)) && (pin < ((sl + 1) * 16)))
                                CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                            else
                                CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                        CHECK(wfc_slice -> GetParentName() != NULL);
                        if (wfc_slice -> GetParentName() != NULL)
                            CHECK(strcmp(wfc_slice -> GetParentName(), ExecSetupNames[setup_num]) == 0);
                        CHECK(wfc_slice -> GetNumGroups() == 4);		// 4 WFTRefs
                        for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                            const GX::WFCGroup *group = wfc_slice -> GetGroup(ii);
                            CHECK(group != NULL);
                            if (group != NULL) {
                                CHECK(group -> GetLocalExprId() >= 0);
                                CHECK(group -> GetPeriod() >= 5.0e-9);
                            }
                        }
                        std::vector<std::vector<int> > pin_wftags(64);
                        for (pin = start_pin; pin < (start_pin + 16); pin++) {
                            int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                            if (CheckValidPin(pin)) {
                                CHECK(nagroups >= 0);
                                for (ii = 0; ii < nagroups; ii++) {
                                    const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                                    if (agroup != NULL) {
                                        pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                        CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                        CHECK(agroup -> GetLSBits() != 0);
                                        CHECK(agroup -> GetClockMode() == false);
                                    }
                                }
                                CHECK(pin_wftags[pin].size() == 4);		// 4 WFTRefs
                            }
                            else
                                CHECK(nagroups == 0);
                        }
                        CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                        CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
        
                        GX::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                        CHECK(RA_slice != NULL);
                        if (RA_slice != NULL) {
                            const GX::ResAllocator *RA = RA_slice -> GetParent();
                            CHECK(RA != NULL);
                            if (RA != NULL) {
                                CHECK(RA -> GetNumWFCompilers() == 1);
                                CHECK(RA -> GetWFCompiler(0) == wfc);
                                CHECK(RA -> GetNumSlices() == 4);
                                CHECK(RA -> GetSlice(sl) == RA_slice);
                                CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RA_slice);
                            }
                            CHECK(RA_slice -> GetParentName() != NULL);
                            if (RA_slice -> GetParentName() != NULL)
                                CHECK(strcmp(RA_slice -> GetParentName(), "MTD2") == 0);
                            CHECK(RA_slice -> GetSliceIndex() == sl);
                            CHECK(RA_slice -> GetSlice().GetDomainId() > 0);
                            CHECK(RA_slice -> GetSlice().GetDataRatio() == 1);
                            CHECK(RA_slice -> GetNumPins() == (16 * (sl + 1)));
                            for (pin = start_pin; pin < (start_pin + 16); pin++) {
                                if (CheckValidPin(pin)) {
                                    CHECK(RA_slice -> ValidPin(pin) == true);
                                    CHECK(RA_slice -> GetMasterPin(pin) >= 0);
                                    if (RA_slice -> GetMasterPin(pin) == pin)
                                        CHECK(RA_slice -> GetMasterPinExpr(pin).Valid());
                                    const std::vector<int> &wftags = RA_slice -> GetLTSAs(wfc_slice -> GetWFCompilerId(), pin);
                                    for (ii = 0; ii < pin_wftags[pin].size(); ii++) {
                                        CHECK(RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, pin_wftags[pin][ii]) >= 0);
                                        CHECK(wftags.size() > pin_wftags[pin][ii]);
                                        if ((pin_wftags[pin][ii] >= 0) && (pin_wftags[pin][ii] < wftags.size()))
                                            CHECK(wftags[pin_wftags[pin][ii]] >= 0);
                                    }
                                    const std::vector<int> &pat_data = RA_slice -> GetPatternData(pin);
                                    vcount = CountValid(pat_data, 0, 7);
                                    CHECK(vcount > 0);
                                    }
                                else {
                                    CHECK(RA_slice -> ValidPin(pin) == false);
                                    CHECK(RA_slice -> GetMasterPin(pin) < 0);
                                }
                            }
                            const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                            vcount = CountValid(gts, 0, 63);
                            CHECK(vcount == 4);
                            const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                            vcount = CountValid(psel, 0, 255);
                            CHECK(vcount == 1);
                            const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                            CHECK(rpti.size() == 0);
                           
    			// Test Period memory
                            int ngroups = wfc_slice -> GetNumGroups();
                            for (int loop = 0; loop < 1; loop++) {
                                for (ii = 0; ii < ngroups; ii++) {
                                    const WFCGroup *group = wfc_slice -> GetGroup(ii);
                                    if (group != NULL) {
                                        UTLWFTNameSupport wftname = group -> GetWFTName();
                                        int lid = group -> GetLocalExprId();
                                        if ((lid >= 0) && wftname.Valid()) {
                                            int pltsa = RA_slice -> GetPeriodLTSA(wfc_slice -> GetWFCompilerId(), wftname);
                                            FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue(); 
                                            CHECK(CheckPeriod(slice_pins, pltsa, fval));
                                        }
                                    }
                                }
            			// Test Marker memory
                                for (pin = start_pin; pin < (start_pin + 16); pin++) {
                                    int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                                    for (int ag = 0; ag < nagroups; ag++) {
                                        const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                        if (agroup != NULL) {
                                            int wagid = agroup -> GetWFTAliasGroupId();
                                            CHECK(wagid >= 0);
                                            int lts = RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, wagid);
                                            CHECK(lts >= 0); 
                                            for (ii = 0; ii < GX::NMarkers; ii++) {
                                                int lid = agroup -> GetLocalExprId(GX::GX_Marker(ii));
                                                if (lid >= 0) {
                                                    FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                                    CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }                
                    }
                }
		// TestPins event is tested by reading the STB field in PSR_MODE_STB
                setup1.SetActivePins("PG2");
                bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
                CHECK(testpins_ev == true);
                CHECK(CheckCompEnable("PG1", false));
                CHECK(CheckCompEnable("PG2", true));
                CHECK(CheckCompEnable("PG3", false));
                CHECK(CheckCompEnable("PG4", false));
                setup1.SetActivePins("PG4");
                testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
                CHECK(testpins_ev == true);
                CHECK(CheckCompEnable("PG1", false));
                CHECK(CheckCompEnable("PG2", false));
                CHECK(CheckCompEnable("PG3", false));
                CHECK(CheckCompEnable("PG4", true));

                ClearFailInterconnect(true);
            }
        }
    }
    std::cout << "End   of TEST(MTDTest2)" << std::endl;
}

// ***************************************************************************** 
// HWMSTest1 test
// 	Adapterboard:		HWMSSite3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		HWMSSetup1
// 	Namespace:		HWMS
// 	Patterns:		HWMSFormats.uno
// 	WaveformTables:		HWMST0, HWMST1


TEST(HWMSTest1)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(HWMSTest1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(HWMSTest1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("HWMSSite3", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 0, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
        	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
    	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
        GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();		// should cause timing callback to happen
            CHECK(gx_TestCompileInfoGoldFile(wfc) == true);
            CHECK(gx_TestTimingValidateGoldFile(wfc, patsetup) == true);
            gx_DumpFiles(wfc, patsetup);		// This is gated by DumpDebugDumps global variable

            CHECK(CheckFailInterconnect(wfc_id, true));
            CHECK(CheckEventSetup(wfc1.GetPins(), 1) == true);

            GXModesCache *mode_cache = GXModesCache::instance();
            CHECK(mode_cache != NULL);
            if (mode_cache != NULL) {
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                mode_cache -> resolveChanges(hwc);
            }
        		// Test GX::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 64);
            for (pin = 0; pin < 64; pin++)
                CHECK(wfc -> IsValidPgid(pin) == CheckValidPin(pin));
                CHECK(wfc -> GetNumSlices() == 1);
                CHECK(wfc -> GetNumberLJCSetups() == 0);
                GX::WFCompilerSlice *wfc_slice = wfc -> GetSlice(0);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetID() == wfc -> GetID());
                    CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                    CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == 0);
                    for (pin = 0; pin < 64; pin++)
                        CHECK(wfc_slice -> IsValidPgid(pin) == CheckValidPin(pin));
                    for (pin = 0; pin < 64; pin++)
                        if (CheckValidPin(pin))
                            CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                        else
                            CHECK(wfc_slice -> GetMasterPin(pin) < 0);
                    CHECK(wfc_slice -> GetParentName() != NULL);
                    if (wfc_slice -> GetParentName() != NULL)
                        CHECK(strcmp(wfc_slice -> GetParentName(), ExecSetupNames[setup_num]) == 0);
                    CHECK(wfc_slice -> GetNumGroups() == 2);		// 2 WFTRefs 
                    for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                        const GX::WFCGroup *group = wfc_slice -> GetGroup(ii);
                        CHECK(group != NULL);
                        if (group != NULL) {
                            CHECK(group -> GetLocalExprId() >= 0);
                            CHECK(group -> GetPeriod() >= 5.0e-9);
                        }
                    }
                    std::vector<std::vector<int> > pin_wftags(64);
                    for (pin = 0; pin < 64; pin++) {
                        int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                        if (CheckValidPin(pin)) {
                            CHECK(nagroups >= 2);
                            for (ii = 0; ii < nagroups; ii++) {
                                const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                                if (agroup != NULL) {
                                    pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    CHECK(agroup -> GetLSBits() != 0);
                                    if (CheckForClock(UTL_GetPinMFromPgid(pin), "Clks"))
                                        CHECK(agroup -> GetClockMode() == true);
                                    else
                                        CHECK(agroup -> GetClockMode() == false);
                                }
                            }
                            CHECK(pin_wftags[pin].size() == 2);		// 2 WFTRefs
                        }
                        else
                            CHECK(nagroups == 0);
                    }
                    for (pin = 0; pin < 64; pin++)
                        if (CheckValidPin(pin))
                            CHECK(wfc -> GetPinModeRow(pin) != NULL);
                        else
                            CHECK(wfc -> GetPinModeRow(pin) == NULL);
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);
    
                    GX::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                    CHECK(RA_slice != NULL);
                    if (RA_slice != NULL) {
                        const GX::ResAllocator *RA = RA_slice -> GetParent();
                        CHECK(RA != NULL);
                        if (RA != NULL) {
                            CHECK(RA -> GetNumWFCompilers() == 1);
                            CHECK(RA -> GetWFCompiler(0) == wfc);
                            CHECK(RA -> GetNumSlices() == 1);
                            CHECK(RA -> GetSlice(0) == RA_slice);
                            CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RA_slice);
                        }
                        CHECK(RA_slice -> GetParentName() != NULL);
                        if (RA_slice -> GetParentName() != NULL)
                            CHECK(strcmp(RA_slice -> GetParentName(), "HWMS") == 0);
                        CHECK(RA_slice -> GetSliceIndex() == 0);
                        CHECK(RA_slice -> GetSlice().GetDomainId() == 0);
                        CHECK(RA_slice -> GetSlice().GetDataRatio() == 1);
                        CHECK(RA_slice -> GetNumPins() == 64);
                        for (pin = 0; pin < 64; pin++) {
                            if (CheckValidPin(pin)) {
                                CHECK(RA_slice -> ValidPin(pin) == true);
                                CHECK(RA_slice -> GetMasterPin(pin) >= 0);
                                if (RA_slice -> GetMasterPin(pin) == pin)
                                    CHECK(RA_slice -> GetMasterPinExpr(pin).Valid());
                                const std::vector<int> &wftags = RA_slice -> GetLTSAs(wfc_slice -> GetWFCompilerId(), pin);
                                for (ii = 0; ii < pin_wftags[pin].size(); ii++) {
                                    CHECK(RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, pin_wftags[pin][ii]) >= 0);
                                    CHECK(wftags.size() > pin_wftags[pin][ii]);
                                    if ((pin_wftags[pin][ii] >= 0) && (pin_wftags[pin][ii] < wftags.size()))
                                        CHECK(wftags[pin_wftags[pin][ii]] >= 0);
                                }
                                const std::vector<int> &pat_data = RA_slice -> GetPatternData(pin);
                                vcount = CountValid(pat_data, 0, 7);
                                CHECK(vcount > 0);
                            }
                            else {
                                CHECK(RA_slice -> ValidPin(pin) == false);
                                CHECK(RA_slice -> GetMasterPin(pin) < 0);
                            }
                        }
                        const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                        vcount = CountValid(gts, 0, 63);
                        CHECK(vcount == 2);
                        const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                        vcount = CountValid(psel, 0, 255);
                        CHECK(vcount == 1);
                        const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                        CHECK(rpti.size() == 0);
                           
                        CHECK(CheckLS("InPins1",  0x1D2A, 0x4924, 0xAB, 0x9200, 0xECFC, 0x4BFE, "Clks"));
                        CHECK(CheckLS("OutPins1", 0x1D2B, 0x4924, 0xAA, 0xD200, 0xECFC, 0x4BFF, "Clks"));
                        CHECK(CheckLS("InPins2",  0x1D2A, 0x4924, 0xAB, 0x9200, 0xECFC, 0x4BFE, "Clks"));
                        CHECK(CheckLS("OutPins2", 0x1D2B, 0x4924, 0xAA, 0xD200, 0xECFC, 0x4BFF, "Clks"));
                        CHECK(CheckLS("BidPins",  0x1D2B, 0x4924, 0xAA, 0x9200, 0xECFC, 0x4BFF, "Clks"));
                        CHECK(CheckLS("Clks",     0x1D2A, 0x4924, 0xAB, 0x9200, 0xECFC, 0x4BFE, "Clks"));
				// Check Dash setup
                        CHECK(CheckDashSetup("DataPins", false));
    			// Test Pattern Select memory
                        CHECK(CheckPatSelMem("SInPins", 1, 1, 0, 0, 0));
                        CHECK(CheckPatSelMem("InPins1-SInPins", 1, 1, 0, 0, 0));
                        CHECK(CheckPatSelMem("OutPins1", 1, 1, 0, 0, 0));
                        CHECK(CheckPatSelMem("InPins2", 1, 1, 0, 0, 0));
                        CHECK(CheckPatSelMem("SOutPins", 1, 1, 0, 0, 0));
                        CHECK(CheckPatSelMem("OutPins2-SOutPins", 1, 1, 0, 0, 0));
                        CHECK(CheckPatSelMem("BidPins", 1, 1, 0, 0, 0));
                        CHECK(CheckPatSelMem("Clks", 1, 1, 0, 0, 0));
        			// Test Period memory
                        int ngroups = wfc_slice -> GetNumGroups();
                        for (int loop = 0; loop < 3; loop++) {
                            for (ii = 0; ii < ngroups; ii++) {
                                const WFCGroup *group = wfc_slice -> GetGroup(ii);
                                if (group != NULL) {
                                    UTLWFTNameSupport wftname = group -> GetWFTName();
                                    int lid = group -> GetLocalExprId();
                                    if ((lid >= 0) && wftname.Valid()) {
                                        int pltsa = RA_slice -> GetPeriodLTSA(wfc_slice -> GetWFCompilerId(), wftname);
                                        FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue(); 
                                        CHECK(CheckPeriod("ChanA", pltsa, fval));
                                    }
                                }
                            }
            			// Test Marker memory
                            for (pin = 0; pin < 64; pin++) {
                                int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                                for (int ag = 0; ag < nagroups; ag++) {
                                    const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                                    if (agroup != NULL) {
                                        int wagid = agroup -> GetWFTAliasGroupId();
                                        CHECK(wagid >= 0);
                                        int lts = RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, wagid);
                                        CHECK(lts >= 0); 
                                        for (ii = 0; ii < GX::NMarkers; ii++) {
                                            int lid = agroup -> GetLocalExprId(GX::GX_Marker(ii));
                                            if (lid >= 0) {
                                                FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                                CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                            }
                                        }
                                    }
                                }
                            }
                            if (loop == 0) {			// Build a stored state
                                gx_ClearTiming(wfc1.GetPins());		// clear marker and period memory
                                CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_CREATE, setup_num + 10) == true);
                                CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_OPEN, setup_num + 10) == true);
                                setup_mcl.Execute();			// causes timing callback to happen
                                CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_CLOSE, setup_num + 10) == true);
                            }
                            else if (loop == 1) {			// Execute the stored state
                                gx_ClearTiming(wfc1.GetPins());		// clear marker and period memory
                                CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_EXECUTE, setup_num + 10) == true);
                            }
                            else if (loop == 2)			// Remove the stored state
                                CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_DELETE, setup_num + 10) == true);
                        }
                    }                
                }
        		// TestPins event is tested by reading the STB field in PSR_MODE_STB
                setup1.SetActivePins("OutPins2");
                bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
                CHECK(testpins_ev == true);
                CHECK(CheckCompEnable("InPins1", false));
                CHECK(CheckCompEnable("OutPins1", false));
                CHECK(CheckCompEnable("InPins2", false));
                CHECK(CheckCompEnable("OutPins2", true));
                CHECK(CheckCompEnable("BidPins", false));
                setup1.SetActivePins("BidPins");
                testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
                CHECK(testpins_ev == true);
                CHECK(CheckCompEnable("InPins1", false));
                CHECK(CheckCompEnable("OutPins1", false));
                CHECK(CheckCompEnable("InPins2", false));
                CHECK(CheckCompEnable("OutPins2", false));
                CHECK(CheckCompEnable("BidPins", true));

                ClearFailInterconnect(true);
            }
        }
    }
    std::cout << "End   of TEST(HWMSTest1)" << std::endl;
}

// ***************************************************************************** 
// MPSG24Test test
// 	Adapterboard:		MSPG24
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG24Setup
// 	Namespace:		NSM24
// 	Patterns:		PATM24.uno, 
// 	WaveformTables:		WFTM24


TEST(MPSG24Test)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MPSG24Test)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MPSG24Test)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 2, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                int mspgids[] = { 0, 1, 0, 1, 0, 1 };
                CHECK(CheckMSPG("M24Pins", mspgids, sizeof(mspgids)/sizeof(int)) == true);
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    const std::set<LTXC::Core::Resource> &site_gr = wfc -> GetPerSiteMSPGGroups(*s1);
                    CHECK(site_gr.size() == 1);
                }
            }
        }
    }
    std::cout << "End   of TEST(MPSG24Test)" << std::endl;
}

// ***************************************************************************** 
// MPSG24MPTest test
// 	Adapterboard:		MSPG24
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG24MPSetup
// 	Namespace:		NSM24MP
// 	Patterns:		PATM24MP.uno, 
// 	WaveformTables:		WFTM24


TEST(MPSG24MPTest)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MPSG24MPTest)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MPSG24MPTest)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 5, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                int mspgids1[] = { 1, 4, 1, 4, 1, 4 };		// port 0
                int mspgids2[] = { 0, 3, 0, 3, 0, 3 };		// BG pins
                int mspgids3[] = { 2, 5, 2, 5, 2, 5 };		// port 1
                CHECK(CheckMSPG("PG1a", mspgids1, sizeof(mspgids1)/sizeof(int)) == true);
                CHECK(CheckMSPG("PG1b", mspgids2, sizeof(mspgids2)/sizeof(int)) == true);
                CHECK(CheckMSPG("PG2a", mspgids3, sizeof(mspgids3)/sizeof(int)) == true);
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    const std::set<LTXC::Core::Resource> &site_gr = wfc -> GetPerSiteMSPGGroups(*s1);
                    CHECK(site_gr.size() == 2);
                }
            }
        }
    }
    std::cout << "End   of TEST(MPSG24MPTest)" << std::endl;
}

// ***************************************************************************** 
// ***************************************************************************** 
// MPSG16Test test
// 	Adapterboard:		MSPG16
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG16Setup
// 	Namespace:		NSM16
// 	Patterns:		PATM16.uno, 
// 	WaveformTables:		WFTM16


TEST(MPSG16Test)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MPSG16Test)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MPSG16Test)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 3, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                int mspgids[] = { 0, 1, 0, 1, 0, 1, 2, 3, 2, 3, 2, 3 };
                CHECK(CheckMSPG("M16Pins", mspgids, sizeof(mspgids)/sizeof(int)) == true);
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    const std::set<LTXC::Core::Resource> &site_gr = wfc -> GetPerSiteMSPGGroups(*s1);
                    CHECK(site_gr.size() == 1);
                }
            }
        }
    }
    std::cout << "End   of TEST(MPSG16Test)" << std::endl;
}

// ***************************************************************************** 
// ***************************************************************************** 
// MPSG8Test test
// 	Adapterboard:		MSPG8
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG8Setup
// 	Namespace:		NSM8
// 	Patterns:		PATM8.uno, 
// 	WaveformTables:		WFTM8


TEST(MPSG8Test)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MPSG8Test)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MPSG8Test)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG8", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 4, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                int mspgids[] = { 0, 1, 0, 1, 0, 1, 2, 3, 2, 3, 2, 3, 4, 5, 4, 5, 4, 5, 6, 7, 6, 7, 6, 7 };
                CHECK(CheckMSPG("M8Pins", mspgids, sizeof(mspgids)/sizeof(int)) == true);
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    const std::set<LTXC::Core::Resource> &site_gr = wfc -> GetPerSiteMSPGGroups(*s1);
                    CHECK(site_gr.size() == 1);
                }
            }
        }
    }
    std::cout << "End   of TEST(MPSG8Test)" << std::endl;
}

// ***************************************************************************** 
// MPSG16TestOR test
// 	Adapterboard:		MSPG16
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG16Setup
// 	Namespace:		NSM16
// 	Patterns:		PATM16.uno, 
// 	WaveformTables:		WFTM16


TEST(MPSG16TestOR)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MPSG16TestOR)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MPSG16TestOR)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG16", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        OpVar override = OpVar::Find("GXMSPGOR");
        if (override.Valid() == false)
            override = OpVar::Create("GXMSPGOR");
        override.SetContent(StringS("17.0"));
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 3, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());

        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        unsigned int wfc_id = patsetup -> GetDigitalId();
        GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
        GX::WFCompiler *wfc_old = WCM -> GetWFCompiler(wfc_id, false);
        if (wfc_old != NULL)
            delete wfc_old;
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
                int mspgids[] = { 0, 1, 0, 1, 0, 1, 2, 3, 2, 3, 2, 3 };
                CHECK(CheckMSPG("M16Pins", mspgids, sizeof(mspgids)/sizeof(int)) == true);
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    const std::set<LTXC::Core::Resource> &site_gr = wfc -> GetPerSiteMSPGGroups(*s1);
                    CHECK(site_gr.size() == 1);
                }
            }
        }
        override.SetContent(StringS("23.0"));
    }
    std::cout << "End   of TEST(MPSG16TestOR)" << std::endl;
}

// ***************************************************************************** 

TEST(DestructorTest)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(DestructorTest)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(DestructorTest)" << std::endl;
    GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
    int ii;
    for (ii = 0; ii < (sizeof(ExecSetupNames)/sizeof(ExecSetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id, false);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                delete wfc;
                CHECK(WCM -> GetWFCompiler(wfc_id, false) == NULL);
            }
        }
    }
    GX::ResAllocatorManager *RAM = GX::ResAllocatorManager::instance();
    CHECK(RAM != NULL);
    int num_ra = RAM -> GetNumResourceAllocators();
    CHECK(num_ra > 0);
    for (ii = 0; ii < num_ra; ii++)
        CHECK(RAM -> GetResourceAllocator(ii, false) == NULL);
    std::cout << "End   of TEST(DestructorTest)" << std::endl;
}

// ***************************************************************************** 
// MTDTest1Err1 test
//      Adapterboard:           MTDSite3Err1
//      AliasMaps:              LTXC_DigMap
//      Waveforms:              LTXC_Formats
//      PatternSetup:           MTDSetup1
//      Namespace:              MTD
//      Patterns:               MTD1.uno, 
//      WaveformTables:         MTDT0, MTDT1, MTDT2, MTDT3

TEST(MTDTest1Err1)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(MTDTest1Err1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MTDTest1Err1)" << std::endl;
		// This should show MTD slice pin error
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MTDSite3Err1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        int setup_num = 1, ii, pin, vcount;
        const char *setup_name = "MTDSetup1";
        UTL::PatternSetup usetup(setup_name);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(setup_name);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(setup_name);
            CHECK(setup1.Valid());
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            }
        }
    }
    std::cout << "End   of TEST(MTDTest1Err1)" << std::endl;
}

// ***************************************************************************** 
// MTD_HWMSTest1Err1 test
//      Adapterboard:           MTDHWMSSite3Err1
//      AliasMaps:              LTXC_DigMap
//      Waveforms:              LTXC_Formats
//      PatternSetup:           MTDSetup2
//      Namespace:              MTD
//      Patterns:               MTD1.uno, 
//      WaveformTables:         MTDT0, MTDT1, MTDT2, MTDT3

TEST(MTD_HWMSTest1Err1)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(MTD_HWMSTest1Err1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MTD_HWMSTest1Err1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MTDHWMSSite3Err1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        int setup_num = 1, ii, pin, vcount;
        const char *setup_name = "MTDSetup2";
        UTL::PatternSetup usetup(setup_name);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(setup_name);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(setup_name);
            CHECK(setup1.Valid());
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            }
        }
    }
    std::cout << "End   of TEST(MTD_HWMSTest1Err1)" << std::endl;
}

// ***************************************************************************** 
// MTD_HWMSTest1Err2 test
//      Adapterboard:           MTDHWMSSite3Err2
//      AliasMaps:              LTXC_DigMap
//      Waveforms:              LTXC_Formats
//      PatternSetup:           MTDSetup2
//      Namespace:              MTD
//      Patterns:               MTD1.uno, 
//      WaveformTables:         MTDT0, MTDT1, MTDT2, MTDT3

TEST(MTD_HWMSTest1Err2)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(MTD_HWMSTest1Err2)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MTD_HWMSTest1Err2)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MTDHWMSSite3Err2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        int setup_num = 1, ii, pin, vcount;
        const char *setup_name = "MTDSetup2";
        UTL::PatternSetup usetup(setup_name);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(setup_name);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(setup_name);
            CHECK(setup1.Valid());
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            }
        }
    }
    std::cout << "End   of TEST(MTD_HWMSTest1Err2)" << std::endl;
}

// ***************************************************************************** 
// HWMSTestErr1 test
// 	Adapterboard:		HWMSSite3Err1
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		HWMSSetup1
// 	Namespace:		HWMS
// 	Patterns:		HWMSFormats.uno
// 	WaveformTables:		HWMST0, HWMST1


TEST(HWMSTestErr1)
{
	// This will check HWMS per site uniqueness per segment
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(HWMSTestErr1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(HWMSTestErr1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("HWMSSite3Err1", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 0, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
    	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
    	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            }
        }
    }
    std::cout << "End   of TEST(HWMSTestErr1)" << std::endl;
}

// ***************************************************************************** 
// HWMSTestErr2 test
// 	Adapterboard:		HWMSSite3Err2
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		HWMSSetup1
// 	Namespace:		HWMS
// 	Patterns:		HWMSFormats.uno
// 	WaveformTables:		HWMST0, HWMST1


TEST(HWMSTestErr2)
{
	// This will check usage of 2 or less global lines per slot
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(HWMSTestErr2)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(HWMSTestErr2)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("HWMSSite3Err2", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 0, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
    	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
    	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            }
        }
    }
    std::cout << "End   of TEST(HWMSTestErr2)" << std::endl;
}

// ***************************************************************************** 
// MPSG24TestErr1 test
// 	Adapterboard:		MSPG24Err
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG24Setup
// 	Namespace:		NSM24
// 	Patterns:		PATM24.uno, 
// 	WaveformTables:		WFTM24


TEST(MPSG24TestErr1)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MPSG24TestErr1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MPSG24TestErr1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG24Err", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 2, ii, pin, vcount;
        UTL::PatternSetup usetup(ExecSetupNames[setup_num]);
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(ExecSetupNames[setup_num]);
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1(ExecSetupNames[setup_num]);
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            }
        }
    }
    std::cout << "End   of TEST(MPSG24TestErr1)" << std::endl;
}
// ***************************************************************************** 
// MSPG24TestNoErr test
// 	Adapterboard:		MSPG24Err
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG24Setup_2
// 	Namespace:		NSM24_2
// 	Patterns:		PATM24_2.uno, 
// 	WaveformTables:		WFTM24
// This test was added for SPR181806 to have coverage for the case when MSPG pins are not same as Patten PinList and MSPG pins don't violate the
// single site per 8-channel MSPG rule so this test should run successfully with no error.

TEST(MSPG24TestNoErr)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MSPG24TestNoErr)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MSPG24TestNoErr)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG24Err", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int setup_num = 2, ii, pin, vcount;
        UTL::PatternSetup usetup("MSPG24Setup_2");
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("MSPG24Setup_2");
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1("MSPG24Setup_2");
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            }
        }
    }
    std::cout << "End   of TEST(MSPG24TestNoErr)" << std::endl;
}

// ***************************************************************************** 
// MPSG24TestErr2 test
// 	Adapterboard:		MSPG24
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MSPG24MPErrSetup
// 	Namespace:		NSM24Err2
// 	Patterns:		PATM24MP.uno, PATM24MPErr.uno
// 	WaveformTables:		WFTM24


TEST(MPSG24TestErr2)
{
    if (EnaGroup2 == false) {
        std::cout << std::endl << "Skipping of TEST(MPSG24TestErr2)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MPSG24TestErr2)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("MSPG24", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        EV_CURTP -> SetSSFlag(FALSE);
        int ii, pin, vcount;
        UTL::PatternSetup usetup("MSPG24MPErrSetup");
        CHECK(usetup.Valid());
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol("MSPG24MPErrSetup");
        if (patsetup != NULL)
            ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
        unsigned int wfc_id = usetup.GetIdentifier();
        UTLWFCompilerSupport wfc1(wfc_id);
        CHECK(wfc1.Valid() && (patsetup != NULL));
        if (wfc1.Valid()) {
            UTL::PatternSetup setup1("MSPG24MPErrSetup");
            CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
            GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
            GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            }
        }
    }
    std::cout << "End   of TEST(MPSG24TestErr2)" << std::endl;
}

// ***************************************************************************** 

bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("MTDHWMSSite3", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        int ii;
        for (ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
            EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
            if (setup != NULL)
                setup -> ClearPatterns();		// causes PatternTranslate to happen
        }
    	SetUnitTestCheckAdvisory(true);
    }

    return true;
}

bool PresetupPattern()
{
    {

        CompilePatterns("GX_WFCompiler.una", "GX", "-subr");

        EVM_PinModes::InitializeEnum();
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("GX_WFCompiler.una", PresetupPattern, SetupForTests);



