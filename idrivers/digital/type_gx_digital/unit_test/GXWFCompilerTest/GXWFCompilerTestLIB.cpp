//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      GXWFCompilerTestLib.cpp
//
// Description:
//      Enginerring unit test for testing GX WFCompiler operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include <unit_test/LtxUtso.h>
#include "GX_WFCompiler.h"
#include "UNO_TestGroup.hxx"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"

namespace {
    bool systemFail = false;

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;

        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            FI2 = 25 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());

        // Set all pins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, -12001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }
}

// *****************************************************************************

bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------
bool IsSim() {
    return !IsOnTester();
}

//----------------------------------------------------------------------------
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

//----------------------------------------------------------------------------

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

int32 getTotalCycleCountFunc(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB;
    int32 val = reg.read(regAddr);
    return val;
}

static unsigned int getCSRBits(const PinML &pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    unsigned int ret = 0;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
        reg.setResource((*it1).GetTesterBusResourceItem());
        const int regAddr = LTXC::PHX_GX1::SEG1::STG::TG_CSR;
        ret |= reg.read(regAddr);
    }
    return ret;
}

static unsigned int get_TG_CSR_SAW_ERR(const PinML &pins)
{
    // The SAW_ERR due to period being modified while its used gets only flagged under resource 0 of the segment
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
    LTXC::Core::Resource res(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    unsigned int ret = 0;
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
        LTXC::Core::Resource rsrc(segItr.getFirstResourceItem());
        reg.setResource(segItr.getFirstResourceItem());
        const int regAddr = LTXC::PHX_GX1::SEG1::STG::TG_CSR;
        ret |= reg.read(regAddr);
    }
    return ret;
}

