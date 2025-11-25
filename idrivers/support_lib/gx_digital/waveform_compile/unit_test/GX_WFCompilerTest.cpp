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
#include "UTL_GenBurstExec.h"
#include "UnisonDriver.h"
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
    "MSDSetup1",
    "DIGSetup1",
    "DIGSetup2",
    "StressSetup1",
    "StressSetup2",
    "MTDSetup1",
    "CTSetup1",
    "CTSetup2",
    "CTSetup3",
    "CTSetup4",
    "CompSetup1",
    "ClockStressSetup1",
    "ClockStressSetup2",
    "IncUpdateSetup1",
    "IncUpdateSetup2",
    "IOValidateSetup1",
    "MTDSetupErr",	// This one should always be the last one
};
static bool EnaGroup1 = true;
static bool EnaGroup1Neg = true;

	// Note: Setting the DebugDumps variables off will bring the GCOV coverage down. Only remove it is needed for some reason.
const bool DumpTranslationTables = true; 	// Set this to true and recompile to dump translation tables.
const bool DumpDebugDumps = true; 		// Set this to true and recompile to dump WFCompiler and ResourceAllocator DebugDumps


// *****************************************************************************

static int FindGXHardwareType()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    int num_hwt = RM -> GetHardwareTypeNum();
    for (int ii = 0; ii < num_hwt; ii++) {
         const char *hwt_name = RM -> GetHardwareTypeName(ii);
         if ((hwt_name != NULL) && ((strcmp(hwt_name, UTL_PHX_HWTYPE_GX1) == 0) ||
                                    (strcmp(hwt_name, UTL_PHX_HWTYPE_GX1_256) == 0) ||
                                    (strcmp(hwt_name, UTL_PHX_HWTYPE_GX1_SPEARLET) == 0)))
             return ii;
    }
    return -1;
}

// *****************************************************************************
// This routine will break the application world if we let it get out of the
// unit test environment. If you are doing SUT, EUT, or HUT work you are welcome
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

