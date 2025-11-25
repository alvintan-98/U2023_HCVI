////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Chi Jones
// Module:      DMDMicroInstrTestLib.cpp
//
// Description:
//      Hardware unit test for testing Diamond PatternBurst operation.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif


#include <TestProg.hxx>
#include <PatSetup.hxx>
#include <evIterator.hxx>
#include <FX1_stage_dependencies.h>
#include <register_names.h>
#include <reg_arrays.h>
#include <rtts_stubs.h>
#include <dev/UTLDigitalSupport.h>
#include <dev/UTLBurstSupport.h>
#include <DatalogMethod.h>
#include <UtlDatalogMethod.h>
#include <utl_PinML.h>

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file



#include <unit_test/LtxUtso.h>

#define TEST_MICRO_INSTR     1

// *****************************************************************************

static unsigned int hut_debug_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; DMDTestBurstLIB.ut)

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    std::cout << "SetGlobalDebugEnvironment " <<  std::endl;
    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
    bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

void Breakpoint(const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

void Breakpoint(const char* BPName, unsigned int hut_debug)
{
    if (hut_debug_code & hut_debug)
        EV_BreakPoint(BPName);
    else
        Breakpoint(BPName);

}

// ***************************************************************************** 
bool SetupEntryObject(const char *Name)
{
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL) {
        switch(symb -> GetType()) {
            case EV_PAT_SETUP: {
                EVO_PatSetup *setup = (EVO_PatSetup *)symb;
                boolean stat = symb -> Execute();
                int cid = ev_RunTime.GetLastSpecCxt ();

                // TODO .. temp code until we decide who will SetActivePins
		PatternSetup setup1 = RunTime.GetActivePatternSetup();
                setup1.SetActivePins("AllPins");

                setup -> LoadTiming();
                ev_RunTime. SetLastPatSetup(setup, true);
                ev_RunTime.RegisterPatSetup(setup);
                ret = true;
            }
            break;
            case EV_THREAD:
            break;
            case EV_SPEC:
            break;
            case EV_MASK:
                ((EVO_Mask *)symb) -> Setup();
                ret = true;
            break;
            case EV_LEVELS:
                symb -> Execute();
                ret = true;
            break;
            case EV_FLOWNODE:
                ev_RunTime.RegisterFlowNode((EVO_FlowNode *)symb);
                ((EVO_FlowNode *)symb) -> ExecSpec();
                ret = true;
            break;
        }
    }
    if (ret == false)
        cout << "Failed to exec object " << Name << endl;
    return ret;
}

void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %d, Pins:", cycle);
            int sigCnt = 0;
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit) {
                    StringS signalName = Pins[pin].GetName();
                    printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                }
            }
            printf("\n");
        }
    }
}

void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
            printf("    Cycle %-4d: ", cycle);
            for (int pin = 0; pin < nPins; pin++) {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                printf("%d", (CycleData.Data[*siteItr][word] & bit) ? 1 : 0);
            }
            printf("\n");
        }
    }
}

static void validateCycleCount(int expectedCycleCount)
{
    IMPORT_UT_CONTEXT();
    int32 reg_err_flag = 0;
    int32 cycleCount = tr_read_int(0, TSTCB, ~0, &reg_err_flag);
    CHECK(cycleCount == expectedCycleCount);
    if (cycleCount != expectedCycleCount) {
        cout << "    executed cycle count = " << cycleCount << ", Expected = " << expectedCycleCount << endl;
    }
    else {
	UnsignedM cycle_count;   
	DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycle_count, UnsignedM(expectedCycleCount));
	CHECK(UnsignedM(expectedCycleCount) == cycle_count);
	if (cycleCount != expectedCycleCount) {
	    cout << "    ReadCounter cycle count = " << cycleCount << ", Expected = " << expectedCycleCount << endl;
	}
    }
}

static void validateBurstResult(const TMResultM& results, const TMResultS& expectedResult)
{
    IMPORT_UT_CONTEXT();
    CHECK(results == expectedResult);
    if (results != expectedResult)
        cout << "    Pass/Fail status = " << results << ", Expected = " << expectedResult << endl;
}



