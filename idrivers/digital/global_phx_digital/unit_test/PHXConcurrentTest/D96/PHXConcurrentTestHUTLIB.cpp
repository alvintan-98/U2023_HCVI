////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      PHXConcurrentTestHUTLIB.cpp
//
// Description:
//      Hardware unit test for testing Concurernt Test operation.
//
////////////////////////////////////////////////////////////////////////////////

// Legacy enVision includes
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#ifndef EVO_CTEST_HXX
#include <EVO_CTest.hxx>
#endif

#ifndef UTL_UTEST_H
#include <UTL_UTest.h>
#endif

#include <UTL_MidData.h>
#include <BasicVarInterface.h>

// Unison includes
#include <UTLDMDHelpers.h>
#include <UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <unit_test/LtxUtso.h>
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UTL_ModelInterface.h"

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Extern declaration (e.g., methods which are in the application library)
extern void SetupUTestDynamicFuncTable (int NumFuncTableSize, void *FuncTableArrayPtr);
extern void SetupCTestDynamicFuncTable (int NumFuncTableSize, void *FuncTableArrayPtr);
extern void DAfterTestBreakPoint (StringS FuncName, const char *FuncDebugInfo);
extern TMResultM FuncBurst (PinML Pins, PinML TestPin, StringS BurstName, BoolS ExpectFuncFail);
extern TMResultM FuncBurstCTest (PinML Pins, PinML TestPin, StringS BurstName, IntS IgnoreCount, BoolS StopOnFail, DigitalCollectModeS CollectMode, IntS CollectSize, BoolS EnableDatalog, TMResultM ExpectedResult, IntS Phase);
extern TMResultM CheckFlag (const StringS &BurstName, const DigitalFlagS &Flag, const BoolM &ExpectValue);
extern TMResultM CheckAndResetFlag (const StringS &BurstName, const DigitalFlagS &Flag, const BoolM &ExpectValue);
extern TMResultM CheckFuncBurstCycleCount (const StringS& BurstName, const UnsignedM &ExpectedCount);
extern TMResultM CheckFuncBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode, const TMResultM& ExpectedResult, const UnsignedM1D& ExpectedFailCycleNumbers, const UnsignedM1D& ExpectedFailPinsCount, const BoolM2D& ExpectedPinFails, const IntM1D& ExpectedFailScanBits);

extern TMResultM CheckSecAPat2StopOnFailFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode);
extern TMResultM CheckSecBPat2StopOnFailFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode);
extern TMResultM TestPinSync(const PinML& Pins, const PinML& TestPin, const StringS& BurstName, const StringS& SyncRef, const PinM& DigTrigPin, const PinML& VIPins, const IntS& NumSamples, const DigitalCollectModeS& CollectMode, const IntS& CollectSize, const BoolS& EnableDatalog, const TMResultM& ExpectedResult, const IntS& Phase);

extern TMResultM CheckSecAPat2BasicBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode);
extern TMResultM CheckSecBPat2BasicBurstFailData (const StringS& BurstName, const PinML& Pins, const DigitalCollectModeS& CollectMode);
extern TMResultM CheckFuncBurstResult (const StringS &BurstName, const TMResultM &ExpectedResult);
extern TMResultM SetDigitalLevels (const PinML &Pins, const StringS &Param, const FloatS &NewValue, const StringS &DebugString);
extern TMResultM CheckDigitalLevels (const PinML &Pins, const StringS &Param, const FloatS &ExpectValue, const StringS &DebugString, const BoolS Display = true);
extern TMResultM SetDigitalPeriod (const StringS &Param, const StringS &TimesetName, const FloatS &NewValue, const StringS &DebugString);
extern TMResultM CheckDigitalPeriod (const StringS &Param, const StringS &TimesetName, const FloatS &ExpectValue, const StringS &DebugString);
extern TMResultM SetDigitalMarkerInfo (const PinML &Pins, const StringS &TimesetName, const StringS &Alias, const FloatS &NewDriveDataValue, const FloatS &NewStrobeDataValue, const StringS &DebugString);
extern TMResultM CheckDigitalMarkerInfo (const PinML &Pins, const StringS &TimesetName, const StringS &Alias, const FloatS &ExpectDriveDataValue, const FloatS &ExpectStrobeDataValue, const StringS &DebugString);
extern TMResultM CheckActivePeriodTimesets (const StringS &DebugString);
extern TMResultM CheckDigitalFrequency (const StringS &Param, const StringS &TimesetName, const FloatS &ExpectValue, const StringS &DebugString);
extern TMResultM ModifyCounter (const StringS &Param, const StringS &BurstName, const UnsignedM &NewValue, const StringS &DebugString);
extern TMResultM CheckCounter (const StringS &Param, const UnsignedM &ExpectValue, const StringS &DebugString);


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

struct FuncTableSetup {
    int SecIndex;
    TMResultM (*SecFuncPtr)(int);
    const char *SecFuncDebugInfo;
};

#define SECTION_NONE 0
#define SECTION_A 1
#define SECTION_B 2

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static bool onTester = true;
static unsigned int hut_debug_code = 0;
static unsigned int hut_debug_execute_test_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; PHXTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in ...
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in ...
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in ...
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in ...

// ---------------------------------------------------------------------------

static unsigned int
htoi (const char* s)
{
    unsigned int code;
    std::istringstream (s) >> std::hex >> code;

    return (code);
} // htoi ()

static bool SetEnabledSites(const Sites &sites)
{
    int num_sites = sites.GetNumSites();
    if (num_sites > 0) {
        ev_SiteInfo SI;
        for (SiteIter si = sites.Begin(); !si.End(); ++si)
            SI.AddSite(ev_SiteNumber(*si));
        if (EV_CURTP -> GetEnabledSites().SiteChanging (SI)) {
            int nwords = 0;
            const unsigned int *bits = EV_CURTP -> GetEnabledSites().GetAllSiteBits(nwords);
            UTL_UpdateUnisonSites(UTL_ENABLED_SITE_CHANGE, bits, nwords);
        }
        if (EV_CURTP -> GetEnabledSites().NumberOfSites() > 0)
            return true;
    }
    else {
        char bnum[16];
        sprintf(bnum, "%d", num_sites);
        std::string estr("Calling SetEnabledSites() with Invalid Number Of Sites (");
        estr += bnum;
        estr += ").";
        UTL_ReportError( UTL_ERR_INVALID_SITE, estr.c_str(), NULL,
                         __FILE__, __LINE__ );
    }

    return false;
}

// ---------------------------------------------------------------------------

// This should be the 1st TEST
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// ---------------------------------------------------------------------------

// This should be the 2nd TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    onTester = evc_RunTime::ConnectedToTester();
    const char *HUT_DEBUG_STRING = getenv ("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi (HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    const char *HUT_DEBUG_EXECUTE_TEST = getenv ("HUT_DEBUG_EXECUTE_TEST");
    if (HUT_DEBUG_EXECUTE_TEST != NULL) {
        hut_debug_execute_test_code = htoi (HUT_DEBUG_EXECUTE_TEST);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_EXECUTE_TEST << " - hut_debug_execute_test_code : " << hut_debug_execute_test_code << " (0x" << std::hex << hut_debug_execute_test_code << std::dec << ")" << std::endl;
    } // if (HUT_DEBUG_EXECUTE_TEST != NULL)
} // TEST (SetGlobalDebugEnvironment)


static bool SkipTestExecution (int TestNumber)
{
    return ((hut_debug_execute_test_code != 0) && ((hut_debug_execute_test_code & (0x1 << TestNumber)) == 0));
}

// ---------------------------------------------------------------------------

static TMResultM ExecuteUTest (const char *UTestNameToExecute)
{
    TMResultM uTestResult = TM_NOTEST;
    // Step 1 : Find the TestGroup to execute
    EVO_FlowNode *ufn = (EVO_FlowNode *) TR_FindDisplaySymbol (UTestNameToExecute, EV_UTEST);
    if (ufn != NULL) {
        // Step 2 : Execute the configured dynamic TestGroup
        ufn -> Execute ();
        // Step 3 : Check the result of execution of dynamic TestGroup
        UTL_UTest *utest =  ufn -> GetTestGroupExecObj ();
        if (utest != NULL) {
            Expr *result = utest -> GetResultPtr ();
            // Step 4 : Convert the expression value to TMResultM
            const UTL_EnumMidData *enumMidData = UTL_MidData::FindEnumMid("TM_RESULT");
            const type_info *tinfo = enumMidData->GetTypeInfo();
            ExprToBasicVar(*result, uTestResult, tinfo);
        } // if (utest != NULL)
    } // if (ufn != NULL)
    // Step 5 : Return the TestGroup result
    return (uTestResult);
} // ExecuteUTest ()

static TMResultM SetupAndExecuteUTest (int NumUTestFuncTableEntries, FuncTableSetup *UTestFuncTableEntries, const char *UTestNameToExecute)
{
    // Step 1 : Configure the dynamic TestGroup
    SetupUTestDynamicFuncTable (NumUTestFuncTableEntries, UTestFuncTableEntries);
    // Step 2 : Execute the TestGroup
    TMResultM uTestResult = ExecuteUTest (UTestNameToExecute);
    // Step 3 : Return the TestGroup result
    return (uTestResult);
} // SetupAndExecuteUTest ()

static TMResultM ExecuteCTest (const char *CTestNameToExecute)
{
    TMResultM cTestResult = TM_NOTEST;
    // Step 1 : Find the ConcurrentTest to execute
    EVO_FlowNode *cfn = (EVO_FlowNode *) TR_FindDisplaySymbol (CTestNameToExecute, EV_CTEST);
    if (cfn != NULL) {
        // Step 2 : Execute the configured dynamic ConcurrentTest
        cfn -> Execute ();
        // Step 3 : Check the result of execution of dynamic ConcurrentTest
        EVO_CTest *ctest =  cfn -> GetCTestGroupExecObj ();
        if (ctest != NULL) {
            Expr *result = ctest -> GetResultPtr ();
            // Step 4 : Convert the expression value to TMResultM
            const UTL_EnumMidData *enumMidData = UTL_MidData::FindEnumMid("TM_RESULT");
            const type_info *tinfo = enumMidData->GetTypeInfo();
            ExprToBasicVar(*result, cTestResult, tinfo);
        } // if (ctest != NULL)
    } // if (cfn != NULL)
    // Step 5 : Return the ConcurrentTest result
    return (cTestResult);
} // ExecuteCTest ()

static TMResultM SetupAndExecuteCTest (int NumCTestFuncTableEntries, FuncTableSetup *CTestFuncTableEntries, const char *CTestNameToExecute)
{
    // Step 1 : Configure the dynamic ConcurrentTest
    SetupCTestDynamicFuncTable (NumCTestFuncTableEntries, CTestFuncTableEntries);
    // Step 2 : Execute the ConcurrnetTest
    TMResultM cTestResult = ExecuteCTest (CTestNameToExecute);
    // Step 3 : Return the ConcurrentTest result
    return (cTestResult);
} // SetupAndExecuteCTest ()

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

static int Counter0 = 0;
static int Counter1 = 0;
static int Counter2 = 0;

static void EnableCounter ()
{
    Counter0 = Counter1 = Counter2 = 0;
}

static void DisableCounter ()
{
    Counter0 = Counter1 = Counter2 = -1;
}

static void IncCounter (int which)
{
    if (Counter0 != -1) {
        switch (which) {
        case 1: ++Counter0; ++Counter1; break;
        case 2: ++Counter0; ++Counter2; break;
        }
    }
}

static int GetCounter (int which)
{
    switch (which) {
    case 0: return (Counter0);
    case 1: return (Counter1);
    case 2: return (Counter2);
    }
    return (-2);
}

namespace {
    // --------SecA Data----------
    // serial send without capture, word size = 9
    UnsignedM1D SecA_Data2(5, 0x1ff);
    // 4 pin parallel send and capture
    UnsignedM1D SecA_Data3(6, 0xf);

    // --------SecB Data----------
    // 5 pin parallel send and capture
    UnsignedM1D SecB_Data2(4, 0x12);
    // serial capture only, word size = 11
    UnsignedM1D SecB_Data3(3, 0x501);
}

// ---------------------------------------------------------------------------
// None Concurrent Wrapper functions
// ---------------------------------------------------------------------------

static TMResultM Wrapper_Run_Seq2_Th8_DSPPat1(int)
{
    TMResultM local_result = TM_NOTEST;
    UnsignedS WordCount = 4;

    UnsignedM1D Data1(WordCount, 1);

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        Data1[*siteItr][0] = 0x7;
        Data1[*siteItr][1] = 0x18;
        Data1[*siteItr][2] = 0x5;
        Data1[*siteItr][3] = 0xa;
    }

    DIGITAL.DefineParallelSend("P24+P22+P20+P06+P04", "Send1", WordCount);
    DIGITAL.LoadSend("Send1", Data1);
    DIGITAL.StartSend("Send1");

    local_result = DIGITAL.TestPattern("Seq2_Th8_DSP1");

    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th8_DSPPat1 - Check Result");

    return local_result;
}