bool gx_TestCompileInfoGoldFile(GX::WFCompiler *wfc, int which = 0)
{
    static bool runningOnValgrind(RUNNING_ON_VALGRIND || getenv("DO_VALGRIND"));
    bool status = false;
    UTLWFCompilerSupport wfc1 = (wfc != NULL) ? wfc -> GetGenericCompiler() : UTLWFCompilerSupport();
    const char *ext = "compile_info";
    if (wfc1.Valid() && (ext != NULL)) {
	char buff[4096];
	char buff1[4096];
        FILE *save_stdout = stdout;
		// CompileInfo report
        if (which > 0)
            snprintf(buff, sizeof(buff), "%s_%d.%s", (const char *)wfc1.GetParentName(), which, ext);
        else
            snprintf(buff, sizeof(buff), "%s.%s", (const char *)wfc1.GetParentName(), ext);
        FILE *fp = fopen(buff, "w");
        if (fp != NULL) {
            stdout = fp;		// redirect stdout
	    wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT);
            stdout = save_stdout;	// restore stdout
            fclose(fp);
            status = true;
            if (runningOnValgrind == false) {
                snprintf(buff1, sizeof(buff1), "diff -q %s.gold %s", buff, buff);
                if (system(buff1) != 0)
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
unsigned int DRVR_MODE_WE = DRVR_MODE_SLEW_WE | DRVR_MODE_LEV_WE | DRVR_MODE_SS_CAL_ENA_WE;

static bool CheckForClock(const UTL::PinM &pinm, const UTL::PinML &clock_pins)
{
    return (clock_pins >= pinm) ? true : false;
}

static bool CheckLS(const UTL::PinML &pins, unsigned int tg_mode_drv, unsigned int tg_mode_stb, unsigned int psr_mode_stb, unsigned int tg_pefmt, unsigned int drvr_mode, const UTL::PinML &clock_pins, int site_mask = 0xFFFF)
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
        unsigned int drvr_mode_val = reg.read(DRVR_MODE) & ~( DRVR_MODE_SS_CAL_ENA_WE  | DRVR_MODE_SS_CAL_ENA /*this bit should be ignored*/);
        bool local_status = true;
        if (tg_mode_drv_val != ((tg_mode_drv | clock_bit) & ~TG_MODE_DRV_ALL_WE))
            local_status = false;
        if (tg_mode_stb_val != (tg_mode_stb & ~TG_MODE_STB_ALL_WE))
            local_status = false;
        if (psr_mode_stb_val != (psr_mode_stb & ~PSR_MODE_STB_ALL_WE))
            local_status = false;
        if (tg_pefmt_val != (tg_pefmt & ~TG_PEFMT_ALL_WE))
            local_status = false;
        if (drvr_mode_val != (drvr_mode & ~DRVR_MODE_WE))
            local_status = false;
        if (local_status == false) {
            status = false;
            fprintf(stdout, "Pin %4s, Channel %4d: TG_MODE_DRV = 0x%08X (0x%08X), TG_MODE_STB = 0x%08X (0x%08X), PSR_MODE_STB = 0x%08x (0x%08x), TG_PEFMT = 0x%08X (0x%08X), DRVR_MODE = 0x%08X (0x%08X)\n",
                (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetInstance(), tg_mode_drv_val, (tg_mode_drv | clock_bit) & ~TG_MODE_DRV_ALL_WE,
                tg_mode_stb_val, tg_mode_stb & ~TG_MODE_STB_ALL_WE, psr_mode_stb_val, psr_mode_stb & ~PSR_MODE_STB_ALL_WE,
                tg_pefmt_val, tg_pefmt & ~TG_PEFMT_ALL_WE, drvr_mode_val, drvr_mode & ~DRVR_MODE_WE);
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

static bool Check_TGMODE_TG_PEFMT_ForSite(const UTL::PinML &pins, bool psr_mode_stb_masked, bool tgfmt_hold, int site_mask = 0xFFFF)
{
    SitesContext site_cxt(LOADED_SITES_TYPE);           // will cause LoadedSites to be enforced for the duration of this scope
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned expected_psr_mode_stb = psr_mode_stb_masked ? PSR_MODE_STB_MASK : 0;
    unsigned expected_tgfmt_hold = tgfmt_hold ? TG_PEFMT_HOLD : 0;
    bool status = true;

    if (site_mask == 0) {
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
            for (utl_IPinMLIter it1 = ipins.Begin(*siter); !it1.End(); ++it1) {
                reg.setResource((*it1).GetTesterBusResourceItem());
                unsigned int psr_mode_stb_val = reg.read(PSR_MODE_STB);
                unsigned int tgfmt_val = reg.read(TG_PEFMT);
                fprintf(stdout, "Check_TGMODE_TG_PEFMT_ForSite() : Pin %8s, Resource %4d, Site %d : PSR_MODE_STB = %d, TG_PEFMT = %d\n", (const char *)((*it1).GetPinName()), (*it1).GetTesterBusResourceItem().getRsrcNum(), (*it1).GetSite(), psr_mode_stb_val & PSR_MODE_STB_MASK, (tgfmt_val & TG_PEFMT_HOLD) != 0);
            }
        }
    }

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
        if ((site_mask & (0x1 << (*siter))) == 0) {
            continue;
        }
        for (utl_IPinMLIter it1 = ipins.Begin(*siter); !it1.End(); ++it1) {
            reg.setResource((*it1).GetTesterBusResourceItem());
            unsigned int psr_mode_stb_val = reg.read(PSR_MODE_STB);
            if ((psr_mode_stb_val & PSR_MODE_STB_MASK) != expected_psr_mode_stb) {
                status = false;
                fprintf(stdout, "Check_TGMODE_TG_PEFMT_ForSite(FAIL PSR_MODE_STB): Pin %8s, Resource %4d, Site %d : PSR_MODE_STB = 0x%08x, expected_psr_mode_stb = 0x%08x\n", (const char *)((*it1).GetPinName()), (*it1).GetTesterBusResourceItem().getRsrcNum(), (*it1).GetSite(), psr_mode_stb_val & PSR_MODE_STB_MASK, expected_psr_mode_stb);
            }
            unsigned int tgfmt_val = reg.read(TG_PEFMT);
            if ((tgfmt_val & TG_PEFMT_HOLD) != expected_tgfmt_hold) {
                status = false;
                fprintf(stdout, "Check_TGMODE_TG_PEFMT_ForSite(FAIL TG_PEFMT): Pin %8s, Resource %4d, Site %d : TG_PEFMT = 0x%08x, expected_tgfmt_hold = 0x%08x\n", (const char *)((*it1).GetPinName()), (*it1).GetTesterBusResourceItem().getRsrcNum(), (*it1).GetSite(), tgfmt_val & TG_PEFMT_HOLD, expected_tgfmt_hold);
            }
        }
    }
    return status;
}

// *****************************************************************************

static void DIGITAL_SetCompareMode(const PinML &pins, DIGITAL_CMP_MODE cmode)
{
    static UTL_PROPERTY_MANAGER *PMan = NULL;;
    if (PMan == NULL)
        PMan = UTL_DRIVER_MANAGER::GetDriverManager() -> GetPropertyManager(DIGITAL_NAME);
    if (PMan != NULL) {
        DigitalCmpModeM1D cmp_mode(pins.GetNumPins(), cmode);
        PMan->WriteProperty(DIGITAL_PR_CMPMODE, pins, cmp_mode);
    }
}

// *****************************************************************************
static void DIGITAL_SetVih(const PinML &pins, FloatM1D value)
{
    static UTL_PROPERTY_MANAGER *PMan = NULL;;
    if (PMan == NULL)
        PMan = UTL_DRIVER_MANAGER::GetDriverManager() -> GetPropertyManager(DIGITAL_NAME);
    if (PMan != NULL) {
        PMan->WriteProperty(DIGITAL_PR_VIH, pins, value);
    }
}

// *****************************************************************************

static bool CheckRPTIMem(const UTL::PinML &pins, const std::map<unsigned int, int> &rpti)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    bool status = true;
    std::map<unsigned int, int>::const_iterator it2;
    std::vector<int> locs;
    for (it2 = rpti.begin(); it2 != rpti.end(); ++it2)
        if (it2 -> second >= 0)
            locs.push_back(it2 -> second);
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
	reg.setResource((*it1).GetTesterBusResourceItem());
        for (int loc = 0; loc < locs.size(); loc++) {
            reg.write(RPTI_MEM_P, locs[loc]);
            unsigned int val = reg.read(RPTI_MEM);
            it2 = rpti.find(val);
            if (it2 == rpti.end()) {
                status = false;
                fprintf(stdout, "Channel %4d: RPTI_MEM Loc %4d = 0x%08X but not found in RPTI locations\n", (*it1).GetInstance(), locs[loc], val);
            }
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
                    fprintf(stdout, "Slot %2d, Channel %3d, Site %d: LTS %2d, Marker %d = 0x%08X (0x%08X)\n", (*it1).GetBoardSlot(), (*it1).GetBoardChannel(), (*it1).GetSite(), *it2, marker, val, expect);
                }
            }
            else if ((val & 0x40000000) == 0) {
                status = false;
                fprintf(stdout, "Slot %2d, Channel %3d, Site %d: LTS %2d, Marker %d should be masked (0x%08X)\n", (*it1).GetBoardSlot(), (*it1).GetBoardChannel(), (*it1).GetSite(), *it2, marker, val);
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
        const std::set<int> timesets = GX::ResAllocatorManager::GetTimesets(lts);
        for (std::set<int>::const_iterator it2 = timesets.begin(); it2 != timesets.end(); ++it2) {
           reg.write(TG_PERIOD_P, *it2);
           unsigned int val = reg.read(TG_PERIOD);
           unsigned int expect = fval[(*it1).GetSite()] / GX::ResAllocatorManager::GetMarkerLSB();
// cout << "Slot " << (*it1).GetBoardSlot() << ", Channel " << (*it1).GetBoardChannel() << ", TS " << *it2 << ": fval = " << fval << ", site = " << (*it1).GetSite() << ", val = " << val << ", expect = " << expect << endl;
           if ((val < (expect - 1)) || (val > (expect + 1))) {
               status = false;
               double val_fl = val * GX::ResAllocatorManager::GetMarkerLSB();
               double exp_fl = fval[(*it1).GetSite()];
               cout << "Pin " << setw(4) << pins[(*it1).GetPinIndex()].GetName() << ", Site " << setw(2) << (*it1).GetSite() << ", Slot " << setw(2) << (*it1).GetBoardSlot();
               cout << ", Channel " << setw(3) << (*it1).GetBoardChannel() << ": PLTS " << setw(2) << *it2 << ", Period " << val << " - " << fixed << setprecision(3) << val_fl * 1e9;
               cout << "ns (" << expect << " - " << fixed << setprecision(3) << exp_fl * 1e9 << "ns)" << endl;
//               fprintf(stdout, "Pin %s, site %5d, Slot %4d, Channel %d: PLTS %2d, Period = 0x%08X - %fns (0x%08X - %fns)\n", (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetSite(), (*it1).GetBoardSlot(), (*it1).GetBoardChannel(), *it2, val, val_fl * 1e9, expect, exp_fl * 1e9);
           }
        }
    }
    return status;
}

// *****************************************************************************

static int gx_GetRatioRegValue(int ratio)
{
    switch(ratio) {
        case 64:        return 6;
        case 32:        return 5;
        case 16:        return 4;
        case 8:         return 3;
        case 4:         return 2;
        case 2:         return 1;
        default:
                        return 0;
    }
}

static bool CheckLJC(GX::WFCompiler &wfc)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    int nsetups = wfc.GetNumberLJCSetups();
    std::set<int> slots;
    std::vector<int> slice_index, clock_num;
    FloatM overall;
    std::vector<PinML> pins;
    std::vector<FloatM> ratios;
    const std::vector<std::vector<LTXC::Core::Resource> > &all_gx = GX::ResAllocatorManager::GetAllGXResources();
    bool status = true;
    for (int ii = 0; ii < nsetups; ii++) {
        if (wfc.GetLJCSetup(ii, slots, slice_index, clock_num, overall, pins, ratios)) {
            if (overall.GetDataConfig() != SV_SCALAR_S) {
                status = false;
                fprintf(stdout, "LJC Overall period is multisite! %s\n", (const char *)overall.GetText());
                continue;
            }
			// Test overall period
            int64_t ivalue = static_cast<int64_t>(((1.0/overall.GetScalarValue()) + (0.5/262144.0)) * 262144.0);
            for (std::set<int>::iterator it1 = slots.begin(); it1 != slots.end(); ++it1) {
                int slot = *it1;
                if ((slot >= 0) && (slot < all_gx.size()) && (all_gx[slot].size() > 1)) {
                    reg.setResource(all_gx[slot][1]);
                    reg.write(DDSINST,  DDSINST_INST_WE | (0x14 << DDSINST_INST_OFFSET) | (1 << DDSINST_RW_OFFSET));
                    unsigned int ddsL = reg.read(DDSDAT0);
                    unsigned int ddsH = reg.read(DDSDAT1);
                    if ((ddsL != (ivalue & 0xFFFFFFFF)) || ((ddsH & 0xFFFF) != ((ivalue >> 32) & 0xFFFF))) {
                        status = false;
                        fprintf(stdout, "Slot %d, LJC Overall period %X%08X (%lX)\n", slot, ddsH, ddsL, ivalue);
                    }
                }
                else {
                    status = false;
                    fprintf(stdout, "LJC setup %d, Board %d not valid\n", ii, slot);
                }
            }
			// Test ratio settings
            int nclks = slice_index.size();
            if ((clock_num.size() == nclks) && (pins.size() == nclks) && (ratios.size() == nclks)) {
                for (int ci = 0; ci < nclks; ci++) {
                    if ((pins[ci] != UTL_VOID) && (ratios[ci] != UTL_VOID)) {
                        if (overall.GetDataConfig() != SV_SCALAR_S) {
                            status = false;
                            fprintf(stdout, "LJC Ratio %d is multisite! %s\n", ci, (const char *)ratios[ci].GetText());
                            continue;
                        }
                        int expect_ratio = static_cast<int>(ratios[ci].GetScalarValue() + 0.5);
                        int expect = gx_GetRatioRegValue(expect_ratio);
                        utl_IPinML ipins = UTL_GetInternalPinML(pins[ci]);
                        for (utl_IPinMLIter it2 = ipins.Begin(); !it2.End(); ++it2) {
                            int slot = (*it2).GetBoardSlot();
                            if (slots.find(slot) == slots.end())
                                continue;
                            reg.setResource((*it2).GetTesterBusResourceItem());
                            unsigned int tg_mode = reg.read(TG_MODE_DRV);
                            int ratio = (tg_mode & TG_MODE_DRV_LJCDIV) >> TG_MODE_DRV_LJCDIV_OFFSET;
                            if (ratio != expect) {
                                status = false;
                                fprintf(stdout, "Channel %3d - LJC Ratio %d (%d - %d): pin %s, site %d\n", (*it2).GetInstance(), ratio, expect, expect_ratio, (const char *)pins[ci].GetName(), (*it2).GetSite());
                            }
                        }
                    }
                }
            }
            else {
                status = false;
                fprintf(stdout, "LJC for setup %d: nclks %d, sizes %ld, %ld, %ld\n", ii, nclks, clock_num.size(), pins.size(), ratios.size());
            }
        }
        else
            status = false;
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
        if (slot_fmask.find(slot) != slot_fmask.end()) {		// fmask will be empty if only loopback is used (F2 or F3)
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

// *****************************************************************************
// MSDTest test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_MSDMap
// 	Waveforms:		LTXC_Formats and Events
// 	PatternSetup:		MSDSetup1
// 	Namespace:		MSDI
// 	Patterns:		MSDFormats.uno, MSDSend.uno
// 	WaveformTables:		MSDT0, MSDT1, MSDT2, MSDT3

extern void gx_SetKAPTestEnable(bool ena);			// defined in GX_ResourceAllocator.cpp
extern unsigned int gx_GetKAPTestErrors(bool reset);		// defined in GX_ResourceAllocator.cpp

TEST(MSDTest)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(MSDTest)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MSDTest)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 0, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL) {
        EV_CURTP -> SetActiveDigital(patsetup);
        patsetup -> RegisterPatSetup();
        ((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    }
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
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
            setup_mcl.Execute();			// causes timing callback to happen
            CHECK(gx_TestCompileInfoGoldFile(wfc) == true);
            CHECK(gx_TestTimingValidateGoldFile(wfc, patsetup) == true);
	    gx_DumpFiles(wfc, patsetup);		// This is gated by DumpDebugDumps global variable

            CHECK(CheckFailInterconnect(wfc_id, true) == true);

            GXModesCache *mode_cache = GXModesCache::instance();
            CHECK(mode_cache != NULL);
            if (mode_cache != NULL) {
                GXModesCache::ConstResourceItemList itemList;
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                CHECK_EQUAL(mode_cache -> levelsModeOK(itemList), false);
                mode_cache -> resolveChanges(hwc);
            }
		// Test GX::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 64);
            for (pin = 0; pin < 64; pin++)
                CHECK(wfc -> IsValidPgid(pin) == CheckValidPin(pin));
            CHECK(wfc -> GetNumSlices() == 1);
            CHECK(wfc -> GetNumberLJCSetups() == 2);
            CHECK(CheckLJC(*wfc) == true);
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
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                CHECK(wfc_slice -> GetNumGroups() == 7);		// 6 WFTRefs plus - WFTRef
                for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                    const GX::WFCGroup *group = wfc_slice -> GetGroup(ii);
                    CHECK(group != NULL);
                    if ((group != NULL) && (group -> IsPeriodDash() == false)) {
                        CHECK(group -> GetLocalExprId() >= 0);
                        CHECK(group -> GetPeriod() >= 5.0e-9);
                    }
                }
                std::vector<std::vector<int> > pin_wftags(64);
                for (pin = 0; pin < 64; pin++) {
                    int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                    if (CheckValidPin(pin)) {
                        CHECK(nagroups >= 4);
                        for (ii = 0; ii < nagroups; ii++) {
                            const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                if (agroup -> IsPeriodDash() == false)
                                    CHECK(agroup -> GetLSBits() != 0);
                                if (CheckForClock(UTL_GetPinMFromPgid(pin), "CLKPins"))
                                    CHECK(agroup -> GetClockMode() == true);
                                else
                                    CHECK(agroup -> GetClockMode() == false);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 7);		// 6 WFTRefs plus - WFTRef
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
                        CHECK(strcmp(RA_slice -> GetParentName(), "MSDI") == 0);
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
                    CHECK(vcount == 5);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 4);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 2);
			// Test RPTI memory
                    CHECK(CheckRPTIMem("ChanA", rpti));
			// Test PinMode registers
                    CHECK(CheckLS(    "ChanA",  0x1D2A, 0x4924, 0xAA, 0x9200, 0x1F, "CLKPins"));
                    CHECK(CheckLS(    "ChanB",  0x1D2A, 0x4924, 0xAA, 0x9200, 0x1F, "CLKPins"));
                    CHECK(CheckLS(    "ChanC",  0x1D2A, 0x4924, 0xAA, 0x9200, 0x1C, "CLKPins"));
                    CHECK(CheckLS(    "ChanD",  0x1D2B, 0x4924, 0xAA, 0x9200, 0x14, "CLKPins"));
                    CHECK(CheckLS(     "P008",  0x116A, 0x4924, 0xAB, 0x9200, 0x1D, "CLKPins"));		// LJC Ratio 1
                    CHECK(CheckLS(     "P022",  0x1B6A, 0x4924, 0xAB, 0x9200, 0x1D, "CLKPins"));		// LJC Ratio 32
                    CHECK(CheckLS(     "P038",  0x136A, 0x4924, 0xAB, 0x9200, 0x1D, "CLKPins"));		// LJC Ratio 2
                    CHECK(CheckLS(     "P052",  0x156A, 0x4924, 0xAB, 0x9200, 0x1D, "CLKPins", 0x2));	// LJC Ratio 4, Site 1
                    CHECK(CheckLS(     "P052",  0x116A, 0x4924, 0xAB, 0x9200, 0x1D, "CLKPins", 0xC));	// LJC Ratio 1 on Sites 2 & 3
                    CHECK(CheckLS( "HighSpeed",  0x1D2A, 0x4924, 0xAA, 0x9200, 0x1D, "CLKPins"));
			// Test dash register setup
                    CHECK(CheckDashSetup("PG1a+PG2a+CLKPins", true));
                    CHECK(CheckDashSetup("DataPins-PG1a-PG2a-CLKPins", false));
			// Test Pattern Select memory
                    CHECK(CheckPatSelMem("PG1a", 4, 2, 2, 0, 0));
                    CHECK(CheckPatSelMem("PG1b", 4, 2, 2, 0, 0));
                    CHECK(CheckPatSelMem("PG2a", 4, 2, 0, 2, 0));
                    CHECK(CheckPatSelMem("PG2b", 4, 2, 0, 2, 0));
                    CHECK(CheckPatSelMem("PG3", 4, 2, 2, 0, 0));
                    CHECK(CheckPatSelMem("PG4", 4, 4, 0, 0, 0));
			// Test Period memory
                    int ngroups = wfc_slice -> GetNumGroups();
                    CHECK(gx_GetKAPTestErrors(true) == 0);
                    Sites save_sites = ActiveSites;
                    UTL_GateModelDriverCalls(false);
                    for (int loop = 0; loop < 5; loop++) {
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

			// This test is different than the rest so we can check that everything works in the full
			// system. It has a test that forces the sites down during SS generation and proves that
			// once the sites are re-enabled, the stored state execution is correct for all sites.
                        switch(loop) {
                            case 0: {                   // Build a stored state
                                    EV_CURTP -> SetSSFlag(TRUE);
                                    gx_ClearTiming(wfc1.GetPins());             // clear marker and period memory
                                    patsetup -> LoadTiming();
                                }
                                break;
                            case 3:
                                    RunTime.SetActiveSites(save_sites);
                            case 1: {                   // Execute the stored state
                                    gx_ClearTiming(wfc1.GetPins());             // clear marker and period memory
                                    patsetup -> LoadTiming();
                                }
                                break;
                            case 2: {                   // Reduce sites to 1 for building stored state
                                    EV_CURTP -> SetSSFlag(FALSE);
                                    patsetup -> LoadTiming();
                                    gx_ClearTiming(wfc1.GetPins());             // clear marker and period memory
                                    EV_CURTP -> SetSSFlag(TRUE);
                                    RunTime.SetActiveSites(SITE_2);
                                    patsetup -> LoadTiming();
                                }
                                break;
                            default:                    // Remove the stored state
                                EV_CURTP -> SetSSFlag(FALSE);
                                patsetup -> LoadTiming();
                                break;
                        }
                    }
                    UTL_GateModelDriverCalls(true);
					// Test KAP timeset update protection
                    gx_SetKAPTestEnable(true);
                    UTL_DRIVER_MANAGER::SetExtendedValidation(true);
                    UTL_BurstManager::instance() -> SetActive(wfc_id);
                    UTLBurstExecSupport::SetActiveKAP("MSDKap1");
                    UTLBurstExecSupport::ActivateBurst("MSDFormats", "Dummy1", 40, false);
                    gx_GetKAPTestErrors(true);
                    setup_mcl.Execute();
                    unsigned int nerrors = gx_GetKAPTestErrors(false);
                    CHECK(nerrors == 93);
                    UTL_DRIVER_MANAGER::SetExtendedValidation(false);
                    gx_SetKAPTestEnable(false);

			// Test RPTI Modify
				// Change a repeat
                    RA_slice -> ModifyRPTI(0, 1400000, 1300000-2);
                    CHECK(RA_slice -> GetRPTIAddr().size() == 2);
                    CHECK(CheckRPTIMem("ChanA", RA_slice -> GetRPTIAddr()));
				// Add a repeat
                    RA_slice -> ModifyRPTI(0, 1500000, 0);
                    CHECK(RA_slice -> GetRPTIAddr().size() == 3);
                    CHECK(CheckRPTIMem("ChanA", RA_slice -> GetRPTIAddr()));
				// Remove a repeat
                    RA_slice -> ModifyRPTI(0, 0, 1400000);
                    CHECK(RA_slice -> GetRPTIAddr().size() == 2);
                    CHECK(CheckRPTIMem("ChanA", RA_slice -> GetRPTIAddr()));
                }
            }
		// TestPins event is tested by reading the STB field in PSR_MODE_STB
            setup1.SetActivePins("NRZPins");
	    bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("NRZPins-LJClks", true));
            CHECK(CheckCompEnable("CLK1Pins-LJClks", false));
            CHECK(CheckCompEnable("CLK2Pins-LJClks", false));
            CHECK(CheckCompEnable("LJClks", false));
            setup1.SetActivePins("CLK1Pins");
	    testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("NRZPins-LJClks", false));
            CHECK(CheckCompEnable("CLK1Pins-LJClks", true));
            CHECK(CheckCompEnable("CLK2Pins-LJClks", false));
            CHECK(CheckCompEnable("LJClks", false));

	    CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);
            CHECK(CheckCompEnable("ChanA", true));
            CHECK(CheckCompEnable("ChanB", true));
            CHECK(CheckCompEnable("ChanC", true));
            CHECK(CheckCompEnable("ChanD", true));
            CHECK(CheckCompEnable("LJClks", false));

            EVM_PinModes *pin_modes = patsetup -> GetPinModesControl();
		// Do negative tests on LJC
            if (pin_modes != NULL) {
                pin_modes -> SetRowCell(4, EV_PM_BUSPIN, "LJClks-P052");
                pin_modes -> SetRowCell(0, EV_PM_BUSPIN, "ChanA+P052");
                pin_modes -> SetRowCell(1, EV_PM_BUSPIN, "ChanB-P009");
                pin_modes -> SetRowCell(4, EV_PM_BUSPIN, "LJClks+P009-P052");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(1, EV_PM_BUSPIN, "ChanB-P013-P009");
                pin_modes -> SetRowCell(4, EV_PM_BUSPIN, "LJClks+P013-P052");
                pin_modes -> SetRowCell(1, EV_PM_BUSPIN, "ChanB-P013");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_BUSPIN, "ChanA");		// Restore
                pin_modes -> SetRowCell(4, EV_PM_BUSPIN, "LJClks");
                pin_modes -> SetRowCell(1, EV_PM_BUSPIN, "ChanB");
            }

            ClearFailInterconnect();
	}
    }
    std::cout << "End   of TEST(MSDTest)" << std::endl;
}

