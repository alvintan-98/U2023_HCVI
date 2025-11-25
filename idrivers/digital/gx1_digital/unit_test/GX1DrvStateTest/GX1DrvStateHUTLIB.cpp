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

// ---------------------------------------------------------------------------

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

// ---------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// ---------------------------------------------------------------------------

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

// ---------------------------------------------------------------------------

TEST(GX1DCLPatTest_DRV_STATE)
{
    OpVar var("Enable_GX1DCLPatTest_DRV_STATE");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
	cout << endl << "Skipping TEST(GX1DCLPatTest_DRV_STATE)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GX1DCLPatTest_DRV_STATE)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    RunTime.GetActivePatternSetup().SetActivePins("TPins");
    CHECK(setupObjects.Valid());
    if(setupObjects.Valid())
    {
        TMResultM resultsM;
        PinML pins("TPins");
        PinML logPins("TPins"); //("PinsWithoutClks");

        DIGITAL.SetTimeout(2);
        TMResultM resultM;

        PinML inPins1 ("PG1aev");  // pins 0,2,4,6
        PinML outPins1 ("PG1aod"); // pins 1,3,5,7

        DIGITAL.SetDriveMode(inPins1, DIGITAL_DRV_MODE_PATTERN); // was ON
        DIGITAL.SetLoadMode(inPins1, DIGITAL_LD_MODE_VTT); //was OFF

        DIGITAL.SetDriveMode(outPins1, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetCompareMode(outPins1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetLoadMode(outPins1, DIGITAL_LD_MODE_VTT);

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // if connect is absent then pin mode is not activated

        DIGITAL.SetDriveState(inPins1, DIGITAL_DRV_STATE_OFF);

        cout << "--------------------------------------"  << endl;
        cout << " Testing DIGITAL_DRV_STATE_HIGH (Th0dsh)" << endl;
        cout << "--------------------------------------"  << endl;

        // Testing setting for DIGITAL_DRV_STATE_HIGH
        DIGITAL.SetDriveState(inPins1, DIGITAL_DRV_STATE_HIGH);

        resultM = DIGITAL.TestPattern(StringS("Th0dsh"), true, TM_PASS);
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

        if (IsOnTester()) {
            int32 pat0Cycle = 1;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0Cycle);
            if (cycleCount != pat0Cycle) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0Cycle << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint("AfterTest", StringS("After TestPattern(Th0dsh)\n"));

        cout << "--------------------------------------"  << endl;
        cout << " Testing DIGITAL_DRV_STATE_LOW (Th0dsl)" << endl;
        cout << "--------------------------------------"  << endl;
        // Testing setting for DIGITAL_DRV_STATE_LOW
        DIGITAL.SetDriveState(inPins1, DIGITAL_DRV_STATE_LOW);
        resultM = DIGITAL.TestPattern(StringS("Th0dsl"), true, TM_PASS);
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
        if (IsOnTester()) {
            int32 pat0Cycle = 1;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0Cycle);
            if (cycleCount != pat0Cycle) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0Cycle << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint("AfterTest", StringS("After TestPattern(Th0dsl)\n"));


        DIGITAL.SetDriveMode(inPins1, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetLoadMode(inPins1, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetDriveState(inPins1, DIGITAL_DRV_STATE_OFF);// changing state for changing buffer state.

        DIGITAL.SetDriveMode(outPins1, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetCompareMode(outPins1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetLoadMode(outPins1, DIGITAL_LD_MODE_VTT);

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);


        DigitalCmpStateM1D ExpectedCmpState;
        DigitalCmpStateM1D CmpState;

        ExpectedCmpState.Resize(outPins1.GetNumPins());

        // Check _CMP_STATE_HIGH ;
        DIGITAL.SetDriveState(inPins1, DIGITAL_DRV_STATE_HIGH);
        ExpectedCmpState = DIGITAL_CMP_STATE_HIGH;

        DIGITAL.ReadCompareState (outPins1, CmpState, ExpectedCmpState);
        CHECK_EQUAL(ExpectedCmpState,CmpState);

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint("AfterTest", StringS("After SetDriveState(inPins1, DIGITAL_DRV_STATE_HIGH)\n"));

        // Check _CMP_STATE_LOW;
        DIGITAL.SetDriveState(inPins1, DIGITAL_DRV_STATE_LOW);
        ExpectedCmpState = DIGITAL_CMP_STATE_LOW;
        DIGITAL.ReadCompareState (outPins1, CmpState, ExpectedCmpState);
        CHECK_EQUAL(ExpectedCmpState,CmpState);

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint("AfterTest", StringS("After SetDriveState(inPins1, DIGITAL_DRV_STATE_LOW)\n"));

        // Check _CMP_STATE_OFF;
        DIGITAL.SetDriveState(inPins1, DIGITAL_DRV_STATE_OFF);
        ExpectedCmpState = DIGITAL_CMP_STATE_FLOAT;
        DIGITAL.ReadCompareState (outPins1, CmpState, ExpectedCmpState);
        CHECK_EQUAL(ExpectedCmpState,CmpState);

        if (RunTime.BreakpointActive("AfterTest"))
            RunTime.Breakpoint("AfterTest", StringS("After SetDriveState(inPins1, DIGITAL_DRV_STATE_OFF)\n"));

        DIGITAL.SetDriveMode(inPins1, DIGITAL_DRV_MODE_OFF);
    }

    cout << "End of TEST(GX1DCLPatTest_DRV_STATE)" << endl << endl;
}

// ---------------------------------------------------------------------------
