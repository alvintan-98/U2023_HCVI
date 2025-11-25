#include <unit_test/LtxSutMacros.h>
#include "UnisonDriver.h"
#include "PD_Opcode.h"
#include "PD_WFCompiler.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include <RunTimeData.hxx>
#include "UTL_TimingResolver.h"
#include <UTL_ModelInterface.h>
#include "dev/UTLDigitalSupport.h"
#include "UTL_GenBurstExec.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

// Include valgrind.h so we can skip the gold file check if running on valgrind
#include "/user/tools/linux/Development/valgrind/v3.8.1/2.6.32/include/valgrind/valgrind.h"

using namespace std;
using namespace PD;
using namespace UTL;
using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_PD3x;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

// *****************************************************************************
// PD_WFCompilerTest.ut
// This unit test is designed to verify the waveform compiler module for PD3x instrument. 
// 
// *****************************************************************************

const char *SetupNames[] = {
    "DIGSetup1",
    "DIGSetup2",
    "DIGSetup3",
    "StressSetup1",
    "MTDSetup1",
    "StressNegativeSetup1",         
    "StressNegativeSetup2",
    "StressNegativeSetup3",
    "CompSetup1"         
};
const bool DumpDebugDumps = true; // Set this to true and recompile to dump WFCompiler and ResourceAllocator DebugDumps

// *****************************************************************************
// This will generate a file called <PatternSetup name>.compile_info and compare it
// against a gold file called <PatternSetup name>.compile_info.gold. If you change
// the behavior of the PatternSetup or of the CompileInfo utility, a new version
// of the gold file will have to be created. This should only be done with a full
// manual inspection of the new file and sign-off from one of the Digital
// designers since the output of this routine is in the user's model.

bool pd_TestCompileInfoGoldFile(PD::WFCompiler *wfc, int which = 0)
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
            sprintf(buff, "%s_%d.%s", (const char *)wfc1.GetParentName(), which, ext);
        else
            sprintf(buff, "%s.%s", (const char *)wfc1.GetParentName(), ext);
        FILE *fp = fopen(buff, "w");
        if (fp != NULL) {
            stdout = fp; // redirect stdout
            wfc -> ProcessEvent(UTL_WFC_REPORT_EVENT);
            stdout = save_stdout; // restore stdout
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

bool pd_TestTimingValidateGoldFile(PD::WFCompiler *wfc, EVO_PatSetup *patsetup)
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
            stdout = fp; // redirect stdout
            wfc -> ProcessEvent(UTL_WFC_VALIDATE_EVENT, 1, true);
            stdout = save_stdout; // restore stdout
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

static void pd_DumpFiles(PD::WFCompilerManager *WCM, PD::WFCompiler *wfc, EVO_PatSetup *patsetup)
{        
    if (DumpDebugDumps && (WCM != NULL) && (wfc != NULL) && (patsetup != NULL)) {
        UTLWFCompilerSupport wfc1 = wfc -> GetGenericCompiler();
        if (wfc1.Valid()) {
            // WFCompiler DebugDump
            char buff[4096];
            sprintf(buff, "%s.debug_dump", (const char *)wfc1.GetParentName());
            FILE *fp = fopen(buff, "w");
            if (fp != NULL) {
                WCM -> DebugDump(fp, 0);
                WCM -> DumpTranslationTable(true, fp, 0);
                wfc -> ProcessEvent(UTL_WFC_DEBUG_DUMP, 0, reinterpret_cast<intptr_t>(fp));          
                EV_Mcl &setup_mcl = patsetup -> GetMcl();
                setup_mcl.DebugDump(fp, 1);
                fclose(fp);
            }
            // Resource Allocator DebugDump
            UTLPatternNamespaceSupport ns1 = wfc1.GetPatternNameSpace();
            if (ns1.Valid()) {
                PD::ResAllocator *RA = PD::ResAllocatorManager::instance() -> GetResourceAllocator(ns1.GetID());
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

static void pd_ClearTiming(const UTL::PinML &pins)
{
    using namespace LTXC;
    using namespace LTXC::Core;
    using namespace LTXC::PHX_PD3x;
    using namespace LTXC::PHX_PD3x::SEG1::PD3;
    
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(PD::WFCompilerManager::GetHardwareTypes());
    LTXC::Core::Resource res(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    bool status = true;
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
        reg.setResource(segItr.getFirstResourceItem());
        for (int ts = 0; ts < 64; ts++) {
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB0, 0);
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB1, 0);
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB2, 0);
            reg.write(TG_CSTB_P, ts & TG_CSTB_P_ADR);
            reg.write(TG_CSTB3, 0);
            reg.write(TG_PERIOD_P, ts);
            reg.write(TG_PERIOD, 2048); // Min 0x800(20nS)
        }
    }
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        for (int ts = 0; ts < 64; ts++) {
            reg.write(TG_TIMESET_P, ts | TG_TIMESET_P_ADR_WE);
            reg.write(TG_STB, 0);
        }
    }
}
static bool CheckValidPin(int pin)
{
    return ((pin >= 0) && (pin < 16)) ? true : false;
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

static bool CheckPeriod(const UTL::PinML &pins, int lts, const UTL::FloatM &fval)
{
    bool status = true;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        const std::set<int> timesets = PD::ResAllocatorManager::GetTimesets(lts);
        for (std::set<int>::const_iterator it2 = timesets.begin(); it2 != timesets.end(); ++it2) {
           reg.write(TG_PERIOD_P, *it2);
           unsigned int val = reg.read(TG_PERIOD);
           unsigned int expect = fval[(*it1).GetSite()] / PD::ResAllocatorManager::GetPeriodLSB();
           double val_fl = val * PD::ResAllocatorManager::GetPeriodLSB();
           double exp_fl = fval[(*it1).GetSite()];
           //cout << "Pin: " << setw(4) << pins[(*it1).GetPinIndex()].GetName() << ", Site: " << setw(2) << (*it1).GetSite() << ", PLTS: " << *it2;
           //cout << ", Expect Period: " <<  (exp_fl * 1e9) << "ns" << ", Actual Period: " <<   (val_fl * 1e9)   << "ns" << endl;
           if ((val < (expect - 1)) || (val > (expect + 1))) {
               status = false;
               cout << "Pin " << setw(4) << pins[(*it1).GetPinIndex()].GetName() << ", Site " << setw(2) << (*it1).GetSite() << ", Slot " << setw(2) << (*it1).GetBoardSlot();
               cout << ", Channel " << setw(3) << (*it1).GetBoardChannel() << ": PLTS " << setw(2) << *it2 << ", Period " << val << " - " << fixed << setprecision(3) << val_fl * 1e9;
               cout << "ns (" << expect << " - " << fixed << setprecision(3) << exp_fl * 1e9 << "ns)" << endl;
               //fprintf(stdout, "Pin %s, site %5d, Slot %4d, Channel %d: PLTS %2d, Period = 0x%08X - %fns (0x%08X - %fns)\n", (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetSite(), (*it1).GetBoardSlot(), (*it1).GetBoardChannel(), *it2, val, val_fl * 1e9, expect, exp_fl * 1e9);
           }
        }
    }
    return status;
}

// *****************************************************************************

static bool CheckTiming(const UTL::PinML &pins, int marker, int lts, const UTL::FloatM &fval)
{
    bool status = true;
    unsigned int mk_reg = TG_STB;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(WFCompilerManager::GetHardwareTypes());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        const std::set<int> &timesets = PD::ResAllocatorManager::GetTimesets(lts);
        for (std::set<int>::const_iterator it2 = timesets.begin(); it2 != timesets.end(); ++it2) {
            int ltsa = *it2;
            reg.write(TG_TIMESET_P, ltsa | TG_TIMESET_P_ADR_WE); 
            unsigned int tgstb = reg.read(mk_reg);
            reg.write(TG_CSTB_P, (ltsa & TG_CSTB_P_ADR));
            unsigned int val; 
            if (tgstb == 0)
                val = reg.read(TG_CSTB0); 
            else if (tgstb == 1)
                val = reg.read(TG_CSTB1); 
            else if (tgstb == 2)
                val = reg.read(TG_CSTB2); 
            else if (tgstb == 3)
                val = reg.read(TG_CSTB3); 
               
            double val_fl = val * PD::ResAllocatorManager::GetMarkerLSB();
            double exp_fl = fval[(*it1).GetSite()];
            //cout << "Pin: " << setw(4) << pins[(*it1).GetPinIndex()].GetName() << ", Site: " << setw(2) << (*it1).GetSite() << ", LTS: " << *it2;
            //cout << ", Expect Timing: " <<  (exp_fl * 1e9) << "ns" << ", Actual Timing: " <<   (val_fl * 1e9)   << "ns" << endl;
            if (fval.Valid()) {
                unsigned int expect = fval[(*it1).GetSite()] / PD::ResAllocatorManager::GetMarkerLSB();
                if ((val < (expect - 1)) || (val > (expect + 1))) {
                    status = false;
                    //fprintf(stdout, "Slot %2d, Channel %3d, Site %d: LTS %2d, Marker %d = 0x%08X (0x%08X)\n", (*it1).GetBoardSlot(), (*it1).GetBoardChannel(), (*it1).GetSite(), *it2, marker, val, expect);
                    cout << "Pin: " << setw(4) << pins[(*it1).GetPinIndex()].GetName() << ", Site: " << setw(2) << (*it1).GetSite() << ", LTS: " << *it2;
                    cout << ", Expect Timing: " <<  (exp_fl * 1e9) << "ns" << ", Actual Timing: " <<   (val_fl * 1e9)   << "ns" << endl;
                }
            }
        }
    }
    return status;
}