// *****************************************************************************
// DIGTest1 test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats and Events
// 	PatternSetup:		DigSetup1
// 	Namespace:		DIG
// 	Patterns:		DIGFormats.uno, DIGScan1.uno DIGScan2.uno
// 	WaveformTables:		DIGT0, DIGT1


TEST(DIGTest1)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(DIGTest1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(DIGTest1)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 1, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep();                 // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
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
            setup_mcl.Execute();                // should cause timing callback to happen
            CHECK(gx_TestCompileInfoGoldFile(wfc) == true);
            CHECK(gx_TestTimingValidateGoldFile(wfc, patsetup) == true);
            gx_DumpFiles(wfc, patsetup);                // This is gated by DumpDebugDumps global variable

            GXModesCache *mode_cache = GXModesCache::instance();
            CHECK(mode_cache != NULL);
            if (mode_cache != NULL) {
                Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                mode_cache -> resolveChanges(hwc);
            }
                // Test GX::WFCompiler content
            CHECK(CheckFailInterconnect(wfc_id, true) == true);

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
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                CHECK(wfc_slice -> GetNumGroups() == 3);                // 3 WFTRefs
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
                        CHECK(nagroups >= 4);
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
                        CHECK(pin_wftags[pin].size() == 3);             // 3 WFTRefs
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
                        CHECK(strcmp(RA_slice -> GetParentName(), "DIG") == 0);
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
                    CHECK(vcount == 3);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 2);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);

                    CHECK(CheckLS("InPins1",  0x1D2A, 0x4924, 0xAB, 0x9200, 0x1D, "Clks"));
                    CHECK(CheckLS("OutPins1", 0x1D2B, 0x4924, 0xAA, 0xD200, 0x1D, "Clks"));
                    CHECK(CheckLS("InPins2",  0x1D2A, 0x4924, 0xAB, 0x9200, 0x1D, "Clks"));
                    CHECK(CheckLS("OutPins2", 0x1D2B, 0x4924, 0xAA, 0xD200, 0x1D, "Clks"));
                    CHECK(CheckLS("BidPins",  0x1D2B, 0x4924, 0xAA, 0x9200, 0x1D, "Clks"));
                    CHECK(CheckLS("FastPins", 0x1D2B, 0x4924, 0xAA, 0xD200, 0x1F, "Clks"));
                    CHECK(CheckLS("Clks",     0x1D2A, 0x4924, 0xAB, 0x9200, 0x1F, "Clks"));
			// Test dash register setup
                    CHECK(CheckDashSetup("DataPins", false));
                        // Test Pattern Select memory
                    CHECK(CheckPatSelMem("SInPins", 2, 1, 1, 0, 0));
                    CHECK(CheckPatSelMem("InPins1-SInPins", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("OutPins1", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("InPins2", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("SOutPins", 2, 1, 0, 0, 1));
                    CHECK(CheckPatSelMem("OutPins2-SOutPins", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("BidPins", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("Clks", 2, 2, 0, 0, 0));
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
                        if (loop == 0) {                        // Build a stored state
                            gx_ClearTiming(wfc1.GetPins());             // clear marker and period memory
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_CREATE, setup_num + 10) == true);
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_OPEN, setup_num + 10) == true);
                            setup_mcl.Execute();                        // causes timing callback to happen
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_CLOSE, setup_num + 10) == true);
                        }
                        else if (loop == 1) {                   // Execute the stored state
                            gx_ClearTiming(wfc1.GetPins());             // clear marker and period memory
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_EXECUTE, setup_num + 10) == true);
                        }
                        else if (loop == 2)                     // Remove the stored state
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

            // Start of SyncToActiveSite() testing
            UTL_GateModelDriverCalls(false); // Needed for SetActivePins() calls below
            Sites SaveSites = ActiveSites; // Save the active sites before changing it
            GX::ResAllocatorManager::ReportPatSetup(0, wfc_id);
            UTLWFCompilerSupport wfcomp(wfc_id);
            UTL::PinML wfcpins = wfcomp.GetPins();
            UTL::PinML wfc_enable_pins("OutPins12+OutPins22+BidPins");
            UTL::PinML bids_pins("BidPins");
            UTL::PinML pins_12_13_14_15("P012+P013+P014+P015");
            UTL::PinML pins_00_01_12_15("P000+P001+P012+P015");
            UTL::PinML pins_12_15("P012+P015");
            UTL::PinML pins_13_14("P013+P014");
            UTL::PinML pins_16_17_22_23("P016+P017+P022+P023");
            UTL::PinML pins_16_22("P016+P022");

            // Verify each site individually
            for (SiteIter sIter = SaveSites.Begin(); !sIter.End(); ++sIter) {
                RunTime.SetActiveSites(*sIter);
                WCM->ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT);
                // Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0);  // Dump all resource information
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          wfc_enable_pins, (*sIter != SITE_1), (*sIter != SITE_1), 0x2));     // Enable/Mask for site 1 pins: wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          wfc_enable_pins, (*sIter != SITE_2), (*sIter != SITE_2), 0x4));     // Enable/Mask for site 2 pins: wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          wfc_enable_pins, (*sIter != SITE_3), (*sIter != SITE_3), 0x8));     // Enable/Mask for site 3 pins: wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - wfc_enable_pins,               true, (*sIter != SITE_1), 0x2));     // Mask for site 1 for pins: wfcpins - wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - wfc_enable_pins,               true, (*sIter != SITE_2), 0x4));     // Mask for site 2 for pins: wfcpins - wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - wfc_enable_pins,               true, (*sIter != SITE_3), 0x8));     // Mask for site 3 for pins: wfcpins - wfc_enable_pins
                WCM->SyncToActiveSites(); // Sync to currently active site
                // Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0);  // Dump all resource information
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          wfc_enable_pins, (*sIter != SITE_1), (*sIter != SITE_1), 0x2));     // Enable/Mask for site 1 pins: wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          wfc_enable_pins, (*sIter != SITE_2), (*sIter != SITE_2), 0x4));     // Enable/Mask for site 2 pins: wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          wfc_enable_pins, (*sIter != SITE_3), (*sIter != SITE_3), 0x8));     // Enable/Mask for site 3 pins: wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - wfc_enable_pins,               true, (*sIter != SITE_1), 0x2));     // Mask for site 1 for pins: wfcpins - wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - wfc_enable_pins,               true, (*sIter != SITE_2), 0x4));     // Mask for site 2 for pins: wfcpins - wfc_enable_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - wfc_enable_pins,               true, (*sIter != SITE_3), 0x8));     // Mask for site 3 for pins: wfcpins - wfc_enable_pins
            }
            // Verify with all loaded sites enabled
            RunTime.SetActiveSites(SaveSites); //  Restore the active sites
            WCM->ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT);
            // Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0);  // Dump all resource information
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          wfc_enable_pins, false, false, 0xE));     // Enable for site 1, 2, 3 pins: wfc_enable_pins
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - wfc_enable_pins,  true, false, 0xE));     // Mask for site 1, 2, 3 for pins: wfcpins - wfc_enable_pins

            WCM->ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT);
            setup1.SetActivePins(bids_pins);
            WCM->SyncToActiveSites();
            // Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0);  // Dump all resource information
            // Verify each site individually
            for (SiteIter sIter = SaveSites.Begin(); !sIter.End(); ++sIter) {
                RunTime.SetActiveSites(*sIter);
                WCM->SyncToActiveSites();
                // Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0);  // Dump all resource information
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          bids_pins, (*sIter != SITE_1), (*sIter != SITE_1), 0x2));     // Enable/Mask for site 1 pins: bids_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          bids_pins, (*sIter != SITE_2), (*sIter != SITE_2), 0x4));     // Enable/Mask for site 2 pins: bids_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(          bids_pins, (*sIter != SITE_3), (*sIter != SITE_3), 0x8));     // Enable/Mask for site 3 pins: bids_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - bids_pins,               true, (*sIter != SITE_1), 0x2));     // Mask for site 1 for pins: wfcpins - bids_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - bids_pins,               true, (*sIter != SITE_2), 0x4));     // Mask for site 2 for pins: wfcpins - bids_pins
                CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - bids_pins,               true, (*sIter != SITE_3), 0x8));     // Mask for site 3 for pins: wfcpins - bids_pins
            }
            // Verify with all loaded sites enabled
            RunTime.SetActiveSites(SaveSites); //  Restore the active sites
            WCM->SyncToActiveSites();
            // Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0);  // Dump all resource information
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          bids_pins, false, false, 0xE));     // Enable for site 1, 2, 3 pins: bids_pins
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - bids_pins,  true, false, 0xE));     // Mask for site 1, 2, 3 for pins: wfcpins - bids_pins

            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            // Test1 - All sites active
            setup1.SetActivePins(pins_12_13_14_15); // Note: Only pins 12, 13, 14 and 15 should be enabled
            // Check_TGMODE_TG_PEFMT_ForSite(pins, false, false, 0);  // Dump all resource information
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_13_14_15, false, false, 0xE));     // Enable for site 1, 2, 3 for pins: pins_12_13_14_15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_13_14_15,  true, false, 0xE));     // Mask   for site 1, 2, 3 for pins: wfcpins - pins_12_13_14_15

            // Do unique exception for Site 1 only
            RunTime.SetActiveSites(SITE_1);
            setup1.SetActivePins(pins_00_01_12_15); // Note: Only Pin12 and Pin15 should become enabled. Pin00 and Pin01 should remain marked (as pure input pins).
            // Before SyncToActiveSites, validate only Site 1 got updated, leaving Site 2, 3 alone with their enables still set
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_15,       false, false, 0xE));     // Enable for site 1 pins: pins_12_15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14,        true, false, 0x2));     //  Active Site 1         got updated for pins_13_14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14,       false, false, 0x4));     // Disable Site 2 did not got updated for pins_13_14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14,       false, false, 0x8));     // Disable Site 3 did not got updated for pins_13_14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_13_14_15,  true, false, 0xE));     // Rest of the pins are still masked across sites 1, 2, 3
            // Do SyncToActiveSites and validate disabled sites are updated correctly, masking Site 2, 3 having no pins enabled any more
            WCM->SyncToActiveSites();
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_15, false, false, 0x2));     // Enable for site 1 pins: pins_12_15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_15,  true,  true, 0xC));     // Mask for site 2, 3 for pins: pins_12_15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_15,  true, false, 0x2));     // Mask for site 1, without HOLD
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_15,  true,  true, 0xC));     // Mask for site 2, 3 for pins: wfcpins - pins_12_15

            // Do unique exception for Site 2 only
            RunTime.SetActiveSites(SITE_2);
            setup1.SetActivePins(pins_13_14); // Note: Only Pin13 and Pin14 should become enabled.
            WCM->SyncToActiveSites();
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14, false, false, 0x4));     // Enable for site 2 pins: pins_13_14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14,  true,  true, 0xA));     // Mask for site 1, 3 for pins: pins_13_14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_13_14,  true, false, 0x4));     // Mask for site 2, without HOLD for pins: wfcpins - pins_13_14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_13_14,  true,  true, 0xA));     // Mask for site 1, 3 for rest of the pins: wfcpins - pins_13_14
            // Add exception for compare mode change for Site 2 only
            DIGITAL_SetCompareMode(pins_16_17_22_23, DIGITAL_CMP_MODE_PATTERN); // Add Pins 16, 17, 22 and 23 to enable
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14 + pins_16_17_22_23, false, false, 0x4));     // Enable for site 2    for pins: pins_13_14 + pins_16_17_22_23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14 + pins_16_17_22_23,  true,  true, 0xA));     // Mask   for site 1, 3 for pins: pins_13_14 + pins_16_17_22_23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_13_14 - pins_16_17_22_23,  true, false, 0x4));     // Mask   for site 2,   without HOLD for rest of the pins: wfcpins - pins_13_14 - pins_16_17_22_23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_13_14 - pins_16_17_22_23,  true,  true, 0xA));     // Mask   for site 1, 3 with    HOLD for rest of the pins: wfcpins - pins_13_14 - pins_16_17_22_23
            DIGITAL_SetCompareMode(pins_16_22, DIGITAL_CMP_MODE_MASK); // Remove Pins 16 and 22 from enable, leaving 17 and 23 still enabled (along with 13 and 14)
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14 + pins_16_17_22_23 - pins_16_22, false, false, 0x4));     //  Enable for site 2    pins: 13, 14, 17 and 23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14 + pins_16_17_22_23 - pins_16_22,  true,  true, 0xA));     // Disable for site 1, 3 pins: 13, 14, 17 and 23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_13_14 - pins_16_17_22_23 + pins_16_22,  true, false, 0x4));     // Disable for site 2    without HOLD for rest of the pins: wfcpins - pins_13_14_17_23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_13_14 - pins_16_17_22_23 + pins_16_22,  true,  true, 0xA));     // Disable for site 1, 3 with    HOLD for rest of the pins: wfcpins - pins_13_14_17_23

            // Do unique exception for Site 3 only
            RunTime.SetActiveSites(SITE_3);
            setup1.SetActivePins(pins_12_13_14_15); // Note: Only pins 12, 13, 14 and 15 should be enabled
            WCM->SyncToActiveSites();
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_13_14_15, false, false, 0x8));     //  Enable for site 3    pins: 12, 13, 14 and 15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_13_14_15,  true,  true, 0x6));     // Disable for site 1, 2 pins: 12, 13, 14 and 15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_13_14_15,  true, false, 0x8));     // Disable for site 3    without HOLD for rest of the pins: wfcpins - pins_12_13_14_15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_13_14_15,  true,  true, 0x6));     // Disable for site 1, 2 with    HOLD for rest of the pins: wfcpins - pins_12_13_14_15
            DIGITAL_SetCompareMode(pins_12_15, DIGITAL_CMP_MODE_MASK); // Remove Pins 12 and 15 from enable, leaving 13 and 14 still enabled
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_13_14_15 - pins_12_15, false, false, 0x8));     //  Enable for site 3    pins: 13 and 14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_13_14_15 - pins_12_15,  true,  true, 0x6));     // Disable for site 1, 2 pins: 13 and 14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_13_14_15 + pins_12_15,  true, false, 0x8));     // Disable for site 3    without HOLD for rest of the pins: wfcpins - pins_13_14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_13_14_15 + pins_12_15,  true,  true, 0x6));     // Disable for site 1, 2 with    HOLD for rest of the pins: wfcpins - pins_13_14

            // Enable all 3 sites and check each sties compare enable / mask are restored to that of when they were disabled
            RunTime.SetActiveSites(SaveSites); //  Restore the active sites
            WCM->SyncToActiveSites();
            // CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins, false, false, 0));
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_15,                                       false, false, 0x2));     // Site 1  enabled pins: 12, 15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_13_14       + pins_16_17_22_23 - pins_16_22, false, false, 0x4));     // Site 2  enabled pins: 13, 14, 17, 23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(          pins_12_13_14_15 - pins_12_15,                    false, false, 0x8));     // Site 3  enabled pins: 13, 14
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_15,                                        true, false, 0x2));     // Site 1 disabled pins: wfcpins - pins_12_15
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_13_14       - pins_16_17_22_23 + pins_16_22,  true, false, 0x4));     // Site 2 disabled pins: wfcpins - pins_13_14_17_23
            CHECK(Check_TGMODE_TG_PEFMT_ForSite(wfcpins - pins_12_13_14_15 + pins_12_15,                     true, false, 0x8));     // Site 3 disabled pins: wfcpins - pins_13_14
            // End of SyncToActiveSite() testing

	    CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);
            CHECK(CheckCompEnable("InPins1", false));
            CHECK(CheckCompEnable("OutPins1", true));
            CHECK(CheckCompEnable("InPins2", false));
            CHECK(CheckCompEnable("OutPins2", true));
            CHECK(CheckCompEnable("BidPins", true));
            CHECK(CheckCompEnable("Clks", false));


            // Instrument Mode negative testing
            GXModesCache* modesCache = GXModesCache::instance();
            if (modesCache != NULL) {
                GXModesCache::ConstResourceItemList itemList;
                CHECK_EQUAL(modesCache -> levelsModeOK(itemList), false);
                // should be errors since the levels are set to 3.0V while FastEdge maxes out at 2.6V
                CHECK_EQUAL(itemList.size(), 21);
            }
            DIGITAL_SetVih("FastPins", FloatM1D(4, 2.5));
            if (modesCache != NULL) {
                GXModesCache::ConstResourceItemList itemList;
                CHECK_EQUAL(modesCache -> levelsModeOK(itemList), false);
                CHECK_EQUAL(itemList.size(), 9);
                // FastPins OK now, within voltage range
            }
            UTL_GateModelDriverCalls(true);
            ClearFailInterconnect();
        }
    }
    std::cout << "End   of TEST(DIGTest1)" << std::endl;
}

