//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      GXHWMSTestLib.cpp
//
// Description:
//      Enginerring unit test for testing GX HWMS operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include <unit_test/LtxUtso.h>
#include "GX_WFCompiler.h"
// #include <stdexcept>
// #include "VarInternals.h"

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"

#undef TC
#undef A
#undef F

// *****************************************************************************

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


static std::string ExecString;

TMResultM ExecPat()
{
    if (ExecString.size() > 0)
        return DIGITAL.TestPattern(ExecString.c_str());
    return TM_FAIL;
}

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
    OpVar var("EnaSystemCheck");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping TEST(GXSystemCheckTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXSystemCheckTest)" << endl;

    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);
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

TEST(GXBasicFunc)
{
    OpVar var("EnaBasicFunc");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX BasicFunc tests" << endl;
        return;
    }
    cout << endl << "Start of GX BasicFunc tests" << endl;
    PinML pins("AllPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("FuncTest", "ACMask", "DCMask", "FuncSetup1", "HWMSLevels");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("AllPins");
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        //bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Basic Functional Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("BasicFunc1"), true, TM_PASS);
        DLOG.Functional(logPins, resultM, UTL_VOID, "FailBasicFunc", UTL_VOID, 20, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
 
        if (IsOnTester()) {
            patCycles = 61;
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
                //if (nfails != expectedFails)
                    //has_fail = true;
                if (ShowResults || (nfails != expectedFails))
                    fprintf(stdout, "Site %d, Pgid %3d - nfails = %d. Expected %d\n", (*it1).GetSite(), (*it1).GetPgid(), nfails, expectedFails);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"BasicFunc1\")\n"));
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test

    cout << "End of GX BasicFunc tests" << endl;
}

// ***************************************************************************** 