// ***************************************************************************** *************************


void TestRepeatInstr (bool onTester)
{

    IMPORT_UT_CONTEXT();



    cout << "----------------------------------" << endl;
    cout << "  Testing micro instructions: RPT" << endl;
    cout << "----------------------------------" << endl;
    
    TMResultM results;

    results = DIGITAL.TestPattern(StringS("CPMOnlyRepeatTest"), false, TM_PASS);
    //    DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
    validateBurstResult(results, TM_PASS);
    if (onTester)
	validateCycleCount(506682);
    Breakpoint("After CPMOnlyRepeatTest");
    
    results = DIGITAL.TestPattern(StringS("DPMOnlyRepeatTest"), true, TM_PASS);
    DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
    validateBurstResult(results, TM_PASS);
    if (onTester)
	validateCycleCount(101419);
    Breakpoint("After DPMOnlyRepeatTest");
    
    results = DIGITAL.TestPattern(StringS("SplitPatRepeatTest"), true, TM_PASS);
    DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
    validateBurstResult(results, TM_PASS);
    if (onTester)
	validateCycleCount(12337452);
    Breakpoint("After SplitPatyRepeatTest");


    
    cout << "------------------------------------" << endl;
    cout << "  Testing micro instruction RPT_CPU" << endl;
    cout << "------------------------------------" << endl;
    DIGITAL.SetTimeout(5);
	
    DIGITAL.StartPattern(StringS("RptCpuTh"));

    results = DIGITAL.WaitForPatternResult(TM_NOTEST);
    validateBurstResult(results, TM_NOTEST);
    CHECK(results == TM_NOTEST);
    
    if (results != TM_NOTEST) {
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
		 << ".  Expected = TM_NOTEST" << endl;
	}
    }
    
    DigitalPatternStatusM Status;
    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);

    CHECK(Status == DIGITAL_PATTERN_RUNNING);
    
    
    // wait for the CPU flag to be set, clear it, and wait for it to be clear
    UTL::BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
    CHECK(status == false);
    DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
    status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
    CHECK(status == false);
    
    results = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(results == TM_PASS);
    if (results != TM_PASS) {
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	}
    }
    Breakpoint("After RepeatCPUTest");


}


void ValidatePatternExec(StringS PatternStart, bool onTester,  const TMResultS& expected_results, int32 expectedCycleCount)
{
    IMPORT_UT_CONTEXT();
    TMResultM results = DIGITAL.TestPattern(PatternStart, true, TM_PASS);
    validateBurstResult(results, expected_results); 
    if (onTester)
	validateCycleCount(expectedCycleCount);
}


