////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      GXExtendedScanHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing very large GX scan pattern anf burst loader operation.
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>

#include <Unison.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/InstrumentTable.h>
#include <instrument_generic/generic/Instrument.h>

#include "PHX_GX1.h"
#include "GX_Opcode.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include <UTL_ModelInterface.h>
#include <UnisonDriver.h>
#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>

#include <UTLErrorHandlerSA.hxx>
#include "GX_PatternLV.h"
#include "GX_WFCompiler.h"
#include "GX_BurstLoader.h"

#include "gx_digital.h"
#include "GX1Globals.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace Cosmos;
bool enable_breakpoint_on_fail =false;

struct PatternLoadInfoStruct {
    char PatName[256];
    bool displayVectors;
};


extern void EV_BreakPoint(const char*);

void ForceBreakPoint(const char* bpname)
{
    if (enable_breakpoint_on_fail)
	EV_BreakPoint(bpname);
}


// Temporary it appears the ScanPat_SingleScanBlock is failing because
// of a pattern decompression problem. uncoment to run this failing pattern, 
// when the decompresison problem is fixed remove 
#define run_failing_test 1
 
// ---------------------------------------------------------------------------

namespace {
    bool systemFail = false;
    unsigned int hut_debug_code = 0;
    const int32 ENABLE_BASIC_TESTS                                         = 0x00000001;
    const int32 ENABLE_BLOCK_BOUNDRY_TEST                                  = 0x00000002;
    const int32 ENABLE_SYSTEM_CHECK                                        = 0x00000004;
    const int32 ENABLE_INCREMENTAL_TEST                                    = 0x00000008;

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

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

// *****************************************************************************

// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; GXPatternLoaderTestLIB.ut)

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;
    return (code);
}


// ---------------------------------------------------------------------------



// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char* breakOnFail = getenv("SCAN_BREAK_ON_FAIL");
    if (breakOnFail != NULL)
	enable_breakpoint_on_fail = true;

    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("SCAN_HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "SCAN_HUT_DEBUG (input string) : " << HUT_DEBUG_STRING 
                  << " - hut_debug_code = " << hut_debug_code << " (0x" 
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "EnableBasicTests", ENABLE_BASIC_TESTS},
	    { "EnaSystemCheck", ENABLE_SYSTEM_CHECK},
        };
        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "SCAN_HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
} // TEST (SetGlobalDebugEnvironment)

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