// *****************************************************************************
// DIGTest2 test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats and Events
// 	PatternSetup:		DigSetup2
// 	Namespace:		DIG
// 	Patterns:		DIGFormats.uno, DIGSend.uno
// 	WaveformTables:		DIGT0b, DIGT1


TEST(DIGTest2)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(DIGTest2)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(DIGTest2)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 2, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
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

            CHECK(CheckFailInterconnect(wfc_id, true) == true);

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
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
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
                        CHECK(nagroups >= 4);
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
                        CHECK(RA -> GetNumWFCompilers() == 2);
                        CHECK(RA -> GetWFCompiler(1) == wfc);
                        CHECK(RA -> GetNumSlices() == 1);
                        CHECK(RA -> GetSlice(0) == RA_slice);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RA_slice);
                    }
                    CHECK(RA_slice -> GetParentName() != NULL);
                    if (RA_slice -> GetParentName() != NULL)
                        CHECK(strcmp(RA_slice -> GetParentName(), "DIG") == 0);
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
                    CHECK(vcount == 3);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 6);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);

                    CHECK(CheckLS("InPins1",  0x1D2A, 0x4924, 0xAB, 0x9200, 0x1D, "Clks"));
                    CHECK(CheckLS("OutPins1", 0x1D2E, 0x4924, 0xAA, 0xD200, 0x1D, "Clks"));
                    CHECK(CheckLS("InPins2",  0x1D2A, 0x4924, 0xAB, 0x9200, 0x14, "Clks"));
                    CHECK(CheckLS("OutPins2", 0x1D2B, 0x4924, 0xAA, 0xD200, 0x1D, "Clks"));
                    CHECK(CheckLS("BidPins",  0x1D2E, 0x4924, 0xAA, 0x9200, 0x1D, "Clks"));
                    CHECK(CheckLS("Clks - P063",     0x1D2A, 0x4924, 0xAB, 0x9200, 0x1F, "Clks"));
                    CHECK(CheckLS("P063",     0x1D2A, 0x4924, 0xAB, 0x9200, 0x1D, "Clks"));
			// Test dash register setup
                    CHECK(CheckDashSetup("DataPins", false));
			// Test Pattern Select memory
                    CHECK(CheckPatSelMem("SInPins", 2, 1, 1, 0, 0));
                    CHECK(CheckPatSelMem("InPins1-SInPins", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("OutPins1", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("InPins2", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("SOutPins", 2, 1, 0, 0, 1));
                    CHECK(CheckPatSelMem("OutPins2-SOutPins", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("BidPins", 2, 2, 0, 0, 0));
                    CHECK(CheckPatSelMem("Clks", 2, 2, 0, 0, 0));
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
		// Check incremental edit of PinModes
            EVM_PinModes *pin_modes = patsetup -> GetPinModesControl();
            if (pin_modes != NULL) {
                pin_modes -> DeleteRow(2);
                pin_modes -> SetRowCell(0, EV_PM_BUSPIN, "InPins1+InPins2");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);	// It tracks change instead of error since it crates a fault
	        CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
	        CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                CHECK(CheckLS("InPins1",  0x1D2A, 0x4924, 0xAB, 0x9200, 0x1D, "Clks"));
                CHECK(CheckLS("OutPins1", 0x1D2E, 0x4924, 0xAA, 0xD200, 0x1D, "Clks"));
                CHECK(CheckLS("InPins2",  0x1D2A, 0x4924, 0xAB, 0x9200, 0x14, "Clks"));
                CHECK(CheckLS("OutPins2", 0x1D2B, 0x4924, 0xAA, 0xD200, 0x1D, "Clks"));
                CHECK(CheckLS("BidPins",  0x1D2E, 0x4924, 0xAA, 0x9200, 0x1D, "Clks"));
                CHECK(CheckLS("Clks - P063",     0x1D2A, 0x4924, 0xAB, 0x9200, 0x1F, "Clks"));
                CHECK(CheckLS("P063",     0x1D2A, 0x4924, 0xAB, 0x9200, 0x1D, "Clks"));
            }
            ClearFailInterconnect();
	}
    }
    std::cout << "End   of TEST(DIGTest2)" << std::endl;
}