TEST(GXHWMS)
{
    OpVar var("EnaHWMS");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX HWMS tests" << endl;
        return;
    }
    cout << endl << "Start of GX HWMS tests" << endl;
    PinML pins("AllPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("HWMSTest1", "ACMask", "DCMask", "HWMSSetup1", "HWMSLevels");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())
    {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        UTL::PatternSetup setup("HWMSSetup1");

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("CompPins");
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS Functional Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("HWMSBurst"), true, TM_PASS);
        if (IsOnTester()) {
            std::vector<unsigned int> cycleCounts;
            Sites save_sites = ActiveSites;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                 RunTime.SetActiveSites(*s1);
                 cycleCounts.push_back(getTotalCycleCountFunc(logPins));
fprintf(stdout, "SITE%d = %d cycles\n", *s1, cycleCounts[cycleCounts.size() - 1]);
            }
            RunTime.SetActiveSites(save_sites);
            for (int ii = 0; ii < cycleCounts.size(); ii++) {
                for (int zz = ii + 1; zz < cycleCounts.size(); zz++) {
                    if (ii != zz) {
                        CHECK(cycleCounts[ii] != cycleCounts[zz]);
                        if (cycleCounts[ii] == cycleCounts[zz]) {
                            has_fail = true;
                            fprintf(stdout, "SITE%d cycles = %d, SITE%d cycles = %d - Expect them to not be equal.\n", ii+1, cycleCounts[ii], zz+1, cycleCounts[zz]);
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS Test - TestPattern(\"HWMSBurst\")\n"));
        else if (has_fail)
            RunTime.Breakpoint("AfterBurstF", StringS("HWMS Test - TestPattern(\"HWMSBurst\")\n"));

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Global Functional Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("GlobalBurst"), true, TM_PASS);
 
        if (IsOnTester()) {
            std::vector<unsigned int> cycleCounts;
            Sites save_sites = ActiveSites;
            for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                 RunTime.SetActiveSites(*s1);
                 cycleCounts.push_back(getTotalCycleCountFunc(logPins));
                 fprintf(stdout, "SITE%d = %d cycles\n", *s1, cycleCounts[cycleCounts.size() - 1]);
            }
            RunTime.SetActiveSites(save_sites);
            for (int ii = 0; ii < cycleCounts.size(); ii++) {
                for (int zz = ii + 1; zz < cycleCounts.size(); zz++) {
                    if (ii != zz) {
                        CHECK(cycleCounts[ii] == cycleCounts[zz]);
                        if (cycleCounts[ii] != cycleCounts[zz]) {
                            has_fail = true;
                            fprintf(stdout, "SITE%d cycles = %d, SITE%d cycles = %d - Expect them to be equal.\n", ii+1, cycleCounts[ii], zz+1, cycleCounts[zz]);
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("HWMS Sync Test - TestPattern(\"GlobalBurst\")\n"));
        DLOG.Value(pins, IntM(has_fail), IntM(false), IntM(false), UTL_VOID, UTL_VOID, "FailHWMS", UTL_VOID, 60);
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test

    cout << "End of GX HWMS tests" << endl;
}

// ***************************************************************************** 

TEST(GXHWMSSyncReference)
{
    OpVar var("EnaHWMSSyncRef");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX HWMS SyncReference tests" << endl;
        return;
    }
    cout << endl << "Start of GX HWMS SyncReference tests" << endl;
    PinML pins("AllPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("HWMSTest1", "ACMask", "DCMask", "HWMSSetup1Sync", "HWMSLevels", "MySyncTable");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())
    {
        DLOG.Functional(pins, TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

        UTL::PatternSetup setup("HWMSSetup1Sync");

        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("CompPins");
        PinML trigInPin("trigIn");
        PinML trigIn2Pin("trigIn2");
        utl_IPinML logIPins = UTL_GetInternalPinML(logPins);
        logIPins.SetFilter(GX::WFCompilerManager::GetHardwareTypes());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0;
        bool has_fail = false;

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing HWMS SyncReference Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.ConnectSyncRefs ("HWMSSyncBurst");
        SYS.ConnectSyncRef(trigInPin, "SyncIn1");
        SYS.ConnectSyncRef(trigIn2Pin, "SyncIn2");

        BoolM flag1State = true;
        BoolM flag2State = true;
        BoolM expectedFlag1State = false;
        BoolM expectedFlag2State = false;

        // clear flags at start of pattern
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);                    // clear the F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);                    // clear the F2 flag

        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        DIGITAL.StartPattern(StringS("HWMSSyncBurst"));             // start the pattern
        expectedFlag1State = true;                                  // pattern advances to first flag loop and sets f1 true
        if (IsOnTester()) {
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, expectedFlag1State);   // wait until the pattern reaches the point where it sets F1 true
            CHECK_EQUAL(status, false);   
        }                             // no timeout
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
        CHECK_EQUAL(expectedFlag1State, flag1State);      

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"HWMSSyncBurst\") - All sites in F1 loop\n"));

        //
        // Loop over sites and set flag 1 false one at a time.
        Sites save_sites = ActiveSites;
        for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {

            cout << "looping on site:" << *s1 << endl;

            // clear trigger on all sites and make sure that it is clear
            SYS.ClearTrigger(trigInPin);
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, BoolM1D(false)));
            SYS.ClearTrigger(trigIn2Pin);
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigIn2Pin, BoolM1D(false)));
            
            DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
            CHECK_EQUAL (expectedFlag1State, flag1State);
            DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
            CHECK_EQUAL (expectedFlag2State, flag2State);

            cout << " Before writing Flag1 false for site " << *s1;
            cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

            // Setting flag 1 to false to release this site to advance to flag loop 2
            expectedFlag1State[*s1] = false;
            expectedFlag2State[*s1] = true;

            // set flag 1 false on a single site
            DIGITAL.SetFlag (DIGITAL_FLAG_F1, expectedFlag1State); // clear flag on 1 site to allow it to continue
            TIME.Wait(.1);
            if (IsOnTester()) {
                BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, expectedFlag2State);   // wait until the pattern reaches the point where it sets F2 true
                CHECK_EQUAL (false, status);                          // no timeout
            }
            // check flags
            DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
            CHECK_EQUAL (expectedFlag1State, flag1State);
            DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
            CHECK_EQUAL (expectedFlag2State, flag2State);

            cout << " After writing Flag1 false for site " << *s1;
            cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

            // Check the trigger state
            BoolM1D expectedTriggerState(1, false);
            expectedTriggerState[*s1][0] = true;
            CHECK_EQUAL(expectedTriggerState, SYS.ReadTriggerState(trigInPin, expectedTriggerState));
            cout << "site " << *s1 << " triggerState=" <<  SYS.ReadTriggerState(trigInPin, expectedTriggerState) << endl;
            CHECK_EQUAL(expectedTriggerState, SYS.ReadTriggerState(trigIn2Pin, expectedTriggerState));
            cout << "site " << *s1 << " trigger2State=" <<  SYS.ReadTriggerState(trigIn2Pin, expectedTriggerState) << endl;

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"HWMSSyncBurst\") - Clearing F1 loop for one site\n"));
      
        }

        DIGITAL.AbortPattern();       // just in case any are still running
        SYS.DisconnectSyncRef(trigIn2Pin);
        DIGITAL.DisconnectSyncRefs();

        cout << "----------------------------------------------------------------------------"  << endl;
        cout << "  Performing Global Sync Reference Tests" << endl;
        cout << "----------------------------------------------------------------------------"  << endl;

        DIGITAL.ConnectSyncRefs ("GlobalSyncBurst");
        SYS.ConnectSyncRef(trigInPin, "SyncIn1");

        expectedFlag1State = false;
        expectedFlag2State = false;

        // clear flags at start of pattern
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);                    // clear the F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);                    // clear the F2 flag

        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        DIGITAL.StartPattern(StringS("GlobalSyncBurst"));   // start the pattern
        expectedFlag1State = true;                                  // pattern advances to first flag loop and sets f1 true
        if (IsOnTester()) {
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, expectedFlag1State);   // wait until the pattern reaches the point where it sets F1 true
            CHECK_EQUAL(status, false);                                // no timeout
        }
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
        CHECK_EQUAL(expectedFlag1State, flag1State);      
      
        // clear trigger on all sites and make sure that it is clear
        SYS.ClearTrigger(trigInPin);
        CHECK_EQUAL(false, SYS.ReadTriggerState(trigInPin, BoolM1D(false)));
            
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);   // check flag states
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        cout << " Before writing Flag1 false";
        cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"GlobalSyncBurst\") - All sites in F1 loop\n"));

        // Setting flag 1 to false to release this site to advance to flag loop 2
        expectedFlag1State = false;
        expectedFlag2State = true;

        // set flag 1 false on a single site
        DIGITAL.SetFlag (DIGITAL_FLAG_F1, expectedFlag1State); // clear flag on 1 site to allow it to continue
        TIME.Wait(.1);
        if (IsOnTester()) {
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, expectedFlag2State);   // wait until the pattern reaches the point where it sets F2 true
            CHECK_EQUAL (false, status);                 // no timeout
        }         
        // check flags
        DIGITAL.ReadFlag (DIGITAL_FLAG_F1, flag1State, expectedFlag1State);
        CHECK_EQUAL (expectedFlag1State, flag1State);
        DIGITAL.ReadFlag (DIGITAL_FLAG_F2, flag2State, expectedFlag2State);            
        CHECK_EQUAL (expectedFlag2State, flag2State);

        cout << " After writing Flag1 false";
        cout << " Flag1State=" << flag1State << " Flag2State=" << flag2State << endl;

        // Check the trigger state
        BoolM1D expectedTriggerState(1, true);
        CHECK_EQUAL(expectedTriggerState, SYS.ReadTriggerState(trigInPin, expectedTriggerState));
        cout << " triggerState=" <<  SYS.ReadTriggerState(trigInPin, expectedTriggerState) << endl;

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("BasicFunc Test - TestPattern(\"GlobalSyncBurst\") - All sites in F2 loop\n"));

        DIGITAL.AbortPattern();       // just in case any are still running
        SYS.DisconnectSyncRef(trigInPin);
        DIGITAL.DisconnectSyncRefs();

    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT); // Disconnect the pins after test

    cout << "End of GX HWMS SyncReference tests" << endl;
}