// *****************************************************************************

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    if (!(hut_debug_code & ENABLE_SYSTEM_CHECK)) {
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

// *****************************************************************************


struct scanFailInfo {
    unsigned cycle;
    unsigned vector;
    int scanReg;
    int scanBit;
};

TEST(GXScanLargePatternTest48ScanPins)
{

    cout << "Start of TEST(GXScanLargePatTest48ScanPins)" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    // fail type                     scan      scan      scan      scan      scan             
    unsigned expectedFailCycles[] = {16860067, 16860648, 16860704, 16863695, 16864290, };

    scanFailInfo expectedScanFails[] = {
        { 16860067, 111660, 27914, 601 },
        { 16860068, 111661, -1, -1 },
        { 16860648, 111664, 27915, 578 },
        { 16860704, 111668, 27916, 30  },
        { 16863695, 111688, 27921, 1 },
        { 16864290, 111688, 27921, 596 },
        { 16864297, 111690, -1, -1 },
    };
    
    
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "VTT_levels", "ScanVLSISetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        PinML allPins("AllPins");
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        
        DIGITAL.SetTimeout(30.0);  // set timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                DIGITAL.SetCompareMode (ee_tpins, DIGITAL_CMP_MODE_PATTERN);
            }
        }
        else {
            DIGITAL.SetCompareMode ("OutPins1+OutPins2+BidPins", DIGITAL_CMP_MODE_PATTERN);
        }

        int scanMaxFails = 10;
        // run the pattern a verify if passes, this loads and executes the pattern.
      	TMResultM resultM = DIGITAL.TestPattern(StringS("ScanPatLargePat48ScanPins"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, scanMaxFails), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK_EQUAL (TM_FAIL,resultM);
        if (resultM != TM_FAIL) {
            ForceBreakPoint("Fail function test");
        }
        Breakpoint("AfterLargePatBurst48ScanPins");

        DigitalPackedFailsStruct cycleData;
        PinML failPin("P047");
        
        UnsignedS startCycle(16860050);
        UnsignedS maxFailCycles(6000);
        cycleData = DIGITAL.CaptureFailCycles(failPin, "ScanPatLargePat48ScanPins", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxFailCycles);

        // There should be 5 failures
        CHECK_EQUAL(5, cycleData.CycleCount);

        // Verify the fail cycles
        SiteIter siteItr = ActiveSites.Begin();             // we are only looking at one site
        for (int failIndex = 0; failIndex < 5; failIndex++) {
            CHECK_EQUAL(0x80000000, cycleData.Data[*siteItr][failIndex]);
            CHECK_EQUAL(expectedFailCycles[failIndex], cycleData.FailCycles[*siteItr][failIndex]);
        }

        IntM numScanRecs = DIGITAL.GetNumScanFails();
        CHECK_EQUAL(7, numScanRecs);
        
        DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
        CHECK(scanInfo.Setup != UTL_VOID);
        CHECK(scanInfo.Patterns.GetSize() >= 1);
        CHECK(scanInfo.Patterns[0] == "ScanPatLargePat48ScanPins");
        CHECK(scanInfo.PatternCounts.GetSize() >= 1);
        CHECK(scanInfo.Pins.GetNumPins() > 0);
        for (int fnum = 0; fnum < numScanRecs; fnum++) {
            CHECK_EQUAL(expectedScanFails[fnum].cycle, scanInfo.FailCount[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].vector, scanInfo.PatternVec[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanReg, scanInfo.ScanRegister[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanBit, scanInfo.ScanBit[*siteItr][fnum]);
        }

    }

    cout << "End of TEST(GXScanLargePatTest48ScanPins)" << endl << endl;
}


TEST(GXScanLargePatternTest32ScanPins)
{

    unsigned expectedFailCycles[] = {16872537, 16872836, 16872837, 16872838, 16873108};

    scanFailInfo expectedScanFails[] = {
        { 16872534, 123527, -1, -1 },
        { 16872537, 123530, 27916, 1 },
        { 16872836, 123530, 27916, 300 },
        { 16872837, 123530, 27916, 301  },
        { 16872838, 123530, 27916, 302 },
        { 16873108, 123530, 27916, 572 },
        { 16873139, 123532, -1, -1 },
    };
    

    cout << "Start of TEST(GXScanLargePatTest32ScanPins)" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "VTT_levels", "ScanVLSISetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        PinML allPins("AllPins");
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        
        DIGITAL.SetTimeout(30.0);  // set timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                DIGITAL.SetCompareMode (ee_tpins, DIGITAL_CMP_MODE_PATTERN);
            }
        }
        else {
            DIGITAL.SetCompareMode ("OutPins1+OutPins2+BidPins", DIGITAL_CMP_MODE_PATTERN);
        }

        
        // run the pattern a verify if passes, this loads and executes the pattern.
        int scanMaxFails = 10;
      	TMResultM resultM = DIGITAL.TestPattern(StringS("ScanPatLargePat32ScanPins"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, scanMaxFails), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK_EQUAL (TM_FAIL,resultM);
        if (resultM == TM_PASS) {
            ForceBreakPoint("Fail function test");
        }
        Breakpoint("AfterLargePatBurst32ScanPins");

        DigitalPackedFailsStruct cycleData;
        PinML failPin("P031");
        
        UnsignedS startCycle(16872534);
        UnsignedS maxFailCycles(1000);
        cycleData = DIGITAL.CaptureFailCycles(failPin, "ScanPatLargePat32ScanPins", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxFailCycles);
        

        // There should be 5 failures
        CHECK_EQUAL(5, cycleData.CycleCount);

        // Verify the fail cycles
        SiteIter siteItr = ActiveSites.Begin();             // we are only looking at one site
        for (int failIndex = 0; failIndex < 5; failIndex++) {
            CHECK_EQUAL(0x80000000, cycleData.Data[*siteItr][failIndex]);
            CHECK_EQUAL(expectedFailCycles[failIndex], cycleData.FailCycles[*siteItr][failIndex]);
        }

        IntM numScanRecs = DIGITAL.GetNumScanFails();
        CHECK_EQUAL(7, numScanRecs);
        
        DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
        CHECK(scanInfo.Setup != UTL_VOID);
        CHECK(scanInfo.Patterns.GetSize() >= 1);
        CHECK(scanInfo.Patterns[0] == "ScanPatLargePat32ScanPins");
        CHECK(scanInfo.PatternCounts.GetSize() >= 1);
        CHECK(scanInfo.Pins.GetNumPins() > 0);
        for (int fnum = 0; fnum < numScanRecs; fnum++) {
            CHECK_EQUAL(expectedScanFails[fnum].cycle, scanInfo.FailCount[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].vector, scanInfo.PatternVec[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanReg, scanInfo.ScanRegister[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanBit, scanInfo.ScanBit[*siteItr][fnum]);
        }

    }
    

    cout << "End of TEST(GXScanLargePatTest32ScanPins)" << endl << endl;
}


TEST(GXScanLargePatternTest12ScanPins)
{
    cout << "Start of TEST(GXScanLargePatTest12ScanPins)" << endl << endl;

    unsigned expectedFailCycles[] = {16860668, 16860733, 16860770, 16864922 };

    scanFailInfo expectedScanFails[] = {
        { 16860668, 111664, 27915, 598 },
        { 16860672, 111665, -1, -1 },
        { 16860733, 111668, 27916, 59 },
        { 16860770, 111668, 27916, 96 },
        { 16864922, 111696, 27923, 20  },
        { 16865504, 111697, -1, -1  },
    };

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "VTT_levels", "ScanVLSISetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        PinML allPins("AllPins");
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        
        DIGITAL.SetTimeout(30.0);  // set timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                DIGITAL.SetCompareMode (ee_tpins, DIGITAL_CMP_MODE_PATTERN);
            }
        }
        else {
            DIGITAL.SetCompareMode ("OutPins1+OutPins2+BidPins", DIGITAL_CMP_MODE_PATTERN);
        }

        
        // run the pattern a verify if passes, this loads and executes the pattern.
        int scanMaxFails = 10;
      	TMResultM resultM = DIGITAL.TestPattern(StringS("ScanPatLargePat12ScanPins"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, scanMaxFails), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK_EQUAL (TM_FAIL,resultM);
        if (resultM != TM_FAIL) {
            ForceBreakPoint("Fail function test");
        }
        Breakpoint("AfterLargePatBurst12ScanPins");

        DigitalPackedFailsStruct cycleData;
        PinML failPin("P011");
        
        UnsignedS startCycle(16860650);
        UnsignedS maxFailCycles(5000);
        cycleData = DIGITAL.CaptureFailCycles(failPin, "ScanPatLargePat12ScanPins", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxFailCycles);
        

        // There should be 4 failures
        CHECK_EQUAL(4, cycleData.CycleCount);

        // Verify the fail cycles
        SiteIter siteItr = ActiveSites.Begin();             // we are only looking at one site
        for (int failIndex = 0; failIndex < 4; failIndex++) {
            CHECK_EQUAL(0x80000000, cycleData.Data[*siteItr][failIndex]);
            CHECK_EQUAL(expectedFailCycles[failIndex], cycleData.FailCycles[*siteItr][failIndex]);
        }

        IntM numScanRecs = DIGITAL.GetNumScanFails();
        CHECK_EQUAL(6, numScanRecs);
        
        DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
        CHECK(scanInfo.Setup != UTL_VOID);
        CHECK(scanInfo.Patterns.GetSize() >= 1);
        CHECK(scanInfo.Patterns[0] == "ScanPatLargePat12ScanPins");
        CHECK(scanInfo.PatternCounts.GetSize() >= 1);
        CHECK(scanInfo.Pins.GetNumPins() > 0);
        for (int fnum = 0; fnum < numScanRecs; fnum++) {
            CHECK_EQUAL(expectedScanFails[fnum].cycle, scanInfo.FailCount[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].vector, scanInfo.PatternVec[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanReg, scanInfo.ScanRegister[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanBit, scanInfo.ScanBit[*siteItr][fnum]);
        }

    }
    

    cout << "End of TEST(GXScanLargePatTest12ScanPins)" << endl << endl;
}


TEST(GXScanLargePatternTest6ScanPins)
{
    cout << "Start of TEST(GXScanLargePatTest6ScanPins)" << endl << endl;

    unsigned expectedFailCycles[] = {16743568, 16744881, 16744935, 16746116, 16867519 };
    scanFailInfo expectedScanFails[] = {
        { 16743568, 113470, 27717, 492 },
        { 16743678, 113471, -1, -1 },
        { 16744881, 113478, 27719, 597 },
        { 16744935, 113482, 27720, 47 },
        { 16746116, 113490, 27722, 20 },
        { 16746698, 113491, -1, -1 },
        { 16867519, 114312, 27923, 1 },
        { 16868120, 114313, -1, -1 },
    };

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "VTT_levels", "ScanVLSISetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        PinML allPins("AllPins");
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        
        DIGITAL.SetTimeout(30.0);  // set timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                DIGITAL.SetCompareMode (ee_tpins, DIGITAL_CMP_MODE_PATTERN);
            }
        }
        else {
            DIGITAL.SetCompareMode ("OutPins1+OutPins2+BidPins", DIGITAL_CMP_MODE_PATTERN);
        }

        
        // run the pattern a verify if passes, this loads and executes the pattern.
        int scanMaxFails = 10;
      	TMResultM resultM = DIGITAL.TestPattern(StringS("ScanPatLargePat6ScanPins"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, scanMaxFails), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK_EQUAL (TM_FAIL,resultM);
        if (resultM != TM_FAIL) {
            ForceBreakPoint("Fail function test");
        }
        Breakpoint("AfterLargePatBurst6ScanPins");

        DigitalPackedFailsStruct cycleData;
        PinML failPin("P015");
        
        UnsignedS startCycle(16743550);
        UnsignedS maxFailCycles(5000);
        cycleData = DIGITAL.CaptureFailCycles(failPin, "ScanPatLargePat6ScanPins", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxFailCycles);
        

        // There should be 4 failures
        CHECK_EQUAL(5, cycleData.CycleCount);

        // Verify the fail cycles
        SiteIter siteItr = ActiveSites.Begin();             // we are only looking at one site
        for (int failIndex = 0; failIndex < 5; failIndex++) {
            CHECK_EQUAL(0x80000000, cycleData.Data[*siteItr][failIndex]);
            CHECK_EQUAL(expectedFailCycles[failIndex], cycleData.FailCycles[*siteItr][failIndex]);
        }

        IntM numScanRecs = DIGITAL.GetNumScanFails();
        CHECK_EQUAL(8, numScanRecs);
        
        DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
        CHECK(scanInfo.Setup != UTL_VOID);
        CHECK(scanInfo.Patterns.GetSize() >= 1);
        CHECK(scanInfo.Patterns[0] == "ScanPatLargePat6ScanPins");
        CHECK(scanInfo.PatternCounts.GetSize() >= 1);
        CHECK(scanInfo.Pins.GetNumPins() > 0);
        for (int fnum = 0; fnum < numScanRecs; fnum++) {
            CHECK_EQUAL(expectedScanFails[fnum].cycle, scanInfo.FailCount[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].vector, scanInfo.PatternVec[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanReg, scanInfo.ScanRegister[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanBit, scanInfo.ScanBit[*siteItr][fnum]);
        }

    }
    

    cout << "End of TEST(GXScanLargePatTest6ScanPins)" << endl << endl;
}


TEST(GXScanLargePatternTest6ScanPins2)
{
    cout << "Start of TEST(GXScanLargePatTest6ScanPins2)" << endl << endl;

    unsigned expectedFailCycles[] = { 16775972, 16776034, 16792208, 16799423, 16800023};
    scanFailInfo expectedScanFails[] = {
        { 16775972, 13956, 3488, 1 },
        { 16776034, 13956, 3488, 63 },
        { 16780780, 13957, -1, -1 },
        { 16792208, 13968, 3491, 1804  },
        { 16799423, 13972, 3492, 4208},
        { 16800023, 13972, 3492, 4808 },
        { 16800024, 13973, -1, -1 },
    };

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "VTT_levels", "ScanVLSISetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {
        
        PinML allPins("AllPins");
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
        
        DIGITAL.SetTimeout(30.0);  // set timeout
        DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                DIGITAL.SetCompareMode (ee_tpins, DIGITAL_CMP_MODE_PATTERN);
            }
        }
        else {
            DIGITAL.SetCompareMode ("OutPins1+OutPins2+BidPins", DIGITAL_CMP_MODE_PATTERN);
        }

        
        // run the pattern a verify if passes, this loads and executes the pattern.
        int scanMaxFails = 10;
      	TMResultM resultM = DIGITAL.TestPattern(StringS("ScanPatLargePat6ScanPins2"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, scanMaxFails), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK_EQUAL (TM_FAIL,resultM);
        if (resultM != TM_FAIL) {
            ForceBreakPoint("Fail function test");
        }
        Breakpoint("AfterLargePatBurst6ScanPins2");

        DigitalPackedFailsStruct cycleData;
        PinML failPin("P015");
        
        UnsignedS startCycle(16743550);
        UnsignedS maxFailCycles(5000);
        cycleData = DIGITAL.CaptureFailCycles(failPin, "ScanPatLargePat6ScanPins2", 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxFailCycles);
        

        // There should be 5 failures
        CHECK_EQUAL(5, cycleData.CycleCount);

        // Verify the fail cycles
        SiteIter siteItr = ActiveSites.Begin();             // we are only looking at one site
        for (int failIndex = 0; failIndex < 5; failIndex++) {
            CHECK_EQUAL(0x80000000, cycleData.Data[*siteItr][failIndex]);
            CHECK_EQUAL(expectedFailCycles[failIndex], cycleData.FailCycles[*siteItr][failIndex]);
        }

        IntM numScanRecs = DIGITAL.GetNumScanFails();
        CHECK_EQUAL(7, numScanRecs);
        
        DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
        CHECK(scanInfo.Setup != UTL_VOID);
        CHECK(scanInfo.Patterns.GetSize() >= 1);
        CHECK(scanInfo.Patterns[0] == "ScanPatLargePat6ScanPins2");
        CHECK(scanInfo.PatternCounts.GetSize() >= 1);
        CHECK(scanInfo.Pins.GetNumPins() > 0);
        for (int fnum = 0; fnum < numScanRecs; fnum++) {
            CHECK_EQUAL(expectedScanFails[fnum].cycle, scanInfo.FailCount[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].vector, scanInfo.PatternVec[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanReg, scanInfo.ScanRegister[*siteItr][fnum]);
            CHECK_EQUAL(expectedScanFails[fnum].scanBit, scanInfo.ScanBit[*siteItr][fnum]);
        }

    }
    

    cout << "End of TEST(GXScanLargePatTest6ScanPins2)" << endl << endl;
}