// *****************************************************************************

TEST(DIGTest1)
{
    std::cout << std::endl << "Begin of TEST(DIGTest1)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("PD3xSTDAdapterBoard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        CHECK(EV_CURTP->GetActiveLoadboard()->GetName() == std::string("PD3xSTDAdapterBoard"));
    }
    
    int setup_num = 0, pin, ii, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    UTLDigitalSetupSupport ds1(wfc_id);
    
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfc1.Valid() && (patsetup != NULL));
    
    if (wfc1.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_CARRY_EVENT) == true);
    
            UTL::PinML out_pins1("HalfOutPins");
            CHECK(out_pins1.Valid());
            usetup.SetActivePins(out_pins1);          
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true);

            UTL::PinML out_pins2("AllPins"); // restore to AllPins
            CHECK(out_pins2.Valid());
            usetup.SetActivePins(out_pins2);          
            CHECK(wfc -> ProcessEvent(UTL_WFC_TESTPIN_EVENT) == true); 
    
            CHECK(wfc -> ProcessEvent(UTL_WFC_PINMODE_LOAD_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute(); // causes timing callback to happen

            CHECK(pd_TestCompileInfoGoldFile(wfc) == true);
            CHECK(pd_TestTimingValidateGoldFile(wfc, patsetup) == true);
            pd_DumpFiles(WCM, wfc, patsetup);
  
            // Test PD::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 16);
            for (pin = 0; pin < 16; pin++)
                CHECK(wfc -> IsValidPgid(pin));            
            CHECK(wfc -> GetNumSlices() == 1);
            PD::WFCompilerSlice *wfc_slice = wfc -> GetSlice(0);
            CHECK(wfc_slice != NULL);
            if (wfc_slice != NULL) {
                CHECK(wfc_slice -> GetID() == wfc -> GetID());
                CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                CHECK(wfc_slice -> GetSliceIndex() == 0);
                for (pin = 0; pin < 16; pin++) {
                    CHECK(wfc_slice -> IsValidPgid(pin)); 
                    CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                } 
                CHECK(wfc_slice -> GetParentName() != NULL);
                if (wfc_slice -> GetParentName() != NULL)
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0); 
                CHECK(wfc_slice -> GetNumGroups() == 2); // 2 WFCGroups for 2 WFTRefs
                for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                    const PD::WFCGroup *group = wfc_slice -> GetGroup(ii);
                    CHECK(group != NULL);
                    if ((group != NULL) && (group -> IsPeriodDash() == false)) {
                        CHECK(group -> GetLocalExprId() >= 0);
                        CHECK(group -> GetPeriod() >= 20.0e-9);
                    }
                }
                std::vector<std::vector<int> > pin_wftags(16);
                for (pin = 0; pin < 16; pin++) {
                    int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                    if (CheckValidPin(pin)) {
                        for (ii = 0; ii < nagroups; ii++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                if (agroup -> IsPeriodDash() == false)
                                    CHECK(agroup -> GetLSBits() != 0);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 2); // 2 WFTRefs
                    }
                    else
                        CHECK(nagroups == 0);
                }
                for (pin = 0; pin < 16; pin++)
                    if (CheckValidPin(pin))
                        CHECK(wfc -> GetPinModeRow(pin) != NULL);
                    else
                        CHECK(wfc -> GetPinModeRow(pin) == NULL);
                CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);

                PD::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                CHECK(RA_slice != NULL);
                if (RA_slice != NULL) {
                    const PD::ResAllocator *RA = RA_slice -> GetParent();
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
                    CHECK(RA_slice -> GetNumPins() == 16);
                    for (pin = 0; pin < 16; pin++) {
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
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);  
                    int ngroups = wfc_slice -> GetNumGroups();
                    // Test Period memory
                    for (int ii = 0; ii < ngroups; ii++) {
                        const WFCGroup *group = wfc_slice -> GetGroup(ii);
                        if (group != NULL) {
                            UTLWFTNameSupport wftname = group -> GetWFTName();
                            int lid = group -> GetLocalExprId();
                            if ((lid >= 0) && wftname.Valid()) {
                                int pltsa = RA_slice -> GetPeriodLTSA(wfc_slice -> GetWFCompilerId(), wftname);
                                FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                CHECK(CheckPeriod("AllPins", pltsa, fval));
                            }
                        }
                    }
                    // Test Marker memory
                    for (int pin = 0; pin < 16; pin++) {
                        int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                        for (int ag = 0; ag < nagroups; ag++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                            if (agroup != NULL) {
                                int wagid = agroup -> GetWFTAliasGroupId();
                                CHECK(wagid >= 0);
                                int lts = RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, wagid);
                                CHECK(lts >= 0);
                                for (ii = 0; ii < PD::NMarkers; ii++) {
                                    int lid = agroup -> GetLocalExprId(PD::PD_Marker(ii));
                                    if (lid >= 0) {
                                        FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                        CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                    }
                                }
                            }
                        }
                    
                    }    
                    //AdjustPeriod/Timing                                                        
                    ds1.AdjustPeriod ("WFTable0.T0", FloatM(350e-9)); 
                    FloatM newT0 = ds1.GetPeriod ("WFTable0.T0");
                    CHECK_CLOSE(newT0, FloatM(350e-9), 1e-12);    
                    ds1.AdjustPeriod ("WFTable0.T0", FloatM(200e-9));    
         
                    PinML pins("P000+P001+P002+P003");
                    ds1.AdjustTiming(pins, "WFTable0.WTR0.Compare.Data", FloatM(70e-9)); 
                    CHECK_CLOSE(ds1.GetTiming (pins, "WFTable0.WTR0.Compare.Data"), FloatM(70e-9), 1e-12);
                    ds1.AdjustTiming(pins, "WFTable0.WTR0.Compare.Data", FloatM(66e-9));  

                    //Incremental Resolve
                    UTL::Pattern Pat1("Pat1");
                    CHECK(Pat1.Valid());
                    UTL::StringS vec_data;
                    for (ii = 0; ii < 11; ii++) {
                        vec_data = Pat1.GetAliasData(ii);
                        vec_data[13] = 'L';
                        Pat1.SetAliasData(ii, vec_data);    
                    }
                    ((BaseSymbol *)patsetup) -> ExecPrep();
                    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                    for (ii = 0; ii < 11; ii++) {
                        vec_data = Pat1.GetAliasData(ii);
                        vec_data[13] = 'H';
                        Pat1.SetAliasData(ii, vec_data);    
                    }
                    ((BaseSymbol *)patsetup) -> ExecPrep();
                    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
                    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
                    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);

    
  
                }
            }                      
        }
        // Start of SyncToActiveSite() testing
        UTL_GateModelDriverCalls(false); // Needed for SetActivePins() calls below
        Sites SaveSites = ActiveSites; // Save the active sites before changing it
        PD::ResAllocatorManager::ReportPatSetup(0, wfc_id);

        for (SiteIter sIter = SaveSites.Begin(); !sIter.End(); ++sIter) {
            RunTime.SetActiveSites(*sIter);
            WCM->ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT);
            WCM->SyncToActiveSites(); // Sync to currently active site

        }
        RunTime.SetActiveSites(SaveSites); //  Restore the active sites
       WCM->ProcessEvent(wfc_id, UTL_WFC_EXECUTE_EVENT);

        PinML pins_00_01("P000+P001");
        RunTime.SetActiveSites(SITE_1);
        usetup.SetActivePins(pins_00_01);
        WCM->SyncToActiveSites();
        RunTime.SetActiveSites(SaveSites); //  Restore the active sites
        WCM->SyncToActiveSites();

        UTL_GateModelDriverCalls(true);


    }
    std::cout << "End of TEST(DIGTest1)" << std::endl;
}