static TMResultM Wrapper_Run_Seq2_Th9_DSPPat2(int)
{
    TMResultM local_result = TM_NOTEST;
    const UnsignedS WordCount = 4;

    UnsignedM1D Data2(WordCount, 1);

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        Data2[*siteItr][0] = 0x7;
        Data2[*siteItr][1] = 0x8;
        Data2[*siteItr][2] = 0x5;
        Data2[*siteItr][3] = 0xa;
    }

    DIGITAL.DefineParallelSend("P30+P16+P12+P10", "Send2", WordCount);
    DIGITAL.LoadSend("Send2", Data2);
    DIGITAL.StartSend("Send2");

    local_result = DIGITAL.TestPattern("Seq2_Th9_DSP2");

    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th9_DSPPat2 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Run_Seq2_Th10_ScanPat1(int)
{
    TMResultM local_result = DIGITAL.TestPattern ("Seq2_Th10_ScanPat1");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th10_ScanPat1 - Check Result");
    if (local_result == TM_PASS) {
        local_result = CheckFuncBurstCycleCount ("Seq2_Th10_ScanPat1", 161);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th10_ScanPat1 - Check Cycle Count Result");
    }
    return (local_result);
}

static TMResultM Wrapper_Run_Seq2_Th11_ScanPat2(int)
{
    TMResultM local_result = DIGITAL.TestPattern ("Seq2_Th11_ScanPat2");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th11_ScanPat2 - Check Result");
    if (local_result == TM_PASS) {
        local_result = CheckFuncBurstCycleCount ("Seq2_Th11_ScanPat2", 140);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th11_ScanPat2 - Check Cycle Count Result");
    }
    return (local_result);
}

// ---------------------------------------------------------------------------
// SecA Wrapper functions
// ---------------------------------------------------------------------------

static TMResultM Wrapper_FStart_SecA_Seq2_Th1_1 (int)
{
    IncCounter (1);
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecA_Seq2_Th1_3 (int)
{
    IncCounter (1);
    return (FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3));
}

static TMResultM Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1 (int)
{
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th6_ScanPat1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1_nolog (int)
{
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th6_ScanPat1", 0, false, UTL_VOID, UTL_VOID, false, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3 (int)
{
    TMResultM local_result = FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th6_ScanPat1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3);
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3 - Check Result");
    if (local_result == TM_PASS) {
        local_result = CheckFuncBurstCycleCount ("SecA_Seq2_Th6_ScanPat1", 1707);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3 - Check Cycle Count Result");
    }
    return (local_result);
}

static TMResultM Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1 (int)
{
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th7_ScanPat2", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1_nolog (int)
{
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th7_ScanPat2", 0, false, UTL_VOID, UTL_VOID, false, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3 (int)
{
    TMResultM local_result = FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th7_ScanPat2", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3);
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3 - Check Result");
    if (local_result == TM_PASS) {
        local_result = CheckFuncBurstCycleCount ("SecA_Seq2_Th7_ScanPat2", 1707);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3 - Check Cycle Count Result");
    }
    return (local_result);
}

static TMResultM Wrapper_FStart_SecA_Seq2_Th8_ScanPat3Fail_1 (int)
{
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th8_ScanPat3Fail", 0, false, DIGITAL_COLLECT_ALL_PINS, 10, true, TM_FAIL, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecA_Seq2_Th8_ScanPat3Fail_3 (int)
{
    return (FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th8_ScanPat3Fail", 0, false, DIGITAL_COLLECT_ALL_PINS, 10, true, TM_FAIL, 3));
}

static TMResultM Wrapper_Test_SecA_Seq2_Th8_ScanPat3Fail_CycleCount(int)
{
    StringS BurstName = "SecA_Seq2_Th8_ScanPat3Fail";
    UnsignedS ExpectedCount = 1707;
    return CheckFuncBurstCycleCount(BurstName, ExpectedCount);
}

static TMResultM Wrapper_Check_SecA_Seq2_Th8_ScanPat3Fail_FailData (int)
{
    StringS BurstName = "SecA_Seq2_Th8_ScanPat3Fail";
    PinML Pins = "SecA_pins";
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    TMResultM ExpectedResult = TM_FAIL;

    // must use actual returned pinlist order to set the ExpectedPinFail array
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
    if (patternPinInfo.Pins != Pins) {
        std::cout << BurstName << ": patternPinInfo.Pins = " << patternPinInfo.Pins;
        std::cout << ".  Expected = " << Pins << std::endl;
        return TM_FAIL;
    }

    const int nCycles = 5;
    int nPins = Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 0);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        ExpectedFailCycleNumbers[*siteItr][0] = 10;
        ExpectedFailScanBits[*siteItr][0] = -1;
        ExpectedFailCycleNumbers[*siteItr][1] = 134;
        ExpectedFailScanBits[*siteItr][1] = 12;
        ExpectedFailCycleNumbers[*siteItr][2] = 146;
        ExpectedFailScanBits[*siteItr][2] = 24;
        ExpectedFailCycleNumbers[*siteItr][3] = 333;
        ExpectedFailScanBits[*siteItr][3] = 1;
        ExpectedFailCycleNumbers[*siteItr][4] = 540;
        ExpectedFailScanBits[*siteItr][4] = -1;
        if (CollectMode != DIGITAL_COLLECT_PATTERN) {
            ExpectedFailPinsCount[*siteItr][0] = 3;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                StringS pinName = patternPinInfo.Pins[pinIdx].GetName();
                if (pinName == "P10" || pinName == "P12" || pinName == "P14")
                    ExpectedPinFails[*siteItr][0][pinIdx] = false;
            }
            ExpectedFailPinsCount[*siteItr][1] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (patternPinInfo.Pins[pinIdx].GetName() == "P03") {
                    ExpectedPinFails[*siteItr][1][pinIdx] = false;
                    break;
                }
            }
            ExpectedFailPinsCount[*siteItr][2] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (patternPinInfo.Pins[pinIdx].GetName() == "P03") {
                    ExpectedPinFails[*siteItr][2][pinIdx] = false;
                    break;
                }
            }
            ExpectedFailPinsCount[*siteItr][3] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (patternPinInfo.Pins[pinIdx].GetName() == "P03") {
                    ExpectedPinFails[*siteItr][3][pinIdx] = false;
                    break;
                }
            }
            ExpectedFailPinsCount[*siteItr][4] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (patternPinInfo.Pins[pinIdx].GetName() == "P03") {
                    ExpectedPinFails[*siteItr][4][pinIdx] = false;
                    break;
                }
            }
        }
    }

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

// static TMResultM Wrapper_FStart_SecA_Seq2_Th9_DspPat1_1 (int)
// {
//     FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th9_DspPat1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
//     return (TM_PASS);
// }

// static TMResultM Wrapper_FEnd_SecA_Seq2_Th9_DspPat1_3 (int)
// {
//     return (FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th9_DspPat1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3));
// }
// 3 pin parallel send and capture

static TMResultM Wrapper_Run_SecA_Seq2_Th9_DSPPat1 (int)
{
    TMResultM local_result = TM_NOTEST;
    const UnsignedS WordCount = 4;

    UnsignedM1D SecA_Data1(WordCount, 1);
    SecA_Data1[SITE_1][0] = 1;
    SecA_Data1[SITE_1][1] = 2;
    SecA_Data1[SITE_1][2] = 4;
    SecA_Data1[SITE_1][3] = 7;

    DIGITAL.DefineParallelSend("P10+P08+P06", "SecA_Send1", WordCount);
    DIGITAL.LoadSend("SecA_Send1", SecA_Data1);
    DIGITAL.StartSend("SecA_Send1");

    DIGITAL.DefineParallelCapture("P11+P09+P07", "SecA_Capture1", WordCount);
    DIGITAL.StartCapture("SecA_Capture1");

    DIGITAL.ExecutePattern("SecA_Seq2_Th9_DSPPat1");

    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecA_Capture1");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Run_SecA_Seq2_Th9_DSPPat1 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecA_Capture1", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Run_SecA_Seq2_Th9_DSPPat1 - ReadCaptureWordCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecA_Capture1", Data, SecA_Data1);
    for(int ii = 0; ii < SecA_Data1.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecA_Data1[ii], SecA_Data1[ii], UTL_VOID, "Wrapper_Run_SecA_Seq2_Th9_DSPPat1 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_SecA_Seq2_Th9_DSPPat1 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Define_SecA_Send2 (int)
{
    const UnsignedS WordCount = 5;

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        SecA_Data2[*siteItr][0] = 0x3;
        SecA_Data2[*siteItr][1] = 0xc;
        SecA_Data2[*siteItr][2] = 0x30;
        SecA_Data2[*siteItr][3] = 0xc0;
    }

    DIGITAL.DefineSerialSend("P14", "SecA_Send2", WordCount, 9 /* Word Size */, WORD_MSB_FIRST);
    DIGITAL.LoadSend("SecA_Send2", SecA_Data2);

    return TM_PASS;
}

// serial send without capture, word size = 9
static TMResultM Wrapper_Start_SecA_Seq2_Th10_DSPPat2 (int)
{
    DIGITAL.StartSend("SecA_Send2");

    DIGITAL.StartPattern("SecA_Seq2_Th10_DSPPat2");
    return TM_PASS;
}

// serial send without capture, word size = 9
static TMResultM Wrapper_Finish_SecA_Seq2_Th10_DSPPat2 (int)
{
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    TMResultM local_result = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecA_Seq2_Th10_DSPPat2 - Check Result");
    return local_result;
}

// 4 pin parallel send and capture
static TMResultM Wrapper_Start_SecA_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 6;
    SecA_Data3[SITE_1][0] = 0x1;
    SecA_Data3[SITE_1][1] = 0xd;
    SecA_Data3[SITE_1][2] = 0x4;
    SecA_Data3[SITE_1][3] = 0x7;
    SecA_Data3[SITE_1][4] = 0xf;
    SecA_Data3[SITE_1][5] = 0x9;

    DIGITAL.DefineParallelSend("P06+P04+P02+P00", "SecA_Send3", WordCount);
    DIGITAL.LoadSend("SecA_Send3", SecA_Data3);
    DIGITAL.StartSend("SecA_Send3");

    DIGITAL.DefineParallelCapture("P07+P05+P03+P01", "SecA_Capture3", WordCount);
    DIGITAL.StartCapture("SecA_Capture3");

    DIGITAL.StartPattern("SecA_Seq2_Th11_DSPPat3");
    return TM_PASS;
}

// 4 pin parallel send and capture
static TMResultM Wrapper_Finish_SecA_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 6;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecA_Capture3");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecA_Seq2_Th11_DSPPat3 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecA_Capture3", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecA_Seq2_Th11_DSPPat3 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecA_Capture3", Data, SecA_Data3);
    for(int ii = 0; ii < SecA_Data3.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecA_Data3[ii], SecA_Data3[ii], UTL_VOID, "Wrapper_Finish_SecA_Seq2_Th11_DSPPat3 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecA_Seq2_Th11_DSPPat3 - Check Result");
    return local_result;
}