// *****************************************************************************
// StressTest1 test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		StressSetup1
// 	Namespace:		Stress
// 	Patterns:		Stress1.uno, Stress2.uno
// 	WaveformTables:		StressT0, StressT1, StressT2, StressT3, StressT4, StressT5, StressT6, StressT7, StressT8


TEST(StressTest1)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(StressTest1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(StressTest1)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 3, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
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

            CHECK(CheckFailInterconnect(wfc_id, true) == true);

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
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                CHECK(wfc_slice -> GetNumGroups() == 9);		// 9 WFTRefs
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
                        CHECK(nagroups >= 4);
                        for (ii = 0; ii < nagroups; ii++) {
                            const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                CHECK(agroup -> GetLSBits() != 0);
                                if (CheckForClock(UTL_GetPinMFromPgid(pin), UTL_VOID))
                                    CHECK(agroup -> GetClockMode() == true);
                                else
                                    CHECK(agroup -> GetClockMode() == false);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 18);		// 9 WFTRefs * 2 AliasGroups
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
                        CHECK(strcmp(RA_slice -> GetParentName(), "Stress") == 0);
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
                    CHECK(vcount == 64);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 256);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 1024);

                    CHECK(CheckLS("AllPins", 0x1D2A, 0x4924, 0xAA, 0x9200, 0x1D, UTL_VOID));
			// Test dash register setup
                    CHECK(CheckDashSetup("DataPins", false));
			// Test Pattern Select memory
                    CHECK(CheckPatSelMem("ChanA+ChanC", 256, 256, 0, 0, 0));
                    CHECK(CheckPatSelMem("P001+P003+P005+P007+P009+P011+P029+P031+P035", 256, 8, 120, 128, 0));
                    CHECK(CheckPatSelMem("P013+P015+P017+P019+P021+P023+P025+P027", 256, 8, 248, 0, 0));
                    CHECK(CheckPatSelMem("P037+P039+P041+P043+P045+P047+P049+P051", 256, 8, 248, 0, 0));
                    CHECK(CheckPatSelMem("P053+P055+P057+P059+P061+P063", 256, 8, 248, 0, 0));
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
            setup1.SetActivePins("PG4");
	    bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", true));
            setup1.SetActivePins("PG2");
	    testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            ClearFailInterconnect();
	}
    }
    std::cout << "End   of TEST(StressTest1)" << std::endl;
}

// *****************************************************************************
// StressTest2 test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		StressSetup2
// 	Namespace:		Stress
// 	Patterns:		Stress1.uno, Stress3.uno
// 	WaveformTables:		StressT0, StressT1, StressT2, StressT3, StressT4, StressT5, StressT6, StressT7, StressT9


TEST(StressTest2)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(StressTest2)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(StressTest2)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 4, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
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

            CHECK(CheckFailInterconnect(wfc_id, true) == true);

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
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                CHECK(wfc_slice -> GetNumGroups() == 9);		// 9 WFTRefs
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
                        CHECK(nagroups >= 4);
                        for (ii = 0; ii < nagroups; ii++) {
                            const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                CHECK(agroup -> GetLSBits() != 0);
                                if (CheckForClock(UTL_GetPinMFromPgid(pin), UTL_VOID))
                                    CHECK(agroup -> GetClockMode() == true);
                                else
                                    CHECK(agroup -> GetClockMode() == false);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 18);		// 9 WFTRefs * 2 AliasGroups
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
                        CHECK(RA -> GetNumWFCompilers() == 2);
                        CHECK(RA -> GetWFCompiler(1) == wfc);
                        CHECK(RA -> GetNumSlices() == 1);
                        CHECK(RA -> GetSlice(0) == RA_slice);
                        CHECK(RA -> GetSlice(wfc_slice -> GetSlice()) == RA_slice);
                    }
                    CHECK(RA_slice -> GetParentName() != NULL);
                    if (RA_slice -> GetParentName() != NULL)
                        CHECK(strcmp(RA_slice -> GetParentName(), "Stress") == 0);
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
                    CHECK(vcount == 64);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 256);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 1024);

                    CHECK(CheckLS("AllPins", 0x1D2A, 0x4924, 0xAA, 0x9200, 0x1D, UTL_VOID));
			// Test dash register setup
                    CHECK(CheckDashSetup("DataPins", false));
			// Test Pattern Select memory
                    CHECK(CheckPatSelMem("ChanA+ChanC", 256, 256, 0, 0, 0));
                    CHECK(CheckPatSelMem("P001+P003+P005+P007+P009+P011+P029+P031+P035", 256, 8, 120, 128, 0));
                    CHECK(CheckPatSelMem("P013+P015+P017+P019+P021+P023+P025+P027", 256, 8, 248, 0, 0));
                    CHECK(CheckPatSelMem("P037+P039+P041+P043+P045+P047+P049+P051", 256, 8, 248, 0, 0));
                    CHECK(CheckPatSelMem("P053+P055+P057+P059+P061+P063", 256, 8, 248, 0, 0));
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
            setup1.SetActivePins("PG4");
	    bool testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", false));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", true));
            setup1.SetActivePins("PG2");
	    testpins_ev = wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
            CHECK(testpins_ev == true);
            CHECK(CheckCompEnable("PG1", false));
            CHECK(CheckCompEnable("PG2", true));
            CHECK(CheckCompEnable("PG3", false));
            CHECK(CheckCompEnable("PG4", false));

            ClearFailInterconnect();
	}
    }
    std::cout << "End   of TEST(StressTest2)" << std::endl;
}

// *****************************************************************************
// CompressTest1 test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		CompSetup1
// 	Namespace:		COMP
// 	Patterns:		Compress1.uno
// 	WaveformTables:		CompT0, CompT1, CompT2, CompT3

static int gxFindWFIndex(const char *wftref, EVO_PatSetup *setup)
{
    if ((wftref != NULL) && (setup != NULL)) {
        int nwftref = setup -> GetNumWaveformRefs();
        for (int ii = 0; ii < nwftref; ii++) {
            std::string name = setup -> GetWaveformRef(ii);
            if (name == wftref)
                return ii;
        }
    }
    return -1;
}

TEST(CompressTest1)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(CompTest1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(CompTest1)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 10, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    UTLDigitalSetupSupport ds1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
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
	    gx_DumpFiles(wfc, patsetup);		// This is gated by DumpDebugDumps global variable

            CHECK(CheckFailInterconnect(wfc_id, true) == true);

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
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
                CHECK(wfc_slice -> GetNumGroups() == 4);		// 9 WFTRefs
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
                        CHECK(nagroups >= 4);
                        for (ii = 0; ii < nagroups; ii++) {
                            const GX::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                CHECK(agroup -> GetLSBits() != 0);
                                if (CheckForClock(UTL_GetPinMFromPgid(pin), UTL_VOID))
                                    CHECK(agroup -> GetClockMode() == true);
                                else
                                    CHECK(agroup -> GetClockMode() == false);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 4);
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
                        CHECK(strcmp(RA_slice -> GetParentName(), "COMP") == 0);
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
                    CHECK(vcount == 3);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 1);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);

                    CHECK(CheckLS("AllPins", 0x1D2A, 0x4924, 0xAB, 0xF200, 0x1D, ""));
			// Test dash register setup
                    CHECK(CheckDashSetup("DataPins", false));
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
			// Negative Compression Tests
                    ds1.AdjustPeriod("CompT0.T0", FloatM(350e-9));
                    ds1.AdjustPeriod("CompT3.T0", FloatM(250e-9));
                    PinML pins("DataPins");
                    ds1.AdjustTiming(pins, "CompT0.G1.Drive.Data", FloatM(13e-9));
                    ds1.AdjustTiming(pins, "CompT3.G1.Drive.Data", FloatM(16e-9));
                }
            }
            int wf_index = gxFindWFIndex("T2", patsetup);
            patsetup -> SetDisableCompression(wf_index, true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            wfc_slice = wfc -> GetSlice(0);
            GX::ResAllocatorSlice *RA_slice = (wfc_slice != NULL) ? wfc_slice -> GetResourceAllocator() : NULL;
            if (RA_slice != NULL) {
                const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                vcount = CountValid(gts, 0, 63);
                CHECK(vcount == 4);
            }
			// restore
            patsetup -> SetDisableCompression(wf_index, false);
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            if (RA_slice != NULL) {
                const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                vcount = CountValid(gts, 0, 63);
                CHECK(vcount == 4);		// Incremental resolve will not shrink usage unless additions were made due to reload hit on patterns
            }
			// force it to fully restore
            RA_slice -> ForceFullTimingResolve();
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            if (RA_slice != NULL) {
                const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                vcount = CountValid(gts, 0, 63);
                CHECK(vcount == 3);	
            }
            ClearFailInterconnect();
	}
    }
    std::cout << "End   of TEST(CompTest1)" << std::endl;
}

// *****************************************************************************
// MTDTest1 test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		MTDSetup1
// 	Namespace:		MTD
// 	Patterns:		MTD1.uno,
// 	WaveformTables:		MTDT0, MTDT1, MTDT2, MTDT3