TEST(DIGTest2)
{
    std::cout << std::endl << "Begin of TEST(DIGTest2)" << std::endl;
    
    int setup_num = 1, pin, ii, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfc1.Valid() && (patsetup != NULL));
    
    if (wfc1.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();  // causes timing callback to happen

            CHECK(pd_TestCompileInfoGoldFile(wfc) == true);
            CHECK(pd_TestTimingValidateGoldFile(wfc, patsetup) == true);
            pd_DumpFiles(WCM, wfc, patsetup);  // This is gated by DumpDebugDumps global variable  
            // Test PD::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 16);
            for (pin = 0; pin < 16; pin++)
                CHECK(wfc -> IsValidPgid(pin));            
            CHECK(wfc -> GetNumSlices() == 1);
            PD::WFCompilerSlice *wfc_slice = wfc -> GetSlice(0);
            CHECK(wfc_slice != NULL);
            if (wfc_slice != NULL) {
                CHECK(wfc_slice -> GetID() == wfc -> GetID());
                CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                CHECK(wfc_slice -> GetSliceIndex() == 0);
                for (pin = 0; pin < 16; pin++) {
                    CHECK(wfc_slice -> IsValidPgid(pin)); 
                    CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                } 
                CHECK(wfc_slice -> GetParentName() != NULL);
                if (wfc_slice -> GetParentName() != NULL)
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0); 
                CHECK(wfc_slice -> GetNumGroups() == 2);  // 2 WFCGroups for 2 WFTRefs
                for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                    const PD::WFCGroup *group = wfc_slice -> GetGroup(ii);
                    CHECK(group != NULL);
                    if ((group != NULL) && (group -> IsPeriodDash() == false)) {
                        CHECK(group -> GetLocalExprId() >= 0);
                        CHECK(group -> GetPeriod() >= 20e-9);
                    }
                }
                std::vector<std::vector<int> > pin_wftags(16);
                for (pin = 0; pin < 16; pin++) {
                    int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                    if (CheckValidPin(pin)) {
                        for (ii = 0; ii < nagroups; ii++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                if (agroup -> IsPeriodDash() == false)
                                    CHECK(agroup -> GetLSBits() != 0);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 2); // 2 WFTRefs
                    }
                    else
                        CHECK(nagroups == 0);
                }
                for (pin = 0; pin < 16; pin++)
                    if (CheckValidPin(pin))
                        CHECK(wfc -> GetPinModeRow(pin) != NULL);
                    else
                        CHECK(wfc -> GetPinModeRow(pin) == NULL);
                CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);

                PD::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                CHECK(RA_slice != NULL);
                if (RA_slice != NULL) {
                    const PD::ResAllocator *RA = RA_slice -> GetParent();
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
                    CHECK(RA_slice -> GetNumPins() == 16);
                    for (pin = 0; pin < 16; pin++) {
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
                    int ngroups = wfc_slice -> GetNumGroups();
                    // Test Period memory
                    for (int ii = 0; ii < ngroups; ii++) {
                        const WFCGroup *group = wfc_slice -> GetGroup(ii);
                        if (group != NULL) {
                            UTLWFTNameSupport wftname = group -> GetWFTName();
                            int lid = group -> GetLocalExprId();
                            if ((lid >= 0) && wftname.Valid()) {
                                int pltsa = RA_slice -> GetPeriodLTSA(wfc_slice -> GetWFCompilerId(), wftname);
                                FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                CHECK(CheckPeriod("AllPins", pltsa, fval));
                            }
                        }
                    }
                    // Test Marker memory
                    for (int pin = 0; pin < 16; pin++) {
                        int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                        for (int ag = 0; ag < nagroups; ag++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                            if (agroup != NULL) {
                                int wagid = agroup -> GetWFTAliasGroupId();
                                CHECK(wagid >= 0);
                                int lts = RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, wagid);
                                CHECK(lts >= 0);
                                for (ii = 0; ii < PD::NMarkers; ii++) {
                                    int lid = agroup -> GetLocalExprId(PD::PD_Marker(ii));
                                    if (lid >= 0) {
                                        FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                        CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                    }
                                }
                            }
                        }
                    
                    }    
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);                                                           
                    for (int loop = 0; loop < 3; loop++) {
                        // Test Period memory
                        if (loop == 0) {                        // Build a stored state
                            pd_ClearTiming(wfc1.GetPins());             // clear marker and period memory
                            CHECK(PD::ResAllocatorManager::ProcessSSEvent(UTL_SS_CREATE, setup_num + 10) == true);
                            CHECK(PD::ResAllocatorManager::ProcessSSEvent(UTL_SS_OPEN, setup_num + 10) == true);
                            setup_mcl.Execute();                        // causes timing callback to happen
                            CHECK(PD::ResAllocatorManager::ProcessSSEvent(UTL_SS_CLOSE, setup_num + 10) == true);
                        }
                        else if (loop == 1) {                   // Execute the stored state
                            pd_ClearTiming(wfc1.GetPins());             // clear marker and period memory
                            CHECK(PD::ResAllocatorManager::ProcessSSEvent(UTL_SS_EXECUTE, setup_num + 10) == true);
                        }
                        else if (loop == 2)                     // Remove the stored state
                            CHECK(PD::ResAllocatorManager::ProcessSSEvent(UTL_SS_DELETE, setup_num + 10) == true);
        
                    } 
                }
            }                      
        }
    }
    std::cout << "End of TEST(DIGTest2)" << std::endl;
}
extern void pd_SetKAPTestEnable(bool ena);                      // defined in PD_ResourceAllocator.cpp
extern unsigned int pd_GetKAPTestErrors(bool reset);            // defined in PD_ResourceAllocator.cpp