static void ClearTiming(const UTL::PinML &pins)
{
    using namespace LTXC;
    using namespace LTXC::PHX_GX1::SEG1::STG;
    using namespace LTXC::PHX_GX1::SEG1::PE;
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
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

static std::string ExecString;

TMResultM ExecPat()
{
    if (ExecString.size() > 0)
        return DIGITAL.TestPattern(ExecString.c_str());
    return TM_FAIL;
}

static bool HasReturnEdge(int ts_num, int pgid)
{
    static const int dig_clk_st1 = 32;
    static const int dig_clk_sp1 = dig_clk_st1 + 24;
    static const int dig_clk_st2 = dig_clk_st1 + 96;
    static const int dig_clk_sp2 = dig_clk_st2 + 24;
    if ((ts_num == 2) && (((pgid >= dig_clk_st1) && (pgid < dig_clk_sp1)) || ((pgid >= dig_clk_st2) && (pgid < dig_clk_sp2))))
        return false;
    static const int cus_clk_st1 = 64;
    static const int cus_clk_sp1 = cus_clk_st1 + 24;
    static const int cus_clk_st2 = cus_clk_st1 + 96;
    static const int cus_clk_sp2 = cus_clk_st2 + 24;
    if ((ts_num == 0) && (((pgid >= cus_clk_st1) && (pgid < cus_clk_sp1)) || ((pgid >= cus_clk_st2) && (pgid < cus_clk_sp2))))
        return false;
    return true;
}

static const int GB = 1;

// ***************************************************************************** 
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// ***************************************************************************** 

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    OpVar var("EnaSystemCheck");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping TEST(GXSystemCheckTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXSystemCheckTest)" << endl;

    FloatM LoLimit(1), HiLimit(6);
    FloatS FI1(1 mA), FI2(25 mA);
    TMResultM CheckEven = CheckConnectionResistance ("AllEvenPins", "AllOddPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckEven == TM_PASS);
    TMResultM CheckOdd = CheckConnectionResistance ("AllOddPins", "AllEvenPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckOdd == TM_PASS);
    if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed

    cout << "End of TEST(GXSystemCheckTest)" << endl;
}

// ***************************************************************************** 

TEST(GXMixedTestEven)
{
    OpVar var("EnaMixedEven");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Mixed tests (Even)" << endl;
        return;
    }
    cout << endl << "Start of GX WFCompiler Mixed tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixedSetupEven", EV_PAT_SETUP));

    UnitTestSetupObjects utso ("MixedEven","ACMask" , "DCMask", "MixedSetupEven", "MixedLevels");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllOddPins+DigClkPinsE");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        PinML logPins2("AllOddPins");
        logPins2 *= pins;
        utl_IPinML logIPins2 = UTL_GetInternalPinML(logPins2);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("MixedSetupEven");
        CHECK(patSetup.Valid());
        patSetup.SetActivePins(logPins);
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - SimpleFunc" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedSingleE"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 64;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SimpleFunc Test - TestPattern(\"MixedSingleE\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - MultiFunc" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 30, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("MultiFunc Test - TestPattern(\"MixedMultiE\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - ExpectFail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedFailE"), true, TM_FAIL);
        DLOG.Functional(logPins2, resultM, UTL_VOID, "FailMixed", UTL_VOID, 40, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 3;                  // One per WFTRef
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles) 
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins2, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins2.Begin(); !it1.End(); ++it1) {
                if ((*it1).Valid() == false) continue; // with next pin
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("ExpectFail Test - TestPattern(\"MixedFailE\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - MaskFails" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML clkPins("AllClkPins");
        patSetup.SetActivePins(clkPins);
        resultM = DIGITAL.TestPattern(StringS("MixedFailE"), true, TM_FAIL);
        DLOG.Functional(logPins2, resultM, UTL_VOID, "FailMixed", UTL_VOID, 50, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles) 
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins2, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins2.Begin(); !it1.End(); ++it1) {
                if ((*it1).Valid() == false) continue; // with next pin
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = (clkPins.Find(fPin) >= 0) ? 3 : 0;
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("ExpectFail Test - TestPattern(\"MixedFailE\")\n"));
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Mixed Mode Tests - Reload PinModes" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        patSetup.ReloadPinmodes();
        resultM = DIGITAL.TestPattern(StringS("MixedSingleE"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 64;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("Reload PinModes Test - TestPattern(\"MixedSingleE\")\n"));


        PinML searchPins("SearchOddPins");
        searchPins *= pins;
        utl_IPinML searchIPins = UTL_GetInternalPinML(searchPins);
        searchIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML searchClkPins("SearchOddClkPins");
        searchClkPins *= pins;
        utl_IPinML searchClkIPins = UTL_GetInternalPinML(searchClkPins);
        searchClkIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - MultiSearchDrive" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        ExecString = "MixedMultiE";
        CallbackFunction CB(ExecPat);
        Search drT0DataSearch;
        drT0DataSearch.SetAxis("MixedT0DrData");
        Search drT1DataSearch;
        drT1DataSearch.SetAxis("MixedT1DrData");
        Search drT2DataSearch;
        drT2DataSearch.SetAxis("MixedT2DrData");
        Search drT0ReturnSearch;
        drT0ReturnSearch.SetAxis("MixedT0DrReturn");
        Search drT1ReturnSearch;
        drT1ReturnSearch.SetAxis("MixedT1DrReturn");
        Search drT2ReturnSearch;
        drT2ReturnSearch.SetAxis("MixedT2DrReturn");

        resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("Drive Search Test - TestPattern(\"MixedMultiE\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            SiteIter s1;
            FloatM value;
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0DataSearch.Execute(SEARCH_BINARY);
                value = drT0DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT0DrData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT0DataSearch.Restore(false);

            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1DataSearch.Execute(SEARCH_BINARY);
                value = drT1DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT1DrData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT1DataSearch.Restore(false);

            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT2DataSearch.Execute(SEARCH_BINARY);
                value = drT2DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT2DrData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT2DataSearch.Restore(false);

            for (it1 = searchClkIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                if (HasReturnEdge(0, (*it1).GetPgid()) == false)
                    continue;
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0ReturnSearch.Execute(SEARCH_BINARY);
                value = drT0ReturnSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT0DrReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT0ReturnSearch.Restore(false);

            for (it1 = searchClkIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                if (HasReturnEdge(1, (*it1).GetPgid()) == false)
                    continue;
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1ReturnSearch.Execute(SEARCH_BINARY);
                value = drT1ReturnSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT1DrReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT1ReturnSearch.Restore(false);

            for (it1 = searchClkIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                if (HasReturnEdge(2, (*it1).GetPgid()) == false)
                    continue;
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT2ReturnSearch.Execute(SEARCH_BINARY);
                value = drT2ReturnSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT2DrReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT2ReturnSearch.Restore(false);
        }
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - MultiSearchCompare" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("Compare Search Test - TestPattern(\"MixedMultiE\")\n"));
 
        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            FloatM1D edge_vals;
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(searchPins, "MixedT0CpData", "MixedMultiE", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT0CpData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchPins, "MixedT1CpData", "MixedMultiE", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT1CpData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchPins, "MixedT2CpData", "MixedMultiE", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT2CpData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchClkPins, "MixedT0CpReturn", "MixedMultiE", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchClkIPins.Begin(); !it1.End(); ++it1) {
                if (HasReturnEdge(0, (*it1).GetPgid()) == false)
                    continue;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT0CpReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchClkPins, "MixedT1CpReturn", "MixedMultiE", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchClkIPins.Begin(); !it1.End(); ++it1) {
                if (HasReturnEdge(1, (*it1).GetPgid()) == false)
                    continue;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT1CpReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchClkPins, "MixedT2CpReturn", "MixedMultiE", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchClkIPins.Begin(); !it1.End(); ++it1) {
                if (HasReturnEdge(2, (*it1).GetPgid()) == false)
                    continue;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT2CpReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
        }

        if (IsOnTester()) {
                // Do HW negative tests
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Hardware Negative Tests" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;

            BoolM status;
            unsigned int csr_bits = 0;
            Search T0NegSearch;
            T0NegSearch.SetAxis("T0NegativeAxis");
            Search T1NegSearch;
            T1NegSearch.SetAxis("T1NegativeAxis");
            Search T2NegSearch;
            T2NegSearch.SetAxis("T2NegativeAxis");

            DIGITAL.StartPattern(StringS("MixedNegativeE"), true);                
            // Search object causes non-used period (in CPU loop) timing to be changed (but not fail)
            T1NegSearch.ExecuteStep(0); T1NegSearch.ExecuteStep(19); T1NegSearch.Restore(false);
            T2NegSearch.ExecuteStep(0); T2NegSearch.ExecuteStep(19); T2NegSearch.Restore(false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
            csr_bits = get_TG_CSR_SAW_ERR(pins) & 0xF0000000;
            CHECK(csr_bits == 0x00000000);
            if (ShowResults || (csr_bits != 0x00000000))
                fprintf(stdout, "Max Timing: TGCSR 0x%08X, Expected 0x%08X\n", csr_bits, 0x00000000);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("Update timing on unused tsets - TestPattern(\"MixedNegativeE\")\n"));
            T1NegSearch.Restore(false);
            T2NegSearch.Restore(false);
            drT1DataSearch.Restore(false);
            drT2DataSearch.Restore(false);
            drT1ReturnSearch.Restore(false);
            drT2ReturnSearch.Restore(false);
    
            // Test Period marker
            DIGITAL.StartPattern(StringS("MixedNegativeE"), true);                
            // Search object causes used period (in CPU loop) timing to be changed (but not fail)
            for (int zz = 0; zz < 1000; zz++)
                T0NegSearch.ExecuteStep(0);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(resultM == TM_PASS);
            CHECK(status == false);
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
            csr_bits = get_TG_CSR_SAW_ERR(pins) & 0xF0000000;
            CHECK(csr_bits == 0x80000000);
            if (ShowResults || (csr_bits != 0x80000000))
                fprintf(stdout, "Max Timing: TGCSR 0x%08X, Expected 0x%08X\n", csr_bits, 0x80000000);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("Update timing on used tset - TestPattern(\"MixedNegativeE\")\n"));
            T0NegSearch.Restore(false);

                        // Maximum timing (5 cycles - 5ns)
            Search T2NegDRVSearch;
            T2NegDRVSearch.SetAxis("T2NegDRVAxis");
            Search T2NegIOESearch;
            T2NegIOESearch.SetAxis("T2NegIOEAxis");
            Search T2NegSTBSearch;
            T2NegSTBSearch.SetAxis("T2NegSTBAxis");

            DIGITAL.StartPattern(StringS("MixedNegativeE"), true);                
            T2NegDRVSearch.ExecuteStep(19);                     // Search object causes compare timing on Tx to be loaded
            T2NegIOESearch.ExecuteStep(19);                     // Search object causes compare timing on Tx to be loaded
            T2NegSTBSearch.ExecuteStep(19);                     // Search object causes compare timing on Tx to be loaded
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);
            resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
            csr_bits = getCSRBits(pins) & 0x70000000;
            CHECK(csr_bits == 0x00000000);
            if (ShowResults || (csr_bits != 0x00000000))
                fprintf(stdout, "Max Valid Timing: TGCSR 0x%08X, Expected 0x%08X\n", csr_bits, 0x00000000);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("Set almost max timing on T2 - TestPattern(\"MixedNegativeE\")\n"));
            T2NegDRVSearch.Restore(false);
            T2NegIOESearch.Restore(false);
            T2NegSTBSearch.Restore(false);

            DIGITAL.StartPattern(StringS("MixedNegativeE"), true);                
            T2NegDRVSearch.ExecuteStep(20);                     // Search object causes compare timing on Tx to be loaded
            T2NegIOESearch.ExecuteStep(20);                     // Search object causes compare timing on Tx to be loaded
            T2NegSTBSearch.ExecuteStep(20);                     // Search object causes compare timing on Tx to be loaded
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);
            resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
            csr_bits = getCSRBits(pins) & 0x70000000;
            CHECK(csr_bits == 0x70000000);
            if (ShowResults || (csr_bits != 0x70000000))
                fprintf(stdout, "Over Max Timing: TGCSR 0x%08X, Expected 0x%08X\n", csr_bits, 0x70000000);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("Set max timing on T2 - TestPattern(\"MixedNegativeE\")\n"));
            T2NegDRVSearch.Restore(false);
            T2NegIOESearch.Restore(false);
            T2NegSTBSearch.Restore(false);
        }

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - SSOffPass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        EV_CURTP -> SetSSFlag(FALSE);                           // shut off stored states
        ClearTiming(pins);                                      // clear out the timing in the hardware
        setup -> LoadTiming();                                  // reload timing with SS off

        resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 80, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SSOffPass Test - TestPattern(\"MixedMultiE\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - SSOnPass1" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        EV_CURTP -> SetSSFlag(TRUE);                            // turn on  stored states
        ClearTiming(pins);                                      // clear out the timing in the hardware
        setup -> LoadTiming();
        resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 90, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SSOnPass1 Test - TestPattern(\"MixedMultiE\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Mixed Mode Tests - SSOnPass2" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        ClearTiming(pins);                                      // clear out the timing in the hardware
        setup -> LoadTiming();
        resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 100, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SSOnPass2 Test - TestPattern(\"MixedMultiE\")\n"));

        // Modify category selection to failing specs
        UNO_TestGroup* test_obj = dynamic_cast<UNO_TestGroup*>(TR_FindSymbol("MixedEvenFail", EV_TESTGROUP));
        EVO_FlowNode *FN = (test_obj) ? test_obj -> GetFlowNode(0) : NULL;
        if (FN) FN  -> ExecSpec();
    
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Even Mixed Mode Tests - SSOffFail" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
    
            EV_CURTP -> SetSSFlag(FALSE);                       // shut off stored states
            ClearTiming(pins);                                  // clear out the timing in the hardware
            setup -> LoadTiming();                              // reload timing with SS off
            LTXC::Cosmos::MicroSecDelay(5000);
            resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_FAIL);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 110, ER_FAIL);
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
            UnsignedM1D act_fails(logPins.GetNumPins(), 0);
            if (IsOnTester()) {
                patCycles = 192;
                cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == patCycles);
                if (cycleCount != patCycles)
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                act_fails = fail_counts;                        // cache for following tests
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("SSOffFail Test - TestPattern(\"MixedMultiE\")\n"));
    
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Even Mixed Mode Tests - SSOnFail1" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
    
            EV_CURTP -> SetSSFlag(TRUE);                        // turn on  stored states
            ClearTiming(pins);                                  // clear out the timing in the hardware
            setup -> LoadTiming();
            LTXC::Cosmos::MicroSecDelay(5000);
            resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_FAIL);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 120, ER_FAIL);
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
            if (IsOnTester()) {
                patCycles = 192;
                cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == patCycles);
                if (cycleCount != patCycles)
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    expectedFails = act_fails[(*it1).GetSite()][(*it1).GetPinIndex()];
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    CHECK((nfails >= (expectedFails - GB)) && (nfails <= (expectedFails + GB)));
                    if ((nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        has_fail = true;
                    if (ShowResults || (nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("SSOnFail1 Test - TestPattern(\"MixedMultiE\")\n"));
    
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Even Mixed Mode Tests - SSOnFail2" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
    
            ClearTiming(pins);                                  // clear out the timing in the hardware
            setup -> LoadTiming();
            LTXC::Cosmos::MicroSecDelay(5000);
            resultM = DIGITAL.TestPattern(StringS("MixedMultiE"), true, TM_FAIL);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 130, ER_FAIL);
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
            if (IsOnTester()) {
                patCycles = 192;
                cycleCount = getTotalCycleCountFunc(pins);
                expectedFails = 0;                      // passing
                CHECK(cycleCount == patCycles);
                if (cycleCount != patCycles)
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    expectedFails = act_fails[(*it1).GetSite()][(*it1).GetPinIndex()];
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    CHECK((nfails >= (expectedFails - GB)) && (nfails <= (expectedFails + GB)));
                    if ((nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        has_fail = true;
                    if (ShowResults || (nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("SSOnFail2 Test - TestPattern(\"MixedMultiE\")\n"));

            DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailMixed", UTL_VOID, 60);
        }

    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
}

// ***************************************************************************** 

TEST(GXMixedTestOdd)
{
    OpVar var("EnaMixedOdd");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Mixed tests (Odd)" << endl;
        return;
    }
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;
    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MixedSetupOdd", EV_PAT_SETUP));

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    setup->MaskUntestedPins (UTL_GetPgidFromPinML(pins));
     UnitTestSetupObjects utso ("MixedOdd", "ACMask", "DCMask", "MixedSetupOdd", "MixedLevels");
     if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllEvenPins+DigClkPinsO");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        PinML logPins2("AllEvenPins");
        logPins2 *= pins;
        utl_IPinML logIPins2 = UTL_GetInternalPinML(logPins2);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("MixedSetupOdd");
        CHECK(patSetup.Valid());
        patSetup.SetActivePins(logPins);
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - SimpleFunc" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedSingleO"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 220, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 64;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SimpleFunc Test - TestPattern(\"MixedSingleO\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - MultiFunc" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 230, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("MultiFunc Test - TestPattern(\"MixedMultiO\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - ExpectFail" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedFailO"), true, TM_FAIL);
        DLOG.Functional(logPins2, resultM, UTL_VOID, "FailMixed", UTL_VOID, 240, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 3;                  // One per WFTRef
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles) 
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins2, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins2.Begin(); !it1.End(); ++it1) {
                if ((*it1).Valid() == false) continue; // with next pin
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("ExpectFail Test - TestPattern(\"MixedFailO\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - MaskFails" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        PinML clkPins("AllClkPins");
        clkPins *= pins;
        patSetup.SetActivePins(clkPins);
        resultM = DIGITAL.TestPattern(StringS("MixedFailO"), true, TM_FAIL);
        DLOG.Functional(logPins2, resultM, UTL_VOID, "FailMixed", UTL_VOID, 250, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles) 
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins2, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins2.Begin(); !it1.End(); ++it1) {
                if ((*it1).Valid() == false) continue; // with next pin
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                PinM fPin = UTL_GetPinMFromPgid((*it1).GetPgid());
                expectedFails = (clkPins.Find(fPin) >= 0) ? 3 : 0;
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("ExpectFail Test - TestPattern(\"MixedFailO\")\n"));
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - Reload PinModes" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        patSetup.ReloadPinmodes();
        resultM = DIGITAL.TestPattern(StringS("MixedSingleO"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 220, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 64;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SimpleFunc Test - TestPattern(\"MixedSingleO\")\n"));

        PinML searchPins("SearchEvenPins");
        searchPins *= pins;
        utl_IPinML searchIPins = UTL_GetInternalPinML(searchPins);
        searchIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML searchClkPins("SearchEvenClkPins");
        searchClkPins *= pins;
        utl_IPinML searchClkIPins = UTL_GetInternalPinML(searchClkPins);
        searchClkIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - MultiSearchDrive" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        ExecString = "MixedMultiO";
        CallbackFunction CB(ExecPat);

        resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("Drive Search Test - TestPattern(\"MixedMultiO\")\n"));

        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            SiteIter s1;
            FloatM value;
            Search drT0DataSearch;
            drT0DataSearch.SetAxis("MixedT0DrData");
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0DataSearch.Execute(SEARCH_BINARY);
                value = drT0DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT0DrData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT0DataSearch.Restore(false);

            Search drT1DataSearch;
            drT1DataSearch.SetAxis("MixedT1DrData");
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1DataSearch.Execute(SEARCH_BINARY);
                value = drT1DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT1DrData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT1DataSearch.Restore(false);

            Search drT2DataSearch;
            drT2DataSearch.SetAxis("MixedT2DrData");
            for (it1 = searchIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT2DataSearch.Execute(SEARCH_BINARY);
                value = drT2DataSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT2DrData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT2DataSearch.Restore(false);

            Search drT0ReturnSearch;
            drT0ReturnSearch.SetAxis("MixedT0DrReturn");
            for (it1 = searchClkIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                if (HasReturnEdge(0, (*it1).GetPgid()) == false)
                    continue;
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT0ReturnSearch.Execute(SEARCH_BINARY);
                value = drT0ReturnSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT0DrReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT0ReturnSearch.Restore(false);

            Search drT1ReturnSearch;
            drT1ReturnSearch.SetAxis("MixedT1DrReturn");
            for (it1 = searchClkIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                if (HasReturnEdge(1, (*it1).GetPgid()) == false)
                    continue;
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT1ReturnSearch.Execute(SEARCH_BINARY);
                value = drT1ReturnSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT1DrReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT1ReturnSearch.Restore(false);

            Search drT2ReturnSearch;
            drT2ReturnSearch.SetAxis("MixedT2DrReturn");
            for (it1 = searchClkIPins.Begin(NO_SITES); !it1.End(); ++it1) {
                if (HasReturnEdge(2, (*it1).GetPgid()) == false)
                    continue;
                PinML pin = UTL_GetPinMLFromPgid((*it1).GetPgid());
                patSetup.SetActivePins(pin);                    // Since we are moving drive edges, we need to mask all but the target compare pin
                SearchErrorsM stats = drT2ReturnSearch.Execute(SEARCH_BINARY);
                value = drT2ReturnSearch.GetValue();
                for (s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    SEARCH_ERRORS stat = stats[*s1];
                    CHECK(stat == SEARCH_NO_ERRORS);
                    CHECK(value[*s1] != UTL_VOID);
                    if ((stat != SEARCH_NO_ERRORS) || (value[*s1] == UTL_VOID))
                        has_fail = true;
                    if (ShowResults || (stat != SEARCH_NO_ERRORS))
                        fprintf(stdout, "MixedT2DrReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value[*s1] == UTL_VOID) ? 0.0 : (double)value[*s1] * 1e9);
                }
            }
            drT2ReturnSearch.Restore(false);
        }
        patSetup.SetActivePins(logPins);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - MultiSearchCompare" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("Compare Search Test - TestPattern(\"MixedMultiO\")\n"));
 
        if (IsOnTester() && (resultM == TM_PASS)) {
            utl_IPinMLIter it1;
            FloatM1D edge_vals;
            DigitalSearchStatusM stats = DIGITAL.ExecuteSearch(searchPins, "MixedT0CpData", "MixedMultiO", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT0CpData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchPins, "MixedT1CpData", "MixedMultiO", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT1CpData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchPins, "MixedT2CpData", "MixedMultiO", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchIPins.Begin(); !it1.End(); ++it1) {
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT2CpData: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchClkPins, "MixedT0CpReturn", "MixedMultiO", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchClkIPins.Begin(); !it1.End(); ++it1) {
                if (HasReturnEdge(0, (*it1).GetPgid()) == false)
                    continue;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT0CpReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchClkPins, "MixedT1CpReturn", "MixedMultiO", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchClkIPins.Begin(); !it1.End(); ++it1) {
                if (HasReturnEdge(1, (*it1).GetPgid()) == false)
                    continue;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT1CpReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
            stats = DIGITAL.ExecuteSearch(searchClkPins, "MixedT2CpReturn", "MixedMultiO", DIGITAL_SEARCH_BINARY);
            DIGITAL.ReadSearchResult(edge_vals, UTL_VOID);
            for (it1 = searchClkIPins.Begin(); !it1.End(); ++it1) {
                if (HasReturnEdge(2, (*it1).GetPgid()) == false)
                    continue;
                DIGITAL_SEARCH_STATUS stat = stats[(*it1).GetSite()];
                double value = edge_vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(stat == DIGITAL_SEARCH_SUCCESSFUL);
                CHECK(value != UTL_VOID_VALUE);
                if ((stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    has_fail = true;
                if (ShowResults || (stat != DIGITAL_SEARCH_SUCCESSFUL) || (value == UTL_VOID_VALUE))
                    fprintf(stdout, "MixedT2CpReturn: Site %d, Pgid %3d, stat %d, value %fns\n", (*it1).GetSite(), (*it1).GetPgid(), stat, (value == UTL_VOID_VALUE) ? 0.0 : value * 1e9);
            }
        }
        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - SSOffPass" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        EV_CURTP -> SetSSFlag(FALSE);                           // shut off stored states
        ClearTiming(pins);                                      // clear out the timing in the hardware
        setup -> LoadTiming();                                  // reload timing with SS off
        resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 80, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SSOffPass Test - TestPattern(\"MixedMultiO\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - SSOnPass1" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        EV_CURTP -> SetSSFlag(TRUE);                            // turn on  stored states
        ClearTiming(pins);                                      // clear out the timing in the hardware
        setup -> LoadTiming();                                  // reload timing with SS on
        resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 90, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SSOnPass1 Test - TestPattern(\"MixedMultiO\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Mixed Mode Tests - SSOnPass2" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        ClearTiming(pins);                                      // clear out the timing in the hardware
        setup -> LoadTiming();                                  // reload timing with SS 
        resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 100, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
        if (IsOnTester()) {
            patCycles = 192;
            cycleCount = getTotalCycleCountFunc(pins);
            expectedFails = 0;                  // passing
            CHECK(cycleCount == patCycles);
            if (cycleCount != patCycles)
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails == expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("SSOnPass2 Test - TestPattern(\"MixedMultiO\")\n"));

        // Modify category selection to failing specs
        UNO_TestGroup* test_obj = dynamic_cast<UNO_TestGroup*>(TR_FindSymbol("MixedOddFail", EV_TESTGROUP));
        EVO_FlowNode *FN = (test_obj) ? test_obj -> GetFlowNode(0) : NULL;
        if (FN) FN  -> ExecSpec();

            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Odd  Mixed Mode Tests - SSOffFail" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
    
            EV_CURTP -> SetSSFlag(FALSE);                       // shut off stored states
            ClearTiming(pins);                                  // clear out the timing in the hardware
            setup -> LoadTiming();                              // reload timing with SS off
            LTXC::Cosmos::MicroSecDelay(5000);
            resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_FAIL);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 310, ER_FAIL);
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
            UnsignedM1D act_fails(logPins.GetNumPins(), 0);
            if (IsOnTester()) {
                patCycles = 192;
                cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == patCycles);
                if (cycleCount != patCycles)
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                act_fails = fail_counts;                        // cache for following tests
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("SSOffFail Test - TestPattern(\"MixedMultiO\")\n"));
    
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Odd  Mixed Mode Tests - SSOnFail1" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
    
            EV_CURTP -> SetSSFlag(TRUE);                        // turn on  stored states
            ClearTiming(pins);                                  // clear out the timing in the hardware
            setup -> LoadTiming();                              // reload timing during SS creation
            LTXC::Cosmos::MicroSecDelay(5000);
            resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_FAIL);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 320, ER_FAIL);
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
            if (IsOnTester()) {
                patCycles = 192;
                cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == patCycles);
                if (cycleCount != patCycles)
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    expectedFails = act_fails[(*it1).GetSite()][(*it1).GetPinIndex()];
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    CHECK((nfails >= (expectedFails - GB)) && (nfails <= (expectedFails + GB)));
                    if ((nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        has_fail = true;
                    if (ShowResults || (nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("SSOnFail1 Test - TestPattern(\"MixedMultiO\")\n"));
    
            cout << "----------------------------------------------------------------------------"  << endl;
            cout << "  Performing Odd  Mixed Mode Tests - SSOnFail2" << endl;
            cout << "----------------------------------------------------------------------------"  << endl;
    
            ClearTiming(pins);                                  // clear out the timing in the hardware
            setup -> LoadTiming();                              // reload timing with SS 
            LTXC::Cosmos::MicroSecDelay(5000);
            resultM = DIGITAL.TestPattern(StringS("MixedMultiO"), true, TM_FAIL);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMixed", UTL_VOID, 330, ER_FAIL);
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
            if (IsOnTester()) {
                patCycles = 192;
                cycleCount = getTotalCycleCountFunc(pins);
                expectedFails = 0;                      // passing
                CHECK(cycleCount == patCycles);
                if (cycleCount != patCycles)
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles << endl;
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    expectedFails = act_fails[(*it1).GetSite()][(*it1).GetPinIndex()];
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    CHECK((nfails >= (expectedFails - GB)) && (nfails <= (expectedFails + GB)));
                    if ((nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        has_fail = true;
                    if (ShowResults || (nfails < (expectedFails - GB)) || (nfails > (expectedFails + GB)))
                        fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("SSOnFail2 Test - TestPattern(\"MixedMultiO\")\n"));

        DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailMixed", UTL_VOID, 260);
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
    cout << "End of GX WFCompiler Mixed tests" << endl << endl;
}

// ***************************************************************************** 

TEST(GXClockIdleE)
{
    OpVar var("EnaClockEven");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Clock Idle tests (Even)" << endl;
        return;
    }
    cout << endl << "Start of GX WFCompiler Clock Idle tests" << endl;
    int num_pass = 100;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("ClockSetup", EV_PAT_SETUP));

    UnitTestSetupObjects utso ("ClockIdle","ACMask" , "DCMask", "ClockSetup", "HSLevels");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllOddPins*PinFilter");
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("ClockSetup");
        CHECK(patSetup.Valid());
        patSetup.SetActivePins(logPins);
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Clock Idle tests " << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FirstE"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailClock", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            expectedFails = 0;                  // passing
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails <= expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("AllClock Test - TestPattern(\"FirstE\")\n"));

        std::map<int, int> fcounts;
        std::map<int, int>::iterator it1;
        int pass;
        for (pass = 0; pass < num_pass; pass++) {
            resultM = DIGITAL.TestPattern(StringS("BurstE"), true, TM_PASS);
 
            if (IsOnTester()) {
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    if (nfails > 0)
                        fcounts[(*it1).GetPgid() ^ 1] += 1;
                }
            }
        }
        for (it1 = fcounts.begin(); it1 != fcounts.end(); ++it1) {
            CHECK(it1 -> second == expectedFails);
            if (it1 -> second != expectedFails)
                has_fail = true;
            if (ShowResults || (it1 -> second != expectedFails))
                fprintf(stdout, "Pgid %3d - nfails = %3d of %3d. Expected %d\n", it1 -> first, it1 -> second, num_pass, expectedFails);
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("AllClock Test - TestPattern(\"BurstE\")\n"));
        DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailClock", UTL_VOID, 70);
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
}

// ***************************************************************************** 

TEST(GXClockIdleO)
{
    OpVar var("EnaClockOdd");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Clock Idle tests (Odd)" << endl;
        return;
    }
    int num_pass = 100;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    EVO_PatSetup* setup = (EVO_PatSetup*)TR_FindSymbol("ClockSetup", EV_PAT_SETUP);

    UnitTestSetupObjects utso ("ClockIdle","ACMask" , "DCMask", "ClockSetup", "HSLevels");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllEvenPins*PinFilter");
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("ClockSetup");
        CHECK(patSetup.Valid());
        patSetup.SetActivePins(logPins);
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd Clock Idle tests " << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("FirstO"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailClock", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            expectedFails = 0;                  // passing
            UnsignedM1D fail_counts;
            DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
            for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK(nfails <= expectedFails);
                if (nfails != expectedFails)
                    has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("AllClock Test - TestPattern(\"FirstO\")\n"));

        std::map<int, int> fcounts;
        std::map<int, int>::iterator it1;
        int pass;
        for (pass = 0; pass < num_pass; pass++) {
            resultM = DIGITAL.TestPattern(StringS("BurstO"), true, TM_PASS);
 
            if (IsOnTester()) {
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    if (nfails > 0)
                        fcounts[(*it1).GetPgid() ^ 1] += 1;
                }
            }
        }
        for (it1 = fcounts.begin(); it1 != fcounts.end(); ++it1) {
            CHECK(it1 -> second == expectedFails);
            if (it1 -> second != expectedFails)
                has_fail = true;
            if (ShowResults || (it1 -> second != expectedFails))
                fprintf(stdout, "Pgid %3d - nfails = %3d of %3d. Expected %d\n", it1 -> first, it1 -> second, num_pass, expectedFails);
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("AllClock Test - TestPattern(\"BurstO\")\n"));
        DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailClock", UTL_VOID, 75);
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
    cout << "End of GX WFCompiler Clock Idle tests" << endl << endl;
}

// ***************************************************************************** 

TEST(GXClockIOE)
{
    OpVar var("EnaClockEven");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Clock IO tests (GXClockIOE)" << endl;
        return;
    }
    cout << endl << "Start of GX WFCompiler Clock IO tests" << endl;
    int num_pass = 2;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    int pass = 0;
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);
    DIGITAL.SetTimeout(1);
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Even Clock IO tests " << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    TMResultM resultM;
    PinML logPins("AllOddPins*PinFilter");
    utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
    logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
    {
        UnitTestSetupObjects utso ("ClockIdle","ACMask" , "DCMask", "ClockSetup", "HSLevels");
        if (utso.Valid()) {
            PatternSetup patSetup("ClockSetup");
            CHECK(patSetup.Valid());
            patSetup.SetActivePins(logPins);
            resultM = DIGITAL.TestPattern(StringS("ClockIOE"), true, TM_PASS);
        }
    }
    std::map<int, int> fcounts;
    std::map<int, int>::iterator it1;
    for (int pass = 0; pass < num_pass; pass++) {
        {
            UnitTestSetupObjects utso ("ClockIdle","ACMask" , "DCMask", "ClockSetup", "HSLevels");
            if (utso.Valid()) {
                PatternSetup patSetup("ClockSetup");
                CHECK(patSetup.Valid());
                patSetup.SetActivePins(logPins);
                unsigned int patCycles = 0, cycleCount = 0;
                bool has_fail = false;
                resultM = DIGITAL.TestPattern(StringS("ClockIOE"), true, TM_PASS);
                DLOG.Functional(logPins, resultM, UTL_VOID, "FailClock", UTL_VOID, 20, ER_PASS);
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    if (nfails > 0)
                        fcounts[(*it1).GetPgid() ^ 1] += 1;
                }
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("ClockIO Test - TestPattern(\"ClockSetup.ClockIOE\")\n"));
            }
        }
        {
            UnitTestSetupObjects utso ("ClockIO","ACMask" , "DCMask", "ClockSetup2", "HSLevels");
            if (utso.Valid()) {
                PatternSetup patSetup("ClockSetup2");
                CHECK(patSetup.Valid());
                patSetup.SetActivePins(logPins);
                unsigned int patCycles = 0, cycleCount = 0;
                bool has_fail = false;
                resultM = DIGITAL.TestPattern(StringS("ClockIOE"), true, TM_PASS);
                DLOG.Functional(logPins, resultM, UTL_VOID, "FailClock", UTL_VOID, 20, ER_PASS);
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    if (nfails > 0)
                        fcounts[(*it1).GetPgid() ^ 1] += 1;
                }
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("ClockIO Test - TestPattern(\"ClockSetup2.ClockIOE\")\n"));
            }
        }
    }

    bool has_fail = false;
    for (it1 = fcounts.begin(); it1 != fcounts.end(); ++it1) {
        CHECK(it1 -> second == 0);
        if (it1 -> second != 0)
            has_fail = true;
        if (ShowResults || (it1 -> second != 0))
            fprintf(stdout, "Pgid %3d - nfails = %3d of %3d. Expected %d\n", it1 -> first, it1 -> second, num_pass, 0);
    }
    DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailClock", UTL_VOID, 70);
    ev_RunTime.Zap(TRUE);
}

