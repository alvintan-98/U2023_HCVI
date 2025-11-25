//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      GX1DCLPatTestHUTLib.cpp
//
// Description:
//      Enginerring unit test for testing GX PatternBurst operation based on Dmd PatternBurst.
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

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

// ---------------------------------------------------------------------------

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

// ---------------------------------------------------------------------------
static utl_HWAttr &GetGXHWAttrFilter()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

//----------------------------------------------------------------------------
bool IsLoopback() {
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return loopback;
}

//----------------------------------------------------------------------------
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
void DisplayEvents(const char *msg)
{
    if(IsDebug()) {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // GX only
    }
}

//----------------------------------------------------------------------------

int32 getTotalCycleCountFunc(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GetGXHWAttrFilter());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB;
    int32 val = reg.read(regAddr);
    return val;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    OpVar var("Enable_GXSystemCheckTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false)) {
        cout << endl << "Skipping TEST(GXSystemCheckTest)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXSystemCheckTest)" << endl;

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

//----------------------------------------------------------------------------

TEST(GX1DCLPatTest_In_Out_Pins)
{
    OpVar var("Enable_GX1DCLPatTest_In_Out_Pins");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GX1DCLPatTest_In_Out_Pins)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GX1DCLPatTest_In_Out_Pins)" << endl;

    UnitTestSetupObjects setupObjects(/*"AutoConfig_SlotNSeg1Site1_48", */"Flow1_OnStart_0_0__0", "Mask1", "DIGSetup1", "diag_levels");
    RunTime.GetActivePatternSetup().SetActivePins("TPins");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        TMResultM resultsM;
        PinML pins("PG1");
        PinML logPins("PG1");

        DIGITAL.SetTimeout(2);
        TMResultM resultM;

        PinML inPins1 ("PG1ev");
        PinML outPins1 ("PG1od");

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // connect before the functional burst

        cout << "--------------------------------------"  << endl;
        cout << "  Performing Basic/Contact TestPattern(Th0)" << endl;
        cout << "--------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Th0"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }

extern void EV_BreakPoint(const char *);
EV_BreakPoint("TEST(GX1DCLPatTest_In_Out_Pins) - After Th0 pattern burst");

        }

        if (IsOnTester()) {
            int32 pat0Cycle = 232; //160;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0Cycle);
            if (cycleCount != pat0Cycle) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0Cycle << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0) - PASS expected\n"));

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // disconnect after the functional burst

        //---------- Testing Pin modes API(Drv,Load,Cmp) settings  ------------
        DIGITAL.SetDriveMode(inPins1, DIGITAL_DRV_MODE_ON);
        DIGITAL.SetLoadMode(inPins1, DIGITAL_LD_MODE_OFF);

        DIGITAL.SetDriveMode(outPins1, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetCompareMode(outPins1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetLoadMode(outPins1, DIGITAL_LD_MODE_VTT);

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // if connectis absent then pin mode is not activated

        if (RunTime.BreakpointActive("BeforeBurst"))
            RunTime.Breakpoint("BeforeBurst", StringS("Before TestPattern  (Th0)\n"));

        cout << "--------------------------------------"  << endl;
        cout << "  Pin modes API(Drv,Load,Cmp) settings and run TestPattern(Th0)" << endl;
        cout << "--------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Th0"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0) - PASS expected\n"));

        cout << "--------------------------------------"  << endl;
        cout << "   Compare mode MASK tests TestPattern(Th0MskAll)" << endl;
        cout << "   mask  all pins" << endl;
        cout << "--------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Th0MskAll"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL); // first run with fails
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester()) {
            int32 pat0Cycle = 8;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0Cycle);
            if (cycleCount != pat0Cycle) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0Cycle << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0MskAll) - FAIL expected\n"));

       // Mask All compare bits
        DIGITAL.SetCompareMode(outPins1, DIGITAL_CMP_MODE_MASK);
        resultM = DIGITAL.TestPattern(StringS("Th0MskAll"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                  resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                  RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS); // second run will be pass
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0MskAll) - PASS expected\n"));

        cout << "--------------------------------------"  << endl;
        cout << "   Compare mode MASK tests TestPattern(Th0Msk2Pins)" << endl;
        cout << "   mask 2 pins: P003 and P013" << endl;
        cout << "--------------------------------------"  << endl;
        // restore to PATTERN mode to generate error
        DIGITAL.SetCompareMode(outPins1, DIGITAL_CMP_MODE_PATTERN);
        resultM = DIGITAL.TestPattern(StringS("Th0Msk2Pins"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL); // first run with fails
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        if (IsOnTester()) {
            int32 pat0Cycle = 8;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0Cycle);
            if (cycleCount != pat0Cycle) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0Cycle << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0Msk2Pins) - FAIL expected\n"));

       // Mask compare bits for two pins 2,14
        DIGITAL.SetCompareMode("P003+P013", DIGITAL_CMP_MODE_MASK);
        resultM = DIGITAL.TestPattern(StringS("Th0Msk2Pins"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                  resultM, UTL_VOID, UTL_VOID, UTL_VOID,
                  RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS); // second run will be pass
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0Msk2Pins) - PASS expected\n"));

    }

    cout << "End of TEST(GX1DCLPatTest_In_Out_Pins)" << endl << endl;
}