TEST(DIGTest3)
{
    std::cout << std::endl << "Begin of TEST(DIGTest3)" << std::endl;
    
    int setup_num = 2, pin, ii, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfc1.Valid() && (patsetup != NULL));
    
    if (wfc1.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute(); // causes timing callback to happen

            CHECK(pd_TestCompileInfoGoldFile(wfc) == true);
            CHECK(pd_TestTimingValidateGoldFile(wfc, patsetup) == true);
            pd_DumpFiles(WCM, wfc, patsetup);   // This is gated by DumpDebugDumps global variable  
            // Test PD::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 16);
            for (pin = 0; pin < 16; pin++)
                CHECK(wfc -> IsValidPgid(pin));            
            CHECK(wfc -> GetNumSlices() == 1);
            PD::WFCompilerSlice *wfc_slice = wfc -> GetSlice(0);
            CHECK(wfc_slice != NULL);
            if (wfc_slice != NULL) {
                CHECK(wfc_slice -> GetID() == wfc -> GetID());
                CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                CHECK(wfc_slice -> GetSliceIndex() == 0);
                for (pin = 0; pin < 16; pin++) {
                    CHECK(wfc_slice -> IsValidPgid(pin)); 
                    CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                } 
                CHECK(wfc_slice -> GetParentName() != NULL);
                if (wfc_slice -> GetParentName() != NULL)
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0); 
                CHECK(wfc_slice -> GetNumGroups() == 2);
                for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                    const PD::WFCGroup *group = wfc_slice -> GetGroup(ii);
                    CHECK(group != NULL);
                    if ((group != NULL) && (group -> IsPeriodDash() == false)) {
                        CHECK(group -> GetLocalExprId() >= 0);
                        CHECK(group -> GetPeriod() >= 20.0e-9);
                    }
                }
                std::vector<std::vector<int> > pin_wftags(16);
                for (pin = 0; pin < 16; pin++) {
                    int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                    if (CheckValidPin(pin)) {
                        for (ii = 0; ii < nagroups; ii++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                if (agroup -> IsPeriodDash() == false)
                                    CHECK(agroup -> GetLSBits() != 0);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 3);
                    }
                    else
                        CHECK(nagroups == 0);
                }
                for (pin = 0; pin < 16; pin++)
                    if (CheckValidPin(pin))
                        CHECK(wfc -> GetPinModeRow(pin) != NULL);
                    else
                        CHECK(wfc -> GetPinModeRow(pin) == NULL);
                CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);

                PD::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                CHECK(RA_slice != NULL);
                if (RA_slice != NULL) {
                    const PD::ResAllocator *RA = RA_slice -> GetParent();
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
                        CHECK(strcmp(RA_slice -> GetParentName(), "Custom") == 0);
                    CHECK(RA_slice -> GetSliceIndex() == 0);
                    CHECK(RA_slice -> GetSlice().GetDomainId() == 0);
                    CHECK(RA_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(RA_slice -> GetNumPins() == 16);
                    for (pin = 0; pin < 16; pin++) {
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
                    int ngroups = wfc_slice -> GetNumGroups();
                    // Test Period memory
                    for (int ii = 0; ii < ngroups; ii++) {
                        const WFCGroup *group = wfc_slice -> GetGroup(ii);
                        if (group != NULL) {
                            UTLWFTNameSupport wftname = group -> GetWFTName();
                            int lid = group -> GetLocalExprId();
                            if ((lid >= 0) && wftname.Valid()) {
                                int pltsa = RA_slice -> GetPeriodLTSA(wfc_slice -> GetWFCompilerId(), wftname);
                                FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                CHECK(CheckPeriod("AllPins", pltsa, fval));
                            }
                        }
                    }
                    // Test Marker memory
                    for (int pin = 0; pin < 16; pin++) {
                        int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                        for (int ag = 0; ag < nagroups; ag++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                            if (agroup != NULL) {
                                int wagid = agroup -> GetWFTAliasGroupId();
                                CHECK(wagid >= 0);
                                int lts = RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, wagid);
                                CHECK(lts >= 0);
                                for (ii = 0; ii < PD::NMarkers; ii++) {
                                    int lid = agroup -> GetLocalExprId(PD::PD_Marker(ii));
                                    if (lid >= 0) {
                                        FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                        CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                    }
                                }
                            }
                        }
                    
                    }    
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0); 

                    UTL_GateModelDriverCalls(true);
                    pd_SetKAPTestEnable(true);
                    UTL_DRIVER_MANAGER::SetExtendedValidation(true);
                    UTL_BurstManager::instance() -> SetActive(wfc_id);
                    UTLBurstExecSupport::SetActiveKAP("PatKap"); 
                    UTLBurstExecSupport::ActivateBurst("Pat3", "Dummy1", 40, false);
                    pd_GetKAPTestErrors(true); 
                    setup_mcl.Execute();
                    pd_SetKAPTestEnable(false);                                                        
                }
            }                      
        }
    }
    std::cout << "End of TEST(DIGTest3)" << std::endl;
}