static TMResultM Wrapper_FTest_SecA_Seq2_Th1 (int)
{
    TMResultM local_result = DIGITAL.TestPattern("SecA_Seq2_Th1");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FTest_SecA_Seq2_Th1 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1(int)
{
    PinML Pins = "SecA_pins";
    PinML TestPin = "SecA_pins";
    StringS BurstName = "SecA_Seq2_Th12_Pass";
    IntS IgnoreCount = 0;
    BoolS StopOnFail = FALSE;
    DigitalCollectModeS CollectMode = UTL_VOID;
    IntS CollectSize = UTL_VOID;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 1;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3(int)
{
    PinML Pins = "SecA_pins";
    PinML TestPin = "SecA_pins";
    StringS BurstName = "SecA_Seq2_Th12_Pass";
    IntS IgnoreCount = 0;
    BoolS StopOnFail = FALSE;
    DigitalCollectModeS CollectMode = UTL_VOID;
    IntS CollectSize = UTL_VOID;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 3;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount(int)
{
    StringS BurstName = "SecA_Seq2_Th12_Pass";
    UnsignedS ExpectedCount = 191;
    return CheckFuncBurstCycleCount(BurstName, ExpectedCount);
}

// Vil
static TMResultM Wrapper_Check_Vil_SecA_pins_0_0V_Api_1 (int)
{
    return (CheckDigitalLevels ("SecA_pins", "Vil", 0, "Check_Vil_SecA_pins_0_0V_Api_1", true));
}
// Vih
static TMResultM Wrapper_Check_Vih_SecA_pins_2_8V_Api_3 (int)
{
    return (CheckDigitalLevels ("SecA_pins", "Vih", 2.8, "Check_Vih_SecA_pins_2_8V_Api_3", true));
}
static TMResultM Wrapper_Check_Vih_SecA_InputPins_2_4V_Api_3_2 (int)
{
    return (CheckDigitalLevels ("SecA_InputPins", "Vih", 2.4, "Check_Vih_SecA_InputPins_2_4V_Api_3_2", true));
}
static TMResultM Wrapper_Check_Vih_SecA_BidirectPins_2_8V_Api_3_3 (int)
{
    return (CheckDigitalLevels ("SecA_BidirectPins", "Vih", 2.8, "Check_Vih_SecA_BidirectPins_2_8V_Api_3_3", true));
}
static TMResultM Wrapper_Set_Vih_SecA_InputPins_2_4V_Api_4 (int)
{
    return (SetDigitalLevels ("SecA_InputPins", "Vih", 2.4, "Set_Vih_SecA_InputPins_2_4V_Api_4"));
}
static TMResultM Wrapper_Set_Vih_SecA_InputPins_2_8V_Api_4_2 (int)
{
    return (SetDigitalLevels ("SecA_InputPins", "Vih", 2.8, "Set_Vih_SecA_InputPins_2_8V_Api_4_2"));
}
// Period
static TMResultM Wrapper_Check_Period_SecA_W0_SecA_pg1_200nS_Api_5 (int)
{
    return (CheckDigitalPeriod ("T0", "SecA_W0-SecA_pg1", 200e-9, "Check_Period_SecA_W0_SecA_pg1_200nS_Api_5")); 
}

static TMResultM Wrapper_Set_Period_SecA_W0_SecA_pg1_200nS_Api_6_3(int)
{
    return (SetDigitalPeriod ("T0", "SecA_W0-SecA_pg1", 200e-9, "Set_Period_SecA_W0_SecA_pg1_200nS_Api_6_3"));
}
// Marker L/H
static TMResultM Wrapper_Check_MarkerInfo_LH_SecA_pins_StbData_120_Api_7 (int)
{
    return (CheckDigitalMarkerInfo ("SecA_pins", "SecA_W0-SecA_pg1", "H", UTL_VOID, 120e-9, "Check_MarkerInfo_LH_SecA_pins_StbData_120_Api_7"));
}


static TMResultM Wrapper_Set_MarkerInfo_LH_SecA_pins_StbData_120_Api_8_3 (int)
{
    return (SetDigitalMarkerInfo ("SecA_pins", "SecA_W0-SecA_pg1", "H", UTL_VOID, 120e-9, "Set_MarkerInfo_LH_SecA_pins_StbData_120_Api_8_3"));
}
// Marker 0/1
static TMResultM Wrapper_Check_MarkerInfo_01_SecA_pins_DrvData_40_Api_9 (int)
{
    return (CheckDigitalMarkerInfo ("SecA_pins", "SecA_W0-SecA_pg1", "01", 40e-9, UTL_VOID, "Check_MarkerInfo_01_SecA_pins_DrvData_40_Api_9"));
}

static TMResultM Wrapper_Set_MarkerInfo_01_SecA_pins_DrvData_40_Api_10_2 (int)
{
    return (SetDigitalMarkerInfo ("SecA_pins", "SecA_W0-SecA_pg1", "0", 40e-9, UTL_VOID, "Set_MarkerInfo_SecA_pins_DrvData_40_Api_10_2"));
}
// Flag
static TMResultM Wrapper_Check_Flag_CpuLoop_SecA_True_Api_11 (int)
{
    return (CheckFlag ("SecA_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, true));
}
static TMResultM Wrapper_Check_Flag_CpuLoop_SecA_False_Api_11_2 (int)
{
    return (CheckFlag ("SecA_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, false));
}
// Reset
static TMResultM Wrapper_CheckAndReset_Flag_CpuLoop_SecA_True_Api_12 (int)
{
    return (CheckAndResetFlag ("SecA_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, true));
}


// Rpt
static TMResultM Wrapper_Check_RptCounter_SecA_pins_191_Api_17 (int)
{
    return (CheckCounter ("Cycle", 191, "Check_RptCounter_SecA_pins_191_Api_17")); 
}
static TMResultM Wrapper_Check_RptCounter_SecA_pins_188_Api_17_2 (int)
{
    return (CheckCounter ("Cycle", 188, "Check_RptCounter_SecA_pins_188_Api_17_2")); 
}
static TMResultM Wrapper_Set_RptCounter_SecA_pins_7_Api_18 (int)
{ 
    return (ModifyCounter ("Repeat", "SecA_Pat2.SecA_Pat2", 7, "Set_RptCounter_SecA_pins_7_Api_18"));
}
static TMResultM Wrapper_Set_RptCounter_SecA_pins_10_Api_18_2 (int)
{ 
    return (ModifyCounter ("Repeat", "SecA_Pat2.SecA_Pat2", 10, "Set_RptCounter_SecA_pins_10_Api_18_2"));
}

// Burst
static TMResultM Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20 (int)
{
    return (FuncBurst ("SecA_pins", "SecA_pins", "SecA_Seq2_Th1", false));
}


static TMResultM Wrapper_FTest_SecA_Seq2_Th2_CpuLoop_Pass_Api_20_4 (int)
{
    return (FuncBurst ("SecA_pins", "SecA_pins", "SecA_Seq2_Th5_CpuLoop", false));
}
static TMResultM Wrapper_Check_SecA_Default_Setup (int)
{
    TMResultM return_result = TM_PASS;
    TMResultM result = Wrapper_Check_Vil_SecA_pins_0_0V_Api_1(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 1: Wrapper_Check_Vil_SecA_pins_0_0V_Api_1" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Vih_SecA_pins_2_8V_Api_3(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 2: Wrapper_Check_Vih_SecA_pins_2_8V_Api_3" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Period_SecA_W0_SecA_pg1_200nS_Api_5(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 3: Wrapper_Check_Period_SecA_W0_SecA_pg1_200nS_Api_5" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_MarkerInfo_01_SecA_pins_DrvData_40_Api_9(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 4: Wrapper_Check_MarkerInfo_01_SecA_pins_DrvData_40_Api_9" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_MarkerInfo_LH_SecA_pins_StbData_120_Api_7(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 5: Wrapper_Check_MarkerInfo_LH_SecA_pins_StbData_120_Api_7" << std::endl;
        return_result = result;
    }
    return return_result;     
}
static TMResultM Wrapper_Set_SecA_Default_Setup (int)
{
    TMResultM return_result = TM_PASS;
    TMResultM result = Wrapper_Set_Vih_SecA_InputPins_2_8V_Api_4_2(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 1: Wrapper_Set_Vih_SecA_InputPins_2_8V_Api_4_2" << std::endl;
        return_result = result;
    }
    result = Wrapper_Set_Period_SecA_W0_SecA_pg1_200nS_Api_6_3(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 2: Wrapper_Set_Period_SecA_W0_SecA_pg1_200nS_Api_6_3" << std::endl;
        return_result = result;
    }
    result = Wrapper_Set_MarkerInfo_01_SecA_pins_DrvData_40_Api_10_2(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 3: Wrapper_Set_MarkerInfo_01_SecA_pins_DrvData_40_Api_10_2" << std::endl;
        return_result = result;
    }
    result = Wrapper_Set_MarkerInfo_LH_SecA_pins_StbData_120_Api_8_3(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 4: Wrapper_Set_MarkerInfo_LH_SecA_pins_StbData_120_Api_8_3" << std::endl;
        return_result = result;
    }
    return return_result;     
}
static TMResultM Wrapper_Check_SecA_Levels_1 (int)
{
    TMResultM return_result = TM_PASS;
    TMResultM result = Wrapper_Set_Vih_SecA_InputPins_2_4V_Api_4(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 1: Wrapper_Set_Vih_SecA_InputPins_2_4V_Api_4" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Vih_SecA_InputPins_2_4V_Api_3_2(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 2: Wrapper_Check_Vih_SecA_InputPins_2_4V_Api_3_2" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Vih_SecA_BidirectPins_2_8V_Api_3_3(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 3: Wrapper_Check_Vih_SecA_BidirectPins_2_8V_Api_3_3" << std::endl;
        return_result = result;
    }
    return return_result;     
}
static TMResultM Wrapper_Check_SecA_Timing_1 (int)
{
    TMResultM return_result = TM_PASS;
    // Following tests have been commented out, since the SetPeriod and SetMaker APIs are no longer in place.
    // When their replacement is identified, these tests will be enabled again.
//     TMResultM result = Wrapper_Set_Period_SecA_W0_SecA_pg1_300nS_Api_6(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 1: Wrapper_Set_Period_SecA_W0_SecA_pg1_300nS_Api_6" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_Period_SecA_W0_SecA_pg1_300nS_Api_5_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 2: Wrapper_Check_Period_SecA_W0_SecA_pg1_300nS_Api_5_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Set_MarkerInfo_01_P02_DrvData_60_Api_10(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 3: Wrapper_Set_MarkerInfo_01_P02_DrvData_60_Api_10" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_MarkerInfo_01_P02_DrvData_60_Api_9_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 4: Wrapper_Check_MarkerInfo_01_P02_DrvData_60_Api_9_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_MarkerInfo_01_P00_P04_DrvData_40_Api_9_3(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 5: Wrapper_Check_MarkerInfo_01_P00_P04_DrvData_40_Api_9_3" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Set_MarkerInfo_LH_P03_P05_StbData_50_Api_8(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 6: Wrapper_Set_MarkerInfo_LH_P03_P05_StbData_50_Api_8" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_FTest_SecA_Seq2_Th1_Fail_P03_P05_Api_20_3(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 7: Wrapper_FTest_SecA_Seq2_Th1_Fail_P03_P05_Api_20_3" << std::endl;
//         return_result = result;   
//     }
//     result = Wrapper_Set_MarkerInfo_LH_P03_P05_StbData_120_Api_8_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 8: Wrapper_Set_MarkerInfo_LH_P03_P05_StbData_120_Api_8_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_MarkerInfo_LH_P03_P05_StbData_120_Api_7_3(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 9: Wrapper_Check_MarkerInfo_LH_P03_P05_StbData_120_Api_7_3" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 10: Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20" << std::endl;
//         return_result = result;
//     }
    return return_result;
}
static TMResultM Wrapper_Check_SecA_Timing_2 (int)
{
    TMResultM return_result = TM_PASS;
    // Following tests have been commented out, since the SetPeriod and SetMaker APIs are no longer in place.
    // When their replacement is identified, these tests will be enabled again.
//     TMResultM result = Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 1: Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_ActiveTimesets_SecA_pins_Api_14(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 2: Wrapper_Check_ActiveTimesets_SecA_pins_Api_14" << std::endl;       
//         return_result = result;
//     }
//     result = Wrapper_Set_Period_SecA_W0_SecA_pg1_100nS_Api_6_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 3: Wrapper_Set_Period_SecA_W0_SecA_pg1_100nS_Api_6_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_Period_SecA_W0_SecA_pg1_100nS_Api_5_3(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 4: Wrapper_Check_Period_SecA_W0_SecA_pg1_100nS_Api_5_3" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_Frequency_SecA_pins_10MHz_Api_15(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 5: Wrapper_Check_Period_SecA_W0_SecA_pg1_100nS_Api_5_3" << std::endl;
//         return_result = result;
//     }
//     TMResultM result = Wrapper_FTest_SecA_Seq2_Th1_Fail_Api_20_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 6: Wrapper_FTest_SecA_Seq2_Th1_Fail_Api_20_2" << std::endl;
//         return_result = result;
//     }
    return return_result;     
}
static TMResultM Wrapper_Check_SecA_Counter (int)
{
    TMResultM return_result = TM_PASS;
    TMResultM result = Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 0: Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_RptCounter_SecA_pins_191_Api_17(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 1: Wrapper_Check_RptCounter_SecA_pins_191_Api_17" << std::endl;
        return_result = result;
    }
    result = Wrapper_Set_RptCounter_SecA_pins_7_Api_18(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 2: Wrapper_Set_RptCounter_SecA_pins_7_Api_18" << std::endl;
        return_result = result;
    }
    result = Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 3: Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_RptCounter_SecA_pins_188_Api_17_2(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 4: Wrapper_Check_RptCounter_SecA_pins_188_Api_17_2" << std::endl;
        return_result = result;
    }
    result = Wrapper_Set_RptCounter_SecA_pins_10_Api_18_2(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 5: Wrapper_Set_RptCounter_SecA_pins_10_Api_18_2" << std::endl;
        return_result = result;
    }
    result = Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 6: Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_RptCounter_SecA_pins_191_Api_17(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 7: Wrapper_Check_RptCounter_SecA_pins_191_Api_17" << std::endl;
        return_result = result;
    }
    return return_result;     
}

static TMResultM Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_1(int)
{
    PinML Pins = "SecA_pins";
    PinML TestPin = "SecA_pins";
    StringS BurstName = "SecA_Seq2_Th13_Fail";
    IntS IgnoreCount = 17;
    BoolS StopOnFail = TRUE;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 5;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_FAIL;
    IntS Phase = 1;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_3(int)
{
    PinML Pins = "SecA_pins";
    PinML TestPin = "SecA_pins";
    StringS BurstName = "SecA_Seq2_Th13_Fail";
    IntS IgnoreCount = 17;
    BoolS StopOnFail = TRUE;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 5;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_FAIL;
    IntS Phase = 3;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_CycleCount(int)
{
    StringS BurstName = "SecA_Seq2_Th13_Fail";
    UnsignedS ExpectedCount = 191;
    return CheckFuncBurstCycleCount(BurstName, ExpectedCount);
}

static TMResultM Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_FailData(int)
{
    StringS BurstName = "SecA_Seq2_Th13_Fail";
    PinML Pins = "SecA_pins";
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    return CheckSecAPat2StopOnFailFailData (BurstName, Pins, CollectMode);
}

static TMResultM Wrapper_Test_PinSync_SecA_Seq2_Th18_PinSync_1(int)
{
    PinML Pins = "SecA_pins";
    PinML TestPin = "SecA_pins";
    StringS BurstName = "SecA_Seq2_Th18_PinSync";
    StringS SyncRef = "PinSync";
    PinM DigTrigPin = "TG1";
    PinML VIPins = "SecA_VIS16Pins";
    IntS NumSamples = 3;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 5;
    BoolS EnableDatalog = TRUE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 1;
    return TestPinSync(Pins, TestPin, BurstName, SyncRef, DigTrigPin, VIPins, NumSamples, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_PinSync_SecA_Seq2_Th18_PinSync_3(int)
{
    PinML Pins = "SecA_pins";
    PinML TestPin = "SecA_pins";
    StringS BurstName = "SecA_Seq2_Th18_PinSync";
    StringS SyncRef = "PinSync";
    PinM DigTrigPin = "TG1";
    PinML VIPins = "SecA_VIS16Pins";
    IntS NumSamples = 3;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 5;
    BoolS EnableDatalog = TRUE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 3;
    return TestPinSync(Pins, TestPin, BurstName, SyncRef, DigTrigPin, VIPins, NumSamples, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

// ---------------------------------------------------------------------------
// SecB Wrapper functions
// ---------------------------------------------------------------------------

static TMResultM Wrapper_FStart_SecB_Seq2_Th1_1 (int)
{
    IncCounter (2);
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecB_Seq2_Th1_3 (int)
{
    IncCounter (2);
    return (FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3));
}

static TMResultM Wrapper_FStart_SecB_Seq2_Th5_CpuLoop (int)
{
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th5_CpuLoop", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
    return (CheckFlag ("SecB_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, true));
}

static TMResultM Wrapper_SecB_CheckAndResetFlag_Th5_CpuLoop (int)
{
    return (CheckAndResetFlag ("SecB_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, true));
}

static TMResultM Wrapper_SecB_CheckFlag_Th5_CpuLoop_False (int)
{
    return (CheckFlag ("SecB_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, false));
}

static TMResultM Wrapper_FEnd_SecB_Seq2_Th5_CpuLoop (int)
{
    return (FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th5_CpuLoop", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3));
}

static TMResultM Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1 (int)
{
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th6_ScanPat1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1_nolog (int)
{
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th6_ScanPat1", 0, false, UTL_VOID, UTL_VOID, false, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3 (int)
{
    TMResultM local_result = FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th6_ScanPat1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3);
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3 - Check Result");
    if (local_result == TM_PASS) {
        local_result = CheckFuncBurstCycleCount ("SecB_Seq2_Th6_ScanPat1", 1168);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3 - Check Cycle Count Result");
    }
    return (local_result);
}

static TMResultM Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1 (int)
{
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th7_ScanPat2", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1_nolog (int)
{
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th7_ScanPat2", 0, false, UTL_VOID, UTL_VOID, false, TM_PASS, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3 (int)
{
    TMResultM local_result = FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th7_ScanPat2", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 3);
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3 - Check Result");
    if (local_result == TM_PASS) {
        local_result = CheckFuncBurstCycleCount ("SecB_Seq2_Th7_ScanPat2", 116701);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3 - Check Cycle Count Result");
    }
    return (local_result);
}

static TMResultM Wrapper_FStart_SecB_Seq2_Th8_ScanPat3Fail_1 (int)
{
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th8_ScanPat3Fail", 0, false, DIGITAL_COLLECT_ALL_PINS, 10, true, TM_FAIL, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecB_Seq2_Th8_ScanPat3Fail_3 (int)
{
    return (FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th8_ScanPat3Fail", 0, false, DIGITAL_COLLECT_ALL_PINS, 10, true, TM_FAIL, 3));
}

static TMResultM Wrapper_Test_SecB_Seq2_Th8_ScanPat3Fail_CycleCount(int)
{
    StringS BurstName = "SecB_Seq2_Th8_ScanPat3Fail";
    UnsignedS ExpectedCount = 1168;
    return CheckFuncBurstCycleCount(BurstName, ExpectedCount);
}

static TMResultM Wrapper_Check_SecB_Seq2_Th8_ScanPat3Fail_FailData (int)
{
    StringS BurstName = "SecB_Seq2_Th8_ScanPat3Fail";
    PinML Pins = "SecB_pins";
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    TMResultM ExpectedResult = TM_FAIL;

    // must use actual returned pinlist order to set the ExpectedPinFail array
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
    if (patternPinInfo.Pins != Pins) {
        std::cout << BurstName << ": patternPinInfo.Pins = " << patternPinInfo.Pins;
        std::cout << ".  Expected = " << Pins << std::endl;
        return TM_FAIL;
    }

    const int nCycles = 5;
    int nPins = patternPinInfo.Pins.GetNumPins();
    UnsignedM1D ExpectedFailCycleNumbers(nCycles, 0);
    UnsignedM1D ExpectedFailPinsCount(nCycles, 0);
    BoolM2D ExpectedPinFails(nCycles, nPins, true);
    IntM1D ExpectedFailScanBits(nCycles, -1);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        ExpectedFailCycleNumbers[*siteItr][0] = 12;
        ExpectedFailScanBits[*siteItr][0] = -1;
        ExpectedFailCycleNumbers[*siteItr][1] = 14;
        ExpectedFailScanBits[*siteItr][1] = -1;
        ExpectedFailCycleNumbers[*siteItr][2] = 104;
        ExpectedFailScanBits[*siteItr][2] = 12;
        ExpectedFailCycleNumbers[*siteItr][3] = 116;
        ExpectedFailScanBits[*siteItr][3] = 24;
        ExpectedFailCycleNumbers[*siteItr][4] = 235;
        ExpectedFailScanBits[*siteItr][4] = 1;
        if (CollectMode != DIGITAL_COLLECT_PATTERN) {
            ExpectedFailPinsCount[*siteItr][0] = 3;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                StringS pinName = patternPinInfo.Pins[pinIdx].GetName();
                if (pinName == "P26" || pinName == "P28" || pinName == "P30")
                    ExpectedPinFails[*siteItr][0][pinIdx] = false;
            }
            ExpectedFailPinsCount[*siteItr][1] = 3;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                StringS pinName = patternPinInfo.Pins[pinIdx].GetName();
                if (pinName == "P19" || pinName == "P21" || pinName == "P26")
                    ExpectedPinFails[*siteItr][1][pinIdx] = false;
            }
            ExpectedFailPinsCount[*siteItr][2] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (patternPinInfo.Pins[pinIdx].GetName() == "P23") {
                    ExpectedPinFails[*siteItr][2][pinIdx] = false;
                    break;
                }
            }
            ExpectedFailPinsCount[*siteItr][3] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (patternPinInfo.Pins[pinIdx].GetName() == "P23") {
                    ExpectedPinFails[*siteItr][3][pinIdx] = false;
                    break;
                }
            }
            ExpectedFailPinsCount[*siteItr][4] = 1;
            for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
                if (patternPinInfo.Pins[pinIdx].GetName() == "P23") {
                    ExpectedPinFails[*siteItr][4][pinIdx] = false;
                    break;
                }
            }
        }
    }

    return CheckFuncBurstFailData(BurstName, Pins, CollectMode, ExpectedResult, ExpectedFailCycleNumbers, ExpectedFailPinsCount, ExpectedPinFails, ExpectedFailScanBits);
}

static TMResultM Wrapper_Run_SecB_Seq2_Th9_DSPPat1 (int)
{
    TMResultM local_result = TM_NOTEST;
    const UnsignedS WordCount = 5;

    UnsignedM1D SecB_Data1(WordCount, 0x95);
    SecB_Data1[SITE_1][0] = 0x3;
    SecB_Data1[SITE_1][1] = 0xe;
    SecB_Data1[SITE_1][2] = 0x40;
    SecB_Data1[SITE_1][3] = 0x7;
    SecB_Data1[SITE_1][4] = 0xf0;

    DIGITAL.DefineSerialSend("P16", "SecB_Send1", WordCount, 8 /*WordSize */, WORD_MSB_FIRST);
    DIGITAL.LoadSend("SecB_Send1", SecB_Data1);
    DIGITAL.StartSend("SecB_Send1");

    DIGITAL.DefineSerialCapture("P17", "SecB_Capture1", WordCount, 8 /*WordSize */, WORD_MSB_FIRST);
    DIGITAL.StartCapture("SecB_Capture1");

    DIGITAL.ExecutePattern("SecB_Seq2_Th9_DSPPat1");

    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecB_Capture1");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Run_SecB_Seq2_Th9_DSPPat1 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecB_Capture1", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Run_SecB_Seq2_Th9_DSPPat1 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecB_Capture1", Data, SecB_Data1);
    for(int ii = 0; ii < SecB_Data1.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecB_Data1[ii], SecB_Data1[ii], UTL_VOID, "Wrapper_Run_SecB_Seq2_Th9_DSPPat1 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_SecB_Seq2_Th9_DSPPat1 - Check Result");
    return local_result;
}


static TMResultM Wrapper_Define_SecB_Send2 (int)
{
    const UnsignedS WordCount = 4;

    SecB_Data2[SITE_1][0] = 0x7;
    SecB_Data2[SITE_1][1] = 0x1;
    SecB_Data2[SITE_1][2] = 0x13;
    SecB_Data2[SITE_1][3] = 0xb;

    DIGITAL.DefineParallelSend("P26+P24+P22+P20+P18", "SecB_Send2", WordCount);
    DIGITAL.LoadSend("SecB_Send2", SecB_Data2);

    return TM_PASS;
}

static TMResultM Wrapper_Start_SecB_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;

    // check error messages. 
    // uncomment these threee lines with fixing EUT
    DIGITAL.StartSend("SecA_Send2");
    //DIGITAL.ClearAllSends();
    //DIGITAL.ClearAllCaptures();
    // end of check error messages

    DIGITAL.StartSend("SecB_Send2");

    DIGITAL.DefineParallelCapture("P27+P25+P23+P21+P19", "SecB_Capture2", WordCount);
    DIGITAL.StartCapture("SecB_Capture2");

    DIGITAL.StartPattern("SecB_Seq2_Th10_DSPPat2");
    return TM_PASS;
}

static TMResultM Wrapper_Finish_SecB_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecB_Capture2");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th10_DSPPat2 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecB_Capture2", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th10_DSPPat2 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecB_Capture2", Data, SecB_Data2);
    for(int ii = 0; ii < SecB_Data2.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecB_Data2[ii], SecB_Data2[ii], UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th10_DSPPat2 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th10_DSPPat2 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Start_SecB_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        SecB_Data3[*siteItr][0] = 0xa;
        SecB_Data3[*siteItr][1] = 0xc0;
    }
    DIGITAL.DefineSerialCapture("P31", "SecB_Capture3", WordCount, 11 /* WordSize */, WORD_LSB_FIRST);
    DIGITAL.StartCapture("SecB_Capture3");

    DIGITAL.StartPattern("SecB_Seq2_Th11_DSPPat3");
    return TM_PASS;
}

static TMResultM Wrapper_Finish_SecB_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecB_Capture3");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th11_DSPPat3 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecB_Capture3", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th11_DSPPat3 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecB_Capture3", Data, SecB_Data3);
    for(int ii = 0; ii < SecB_Data3.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecB_Data3[ii], SecB_Data3[ii], UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th11_DSPPat3 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecB_Seq2_Th11_DSPPat3 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1(int)
{
    PinML Pins = "SecB_pins";
    PinML TestPin = "SecB_pins";
    StringS BurstName = "SecB_Seq2_Th12_Pass";
    IntS IgnoreCount = 0;
    BoolS StopOnFail = FALSE;
    DigitalCollectModeS CollectMode = UTL_VOID;
    IntS CollectSize = UTL_VOID;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 1;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3(int)
{
    PinML Pins = "SecB_pins";
    PinML TestPin = "SecB_pins";
    StringS BurstName = "SecB_Seq2_Th12_Pass";
    IntS IgnoreCount = 0;
    BoolS StopOnFail = FALSE;
    DigitalCollectModeS CollectMode = UTL_VOID;
    IntS CollectSize = UTL_VOID;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 3;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount(int)
{
    StringS BurstName = "SecB_Seq2_Th12_Pass";
    UnsignedS ExpectedCount = 301;
    return CheckFuncBurstCycleCount(BurstName, ExpectedCount);
}

// Vil
static TMResultM Wrapper_Check_Vil_SecB_pins_0_2V_Api_1 (int)
{
    return (CheckDigitalLevels ("SecB_pins", "Vil", 0.2, "Check_Vil_SecB_pins_0_2V_Api_1", true));
}
// Vih
static TMResultM Wrapper_Check_Vih_SecB_pins_3_2V_Api_3 (int)
{
    return (CheckDigitalLevels ("SecB_pins", "Vih", 3.2, "Check_Vih_SecB_pins_3_2V_Api_3", true));
}
static TMResultM Wrapper_Check_Vih_SecB_InputPins_2_9V_Api_3_2 (int)
{
    return (CheckDigitalLevels ("SecB_InputPins", "Vih", 2.9, "Check_Vih_SecB_InputPins_2_9V_Api_3_2", true));
}
static TMResultM Wrapper_Check_Vih_SecB_BidirectPins_3_2V_Api_3_3 (int)
{
    return (CheckDigitalLevels ("SecB_BidirectPins", "Vih", 3.2, "Check_Vih_SecB_BidirectPins_3_2V_Api_3_3", true));
}
static TMResultM Wrapper_Set_Vih_SecB_InputPins_2_9V_Api_4 (int)
{
    return (SetDigitalLevels ("SecB_InputPins", "Vih", 2.9, "Set_Vih_SecB_InputPins_2_9V_Api_4"));
}
static TMResultM Wrapper_Set_Vih_SecB_InputPins_3_2V_Api_4_2 (int)
{
    return (SetDigitalLevels ("SecB_InputPins", "Vih", 3.2, "Set_Vih_SecB_InputPins_3_2V_Api_4_2"));
}
// Period
static TMResultM Wrapper_Check_Period_SecB_W0_SecB_pg1_500nS_Api_5 (int)
{
    return (CheckDigitalPeriod ("T0", "SecB_W0-SecB_pg1", 500e-9, "Check_Period_SecB_W0_SecB_pg1_500nS_Api_5")); 
}


// Marker L/H
static TMResultM Wrapper_Check_MarkerInfo_LH_SecB_pins_StbData_300_Api_7 (int)
{
    return (CheckDigitalMarkerInfo ("SecB_pins", "SecB_W0-SecB_pg1", "H", UTL_VOID, 300e-9, "Check_MarkerInfo_LH_SecB_pins_StbData_300_Api_7"));
}

// Marker 0/1
static TMResultM Wrapper_Check_MarkerInfo_01_SecB_pins_DrvData_100_Api_9 (int)
{
    return (CheckDigitalMarkerInfo ("SecB_pins", "SecB_W0-SecB_pg1", "01", 100e-9, UTL_VOID, "Check_MarkerInfo_01_SecB_pins_DrvData_100_Api_9"));
}


// Flag
static TMResultM Wrapper_Check_Flag_CpuLoop_SecB_True_Api_11 (int)
{
    return (CheckFlag ("SecB_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, true));
}
static TMResultM Wrapper_Check_Flag_CpuLoop_SecB_False_Api_11_2 (int)
{
    return (CheckFlag ("SecB_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, false));
}
// Reset
static TMResultM Wrapper_CheckAndReset_Flag_CpuLoop_SecB_True_Api_12 (int)
{
    return (CheckAndResetFlag ("SecB_Seq2_Th5_CpuLoop", DIGITAL_FLAG_CPU, true));
}
// Burst
static TMResultM Wrapper_Check_FuncBurstResult_SecB_Api_19 (int)
{
    return (CheckFuncBurstResult ("SecB_Seq2_Th5_CpuLoop", TM_PASS));
}
static TMResultM Wrapper_FTest_SecB_Seq2_Th1_Pass_Api_20 (int)
{
    return (FuncBurst ("SecB_pins", "SecB_pins", "SecB_Seq2_Th1", false));
}


static TMResultM Wrapper_FTest_SecB_Seq2_Th2_CpuLoop_Pass_Api_20_3 (int)
{
    return (FuncBurst ("SecB_pins", "SecB_pins", "SecB_Seq2_Th5_CpuLoop", true));
}
static TMResultM Wrapper_Check_SecB_Default_Setup (int)
{
    TMResultM return_result = TM_PASS;
    TMResultM result = Wrapper_Check_Vil_SecB_pins_0_2V_Api_1(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 1: Wrapper_Check_Vil_SecB_pins_0_2V_Api_1" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Vih_SecB_pins_3_2V_Api_3(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 2: Wrapper_Check_Vih_SecB_pins_3_2V_Api_3" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Period_SecB_W0_SecB_pg1_500nS_Api_5(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 3: Wrapper_Check_Period_SecB_W0_SecB_pg1_500nS_Api_5" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_MarkerInfo_LH_SecB_pins_StbData_300_Api_7(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 4: Wrapper_Check_MarkerInfo_LH_SecB_pins_StbData_300_Api_7" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_MarkerInfo_01_SecB_pins_DrvData_100_Api_9(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 5: Wrapper_Check_MarkerInfo_01_SecB_pins_DrvData_100_Api_9" << std::endl;
        return_result = result;
    }
    return return_result;     
}
static TMResultM Wrapper_Check_SecB_Timing_1 (int)
{
    TMResultM return_result = TM_PASS;
    // Following tests have been commented out, since the SetPeriod and SetMaker APIs are no longer in place.
    // When their replacement is identified, these tests will be enabled again.
//     TMResultM result = Wrapper_Set_Period_SecB_W0_SecB_pg1_600nS_Api_6(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 1: Wrapper_Set_Period_SecB_W0_SecB_pg1_600nS_Api_6" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_Period_SecB_W0_SecB_pg1_600nS_Api_5_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 2: Wrapper_Check_Period_SecB_W0_SecB_pg1_600nS_Api_5_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Set_MarkerInfo_01_P18_DrvData_120_Api_10(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 3: Wrapper_Set_MarkerInfo_01_P18_DrvData_120_Api_10" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_MarkerInfo_01_P18_DrvData_120_Api_9_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 4: Wrapper_Check_MarkerInfo_01_P18_DrvData_120_Api_9_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_MarkerInfo_01_P16_P22_DrvData_100_Api_9_3(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 5: Wrapper_Check_MarkerInfo_01_P16_P22_DrvData_100_Api_9_3" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_FTest_SecB_Seq2_Th1_Pass_Api_20(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 6: Wrapper_FTest_SecB_Seq2_Th1_Pass_Api_20" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Set_Period_SecB_W0_SecB_pg1_500nS_Api_6_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 7: Wrapper_Set_Period_SecB_W0_SecB_pg1_500nS_Api_6_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Check_Period_SecB_W0_SecB_pg1_500nS_Api_5_3(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 8: Wrapper_Check_Period_SecB_W0_SecB_pg1_500nS_Api_5_3" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Set_MarkerInfo_LH_P25_P27_StbData_100_Api_8(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 9: Wrapper_Set_MarkerInfo_LH_P25_P27_StbData_100_Api_8" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_FTest_SecB_Seq2_Th1_Fail_P25_P27_Api_20_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 10: Wrapper_FTest_SecB_Seq2_Th1_Fail_P25_P27_Api_20_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Set_MarkerInfo_LH_P25_P27_StbData_300_Api_8_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 11: Wrapper_Set_MarkerInfo_LH_P25_P27_StbData_300_Api_8_2" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_FTest_SecB_Seq2_Th1_Pass_Api_20(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 12: Wrapper_FTest_SecB_Seq2_Th1_Pass_Api_20" << std::endl;
//         return_result = result;
//     }
//     result = Wrapper_Set_MarkerInfo_01_P18_DrvData_100_Api_10_2(0);
//     if (result == TM_FAIL) {
//         std::cout << "Fail 13: Wrapper_Set_MarkerInfo_01_P18_DrvData_100_Api_10_2" << std::endl;
//         return_result = result;
//     }
    return return_result;
}
static TMResultM Wrapper_Check_SecB_Levels_1 (int)
{
    TMResultM return_result = TM_PASS;
    TMResultM result = Wrapper_Set_Vih_SecB_InputPins_2_9V_Api_4(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 1: Wrapper_Set_Vih_SecB_InputPins_2_9V_Api_4" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Vih_SecB_InputPins_2_9V_Api_3_2(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 2: Wrapper_Check_Vih_SecB_InputPins_2_9V_Api_3_2" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Vih_SecB_BidirectPins_3_2V_Api_3_3(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 3: Wrapper_Check_Vih_SecB_BidirectPins_3_2V_Api_3_3" << std::endl;
        return_result = result;
    }
    result = Wrapper_Set_Vih_SecB_InputPins_3_2V_Api_4_2(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 4: Wrapper_Set_Vih_SecB_InputPins_3_2V_Api_4_2" << std::endl;
        return_result = result;
    }
    result = Wrapper_Check_Vih_SecB_pins_3_2V_Api_3(0);
    if (result == TM_FAIL) {
        std::cout << "Fail 5: Wrapper_Check_Vih_SecB_pins_3_2V_Api_3" << std::endl;
        return_result = result;
    }
    return return_result;     
}

static TMResultM Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_1(int)
{
    PinML Pins = "SecB_pins";
    PinML TestPin = "SecB_pins";
    StringS BurstName = "SecB_Seq2_Th13_Fail";
    IntS IgnoreCount = 40;
    BoolS StopOnFail = TRUE;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 3;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_FAIL;
    IntS Phase = 1;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_3(int)
{
    PinML Pins = "SecB_pins";
    PinML TestPin = "SecB_pins";
    StringS BurstName = "SecB_Seq2_Th13_Fail";
    IntS IgnoreCount = 40;
    BoolS StopOnFail = TRUE;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 3;
    BoolS EnableDatalog = FALSE;
    TMResultM ExpectedResult = TM_FAIL;
    IntS Phase = 3;
    return FuncBurstCTest(Pins, TestPin, BurstName, IgnoreCount, StopOnFail, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_CycleCount(int)
{
    StringS BurstName = "SecB_Seq2_Th13_Fail";
    UnsignedS ExpectedCount = 301;
    return CheckFuncBurstCycleCount(BurstName, ExpectedCount);
}

static TMResultM Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_FailData(int)
{
    StringS BurstName = "SecB_Seq2_Th13_Fail";
    PinML Pins = "SecB_pins";
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    return CheckSecBPat2StopOnFailFailData (BurstName, Pins, CollectMode);
}

static TMResultM Wrapper_Test_PinSync_SecB_Seq2_Th18_PinSync_1(int)
{
    PinML Pins = "SecB_pins";
    PinML TestPin = "SecB_pins";
    StringS BurstName = "SecB_Seq2_Th18_PinSync";
    StringS SyncRef = "PinSync";
    PinM DigTrigPin = "TG2";
    PinML VIPins = "SecB_VIS16Pins";
    IntS NumSamples = 2;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 5;
    BoolS EnableDatalog = TRUE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 1;
    return TestPinSync(Pins, TestPin, BurstName, SyncRef, DigTrigPin, VIPins, NumSamples, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

static TMResultM Wrapper_Test_PinSync_SecB_Seq2_Th18_PinSync_3(int)
{
    PinML Pins = "SecB_pins";
    PinML TestPin = "SecB_pins";
    StringS BurstName = "SecB_Seq2_Th18_PinSync";
    StringS SyncRef = "PinSync";
    PinM DigTrigPin = "TG2";
    PinML VIPins = "SecB_VIS16Pins";
    IntS NumSamples = 2;
    DigitalCollectModeS CollectMode = DIGITAL_COLLECT_ALL_PINS;
    IntS CollectSize = 5;
    BoolS EnableDatalog = TRUE;
    TMResultM ExpectedResult = TM_PASS;
    IntS Phase = 3;
    return TestPinSync(Pins, TestPin, BurstName, SyncRef, DigTrigPin, VIPins, NumSamples, CollectMode, CollectSize, EnableDatalog, ExpectedResult, Phase);
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

TEST(PHXCTest_Burst1)
{
    if (SkipTestExecution (0)) {
        std::cout << std::endl << "Skipping PHXCTest_Burst1 tests (Test#: 0)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_Burst1 tests (Test#: 0)" << std::endl;

    FuncTableSetup BurstTest1_Mixed[] = {
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th1_1, "Starting SecA_Seq2_Th1 in SecA, Phase 1"        },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th1_1, "Starting SecB_Seq2_Th1 in SecB, Phase 1"        },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th1_3,   "Finishing SecA_Seq2_Th1 in SecA, Phase 3"       },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th1_3,   "Finishing SecB_Seq2_Th1 in SecB, Phase 3"       },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th1_1, "Starting SecA_Seq2_Th1 in SecA, Phase 1 again"  },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th1_3,   "Finishing SecA_Seq2_Th1 in SecA, Phase 3 again" }
    };
    // Step 1 : Configure the dynamic ConcurrentTest: CTest_DTests
    SetupCTestDynamicFuncTable ((sizeof (BurstTest1_Mixed) / sizeof (BurstTest1_Mixed[0])), BurstTest1_Mixed);
    EVO_FlowNode *cfn = (EVO_FlowNode *) TR_FindDisplaySymbol ("CTest_DTests", EV_CTEST);
    CHECK(cfn != NULL);
    EVO_CTest *ctest =  (cfn != NULL) ? cfn -> GetCTestGroupExecObj () : NULL;
    CHECK(ctest != NULL);
    if (ctest != NULL) {
        // TEST 1 : Execute the burst in both section (mixed order)
        std::cout << "  Executing tests in mixed order (Test#: 0.1)" << std::endl;
        EnableCounter ();
        CHECK_EQUAL (0, GetCounter(0));
        CHECK_EQUAL (0, GetCounter(1));
        CHECK_EQUAL (0, GetCounter(2));
        // Step 2 : Execute the configured dynamic ConcurrentTest (by executing the FlowNode)
        cfn -> Execute ();
        // Check the counter value
        CHECK_EQUAL (6, GetCounter(0));
        CHECK_EQUAL (4, GetCounter(1));
        CHECK_EQUAL (2, GetCounter(2));
        DisableCounter ();
        // Step 3 : Check the result of execution of dynamic ConcurrentTest
        Expr *result = ctest -> GetResultPtr ();
        // Step 4 : Convert the expression value to TMResultM
        const UTL_EnumMidData *enumMidData = UTL_MidData::FindEnumMid("TM_RESULT");
        const type_info *tinfo = enumMidData->GetTypeInfo();
        TMResultM tmResult;
        ExprToBasicVar(*result, tmResult, tinfo);
        // Step 5 : Check for overall pass/fail result of dynamic ConcurrentTest
        CHECK_EQUAL(TM_PASS, tmResult);

        // TEST 2 : Execute the burst in both section (serial order)
        if (ctest -> SerialEnabled () == false) {
            std::cout << "  Executing tests in serial order (Test#: 0.2)" << std::endl;
            // Set the execute mode to Serial and run the test again
            // Force the execution in serial mode
            ctest -> SetSerialEnable (true);
            // Step 2 : Execute the configured dynamic ConcurrentTest (by executing the FlowNode)
            cfn -> Execute ();
            // Step 3 : Check the result of execution of dynamic ConcurrentTest
            Expr *result = ctest -> GetResultPtr ();
            // Step 4 : Convert the expression value to TMResultM
            const UTL_EnumMidData *enumMidData = UTL_MidData::FindEnumMid("TM_RESULT");
            const type_info *tinfo = enumMidData->GetTypeInfo();
            TMResultM tmResult;
            ExprToBasicVar(*result, tmResult, tinfo);
            // Step 5 : Check for overall pass/fail result of dynamic ConcurrentTest
            CHECK_EQUAL(TM_PASS, tmResult);
            // Restore the execution in concurrent mode
            ctest -> SetSerialEnable (false);
        } // if (ctest -> SerialEnabled () == false)

        // TEST 3 : Disable one section at a time and Execute the test
        int numSections = ctest -> NumSections ();
        if (numSections > 1) {
            std::cout << "  Executing tests with section enabled/disabled (Test#: 0.3)" << std::endl;
            for (int secIndex = 0; secIndex < numSections; secIndex++) {
                if (ctest -> IsSectionEnabled (secIndex) == true) {
                    std::cout << "    Executing tests with section: " << secIndex << " disabled" << std::endl;
                    // Disable the secIndex section before executing the test
                    ctest -> EnableSection (secIndex, false);
                    EnableCounter ();
                    // Step 2 : Execute the configured dynamic ConcurrentTest (by executing the FlowNode)
                    cfn -> Execute ();
                    CHECK_EQUAL ((secIndex == 0) ? 2 : 4, GetCounter(0));
                    for (int ii = 0; ii < numSections; ii++) {
                        if (ii == secIndex) {
                            CHECK_EQUAL (0, GetCounter(ii + 1));
                        }
                        else {
                            CHECK_EQUAL ((secIndex == 0) ? 2 : 4, GetCounter(ii + 1));
                        }
                    }
                    DisableCounter ();
                    // Step 3 : Check the result of execution of dynamic ConcurrentTest
                    Expr *result = ctest -> GetResultPtr ();
                    // Step 4 : Convert the expression value to TMResultM
                    const UTL_EnumMidData *enumMidData = UTL_MidData::FindEnumMid("TM_RESULT");
                    const type_info *tinfo = enumMidData->GetTypeInfo();
                    TMResultM tmResult;
                    ExprToBasicVar(*result, tmResult, tinfo);
                    // Step 5 : Check for overall pass/fail result of dynamic ConcurrentTest
                    CHECK_EQUAL(TM_PASS, tmResult);
                    // Enable the secIndex section after executing the test
                    ctest -> EnableSection (secIndex, true);
                } // if (ctest -> IsSectionEnabled (secIndex) == true)
            } // for (int secIndex = 0; ...)
        } // if (numSections > 1)
    } // if (ctest != NULL)
    // Step 6 : Reset the run-time object at end of Test
    ev_RunTime.Zap();
    std::cout << "End of PHXCTest_Burst1 tests (Test#: 0)" << std::endl;
} // TEST(PHXCTest_Burst1)

// ---------------------------------------------------------------------------

TEST(PHXCTest_Burst2)
{
    if (SkipTestExecution (1)) {
        std::cout << std::endl << "Skipping PHXCTest_Burst2 tests (Test#: 1)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_Burst2 tests (Test#: 1)" << std::endl;

    // Step 1 : Create the ConcurrentTest function table (order of execution)
    FuncTableSetup BurstTests2[] = {
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1,               "Starting SecA_Seq2_Th12_Pass"                   },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1,               "Starting SecB_Seq2_Th12_Pass"                   },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3,               "Finishing SecA_Seq2_Th12_Pass"                  },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3,               "Finishing SecB_Seq2_Th12_Pass"                  },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount,      "Checking SecA_Seq2_Th12_Pass Cycle Count"       },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount,      "Checking SecB_Seq2_Th12_Pass Cycle Count"       },
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (BurstTests2) / sizeof (BurstTests2[0])), BurstTests2, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_Burst2 tests (Test#: 1)" << std::endl;
} // TEST(PHXCTest_Burst2)

// ---------------------------------------------------------------------------

TEST(PHXCTest_BurstOptions)
{
    if (SkipTestExecution (2)) {
        std::cout << std::endl << "Skipping PHXCTest_BurstOptions tests (Test#: 2)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_BurstOptions tests (Test#: 2)" << std::endl;

    TMResultM result = TM_NOTEST;

    std::cout << "  Executing SecA_BasicBurst" << std::endl;
    result = ExecuteUTest("SecA_BasicBurst");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_BasicBurst" << std::endl;
    result = ExecuteUTest("SecB_BasicBurst");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_IgnoreCount" << std::endl;
    result = ExecuteUTest("SecA_IgnoreCount");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_IgnoreCount" << std::endl;
    result = ExecuteUTest("SecB_IgnoreCount");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_StopOnCount" << std::endl;
    result = ExecuteUTest("SecA_StopOnCount");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_StopOnCount" << std::endl;
    result = ExecuteUTest("SecB_StopOnCount");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    Sites SavedSites = ActiveSites;
    // Serialize sites
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
        // we need to set enabled sites instead of set active sites because we are going
        // to execute a flow node. In the flownode, active sites will be set to equal to enabled sites
        SetEnabledSites(siteItr.GetValue());
        std::cout << "  Executing SecA_StopOnFail" << std::endl;
        result = ExecuteUTest("SecA_StopOnFail");
        CHECK(result == TM_PASS);
        if (result != TM_PASS)
            std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
        ev_RunTime.Zap();

        std::cout << "  Executing SecB_StopOnFail" << std::endl;
        result = ExecuteUTest("SecB_StopOnFail");
        CHECK(result == TM_PASS);
        if (result != TM_PASS)
            std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
        ev_RunTime.Zap();
    }
    SetEnabledSites(SavedSites);

    std::cout << "  Executing SecA_LoopF1" << std::endl;
    result = ExecuteUTest("SecA_LoopF1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_LoopF1" << std::endl;
    result = ExecuteUTest("SecB_LoopF1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_LoopCpu" << std::endl;
    result = ExecuteUTest("SecA_LoopCpu");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_LoopCpu" << std::endl;
    result = ExecuteUTest("SecB_LoopCpu");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_FailLogPass" << std::endl;
    result = ExecuteUTest("SecA_FailLogPass");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_FailLogPass" << std::endl;
    result = ExecuteUTest("SecB_FailLogPass");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_FailLogFail" << std::endl;
    result = ExecuteUTest("SecA_FailLogFail");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_FailLogFail" << std::endl;
    result = ExecuteUTest("SecB_FailLogFail");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_MatchPass" << std::endl;
    result = ExecuteUTest("SecA_MatchPass");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_MatchFail" << std::endl;
    result = ExecuteUTest("SecA_MatchFail");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_MatchPass" << std::endl;
    result = ExecuteUTest("SecB_MatchPass");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_MatchFail" << std::endl;
    result = ExecuteUTest("SecB_MatchFail");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_OutputSearch" << std::endl;
    result = ExecuteUTest("SecA_OutputSearch");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_OutputSearch" << std::endl;
    result = ExecuteUTest("SecB_OutputSearch");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_PinSync" << std::endl;
    result = ExecuteUTest("SecA_PinSync");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecB_PinSync" << std::endl;
    result = ExecuteUTest("SecB_PinSync");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_BurstOptions tests (Test#: 2)" << std::endl;
} // TEST(PHXCTest_BurstOptions)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ConcurrentBurstOptions)
{
    if (SkipTestExecution (3)) {
        std::cout << std::endl << "Skipping PHXCTest_ConcurrentBurstOptions tests (Test#: 3)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_ConcurrentBurstOptions tests (Test#: 3)" << std::endl;

    TMResultM result = TM_NOTEST;
    Sites SavedSites = ActiveSites;
    // Serialize sites
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
        // we need to set enabled sites instead of set active sites because we are going
        // to execute a flow node. In the flow node, active sites will be set to equal to enabled sites
        SetEnabledSites(siteItr.GetValue());
        std::cout << "  Executing CTest_BurstOptions_Serial" << std::endl;
        result = ExecuteCTest("CTest_BurstOptions_Serial");
        CHECK(result == TM_PASS);
        if (result != TM_PASS)
            std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
        ev_RunTime.Zap();

        std::cout << "  Executing CTest_BurstOptions_Mixed1" << std::endl;
        result = ExecuteCTest("CTest_BurstOptions_Mixed1");
        CHECK(result == TM_PASS);
        if (result != TM_PASS)
            std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
        ev_RunTime.Zap();
    }
    SetEnabledSites(SavedSites);

    std::cout << "  Executing CTest_BurstOptions_Mixed2" << std::endl;
    result = ExecuteCTest("CTest_BurstOptions_Mixed2");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_BurstOptions_Mixed3" << std::endl;
    result = ExecuteCTest("CTest_BurstOptions_Mixed3");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    // Serialize sites
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
        SetEnabledSites(siteItr.GetValue());
        std::cout << "  Executing CTest_BurstOptions_Mixed4" << std::endl;
        result = ExecuteCTest("CTest_BurstOptions_Mixed4");
        CHECK(result == TM_PASS);
        if (result != TM_PASS)
            std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
        ev_RunTime.Zap();
    }
    SetEnabledSites(SavedSites);

    std::cout << "  Executing CTest_FlagBurst_Mixed1" << std::endl;
    result = ExecuteCTest("CTest_FlagBurst_Mixed1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    // Serialize sites
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
        SetEnabledSites(siteItr.GetValue());
        std::cout << "  Executing CTest_FlagBurst_Mixed2" << std::endl;
        result = ExecuteCTest("CTest_FlagBurst_Mixed2");
        CHECK(result == TM_PASS);
        if (result != TM_PASS)
            std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
        ev_RunTime.Zap();
    }
    SetEnabledSites(SavedSites);

    std::cout << "  Executing CTest_Flags_Mixed1" << std::endl;
    result = ExecuteCTest("CTest_Flags_Mixed1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_Flags_Mixed2" << std::endl;
    result = ExecuteCTest("CTest_Flags_Mixed2");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_Match_Mixed1" << std::endl;
    result = ExecuteCTest("CTest_Match_Mixed1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_Match_Mixed2" << std::endl;
    result = ExecuteCTest("CTest_Match_Mixed2");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_FailLog_Mixed1" << std::endl;
    result = ExecuteCTest("CTest_FailLog_Mixed1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_FailLog_Mixed2" << std::endl;
    result = ExecuteCTest("CTest_FailLog_Mixed2");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_FailLog_Mixed3" << std::endl;
    result = ExecuteCTest("CTest_FailLog_Mixed3");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_OutputSearch_Mixed1" << std::endl;
    result = ExecuteCTest("CTest_OutputSearch_Mixed1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSync_Mixed1" << std::endl;
    result = ExecuteCTest("CTest_PinSync_Mixed1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_ConcurrentBurstOptions tests (Test#: 3)" << std::endl;
} // TEST(PHXCTest_ConcurrentBurstOptions)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests1)
{
    if (SkipTestExecution (4)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests1 tests (Test#: 4)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests1 tests (Test#: 4)" << std::endl;

    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup ScanTests1[] = {
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th5_CpuLoop,       "Placing SecB in CpuLoop"                  },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1,    "Starting ScanPat1 in SecA"                },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,      "Finishing ScanPat1 in SecA"               },
        { SECTION_A,     Wrapper_Run_SecA_Seq2_Th9_DSPPat1,          "Run SecA_DSPPat1"                         },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1,    "Starting ScanPat2 in SecA"                },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3,      "Finishing ScanPat2 in SecA"               },
        {     SECTION_B, Wrapper_SecB_CheckAndResetFlag_Th5_CpuLoop, "Checking SecB still in CpuLoop"           },
        {     SECTION_B, Wrapper_SecB_CheckFlag_Th5_CpuLoop_False,   "Reset CpuLoop of SecB"                    },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th5_CpuLoop,         "Check SecB is out of CpuLoop and Passing" }
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (ScanTests1) / sizeof (ScanTests1[0])), ScanTests1, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_ScanTests1 tests (Test#: 4)" << std::endl;
} // TEST(PHXCTest_ScanTests1)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests2)
{
    if (SkipTestExecution (5)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests2 tests (Test#: 5)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests2 tests (Test#: 5)" << std::endl;

    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup ScanTests2[] = {
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1, "Starting long ScanPat2 in SecB" },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1, "Starting ScanPat1 in SecA"      },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,   "Finishing ScanPat1 in SecA"     },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1, "Starting ScanPat2 in SecA"      },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3,   "Finishing ScanPat2 in SecA"     },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3,   "FEnd_SecB_Seq2_Th7_ScanPat2_3"  }
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (ScanTests2) / sizeof (ScanTests2[0])), ScanTests2, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_ScanTests2 tests (Test#: 5)" << std::endl;
} // TEST(PHXCTest_ScanTests2)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests3)
{
    if (SkipTestExecution (6)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests3 tests (Test#: 6)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests3 tests (Test#: 6)" << std::endl;

    // WORK IN PROGRESS
    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup ScanTests3[] = {
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th8_ScanPat3Fail_1,   "Start ScanPat3Fail in SecA"                          },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th8_ScanPat3Fail_3,     "Finish ScanPat3Fail in SecA, expect FAIL"            },
        { SECTION_A,     Wrapper_Test_SecA_Seq2_Th8_ScanPat3Fail_CycleCount, "Check Cycle Count of ScanPat3Fail in SecA" },
        { SECTION_A,     Wrapper_Check_SecA_Seq2_Th8_ScanPat3Fail_FailData, "Check Datalog of ScanPat3Fail in SecA" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1,       "Start ScanPat1 in SecB"                              },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3,         "Finish ScanPat1 in SecB"                             },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1,       "Start ScanPat1 in SecA"                              },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,         "Finish ScanPat1 in SecA"                             },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th8_ScanPat3Fail_1,   "Start ScanPat3Fail in SecB"                          },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th8_ScanPat3Fail_3,     "Finish ScanPat3Fail in SecB, expect FAIL"            },
        {     SECTION_B, Wrapper_Test_SecB_Seq2_Th8_ScanPat3Fail_CycleCount, "Check CycleCount of ScanPat3Fail in SecB" },
        {     SECTION_B, Wrapper_Check_SecB_Seq2_Th8_ScanPat3Fail_FailData, "Check Datalog of ScanPat3Fail in SecB" }
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (ScanTests3) / sizeof (ScanTests3[0])), ScanTests3, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_ScanTests3 tests (Test#: 6)" << std::endl;
} // TEST(PHXCTest_ScanTests3)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests4)
{
    if (SkipTestExecution (7)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests4 tests (Test#: 7)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests4 tests (Test#: 7)" << std::endl;

    std::cout << "    Start of Non Concurrent Scan tests (Test#: 7.1)" << std::endl;
    //-----------------------------------------------------------------
    // Non Concurrent Scan Test (across both section pins together)
    //-----------------------------------------------------------------
    // Step 1 : Create the TestGroup function table (order of execution)
    FuncTableSetup ScanTests40[] = {
        { SECTION_NONE, Wrapper_Run_Seq2_Th10_ScanPat1, "Run ScanPat1 - ScanId: #1" }
    };
    // Step 2 : Setup and execute the TestGroup
    TMResultM uTestResult40 = SetupAndExecuteUTest ((sizeof (ScanTests40) / sizeof (ScanTests40[0])), ScanTests40, "DynamicTest2");
    // Step 3 : Check the overall result of TestGroup
    CHECK(uTestResult40 == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();
    std::cout << "    End   of Non Concurrent Scan tests (Test#: 7.1)" << std::endl;

    std::cout << "    Start of Concurrent Scan tests (Test#: 7.2)" << std::endl;
    //-----------------------------------------------------------------
    // Concurrent Scan Test (per section)
    //-----------------------------------------------------------------
    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup ScanTests41[] = {
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1, "Starting ScanPat1 in SecA - ScanId: #2" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1, "Starting ScanPat2 in SecB - ScanId: #3" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecB - ScanId: #3" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecA - ScanId: #2" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1, "Starting ScanPat1 in SecB - ScanId: #4" },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1, "Starting ScanPat2 in SecA - ScanId: #5" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecA - ScanId: #5" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecB - ScanId: #4" },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1, "Starting ScanPat1 in SecA - ScanId: #2" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecA - ScanId: #2" }
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult41 = SetupAndExecuteCTest ((sizeof (ScanTests41) / sizeof (ScanTests41[0])), ScanTests41, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult41 == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();
    std::cout << "    End   of Concurrent Scan tests (Test#: 7.2)" << std::endl;

    std::cout << "    Start of Non Concurrent Scan tests (Test#: 7.3)" << std::endl;
    //-----------------------------------------------------------------
    // Another Non Concurrent Scan Test (across both section pins together)
    //-----------------------------------------------------------------
    // Step 1 : Create the TestGroup function table (order of execution)
    FuncTableSetup ScanTests42[] = {
        { SECTION_NONE, Wrapper_Run_Seq2_Th11_ScanPat2, "Run ScanPat2 - ScanId: #6" }
    };
    // Step 2 : Setup and execute the TestGroup
    TMResultM uTestResult42 = SetupAndExecuteUTest ((sizeof (ScanTests42) / sizeof (ScanTests42[0])), ScanTests42, "DynamicTest2");
    // Step 3 : Check the overall result of TestGroup
    CHECK(uTestResult42 == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();
    std::cout << "    End   of Non Concurrent Scan tests (Test#: 7.3)" << std::endl;

    std::cout << "End of PHXCTest_ScanTests4 tests (Test#: 7)" << std::endl;
} // TEST(PHXCTest_ScanTests4)

// ---------------------------------------------------------------------------

TEST(PHXCTest_DSPTests1)
{
    if (SkipTestExecution (8)) {
        std::cout << std::endl << "Skipping PHXCTest_DSPTests1 tests (Test#: 8)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_DSPTests1 tests (Test#: 8)" << std::endl;
    //-----------------------------------------------------------------
    // Non-Concurrent Test
    //-----------------------------------------------------------------
    // Step 1 : Create the TestGroup function table (order of execution)
    FuncTableSetup DSPTests0[] = {
        { SECTION_NONE, Wrapper_Run_Seq2_Th8_DSPPat1, "Run DSPPat1" },
    };
    // Step 2 : Setup and execute the TestGroup
    TMResultM uTestResult = SetupAndExecuteUTest ((sizeof (DSPTests0) / sizeof (DSPTests0[0])), DSPTests0, "DynamicTest2");
    // Step 3 : Check the overall result of TestGroup
    CHECK(uTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    //-----------------------------------------------------------------
    // Concurrent Test
    //-----------------------------------------------------------------
    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup DSPTests1[] = {
        { SECTION_A,     Wrapper_Run_SecA_Seq2_Th9_DSPPat1, "Run SecA_DSPPat1" },
        {     SECTION_B, Wrapper_Run_SecB_Seq2_Th9_DSPPat1, "Run SecB_DSPPat1" },
        { SECTION_A,     Wrapper_Define_SecA_Send2, "Define SecA_Send2" },
        {     SECTION_B, Wrapper_Define_SecB_Send2, "Define SecB_Send2" },
        { SECTION_A,     Wrapper_Start_SecA_Seq2_Th10_DSPPat2, "Start SecA_DSPPat2" },
        {     SECTION_B, Wrapper_Start_SecB_Seq2_Th10_DSPPat2, "Start SecB_DSPPat2" },
        { SECTION_A,     Wrapper_Finish_SecA_Seq2_Th10_DSPPat2, "Finish SecA_DSPPat2" },
        { SECTION_A,     Wrapper_FTest_SecA_Seq2_Th1,           "Run Simple Func Test" },
        { SECTION_A,     Wrapper_Start_SecA_Seq2_Th11_DSPPat3, "Start SecA_DSPPat3" },
        {     SECTION_B, Wrapper_Finish_SecB_Seq2_Th10_DSPPat2, "Finish SecB_DSPPat2" },
        {     SECTION_B, Wrapper_Start_SecB_Seq2_Th11_DSPPat3, "Start SecB_DSPPat3" },
        { SECTION_A,     Wrapper_Finish_SecA_Seq2_Th11_DSPPat3, "Finish SecA_DSPPat3" },
        {     SECTION_B, Wrapper_Finish_SecB_Seq2_Th11_DSPPat3, "Finish SecB_DSPPat3" }
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (DSPTests1) / sizeof (DSPTests1[0])), DSPTests1, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    //-----------------------------------------------------------------
    // Non-Concurrent Test
    //-----------------------------------------------------------------
    // Step 1 : Create the TestGroup function table (order of execution)
    FuncTableSetup DSPTests2[] = {
        { SECTION_NONE, Wrapper_Run_Seq2_Th9_DSPPat2, "Run DSPPat2" }
    };
    // Step 2 : Setup and execute the TestGroup
    uTestResult = SetupAndExecuteUTest ((sizeof (DSPTests2) / sizeof (DSPTests2[0])), DSPTests2, "DynamicTest2");
    // Step 3 : Check the overall result of TestGroup
    CHECK(uTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_DSPTests1 tests (Test#: 8)" << std::endl;
} // TEST(PHXCTest_DSPTests1)

// ---------------------------------------------------------------------------

TEST(PHXCTest_Burst_DSP)
{
    if (SkipTestExecution (9)) {
        std::cout << std::endl << "Skipping PHXCTest_Burst_DSP tests (Test#: 9)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_Burst_DSP tests (Test#: 9)" << std::endl;

    FuncTableSetup testList[] = {
        { SECTION_A,     Wrapper_Start_SecA_Seq2_Th10_DSPPat2, "Start SecA_DSPPat2" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1, "Starting SecB_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Finish_SecA_Seq2_Th10_DSPPat2, "Finish SecA_DSPPat2" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3, "Finishing SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount, "Checking SecB_Seq2_Th12_Pass Cycle Count" },
        { SECTION_A,     Wrapper_Start_SecA_Seq2_Th11_DSPPat3, "Start SecA_DSPPat3" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1, "Starting SecB_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Finish_SecA_Seq2_Th11_DSPPat3, "Finish SecA_DSPPat3" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3, "Finishing SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount, "Checking SecB_Seq2_Th12_Pass Cycle Count" },

        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1, "Starting SecA_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Start_SecB_Seq2_Th10_DSPPat2, "Start SecB_DSPPat2" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3, "Finishing SecA_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount, "Checking SecA_Seq2_Th12_Pass Cycle Count" },
        {     SECTION_B, Wrapper_Finish_SecB_Seq2_Th10_DSPPat2, "Finish SecB_DSPPat2" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1, "Starting SecA_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Start_SecB_Seq2_Th11_DSPPat3, "Start SecB_DSPPat3" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3, "Finishing SecA_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount, "Checking SecA_Seq2_Th12_Pass Cycle Count" },
        {     SECTION_B, Wrapper_Finish_SecB_Seq2_Th11_DSPPat3, "Finish SecB_DSPPat3" }

    };

    TMResultM testResult = SetupAndExecuteCTest ((sizeof (testList) / sizeof (testList[0])), testList, "CTest_DTests");
    CHECK(testResult == TM_PASS);
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_Burst_DSP tests (Test#: 9)" << std::endl;
} // TEST(PHXCTest_Burst_DSP)

// ---------------------------------------------------------------------------

TEST(PHXCTest_Scan_DSP)
{
    if (SkipTestExecution (10)) {
        std::cout << std::endl << "Skipping PHXCTest_Scan_DSP tests (Test#: 10)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_Scan_DSP tests (Test#: 10)" << std::endl;

    FuncTableSetup testList[] = {
        { SECTION_A,     Wrapper_Start_SecA_Seq2_Th10_DSPPat2, "Start SecA_DSPPat2" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecB - ScanId: #3" },
        { SECTION_A,     Wrapper_Finish_SecA_Seq2_Th10_DSPPat2, "Finish SecA_DSPPat2" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecB - ScanId: #3" },
        { SECTION_A,     Wrapper_Start_SecA_Seq2_Th11_DSPPat3, "Start SecA_DSPPat3" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecB - ScanId: #4" },
        { SECTION_A,     Wrapper_Finish_SecA_Seq2_Th11_DSPPat3, "Finish SecA_DSPPat3" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecB - ScanId: #4" },

        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecA - ScanId: #2" },
        {     SECTION_B, Wrapper_Start_SecB_Seq2_Th10_DSPPat2, "Start SecB_DSPPat2" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecA - ScanId: #2" },
        {     SECTION_B, Wrapper_Finish_SecB_Seq2_Th10_DSPPat2, "Finish SecB_DSPPat2" },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecA - ScanId: #5" },
        {     SECTION_B, Wrapper_Start_SecB_Seq2_Th11_DSPPat3, "Start SecB_DSPPat3" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecA - ScanId: #5" },
        {     SECTION_B, Wrapper_Finish_SecB_Seq2_Th11_DSPPat3, "Finish SecB_DSPPat3" }
    };

    TMResultM testResult = SetupAndExecuteCTest ((sizeof (testList) / sizeof (testList[0])), testList, "CTest_DTests");
    CHECK(testResult == TM_PASS);
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_Scan_DSP tests (Test#: 10)" << std::endl;
} // TEST(PHXCTest_Scan_DSP)

// ---------------------------------------------------------------------------

TEST(PHXCTest_Burst_Scan)
{
    if (SkipTestExecution (11)) {
        std::cout << std::endl << "Skipping PHXCTest_Burst_Scan tests (Test#: 11)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_Burst_Scan tests (Test#: 11)" << std::endl;

    FuncTableSetup testList1[] = {
        // SecA: Passing Burst, SecB: ScanPat2 & ScanPat1
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1, "Starting SecA_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3, "Finishing SecA_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount, "Checking SecA_Seq2_Th12_Pass Cycle Count" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1, "Starting SecA_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3, "Finishing SecA_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount, "Checking SecA_Seq2_Th12_Pass Cycle Count" },
    };

    std::cout << "  Executing SecA: Basic Burst / SecB: Scan" << std::endl;
    TMResultM testResult = SetupAndExecuteCTest ((sizeof (testList1) / sizeof (testList1[0])), testList1, "CTest_DTests");
    CHECK(testResult == TM_PASS);
    ev_RunTime.Zap();

    //---------------------------------------------------------------------------------------

    FuncTableSetup testList2[] = {
        // SecA: ScanPat2 & ScanPat1, SecB: Passing Burst
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1, "Starting SecB_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3, "Finishing SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount, "Checking SecB_Seq2_Th12_Pass Cycle Count" },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1, "Starting SecB_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3, "Finishing SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount, "Checking SecB_Seq2_Th12_Pass Cycle Count" },
    };

    std::cout << "  Executing SecA: Scan / SecB: Basic Burst" << std::endl;
    testResult = SetupAndExecuteCTest ((sizeof (testList2) / sizeof (testList2[0])), testList2, "CTest_DTests");
    CHECK(testResult == TM_PASS);
    ev_RunTime.Zap();

    //---------------------------------------------------------------------------------------

    FuncTableSetup testList3[] = {
        // SecA: StopOnFail Burst, SecB: ScanPat2 & ScanPat1
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_1, "Starting SecA_Seq2_Th13_StopOnFail" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_3, "Finishing SecA_Seq2_Th13_StopOnFail" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_CycleCount, "Checking SecA_Seq2_Th13_StopOnFail Cycle Count" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_FailData, "Checking SecA_Seq2_Th13_StopOnFail Fail Data" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_1, "Starting SecA_Seq2_Th13_StopOnFail" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_3, "Finishing SecA_Seq2_Th13_StopOnFail" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_CycleCount, "Checking SecA_Seq2_Th13_StopOnFail Cycle Count" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th13_StopOnFail_FailData, "Checking SecA_Seq2_Th13_StopOnFail Fail Data" },
    };

    Sites SavedSites = ActiveSites;

    // Serialize sites
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
        SetEnabledSites(siteItr.GetValue());
        std::cout << "  Executing SecA: StopOnFail Burst / SecB: Scan" << std::endl;
        testResult = SetupAndExecuteCTest ((sizeof (testList3) / sizeof (testList3[0])), testList3, "CTest_DTests");
        CHECK(testResult == TM_PASS);
        ev_RunTime.Zap();
    }
    SetEnabledSites(SavedSites);
    //---------------------------------------------------------------------------------------

    FuncTableSetup testList4[] = {
        // SecA: ScanPat2 & ScanPat1, SecB: StopOnFail Burst
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_1, "Starting SecB_Seq2_Th13_StopOnFail" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_3, "Finishing SecB_Seq2_Th13_StopOnFail" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_CycleCount, "Checking SecB_Seq2_Th13_StopOnFail Cycle Count" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_FailData, "Checking SecB_Seq2_Th13_StopOnFail Fail Data" },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_1, "Starting SecB_Seq2_Th13_StopOnFail" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_3, "Finishing SecB_Seq2_Th13_StopOnFail" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_CycleCount, "Checking SecB_Seq2_Th13_StopOnFail Cycle Count" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th13_StopOnFail_FailData, "Checking SecB_Seq2_Th13_StopOnFail Fail Data" },
    };

    // Serialize sites
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
        SetEnabledSites(siteItr.GetValue());
        std::cout << "  Executing SecA: Scan / SecB: StopOnFail Burst" << std::endl;
        testResult = SetupAndExecuteCTest ((sizeof (testList4) / sizeof (testList4[0])), testList4, "CTest_DTests");
        CHECK(testResult == TM_PASS);
        ev_RunTime.Zap();
    }
    SetEnabledSites(SavedSites);

    //---------------------------------------------------------------------------------------

    FuncTableSetup testList5[] = {
        // SecA: PinSync, SecB: ScanPat2 & ScanPat1
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1, "Starting SecA_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3, "Finishing SecA_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount, "Checking SecA_Seq2_Th12_Pass Cycle Count" },
        { SECTION_A,     Wrapper_Test_PinSync_SecA_Seq2_Th18_PinSync_1, "Starting SecA_Seq2_Th18_PinSync" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecB" },
        { SECTION_A,     Wrapper_Test_PinSync_SecA_Seq2_Th18_PinSync_3, "Finishing SecA_Seq2_Th18_PinSync" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecB" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_1, "Starting SecA_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_3, "Finishing SecA_Seq2_Th12_Pass" },
        { SECTION_A,     Wrapper_Test_Burst_SecA_Seq2_Th12_Pass_CycleCount, "Checking SecA_Seq2_Th12_Pass Cycle Count" },
        { SECTION_A,     Wrapper_Test_PinSync_SecA_Seq2_Th18_PinSync_1, "Starting SecA_Seq2_Th18_PinSync" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecB" },
        { SECTION_A,     Wrapper_Test_PinSync_SecA_Seq2_Th18_PinSync_3, "Finishing SecA_Seq2_Th18_PinSync" },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecB" },
    };

    std::cout << "  Executing SecA: PinSync / SecB: Scan" << std::endl;
    testResult = SetupAndExecuteCTest ((sizeof (testList5) / sizeof (testList5[0])), testList5, "CTest_DTests");
    CHECK(testResult == TM_PASS);
    ev_RunTime.Zap();

    //---------------------------------------------------------------------------------------

    FuncTableSetup testList6[] = {
        // SecA: ScanPat2 & ScanPat1, SecB: PinSync
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1_nolog, "Starting ScanPat1 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1, "Starting SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3, "Finishing SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount, "Checking SecB_Seq2_Th12_Pass Cycle Count" },
        {     SECTION_B, Wrapper_Test_PinSync_SecB_Seq2_Th18_PinSync_1, "Starting SecB_Seq2_Th18_PinSync" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,   "Finish   ScanPat1 in SecA" },
        {     SECTION_B, Wrapper_Test_PinSync_SecB_Seq2_Th18_PinSync_3, "Finishing SecB_Seq2_Th18_PinSync" },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th7_ScanPat2_1_nolog, "Starting ScanPat2 in SecA" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_1, "Starting SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_3, "Finishing SecB_Seq2_Th12_Pass" },
        {     SECTION_B, Wrapper_Test_Burst_SecB_Seq2_Th12_Pass_CycleCount, "Checking SecB_Seq2_Th12_Pass Cycle Count" },
        {     SECTION_B, Wrapper_Test_PinSync_SecB_Seq2_Th18_PinSync_1, "Starting SecB_Seq2_Th18_PinSync" },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th7_ScanPat2_3,   "Finish   ScanPat2 in SecA" },
        {     SECTION_B, Wrapper_Test_PinSync_SecB_Seq2_Th18_PinSync_3, "Finishing SecB_Seq2_Th18_PinSync" },
    };

    std::cout << "  Executing SecA: Scan / SecB: PinSync" << std::endl;
    testResult = SetupAndExecuteCTest ((sizeof (testList6) / sizeof (testList6[0])), testList6, "CTest_DTests");
    CHECK(testResult == TM_PASS);
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_Burst_Scan tests (Test#: 11)" << std::endl;
} // TEST(PHXCTest_Burst_Scan)

TEST(PHXCTest_APITests)
{
    if (SkipTestExecution (12)) {
        std::cout << std::endl << "Skipping PHXCTest_API tests (Test#: 12)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_API tests " << std::endl;

    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup ApiTests[] = {
        { SECTION_A,     Wrapper_Check_SecA_Default_Setup,                         "A1 - Check SecA pins Default Setup" },
        {     SECTION_B, Wrapper_Check_Vil_SecB_pins_0_2V_Api_1,                        "B1 - Check SecB pins Vil 0.2V" },
        {     SECTION_B, Wrapper_FTest_SecB_Seq2_Th2_CpuLoop_Pass_Api_20_3,             "B2 - Burst CPU Loop SecB Pass" },
        {     SECTION_B, Wrapper_Check_Flag_CpuLoop_SecB_True_Api_11,                   "B3 - Check SecB CPU Loop True" },
        { SECTION_A,     Wrapper_Check_SecA_Default_Setup,                         "A2 - Check SecA pins Default Setup" },
        { SECTION_A,     Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20,                  "A3 - Burst SecA Pass" },
        { SECTION_A,     Wrapper_Check_SecA_Levels_1,                              "A4 - Check SecA Levels - 1" },
        { SECTION_A,     Wrapper_Check_SecA_Timing_1,                              "A5 - Check SecA Timing - 1" },
        { SECTION_A,     Wrapper_FTest_SecA_Seq2_Th2_CpuLoop_Pass_Api_20_4,        "A6 - Burst SecA CPU Loop Pass" },
        { SECTION_A,     Wrapper_Check_Flag_CpuLoop_SecA_True_Api_11,              "A7 - Check SecA CPU Loop True" },
        {     SECTION_B, Wrapper_CheckAndReset_Flag_CpuLoop_SecB_True_Api_12,           "B4 - Reset SecB CPU Loop True" },
        {     SECTION_B, Wrapper_Check_Flag_CpuLoop_SecB_False_Api_11_2,                "B5 - Check SecB CPU Loop False" },
        {     SECTION_B, Wrapper_Check_FuncBurstResult_SecB_Api_19,                     "B6 - Check SecB Burst Result Pass" },
        {     SECTION_B, Wrapper_Check_SecB_Default_Setup,                              "B7 - Check SecB pins Default Setup" },
        {     SECTION_B, Wrapper_FTest_SecB_Seq2_Th1_Pass_Api_20,                       "B8 - Burst SecB Th1 Pass" },
        {     SECTION_B, Wrapper_Check_SecB_Levels_1,                                   "B9 - Check SecB Levels - 1" },
        {     SECTION_B, Wrapper_Check_SecB_Timing_1,                                   "B10 - Check SecB Timing - 1" },
        {     SECTION_B, Wrapper_Check_SecB_Default_Setup,                              "B11 - Check SecB pins Default Setup" },
        {     SECTION_B, Wrapper_FTest_SecB_Seq2_Th1_Pass_Api_20,                       "B12 - Burst SecB Th1 Pass" },
        { SECTION_A,     Wrapper_CheckAndReset_Flag_CpuLoop_SecA_True_Api_12,      "A9 - Reset SecA CPU Loop true" },
        { SECTION_A,     Wrapper_Check_Flag_CpuLoop_SecA_False_Api_11_2,           "A10 - Check SecA CPU Loop false" },
        { SECTION_A,     Wrapper_Check_SecA_Timing_2,                              "A11 - Check SecA Timing - 2" },
        { SECTION_A,     Wrapper_Check_SecA_Counter,                               "A12 - Check SecA Counters" },
        { SECTION_A,     Wrapper_Set_SecA_Default_Setup,                           "A13 - Reset SecA Default Setup" },
        { SECTION_A,     Wrapper_FTest_SecA_Seq2_Th1_Pass_Api_20,                  "A14 - Burst SecA Pass" },
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (ApiTests) / sizeof (ApiTests[0])), ApiTests, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_API tests" << std::endl;
} // TEST(PHXCTest_APITests)

// ---------------------------------------------------------------------------

TEST(PHXCTest_PinSyncNoDigital)
{
    if (SkipTestExecution (13)) {
        std::cout << std::endl << "Skipping PHXCTest_PinSyncNoDigital tests (Test#: 13)" << std::endl;
        return;
    }
    std::cout << std::endl << "Start of PHXCTest_PinSyncNoDigital tests (Test#: 13)" << std::endl;

    TMResultM result = TM_NOTEST;

    std::cout << "  Executing SecA_PinSyncNoDigital1" << std::endl;
    result = ExecuteUTest("SecA_PinSyncNoDigital1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_PinSyncNoDigital2" << std::endl;
    result = ExecuteUTest("SecA_PinSyncNoDigital2");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalAB1" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalAB1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalAB2" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalAB2");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalBA1" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalBA1");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalBA2" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalBA2");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_PinSyncNoDigital3" << std::endl;
    result = ExecuteUTest("SecA_PinSyncNoDigital3");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing SecA_PinSyncNoDigital4" << std::endl;
    result = ExecuteUTest("SecA_PinSyncNoDigital4");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalBA3" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalBA3");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalBA4" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalBA4");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalAB3" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalAB3");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "  Executing CTest_PinSyncNoDigitalAB4" << std::endl;
    result = ExecuteCTest("CTest_PinSyncNoDigitalAB4");
    CHECK(result == TM_PASS);
    if (result != TM_PASS)
        std::cout << "    Test result = " << result << ", Expected TM_PASS." << std::endl;
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_PinSyncNoDigital tests (Test#: 13)" << std::endl;
} // TEST(PHXCTest_PinSyncNoDigital)