TEST(MTDTest1)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(MTDTest1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MTDTest1)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 5, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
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
    UTL_GateModelDriverCalls(false);
            setup_mcl.Execute();		// should cause timing callback to happen
    UTL_GateModelDriverCalls(true);
            CHECK(gx_TestCompileInfoGoldFile(wfc) == true);
            CHECK(gx_TestTimingValidateGoldFile(wfc, patsetup) == true);
	    gx_DumpFiles(wfc, patsetup);		// This is gated by DumpDebugDumps global variable

            CHECK(CheckFailInterconnect(wfc_id, true) == true);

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
            CHECK(CheckLS("PG1 - P012", 0x1D2B, 0x4924, 0xAA, 0x9200, 0x1D, ""));
            CHECK(CheckLS("P012", 0x1D2B, 0x4924, 0xAA, 0x9200, 0x1F, ""));
            CHECK(CheckLS("PG2", 0x1D2B, 0x4924, 0xAA, 0x9200, 0x1D, ""));
            CHECK(CheckLS("PG3", 0x1D2B, 0x4924, 0xAA, 0x9200, 0x1D, ""));
            CHECK(CheckLS("PG4", 0x1D2B, 0x4924, 0xAA, 0x9200, 0x1D, ""));
		// Test dash register setup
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
                        CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0);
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
                            CHECK(strcmp(RA_slice -> GetParentName(), "MTD") == 0);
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

            ClearFailInterconnect();
	}
    }
    std::cout << "End   of TEST(MTDTest1)" << std::endl;
}

// *****************************************************************************
// MTDErrTest test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats and Events
// 	PatternSetup:		DigSetup1
// 	Namespace:		MTD
// 	Patterns:		MTDFormats.uno, MTDScan1.uno MTDScan2.uno
// 	WaveformTables:		MTDT0, MTDT1
//   This test is used to test the MTD segment alignment check

TEST(MTDErrTest)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(MTDErrTest)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(MTDErrTest)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 16, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
        CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
	GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
	GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
	CHECK(wfc != NULL);
	if (wfc != NULL) {
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
        }
    }
    std::cout << "End   of TEST(MTDErrTest)" << std::endl;
}

// *****************************************************************************
// CTest (ConcurrentTest)  test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		CTSetup1, CTSetup2, CTSetup3, CTSetup4
// 	Namespace:		CT1, CT2, CT3, CT4
// 	Patterns:		CTSec1, CTSec2, CTSec3, CTSec4

static void gx_init_prog_section(UTLProgramSection &sec, UTLProgramSection::ProgramSectionType type)
{
    if (sec.Valid() == false) {
        sec.AllocId();
        sec.AddAdditionalUsage();
        sec.SetType(type);
    }
}

TEST(CTestTests)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(CTestTests)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(CTestTests)" << std::endl;
    int ii, pin, vcount, sec;
    int setup_num[] = { 6, 7, 8, 9 };
    const int nsetup = sizeof(setup_num)/sizeof(setup_num[0]);
    UTL::PatternSetup usetup[nsetup];
    EVO_PatSetup *patsetup[nsetup];
    unsigned int wfc_id[nsetup];
    UTLWFCompilerSupport wfc1[nsetup];
    GX::WFCompiler *wfc[nsetup];
    GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();

    for (sec = 0; sec < nsetup; sec++) {
        usetup[sec] = SetupNames[setup_num[sec]];
        CHECK(usetup[sec].Valid());
        patsetup[sec] = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num[sec]]);
        if (patsetup[sec] != NULL) {
	    ((BaseSymbol *)patsetup[sec]) -> ExecPrep();	// will ready generic WFCompiler - needed because this is an SUT
            wfc_id[sec] = usetup[sec].GetIdentifier();
            wfc1[sec] = UTLWFCompilerSupport(wfc_id[sec]);
            CHECK(wfc1[sec].Valid() && (patsetup[sec] != NULL));
            if (wfc1[sec].Valid()) {
			// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
	        wfc[sec] = WCM -> GetWFCompiler(wfc_id[sec]);
	        CHECK(wfc[sec] != NULL);
	        if (wfc[sec] != NULL) {
	// Make sure WFCompiler is behaving before we get started with messing it up
	            CHECK(wfc[sec] -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
	            CHECK(wfc[sec] -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                }
            }
        }
    }
    UTLProgramSection ccprog;
    gx_init_prog_section(ccprog, UTLProgramSection::PST_CTestGroup);
    ccprog.SetSParam("CTestName", "GX_CCTest");
    UTLProgramSection csprog[nsetup];
    UTLProgramSection tgprog[nsetup];
    UTLProgramSection digprog[nsetup];
    UTL_GateModelDriverCalls(false);
    // The following emulates the ConcurrentTest setup
    for (sec = 0; sec < nsetup; sec++) {
        gx_init_prog_section(csprog[sec], UTLProgramSection::PST_CSection);
        ccprog.AddSubSection(csprog[sec]);
        gx_init_prog_section(tgprog[sec], UTLProgramSection::PST_TestGroup);
        csprog[sec].AddSubSection(tgprog[sec]);
        gx_init_prog_section(digprog[sec], UTLProgramSection::PST_DigitalSetup);
        tgprog[sec].AddSubSection(digprog[sec]);
        if (patsetup[sec] != NULL) {
            digprog[sec].SetIParam ("DigitalDomainId", wfc_id[sec]);
            tgprog[sec].AddSubSection(digprog[sec]);
            ev_RunTime.SetActiveSection(sec);
            UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, digprog[sec].GetId());
            UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, tgprog[sec].GetId());
            UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT, tgprog[sec].GetId(), true);
	    ((BaseSymbol *)patsetup[sec]) -> Execute();
	    EV_Mcl &setup_mcl = patsetup[sec] -> GetMcl();
            setup_mcl.Execute();		// should cause timing callback to happen
        }
    }
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, ccprog.GetId());
    for (sec = 0; sec < nsetup; sec++) {
        UTLDigitalSetupSupport digsup(wfc_id[sec]);
        CHECK(gx_test_fail_regs(digsup.GetPins(), false) == true);
    }
    UTL_GateModelDriverCalls(true);

    CHECK(CheckLS("PG1", 0x1D2B, 0x4924, 0xAA, 0x9200, 0x1D, ""));		// Pat/Pat/VTT/HS
    CHECK(CheckLS("PG2", 0x1D2A, 0x4924, 0xAA, 0x9200, 0x1D, ""));		// Pat/Pat/Off/HS
    CHECK(CheckLS("PG3", 0x1D2E, 0x4924, 0xAA, 0x9200, 0x1D, ""));		// Pat/Pat/Rload/HS
    CHECK(CheckLS("PG4", 0x1D2B, 0x4924, 0xAA, 0x9200, 0x1C, ""));		// Pat/Pat/VTT/HV
	// Test dash register setup
    CHECK(CheckDashSetup("DataPins", false));
			// Test Pattern Select memory
    CHECK(CheckPatSelMem("PG1", 1, 1, 0, 0, 0));
    CHECK(CheckPatSelMem("PG2", 1, 1, 0, 0, 0));
    CHECK(CheckPatSelMem("PG3", 1, 1, 0, 0, 0));
    CHECK(CheckPatSelMem("PG4", 1, 1, 0, 0, 0));

    for (sec = 0; sec < nsetup; sec++) {
        if (patsetup[sec] != NULL) {
            int nslice = wfc[sec] -> GetNumSlices();
            CHECK(nslice == 1);
            GX::WFCompilerSlice *wfc_slice = wfc[sec] -> GetSlice(0);
	    EV_Mcl &setup_mcl = patsetup[sec] -> GetMcl();
            CHECK(wfc_slice != NULL);
            if (wfc_slice != NULL) {
                GX::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                PinML slice_pins = wfc1[sec].GetPins(wfc_slice -> GetSlice());
                CHECK(RA_slice != NULL);
                if (RA_slice != NULL) {
                    const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                    vcount = CountValid(gts, 0, 63);
                    CHECK(vcount == 1);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 1);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);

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
                                    FloatM fval = wfc1[sec].GetLocalExpression(lid).GetFloatValue();
                                    CHECK(CheckPeriod(slice_pins, pltsa, fval));
                                }
                            }
                        }
        			// Test Marker memory
                        int start_pin = sec * 16;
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
                                            FloatM fval = wfc1[sec].GetLocalExpression(lid).GetFloatValue();
                                            CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                        }
                                    }
                                }
                            }
                        }
                        if (loop == 0) {			// Build a stored state
                            gx_ClearTiming(wfc1[sec].GetPins());		// clear marker and period memory
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_CREATE, setup_num[sec] + 10) == true);
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_OPEN, setup_num[sec] + 10) == true);
                            setup_mcl.Execute();			// causes timing callback to happen
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_CLOSE, setup_num[sec] + 10) == true);
                        }
                        else if (loop == 1) {			// Execute the stored state
                            gx_ClearTiming(wfc1[sec].GetPins());	// clear marker and period memory
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_EXECUTE, setup_num[sec] + 10) == true);
                        }
                        else if (loop == 2)			// Remove the stored state
                            CHECK(GX::ResAllocatorManager::ProcessSSEvent(UTL_SS_DELETE, setup_num[sec] + 10) == true);
                    }
                }
            }
        }
    }
    CHECK(CheckCompEnable("PG1", true));
    CHECK(CheckCompEnable("PG2", true));
    CHECK(CheckCompEnable("PG3", true));
    CHECK(CheckCompEnable("PG4", true));
	// TestPins event is tested by reading the STB field in PSR_MODE_STB
    usetup[0].SetActivePins("PG1a");
    bool testpins_ev = wfc[0] -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
    CHECK(testpins_ev == true);
    usetup[1].SetActivePins("PG2b");
    testpins_ev = wfc[1] -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
    CHECK(testpins_ev == true);
    usetup[2].SetActivePins("PG3a");
    testpins_ev = wfc[2] -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
    CHECK(testpins_ev == true);
    usetup[3].SetActivePins("PG4b");
    testpins_ev = wfc[3] -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
    CHECK(testpins_ev == true);
    CHECK(CheckCompEnable("PG1a", true));
    CHECK(CheckCompEnable("PG1b", false));
    CHECK(CheckCompEnable("PG2a", false));
    CHECK(CheckCompEnable("PG2b", true));
    CHECK(CheckCompEnable("PG3a", true));
    CHECK(CheckCompEnable("PG3b", false));
    CHECK(CheckCompEnable("PG4a", false));
    CHECK(CheckCompEnable("PG4b", true));

    usetup[1].SetActivePins("DataPins");		// check for crosstalk between segments
    testpins_ev = wfc[1] -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
    CHECK(testpins_ev == true);
    usetup[3].SetActivePins("DataPins");		// check for crosstalk between segments
    testpins_ev = wfc[3] -> ProcessEvent(UTL_WFC_TESTPIN_EVENT);
    CHECK(testpins_ev == true);
    CHECK(CheckCompEnable("PG1a", true));
    CHECK(CheckCompEnable("PG1b", false));
    CHECK(CheckCompEnable("PG2a", true));
    CHECK(CheckCompEnable("PG2b", true));
    CHECK(CheckCompEnable("PG3a", true));
    CHECK(CheckCompEnable("PG3b", false));
    CHECK(CheckCompEnable("PG4a", true));
    CHECK(CheckCompEnable("PG4b", true));
    std::cout << "End   of TEST(CTestTests)" << std::endl;
}

