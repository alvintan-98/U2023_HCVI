////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala
// Module:      PHXCCTestFiveSectionsHUTLIB.cpp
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

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Extern declaration (e.g., methods which are in the application library)
extern void SetupUTestDynamicFuncTable (int NumFuncTableSize, void *FuncTableArrayPtr);
extern void SetupCTestDynamicFuncTable (int NumFuncTableSize, void *FuncTableArrayPtr);
extern void DAfterTestBreakPoint (StringS FuncName, const char *FuncDebugInfo);
extern TMResultM FuncBurstCTest (PinML Pins, PinML TestPin, StringS BurstName, IntS IgnoreCount, BoolS StopOnFail, DigitalCollectModeS CollectMode, IntS CollectSize, BoolS EnableDatalog, TMResultM ExpectedResult, IntS Phase);
extern TMResultM CheckFlag (const StringS &BurstName, const DigitalFlagS &Flag, const BoolM &ExpectValue);
extern TMResultM CheckAndResetFlag (const StringS &BurstName, const DigitalFlagS &Flag, const BoolM &ExpectValue);
extern TMResultM CheckFuncBurstCycleCount (const StringS& BurstName, const UnsignedM &ExpectedCount);
extern void EnableDynamicTestsDebug (BoolS print);
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

struct FuncTableSetup {
    int SecIndex;
    TMResultM (*SecEuncPtr)(int);
    const char *SecEuncDebugInfo;
};

#define SECTION_NONE 0
#define SECTION_A 1
#define SECTION_B 2
#define SECTION_C 3
#define SECTION_D 4
#define SECTION_E 5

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

// ---------------------------------------------------------------------------
// This must be the first test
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


    //EnableDynamicTestsDebug(true);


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
// None Concurrent Wrapper functions
// ---------------------------------------------------------------------------

static TMResultM Wrapper_Run_Seq2_Th8_DSPPat1(int)
{
    TMResultM local_result = TM_NOTEST;
    const UnsignedS WordCount = 4;

    UnsignedM1D Data1(WordCount, 1);

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        Data1[*siteItr][0] = 0x7;
        Data1[*siteItr][1] = 0x18;
        Data1[*siteItr][2] = 0x5;
        Data1[*siteItr][3] = 0xa;
    }

    DIGITAL.DefineParallelSend("P56+P54+P52+P06+P04", "Send1", WordCount);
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

    DIGITAL.DefineParallelSend("P62+P48+P12+P10", "Send2", WordCount);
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
        local_result = CheckFuncBurstCycleCount ("Seq2_Th10_ScanPat1", 185);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th10_ScanPat1 - Check Cycle Count Result");
    }
    return (local_result);
}

static TMResultM Wrapper_Run_Seq2_Th11_ScanPat2(int)
{
    TMResultM local_result = DIGITAL.TestPattern ("Seq2_Th11_ScanPat2");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th11_ScanPat2 - Check Result");
    if (local_result == TM_PASS) {
        local_result = CheckFuncBurstCycleCount ("Seq2_Th11_ScanPat2", 188);
        DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Run_Seq2_Th11_ScanPat2 - Check Cycle Count Result");
    }
    return (local_result);
}

// ---------------------------------------------------------------------------
// SecA Wrapper functions
// ---------------------------------------------------------------------------