// ***************************************************************************** 

TEST(GXClockIOO)
{
    OpVar var("EnaClockOdd");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Clock IO tests (GXClockIOE)" << endl;
        return;
    }
    int num_pass = 2;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    int pass = 0;
    DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);
    DIGITAL.SetTimeout(1);
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Odd Clock IO tests " << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    TMResultM resultM;
    PinML logPins("AllEvenPins*PinFilter");
    utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
    logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
    {
        UnitTestSetupObjects utso ("ClockIdle","ACMask" , "DCMask", "ClockSetup", "HSLevels");
        if (utso.Valid()) {
            PatternSetup patSetup("ClockSetup");
            CHECK(patSetup.Valid());
            patSetup.SetActivePins(logPins);
            resultM = DIGITAL.TestPattern(StringS("ClockIOO"), true, TM_PASS);
        }
    }
    std::map<int, int> fcounts;
    std::map<int, int>::iterator it1;
    for (int pass = 0; pass < num_pass; pass++) {
        {
            UnitTestSetupObjects utso ("ClockIdle","ACMask" , "DCMask", "ClockSetup", "HSLevels");
            if (utso.Valid()) {
                PatternSetup patSetup("ClockSetup");
                CHECK(patSetup.Valid());
                patSetup.SetActivePins(logPins);
                unsigned int patCycles = 0, cycleCount = 0;
                bool has_fail = false;
                resultM = DIGITAL.TestPattern(StringS("ClockIOO"), true, TM_PASS);
                DLOG.Functional(logPins, resultM, UTL_VOID, "FailClock", UTL_VOID, 20, ER_PASS);
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    if (nfails > 0)
                        fcounts[(*it1).GetPgid() ^ 1] += 1;
                }
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("ClockIO Test - TestPattern(\"ClockSetup.ClockIOO\")\n"));
            }
        }
        {
            UnitTestSetupObjects utso ("ClockIO","ACMask" , "DCMask", "ClockSetup2", "HSLevels");
            if (utso.Valid()) {
                PatternSetup patSetup("ClockSetup2");
                CHECK(patSetup.Valid());
                patSetup.SetActivePins(logPins);
                unsigned int patCycles = 0, cycleCount = 0;
                bool has_fail = false;
                resultM = DIGITAL.TestPattern(StringS("ClockIOO"), true, TM_PASS);
                DLOG.Functional(logPins, resultM, UTL_VOID, "FailClock", UTL_VOID, 20, ER_PASS);
                UnsignedM1D fail_counts;
                DIGITAL.ReadCounter (logPins, DIGITAL_FAIL_COUNTER, fail_counts, 0);
                for (utl_IPinMLIter it1 = logIPins.Begin(); !it1.End(); ++it1) {
                    int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                    if (nfails > 0)
                        fcounts[(*it1).GetPgid() ^ 1] += 1;
                }
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("ClockIO Test - TestPattern(\"ClockSetup2.ClockIOO\")\n"));
            }
        }
    }

    bool has_fail = false;
    for (it1 = fcounts.begin(); it1 != fcounts.end(); ++it1) {
        CHECK(it1 -> second == 0);
        if (it1 -> second != 0)
            has_fail = true;
        if (ShowResults || (it1 -> second != 0))
            fprintf(stdout, "Pgid %3d - nfails = %3d of %3d. Expected %d\n", it1 -> first, it1 -> second, num_pass, 0);
    }
    DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailClock", UTL_VOID, 70);
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
    cout << "End of GX WFCompiler Clock IO tests" << endl << endl;
}