void TestCjmpInternal(bool onTester)
{
    IMPORT_UT_CONTEXT();

    cout << "----------------------------------" << endl;
    cout << "  Testing micro instructions: COND/CJMP" << endl;
    cout << "----------------------------------" << endl;

    
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondF1True"), onTester, TM_PASS, 6);
    Breakpoint("After TestCondF1True");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondF1False"), onTester, TM_PASS, 26);
    Breakpoint("After TestCondF1False");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondF2True"), onTester, TM_PASS, 6);
    Breakpoint("After TestCondF2True");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondF2False"), onTester, TM_PASS, 26);
    Breakpoint("After TestCondF2False");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondF3True"), onTester, TM_PASS, 6);
    Breakpoint("After TestCondF3True");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondF3False"), onTester, TM_PASS, 26);
    Breakpoint("After TestCondF3False");


    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNotF1True"), onTester, TM_PASS, 6);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNotF1False"), onTester, TM_PASS, 26);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNotF2True"), onTester, TM_PASS, 6);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNotF2False"), onTester, TM_PASS, 26);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNotF3True"), onTester, TM_PASS, 6);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNotF3False"), onTester, TM_PASS, 26);

    
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCA_True"), onTester, TM_PASS, 15);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCB_True"), onTester, TM_PASS, 15);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCC_True"), onTester, TM_PASS, 15);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCD_True"), onTester, TM_PASS, 15);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCA_False"), onTester, TM_PASS, 48);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCB_False"), onTester, TM_PASS, 48);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCC_False"), onTester, TM_PASS, 48);
    ValidatePatternExec(StringS("CjmpInternalTest.TestCondNZCD_False"), onTester, TM_PASS, 48);

    ValidatePatternExec(StringS("CjmpInternalTest.TestMulitpleCjmps"), onTester, TM_PASS, 1623);
    Breakpoint("After TestMulitpleCjmps");
    ValidatePatternExec(StringS("CjmpInternalTest.TestUserLoop_CA"), onTester, TM_PASS, 243);
    Breakpoint("After TestUserLoop_CA");
    ValidatePatternExec(StringS("CjmpInternalTest.TestUserLoop_CB"), onTester, TM_PASS, 323);
    Breakpoint("After TestUserLoop_CB");
    ValidatePatternExec(StringS("CjmpInternalTest.TestUserLoop_CC"), onTester, TM_PASS, 403);
    Breakpoint("After TestUserLoop_CC");
    ValidatePatternExec(StringS("CjmpInternalTest.TestUserLoop_CD"), onTester, TM_PASS, 483);
    Breakpoint("After TestUserLoop_CD");
    ValidatePatternExec(StringS("CjmpInternalTest.TestUserNestedLoops"), onTester, TM_PASS, 18404);
    Breakpoint("After TestUserNestedLoops");


    ValidatePatternExec(StringS("CjmpExternalTh"), onTester, TM_PASS, 39);
    Breakpoint("After CjmpExternalTh");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondPass_True"), onTester, TM_PASS, 1150);
    Breakpoint("After CjmpInternalTest.TestCondPass_True");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondPass_False"), onTester, TM_PASS, 1252);
    Breakpoint("After CjmpInternalTest.TestCondPass_False");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondFail_True"), onTester, TM_PASS, 1150);
    Breakpoint("After CjmpInternalTest.TestCondFail_True");

    ValidatePatternExec(StringS("CjmpInternalTest.TestCondFail_False"), onTester, TM_PASS, 1252);
    Breakpoint("After CjmpInternalTest.TestCondFail_False");


}

void TestJmps(bool onTester)
{
    IMPORT_UT_CONTEXT();
    cout << "----------------------------------" << endl;
    cout << "  Testing JMP instructions        " << endl;
    cout << "----------------------------------" << endl;

    ValidatePatternExec(StringS("JmpInternalTest.JmpTestStart"), onTester, TM_PASS, 42);
    Breakpoint("After JmpInternalTest.JmpTestStart");

    ValidatePatternExec(StringS("JmpExternalTh"), onTester, TM_PASS, 14);
    Breakpoint("After JmpExternalTh");

}