static TMResultM Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1 (int)
{
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th6_ScanPat1", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_PASS, 1);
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
    FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th8_ScanPat3Fail", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_FAIL, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecA_Seq2_Th8_ScanPat3Fail_3 (int)
{
    return (FuncBurstCTest ("SecA_pins", "SecA_pins", "SecA_Seq2_Th8_ScanPat3Fail", 0, false, DIGITAL_COLLECT_PATTERN, 0, true, TM_FAIL, 3));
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

namespace {
    // serial send without capture, word size = 9
    UnsignedM1D SecA_Data2(5, 0x1ff);
    // 4 pin parallel send and capture
    UnsignedM1D SecA_Data3(6, 0xf);
}

// serial send without capture, word size = 9
static TMResultM Wrapper_Start_SecA_Seq2_Th10_DSPPat2 (int)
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

static TMResultM Wrapper_FTest_SecB_Seq2_Th1 (int)
{
    TMResultM local_result = DIGITAL.TestPattern("SecB_Seq2_Th1");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FTest_SecB_Seq2_Th1 - Check Result");
    return local_result;
}

static TMResultM Wrapper_FTest_SecC_Seq2_Th1 (int)
{
    TMResultM local_result = DIGITAL.TestPattern("SecC_Seq2_Th1");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FTest_SecC_Seq2_Th1 - Check Result");
    return local_result;
}

static TMResultM Wrapper_FTest_SecD_Seq2_Th1 (int)
{
    TMResultM local_result = DIGITAL.TestPattern("SecD_Seq2_Th1");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FTest_SecD_Seq2_Th1 - Check Result");
    return local_result;
}

static TMResultM Wrapper_FTest_SecE_Seq2_Th1 (int)
{
    TMResultM local_result = DIGITAL.TestPattern("SecE_Seq2_Th1");
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_FTest_SecE_Seq2_Th1 - Check Result");
    return local_result;
}

// ---------------------------------------------------------------------------
// SecB Wrapper functions
// ---------------------------------------------------------------------------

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
    FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th8_ScanPat3Fail", 0, true, DIGITAL_COLLECT_PATTERN, 0, true, TM_FAIL, 1);
    return (TM_PASS);
}

static TMResultM Wrapper_FEnd_SecB_Seq2_Th8_ScanPat3Fail_3 (int)
{
    return (FuncBurstCTest ("SecB_pins", "SecB_pins", "SecB_Seq2_Th8_ScanPat3Fail", 0, true, DIGITAL_COLLECT_PATTERN, 0, true, TM_FAIL, 3));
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

namespace {
// 5 pin parallel send and capture
UnsignedM1D SecB_Data2(4, 0x12);
// serial capture only, word size = 11
UnsignedM1D SecB_Data3(3, 0x501);
// 5 pin parallel send and capture
UnsignedM1D SecC_Data2(4, 0x12);
// serial capture only, word size = 11
UnsignedM1D SecC_Data3(3, 0x501);
// 5 pin parallel send and capture
UnsignedM1D SecD_Data2(4, 0x12);
// serial capture only, word size = 11
UnsignedM1D SecD_Data3(3, 0x501);
// 5 pin parallel send and capture
UnsignedM1D SecE_Data2(4, 0x12);
// serial capture only, word size = 11
UnsignedM1D SecE_Data3(3, 0x501);
}

static TMResultM Wrapper_Start_SecB_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    SecB_Data2[SITE_1][0] = 0x7;
    SecB_Data2[SITE_1][1] = 0x1;
    SecB_Data2[SITE_1][2] = 0x13;
    SecB_Data2[SITE_1][3] = 0xb;

    DIGITAL.DefineParallelSend("P26+P24+P22+P20+P18", "SecB_Send2", WordCount);
    DIGITAL.LoadSend("SecB_Send2", SecB_Data2);
    DIGITAL.StartSend("SecB_Send2");

    DIGITAL.DefineParallelCapture("P27+P25+P23+P21+P19", "SecB_Capture2", WordCount);
    DIGITAL.StartCapture("SecB_Capture2");

    DIGITAL.StartPattern("SecB_Seq2_Th10_DSPPat2");
    return TM_PASS;
}

static TMResultM Wrapper_Start_SecC_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    SecC_Data2[SITE_1][0] = 0x7;
    SecC_Data2[SITE_1][1] = 0x1;
    SecC_Data2[SITE_1][2] = 0x13;
    SecC_Data2[SITE_1][3] = 0xb;

    DIGITAL.DefineParallelSend("P42+P40+P38+P36+P34", "SecC_Send2", WordCount);
    DIGITAL.LoadSend("SecC_Send2", SecC_Data2);
    DIGITAL.StartSend("SecC_Send2");

    DIGITAL.DefineParallelCapture("P43+P41+P39+P37+P35", "SecC_Capture2", WordCount);
    DIGITAL.StartCapture("SecC_Capture2");

    DIGITAL.StartPattern("SecC_Seq2_Th10_DSPPat2");
    return TM_PASS;
}