TEST(ClockStress)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(ClockStress)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(ClockStress)" << std::endl;
    int ii, pin, vcount, ps;
    int setup_num[] = { 11, 12 };
    const int nsetup = sizeof(setup_num)/sizeof(setup_num[0]);
    UTL::PatternSetup usetup[nsetup];
    EVO_PatSetup *patsetup[nsetup];
    unsigned int wfc_id[nsetup];
    UTLWFCompilerSupport wfc1[nsetup];
    GX::WFCompiler *wfc[nsetup];
    GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();

    for (ps = 0; ps < nsetup; ps++) {
        usetup[ps] = SetupNames[setup_num[ps]];
        CHECK(usetup[ps].Valid());
        patsetup[ps] = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num[ps]]);
        if (patsetup[ps] != NULL) {
	    ((BaseSymbol *)patsetup[ps]) -> ExecPrep();	// will ready generic WFCompiler - needed because this is an SUT
            wfc_id[ps] = usetup[ps].GetIdentifier();
            wfc1[ps] = UTLWFCompilerSupport(wfc_id[ps]);
            CHECK(wfc1[ps].Valid() && (patsetup[ps] != NULL));
            if (wfc1[ps].Valid()) {
			// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
	        wfc[ps] = WCM -> GetWFCompiler(wfc_id[ps]);
	        CHECK(wfc[ps] != NULL);
	        if (wfc[ps] != NULL) {
	// Make sure WFCompiler is behaving before we get started with messing it up
	            CHECK(wfc[ps] -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
	            CHECK(wfc[ps] -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
	            CHECK(wfc[ps] -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                }
            }
        }
    }
    for (ps = 0; ps < nsetup; ps++) {
        if (patsetup[ps] != NULL) {
            int nslice = wfc[ps] -> GetNumSlices();
            CHECK(nslice == 1);
            GX::WFCompilerSlice *wfc_slice = wfc[ps] -> GetSlice(0);
	    EV_Mcl &setup_mcl = patsetup[ps] -> GetMcl();
            CHECK(wfc_slice != NULL);
            if (wfc_slice != NULL) {
                GX::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                PinML slice_pins = wfc1[ps].GetPins(wfc_slice -> GetSlice());
                CHECK(RA_slice != NULL);
                if (RA_slice != NULL) {
                    const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                    vcount = CountValid(gts, 0, 63);
                    CHECK(vcount == 2);
                    const std::vector<int> &psel = RA_slice -> GetPatSelectAddr();
                    vcount = CountValid(psel, 0, 255);
                    CHECK(vcount == 1);
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);
                }
            }
        }
    }
	// Do negative test on clock compression in ResourceAllocator
    patsetup[1] -> SetWaveformTable(0, 0, "ClkStressErr1");			// Swap in a WaveformTable with different clock formats
    for (ps = 0; ps < nsetup; ps++)
        ((BaseSymbol *)patsetup[ps]) -> ExecPrep();
    for (ps = 0; ps < nsetup; ps++)
        CHECK(wfc[ps] -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
    for (ps = 0; ps < nsetup; ps++)
	CHECK(wfc[ps] -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == false);
    patsetup[1] -> SetWaveformTable(0, 0, "ClkStressT0");			// Restore
    for (ps = 0; ps < nsetup; ps++)
        ((BaseSymbol *)patsetup[ps]) -> ExecPrep();
    for (ps = 0; ps < nsetup; ps++)
        CHECK(wfc[ps] -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
    for (ps = 0; ps < nsetup; ps++)
	CHECK(wfc[ps] -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
    std::cout << "End   of TEST(ClockStress)" << std::endl;
}

// *****************************************************************************
// Negative test
// 	Adapterboard:		Site3
// 	AliasMaps:		LTXC_DigMap
// 	Waveforms:		LTXC_Formats
// 	PatternSetup:		StressSetup1
// 	Namespace:		Stress
// 	Patterns:		Stress1.uno, Stress2.uno
// 	WaveformTables:		StressT0, StressT1, StressT2, StressT3, StressT4, StressT5, StressT6, StressT7, StressT8


TEST(NegativeTests)
{
    if (EnaGroup1Neg == false) {
        std::cout << std::endl << "Skipping of TEST(NegativeTests)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(NegativeTests)" << std::endl;
    int setup_num = 3, ii, pin, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
	((BaseSymbol *)patsetup) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
        CHECK(setup1.Valid());
	// Call the GX_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
	GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
	GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
	CHECK(wfc != NULL);
	if (wfc != NULL) {
	// Make sure WFCompiler is behaving before we get started with messing it up
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
	    EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();		// should cause timing callback to happen
            UTL_GateModelDriverCalls(false);
	// Walk the error conditions
		// PinMode error
            EVM_PinModes *pin_modes = patsetup -> GetPinModesControl();
            if (pin_modes != NULL) {
                pin_modes -> SetRowCell(0, EV_PM_BUSPIN, "AllPins-P001");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);	// It tracks change instead of error since it crates a fault
                pin_modes -> SetRowCell(0, EV_PM_BUSPIN, "AllPins");		// Restore
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
			// Different clock source error
            }
		// FormatTable usage error
            UTL::Pattern stress2("Stress2");
            CHECK(stress2.Valid());
            UTL::StringS vec_data = stress2.GetAliasData(7);
            char save_alias = vec_data[1];
            vec_data[1] = 'V';							// change 'F' to 'V' which will add additional slot without adding anything else
            stress2.SetAliasData(7, vec_data);
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            vec_data[1] = save_alias;						// Restore
            stress2.SetAliasData(7, vec_data);
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
		// Waveform not in Translation Table error
            patsetup -> SetWaveformTable(1, 0, "StressT1Err1");			// Swap in a WaveformTable with SBC and Window formats
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            patsetup -> SetWaveformTable(1, 0, "StressT1");			// Restore
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
		// Unsolveable waveform selection between Normal and Clock error
            patsetup -> SetWaveformTable(1, 0, "StressT1Err2");			// Swap in a WaveformTable with CLK only waveform
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            patsetup -> SetWaveformTable(1, 0, "StressT1");			// Restore
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
		// Invalid Period expression error
            patsetup -> SetWaveformTable(1, 0, "StressT1Err3");			// Swap in a WaveformTable missing Period expression
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            patsetup -> SetWaveformTable(1, 0, "StressT1");			// Restore
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
		// Incompatible IO timing and missing timing expressions
            patsetup -> SetWaveformTable(1, 0, "StressT1Err4");			// Swap in a WaveformTable with different IO timing and missing compare timing
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
            patsetup -> SetWaveformTable(1, 0, "StressT1");			// Restore
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
		// Invalid PinMode settings
            if (pin_modes != NULL) {
			// Mux mode
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:DualPin");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:QuadPin");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:None");		// Restore
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
			// Diff mode
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Input");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Output");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Bidirect");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:None");		// Restore
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
			// All drive modes are supported on GX1
			// Compare mode
                pin_modes -> SetRowCell(0, EV_PM_COMPARE, "Cmp:SrcSync");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_COMPARE, "Cmp:Pattern");	// Restore
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);

			// Load mode
                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:ActiveLoad");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:HVTT");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:Off");	// Restore
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);

			// Clock mode
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C0_Sync");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C1_Sync");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C2_Sync");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C3_Sync");
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:T0");		// Restore
	        CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            }
			// MCL errors
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);		// Need to execute after Resolve before MCL is safe
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);		// Need to execute after Resolve before MCL is safe
            static const char *ParamName[] = { "ioedge1", "dredge3", "cpedge2", "std_per" };
            static const char *ParamMin[] = { "-5ns", "-4ns", "Site(-6ns,ticks*4.1,-7ns)", "3ns" };
            static const char *ParamMax[] = { "200us", "210us", "Site(ticks*4,220us,ticks*4.2)", "300us" };
            std::vector<StringS> ParamSave(sizeof(ParamName)/sizeof(ParamName[0]));
            for (ii = 0; ii < sizeof(ParamName)/sizeof(ParamName[0]); ii++) {
                UTL::Parameter param1(ParamName[ii]);
                CHECK(param1.Valid());
                UTL::Expression ee1 = param1.GetExpression("Fmt_200MHz", UTL::PARAM_TYP);
                CHECK(ee1.Valid());
                ParamSave[ii] = ee1.GetInputString();
                utl_IllegalExprChange(ee1, ParamMin[ii]);
                patsetup -> LoadTiming();   			// causes timing callback to happen
                utl_IllegalExprChange(ee1, ParamMax[ii]);
                patsetup -> LoadTiming();   			// causes timing callback to happen
                utl_IllegalExprChange(ee1, (const char *)ParamSave[ii]);
                patsetup -> LoadTiming();   			// causes timing callback to happen
            }

		// GX_ResAllocator Negative tests
			// Pattern Select
            vec_data = stress2.GetAliasData(8);
            save_alias = vec_data[0];
            vec_data[0] = 'R';							// should add an addition PatSelect location
            stress2.SetAliasData(8, vec_data);
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            vec_data[0] = save_alias;
            stress2.SetAliasData(8, vec_data);
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
			// RPTI Modify service
            GX::WFCompilerSlice *wfc_slice = wfc -> GetSlice(0);
            GX::ResAllocatorSlice *RA_slice = (wfc_slice != NULL) ? wfc_slice -> GetResourceAllocator() : NULL;
            if (RA_slice != NULL) {
                int loc = RA_slice -> ModifyRPTI(0, 2001030, 0);
                CHECK(loc == -1);
                loc = RA_slice -> ModifyRPTI(0, 2001020, 2001030);
                CHECK(loc >= 0);
            }
			// RPTI Pattern Incremental
#if 0		// This doesn't work due to the Translate method in GX::Pattern not updating its RPTI table
            UTL::StringS save_instr = stress2.GetMicroInstruction(0);
            stress2.SetMicroInstruction(0, "RPT 1999990");		// will make it the lowest repeat, will make sure the restore works hard
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == false);
            stress2.SetMicroInstruction(0, save_instr);		// Restore
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
	    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
#endif
		// Too many GTS error
            UTL::Pattern stress1("Stress1");
            CHECK(stress1.Valid());
            vec_data = stress1.GetAliasData(0);
            save_alias = vec_data[0];
            vec_data[0] = '2';							// Change 0 to 2 should cause new GWid to be needed
            stress1.SetAliasData(0, vec_data);
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == false);
            vec_data[0] = save_alias;						// Restore
            stress1.SetAliasData(0, vec_data);
	    ((BaseSymbol *)patsetup) -> ExecPrep();
	    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            UTL_GateModelDriverCalls(true);
        }
    }
    //std::cerr << patsetup -> GetRowCell(
    std::cout << "End   of TEST(NegativeTests)" << std::endl;
}

// *****************************************************************************
// CCNegative test
// 	Adapterboard:		Site3
// 	PatternSetup:		CTSetup1, CTSetup4, DIGSetup1

TEST(CCNegativeTests)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(CCNegativeTests)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(CCNegativeTests)" << std::endl;
    int ii, pin, vcount, sec;
    int setup_num[] = { 6, 9, 1 };
    const int nsetup = sizeof(setup_num)/sizeof(setup_num[0]);
    UTL::PatternSetup usetup[nsetup];
    EVO_PatSetup *patsetup[nsetup];
    unsigned int wfc_id[nsetup];
    UTLWFCompilerSupport wfc1[nsetup];

    for (sec = 0; sec < nsetup; sec++) {
        UTL::PatternSetup usetup(SetupNames[setup_num[sec]]);
        CHECK(usetup.Valid());
        patsetup[sec] = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num[sec]]);
        wfc_id[sec] = usetup.GetIdentifier();
        wfc1[sec] = UTLWFCompilerSupport(wfc_id[sec]);
        CHECK(wfc1[sec].Valid() && (patsetup[sec] != NULL));
    }

    UTLProgramSection ccprog;
    gx_init_prog_section(ccprog, UTLProgramSection::PST_CTestGroup);
    ccprog.SetSParam("CTestName", "GX_NegCCTest");
    UTLProgramSection csprog[nsetup];
    UTLProgramSection tgprog[nsetup];
    UTLProgramSection digprog[nsetup];

    UTL_GateModelDriverCalls(false);
    // The following emulates the ConcurrentTest setup
    for (sec = 0; sec < nsetup; sec++) {
        gx_init_prog_section(csprog[sec], UTLProgramSection::PST_CSection);
        ccprog.AddSubSection(csprog[sec]);
        gx_init_prog_section(tgprog[sec], UTLProgramSection::PST_TestGroup);
        csprog[sec].AddSubSection(tgprog[sec]);
        gx_init_prog_section(digprog[sec], UTLProgramSection::PST_DigitalSetup);
        tgprog[sec].AddSubSection(digprog[sec]);
        if (patsetup[sec] != NULL) {
            digprog[sec].SetIParam ("DigitalDomainId", wfc_id[sec]);
            tgprog[sec].AddSubSection(digprog[sec]);
            ev_RunTime.SetActiveSection(sec);
            UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, digprog[sec].GetId());
            UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, tgprog[sec].GetId());
        }
    }
    UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, ccprog.GetId());
    UTL_GateModelDriverCalls(true);
    std::cout << "End   of TEST(CCNegativeTests)" << std::endl;
}