//----------------------------------------------------------------------------

TEST(TestHsHvInstrumentMode)
{
    OpVar var("Enable_TestHsHvInstrumentMode");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(TestHsHvInstrumentMode)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(TestHsHvInstrumentMode)" << endl;

    PinML pins("PG1");
    PinML HvPins("AllHVPins1");
    PinML HsPins = pins - HvPins;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "DIGSetup1", "diag_levels");
    RunTime.GetActivePatternSetup().SetActivePins("TPins");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        TMResultM resultsM;

        TMResultM test_result = TM_PASS;
        static const char *BPName1 = "BeforeTest";
        if (RunTime.BreakpointActive(BPName1)) {
            StringS UserStr = "Before TestHsHvInstrumentMode \n";
            RunTime.Breakpoint(BPName1, UserStr);
        }

        // Work-around: To make GetInstrumentMode() work for HsPins
        //    DIGITAL.SetInstrumentMode(HsPins, "GX1:PWRMODE:HISPEED");
        //    DIGITAL.SetInstrumentMode(HvPins, "GX1:PWRMODE:HIVOLTAGE");

        // Check HighSpeed (HS) pins setup
        int NumHsPins = HsPins.GetNumPins();
        for (PinMLIter pin_iter = HsPins.Begin(); !pin_iter.End (); ++pin_iter) {
            StringM instrMode = DIGITAL.GetInstrumentMode((*pin_iter), "GX1:PWRMODE");
            //        std::cout << "HS Pin = " << (*pin_iter).GetName() << ", Mode = " << instrMode << std::endl;
            BoolM local_result = instrMode.Equal("GX1:PWRMODE:HISPEED");
            if (local_result != true) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    if (local_result[*siteIter] == false) {
                        test_result[*siteIter] = TM_FAIL;
                    }
                }
            }
        }
        CHECK(test_result == TM_PASS); // All HS pins after test run should be in HS mode

        // Check HighVoltage (HV) pins setup
        int NumHvPins = HvPins.GetNumPins();
        for (PinMLIter pin_iter = HvPins.Begin(); !pin_iter.End (); ++pin_iter) {
            StringM instrMode = DIGITAL.GetInstrumentMode((*pin_iter), "GX1:PWRMODE");
            //        std::cout << "HV Pin = " << (*pin_iter).GetName() << ", Mode = " << instrMode << std::endl;
            BoolM local_result = instrMode.Equal("GX1:PWRMODE:HIVOLTAGE");
            if (local_result != true) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    if (local_result[*siteIter] == false) {
                        test_result[*siteIter] = TM_FAIL;
                    }
                }
            }
        }
        CHECK(test_result == TM_PASS); // All HV pins after test run should be in HV mode

        static const char *BPName2 = "AfterTest";
        if (RunTime.BreakpointActive(BPName2)) {
            StringS UserStr = "After TestHsHvInstrumentMode ";
            UserStr += " Results: ";
            int cnt = 0;
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                char buff[8192];
                if (cnt++ > 0)
                    UserStr += ", ";
                sprintf (buff, "SITE_%d = %s", *siteIter, (test_result[*siteIter] == TM_PASS) ? "TM_PASS" : "TM_FAIL");
                UserStr += buff;
            }
            UserStr += "\n";
            RunTime.Breakpoint(BPName2, UserStr);
        }
    }

    cout << "End of TEST(TestHsHvInstrumentMode)" << endl << endl;
}

//----------------------------------------------------------------------------