void TestLoops(bool onTester)
{
    IMPORT_UT_CONTEXT();

    cout << "----------------------------------" << endl;
    cout << "  Testing micro Loop instructions" << endl;
    cout << "----------------------------------" << endl;
    DIGITAL.SetTimeout(1);

    ValidatePatternExec(StringS("LoopTest.StartLoopATest"), onTester, TM_PASS, 505);
    Breakpoint("After StartLoopATest");

    ValidatePatternExec(StringS("LoopTest.StartLoopBTest"), onTester, TM_PASS, 327683);
    Breakpoint("After StartLoopBTest");

    ValidatePatternExec(StringS("LoopTest.StartLoopCTest"), onTester, TM_PASS, 288003);
    Breakpoint("After StartLoopCTest");

    ValidatePatternExec(StringS("LoopTest.StartLoopDTest"), onTester, TM_PASS, 356);
    Breakpoint("After StartLoopDTest");

    // 2 extra cycles for exiting the loop because of timeout
    ValidatePatternExec(StringS("LoopTest.StartMixedTest"), onTester, TM_PASS, 19926);
    Breakpoint("After StartMixedLoopTest");

    ValidatePatternExec(StringS("LoopTest.StartNestedLoops"), onTester, TM_PASS, 35210);
    Breakpoint("After StartNestedLoops");

    ValidatePatternExec(StringS("LoopTest.StartCLoopATestF1"), onTester, TM_PASS, 1065);
    Breakpoint("After StartCLoopATestF1");

    ValidatePatternExec(StringS("LoopTest.StartCLoopATestF2"), onTester, TM_PASS, 224);
    Breakpoint("After StartCLoopATestF2");

    ValidatePatternExec(StringS("LoopTest.StartCLoopATestF3"), onTester, TM_PASS, 2465);
    Breakpoint("After StartCLoopATestF3");

    ValidatePatternExec(StringS("LoopTest.StartCLoopBTestF1"), onTester, TM_PASS, 1065);
    ValidatePatternExec(StringS("LoopTest.StartCLoopBTestF2"), onTester, TM_PASS, 224);
    ValidatePatternExec(StringS("LoopTest.StartCLoopBTestF3"), onTester, TM_PASS, 2465);
    Breakpoint("After StartCLoopBTestF3");

    ValidatePatternExec(StringS("LoopTest.StartCLoopCTestF1"), onTester, TM_PASS, 1065);
    ValidatePatternExec(StringS("LoopTest.StartCLoopCTestF2"), onTester, TM_PASS, 224);
    ValidatePatternExec(StringS("LoopTest.StartCLoopCTestF3"), onTester, TM_PASS, 2465);
    Breakpoint("After StartCLoopCTestF3");

    ValidatePatternExec(StringS("LoopTest.StartCLoopDTestF1"), onTester, TM_PASS, 1065);
    ValidatePatternExec(StringS("LoopTest.StartCLoopDTestF2"), onTester, TM_PASS, 224);
    Breakpoint("After StartCLoopDDestF2");
    ValidatePatternExec(StringS("LoopTest.StartCLoopDTestF3"), onTester, TM_PASS, 2465);
    Breakpoint("After StartCLoopDDestF3");

    ValidatePatternExec(StringS("LoopTest.NestedCLoops"), onTester, TM_PASS, 1026);
    Breakpoint("After NestedCLoops");



}

void TestJSRI(const StringS& subr_name, bool flag_value, UnsignedM exp_counter_val, bool onTester)
{
    IMPORT_UT_CONTEXT();

    BoolM flags;
    BoolM flag_status;
    DIGITAL.SetTimeout(1);


    UTL_DIGITAL::SetJSRIAddress (subr_name);
    Breakpoint("After SetJSRIAddress");
    DIGITAL.StartPattern(StringS("CJsriTh"));

    // wait for F1 to be set, then clear it 
    flag_status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
    CHECK(flag_status == false);

    // set the flag so the CJSRI condition will be true
    DIGITAL.SetFlag(DIGITAL_FLAG_F2, flag_value);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
    CHECK(flags == flag_value);
    
    // get out of the park loop
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
    CHECK(flags == false);

    TMResultM results = DIGITAL.WaitForPatternResult(TM_PASS);
    validateBurstResult(results, TM_PASS);
    if (onTester) {
	UnsignedM counter_value;
	DIGITAL.ReadCounter(DIGITAL_COUNTER_CB, counter_value, exp_counter_val);
	CHECK(counter_value == exp_counter_val);
    }

}