static TMResultM Wrapper_Start_SecD_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    SecD_Data2[SITE_1][0] = 0x7;
    SecD_Data2[SITE_1][1] = 0x1;
    SecD_Data2[SITE_1][2] = 0x13;
    SecD_Data2[SITE_1][3] = 0xb;

    DIGITAL.DefineParallelSend("P58+P56+P54+P52+P50", "SecD_Send2", WordCount);
    DIGITAL.LoadSend("SecD_Send2", SecD_Data2);
    DIGITAL.StartSend("SecD_Send2");

    DIGITAL.DefineParallelCapture("P59+P57+P55+P53+P51", "SecD_Capture2", WordCount);
    DIGITAL.StartCapture("SecD_Capture2");

    DIGITAL.StartPattern("SecD_Seq2_Th10_DSPPat2");
    return TM_PASS;
}

static TMResultM Wrapper_Start_SecE_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    SecE_Data2[SITE_1][0] = 0x7;
    SecE_Data2[SITE_1][1] = 0x1;
    SecE_Data2[SITE_1][2] = 0x13;
    SecE_Data2[SITE_1][3] = 0xb;

    DIGITAL.DefineParallelSend("P74+P72+P70+P68+P66", "SecE_Send2", WordCount);
    DIGITAL.LoadSend("SecE_Send2", SecE_Data2);
    DIGITAL.StartSend("SecE_Send2");

    DIGITAL.DefineParallelCapture("P75+P73+P71+P69+P67", "SecE_Capture2", WordCount);
    DIGITAL.StartCapture("SecE_Capture2");

    DIGITAL.StartPattern("SecE_Seq2_Th10_DSPPat2");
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

static TMResultM Wrapper_Finish_SecC_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecC_Capture2");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th10_DSPPat2 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecC_Capture2", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th10_DSPPat2 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecC_Capture2", Data, SecC_Data2);
    for(int ii = 0; ii < SecC_Data2.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecC_Data2[ii], SecC_Data2[ii], UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th10_DSPPat2 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th10_DSPPat2 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Finish_SecD_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecD_Capture2");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th10_DSPPat2 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecD_Capture2", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th10_DSPPat2 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecD_Capture2", Data, SecD_Data2);
    for(int ii = 0; ii < SecD_Data2.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecD_Data2[ii], SecD_Data2[ii], UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th10_DSPPat2 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th10_DSPPat2 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Finish_SecE_Seq2_Th10_DSPPat2 (int)
{
    const UnsignedS WordCount = 4;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecE_Capture2");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th10_DSPPat2 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecE_Capture2", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th10_DSPPat2 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecE_Capture2", Data, SecE_Data2);
    for(int ii = 0; ii < SecE_Data2.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecE_Data2[ii], SecE_Data2[ii], UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th10_DSPPat2 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th10_DSPPat2 - Check Result");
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

static TMResultM Wrapper_Start_SecC_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        SecC_Data3[*siteItr][0] = 0xa;
        SecC_Data3[*siteItr][1] = 0xc0;
    }
    DIGITAL.DefineSerialCapture("P47", "SecC_Capture3", WordCount, 11 /* WordSize */, WORD_LSB_FIRST);
    DIGITAL.StartCapture("SecC_Capture3");

    DIGITAL.StartPattern("SecC_Seq2_Th11_DSPPat3");
    return TM_PASS;
}

static TMResultM Wrapper_Start_SecD_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        SecD_Data3[*siteItr][0] = 0xa;
        SecD_Data3[*siteItr][1] = 0xc0;
    }
    DIGITAL.DefineSerialCapture("P63", "SecD_Capture3", WordCount, 11 /* WordSize */, WORD_LSB_FIRST);
    DIGITAL.StartCapture("SecD_Capture3");

    DIGITAL.StartPattern("SecD_Seq2_Th11_DSPPat3");
    return TM_PASS;
}