// ***************************************************************************** 

const double FreqMeasGB = 50000;

TEST(GXLJCCat1)
{
    OpVar var("EnaLJCCat1");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Low Jitter Clock tests (Cat1)" << endl;
        return;
    }
    cout << endl << "Start of GX WFCompiler Low Jitter Clock tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("LJCSetup", EV_PAT_SETUP));

    setup->MaskUntestedPins (UTL_GetPgidFromPinML(pins));
    UnitTestSetupObjects utso ("LJCTest1", "ACMask", "DCMask", "LJCLevels", "LJCSetup");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Low Jitter Clock Tests - LJCCat1Even" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML clkHPins("ClkHPins*PinFilter"); utl_IPinML clkHIPins = UTL_GetInternalPinML(clkHPins); clkHIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML clkLPins("ClkLPins*PinFilter"); utl_IPinML clkLIPins = UTL_GetInternalPinML(clkLPins); clkLIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC0PinsE("LJC0PinsE*PinFilter"); utl_IPinML LJC0IPinsE = UTL_GetInternalPinML(LJC0PinsE); LJC0IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC0PinsO("LJC0PinsO*PinFilter"); utl_IPinML LJC0IPinsO = UTL_GetInternalPinML(LJC0PinsO); LJC0IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC1PinsE("LJC1PinsE*PinFilter"); utl_IPinML LJC1IPinsE = UTL_GetInternalPinML(LJC1PinsE); LJC1IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC1PinsO("LJC1PinsO*PinFilter"); utl_IPinML LJC1IPinsO = UTL_GetInternalPinML(LJC1PinsO); LJC1IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC2PinsE("LJC2PinsE*PinFilter"); utl_IPinML LJC2IPinsE = UTL_GetInternalPinML(LJC2PinsE); LJC2IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC2PinsO("LJC2PinsO*PinFilter"); utl_IPinML LJC2IPinsO = UTL_GetInternalPinML(LJC2PinsO); LJC2IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC3PinsE("LJC3PinsE*PinFilter"); utl_IPinML LJC3IPinsE = UTL_GetInternalPinML(LJC3PinsE); LJC3IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC3PinsO("LJC3PinsO*PinFilter"); utl_IPinML LJC3IPinsO = UTL_GetInternalPinML(LJC3PinsO); LJC3IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("LJCSetup");
        CHECK(patSetup.Valid());

        const double MaxGateTime = 0xFFFFFF00 * 5.0e-9;
        const int MaxCounter = 0xFFFF00;
        double T0Freq = 10e6;
        unsigned int T0PulseCount = static_cast<unsigned int>(static_cast<int>((T0Freq / MaxGateTime))); if (T0PulseCount > MaxCounter) T0PulseCount = MaxCounter;
        double C0Freq = T0Freq;
        unsigned int C0PulseCount = static_cast<unsigned int>(static_cast<int>((C0Freq / MaxGateTime))); if (C0PulseCount > MaxCounter) C0PulseCount = MaxCounter;
        double C1Freq = T0Freq / 16.0;
        unsigned int C1PulseCount = static_cast<unsigned int>(static_cast<int>((C1Freq / MaxGateTime))); if (C1PulseCount > MaxCounter) C1PulseCount = MaxCounter;
        double C2Freq = T0Freq / 32.0;
        unsigned int C2PulseCount = static_cast<unsigned int>(static_cast<int>((C2Freq / MaxGateTime))); if (C2PulseCount > MaxCounter) C2PulseCount = MaxCounter;
        double C3Freq = T0Freq / 64.0;
        unsigned int C3PulseCount = static_cast<unsigned int>(static_cast<int>((C3Freq / MaxGateTime))); if (C3PulseCount > MaxCounter) C3PulseCount = MaxCounter;
        FloatM1D T0Vals, C0Vals, C1Vals, C2Vals, C3Vals;
        bool test_failed = false;
        utl_IPinMLIter it1;

        DIGITAL.SetDriveMode("AllOddPins", DIGITAL_DRV_MODE_OFF);
        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        DIGITAL.StartPattern(StringS("LJC1"));
        TIME.QueueDelay("ljc", 1e-3); TIME.Wait("ljc");
        BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        TMU.MeasureFrequencyByCount(clkLPins, T0PulseCount, T0Freq, T0Vals, T0Freq);
        TMU.MeasureFrequencyByCount(LJC0PinsO, C0PulseCount, C0Freq, C0Vals, C0Freq);
        TMU.MeasureFrequencyByCount(LJC1PinsO, C1PulseCount, C1Freq, C1Vals, C1Freq);
        TMU.MeasureFrequencyByCount(LJC2PinsO, C2PulseCount, C2Freq, C2Vals, C2Freq);
        TMU.MeasureFrequencyByCount(LJC3PinsO, C3PulseCount, C3Freq, C3Vals, C3Freq);