TEST(StressTest1)
{
    std::cout << std::endl << "Begin of TEST(StressTest1)" << std::endl;
    
    int setup_num = 3, pin, ii, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfc1.Valid() && (patsetup != NULL));
    
    if (wfc1.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();
    
            CHECK(pd_TestCompileInfoGoldFile(wfc) == true);
            CHECK(pd_TestTimingValidateGoldFile(wfc, patsetup) == true);
            pd_DumpFiles(WCM, wfc, patsetup); // This is gated by DumpDebugDumps global variable  
            // Test PD::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 16);
            for (pin = 0; pin < 16; pin++)
                CHECK(wfc -> IsValidPgid(pin));            
            CHECK(wfc -> GetNumSlices() == 1);
            PD::WFCompilerSlice *wfc_slice = wfc -> GetSlice(0);
            CHECK(wfc_slice != NULL);
            if (wfc_slice != NULL) {
                CHECK(wfc_slice -> GetID() == wfc -> GetID());
                CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                CHECK(wfc_slice -> GetSliceIndex() == 0);
                for (pin = 0; pin < 16; pin++) {
                    CHECK(wfc_slice -> IsValidPgid(pin)); 
                    CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                } 
                CHECK(wfc_slice -> GetParentName() != NULL);
                if (wfc_slice -> GetParentName() != NULL)
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0); 
                CHECK(wfc_slice -> GetNumGroups() == 64); // 64 WFCGroups for 64 WFTRefs
                for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                    const PD::WFCGroup *group = wfc_slice -> GetGroup(ii);
                    CHECK(group != NULL);
                    if ((group != NULL) && (group -> IsPeriodDash() == false)) {
                        CHECK(group -> GetLocalExprId() >= 0);
                        CHECK(group -> GetPeriod() >= 20.0e-9);
                    }
                }
                std::vector<std::vector<int> > pin_wftags(16);
                for (pin = 0; pin < 16; pin++) {
                    int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                    if (CheckValidPin(pin)) {
                        for (ii = 0; ii < nagroups; ii++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                if (agroup -> IsPeriodDash() == false)
                                    CHECK(agroup -> GetLSBits() != 0);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 64); // 64 WFTRefs
                    }
                    else
                        CHECK(nagroups == 0);
                }
                for (pin = 0; pin < 16; pin++)
                    if (CheckValidPin(pin))
                        CHECK(wfc -> GetPinModeRow(pin) != NULL);
                    else
                        CHECK(wfc -> GetPinModeRow(pin) == NULL);
                CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);

                PD::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                CHECK(RA_slice != NULL);
                if (RA_slice != NULL) {
                    const PD::ResAllocator *RA = RA_slice -> GetParent();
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
                    CHECK(RA_slice -> GetNumPins() == 16);
                    for (pin = 0; pin < 16; pin++) {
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
                    int ngroups = wfc_slice -> GetNumGroups();
                    // Test Period memory
                    for (int ii = 0; ii < ngroups; ii++) {
                        const WFCGroup *group = wfc_slice -> GetGroup(ii);
                        if (group != NULL) {
                            UTLWFTNameSupport wftname = group -> GetWFTName();
                            int lid = group -> GetLocalExprId();
                            if ((lid >= 0) && wftname.Valid()) {
                                int pltsa = RA_slice -> GetPeriodLTSA(wfc_slice -> GetWFCompilerId(), wftname);
                                FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                CHECK(CheckPeriod("AllPins", pltsa, fval));
                            }
                        }
                    }
                    // Test Marker memory
                    for (int pin = 0; pin < 16; pin++) {
                        int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                        for (int ag = 0; ag < nagroups; ag++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                            if (agroup != NULL) {
                                int wagid = agroup -> GetWFTAliasGroupId();
                                CHECK(wagid >= 0);
                                int lts = RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, wagid);
                                CHECK(lts >= 0);
                                for (ii = 0; ii < PD::NMarkers; ii++) {
                                    int lid = agroup -> GetLocalExprId(PD::PD_Marker(ii));
                                    if (lid >= 0) {
                                        FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                        CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                    }
                                }
                            }
                        }
                    
                    }    
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 2);
		    unsigned int rpti_val = RA_slice -> GetRPTI(0);
		    
                    // Add a repeat
                    RA_slice -> ModifyRPTI(0, 1500000, 0);
                    CHECK(RA_slice -> GetRPTIAddr().size() == 3); 
                    // Remove a repeat                                                          
                    RA_slice -> ModifyRPTI(0, 0, 1500000);
                    CHECK(RA_slice -> GetRPTIAddr().size() == 2); 
		    
		    PD::ResAllocatorManager *RAM = PD::ResAllocatorManager::instance();
		    std::vector<int> PgidToSigIdVec = RAM -> GetPgidToSignalIdVector();
		    CHECK(PgidToSigIdVec.size() == 16);
                                                              
                }
            }                      
        }
    }
    std::cout << "End of TEST(StressTest1)" << std::endl;
}