void TestSubrs(bool onTester)
{
    IMPORT_UT_CONTEXT();

    cout << "---------------------------------------" << endl;
    cout << "  Testing micro subrontine instructions" << endl;
    cout << "---------------------------------------" << endl;

    ValidatePatternExec(StringS("JsrTh1"), onTester, TM_PASS, 3020);
    Breakpoint("After JsrTh1");

    ValidatePatternExec(StringS("JsrTh2"), onTester, TM_PASS, 231);
    Breakpoint("After JsrTh2");

    ValidatePatternExec(StringS("JsrTh3"), onTester, TM_PASS, 33);
    Breakpoint("After JsrTh3");

    // test JSRI micro-instruction

    cout << "---------------------------------------" << endl;
    cout << "  Testing micro JSRI instruction" << endl;
    cout << "---------------------------------------" << endl;

    UTL_DIGITAL::SetJSRIAddress (StringS("JsrTest.subr_30_cycles"));
    ValidatePatternExec(StringS("JsriTh"), onTester, TM_PASS, 36);
    
    UTL_DIGITAL::SetJSRIAddress (StringS("JsrTest.subr_10_cycles"));
    ValidatePatternExec(StringS("JsriTh"), onTester, TM_PASS, 16);
    
    UTL_DIGITAL::SetJSRIAddress (StringS("JsrExternalPat.subr_ext_50_cycles"));
    ValidatePatternExec(StringS("JsriTh"), onTester, TM_PASS, 56);
    
    // test CJSRI micro-instruction
    cout << "---------------------------------------" << endl;
    cout << "  Testing micro CJSRI instruction" << endl;
    cout << "---------------------------------------" << endl;
  			       

    // test true condition using subr_lcb_100
    TestJSRI(StringS("JsrTest.subr_lcb_100"), true, 100, onTester);
    Breakpoint("After CJsriTh[0]");

    TestJSRI(StringS("JsrTest.subr_lcb_100"), false, 10, onTester);
    Breakpoint("After CJsriTh[1]");

    TestJSRI(StringS("JsrTest.subr_lcb_400"), false, 10, onTester);
    Breakpoint("After CJsriTh[2]");

    TestJSRI(StringS("JsrTest.subr_lcb_400"), true, 400, onTester);
    Breakpoint("After CJsriTh[3]");

}



void TestFlags(bool onTester)
{
    IMPORT_UT_CONTEXT();

    cout << "---------------------------------------" << endl;
    cout << "  Testing flag instructions" << endl;
    cout << "---------------------------------------" << endl;
    
    BoolM flags;
    BoolM flag_status;
    DigitalPatternStatusM Status;
    TMResultM results;

    // Test F1 Park Loop
	
    DIGITAL.SetTimeout(1);
    DIGITAL.StartPattern(StringS("FlagTest.StartTestF1Park"));
    Breakpoint("After FlagTest.StartTestF1Park");

    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);
    CHECK(Status == DIGITAL_PATTERN_RUNNING);

    // get out of the first park loop
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
    CHECK(flags == false);

    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);
    CHECK(Status == DIGITAL_PATTERN_RUNNING);

    // get out of the second park loop
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
    CHECK(flags == true);

    results = DIGITAL.WaitForPatternResult(TM_PASS);

    CHECK(results == TM_PASS);
    if (results != TM_PASS) {
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	}
    }
    
    // Test F2 Park Loop

    DIGITAL.StartPattern(StringS("FlagTest.StartTestF2Park"));
    Breakpoint("After FlagTest.StartTestF2Park");

    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);
    CHECK(Status == DIGITAL_PATTERN_RUNNING);

    // get out of the first park loop
    DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
    CHECK(flags == false);

    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);
    CHECK(Status == DIGITAL_PATTERN_RUNNING);

    // get out of the second park loop
    DIGITAL.SetFlag(DIGITAL_FLAG_F2, true);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
    CHECK(flags == true);

    results = DIGITAL.WaitForPatternResult(TM_PASS);

    CHECK(results == TM_PASS);
    if (results != TM_PASS) {
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	}
    }
    


    // Test F3 Park Loop
    DIGITAL.StartPattern(StringS("FlagTest.StartTestF3Park"));
    Breakpoint("After FlagTest.StartTestF3Park");

    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);
    CHECK(Status == DIGITAL_PATTERN_RUNNING);

    // get out of the first park loop
    DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
    CHECK(flags == false);

    DIGITAL.ReadPatternStatus(Status, DIGITAL_PATTERN_RUNNING);
    CHECK(Status == DIGITAL_PATTERN_RUNNING);

    // get out of the second park loop
    DIGITAL.SetFlag(DIGITAL_FLAG_F3, true);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, true);
    CHECK(flags == true);

    results = DIGITAL.WaitForPatternResult(TM_PASS);
    CHECK(results == TM_PASS);
    if (results != TM_PASS) {
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	}
    }
    
    // Test Flags in CLOOP controlled from CPU
    DIGITAL.StartPattern(StringS("FlagTest.flag_test_cloops"));
    Breakpoint("After FlagTest.flag_test_cloops");

    // wait for F2 to be set, then clear it and wait for F2 to be clear
    flag_status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
    CHECK(flag_status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
    flag_status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
    CHECK(flag_status == false);

    // wait for F3 to be set, then clear it and wait for F3 to be clear
    flag_status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
    CHECK(flag_status == false);

    DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
    flag_status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
    CHECK(flag_status == false);

    results = DIGITAL.WaitForPatternResult(TM_PASS);
    CHECK(results == TM_PASS);
    if (results != TM_PASS) {
	for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
	}
    }
}