// cout << "Measured T0Freq = " << T0Vals << endl;
// cout << "Measured C0Freq = " << C0Vals << endl;
// cout << "Measured C1Freq = " << C1Vals << endl;
// cout << "Measured C2Freq = " << C2Vals << endl;
// cout << "Measured C3Freq = " << C3Vals << endl;

        if (RunTime.BreakpointActive("AfterBurstLJC"))
            RunTime.Breakpoint("AfterBurstLJC", StringS("LJCCat1Even Test - TestPattern(\"LJC1\") - CPU_LOOP\n"));

        // Abort the CPU_LOOP pattern, as we are done with measurements
        DIGITAL.AbortPattern();
        TMU.Disconnect(pins);

        test_failed = false;
        for (it1 = clkLIPins.Begin(); !it1.End(); ++it1) {
            double freq = T0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(T0Freq, freq, FreqMeasGB);
            if ((freq < (T0Freq - FreqMeasGB)) || (freq > (T0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), T0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC0IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C0Freq, freq, FreqMeasGB);
            if ((freq < (C0Freq - FreqMeasGB)) || (freq > (C0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC1IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C1Freq, freq, FreqMeasGB);
            if ((freq < (C1Freq - FreqMeasGB)) || (freq > (C1Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C1Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC2IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C2Freq, freq, FreqMeasGB);
            if ((freq < (C2Freq - FreqMeasGB)) || (freq > (C2Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C2Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC3IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C3Freq, freq, FreqMeasGB);
            if ((freq < (C3Freq - FreqMeasGB)) || (freq > (C3Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C3Freq * 1e-6, freq * 1e-6);
            }
        }
        DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailLJC", UTL_VOID, 410);
        if ((test_failed == true) && RunTime.BreakpointActive("OnFail"))
            RunTime.Breakpoint("OnFail", StringS("LJCCat1Even Test - TestPattern(\"LJC1\") - OnFail\n"));

        DIGITAL.SetDriveMode("ClkLPins+ClkHPins", DIGITAL_DRV_MODE_ON);
        DIGITAL.SetDriveMode("AllLJCPins", DIGITAL_DRV_MODE_PATTERN);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Low Jitter Clock Tests - LJCCat1Odd" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetDriveMode("AllEvenPins", DIGITAL_DRV_MODE_OFF);
        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        DIGITAL.StartPattern(StringS("LJC1"));
        TIME.QueueDelay("ljc", 1e-3); TIME.Wait("ljc");
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        TMU.MeasureFrequencyByCount(clkHPins, T0PulseCount, T0Freq, T0Vals, T0Freq);
        TMU.MeasureFrequencyByCount(LJC0PinsE, C0PulseCount, C0Freq, C0Vals, C0Freq);
        TMU.MeasureFrequencyByCount(LJC1PinsE, C1PulseCount, C1Freq, C1Vals, C1Freq);
        TMU.MeasureFrequencyByCount(LJC2PinsE, C2PulseCount, C2Freq, C2Vals, C2Freq);
        TMU.MeasureFrequencyByCount(LJC3PinsE, C3PulseCount, C3Freq, C3Vals, C3Freq);
// cout << "Measured T0Freq = " << T0Vals << endl;
// cout << "Measured C0Freq = " << C0Vals << endl;
// cout << "Measured C1Freq = " << C1Vals << endl;
// cout << "Measured C2Freq = " << C2Vals << endl;
// cout << "Measured C3Freq = " << C3Vals << endl;

        if (RunTime.BreakpointActive("AfterBurstLJC"))
            RunTime.Breakpoint("AfterBurstLJC", StringS("LJCCat1Odd Test - TestPattern(\"LJC1\") - CPU_LOOP\n"));

        // Abort the CPU_LOOP pattern, as we are done with measurements
        DIGITAL.AbortPattern();
        TMU.Disconnect(pins);

        test_failed = false;
        for (it1 = clkHIPins.Begin(); !it1.End(); ++it1) {
            double freq = T0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(T0Freq, freq, FreqMeasGB);
            if ((freq < (T0Freq - FreqMeasGB)) || (freq > (T0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), T0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC0IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C0Freq, freq, FreqMeasGB);
            if ((freq < (C0Freq - FreqMeasGB)) || (freq > (C0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC1IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C1Freq, freq, FreqMeasGB);
            if ((freq < (C1Freq - FreqMeasGB)) || (freq > (C1Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C1Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC2IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C2Freq, freq, FreqMeasGB);
            if ((freq < (C2Freq - FreqMeasGB)) || (freq > (C2Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C2Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC3IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C3Freq, freq, FreqMeasGB);
            if ((freq < (C3Freq - FreqMeasGB)) || (freq > (C3Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C3Freq * 1e-6, freq * 1e-6);
            }
        }
        DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailLJC", UTL_VOID, 420);
        if ((test_failed == true) && RunTime.BreakpointActive("OnFail"))
            RunTime.Breakpoint("OnFail", StringS("LJCCat1Odd Test - TestPattern(\"LJC1\") - OnFail\n"));

        DIGITAL.SetDriveMode("ClkLPins+ClkHPins", DIGITAL_DRV_MODE_ON);
        DIGITAL.SetDriveMode("AllLJCPins", DIGITAL_DRV_MODE_PATTERN);
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
}

// ***************************************************************************** 

TEST(GXLJCCat2)
{
    OpVar var("EnaLJCCat2");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Low Jitter Clock tests (Cat2)" << endl;
        return;
    }
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("LJCSetup", EV_PAT_SETUP));

    setup->MaskUntestedPins (UTL_GetPgidFromPinML(pins));
    UnitTestSetupObjects utso ("LJCTest2", "ACMask", "DCMask", "LJCLevels", "LJCSetup");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Low Jitter Clock Tests - LJCCat2Even" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;
        DIGITAL.SetTimeout(2);
        PinML clkHPins("ClkHPins*PinFilter"); utl_IPinML clkHIPins = UTL_GetInternalPinML(clkHPins); clkHIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML clkLPins("ClkLPins*PinFilter"); utl_IPinML clkLIPins = UTL_GetInternalPinML(clkLPins); clkLIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC0PinsE("LJC0PinsE*PinFilter"); utl_IPinML LJC0IPinsE = UTL_GetInternalPinML(LJC0PinsE); LJC0IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC0PinsO("LJC0PinsO*PinFilter"); utl_IPinML LJC0IPinsO = UTL_GetInternalPinML(LJC0PinsO); LJC0IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC1PinsE("LJC1PinsE*PinFilter"); utl_IPinML LJC1IPinsE = UTL_GetInternalPinML(LJC1PinsE); LJC1IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC1PinsO("LJC1PinsO*PinFilter"); utl_IPinML LJC1IPinsO = UTL_GetInternalPinML(LJC1PinsO); LJC1IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC2PinsE("LJC2PinsE*PinFilter"); utl_IPinML LJC2IPinsE = UTL_GetInternalPinML(LJC2PinsE); LJC2IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC2PinsO("LJC2PinsO*PinFilter"); utl_IPinML LJC2IPinsO = UTL_GetInternalPinML(LJC2PinsO); LJC2IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC3PinsE("LJC3PinsE*PinFilter"); utl_IPinML LJC3IPinsE = UTL_GetInternalPinML(LJC3PinsE); LJC3IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC3PinsO("LJC3PinsO*PinFilter"); utl_IPinML LJC3IPinsO = UTL_GetInternalPinML(LJC3PinsO); LJC3IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("LJCSetup");
        CHECK(patSetup.Valid());

        const double MaxGateTime = 0xFFFFFF00 * 5.0e-9;
        const int MaxCounter = 0xFFFF00;
        double T0Freq = 25e6;
        unsigned int T0PulseCount = static_cast<unsigned int>(static_cast<int>((T0Freq / MaxGateTime))); if (T0PulseCount > MaxCounter) T0PulseCount = MaxCounter;
        double C0Freq = T0Freq / 4.0;
        unsigned int C0PulseCount = static_cast<unsigned int>(static_cast<int>((C0Freq / MaxGateTime))); if (C0PulseCount > MaxCounter) C0PulseCount = MaxCounter;
        double C1Freq = T0Freq / 8.0;
        unsigned int C1PulseCount = static_cast<unsigned int>(static_cast<int>((C1Freq / MaxGateTime))); if (C1PulseCount > MaxCounter) C1PulseCount = MaxCounter;
        double C2Freq = T0Freq / 2.0;
        unsigned int C2PulseCount = static_cast<unsigned int>(static_cast<int>((C2Freq / MaxGateTime))); if (C2PulseCount > MaxCounter) C2PulseCount = MaxCounter;
        double C3Freq = T0Freq;
        unsigned int C3PulseCount = static_cast<unsigned int>(static_cast<int>((C3Freq / MaxGateTime))); if (C3PulseCount > MaxCounter) C3PulseCount = MaxCounter;
        FloatM1D T0Vals, C0Vals, C1Vals, C2Vals, C3Vals;
        bool test_failed = false;
        utl_IPinMLIter it1;

        DIGITAL.SetDriveMode("AllOddPins", DIGITAL_DRV_MODE_OFF);
        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        DIGITAL.StartPattern(StringS("LJC1"));
        TIME.QueueDelay("ljc", 1e-3); TIME.Wait("ljc");
        BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        TMU.MeasureFrequencyByCount(clkLPins, T0PulseCount, T0Freq, T0Vals, T0Freq);
        TMU.MeasureFrequencyByCount(LJC0PinsO, C0PulseCount, C0Freq, C0Vals, C0Freq);
        TMU.MeasureFrequencyByCount(LJC1PinsO, C1PulseCount, C1Freq, C1Vals, C1Freq);
        TMU.MeasureFrequencyByCount(LJC2PinsO, C2PulseCount, C2Freq, C2Vals, C2Freq);
        TMU.MeasureFrequencyByCount(LJC3PinsO, C3PulseCount, C3Freq, C3Vals, C3Freq);
//  cout << "Measured T0Freq = " << T0Vals << endl;
//  cout << "Measured C0Freq = " << C0Vals << endl;
//  cout << "Measured C1Freq = " << C1Vals << endl;
//  cout << "Measured C2Freq = " << C2Vals << endl;
//  cout << "Measured C3Freq = " << C3Vals << endl;

        if (RunTime.BreakpointActive("AfterBurstLJC"))
            RunTime.Breakpoint("AfterBurstLJC", StringS("LJCCat2Even Test - TestPattern(\"LJC1\") - CPU_LOOP\n"));

        // Abort the CPU_LOOP pattern, as we are done with measurements
        DIGITAL.AbortPattern();
        TMU.Disconnect(pins);

        test_failed = false;
        for (it1 = clkLIPins.Begin(); !it1.End(); ++it1) {
            double freq = T0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(T0Freq, freq, FreqMeasGB);
            if ((freq < (T0Freq - FreqMeasGB)) || (freq > (T0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), T0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC0IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C0Freq, freq, FreqMeasGB);
            if ((freq < (C0Freq - FreqMeasGB)) || (freq > (C0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC1IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C1Freq, freq, FreqMeasGB);
            if ((freq < (C1Freq - FreqMeasGB)) || (freq > (C1Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C1Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC2IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C2Freq, freq, FreqMeasGB);
            if ((freq < (C2Freq - FreqMeasGB)) || (freq > (C2Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C2Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC3IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C3Freq, freq, FreqMeasGB);
            if ((freq < (C3Freq - FreqMeasGB)) || (freq > (C3Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C3Freq * 1e-6, freq * 1e-6);
            }
        }
        DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailLJC", UTL_VOID, 430);
        if ((test_failed == true) && RunTime.BreakpointActive("OnFail"))
            RunTime.Breakpoint("OnFail", StringS("LJCCat2Even Test - TestPattern(\"LJC1\") - OnFail\n"));

        DIGITAL.SetDriveMode("ClkLPins+ClkHPins", DIGITAL_DRV_MODE_ON);
        DIGITAL.SetDriveMode("AllLJCPins", DIGITAL_DRV_MODE_PATTERN);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Low Jitter Clock Tests - LJCCat2Odd" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetDriveMode("AllEvenPins", DIGITAL_DRV_MODE_OFF);
        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        DIGITAL.StartPattern(StringS("LJC1"));
        TIME.QueueDelay("ljc", 1e-3); TIME.Wait("ljc");
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        TMU.MeasureFrequencyByCount(clkHPins, T0PulseCount, T0Freq, T0Vals, T0Freq);
        TMU.MeasureFrequencyByCount(LJC0PinsE, C0PulseCount, C0Freq, C0Vals, C0Freq);
        TMU.MeasureFrequencyByCount(LJC1PinsE, C1PulseCount, C1Freq, C1Vals, C1Freq);
        TMU.MeasureFrequencyByCount(LJC2PinsE, C2PulseCount, C2Freq, C2Vals, C2Freq);
        TMU.MeasureFrequencyByCount(LJC3PinsE, C3PulseCount, C3Freq, C3Vals, C3Freq);
//  cout << "Measured T0Freq = " << T0Vals << endl;
//  cout << "Measured C0Freq = " << C0Vals << endl;
//  cout << "Measured C1Freq = " << C1Vals << endl;
//  cout << "Measured C2Freq = " << C2Vals << endl;
//  cout << "Measured C3Freq = " << C3Vals << endl;

        if (RunTime.BreakpointActive("AfterBurstLJC"))
            RunTime.Breakpoint("AfterBurstLJC", StringS("LJCCat2Odd Test - TestPattern(\"LJC1\") - CPU_LOOP\n"));

        // Abort the CPU_LOOP pattern, as we are done with measurements
        DIGITAL.AbortPattern();
        TMU.Disconnect(pins);

        test_failed = false;
        for (it1 = clkHIPins.Begin(); !it1.End(); ++it1) {
            double freq = T0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(T0Freq, freq, FreqMeasGB);
            if ((freq < (T0Freq - FreqMeasGB)) || (freq > (T0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), T0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC0IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C0Freq, freq, FreqMeasGB);
            if ((freq < (C0Freq - FreqMeasGB)) || (freq > (C0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC1IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C1Freq, freq, FreqMeasGB);
            if ((freq < (C1Freq - FreqMeasGB)) || (freq > (C1Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C1Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC2IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C2Freq, freq, FreqMeasGB);
            if ((freq < (C2Freq - FreqMeasGB)) || (freq > (C2Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C2Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC3IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C3Freq, freq, FreqMeasGB);
            if ((freq < (C3Freq - FreqMeasGB)) || (freq > (C3Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C3Freq * 1e-6, freq * 1e-6);
            }
        }
        DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailLJC", UTL_VOID, 440);
        if ((test_failed == true) && RunTime.BreakpointActive("OnFail"))
            RunTime.Breakpoint("OnFail", StringS("LJCCat2Odd Test - TestPattern(\"LJC1\") - OnFail\n"));

        DIGITAL.SetDriveMode("ClkLPins+ClkHPins", DIGITAL_DRV_MODE_ON);
        DIGITAL.SetDriveMode("AllLJCPins", DIGITAL_DRV_MODE_PATTERN);
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
}

// ***************************************************************************** 

TEST(GXLJCCat3)
{
    OpVar var("EnaLJCCat3");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX WFCompiler Low Jitter Clock tests (Cat3)" << endl;
        return;
    }
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("LJCSetup", EV_PAT_SETUP));

    setup->MaskUntestedPins (UTL_GetPgidFromPinML(pins));
    UnitTestSetupObjects utso ("LJCTest3", "ACMask", "DCMask", "LJCLevels", "LJCSetup");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Low Jitter Clock Tests - LJCCat3Even" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetTimeout(2);
        PinML clkHPins("ClkHPins*PinFilter"); utl_IPinML clkHIPins = UTL_GetInternalPinML(clkHPins); clkHIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML clkLPins("ClkLPins*PinFilter"); utl_IPinML clkLIPins = UTL_GetInternalPinML(clkLPins); clkLIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC0PinsE("LJC0PinsE*PinFilter"); utl_IPinML LJC0IPinsE = UTL_GetInternalPinML(LJC0PinsE); LJC0IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC0PinsO("LJC0PinsO*PinFilter"); utl_IPinML LJC0IPinsO = UTL_GetInternalPinML(LJC0PinsO); LJC0IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC1PinsE("LJC1PinsE*PinFilter"); utl_IPinML LJC1IPinsE = UTL_GetInternalPinML(LJC1PinsE); LJC1IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC1PinsO("LJC1PinsO*PinFilter"); utl_IPinML LJC1IPinsO = UTL_GetInternalPinML(LJC1PinsO); LJC1IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC2PinsE("LJC2PinsE*PinFilter"); utl_IPinML LJC2IPinsE = UTL_GetInternalPinML(LJC2PinsE); LJC2IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC2PinsO("LJC2PinsO*PinFilter"); utl_IPinML LJC2IPinsO = UTL_GetInternalPinML(LJC2PinsO); LJC2IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC3PinsE("LJC3PinsE*PinFilter"); utl_IPinML LJC3IPinsE = UTL_GetInternalPinML(LJC3PinsE); LJC3IPinsE.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PinML LJC3PinsO("LJC3PinsO*PinFilter"); utl_IPinML LJC3IPinsO = UTL_GetInternalPinML(LJC3PinsO); LJC3IPinsO.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("LJCSetup");
        CHECK(patSetup.Valid());

        const double MaxGateTime = 0xFFFFFF00 * 5.0e-9;
        const int MaxCounter = 0xFFFF00;
        double T0Freq = 12.5e6;
        unsigned int T0PulseCount = static_cast<unsigned int>(static_cast<int>((T0Freq / MaxGateTime))); if (T0PulseCount > MaxCounter) T0PulseCount = MaxCounter;
        double C0Freq = T0Freq;
        unsigned int C0PulseCount = static_cast<unsigned int>(static_cast<int>((C0Freq / MaxGateTime))); if (C0PulseCount > MaxCounter) C0PulseCount = MaxCounter;
        double C1Freq = T0Freq / 64.0;
        unsigned int C1PulseCount = static_cast<unsigned int>(static_cast<int>((C1Freq / MaxGateTime))); if (C1PulseCount > MaxCounter) C1PulseCount = MaxCounter;
        double C2Freq = T0Freq / 4.0;
        unsigned int C2PulseCount = static_cast<unsigned int>(static_cast<int>((C2Freq / MaxGateTime))); if (C2PulseCount > MaxCounter) C2PulseCount = MaxCounter;
        double C3Freq = T0Freq / 16.0;
        unsigned int C3PulseCount = static_cast<unsigned int>(static_cast<int>((C3Freq / MaxGateTime))); if (C3PulseCount > MaxCounter) C3PulseCount = MaxCounter;
        FloatM1D T0Vals, C0Vals, C1Vals, C2Vals, C3Vals;
        bool test_failed = false;
        utl_IPinMLIter it1;

        DIGITAL.SetDriveMode("AllOddPins", DIGITAL_DRV_MODE_OFF);
        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        DIGITAL.StartPattern(StringS("LJC1"));
        TIME.QueueDelay("ljc", 1e-3); TIME.Wait("ljc");
        BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        TMU.MeasureFrequencyByCount(clkLPins, T0PulseCount, T0Freq, T0Vals, T0Freq);
        TMU.MeasureFrequencyByCount(LJC0PinsO, C0PulseCount, C0Freq, C0Vals, C0Freq);
        TMU.MeasureFrequencyByCount(LJC1PinsO, C1PulseCount, C1Freq, C1Vals, C1Freq);
        TMU.MeasureFrequencyByCount(LJC2PinsO, C2PulseCount, C2Freq, C2Vals, C2Freq);
        TMU.MeasureFrequencyByCount(LJC3PinsO, C3PulseCount, C3Freq, C3Vals, C3Freq);
//  cout << "Measured T0Freq = " << T0Vals << endl;
//  cout << "Measured C0Freq = " << C0Vals << endl;
//  cout << "Measured C1Freq = " << C1Vals << endl;
//  cout << "Measured C2Freq = " << C2Vals << endl;
//  cout << "Measured C3Freq = " << C3Vals << endl;
        
        if (RunTime.BreakpointActive("AfterBurstLJC"))
            RunTime.Breakpoint("AfterBurstLJC", StringS("LJCCat3Even Test - TestPattern(\"LJC1\") - CPU_LOOP\n"));

        // Abort the CPU_LOOP pattern, as we are done with measurements
        DIGITAL.AbortPattern();
        TMU.Disconnect(pins);

        test_failed = false;
        for (it1 = clkLIPins.Begin(); !it1.End(); ++it1) {
            double freq = T0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(T0Freq, freq, FreqMeasGB);
            if ((freq < (T0Freq - FreqMeasGB)) || (freq > (T0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), T0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC0IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C0Freq, freq, FreqMeasGB);
            if ((freq < (C0Freq - FreqMeasGB)) || (freq > (C0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC1IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C1Freq, freq, FreqMeasGB);
            if ((freq < (C1Freq - FreqMeasGB)) || (freq > (C1Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C1Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC2IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C2Freq, freq, FreqMeasGB);
            if ((freq < (C2Freq - FreqMeasGB)) || (freq > (C2Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C2Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC3IPinsO.Begin(); !it1.End(); ++it1) {
            double freq = C3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C3Freq, freq, FreqMeasGB);
            if ((freq < (C3Freq - FreqMeasGB)) || (freq > (C3Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C3Freq * 1e-6, freq * 1e-6);
            }
        }
        DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailLJC", UTL_VOID, 450);
        if ((test_failed == true) && RunTime.BreakpointActive("OnFail"))
            RunTime.Breakpoint("OnFail", StringS("LJCCat3Even Test - TestPattern(\"LJC1\") - OnFail\n"));

        DIGITAL.SetDriveMode("ClkLPins+ClkHPins", DIGITAL_DRV_MODE_ON);
        DIGITAL.SetDriveMode("AllLJCPins", DIGITAL_DRV_MODE_PATTERN);

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Low Jitter Clock Tests - LJCCat3Odd" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.SetDriveMode("AllEvenPins", DIGITAL_DRV_MODE_OFF);
        TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
        DIGITAL.StartPattern(StringS("LJC1"));
        TIME.QueueDelay("ljc", 1e-3); TIME.Wait("ljc");
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        TMU.MeasureFrequencyByCount(clkHPins, T0PulseCount, T0Freq, T0Vals, T0Freq);
        TMU.MeasureFrequencyByCount(LJC0PinsE, C0PulseCount, C0Freq, C0Vals, C0Freq);
        TMU.MeasureFrequencyByCount(LJC1PinsE, C1PulseCount, C1Freq, C1Vals, C1Freq);
        TMU.MeasureFrequencyByCount(LJC2PinsE, C2PulseCount, C2Freq, C2Vals, C2Freq);
        TMU.MeasureFrequencyByCount(LJC3PinsE, C3PulseCount, C3Freq, C3Vals, C3Freq);
//  cout << "Measured T0Freq = " << T0Vals << endl;
//  cout << "Measured C0Freq = " << C0Vals << endl;
//  cout << "Measured C1Freq = " << C1Vals << endl;
//  cout << "Measured C2Freq = " << C2Vals << endl;
//  cout << "Measured C3Freq = " << C3Vals << endl;

        if (RunTime.BreakpointActive("AfterBurstLJC"))
            RunTime.Breakpoint("AfterBurstLJC", StringS("LJCCat3Odd Test - TestPattern(\"LJC1\") - CPU_LOOP\n"));

        // Abort the CPU_LOOP pattern, as we are done with measurements
        DIGITAL.AbortPattern();
        TMU.Disconnect(pins);

        test_failed = false;
        for (it1 = clkHIPins.Begin(); !it1.End(); ++it1) {
            double freq = T0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(T0Freq, freq, FreqMeasGB);
            if ((freq < (T0Freq - FreqMeasGB)) || (freq > (T0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), T0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC0IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C0Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C0Freq, freq, FreqMeasGB);
            if ((freq < (C0Freq - FreqMeasGB)) || (freq > (C0Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C0Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC1IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C1Freq, freq, FreqMeasGB);
            if ((freq < (C1Freq - FreqMeasGB)) || (freq > (C1Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C1Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC2IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C2Freq, freq, FreqMeasGB);
            if ((freq < (C2Freq - FreqMeasGB)) || (freq > (C2Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C2Freq * 1e-6, freq * 1e-6);
            }
        }
        for (it1 = LJC3IPinsE.Begin(); !it1.End(); ++it1) {
            double freq = C3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
            CHECK_CLOSE(C3Freq, freq, FreqMeasGB);
            if ((freq < (C3Freq - FreqMeasGB)) || (freq > (C3Freq + FreqMeasGB))) {
                test_failed = true;
                fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), C3Freq * 1e-6, freq * 1e-6);
            }
        }
        DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailLJC", UTL_VOID, 460);
        if ((test_failed == true) && RunTime.BreakpointActive("OnFail"))
            RunTime.Breakpoint("OnFail", StringS("LJCCat3Odd Test - TestPattern(\"LJC1\") - OnFail\n"));

        DIGITAL.SetDriveMode("ClkLPins+ClkHPins", DIGITAL_DRV_MODE_ON);
        DIGITAL.SetDriveMode("AllLJCPins", DIGITAL_DRV_MODE_PATTERN);
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
    cout << "End of GX WFCompiler Low Jitter Clock tests" << endl << endl;
}

// ***************************************************************************** 

TEST(GXMTD1E)
{
    bool do_func = true;
    OpVar var1("EnaMTDEven");
    if ((var1.Valid() && (var1.GetContent().GetBoolValue() == false)) || (systemFail))
        do_func = false;
    bool do_freq = true;
    OpVar var2("EnaMTDEvenFreq");
    if ((var2.Valid() && (var2.GetContent().GetBoolValue() == false)) || (systemFail))
        do_freq = false;
    if ((do_func == false) && (do_freq == false)) {
        cout << endl << endl << "Skipping GX WFCompiler Multiple Time Domain tests (Even)" << endl;
        return;
    }
    cout << endl << "Start of GX WFCompiler Multiple Time Domain tests" << endl;
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MTDSetupEven", EV_PAT_SETUP));

    setup->MaskUntestedPins (UTL_GetPgidFromPinML(pins));
    UnitTestSetupObjects utso ("MTD1E", "ACMask", "DCMask", "MTDLevels", "MTDSetupEven");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        std::vector<PinML> segPins(3);
        segPins[0] = "StgPat1*AllOddPins";
        segPins[1] = "StgPat2*AllOddPins";
        segPins[2] = "StgPat3*AllOddPins";
        PinML logPins("AllOddPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("MTDSetupEven");
        CHECK(patSetup.Valid());
        unsigned int cycleCount = 0;
        int expectedFails = 0, seg;
        //bool has_fail = false;
        utl_IPinMLIter it1;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Even Multiple Time Domain Tests - MTD1E" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        if (do_func) {
            resultM = DIGITAL.TestPattern(StringS("MTD1Pat1E"), true, TM_PASS);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMTD", UTL_VOID, 610, ER_PASS);

            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
 
            if (IsOnTester()) {
                unsigned int patCycles[] = { 120, 90, 72 };
                for (seg = 0; seg < segPins.size(); seg++) {
                    bool segContainsValidPins = false;
                    UnsignedM1D fail_counts;
                    DIGITAL.ReadCounter (segPins[seg], DIGITAL_FAIL_COUNTER, fail_counts, 0);
                    utl_IPinML iPins = UTL_GetInternalPinML(segPins[seg]);
                    iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
                    for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                        if ((*it1).Valid() == false) continue; // with next pin
                        segContainsValidPins = true;
                        int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                        CHECK(nfails == expectedFails);
                        //if (nfails != expectedFails)
                            //has_fail = true;
                        if (ShowResults || (nfails != expectedFails))
                            fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
                    }
                    if (segContainsValidPins == false) continue; // with next segment
                    cycleCount = getTotalCycleCountFunc(segPins[seg]);
                    expectedFails = 0;                  // passing
                    CHECK(cycleCount == patCycles[seg]);
                    if (cycleCount != patCycles[seg])
                        cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles[seg] << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstMTD"))
                RunTime.Breakpoint("AfterBurstMTD", StringS("MTD Even Test - TestPattern(\"MTD1Pat1E\")\n"));
        }

        std::vector<PinML> clkPins(3);
        clkPins[0] = "MTD1ClksO";
        clkPins[1] = "MTD2ClksO";
        clkPins[2] = "MTD3ClksO";
        const double MaxGateTime = 0xFFFFFF00 * 5.0e-9;
        const int MaxCounter = 0xFFFF00;
        double Seg1Freq = 10e6 / 3.0;
        unsigned int Seg1PulseCount = static_cast<unsigned int>(static_cast<int>((Seg1Freq / MaxGateTime))); if (Seg1PulseCount > MaxCounter) Seg1PulseCount = MaxCounter;
        double Seg2Freq = 2.5e6;
        unsigned int Seg2PulseCount = static_cast<unsigned int>(static_cast<int>((Seg2Freq / MaxGateTime))); if (Seg2PulseCount > MaxCounter) Seg2PulseCount = MaxCounter;
        double Seg3Freq = 2.0e6;
        unsigned int Seg3PulseCount = static_cast<unsigned int>(static_cast<int>((Seg3Freq / MaxGateTime))); if (Seg3PulseCount > MaxCounter) Seg3PulseCount = MaxCounter;
        FloatM1D Seg1Vals, Seg2Vals, Seg3Vals;
        bool test_failed = false;

        if (do_freq) {
            // Following 3 calls are dummy calls to ensure those pins are placed in TMU mode. These will be removed once TMU.Connect() API support is added to define the scope of TMU operation.
            TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
            DIGITAL.StartPattern(StringS("MTD1Pat2E"));
            TMU.MeasureFrequencyByCount(clkPins[0], Seg1PulseCount, Seg1Freq, Seg1Vals, Seg1Freq);
            TMU.MeasureFrequencyByCount(clkPins[1], Seg2PulseCount, Seg2Freq, Seg2Vals, Seg2Freq);
            TMU.MeasureFrequencyByCount(clkPins[2], Seg3PulseCount, Seg3Freq, Seg3Vals, Seg3Freq);
            DIGITAL.WaitForPattern();
            TMU.Disconnect(pins);

//  cout << "Measured Seg1Freq = " << Seg1Vals << endl;
//  cout << "Measured Seg2Freq = " << Seg2Vals << endl;
//  cout << "Measured Seg3Freq = " << Seg3Vals << endl;
            if (RunTime.BreakpointActive("AfterBurstMTD"))
                RunTime.Breakpoint("AfterBurstMTD", StringS("MTD Even Test - TestPattern(\"MTD1Pat2E\")\n"));

            test_failed = false;
            utl_IPinML iPins = UTL_GetInternalPinML(clkPins[0]);
            iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
            for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                double freq = Seg1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK_CLOSE(Seg1Freq, freq, FreqMeasGB);
                if ((freq < (Seg1Freq - FreqMeasGB)) || (freq > (Seg1Freq + FreqMeasGB))) {
                    test_failed = true;
                    fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), Seg1Freq * 1e-6, freq * 1e-6);
                }
            }
            iPins = UTL_GetInternalPinML(clkPins[1]);
            iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
            for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                double freq = Seg2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK_CLOSE(Seg2Freq, freq, FreqMeasGB);
                if ((freq < (Seg2Freq - FreqMeasGB)) || (freq > (Seg2Freq + FreqMeasGB))) {
                    test_failed = true;
                    fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), Seg2Freq * 1e-6, freq * 1e-6);
                }
            }
            iPins = UTL_GetInternalPinML(clkPins[2]);
            iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
            for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                double freq = Seg3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK_CLOSE(Seg3Freq, freq, FreqMeasGB);
                if ((freq < (Seg3Freq - FreqMeasGB)) || (freq > (Seg3Freq + FreqMeasGB))) {
                    test_failed = true;
                    fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), Seg3Freq * 1e-6, freq * 1e-6);
                }
            }
            DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailMTD", UTL_VOID, 620);
        }
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
}

// ***************************************************************************** 

TEST(GXMTD1O)
{
    bool do_func = true;
    OpVar var1("EnaMTDOdd");
    if ((var1.Valid() && (var1.GetContent().GetBoolValue() == false)) || (systemFail))
        do_func = false;
    bool do_freq = true;
    OpVar var2("EnaMTDOddFreq");
    if ((var2.Valid() && (var2.GetContent().GetBoolValue() == false)) || (systemFail))
        do_freq = false;
    if ((do_func == false) && (do_freq == false)) {
        cout << endl << endl << "Skipping GX WFCompiler Multiple Time Domain tests (Odd)" << endl;
        return;
    }
    PinML pins("PinFilter");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    EVO_PatSetup* setup = dynamic_cast<EVO_PatSetup*>(TR_FindSymbol("MTDSetupOdd", EV_PAT_SETUP));

    setup->MaskUntestedPins (UTL_GetPgidFromPinML(pins));
    UnitTestSetupObjects utso ("MTD1O", "ACMask", "DCMask", "MTDLevels", "MTDSetupOdd");
    if (utso.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        std::vector<PinML> segPins(3);
        segPins[0] = "StgPat1*AllEvenPins";
        segPins[1] = "StgPat2*AllEvenPins";
        segPins[2] = "StgPat3*AllEvenPins";
        PinML logPins("AllEvenPins");
        logPins *= pins;
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        PatternSetup patSetup("MTDSetupOdd");
        CHECK(patSetup.Valid());
        unsigned int cycleCount = 0;
        int expectedFails = 0, seg;
        //bool has_fail = false;
        utl_IPinMLIter it1;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Odd  Multiple Time Domain Tests - MTD1O" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        if (do_func) {
            resultM = DIGITAL.TestPattern(StringS("MTD1Pat1O"), true, TM_PASS);
            DLOG.Functional(logPins, resultM, UTL_VOID, "FailMTD", UTL_VOID, 710, ER_PASS);

            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
 
            if (IsOnTester()) {
                unsigned int patCycles[] = { 120, 90, 72 };
                for (seg = 0; seg < segPins.size(); seg++) {
                    bool segContainsValidPins = false;
                    UnsignedM1D fail_counts;
                    DIGITAL.ReadCounter (segPins[seg], DIGITAL_FAIL_COUNTER, fail_counts, 0);
                    utl_IPinML iPins = UTL_GetInternalPinML(segPins[seg]);
                    iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
                    for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                        if ((*it1).Valid() == false) continue; // with next pin
                        segContainsValidPins = true;
                        int nfails = fail_counts[(*it1).GetSite()][(*it1).GetPinIndex()];
                        CHECK(nfails == expectedFails);
                        //if (nfails != expectedFails)
                            //has_fail = true;
                        if (ShowResults || (nfails != expectedFails))
                            fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
                    }
                    if (segContainsValidPins == false) continue; // with next segment
                    cycleCount = getTotalCycleCountFunc(segPins[seg]);
                    expectedFails = 0;                  // passing
                    CHECK(cycleCount == patCycles[seg]);
                    if (cycleCount != patCycles[seg])
                        cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << patCycles[seg] << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstMTD"))
                RunTime.Breakpoint("AfterBurstMTD", StringS("MTD Odd Test - TestPattern(\"MTD1Pat2O\")\n"));
        }

        std::vector<PinML> clkPins(3);
        clkPins[0] = "MTD1ClksE";
        clkPins[1] = "MTD2ClksE";
        clkPins[2] = "MTD3ClksE";
        const double MaxGateTime = 0xFFFFFF00 * 5.0e-9;
        const int MaxCounter = 0xFFFF00;
        double Seg1Freq = 10e6 / 3.0;
        unsigned int Seg1PulseCount = static_cast<unsigned int>(static_cast<int>((Seg1Freq / MaxGateTime))); if (Seg1PulseCount > MaxCounter) Seg1PulseCount = MaxCounter;
        double Seg2Freq = 2.5e6;
        unsigned int Seg2PulseCount = static_cast<unsigned int>(static_cast<int>((Seg2Freq / MaxGateTime))); if (Seg2PulseCount > MaxCounter) Seg2PulseCount = MaxCounter;
        double Seg3Freq = 2.0e6;
        unsigned int Seg3PulseCount = static_cast<unsigned int>(static_cast<int>((Seg3Freq / MaxGateTime))); if (Seg3PulseCount > MaxCounter) Seg3PulseCount = MaxCounter;
        FloatM1D Seg1Vals, Seg2Vals, Seg3Vals;
        bool test_failed = false;

        if (do_freq) {
            // Following 3 calls are dummy calls to ensure those pins are placed in TMU mode. These will be removed once TMU.Connect() API support is added to define the scope of TMU operation.
            TMU.Connect(pins, TMU_DIGITAL_TO_DUT);
            DIGITAL.StartPattern(StringS("MTD1Pat2O"));
            TMU.MeasureFrequencyByCount(clkPins[0], Seg1PulseCount, Seg1Freq, Seg1Vals, Seg1Freq);
            TMU.MeasureFrequencyByCount(clkPins[1], Seg2PulseCount, Seg2Freq, Seg2Vals, Seg2Freq);
            TMU.MeasureFrequencyByCount(clkPins[2], Seg3PulseCount, Seg3Freq, Seg3Vals, Seg3Freq);
            DIGITAL.WaitForPattern();
            TMU.Disconnect(pins);
//  cout << "Measured Seg1Freq = " << Seg1Vals << endl;
//  cout << "Measured Seg2Freq = " << Seg2Vals << endl;
//  cout << "Measured Seg3Freq = " << Seg3Vals << endl;
            if (RunTime.BreakpointActive("AfterBurstMTD"))
                RunTime.Breakpoint("AfterBurstMTD", StringS("MTD Odd Test - TestPattern(\"MTD1Pat2O\")\n"));

            test_failed = false;
            utl_IPinML iPins = UTL_GetInternalPinML(clkPins[0]);
            iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
            for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                double freq = Seg1Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK_CLOSE(Seg1Freq, freq, FreqMeasGB);
                if ((freq < (Seg1Freq - FreqMeasGB)) || (freq > (Seg1Freq + FreqMeasGB))) {
                    test_failed = true;
                    fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), Seg1Freq * 1e-6, freq * 1e-6);
                }
            }
            iPins = UTL_GetInternalPinML(clkPins[1]);
            iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
            for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                double freq = Seg2Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK_CLOSE(Seg2Freq, freq, FreqMeasGB);
                if ((freq < (Seg2Freq - FreqMeasGB)) || (freq > (Seg2Freq + FreqMeasGB))) {
                    test_failed = true;
                    fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), Seg2Freq * 1e-6, freq * 1e-6);
                }
            }
            iPins = UTL_GetInternalPinML(clkPins[2]);
            iPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
            for (it1 = iPins.Begin(); !it1.End(); ++it1) {
                double freq = Seg3Vals[(*it1).GetSite()][(*it1).GetPinIndex()];
                CHECK_CLOSE(Seg3Freq, freq, FreqMeasGB);
                if ((freq < (Seg3Freq - FreqMeasGB)) || (freq > (Seg3Freq + FreqMeasGB))) {
                    test_failed = true;
                    fprintf(stdout, "Site %d, Pgid %d, Expected %fMHz, Measured %fMHz\n", (*it1).GetSite(), (*it1).GetPgid(), Seg3Freq * 1e-6, freq * 1e-6);
                }
            }
            DLOG.Value(IntM(test_failed), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailMTD", UTL_VOID, 720);
        }
    }
    ev_RunTime.Zap(TRUE);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test
    cout << "End of GX WFCompiler Multiple Time Domain tests" << endl << endl;
}

// ***************************************************************************** 