TEST(MTDTest1)
{
    std::cout << std::endl << "Begin of TEST(MTDTest1)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("PD3xMTDAdapterBoard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        CHECK(EV_CURTP->GetActiveLoadboard()->GetName() == std::string("PD3xMTDAdapterBoard"));
    }
    
    int setup_num = 4, pin, ii, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfc1.Valid() && (patsetup != NULL));
    
    if (wfc1.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute(); // causes timing callback to happen
    
            CHECK(pd_TestCompileInfoGoldFile(wfc) == true);
            CHECK(pd_TestTimingValidateGoldFile(wfc, patsetup) == true);
            pd_DumpFiles(WCM, wfc, patsetup); // This is gated by DumpDebugDumps global variable  
            // Test PD::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 16);
            for (pin = 0; pin < 16; pin++)
                CHECK(wfc -> IsValidPgid(pin));

            int nslice = wfc -> GetNumSlices();
            CHECK(nslice == 4);
            for ( int sl = 0; sl < nslice; sl++) {
                int start_pin = sl * 4;
                PD::WFCompilerSlice *wfc_slice = wfc -> GetSlice(sl);
                CHECK(wfc_slice != NULL);
                if (wfc_slice != NULL) {
                    CHECK(wfc_slice -> GetID() == wfc -> GetID());
                    CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                    CHECK(wfc_slice -> GetSlice().GetDomainId() != 0);
                    CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                    CHECK(wfc_slice -> GetSliceIndex() == sl);
                    for (pin = start_pin; pin < start_pin+4; pin++) {
                        CHECK(wfc_slice -> IsValidPgid(pin)); 
                        CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                    } 
                    CHECK(wfc_slice -> GetParentName() != NULL);
                    if (wfc_slice -> GetParentName() != NULL)
                        CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0); 
                    CHECK(wfc_slice -> GetNumGroups() == 1); // 1 WFCGroups for 1 WFTRefs
                    for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                        const PD::WFCGroup *group = wfc_slice -> GetGroup(ii);
                        CHECK(group != NULL);
                        if ((group != NULL) && (group -> IsPeriodDash() == false)) {
                            CHECK(group -> GetLocalExprId() >= 0);
                            CHECK(group -> GetPeriod() >= 20.0e-9);
                        }
                    }
                    std::vector<std::vector<int> > pin_wftags(16);
                    for (pin = start_pin; pin < start_pin+4; pin++) {
                        int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                        if (CheckValidPin(pin)) {
                            for (ii = 0; ii < nagroups; ii++) {
                                const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                                if (agroup != NULL) {
                                    pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                    CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                    if (agroup -> IsPeriodDash() == false)
                                        CHECK(agroup -> GetLSBits() != 0);
                                }
                            }
                            CHECK(pin_wftags[pin].size() == 1); // 1 WFTRefs
                        }
                        else
                            CHECK(nagroups == 0);
                    }
                    for (pin = start_pin; pin < start_pin+4; pin++) {
                        if (CheckValidPin(pin))
                            CHECK(wfc -> GetPinModeRow(pin) != NULL);
                        else
                            CHECK(wfc -> GetPinModeRow(pin) == NULL);
                    }
                    CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                    CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);

                    PD::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                    CHECK(RA_slice != NULL);
                    if (RA_slice != NULL) {
                        const PD::ResAllocator *RA = RA_slice -> GetParent();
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
                        CHECK(RA_slice -> GetSlice().GetDomainId() != 0);
                        CHECK(RA_slice -> GetSlice().GetDataRatio() == 1);
                        CHECK(RA_slice -> GetNumPins() == (4 * (sl + 1)));
                        for (pin = start_pin; pin < start_pin+4; pin++) {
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
                        CHECK(vcount == 1);
                        const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                        CHECK(rpti.size() == 0);                                                           
                    }
                }
            }                      
        }
    }
    std::cout << "End of TEST(MTDTest1)" << std::endl;
}

static int pdFindWFIndex(const char *wftref, EVO_PatSetup *setup)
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
    std::cout << std::endl << "Begin of TEST(CompressTest1)" << std::endl;
    EV_CURTP -> SetSSFlag(FALSE);
    
    int setup_num = 8, pin, ii, vcount;
    UTL::PatternSetup usetup(SetupNames[setup_num]);
    CHECK(usetup.Valid());
    unsigned int wfc_id = usetup.GetIdentifier();
    UTLWFCompilerSupport wfc1(wfc_id);
    
    EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup != NULL)
        ((BaseSymbol *)patsetup) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfc1.Valid() && (patsetup != NULL));
    
    if (wfc1.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id);
        CHECK(wfc != NULL);
        if (wfc != NULL) {
            CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
            CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            EV_Mcl &setup_mcl = patsetup -> GetMcl();
            setup_mcl.Execute();  // causes timing callback to happen

            //CHECK(pd_TestCompileInfoGoldFile(wfc) == true); // Mahesh revisit
            pd_DumpFiles(WCM, wfc, patsetup);  // This is gated by DumpDebugDumps global variable  
            // Test PD::WFCompiler content
            CHECK(wfc -> GetNumPgids() == 16);
            for (pin = 0; pin < 16; pin++)
                CHECK(wfc -> IsValidPgid(pin));            
            CHECK(wfc -> GetNumSlices() == 1);
            PD::WFCompilerSlice *wfc_slice = wfc -> GetSlice(0);
            CHECK(wfc_slice != NULL);
            if (wfc_slice != NULL) {
                CHECK(wfc_slice -> GetID() == wfc -> GetID());
                CHECK(wfc_slice -> GetWFCompilerId() == wfc -> GetWFCompilerId());
                CHECK(wfc_slice -> GetSlice().GetDomainId() == 0);
                CHECK(wfc_slice -> GetSlice().GetDataRatio() == 1);
                CHECK(wfc_slice -> GetSliceIndex() == 0);
                for (pin = 0; pin < 16; pin++) {
                    CHECK(wfc_slice -> IsValidPgid(pin)); 
                    CHECK(wfc_slice -> GetMasterPin(pin) >= 0);
                } 
                CHECK(wfc_slice -> GetParentName() != NULL);
                if (wfc_slice -> GetParentName() != NULL)
                    CHECK(strcmp(wfc_slice -> GetParentName(), SetupNames[setup_num]) == 0); 
                CHECK(wfc_slice -> GetNumGroups() == 4);  // 4 WFCGroups for 4 WFTRefs
                for (ii = 0; ii < wfc_slice -> GetNumGroups(); ii++) {
                    const PD::WFCGroup *group = wfc_slice -> GetGroup(ii);
                    CHECK(group != NULL);
                    if ((group != NULL) && (group -> IsPeriodDash() == false)) {
                        CHECK(group -> GetLocalExprId() >= 0);
                        CHECK(group -> GetPeriod() >= 20e-9);
                    }
                }
                std::vector<std::vector<int> > pin_wftags(16);
                for (pin = 0; pin < 16; pin++) {
                    int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                    if (CheckValidPin(pin)) {
                        for (ii = 0; ii < nagroups; ii++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ii);
                            if (agroup != NULL) {
                                pin_wftags[pin].push_back(agroup -> GetWFTAliasGroupId());
                                CHECK(agroup -> GetWFTAliasGroupId() >= 0);
                                if (agroup -> IsPeriodDash() == false)
                                    CHECK(agroup -> GetLSBits() != 0);
                            }
                        }
                        CHECK(pin_wftags[pin].size() == 4); // 4 WFTRefs
                    }
                    else
                        CHECK(nagroups == 0);
                }
                for (pin = 0; pin < 16; pin++)
                    if (CheckValidPin(pin))
                        CHECK(wfc -> GetPinModeRow(pin) != NULL);
                    else
                        CHECK(wfc -> GetPinModeRow(pin) == NULL);
                CHECK(wfc_slice -> GetPeriodMCLHandle() >= 0);
                CHECK(wfc_slice -> GetMarkerMCLHandle() >= 0);

                PD::ResAllocatorSlice *RA_slice = wfc_slice -> GetResourceAllocator();
                CHECK(RA_slice != NULL);
                if (RA_slice != NULL) {
                    const PD::ResAllocator *RA = RA_slice -> GetParent();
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
                    CHECK(RA_slice -> GetNumPins() == 16);
                    for (pin = 0; pin < 16; pin++) {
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
                    const std::map<unsigned int, int> &rpti = RA_slice -> GetRPTIAddr();
                    CHECK(rpti.size() == 0);                                                           
                    int ngroups = wfc_slice -> GetNumGroups();
                    // Test Period memory
                    for (int ii = 0; ii < ngroups; ii++) {
                        const WFCGroup *group = wfc_slice -> GetGroup(ii);
                        if (group != NULL) {
                            UTLWFTNameSupport wftname = group -> GetWFTName();
                            int lid = group -> GetLocalExprId();
                            if ((lid >= 0) && wftname.Valid()) {
                                int pltsa = RA_slice -> GetPeriodLTSA(wfc_slice -> GetWFCompilerId(), wftname);
                                FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                CHECK(CheckPeriod("AllPins", pltsa, fval));
                            }
                        }
                    }
                    // Test Marker memory
                    for (int pin = 0; pin < 16; pin++) {
                        int nagroups = wfc_slice -> GetNumAliasGroups(pin);
                        for (int ag = 0; ag < nagroups; ag++) {
                            const PD::AliasGroup *agroup = wfc_slice -> GetGroup(pin, ag);
                            if (agroup != NULL) {
                                int wagid = agroup -> GetWFTAliasGroupId();
                                CHECK(wagid >= 0);
                                int lts = RA_slice -> GetLTSA(wfc_slice -> GetWFCompilerId(), pin, wagid);
                                CHECK(lts >= 0);
                                for (ii = 0; ii < PD::NMarkers; ii++) {
                                    int lid = agroup -> GetLocalExprId(PD::PD_Marker(ii));
                                    if (lid >= 0) {
                                        FloatM fval = wfc1.GetLocalExpression(lid).GetFloatValue();
                                        CHECK(CheckTiming(UTL_GetPinMLFromPgid(pin), ii, lts, fval));
                                    }
                                }
                            }
                        }
                    
                    }
		    int wf_index = pdFindWFIndex("T2", patsetup);
		    patsetup -> SetDisableCompression(wf_index, true);
		    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
		    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
		    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
		    wfc_slice = wfc -> GetSlice(0);
		    PD::ResAllocatorSlice *RA_slice = (wfc_slice != NULL) ? wfc_slice -> GetResourceAllocator() : NULL;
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
                        CHECK(vcount == 4); // Incremental resolve will not shrink usage
                    }
		    // force it to fully restore
		    RA_slice -> ForceFullTimingResolve();
		    CHECK(wfc -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
		    CHECK(wfc -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
		    CHECK(wfc -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
                    if (RA_slice != NULL) {
                        const std::vector<int> &gts = RA_slice -> GetGlobalTimesets();
                        vcount = CountValid(gts, 0, 63);
                        //CHECK(vcount == 3); // Mahesh revisit
                    }
		          
                }
            }                      
        }
    }
    std::cout << "End of TEST(CompressTest1)" << std::endl;
}