// *****************************************************************************

static void DumpXlationTables()
{
    if (DumpTranslationTables) {
	GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
	FILE *fp = fopen("GX_DriveTransTable.debug_dump", "w");
	if (fp != NULL) {
	    WCM -> DumpTranslationTable(false, fp, 0);
	    fclose(fp);
	}
	fp = fopen("GX_CompareTransTable.debug_dump", "w");
	if (fp != NULL) {
	    WCM -> DumpTranslationTable(true, fp, 0);
	    fclose(fp);
	}
    }
}

// *****************************************************************************

const int NumTTDrive = 45;		// This will need updated if the GX::TranslationTable algorithm is changed.
const int NumTTCompare = 20;		// This will need updated if the GX::TranslationTable algorithm is changed.

TEST(TranslationTable)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(TranslationTable)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(TranslationTable)" << std::endl;
    int hwtype = FindGXHardwareType();
    CHECK(hwtype >= 0);
    if (hwtype >= 0) {
	GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
	const UTL_WaveformLib *drtable = WCM -> GetTranslationTable(false);
	CHECK(drtable != NULL);
	int num_drtable = drtable -> GetNumWaveforms();
	CHECK(num_drtable == NumTTDrive);

	const UTL_WaveformLib *cptable = WCM -> GetTranslationTable(true);
	CHECK(cptable != NULL);
	int num_cptable = cptable -> GetNumWaveforms();
	CHECK(num_cptable == NumTTCompare);
	CHECK(cptable -> GetNumWaveforms() == NumTTCompare);

	DumpXlationTables();
    }
    std::cout << "End   of TEST(TranslationTable)" << std::endl;
}

TEST(IncrementalResolveTest)
{
    if (EnaGroup1Neg == false) {
        std::cout << std::endl << "Skipping of TEST(IncrementalResolveTest)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(IncrementalResolveTest)" << std::endl;
    int setup_num1 = 13, ii;
    UTL::PatternSetup usetup1(SetupNames[setup_num1]);
    CHECK(usetup1.Valid());
    EVO_PatSetup *patsetup1 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num1]);
    if (patsetup1 != NULL)
	((BaseSymbol *)patsetup1) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id1 = usetup1.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id1);
    CHECK(wfc1.Valid() && (patsetup1 != NULL));
    
    int setup_num2 = 14;
    UTL::PatternSetup usetup2(SetupNames[setup_num2]);
    CHECK(usetup2.Valid());
    EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num2]);
    if (patsetup2 != NULL)
	((BaseSymbol *)patsetup2) -> ExecPrep();			// will ready generic WFCompiler - needed because this is an SUT    
    unsigned int wfc_id2 = usetup2.GetIdentifier();
    UTLWFCompilerSupport wfc2(wfc_id2);
    CHECK(wfc2.Valid() && (patsetup2 != NULL));
    
    if (wfc1.Valid() && wfc2.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num1]);
        CHECK(setup1.Valid());	
	GX::WFCompilerManager *WCM1 = GX::WFCompilerManager::instance();
	GX::WFCompiler *wfc1 = WCM1 -> GetWFCompiler(wfc_id1);
	CHECK(wfc1 != NULL);
	
        UTL::PatternSetup setup2(SetupNames[setup_num2]);
        CHECK(setup2.Valid());	
	GX::WFCompilerManager *WCM2 = GX::WFCompilerManager::instance();
	GX::WFCompiler *wfc2 = WCM2 -> GetWFCompiler(wfc_id2);
	CHECK(wfc2 != NULL);	
	
	if (wfc1 != NULL && wfc2 != NULL) {
	// Make sure WFCompiler is behaving before we get started with messing it up
	    CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
	    CHECK(wfc1 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
	    CHECK(wfc1 -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
	    EV_Mcl &setup_mcl1 = patsetup1 -> GetMcl();
            setup_mcl1.Execute();		// should cause timing callback to happen

	    CHECK(wfc2 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
	    CHECK(wfc2 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
	    CHECK(wfc2 -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);	    
	    EV_Mcl &setup_mcl2 = patsetup2 -> GetMcl();
            setup_mcl2.Execute();		// should cause timing callback to happen		
	    
            UTL_GateModelDriverCalls(false);
	    
            UTL::Pattern Pat1("PatUpdate1");
	    CHECK(Pat1.Valid());
	    UTL::StringS vec_data;
	    
            for (ii = 0; ii < 11; ii++) {		
		vec_data = Pat1.GetAliasData(ii);
		vec_data[18] = '1';
		Pat1.SetAliasData(ii, vec_data);
		vec_data = Pat1.GetAliasData(ii+1);
		vec_data[18] = '0';
		Pat1.SetAliasData(ii+1, vec_data);
	    }
	    ((BaseSymbol *)patsetup1) -> ExecPrep();
	    ((BaseSymbol *)patsetup2) -> ExecPrep();
 
	    	    	    
	    vec_data = Pat1.GetAliasData(0);
	    vec_data[21] = 'X';
	    Pat1.SetAliasData(0, vec_data);
            for (ii = 1; ii < 11; ii++) {		
		vec_data = Pat1.GetAliasData(ii);
		vec_data[21] = 'L';
		Pat1.SetAliasData(ii, vec_data);
		vec_data = Pat1.GetAliasData(ii+1);
		vec_data[21] = 'H';
		Pat1.SetAliasData(ii+1, vec_data);
	    }
	    vec_data = Pat1.GetAliasData(11);
	    vec_data[21] = 'L';
	    Pat1.SetAliasData(11, vec_data);
	    	    	    	    	    	    
	    ((BaseSymbol *)patsetup1) -> ExecPrep();	    
	    ((BaseSymbol *)patsetup2) -> ExecPrep();    

	    
            UTL::Pattern Pat2("PatUpdate2");
	    CHECK(Pat2.Valid());
	    UTL::StringS vec_data2;
	    
            for (ii = 0; ii < 10; ii++) {		
		vec_data2 = Pat2.GetAliasData(ii);
		vec_data2[58] = 'a';
		Pat2.SetAliasData(ii, vec_data2);
	    }
	    ((BaseSymbol *)patsetup1) -> ExecPrep();
	    ((BaseSymbol *)patsetup2) -> ExecPrep();
		    
            UTL_GateModelDriverCalls(true);
        }
    }
    std::cout << "End   of TEST(IncrementalResolveTest)" << std::endl;
}
// *****************************************************************************
// IOValidateTest 
// Adapterboard:   Site3
// AliasMaps:      LTXC_DigMap
// Waveforms:      LTXC_Formats
// PatternSetup:   IOValidateSetup1
// Namespace:      NS_IO
// Patterns:       PatIO.uno
// WaveformTables: WFTableIO

TEST(IOValidateTest)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(IOValidateTest)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(IOValidateTest)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    int setup_num = 15;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    CHECK(wfc1.Valid() && (patsetup != NULL));
    if (wfc1.Valid()) {
        UTL::PatternSetup setup1(SetupNames[setup_num]);
        CHECK(setup1.Valid());
        GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
        GX::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute(); // causes timing callback to happen
            CHECK(gx_TestTimingValidateGoldFile(wfc, patsetup) == true);
        }
    }
    std::cout << "End   of TEST(IOValidateTest)" << std::endl;
}

// *****************************************************************************
// PgidToSigID test
// 	Adapterboard:		Site3
// 	Adapterboard:		Pins16
//
//      Toggles between a 62-pin adapterboard and a 16-pin adapterboard and
//      ensures that signal ID's are reused for the PgidToSignalIdVector

TEST(PgidToSigIDTest)
{
    std::cout << std::endl << "Begin of TEST(PgidToSigIDTest)" << std::endl;

    Loadboard* lb_orig = (Loadboard *)TR_FindSymbol("Site3", EV_LOADBOARD);
    Loadboard* lb_small = (Loadboard *)TR_FindSymbol("Pins16", EV_LOADBOARD);
    GX::ResAllocatorManager *ram = GX::ResAllocatorManager::instance();
    std::vector<int> PgidToSigIdVec = ram -> GetPgidToSignalIdVector();

    // Toggle loadboards, make sure signal ids are being reused
    for (int lb_iter = 0; lb_iter < 100; lb_iter++) {
        if ((lb_iter % 2) == 0) {
            if (lb_small != NULL)
                EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb_small );
            PgidToSigIdVec = ram -> GetPgidToSignalIdVector();
            CHECK(PgidToSigIdVec.size() == 16);
            for (int it0 = 0; it0 < 16; it0++)
                CHECK(PgidToSigIdVec[it0] == it0);
        }
        else {
            if (lb_orig != NULL)
                EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb_orig );
            PgidToSigIdVec = ram -> GetPgidToSignalIdVector();
            CHECK(PgidToSigIdVec.size() == 64);
            for (int it1 = 0; it1 < PgidToSigIdVec.size(); it1++)
                CHECK(PgidToSigIdVec[it1] < 64);
        }
    }

    // Set loadboard back to Site3
    if (lb_orig != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb_orig );

    std::cout << "End   of TEST(PgidToSigIDTest)" << std::endl;
}

// *****************************************************************************
// This test needs to the be next to last test. If adding a new PatternSetup to
// this suite, please add it above this test.

TEST(DestructorTest)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(DestructorTest)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(DestructorTest)" << std::endl;
    GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
    int ii;
    for (ii = 0; ii < (sizeof(SetupNames)/sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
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
// This test needs to the last test. If adding a new PatternSetup to this suite,
// please add it above the DestructorTest.
// This test will recreate all the GX::WFCompilers and Resolve them in the order that
// the system software does.

TEST(Interleaved)
{
    if (EnaGroup1 == false) {
        std::cout << std::endl << "Skipping of TEST(Interleaved)" << std::endl;
        return;
    }
    std::cout << std::endl << "Begin of TEST(Interleaved)" << std::endl;
    GX::WFCompilerManager *WCM = GX::WFCompilerManager::instance();
    int ii, num_setups = (sizeof(SetupNames)/sizeof(SetupNames[0])) - 1;		// Don't want MTDSetupErr
    for (ii = 0; ii < num_setups; ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
	    CHECK(WCM -> ProcessEvent(wfc_id, UTL_WFC_RESOLVE_EVENT) == true);
        }
    }
    for (ii = 0; ii < num_setups; ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
	    CHECK(WCM -> ProcessEvent(wfc_id, UTL_WFC_COMPILE_EVENT) == true);
        }
    }
    for (ii = 0; ii < num_setups; ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
	    CHECK(WCM -> ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT) == true);
        }
    }
    std::cout << "End   of TEST(Interleaved)" << std::endl;
}

bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("Site3", EV_LOADBOARD);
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

        CompilePatterns("GX_WFCompiler.una", "GX");

	EVM_PinModes::InitializeEnum();
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("GX_WFCompiler.una", PresetupPattern, SetupForTests);