void TestModes(bool onTester)
{
    IMPORT_UT_CONTEXT();

    cout << "---------------------------------------" << endl;
    cout << "  Testing micro TC_ON. TC_OFF. FAIL_ON, FAIL_OFF" << endl;
    cout << "---------------------------------------" << endl;

    ValidatePatternExec(StringS("ModeTest.TestTCI"), onTester, TM_PASS, 9);
    Breakpoint("After ModeTest.TestTCI");

    ValidatePatternExec(StringS("ModeTest.TestIgnoreFail1"), onTester, TM_PASS, 18);
    Breakpoint("After ModeTest.TestIgnoreFail1");
    
    TMResultM results = DIGITAL.TestPattern(StringS("ModeTest.TestIgnoreFail2"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 10), true);
    Breakpoint("After ModeTest.TestIgnoreFail2");
    CHECK(results == TM_FAIL);
    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    CHECK(numPatInfoRecs == 3);
    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
    CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
    CHECK(patternInfo.NumRecords[SITE_1] == 3);
    CHECK(patternInfo.Count[SITE_1][0] == 4);
    CHECK(patternInfo.Count[SITE_1][1] == 7);           
    CHECK(patternInfo.Count[SITE_1][2] == 9);           


}




void TestMiscInstrs(bool onTester)
{
    IMPORT_UT_CONTEXT();

    cout << "---------------------------------------" << endl;
    cout << "  Testing Misc instructions" << endl;
    cout << "---------------------------------------" << endl;

    // Test STOP_FAIL micro-instruction
    TMResultM results;

    results = DIGITAL.TestPattern(StringS("ModeTest.TestStopFail"), false, TM_PASS);
    Breakpoint("After Mode.TestStopFail");
    CHECK(results == TM_FAIL);

}


TEST(TestRepeatInstr)
{

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestRepeatInstr(onTester);

    } //  if (SetupEntryObject()

    ev_RunTime.Zap();
}
    
TEST(TestCjmpAndSupportInstrs)
{
    std::cout << "Start of Micro Instructions tests" << std::endl;

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestCjmpInternal(onTester);

    } //  if (SetupEntryObject()
    ev_RunTime.Zap();
}

TEST(TestJmpInstr)
{

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestJmps(onTester);

    } //  if (SetupEntryObject()
    ev_RunTime.Zap();
}


TEST(TestLoopInstrs)
{

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestLoops(onTester);

    } //  if (SetupEntryObject()
    ev_RunTime.Zap();
}

TEST(TestSubroutines)
{

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestSubrs(onTester);

    } //  if (SetupEntryObject()
    ev_RunTime.Zap();
}

TEST(TestMiscInstr)
{

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestMiscInstrs(onTester);

    } //  if (SetupEntryObject()
    ev_RunTime.Zap();
}



TEST(TestModeInstrs)
{

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestModes(onTester);

    } //  if (SetupEntryObject()
    ev_RunTime.Zap();
}

TEST(TestFlagInstrs)
{

    bool onTester = evc_RunTime::ConnectedToTester();

    if (SetupEntryObject("SubFlow_OnStart_0_0__0")) {

        SetupEntryObject("ACMask");
        SetupEntryObject("DCMask");
        SetupEntryObject("pwt_levels1");
        SetupEntryObject("DigSetup");

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	TestFlags(onTester);

    } //  if (SetupEntryObject()
    ev_RunTime.Zap();
}