TEST(NegativeTests)
{
    std::cout << std::endl << "Begin of TEST(NegativeTests)" << std::endl;
    Loadboard* lb = (Loadboard *)TR_FindSymbol("PD3xSTDAdapterBoard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        CHECK(EV_CURTP->GetActiveLoadboard()->GetName() == std::string("PD3xSTDAdapterBoard"));
    }

    int setup_num = 3;
    UTL::PatternSetup usetup1(SetupNames[setup_num]);
    CHECK(usetup1.Valid());
    unsigned int wfc_id1 = usetup1.GetIdentifier();
    UTLWFCompilerSupport wfcs1(wfc_id1);
    
    EVO_PatSetup *patsetup1 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup1 != NULL)
        ((BaseSymbol *)patsetup1) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfcs1.Valid() && (patsetup1 != NULL));
    
    if (wfcs1.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM1 = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc1 = WCM1 -> GetWFCompiler(wfc_id1);
        CHECK(wfc1 != NULL);
        if (wfc1 != NULL) {               
            UTL_GateModelDriverCalls(false);
    
            // Invalid Period expression error
            patsetup1 -> SetWaveformTable(0, 0, "StressTable_Err1");       
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);           
            patsetup1 -> SetWaveformTable(0, 0, "StressT0");               // Restore
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);
    
            // Invalid timing expressions
            patsetup1 -> SetWaveformTable(0, 0, "StressTable_Err2");          
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);           
            patsetup1 -> SetWaveformTable(0, 0, "StressT0");               // Restore
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
    
            // Invalid compare format 
            patsetup1 -> SetWaveformTable(0, 0, "StressTable_Err3");         
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);           
            patsetup1 -> SetWaveformTable(0, 0, "StressT0");               // Restore
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
    
            // Exceeding 4 central strobes 
            patsetup1 -> SetWaveformTable(0, 0, "StressTable_Err5");          
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == false);
            patsetup1 -> SetWaveformTable(0, 0, "StressT0");               // Restore     
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true); 
    
            // Period constraunt violation 
            patsetup1 -> SetWaveformTable(0, 0, "StressTable_Err6");          
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);           
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);          
            EV_Mcl &setup_mcl1 = patsetup1 -> GetMcl();
            setup_mcl1.Execute();            
            patsetup1 -> SetWaveformTable(0, 0, "StressT0");               // Restore
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);          
    
           // Marker constraunt violation 
            patsetup1 -> SetWaveformTable(0, 0, "StressTable_Err7");          
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);           
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);          
            EV_Mcl &setup_mcl2 = patsetup1 -> GetMcl();
            setup_mcl2.Execute();            
            patsetup1 -> SetWaveformTable(0, 0, "StressT0");               // Restore
            ((BaseSymbol *)patsetup1) -> ExecPrep();
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true); 
            CHECK(wfc1 -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);         

            // Invalid pin modes    
            EVM_PinModes *pin_modes = patsetup1 -> GetPinModesControl();
            if (pin_modes != NULL) {
               // Drive mode
                pin_modes -> SetRowCell(0, EV_PM_DRIVE, "Drv:DriveLow");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);                
                pin_modes -> SetRowCell(0, EV_PM_DRIVE, "Drv:DriveHigh");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DRIVE, "Drv:DriveOn");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DRIVE, "Drv:DriveOff"); // Restore
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 

               // Compare mode
                pin_modes -> SetRowCell(0, EV_PM_COMPARE, "Cmp:SrcSync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_COMPARE, "Cmp:Pattern"); // Restore
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 

                // Load mode
                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:VTT");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:HVTT");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_TERMINATION, "Term:Off"); // Restore
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 

               // Mux mode
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:DualPin");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:QuadPin");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_MUX, "Mux:None"); // Restore
                
                // Diff mode
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Input");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Output");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:Bidirect");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_DIFF, "Diff:None"); // Restore
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);

                // Clock mode
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C0_Sync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C1_Sync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C2_Sync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C3_Sync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C0_ASync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C1_ASync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C2_ASync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:C3_ASync");
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
                pin_modes -> SetRowCell(0, EV_PM_CLK_SOURCE, "Clk:T0"); // Restore
                CHECK(wfc1 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true);                                                            
            }
            UTL_GateModelDriverCalls(true);
            
        }
    }

    // Invalid number of global timesets (>64)
    setup_num = 5;
    UTL::PatternSetup usetup3(SetupNames[setup_num]);
    CHECK(usetup3.Valid());
    unsigned int wfc_id3 = usetup3.GetIdentifier();
    UTLWFCompilerSupport wfcs3(wfc_id3);
    
    EVO_PatSetup *patsetup3 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup3 != NULL)
        ((BaseSymbol *)patsetup3) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfcs3.Valid() && (patsetup3 != NULL));
    
    if (wfcs3.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM3 = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc3 = WCM3 -> GetWFCompiler(wfc_id3);
        CHECK(wfc3 != NULL);
        if (wfc3 != NULL) {
            CHECK(wfc3 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
            CHECK(wfc3 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == false); 
        }
    }

    // Invalid drive format
    setup_num = 6;
    UTL::PatternSetup usetup4(SetupNames[setup_num]);
    CHECK(usetup4.Valid());
    unsigned int wfc_id4 = usetup4.GetIdentifier();
    UTLWFCompilerSupport wfcs4(wfc_id4);
    
    EVO_PatSetup *patsetup4 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup4 != NULL)
        ((BaseSymbol *)patsetup4) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfcs4.Valid() && (patsetup4 != NULL));
    
    if (wfcs4.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM4 = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc4 = WCM4 -> GetWFCompiler(wfc_id4);
        CHECK(wfc4 != NULL);
        if (wfc4 != NULL) {
            CHECK(wfc4 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false); 
        }
    }

    // Max RPTI
    setup_num = 7;
    UTL::PatternSetup usetup5(SetupNames[setup_num]);
    CHECK(usetup5.Valid());
    unsigned int wfc_id5 = usetup5.GetIdentifier();
    UTLWFCompilerSupport wfcs5(wfc_id5);
    
    EVO_PatSetup *patsetup5 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup5 != NULL)
        ((BaseSymbol *)patsetup5) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfcs5.Valid() && (patsetup5 != NULL));
    
    if (wfcs5.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM5 = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc5 = WCM5 -> GetWFCompiler(wfc_id5);
        CHECK(wfc5 != NULL);
        if (wfc5 != NULL) {
            CHECK(wfc5 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == true); 
	    CHECK(wfc5 -> ProcessEvent(UTL_WFC_COMPILE_EVENT) == true);
	    CHECK(wfc5 -> ProcessEvent(UTL_WFC_EXECUTE_EVENT) == true);
            CHECK(wfc5 -> GetNumSlices() == 1);
            PD::WFCompilerSlice *wfc_slice5 = wfc5 -> GetSlice(0);
            CHECK(wfc_slice5 != NULL);
            if (wfc_slice5 != NULL) {
                PD::ResAllocatorSlice *RA_slice5 = wfc_slice5 -> GetResourceAllocator();
                CHECK(RA_slice5 != NULL);
                if (RA_slice5 != NULL) {
		    RA_slice5 -> ModifyRPTI(0, 2001030, 0);
		    RA_slice5 -> ModifyRPTI(0, 2001020, 2001030);
		}
	    }
        }
    }

    // Invalid MTD tester channel assignments
    lb = (Loadboard *)TR_FindSymbol("PD3xErrAdapterBoard", EV_LOADBOARD);
    CHECK(lb != NULL);
    if (lb != NULL) {
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );
        CHECK(EV_CURTP->GetActiveLoadboard()->GetName() == std::string("PD3xErrAdapterBoard"));
    }
    
    setup_num = 4;
    UTL::PatternSetup usetup2(SetupNames[setup_num]);
    CHECK(usetup2.Valid());
    unsigned int wfc_id2 = usetup2.GetIdentifier();
    UTLWFCompilerSupport wfcs2(wfc_id2);
    
    EVO_PatSetup *patsetup2 = (EVO_PatSetup *)TR_FindSymbol(SetupNames[setup_num]);
    if (patsetup2 != NULL)
        ((BaseSymbol *)patsetup2) -> ExecPrep(); // will ready generic WFCompiler - needed because this is an SUT
    CHECK(wfcs2.Valid() && (patsetup2 != NULL));
    
    if (wfcs2.Valid()) {
        // Call the PD_WFCompiler directly using the ProcessEvent method that the generic WFCompiler would use in an HUT or test program.
        PD::WFCompilerManager *WCM2 = PD::WFCompilerManager::instance();
        PD::WFCompiler *wfc2 = WCM2 -> GetWFCompiler(wfc_id2);
        CHECK(wfc2 != NULL);
        if (wfc2 != NULL) {
            CHECK(wfc2 -> ProcessEvent(UTL_WFC_RESOLVE_EVENT) == false);
        }
    }
    
    std::cout << "End of TEST(NegativeTests)" << std::endl;
}