static TMResultM Wrapper_Start_SecE_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;

    SiteIter siteItr = ActiveSites.Begin();
    for (siteItr.Begin();!siteItr.End();++siteItr)
    { 
        SecE_Data3[*siteItr][0] = 0xa;
        SecE_Data3[*siteItr][1] = 0xc0;
    }
    DIGITAL.DefineSerialCapture("P79", "SecE_Capture3", WordCount, 11 /* WordSize */, WORD_LSB_FIRST);
    DIGITAL.StartCapture("SecE_Capture3");

    DIGITAL.StartPattern("SecE_Seq2_Th11_DSPPat3");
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

static TMResultM Wrapper_Finish_SecC_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecC_Capture3");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th11_DSPPat3 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecC_Capture3", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th11_DSPPat3 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecC_Capture3", Data, SecC_Data3);
    for(int ii = 0; ii < SecC_Data3.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecC_Data3[ii], SecC_Data3[ii], UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th11_DSPPat3 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecC_Seq2_Th11_DSPPat3 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Finish_SecD_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecD_Capture3");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th11_DSPPat3 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecD_Capture3", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th11_DSPPat3 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecD_Capture3", Data, SecD_Data3);
    for(int ii = 0; ii < SecD_Data3.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecD_Data3[ii], SecD_Data3[ii], UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th11_DSPPat3 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecD_Seq2_Th11_DSPPat3 - Check Result");
    return local_result;
}

static TMResultM Wrapper_Finish_SecE_Seq2_Th11_DSPPat3 (int)
{
    const UnsignedS WordCount = 3;
    TMResultM local_result = TM_NOTEST;

    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    BoolM TimeoutStatus = DIGITAL.WaitForCapture("SecE_Capture3");
    DLOG.AccumulateResults(local_result, DLOG.Value(TimeoutStatus, false, false, UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th11_DSPPat3 - WaitForCapture"));

    UnsignedM Count;
    DIGITAL.ReadCaptureWordCount("SecE_Capture3", Count, WordCount);
    DLOG.AccumulateResults(local_result, DLOG.Value(Count, WordCount, WordCount, UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th11_DSPPat3 - ReadCaptureCount"));

    UnsignedM1D Data;
    DIGITAL.ReadCapture("SecE_Capture3", Data, SecE_Data3);
    for(int ii = 0; ii < SecE_Data3.GetSize(); ii++)
    {
        DLOG.AccumulateResults(local_result, DLOG.Value(Data[ii], SecE_Data3[ii], SecE_Data3[ii], UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th11_DSPPat3 - ReadCapture"));
    }
    DLOG.Value(local_result, TM_PASS, TM_PASS, UTL_VOID, "Wrapper_Finish_SecE_Seq2_Th11_DSPPat3 - Check Result");
    return local_result;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

/*TEST(PHXCTest_Burst1)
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
*/

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests1)
{
    if (SkipTestExecution (1)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests1 tests (Test#: 1)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests1 tests (Test#: 1)" << std::endl;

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

    std::cout << "End of PHXCTest_ScanTests1 tests (Test#: 1)" << std::endl;
} // TEST(PHXCTest_ScanTests1)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests2)
{
    if (SkipTestExecution (2)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests2 tests (Test#: 2)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests2 tests (Test#: 2)" << std::endl;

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

    std::cout << "End of PHXCTest_ScanTests2 tests (Test#: 2)" << std::endl;
} // TEST(PHXCTest_ScanTests2)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests3)
{
    if (SkipTestExecution (3)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests3 tests (Test#: 3)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests3 tests (Test#: 3)" << std::endl;

    // WORK IN PROGRESS
    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup ScanTests3[] = {
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th8_ScanPat3Fail_1,   "Start ScanPat3Fail in SecA"                          },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th8_ScanPat3Fail_3,     "Finish ScanPat3Fail in SecA, expect FAIL"            },
//      { SECTION_A,     Wrapper_SecA_CheckFailDatallog_ScanPat3Fail_3, "Check FailCount and Datalog of ScanPat3Fail in SecA" },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th6_ScanPat1_1,       "Start ScanPat1 in SecB"                              },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th6_ScanPat1_3,         "Finish ScanPat1 in SecB"                             },
        { SECTION_A,     Wrapper_FStart_SecA_Seq2_Th6_ScanPat1_1,       "Start ScanPat1 in SecA"                              },
        { SECTION_A,     Wrapper_FEnd_SecA_Seq2_Th6_ScanPat1_3,         "Finish ScanPat1 in SecA"                             },
        {     SECTION_B, Wrapper_FStart_SecB_Seq2_Th8_ScanPat3Fail_1,   "Start ScanPat3Fail in SecB"                          },
        {     SECTION_B, Wrapper_FEnd_SecB_Seq2_Th8_ScanPat3Fail_3,     "Finish ScanPat3Fail in SecB, expect FAIL"            }
//      {     SECTION_B, Wrapper_SecB_CheckFailDatallog_ScanPat3Fail_3, "Check FailCount and DAtalog of ScanPat3Fail in SecB" }
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (ScanTests3) / sizeof (ScanTests3[0])), ScanTests3, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_ScanTests3 tests (Test#: 3)" << std::endl;
} // TEST(PHXCTest_ScanTests3)

// ---------------------------------------------------------------------------

TEST(PHXCTest_ScanTests4)
{
    if (SkipTestExecution (4)) {
        std::cout << std::endl << "Skipping PHXCTest_ScanTests4 tests (Test#: 4)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_ScanTests4 tests (Test#: 4)" << std::endl;

    std::cout << "    Start of Non Concurrent Scan tests (Test#: 4.1)" << std::endl;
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
    std::cout << "    End   of Non Concurrent Scan tests (Test#: 4.1)" << std::endl;

    std::cout << "    Start of Concurrent Scan tests (Test#: 4.2)" << std::endl;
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
    std::cout << "    End   of Concurrent Scan tests (Test#: 4.2)" << std::endl;

    std::cout << "    Start of Non Concurrent Scan tests (Test#: 4.3)" << std::endl;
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
    std::cout << "    End   of Non Concurrent Scan tests (Test#: 4.3)" << std::endl;

    std::cout << "End of PHXCTest_ScanTests4 tests (Test#: 4)" << std::endl;
} // TEST(PHXCTest_ScanTests4)

// ---------------------------------------------------------------------------

TEST(PHXCTest_DSPTests1)
{
    if (SkipTestExecution (5)) {
        std::cout << std::endl << "Skipping PHXCTest_DSPTests1 tests (Test#: 5)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_DSPTests1 tests (Test#: 5)" << std::endl;

    //-----------------------------------------------------------------
    // NONE Concurrent Test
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
        { SECTION_A,     		Wrapper_Run_SecA_Seq2_Th9_DSPPat1, "Run SecA_DSPPat1" },
        {     SECTION_B, 		Wrapper_Run_SecB_Seq2_Th9_DSPPat1, "Run SecB_DSPPat1" },
        { SECTION_A,     		Wrapper_Start_SecA_Seq2_Th10_DSPPat2, "Start SecA_DSPPat2" },
        {     SECTION_B, 		Wrapper_Start_SecB_Seq2_Th10_DSPPat2, "Start SecB_DSPPat2" },
        { 	  SECTION_C,     	Wrapper_Start_SecC_Seq2_Th10_DSPPat2, "Start SecC_DSPPat2" },
        {     	      SECTION_D, 	Wrapper_Start_SecD_Seq2_Th10_DSPPat2, "Start SecD_DSPPat2" },
        {     	          SECTION_E, 	Wrapper_Start_SecE_Seq2_Th10_DSPPat2, "Start SecE_DSPPat2" },
        { SECTION_A,     		Wrapper_Finish_SecA_Seq2_Th10_DSPPat2, "Finish SecA_DSPPat2" },
        { SECTION_A,     		Wrapper_FTest_SecA_Seq2_Th1,           "Run Simple Func Test" },
        { SECTION_A,     		Wrapper_Start_SecA_Seq2_Th11_DSPPat3, "Start SecA_DSPPat3" },
        {     SECTION_B, 		Wrapper_Finish_SecB_Seq2_Th10_DSPPat2, "Finish SecB_DSPPat2" },
        {         SECTION_C, 		Wrapper_Finish_SecC_Seq2_Th10_DSPPat2, "Finish SecC_DSPPat2" },
        {     	      SECTION_D, 	Wrapper_Finish_SecD_Seq2_Th10_DSPPat2, "Finish SecD_DSPPat2" },
        {                 SECTION_E, 	Wrapper_Finish_SecE_Seq2_Th10_DSPPat2, "Finish SecE_DSPPat2" },
        {     SECTION_B, 		Wrapper_Start_SecB_Seq2_Th11_DSPPat3, "Start SecB_DSPPat3" },
       	{         SECTION_E, 		Wrapper_Start_SecE_Seq2_Th11_DSPPat3, "Start SecE_DSPPat3" },
       	{             SECTION_D, 	Wrapper_Start_SecD_Seq2_Th11_DSPPat3, "Start SecD_DSPPat3" },
       	{                 SECTION_C, 	Wrapper_Start_SecC_Seq2_Th11_DSPPat3, "Start SecC_DSPPat3" },
        { SECTION_A,     		Wrapper_Finish_SecA_Seq2_Th11_DSPPat3, "Finish SecA_DSPPat3" },
        {     SECTION_B, 		Wrapper_Finish_SecB_Seq2_Th11_DSPPat3, "Finish SecB_DSPPat3" },
        {         SECTION_D, 		Wrapper_Finish_SecD_Seq2_Th11_DSPPat3, "Finish SecD_DSPPat3" },
        {             SECTION_E, 	Wrapper_Finish_SecE_Seq2_Th11_DSPPat3, "Finish SecE_DSPPat3" },
	{                 SECTION_C, 	Wrapper_Finish_SecC_Seq2_Th11_DSPPat3, "Finish SecC_DSPPat3" }
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (DSPTests1) / sizeof (DSPTests1[0])), DSPTests1, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();
    //-----------------------------------------------------------------
    // NONE Concurrent Test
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

    std::cout << "End of PHXCTest_DSPTests1 tests (Test#: 5)" << std::endl;
} // TEST(PHXCTest_DSPTests1)
// ---------------------------------------------------------------------------

TEST(PHXCTest_FiveSecTests7)
{
    if (SkipTestExecution (7)) {
        std::cout << std::endl << "Skipping PHXCTest_FiveSecTests7 tests (Test#: 7)" << std::endl;
        return;
    }

    std::cout << std::endl << "Start of PHXCTest_FiveSecTests7 tests (Test#: 7)" << std::endl;

    // WORK IN PROGRESS
    // Step 1 : Create the ConcurrnetTest function table (order of execution)
    FuncTableSetup FiveSecTests7[] = {
	{ SECTION_A,     		Wrapper_FTest_SecA_Seq2_Th1,           "Run Simple Func Test in SecA" },
       	{     SECTION_B,     		Wrapper_FTest_SecB_Seq2_Th1,           "Run Simple Func Test in SecB" },
       	{         SECTION_C,     	Wrapper_FTest_SecC_Seq2_Th1,           "Run Simple Func Test in SecC" },
	{             SECTION_D,     	Wrapper_FTest_SecD_Seq2_Th1,           "Run Simple Func Test in SecD" },
	{                 SECTION_E,    Wrapper_FTest_SecE_Seq2_Th1,           "Run Simple Func Test in SecE" },
    };
    // Step 2 : Setup and execute the ConcurrnetTest
    TMResultM cTestResult = SetupAndExecuteCTest ((sizeof (FiveSecTests7) / sizeof (FiveSecTests7[0])), FiveSecTests7, "CTest_DTests");
    // Step 3 : Check the overall result of ConcurrentTest
    CHECK(cTestResult == TM_PASS);
    // Step 4 : Clean up
    ev_RunTime.Zap();

    std::cout << "End of PHXCTest_FiveSecTests7 tests (Test#: 7)" << std::endl;
} // TEST(PHXCTest_FiveSecTests7)
// ---------------------------------------------------------------------------