// ***************************************************************************** 

TEST(GXHWMSFlagsCounterTest)
{
    OpVar var("EnaHWMSFlagCounter");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping GX HWMS Flag and Counter tests" << endl;
        return;
    }
    cout << endl << "Start of GX HWMS Flag and Counter tests" << endl;
    PinML pins("AllPins");

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT); // Connect the pins before test
    UnitTestSetupObjects setupObjects("HWMSTest1", "ACMask", "DCMask", "HWMSSetup1", "HWMSLevels");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid())
    {
        UTL::PatternSetup setup("HWMSSetup1");
        DIGITAL.SetTimeout(2);

        static const DigitalFlagS setFlag[3] = { DIGITAL_FLAG_F1, DIGITAL_FLAG_F2, DIGITAL_FLAG_F3 };
        static const UnsignedS CountWhenRunning[3] = { 3, 3, 101}; 
        static const UnsignedS CountWhenDone[3] = { 8, 83, 146};
        static const StringS burstName[3] = {"FlagCounterHWMSBurst_F1", "FlagCounterHWMSBurst_F2", "FlagCounterHWMSBurst_F3"};
        static const StringS flagStr[3] = { "_F1", "_F2", "_F3" };
        
        Sites SaveSites = ActiveSites;
        if (IsOnTester()) {
            BoolM flags;
            cout << "-----------------------------------------------" << endl;
            cout << "  Performing HWMS SetFlag / ReadFlag / WaitForFlag"   << endl;
            cout << "-----------------------------------------------" << endl;
            // check CPU flag
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
            CHECK(flags == false);
            const int maxFlags = 3;
            for (int i = 0; i < maxFlags; i++) {
                DIGITAL.StartPattern(burstName[i], false);
                BoolM flag_status = DIGITAL.WaitForFlag(setFlag[i], true);
                CHECK_EQUAL(false, flag_status);
                DigitalPatternStatusM status = DIGITAL_PATTERN_IDLE, simStatusValue = DIGITAL_PATTERN_RUNNING;
                DIGITAL.ReadPatternStatus(status, simStatusValue);
                CHECK_EQUAL(simStatusValue, status);
                // Check all the sites have flag set
                BoolM flagRead = false;
                DIGITAL.ReadFlag(setFlag[i], flagRead, true);
                cout << " Before SetFlag" << flagStr[i];
                cout << "     flagRead=" << flagRead << endl;
                CHECK_EQUAL(true, flagRead);
                UnsignedM Value(0);
                UnsignedM expCountValue(CountWhenRunning[i]);
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, expCountValue);
                cout << "     CycleCounter=" << Value << endl;
                CHECK_EQUAL(expCountValue, Value);
                // Reset the flag from one site at a time, check the status
                BoolM flagS = true;
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    // Set one site false, leaving rest of the sites unchanged
                    flagS[*siteItr] = false;
                    DIGITAL.SetFlag(setFlag[i], flagS);
                    flag_status = DIGITAL.WaitForFlag(setFlag[i], flagS);
                    CHECK_EQUAL(false, flag_status);
                    // Wait for pattern to finish for that site
                    RunTime.SetActiveSites(*siteItr);
                    DIGITAL.WaitForPattern();
                    RunTime.SetActiveSites(SaveSites);
                    // Check the pattern status for all the sites
                    status = DIGITAL_PATTERN_IDLE;
                    simStatusValue[*siteItr] = DIGITAL_PATTERN_IDLE;
                    DIGITAL.ReadPatternStatus(status, simStatusValue);
                    CHECK_EQUAL(simStatusValue, status);
                    // Check all the sites have correct flag state
                    flagRead = true;
                    DIGITAL.ReadFlag(setFlag[i], flagRead, flagS);
                    cout << " After SetFlag" << flagStr[i];
                    cout << "    flagRead=" << flagRead << endl; 
                    CHECK_EQUAL(flagS, flagRead);
                    UnsignedM Value(0);
                    expCountValue[*siteItr] = CountWhenDone[i];
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, Value, expCountValue);
                    cout << "     CycleCounter=" << Value << endl;
                    CHECK_EQUAL(expCountValue, Value);
                }
                // safely abort the flag loop pattern
                DIGITAL.AbortPattern();
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("HWMS Test - TestPattern(\"FlagCounterHWMSBurst\")\n"));
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    cout << "End of GX HWMS Flag and Counter tests" << endl;
}

// ***************************************************************************** 