// *****************************************************************************
// This test needs to the be next to last test. If adding a new PatternSetup to
// this suite, please add it above this test.

TEST(DestructorTest)
{
    std::cout << std::endl << "Begin of TEST(DestructorTest)" << std::endl;
    PD::WFCompilerManager *WCM = PD::WFCompilerManager::instance();
    int ii;
    for (ii = 0; ii < (sizeof(SetupNames)/sizeof(SetupNames[0])); ii++) {
        EVO_PatSetup *patsetup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii]);
        if (patsetup != NULL) {
            unsigned int wfc_id = patsetup -> GetDigitalId();
            PD::WFCompiler *wfc = WCM -> GetWFCompiler(wfc_id, false);
            CHECK(wfc != NULL);
            if (wfc != NULL) {
                delete wfc;
                CHECK(WCM -> GetWFCompiler(wfc_id, false) == NULL);
            }
        }
    }
    PD::ResAllocatorManager *RAM = PD::ResAllocatorManager::instance();
    CHECK(RAM != NULL);
    int num_ra = RAM -> GetNumResourceAllocators();
    CHECK(num_ra > 0);
    for (ii = 0; ii < num_ra; ii++)
        CHECK(RAM -> GetResourceAllocator(ii, false) == NULL);
    if (RAM != NULL)
        delete RAM;
    
    std::cout << "End   of TEST(DestructorTest)" << std::endl;
}


bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        UTL_GateModelDriverCalls(true);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("PD3xSTDAdapterBoard", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);

        int ii;
        for (ii = 0; ii < (sizeof(SetupNames) / sizeof(SetupNames[0])); ii++) {
            EVO_PatSetup *setup = (EVO_PatSetup *)TR_FindSymbol(SetupNames[ii], EV_PAT_SETUP);
            if (setup != NULL)
                setup -> ClearPatterns(); // causes PatternTranslate to happen
        }
        SetUnitTestCheckAdvisory(true);
    }

    return true;
}
bool PresetupPattern()
{
    {
        CompilePatterns("PD_WFCompilerTest.una", "PD");
        EVM_PinModes::InitializeEnum();
    }
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PD_WFCompilerTest.una", PresetupPattern, SetupForTests);
