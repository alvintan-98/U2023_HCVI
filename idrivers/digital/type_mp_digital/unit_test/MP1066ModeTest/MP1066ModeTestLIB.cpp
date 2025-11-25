////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013-2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      MPBurstTestLIB.cpp
//
// Description:
//      Hardware unit test for testing MPT PatternBurst operation based on Dmd PatternBurst.
//
//      MP Sequencer Micro Instruction coverage by different Th PatternBursts.
//           RPT:                         Th1,Th2, Th3, Th4, Th5, Th12, Th13, Th14, Th16
//           LOOP_CPU, ENDLOOP_CPU :                    Th8, Th11
//           SETFLAG(F1), COND F1, CJMP LoopStart1:     Th9
//           SETFLAG(F2), COND F2, CJMP LoopStart2:     Th9
//           SETFLAG(F3), COND F3, CJMP LoopStart3:     Th9
//           SETFLAG(F1), COND F1, CJMP LoopStart1:     Th9
//           RPT_CPU                                    Th10
//           CLOOPA n, CENDLOOPA F1, SETFLAG(F2)        Th13,TH14,TH15
//           CLOOPB n, CENDLOOPB F2, SETFLAG(F3)        Th13,TH14,TH15
//           STOP_IDLE                                  Th17
//           STOP_FAIL                                  Th18
//           SSTOP_KA                                   Th19
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "UtlDatalogMethod.h" // for GetDatalogEnable

//#include <CSCRM_ResMap.h>
#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "config/phx_mp1/MP1Globals.h"

#define TEST_BURST                                                      1
#define TEST_FAIL_LOG                                                   1
#define TEST_FLAGS                                                      1
#define TEST_DATALOG                                                    1
#define TEST_CONDLOOP                                                   1
#define TEST_KEEPALIVE                                                  1
#define TEST_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST                     1
#define TEST_WALKING_FAIL                                               1
#define TEST_NONCONTIGUOUSBURST_KEEPALIVE_NO_SHORT_SEGMENTS             1
#define TEST_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS           1
#define TEST_TC_OFF_TC_ON                                               1
#define TEST_COMPARE_MODE                                               1
#define TEST_DSP_CAPTURE                                                1
#define TEST_PERIOD_WALK                                                1

#define DUMP_DATALOG_STRUCTS            1

static int period_walk_start_step = -1;
static int period_walk_stop_step = -1;

// *****************************************************************************

static unsigned int hut_debug_code = 1;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; PHXTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in PHXTestBurst
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in PHXTestFailLog
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in PHXTestFlags
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in PHXTestDataLog

namespace {
    const int32 Pat0CycleCount = 64;
    const int32 Th1CycleCount  = 272; // 8*31 + 8*3
    const int32 Pat1CycleCount = 560; // 8*31 + 8*3 + 8*36
    const int32 Pat1Pat11CycleCount = 312; // 8*3 + 8*36
    const int32 Th2CycleCount = 30000000;
    const int32 Pat2CycleCount = 32001640;
    const int32 Th3CycleCount  = 368; // 8*7 + 8*39
    const int32 Pat3CycleCount  = 368; // 8*7 + 8*39
    const int32 Pat3StopOnFailCycleCount = 32;
    const int32 Pat3aCycleCount = 80048;
    const int32 Th4CycleCount  = 368; // 8*7 + 8*39
    const int32 Th5CycleCount  = Pat2CycleCount;

    const int32 stopOnFailOverrun = 16;
}
// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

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
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // PHX only
    }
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

//----------------------------------------------------------------------------
bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

//----------------------------------------------------------------------------
// Remove this method after SPR154784 has been resolved
bool IsDataLogOn()
{
    bool is_on = false, is_fail = false;
    UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
    return is_on;
}

//----------------------------------------------------------------------------
DIGITAL_COLLECT_MODE GetDigitalCollectMode(DIGITAL_COLLECT_MODE datalogOffCollectMode)
{
    bool is_on = false, is_fail = false;
    UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
    if(is_fail) 
        return DIGITAL_COLLECT_MODE::DIGITAL_COLLECT_PIN_FAILS;
    else if(is_on)
        return DIGITAL_COLLECT_MODE::DIGITAL_COLLECT_ALL_PINS;
    else
        return datalogOffCollectMode;
}

//----------------------------------------------------------------------------
void Breakpoint(const char* BPName, unsigned int hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}


//----------------------------------------------------------------------------
static void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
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

//----------------------------------------------------------------------------
static void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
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

//----------------------------------------------------------------------------
int32 getTotalCycleCount(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());

    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB;
    int32 val = reg.read(regAddr) * 8;

    return val;
}

//----------------------------------------------------------------------------
int getPinIndex(const PinML& pinList, const StringS& pinName)
{
    int numPins = pinList.GetNumPins();
    for (int i = 0; i < numPins; i++) {
        if (pinList[i].GetName() == pinName)
            return i;
    } 
    return -1;
}

// ***************************************************************************** *************************

static StringS burstName("");

static TMResultM DoTestPattern()
{
    return DIGITAL.TestPattern(burstName, true, TM_PASS); 
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
TEST(PHXTestBurstInit)
{
    // This must be the second test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");

    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << endl;
    }

    OpVar op_var = OpVar::Find("PeriodWalkStartStep");
    if (op_var.Valid()) {
	const Expression expr = op_var.GetContent();
	period_walk_start_step = (expr.GetValue()).GetIntS();
    }

    op_var = OpVar::Find("PeriodWalkStopStep");
    if (op_var.Valid()) {
	const Expression expr = op_var.GetContent();
	period_walk_stop_step = (expr.GetValue()).GetIntS();
    }
}

TEST(SetGlobalDebugEnvironment)
{
    DisplayEvents("Dump PHX Hardware Events");
}

TEST(RunFocusCal)
{
    cout << "----------------------------------------------------" << endl;
    cout << "  Running Focus Calibration                         " << endl;
    cout << "----------------------------------------------------" << endl;

    PinML TestPins("AllPins");
    StringS CalibrationFile ("MP1066ModeTestsHUT");
    BoolS LoadFromFile (false);
    TMResultM resultM = DIGITAL.CalibrateFixture(TestPins, CalibrationFile, LoadFromFile);
    CHECK(resultM == TM_PASS);
}

//----------------------------------------------------------------------------

#if TEST_BURST

TEST(PHXTestBurst)
{
    cout << endl << "Start of PHX Burst tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        TMResultM resultM;

        cout << "--------------------------------------"  << endl;
        cout << "  Performing Basic/Contact Test(Th0)" << endl;
        cout << "--------------------------------------"  << endl;

        burstName = "Th0";
        resultM = DIGITAL.TestPattern(StringS("Th0"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat0CycleCount);
            if (cycleCount != Pat0CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat0CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Th1)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1.Pat11)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1.Pat11"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat1Pat11CycleCount);
            if (cycleCount != Pat1Pat11CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat1Pat11CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1.Pat11)\n"));

        cout << "-------------------------------------------------------------"  << endl;
        cout << "  Performing TestPattern(Th2) with PatternRow & StopOnCount"    << endl;
        cout << "-------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Th2"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th2CycleCount);
            if (cycleCount != Th2CycleCount) {
                cout << "Long burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th2)\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat2)" << endl;
        cout << "-------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat2"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat2CycleCount);
            if (cycleCount != Pat2CycleCount) {
                cout << "Long burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat2)\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with errors"   << endl;
        cout << "-------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th3"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3) with errors\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat3) with errors"  << endl;
        cout << "-------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat3"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat3) with errors\n"));

        cout  << "-------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Th5) with PatternRow 1"   << endl;
        cout  << "-------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th5"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th5CycleCount);
            if (cycleCount != Th5CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th5CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th5) with PatternRow 1)\n"));

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th1)"   << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th1)\n"));

        cout << "----------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th2) with PatternRow & StopOnCount"   << endl;
        cout << "----------------------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th2"));
        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th2CycleCount);
            if (cycleCount != Th2CycleCount) {
                cout << "Long burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th2) with PatternRow & StopOnCount\n"));

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat1)"  << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1)\n"));

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th3)"   << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th3"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th3)\n"));

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat3)"  << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Pat3"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat3)\n"));

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), ReadPatternStatus()"   << endl;
        cout << "-----------------------------------------------------" << endl;

        unsigned int poll_cnt = 1;
        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        while (status == DIGITAL_PATTERN_RUNNING) {
            poll_cnt++;
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        }
        // cout << "After StartPattern, number of times status polled before idle = " << poll_cnt << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th2CycleCount);
            if (cycleCount != Th2CycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2), ReadPatternStatus()\n"));

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th2CycleCount);
            if (cycleCount != Th2CycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2), WaitForPattern()\n"));

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPatternResult()"   << endl;
        cout << "--------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th2CycleCount);
            if (cycleCount != Th2CycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2), WaitForPatternResult()\n"));

        cout << "-------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), Abort Pattern()"   << endl;
        cout << "-------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount <= Th2CycleCount);
            if (cycleCount > Th2CycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected <= " << Th2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2), Abort Pattern()\n"));

        cout << "------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th4) with IgnoreCount"   << endl;
        cout << "------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th4"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th4CycleCount);
            if (cycleCount != Th4CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th4CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th4) with IgnoreCount\n"));

        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3, IgnoreCount)"   << endl;
        cout << "--------------------------------------------" << endl;

        int ignoreCount = 40; // failed at 32,33
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(ignoreCount), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3, IgnoreCount)\n"));


        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat3, IgnoreCount)"  << endl;
        cout << "--------------------------------------------" << endl;

        ignoreCount = 40;
        resultM = DIGITAL.TestPattern(StringS("Pat3"), DigitalBurstModes(ignoreCount), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat3, IgnoreCount)\n"));

        //  ** BYPASSED due to SPR 154659
        // cout << "-------------------------------------------" << endl;
        // cout << "  Performing TestPattern(Th3, StopOnFail)"   << endl;
        // cout << "-------------------------------------------" << endl;
        //
        // ignoreCount = 32;
        // resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
        //         DIGITAL_EXEC_STOP_ON_FAIL, ignoreCount), true, TM_FAIL);
        // DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
        //         resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        //
        // CHECK(resultM == TM_FAIL);
        // if (resultM != TM_FAIL) {
        //     for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        //         cout << "Site " << *siteItr << " Pass/Fail status = "
        //                 << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
        //                         : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
        //                                 : "TM_TIMEOUT"))
        //                 << ".  Expected = TM_FAIL" << endl;
        //     }
        // }
        // if (IsOnTester()) {
        //     int32 cycleCount = getTotalCycleCount(pins);
        //     int32 minCount = 40;
        //     int32 maxCount = minCount + stopOnFailOverrun;
        //     CHECK(cycleCount >= minCount && cycleCount <= maxCount);
        //     if (cycleCount < minCount || cycleCount > maxCount) {
        //         cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
        //         cout << ".  Expected: " << minCount << " <= count <= " << maxCount << endl;
        //     }
        // }
        //
        // if (RunTime.BreakpointActive("AfterBurst"))
        //     RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3, StopOnFail)\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3, IgnoreCount)" << endl;
        cout << "-------------------------------------------" << endl;

        ignoreCount = 40;
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(ignoreCount), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3, IgnoreCount)\n"));

        //  ** BYPASSED due to SPR 154659
        // cout << "-------------------------------------------" << endl;
        // cout << "  Performing TestPattern(Pat3, StopOnFail)"  << endl;
        // cout << "-------------------------------------------" << endl;
        //
        // ignoreCount = 0;
        // resultM = DIGITAL.TestPattern(StringS("Pat3"), DigitalBurstModes(
        //         DIGITAL_EXEC_STOP_ON_FAIL, ignoreCount), true, TM_FAIL);
        // DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
        //         resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        //
        // CHECK(resultM == TM_FAIL);
        // if (resultM != TM_FAIL) {
        //     for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        //         cout << "Site " << *siteItr << " Pass/Fail status = "
        //                 << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
        //                         : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
        //                                 : "TM_TIMEOUT"))
        //                 << ".  Expected = TM_FAIL" << endl;
        //     }
        // }
        // if (IsOnTester()) {
        //     int32 cycleCount = getTotalCycleCount(pins);
        //     int32 minCount = Pat3StopOnFailCycleCount;
        //     int32 maxCount = minCount + stopOnFailOverrun;
        //     CHECK(cycleCount >= minCount && cycleCount <= maxCount);
        //     if (cycleCount < minCount || cycleCount > maxCount) {
        //         cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
        //         cout << ".  Expected: " << minCount << " <= count <= " << maxCount << endl;
        //     }
        // }
        //
        // if (RunTime.BreakpointActive("AfterBurst"))
        //     RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat3, StopOnFail)\n"));

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3, IgnoreCount)"   << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(ignoreCount), true);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3, IgnoreCount)\n"));

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3, IgnoreCount+1)"  << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Pat3"), DigitalBurstModes(ignoreCount), true);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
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
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Pat3CycleCount);
            if (cycleCount != Pat3CycleCount) {
                cout << "Failing burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat3, IgnoreCount+1)\n"));

// ** BYPASSED due to SPR 154659
//         cout << "-------------------------------------------------------------"  << endl;
//         cout << "  Performing StartPattern(Th3, StopOnFail) with IgnoreCount+1"  << endl;
//         cout << "-------------------------------------------------------------"  << endl;
//
//         ignoreCount = 32;
//         DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
//                 DIGITAL_EXEC_STOP_ON_FAIL, ignoreCount), true);
//         resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
//         DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
//             resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
//         CHECK(resultM == TM_FAIL);
//         if (resultM != TM_FAIL) {
//             for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
//                 cout << "Site " << *siteItr << " Pass/Fail status = "
//                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
//                                 : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
//                                         : "TM_TIMEOUT"))
//                         << ".  Expected = TM_FAIL" << endl;
//             }
//         }
//         if (IsOnTester()) {
//             int32 cycleCount = getTotalCycleCount(pins);
//             int32 minCount = 40;
//             int32 maxCount = minCount + stopOnFailOverrun;
//             CHECK(cycleCount >= minCount && cycleCount <= maxCount);
//             if (cycleCount < minCount || cycleCount > maxCount) {
//                 cout << "Failing burst (StartPattern, StopOnFail+1) cycle count = " << cycleCount;
//                 cout << ".  Expected: " << minCount << " <= count <= " << maxCount << endl;
//             }
//         }
//
//         if (RunTime.BreakpointActive("AfterBurst"))
//             RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3, StopOnFail) with IgnoreCount+1)\n"));
//
//         cout << "-------------------------------------------------------------" << endl;
//         cout << "  Performing StartPattern(Th3, StopOnFail) with IgnoreCount" << endl;
//         cout << "-------------------------------------------------------------" << endl;
//
//         ignoreCount = 40;
//         DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
//                 DIGITAL_EXEC_STOP_ON_FAIL, ignoreCount), true);
//         resultM = DIGITAL.WaitForPatternResult(TM_PASS);
//         DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
//             resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
//         CHECK(resultM == TM_PASS);
//         if (resultM != TM_PASS) {
//             for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
//                 cout << "Site " << *siteItr << " Pass/Fail status = "
//                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
//                                 : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
//                                         : "TM_TIMEOUT"))
//                         << ".  Expected = TM_PASS" << endl;
//             }
//         }
//         if (IsOnTester()) {
//             int32 cycleCount = getTotalCycleCount(pins);
//             CHECK(cycleCount == Th3CycleCount);
//             if (cycleCount != Th3CycleCount) {
//                 cout
//                         << "Failing burst (StartPattern, StopOnFail) cycle count = "
//                         << cycleCount;
//                 cout << ".  Expected = " << Th3CycleCount << endl;
//             }
//         }
//
//         if (RunTime.BreakpointActive("AfterBurst"))
//             RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3, StopOnFail) with IgnoreCount)\n"));
//
//         cout << "-----------------------------------------------------------"  << endl;
//         cout << "  Performing StartPattern(Pat3, StopOnFail) with IgnoreCount" << endl;
//         cout << "-----------------------------------------------------------"  << endl;
//
//         ignoreCount = 32;
//         DIGITAL.StartPattern(StringS("Pat3"), DigitalBurstModes(
//                 DIGITAL_EXEC_STOP_ON_FAIL, ignoreCount), true);
//         resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
//         DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
//             resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
//         CHECK(resultM == TM_FAIL);
//         if (resultM != TM_FAIL) {
//             for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
//                 cout << "Site " << *siteItr << " Pass/Fail status = "
//                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
//                                 : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
//                                         : "TM_TIMEOUT"))
//                         << ".  Expected = TM_FAIL" << endl;
//             }
//         }
//         if (IsOnTester()) {
//             int32 cycleCount = getTotalCycleCount(pins);
//             int32 minCount = 40;
//             int32 maxCount = minCount + stopOnFailOverrun;
//             CHECK(cycleCount >= minCount && cycleCount <= maxCount);
//             if (cycleCount < minCount || cycleCount > maxCount) {
//                 cout << "Failing burst (StartPattern) cycle count = " << cycleCount;
//                 cout << ".  Expected: " << minCount << " <= count <= " << maxCount << endl;
//             }
//         }
//
//         if (RunTime.BreakpointActive("AfterBurst"))
//             RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat3, StopOnFail) with IgnoreCount)\n"));
    }
    cout << endl << "End of PHX Burst tests" << endl;
}

#endif

#if TEST_FAIL_LOG

TEST(PHXTestFailLog)
{
    cout << endl << "Start of PHX Fail Log tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        StringS Burst_Th1 = "Th1"; // "regular" pattern, no failures
        StringS Burst_Th2 = "Th2"; // long, low-speed pattern
        StringS Burst_Th3 = "Th3"; // pattern with failures (half-way-thru)
        StringS Burst_Th4 = "Th4"; // pattern with failures and ignoreCount to ignore them all

        PinML pins("AllPins");
        PinML logPins("PG_A_SE");

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(2);

        DigitalPackedFailsStruct cycleData;
        TMResultM resultM;

        // can only be run on the tester because it depends on specific hardware behavior
        if (IsSim()) {
            cout << endl << "Simulation: Skipping PHX Fail Log Loop tests" << endl;
        } else {

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th1)  " << endl;
            cout << "-------------------------------------" << endl;

            // check CaptureFailCycles with pack-by-cycle format
            int startCycle = 1;
            int maxCycles = 1000;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);
            }
            if (IsBreakpointSet("After CaptureFailCycles(Th1) - Dumping Fail Data Packed by Cycles:", 0x00000100)) {
                cout << "After CaptureFailCycles(Th1) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureFailCycles(Th1) - Dumping Fail Data Packed by Cycles:", 0x00000100);
            }

            // check CaptureFailCycles with pack-by-pins format
            startCycle = 1;
            maxCycles = 1000;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);
            }
            if (IsBreakpointSet("CaptureFailCycles(Th1) - Dumping Fail Data Packed by Pins:", 0x00000100)) {
                cout << "CaptureFailCycles(Th1) - Dumping Fail Data Packed by Pins:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("CaptureFailCycles(Th1) - Dumping Fail Data Packed by Pins:", 0x00000100);
            }

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1)  " << endl;
            cout << "------------------------------------" << endl;

            // check CaptureAllCycles with pack-by-cycle format
            startCycle = 1;
            maxCycles = 1000;
            int expCycCnt = Th1CycleCount - (startCycle - 1);
            expCycCnt = maxCycles > expCycCnt ? expCycCnt : maxCycles;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expCycCnt, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // expect: 62 pins / 32 + (remainder != 0)
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Cycles:", 0x00000100)) {
                cout << "After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Cycles:", 0x00000100);
            }

            // check CaptureAllCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expCycCnt, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(9, cycleData.DataWordSize[*siteItr]); // expect: Th1CycleCount:272 / 32 + (remainder != 0)
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Pins:", 0x00000100)) {
                cout << "After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Pins:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Pins:", 0x00000100);
            }

            cout << "---------------------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) with MaxCycles=1  " << endl;
            cout << "---------------------------------------------------" << endl;

            // check captureAllCycles with maxCycles = 1
            startCycle = 1;
            maxCycles = 1;
            expCycCnt = Th1CycleCount - (startCycle - 1);
            expCycCnt = maxCycles > expCycCnt ? expCycCnt : maxCycles;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expCycCnt, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // 62 pins / 32 + (remainder != 0)
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) with MaxCycles=1 - Dumping All Cycle Data Packed by Cycles:", 0x00000100)) {
                cout << "After CaptureAllCycles(Th1) with MaxCycles=1 - Dumping All Cycle Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureAllCycles(Th1) with MaxCycles=1 - Dumping All Cycle Data Packed by Cycles:", 0x00000100);
            }

            cout << "-------------------------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) with StartCycle=25  " << endl;
            cout << "-------------------------------------------------------" << endl;

            // check captureAllCycles with startCycle = 24 + 1 (multiple of 8 plus 1)
            startCycle = 25;
            maxCycles = 1000;
            expCycCnt = Th1CycleCount - (startCycle - 1);
            expCycCnt = maxCycles > expCycCnt ? expCycCnt : maxCycles;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expCycCnt, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // expect: 62 pins / 32 + (remainder != 0)
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) with StartCycle=25 - Dumping All Cycle Data Packed by Cycles:", 0x00000100)) {
                cout << "After CaptureAllCycles(Th1) with StartCycle=25 - Dumping All Cycle Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureAllCycles(Th1) with StartCycle=25 - Dumping All Cycle Data Packed by Cycles:", 0x00000100);
            }

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3)  " << endl;
            cout << "-------------------------------------" << endl;

            // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // expect: 62 pins / 32 + (remainder != 0)
                CHECK_EQUAL(32, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(33, cycleData.FailCycles[*siteItr][1]);
                CHECK_EQUAL(0x00020000, cycleData.Data[*siteItr][0]); //cycle32    14th pin failed (counting pins from 0)
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle32
                CHECK_EQUAL(0x00028000, cycleData.Data[*siteItr][2]); //cycle33    14th, 16th both pins failed
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle33
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                cout << "CaptureFailCycles(Th3) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }

            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_PINS, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
                CHECK_EQUAL(32, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(33, cycleData.FailCycles[*siteItr][1]);
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][0]);// pin0
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]);// pin1
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][13]);// pin13
                CHECK_EQUAL(0xC0000000, cycleData.Data[*siteItr][14]);// pin14: failed both logged cycles
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][15]);// pin15
                CHECK_EQUAL(0x40000000, cycleData.Data[*siteItr][16]);// pin16:  failed 2nd  logged cycle
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][17]);// pin17
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                cout << "After CaptureFailCycles(Th3) - Dumping Fail Data Packed by Pins:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }

            cout << "----------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with MaxFail=1  " << endl;
            cout << "----------------------------------------------------" << endl;

            // check captureFailCycles with maxFail limit = 1
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, 1);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // 62 pins/32 + (remainder != 0)
                CHECK_EQUAL(32 , cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(0x00020000, cycleData.Data[*siteItr][0]); //cycle32    14th pin failed (counting pins from 0)
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle32
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                cout << "After CaptureFailCycles(Th3) with MaxFail=1 - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }

            cout << "--------------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with StartCycle=33  " << endl;
            cout << "--------------------------------------------------------" << endl;

            // check captureFailCycles with startCycle = 33
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 33, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // expect: 62 pins / 32 + (remainder != 0)
                CHECK_EQUAL(33, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(0x00028000, cycleData.Data[*siteItr][0]); //cycle33    14th, 16th both pins failed
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle33
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                cout << "After CaptureFailCycles(Th3) with StartCycle=33 - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3)  " << endl;
            cout << "------------------------------------" << endl;

            // check captureAllCycles with pack-by-cycles format
            startCycle = 1;
            maxCycles = 1000;
            expCycCnt = Th3CycleCount - (startCycle - 1);
            expCycCnt = maxCycles > expCycCnt ? expCycCnt : maxCycles;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expCycCnt, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // 62 pins / 32 + (remainder != 0)
            }
            if (IsBreakpointSet("CaptureAllCycles(Th3)", 0x00000100)) {
                cout << "After CaptureAllCycles(Th3) - Dumping Data Packed by Cycles:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureAllCycles(Th3)", 0x00000100);
            }

            // check captureAllCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(expCycCnt, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(12, cycleData.DataWordSize[*siteItr]); // Th3CycleCount:360 / 32 + (remainder != 0)
            }
            if (IsBreakpointSet("CaptureAllCycles(Th3)", 0x00000100)) {
                cout << "After CaptureAllCycles(Th3) - Dumping Data Packed by Pins:" << endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("CaptureAllCycles(Th3)", 0x00000100);
            }

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th4)  " << endl;
            cout << "-------------------------------------" << endl;

            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th4, 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);
            }
            if (IsBreakpointSet("CaptureFailCycles(Th4)", 0x00000100)) {
                cout << "After CaptureFailCycles(Th4) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(Th4)", 0x00000100);
            }
            if (RunTime.BreakpointActive("AfterCaptureFailCycles"))
                RunTime.Breakpoint("AfterCaptureFailCycles", StringS("After CaptureFailCycles(Th4, IgnoreCount=40)\n"));
        }
    }
    cout << endl << "End of PHX Fail Log tests" << endl;
}

#endif

#if TEST_FLAGS
TEST(PHXTestFlags)
{
    cout << endl << "Start of PHX Flags tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        UnsignedM count;
        UnsignedM1D counts;
        SiteIter siteItr = ActiveSites.Begin();
        flags = true;
        flags[*siteItr] = false;

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing SetFlag / ReadFlag / WaitForFlag"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.SetTimeout(0.001);

        // check CPU flag
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);

        // check F1 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);

        // check F2 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);

        // check F3 flag
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
        CHECK(flags == true);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, true);
        CHECK(flags == true);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
		if (IsOnTester()) CHECK(status == true);
		else CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == false);

        // restore original values so test can be run repeatedly
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
        if (IsOnTester()) CHECK(status == false);

        DIGITAL.SetTimeout(2);

        // check Read of per-site global FLAG_FAIL
        DIGITAL.ExecutePattern(StringS("Th3"));

        DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, flags, true);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(true, flags[*siteItr]);
        }

        if (IsOnTester()) {
            // Can not test per Pin FailFlag in simulator
            // check Read of per-pin FLAG_FAIL
            BoolM1D pinFailFlags;
            DIGITAL.ReadFlag(pins, DIGITAL_FLAG_FAIL, pinFailFlags, true);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(false, pinFailFlags[*siteItr][0]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][1]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][10]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][11]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][12]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][13]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][14]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][15]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][16]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][17]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][18]);
            }
        }

        if (IsSim()) {
            // only execute this on simulator for gcov coverage; there are no CHECKs in this section
            UnsignedM cycles;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, UTL_VOID);

            UnsignedM1D pinFailCounts(pins.GetNumPins(), UnsignedM(1));
            DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCounts, UTL_VOID);

            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, UTL_VOID);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, UTL_VOID);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, UTL_VOID);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, UTL_VOID);
            DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, flags, UTL_VOID);

            BoolM1D pinFailFlags;
            DIGITAL.ReadFlag(pins, DIGITAL_FLAG_FAIL, pinFailFlags, UTL_VOID);
        }

        // check Read of per-site CYCLE_COUNTER
        UnsignedM cycles;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, Th3CycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(Th3CycleCount, cycles[*siteItr]);
        }

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, 0);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(0, cycles[*siteItr]);
        }

        if (IsOnTester()) {
            // Can not test per pin Fail Count in simulator
            // check Read of per-pin fail counts
            UnsignedM1D pinFailCounts(pins.GetNumPins(), UnsignedM(1));
            DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCounts, UnsignedM(1));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, pinFailCounts[*siteItr][0]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][1]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][10]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][11]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][12]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][13]);
                CHECK_EQUAL(2, pinFailCounts[*siteItr][14]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][15]);
                CHECK_EQUAL(1, pinFailCounts[*siteItr][16]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][17]);
                CHECK_EQUAL(0, pinFailCounts[*siteItr][18]);
            }
        }

        Breakpoint("After ExecutePattern(Th3)", 0x00010000);

        DIGITAL.SetTimeout(1);

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th8) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th8"), true);
        TMResultM results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th8) with Loop on CPU flag"   << endl;
        cout << "--------------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th8"));
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th8) with Loop on CPU flag"   << endl;
        cout << "-----------------------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("Th8"), true, TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th9) with Loop on F1/F2/F3 flags"   << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th9"), true);

        // wait for F1 to be set, then clear it and wait for F1 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F1, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F1, false)\n");

        // wait for F2 to be set, then clear it and wait for F2 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F2, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F2, false)\n");

        // wait for F3 to be set, then clear it and wait for F3 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F3, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F3, false)\n");

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        cout << "---------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th10) with Repeat on CPU flag"   << endl;
        cout << "---------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th10"), true);
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(results == TM_NOTEST);
        if (results != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, false)\n");

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
    }
    cout << endl << "End of PHX Flags tests" << endl;
}

#endif

#if TEST_DATALOG

TEST(PHXTestDataLog)
{
    // can only be run on the tester because it depends on logging specific errors
    if (IsSim()) {
        cout << endl << "Simulation: Skipping PHX Data Log tests" << endl;
        return;
    }

    cout << endl << "Start of PHX Data Log tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    const int maxFails = 10;
    const bool enableDlog = true;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

        cout << "--------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
        cout << "--------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        burstName = "Th3";
        TMResultM resultM = DIGITAL.TestPattern(burstName,
                DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternInfo.Count[*siteItr][0] == 32);
                CHECK(patternInfo.Count[*siteItr][1] == 33);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 3);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 4);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                //CHECK(patternInfo.SourceLine[*siteItr][0] == 71);  DR1
                //CHECK(patternInfo.SourceLine[*siteItr][1] == 73);  DR1
                CHECK(patternInfo.SourceLine[*siteItr][0] == 28);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 29);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN\n"));

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS"   << endl;
        cout << "----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        burstName = "Th3";
        resultM = DIGITAL.TestPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS\n"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS"   << endl;
        cout << "---------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
        burstName = "Th3";
        resultM = DIGITAL.TestPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_ALL_PINS);

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);

                CHECK_EQUAL("..............F.........................", patternPinInfo.DatalogChar[*siteItr][0]);
                CHECK_EQUAL("..............F.F.......................", patternPinInfo.DatalogChar[*siteItr][1]);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS\n"));

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th3) without Datalog"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th3"));

        // check datalog results are empty for ExecutePattern()
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
        if (numPatInfoRecs != 0)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

        patternInfo = DIGITAL.GetPatternInfo();

        CHECK(patternInfo.NumRecords == 0);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Count == UTL_VOID);

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
        cout << "---------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        burstName = "Th3";
        DIGITAL.StartPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();

        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternInfo.Count[*siteItr][0] == 32);
                CHECK(patternInfo.Count[*siteItr][1] == 33);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 3);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 4);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                //CHECK(patternInfo.SourceLine[*siteItr][0] == 71);  DR1
                //CHECK(patternInfo.SourceLine[*siteItr][1] == 73);  DR1
                CHECK(patternInfo.SourceLine[*siteItr][0] == 28);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 29);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN\n"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS"   << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        burstName = "Th3";
        DIGITAL.StartPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);

                if(!IsDataLogOn()) { // Remove this bypass after SPR154784 has been resolved
                    CHECK_EQUAL("..............F.........................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL("..............F.F.......................", patternPinInfo.DatalogChar[*siteItr][1]);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS\n"));

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS"   << endl;
        cout << "----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
        burstName = "Th3";
        DIGITAL.StartPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_ALL_PINS);

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);

                CHECK_EQUAL("..............F.........................", patternPinInfo.DatalogChar[*siteItr][0]);
                CHECK_EQUAL("..............F.F.......................", patternPinInfo.DatalogChar[*siteItr][1]);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS\n"));

        cout << "-----------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th12) on long burst with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
        cout << "-----------------------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        burstName = "Th12";
        resultM = DIGITAL.TestPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();

        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th12");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }
            else {

                CHECK(patternInfo.Count[*siteItr][0] == 800048);
                CHECK(patternInfo.Count[*siteItr][1] == 800049);
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 6);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 7);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat9");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat9");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 29);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 30);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th12) on long burst with Datalog DIGITAL_COLLECT_PATTERN\n"));

        cout << "-------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th11) with Loop on CPU flag and delayed fail datalog"   << endl;
        cout << "-------------------------------------------------------------------------------" << endl;

        burstName = "Th11";
        resultM = DIGITAL.TestPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
        if (numPatInfoRecs != 0)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

        // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.NumRecords == 0);

        CHECK(patternInfo.Burst == UTL_VOID);
        CHECK(patternInfo.Setup == UTL_VOID);
        CHECK(patternInfo.BurstName == UTL_VOID);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Count == UTL_VOID);
        CHECK(patternInfo.VecOffset == UTL_VOID);
        CHECK(patternInfo.SourceFile == UTL_VOID);
        CHECK(patternInfo.SourceLine == UTL_VOID);
        CHECK(patternInfo.ScanRegister == UTL_VOID);
        CHECK(patternInfo.ScanBit == UTL_VOID);

        // check that datalog pin results are empty because of early exit due to "Loop on CPU flag"
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.Pins == UTL_VOID);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        // wait for pattern to complete, which should also perform delayed datalogging
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        // check that datalog results contain two fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th11");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            } else {
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 5);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 6);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat8");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat8");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 28);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 29);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        // check that datalog pin results contain two fail records
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternPinInfo.NumRecords[*siteItr] != 2) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            } else {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 20);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);
                
                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][24] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][25] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][26] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][27] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][28] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][29] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][30] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][31] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][32] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][33] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][34] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][35] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][36] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][37] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][38] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][39] == false);

                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][24] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][26] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][28] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][30] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][32] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][33] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][34] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][35] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][36] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][37] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][38] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][39] == false);

                if(!IsDataLogOn()) { // Remove this bypass after SPR154784 has been resolved
                    StringS str;
                    patternPinInfo.StuffPassFailString(str, *siteItr, 0, '.', 'F');
                    //           0         10        20        30        
                    CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF", str);
                    CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF", patternPinInfo.DatalogChar[0]);
                    patternPinInfo.StuffPassFailString(str, *siteItr, 1, '.', 'F');
                    //           0         10        20        30        
                    CHECK_EQUAL("...................F...................F", str);
                    CHECK_EQUAL("...................F...................F", patternPinInfo.DatalogChar[1]);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th11) with Loop on CPU flag and delayed fail datalog\n"));

        cout << "-------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th8) with Loop on CPU flag and delayed pass datalog"    << endl;
        cout << "-------------------------------------------------------------------------------" << endl;

        burstName = "Th8";
        resultM = DIGITAL.TestPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
        if (numPatInfoRecs != 0)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

        // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.NumRecords == 0);

        CHECK(patternInfo.Burst == UTL_VOID);
        CHECK(patternInfo.Setup == UTL_VOID);
        CHECK(patternInfo.BurstName == UTL_VOID);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Count == UTL_VOID);
        CHECK(patternInfo.VecOffset == UTL_VOID);
        CHECK(patternInfo.SourceFile == UTL_VOID);
        CHECK(patternInfo.SourceLine == UTL_VOID);
        CHECK(patternInfo.ScanRegister == UTL_VOID);
        CHECK(patternInfo.ScanBit == UTL_VOID);

        // check that datalog pin results are empty because of early exit due to "Loop on CPU flag"
        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.Pins == UTL_VOID);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        // wait for pattern to complete, which should also perform delayed datalogging
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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

        // check that datalog results contain one pass record
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;

        // check that datalog pattern results contain one pass record
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th8");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_PASS);
            CHECK(patternInfo.NumRecords[*siteItr] == 1);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 6);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat5");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 32);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
            }
        }

        // check that datalog pin results contain one pass record
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
            if (patternPinInfo.NumRecords[*siteItr] != 1) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 0);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th8) with Loop on CPU flag and delayed pass datalog\n"));

        cout << "--------------------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th11) with Loop on CPU flag and delayed fail datalog"   << endl;
        cout << "--------------------------------------------------------------------------------" << endl;

        burstName = "Th11";
        DIGITAL.StartPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
        if (numPatInfoRecs != 0)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

        // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.NumRecords == 0);

        CHECK(patternInfo.Burst == UTL_VOID);
        CHECK(patternInfo.Setup == UTL_VOID);
        CHECK(patternInfo.BurstName == UTL_VOID);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Count == UTL_VOID);
        CHECK(patternInfo.VecOffset == UTL_VOID);
        CHECK(patternInfo.SourceFile == UTL_VOID);
        CHECK(patternInfo.SourceLine == UTL_VOID);
        CHECK(patternInfo.ScanRegister == UTL_VOID);
        CHECK(patternInfo.ScanBit == UTL_VOID);

        // check that datalog pin results are empty because of early exit due to "Loop on CPU flag"
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.Pins == UTL_VOID);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        // wait for pattern to complete, which should also perform delayed datalogging
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }

        // check that datalog results contain two fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th11");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            } else {
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 5);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 6);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat8");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat8");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 28);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 29);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        // check that datalog pin results contain two fail records
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternPinInfo.NumRecords[*siteItr] != 2) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            } else {
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 20);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                
                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][20] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][21] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][22] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][23] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][24] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][25] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][26] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][27] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][28] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][29] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][30] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][31] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][32] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][33] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][34] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][35] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][36] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][37] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][38] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][39] == false);

                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][8] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][9] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][20] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][21] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][22] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][23] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][24] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][26] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][28] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][30] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][32] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][33] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][34] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][35] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][36] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][37] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][38] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][39] == false);

                if(!IsDataLogOn()) { // Remove this bypass after SPR154784 has been resolved
                    StringS str;
                    patternPinInfo.StuffPassFailString(str, *siteItr, 0, '.', 'F');
                    //           0         10        20        30        
                    CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF", str);
                    CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF", patternPinInfo.DatalogChar[0]);
                    patternPinInfo.StuffPassFailString(str, *siteItr, 1, '.', 'F');
                    //           0         10        20        30        
                    CHECK_EQUAL("...................F...................F", str);
                    CHECK_EQUAL("...................F...................F", patternPinInfo.DatalogChar[1]);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th11) with Loop on CPU flag and delayed fail datalog\n"));

        cout << "--------------------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th8) with Loop on CPU flag and delayed pass datalog"    << endl;
        cout << "--------------------------------------------------------------------------------" << endl;

        burstName = "Th8";
        DIGITAL.StartPattern(burstName,
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }

        // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
        if (numPatInfoRecs != 0)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

        // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.NumRecords == 0);
        CHECK(patternInfo.Burst == UTL_VOID);
        CHECK(patternInfo.Setup == UTL_VOID);
        CHECK(patternInfo.BurstName == UTL_VOID);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Count == UTL_VOID);
        CHECK(patternInfo.VecOffset == UTL_VOID);
        CHECK(patternInfo.SourceFile == UTL_VOID);
        CHECK(patternInfo.SourceLine == UTL_VOID);
        CHECK(patternInfo.ScanRegister == UTL_VOID);
        CHECK(patternInfo.ScanBit == UTL_VOID);

        // check that datalog pin results are empty because of early exit due to "Loop on CPU flag"
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.Pins == UTL_VOID);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        // wait for pattern to complete, which should also perform delayed datalogging
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;

        // check that datalog pattern results contain one pass record
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th8");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th8) with Loop on CPU flag and delayed pass datalog\n"));
    }

    cout << endl << "End of PHX Data Log tests" << endl;
}

#endif

#if TEST_CONDLOOP

TEST(PHXTestCondLoop)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Simulation: Skipping PHX Conditional Loop tests" << endl;
        return;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of PHX Conditional Loop tests"  << endl << endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(1);

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th13) with CLoop on F1/F2/F3 flags" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th13"), true);

        // wait for F2 to be set, then clear it and wait for F2 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
        CHECK(status == false);

        // wait for F3 to be set, then clear it and wait for F3 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
        CHECK(status == false);

        TMResultM results = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        Breakpoint("After StartPattern(Th13) with CLoop on F1/F2/F3 flags.");

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th14) with CLoop no flags."        << endl;
        cout << "-------------------------------------------------------------" << endl;
        // clear F1, F2, F3 flags and verify
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
        CHECK(flags == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
        CHECK(flags == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
        CHECK(flags == false);

        DIGITAL.ExecutePattern(StringS("Th14"));
        const int32 Th14CycleCount = 536; // 31*8 + 9*8 + 26*8 + 8
        int32 cycleCount = getTotalCycleCount(pins);
        CHECK(cycleCount == Th14CycleCount);
        if (cycleCount != Th14CycleCount) {
            cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << Th14CycleCount << endl;
        }

        Breakpoint("After ExecutePattern(Th14) with CLoop no flags.");

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th15) with Loop/Nested CLoop" << endl;
        cout << "-----------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th15"), true);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        results = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((results[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        int32 ThCycleCountMax = 240784; // (31*8) + (10 * ( (2*8) + 1000*(3*8) + (2*8) )) + (26*8) + (1*8)
        cycleCount = getTotalCycleCount(pins);
        CHECK(cycleCount <= ThCycleCountMax);
        if (cycleCount > ThCycleCountMax) {
            cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << ThCycleCountMax << endl;
        }

        Breakpoint("After TestPattern(Th15) with Loop/Nested CLoop");
    }
    cout << endl << "End of PHX Conditional Loops tests." << endl;
}

#endif

#if TEST_KEEPALIVE

TEST(PHXTestKeepAlive)
{
    cout << endl << "Start of PHX Keep Alive tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        DIGITAL.SetTimeout(1);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        TMResultM resultM;
        DigitalPatternStatusM status;
        Pattern kap;

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th1) with KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.StartPattern(StringS("Th1"), true);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        DIGITAL.StartPattern(StringS("Th1"), true);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th1) with KeepAlive pattern PatKap\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) with KeepAlive pattern PatKap"  << endl;
        cout << "------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th1) with KeepAlive pattern PatKap\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Th1) with KeepAlive pattern PatKap"   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        DIGITAL.ExecutePattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        DIGITAL.ExecutePattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th1) with KeepAlive pattern PatKap\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat1) with KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Pat1"), true);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        DIGITAL.StartPattern(StringS("Pat1"), true);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat1) with KeepAlive pattern PatKap\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1) with KeepAlive pattern PatKap"  << endl;
        cout << "------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1) with KeepAlive pattern PatKap\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Pat1) with KeepAlive pattern PatKap"   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        DIGITAL.ExecutePattern(StringS("Pat1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        DIGITAL.ExecutePattern(StringS("Pat1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
            }
        }
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1) with KeepAlive pattern PatKap\n"));

	
	// yet another test to make sure that keep alive pattern is running now, by measuring the drive pin voltage
	for( unsigned int idx = 0; idx < 5; idx++) {
	    char drivePinName[10];
	    sprintf(drivePinName, "P0D%d", idx);
	    PinM drivePin(drivePinName);
	    char comparePinName[10];
	    sprintf(comparePinName, "P1D%d", idx);
	    PinM comparePin(comparePinName);
	    FloatM vil = DIGITAL.GetVil(drivePin);
	    FloatM vih = DIGITAL.GetVih(drivePin);
	    FloatM vref = DIGITAL.GetVref(comparePin); // DriveOff, VTT termiation
	    if (IsSim()) {
		vil = 0.0;
		vih = 2.0;
		vref = 1.0;
	    }
	    //std::cout << "pin = " << drivePin << ", vil = " << vil << ", vih = " << vih << ", vref = " << vref<< std::endl;
	    VI.Connect(drivePin, VI_TO_DUT, VI_MODE_VM);
	    unsigned int numSamples = 1000;
	    VI.StartMeasure( drivePin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
	    FloatM resultV;
	    FloatM simValue = 0.5*(vil + vref)+0.125*(vih - vil)*idx;
	    VI.ReadMeasureAverage(drivePin, resultV, simValue);
	    //std::cout << "pin index = " << idx << ", measurement = " << resultV << ", simValue = " << simValue << ", margin = " << 0.05*(vih-vil) << std::endl;
	    CHECK_CLOSE(resultV, simValue, 0.05*(vih-vil));
	}

	DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
    }
    cout << endl << "End of PHX Keep Alive tests." << endl;
}

#endif

#if TEST_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST

TEST(PHXTestStopIdleStopKAStopFailMicroInst)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Simulation: Skipping PHX StopIdle StopKA StopFail Micro Inst tests" << endl;
        return;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of PHX StopIdle StopKA StopFail Micro Inst tests" << endl << endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        BoolM flags;
        TMResultM resultM;
        DigitalPatternStatusM status;
        PinML pins("AllPins");
        int32 expectCycCnt;
        const int maxFails = 10;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(1);

        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_Idle micro instruction without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
        resultM = DIGITAL.TestPattern(StringS("Th17"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
            expectCycCnt = 16;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }

            // check that datalog pin results contain 1 record with 0 failing pins
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
                if (patternPinInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                }
                CHECK(patternPinInfo.FailingPinsCount == 0);
                if (patternPinInfo.FailingPinsCount[*siteItr] != 0) {
                    cout << "patternPinInfo.FailingPinsCount[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 0." << endl;
                }
            }

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_PASS);
                if(patternInfo.Result[*siteItr] != TM_PASS) {
                    cout << "patternInfo.Result[" << *siteItr << "] = " << patternInfo.Result[*siteItr];
                    cout << ".  Expected = TM_FAIL." << endl;
                }
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopIdle"))
            RunTime.Breakpoint("AfterStopIdle", StringS("After TestPattern(Th17) with Stop_Idle micro instruction without KA\n"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_Idle micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th17"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
            expectCycCnt = 16;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopIdle"))
            RunTime.Breakpoint("AfterStopIdle", StringS("After TestPattern(Th17) with Stop_Idle micro instruction with KA\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th18) with Stop_Fail micro instruction without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th18"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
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
            expectCycCnt = 16;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }

            // check that datalog pin results contain 1 record with 0 failing pins
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
                if (patternPinInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                }
                CHECK(patternPinInfo.FailingPinsCount == 0);
                if (patternPinInfo.FailingPinsCount[*siteItr] != 0) {
                    cout << "patternPinInfo.FailingPinsCount[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 0." << endl;
                }
            }

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                if(patternInfo.Result[*siteItr] != TM_FAIL) {
                    cout << "patternInfo.Result[" << *siteItr << "] = " << patternInfo.Result[*siteItr];
                    cout << ".  Expected = TM_FAIL." << endl;
                }
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th18) with Stop_Fail micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th18"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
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
            expectCycCnt = 16;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopFailBurst"))
            RunTime.Breakpoint("AfterStopFailBurst", StringS("After TestPattern(Th18 with StopFail)\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th19) with Stop_KA micro instruction without KA setup" << endl;
        cout << "------------------------------------------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th19"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
            expectCycCnt = 32;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopKA"))
            RunTime.Breakpoint("AfterStopKA", StringS("After DIGITAL.TestPattern(Th19) without KA;\n"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th19) with Stop_KA micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th19"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
            expectCycCnt = 32;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterStopKA"))
            RunTime.Breakpoint("AfterStopKA", StringS("After DIGITAL.TestPattern(Th19) with KA;\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
    }
    cout << endl << "End of PHX StopIdle,StopFail,StopKA micro instruction tests." << endl;
}

#endif

#if TEST_WALKING_FAIL

TEST(PHXTestWalkingFail)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Simulation: Skipping PHX Walking Fail tests" << endl;
        return;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of PHX Per test channel Walking Fail test" << endl << endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultM;
        const int maxFails = 100;

        PinML allPins("AllPins");
        PinML logPins("PG_SE_P1_P0 + PG_SE_P3_P2");
        int numPins = logPins.GetNumPins();
        int pinIdx[numPins];

        //                    |        Port1           |  |        Port 3          | 
        // int pinIdx[27] = { 10,11,12,13,14,15,16,17,18, 30,31,32,33,34,35,36,37,38 };

        // connect
        DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(1);
        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th20) & CaptureFailCycle with per test channel walking fail" << endl;
        cout << "------------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th20"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);

        if (RunTime.BreakpointActive("AfterTh20"))
            RunTime.Breakpoint("AfterTh20", StringS("After Th20\n"));

        Sites savedSites = ActiveSites;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int i = 0; i < numPins; i++) {

                // set CompareHigh to force a fail on one pin of one site
                FloatM1D savedVoh = DIGITAL.GetVoh(logPins);
                RunTime.SetActiveSites(siteItr.GetValue());
                DIGITAL.SetVoh(logPins[i].GetName(), 3.0);
                RunTime.SetActiveSites(savedSites);

                // check datalog results per site; only one site should fail
                resultM = DIGITAL.TestPattern(StringS("Th20"),
                        DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

                if (RunTime.BreakpointActive("AfterTh20"))
                    RunTime.Breakpoint("AfterTh20", StringS("After Th20 inside site loop\n"));

                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                int pinIdx[numPins];
                for (int j = 0; j < numPins; j++) {
                    pinIdx[j] = getPinIndex(patternPinInfo.HeaderPins[0], logPins[j].GetName());
                }

                for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                    if (*s2Itr == *siteItr) {
                        CHECK(resultM[*s2Itr] == TM_FAIL);

                        CHECK_EQUAL(1, patternPinInfo.NumRecords[*s2Itr]);
                        if (patternPinInfo.NumRecords[*s2Itr] == 1) {

                            CHECK(patternPinInfo.FailingPinsCount[*s2Itr][0] == 1);
                            for (int k = 0; k < numPins; k++) {
                                if (k == i)
                                    CHECK(patternPinInfo.PinStatus[*s2Itr][0][pinIdx[k]] == false); // true: pass
                                else
                                    CHECK(patternPinInfo.PinStatus[*s2Itr][0][pinIdx[k]] == true);
                            }
                        }
                    }
                    else {
                        CHECK(resultM[*s2Itr] == TM_PASS);
                        CHECK_EQUAL(1, patternPinInfo.NumRecords[*s2Itr]);
                        CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[*s2Itr]);
                    }
                }

                // check captureFailCycles with pack-by-pins format
                DigitalPackedFailsStruct cycleData;
                cycleData = DIGITAL.CaptureFailCycles(logPins, "Th20", 1, DIGITAL_PACK_BY_PINS, 1, 1000);
                CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
                CHECK_EQUAL(i + 2, cycleData.FailCycles[*siteItr][0]);
                for (int k = 0; k < logPins.GetNumPins(); k++) {
                    for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                        if ((k == i) && (*s2Itr == *siteItr)) { // only one pin of one active site should fail
                            CHECK_EQUAL(0x80000000, cycleData.Data[*s2Itr][k]);
                        } else {
                            CHECK_EQUAL(0, cycleData.Data[*s2Itr][k]); // All other channels pass
                        }
                    }
                }
                DIGITAL.SetVoh(logPins, savedVoh);
            }
        }
    }
    cout << endl << "End of PHX Per test channel Walking Fail test" << endl;
}

#endif

#if TEST_NONCONTIGUOUSBURST_KEEPALIVE_NO_SHORT_SEGMENTS

TEST(PHXTestNonContiguousBurstWithKeepAlive_NoShortSegments)
{
    cout << endl << "Start of PHX Non Contiguous Burst; No Short Segments tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        PinML logPins("PG_A_SE");

        const int32 Th16aXCycleCount = 2048 /*Pat14*/ + 2048 /*Pat15*/;
        const int32 Th16bXCycleCount = 2048 /*Pat15*/ + 2048 /*Pat14*/;
        const int32 Th16cXCycleCount = 2048 /*Pat15*/ + 2048 /*Pat14*/ + 32 /*Pat3*/;
        const int32 failCycle1 = 2048 + 2048 + 8;
        const int32 failCycle2 = 2048 + 2048 + 9;
        DigitalPackedFailsStruct cycleData;
        const int maxFails = 10;
        const bool enableDlog = true;

        TMResultM resultM;
        DigitalPatternStatusM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(2);

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16aX) Pat14/Pat15 Burst without KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16aX"), enableDlog, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16aXCycleCount);
            if (cycleCount != Th16aXCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16aXCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16aX) Pat14/Pat15 Burst without KeepAlive\n"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16bX) Pat15/Pat14 Burst without KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16bX"), enableDlog, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16bXCycleCount);
            if (cycleCount != Th16bXCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16bXCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16bX) Pat15/Pat14 Burst without KeepAlive\n"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16cX) Pat15/Pat14/Pat3 Burst with KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th16cX"), enableDlog, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16cXCycleCount);
            if (cycleCount != Th16cXCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16cXCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16cX) Pat15/Pat14/Pat3 Burst with KeepAlive\n"));

        // can only be run on the tester because it depends on specific hardware behavior
        if (IsSim()) {
            cout << endl << "Simulation: Skipping the rest of Non-Contiguous Burst with Datalog and Capture tests" << endl;
            return;
        }

        cout << "----------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16cX) Pat15/Pat14/Pat3 Burst with Datalog DIGITAL_COLLECT_PATTERN" << endl;
        cout << "----------------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16cX"),
            DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 100), enableDlog, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16cXCycleCount);
            if (cycleCount != Th16cXCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16cXCycleCount << endl;
            }
        }

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th16cX");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 2) {
                CHECK(patternInfo.Count[*siteItr][0] == failCycle1);
                CHECK(patternInfo.Count[*siteItr][1] == failCycle2);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 3);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 4);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 28);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 29);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        cout << "--------------------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16cX) Pat15/Pat14/Pat3 Burst with Datalog DIGITAL_COLLECT_PIN_FAILS and KAP" << endl;
        cout << "--------------------------------------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        resultM = DIGITAL.TestPattern(StringS("Th16cX"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);

                if(!IsDataLogOn()) { // Remove this bypass after SPR154784 has been resolved
                    CHECK_EQUAL("..............F.........................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL("..............F.F.......................", patternPinInfo.DatalogChar[*siteItr][1]);
                }
            }
        }

        cout << "------------------------------------------------------------------"  << endl;
        cout << "  Performing CaptureFailCycles(Th16cX) Pat15/Pat14/Pat3 Burst with KAP"  << endl;
        cout << "------------------------------------------------------------------"  << endl;

        // check captureFail Cycles with pack-by-cycles format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16cX", 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // 62 pins / 32 + (remainder != 0)
            CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
            CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
            CHECK_EQUAL(0x00020000, cycleData.Data[*siteItr][0]); //cycle32    14th pin failed (counting pins from 0)
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle32
            CHECK_EQUAL(0x00028000, cycleData.Data[*siteItr][2]); //cycle33    14th, 16th both pins failed
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle33
        }
        if (IsBreakpointSet("CaptureFailCycles(Th16cX)", 0x00000100)) {
            cout << "After CaptureFailCycles(Th16cX) - Dumping Data Packed by Cycles:" << endl;
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            Breakpoint("CaptureFailCycles(Th16cX)", 0x00000100);
        }

        // check captureFailCycles with pack-by-pins format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16cX", 1, DIGITAL_PACK_BY_PINS, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
            CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
            CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][0]);// pin0
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]);// pin1
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][13]);// pin13
            CHECK_EQUAL(0xC0000000, cycleData.Data[*siteItr][14]);// pin14: failed both logged cycles
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][15]);// pin15
            CHECK_EQUAL(0x40000000, cycleData.Data[*siteItr][16]);// pin16:  failed 2nd  logged cycle
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][17]);// pin17
        }
        if (IsBreakpointSet("CaptureFailCycles(Th16cX)", 0x00000100)) {
            cout << "After CaptureFailCycles(Th16cX) - Dumping Data Packed by Pins:" << endl;
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            Breakpoint("CaptureFailCycles(Th16cX)", 0x00000100);
        }

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
    }
    cout << endl << "End of PHX Non Contiguous Burst; No Short Segments tests." << endl;
}

#endif

#if TEST_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS

TEST(PHXTestNonContiguousBurstWithKeepAlive_ShortSegments)
{
    cout << endl << "Start of PHX Non Contiguous Burst; With Short Segments tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        PinML logPins("PG_A_SE");

        const int32 Th16aCycleCount = 2048 /*Pat14*/ + 2048 /*Pat15*/;
        const int32 Th16bCycleCount = 2048 /*Pat15*/ + 2048 /*Pat14*/;
        const int32 Th16cCycleCount = 2048 /*Pat15*/ + 2048 /*Pat14*/ + 32 /*Pat3*/;
        const int32 failCycle1 = 2048 + 2048 + 8;
        const int32 failCycle2 = 2048 + 2048 + 9;
        DigitalPackedFailsStruct cycleData;
        const int maxFails = 10;
        const bool enableDlog = true;

        TMResultM resultM;
        DigitalPatternStatusM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(2);

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16a) Pat14/Pat15 Burst without KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16a"), enableDlog, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16aCycleCount);
            if (cycleCount != Th16aCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16aCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16a) Pat14/Pat15 Burst without KeepAlive\n"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16b) Pat15/Pat14 Burst without KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16b"), enableDlog, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16bCycleCount);
            if (cycleCount != Th16bCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16bCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16b) Pat15/Pat14 Burst without KeepAlive\n"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th16c"), enableDlog, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16cCycleCount);
            if (cycleCount != Th16cCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16cCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with KeepAlive\n"));

        // can only be run on the tester because it depends on specific hardware behavior
        if (IsSim()) {
            cout << endl << "Simulation: Skipping the rest of Non-Contiguous Burst with Datalog and Capture tests" << endl;
            return;
        }

        cout << "----------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with Datalog DIGITAL_COLLECT_PATTERN" << endl;
        cout << "----------------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16c"),
            DigitalBurstModes(DIGITAL_COLLECT_PATTERN, 100), enableDlog, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th16cCycleCount);
            if (cycleCount != Th16cCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16cCycleCount << endl;
            }
        }

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th16c");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 2) {
                CHECK(patternInfo.Count[*siteItr][0] == failCycle1);
                CHECK(patternInfo.Count[*siteItr][1] == failCycle2);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 3);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 4);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                //CHECK(patternInfo.SourceLine[*siteItr][0] == 71);  DR1
                //CHECK(patternInfo.SourceLine[*siteItr][1] == 73);  DR1
                CHECK(patternInfo.SourceLine[*siteItr][0] == 28);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 29);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        cout << "--------------------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with Datalog DIGITAL_COLLECT_PIN_FAILS and KAP" << endl;
        cout << "--------------------------------------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        resultM = DIGITAL.TestPattern(StringS("Th16c"),
            DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 2);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == true);

                if(!IsDataLogOn()) { // Remove this bypass after SPR154784 has been resolved
                    CHECK_EQUAL("..............F.........................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL("..............F.F.......................", patternPinInfo.DatalogChar[*siteItr][1]);
                }
            }
        }

        cout << "------------------------------------------------------------------"  << endl;
        cout << "  Performing CaptureFailCycles(Th16c) Pat15/Pat14/Pat3 Burst with KAP"  << endl;
        cout << "------------------------------------------------------------------"  << endl;

        // check captureFail Cycles with pack-by-cycles format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16c", 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // 62 pins / 32 + (remainder != 0)
            CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
            CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
            CHECK_EQUAL(0x00020000, cycleData.Data[*siteItr][0]); //cycle32    14th pin failed (counting pins from 0)
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle32
            CHECK_EQUAL(0x00028000, cycleData.Data[*siteItr][2]); //cycle33    14th, 16th both pins failed
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle33
        }
        if (IsBreakpointSet("CaptureFailCycles(Th16c)", 0x00000100)) {
            cout << "After CaptureFailCycles(Th16c) - Dumping Data Packed by Cycles:" << endl;
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            Breakpoint("CaptureFailCycles(Th16c)", 0x00000100);
        }

        // check captureFailCycles with pack-by-pins format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16c", 1, DIGITAL_PACK_BY_PINS, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
            CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
            CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
            CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][0]);// pin0
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]);// pin1
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][13]);// pin13
            CHECK_EQUAL(0xC0000000, cycleData.Data[*siteItr][14]);// pin14: failed both logged cycles
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][15]);// pin15
            CHECK_EQUAL(0x40000000, cycleData.Data[*siteItr][16]);// pin16:  failed 2nd  logged cycle
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][17]);// pin17
        }
        if (IsBreakpointSet("CaptureFailCycles(Th16c)", 0x00000100)) {
            cout << "After CaptureFailCycles(Th16c) - Dumping Data Packed by Pins:" << endl;
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            Breakpoint("CaptureFailCycles(Th16c)", 0x00000100);
        }

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
    }
    cout << endl << "End of PHX Non Contiguous Burst; With Short Segments tests." << endl;
}

#endif

#if TEST_TC_OFF_TC_ON
TEST(PHXTest_TC_OFF_TC_ON)
{
    cout << endl << "Start of PHX TC_OFF TC_ON tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupInhibit");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    BoolM status;
    UnsignedM cycles;
    int expectCycles;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 01"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_01"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*16;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*0;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 02"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_02"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*1; // FIXME returns 8*0
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*15; // FIXME returns 8*16
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 03"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_03"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*2; // FIXME returns 8*1
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*14; // FIXME returns 8*15
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 04"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_04"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*15; // FIXME returns 8*14
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*1; // FIXME returns 8*2
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 05"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_05"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*16;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*0;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 06"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_06"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*15;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*1;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 07"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_07"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*14;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*2;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 08"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_08"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*2;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*14;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 09"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_09"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*1; // FIXME returns 8*0
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*15; // FIXME returns 8*16
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 10"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_10"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*15;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*1;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 11"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_11"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*3;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*13;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 12"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_12"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*2; // FIXME returns 8*1
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*14; // FIXME returns 8*15
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 32"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_32"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*12;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*4;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 33"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_33"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*50;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*42;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 34"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_34"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*12;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*4;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 35"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_35"));
    // PrintTSTC(pins);

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 8*128;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8*62;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << endl << "End of PHX TC_OFF TC_ON tests" << endl << endl;

    if (RunTime.BreakpointActive("After_TC_OFF"))
        RunTime.Breakpoint("After_TC_OFF", "After TC_OFF\n");
}

#endif

#if TEST_COMPARE_MODE

TEST(PHXTestCompareMode)
{
    cout << endl << "Start of PHX Compare Mode tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupCompareMode");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    PinML logPins("P0D4+P0D6+P1D4+P1D6");
    PinM P1D4("P1D4");
    PinM P1D6("P1D6");

    DigitalPackedFailsStruct cycleData;
    TMResultM resultM;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode)  " << endl;
        cout << "-------------------------------------" << endl;

        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P1D4));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P1D6));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester()) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P1D6 on cycles 32 and 41
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P1D6
                CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][0]); // P1D6 on cycle 32
                CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][1]); // P1D6 on cycle 41
                CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][0]); // P1D6 on cycle 32
                CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][1]); // P1D6 on cycle 41
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P1D4 = CMP_MODE_PATTERN " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetCompareMode(P1D4, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P1D4));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P1D6));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester()) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(3,          cycleData.CycleCount  [*siteItr]);    // P1D4 on cycles 16 and 41, P1D6 on cycles 32 and 41 = {16, 32, 41}
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P1D4 and P1D6
                CHECK_EQUAL(16,         cycleData.FailCycles  [*siteItr][0]); // P1D4 on cycle 16
                CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][1]); // P1D6 on cycle 32
                CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][2]); // P1D4 and P1D6 on cycle 41
                CHECK_EQUAL(0x20000000, cycleData.Data        [*siteItr][0]); // P1D4 on cycle 16
                CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][1]); // P1D6 on cycle 32
                CHECK_EQUAL(0x30000000, cycleData.Data        [*siteItr][2]); // P1D4 and P1D6 on cycle 41
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P1D6 = CMP_MODE_MASK " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetCompareMode(P1D6, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P1D4));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P1D6));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester()) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P1D4 on cycles 16 and 41
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P1D4
                CHECK_EQUAL(16,         cycleData.FailCycles  [*siteItr][0]); // P1D4 on cycle 16
                CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][1]); // P1D4 on cycle 41
                CHECK_EQUAL(0x20000000, cycleData.Data        [*siteItr][0]); // P1D4 on cycle 16
                CHECK_EQUAL(0x20000000, cycleData.Data        [*siteItr][1]); // P1D4 on cycle 41
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P1D4 and P1D6 = CMP_MODE_MASK " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetCompareMode(P1D4, cmpMode);
        DIGITAL.SetCompareMode(P1D6, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(P1D4));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(P1D6));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester()) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0,          cycleData.CycleCount  [*siteItr]);    // no fails
                CHECK_EQUAL(0,          cycleData.DataWordSize[*siteItr]);    // no fails
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) Restore to original " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetCompareMode(P1D6, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P1D4));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P1D6));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester()) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P1D6 on cycles 32 and 41
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P1D6
                CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][0]); // P1D6 on cycle 32
                CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][1]); // P1D6 on cycle 41
                CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][0]); // P1D6 on cycle 32
                CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][1]); // P1D6 on cycle 41
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    cout << endl << "End of PHX Compare Mode tests" << endl << endl;
}

#endif


//----------------------------------------------------------------------------

static StringS ActiveBurst;
static TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
}

#if TEST_DSP_CAPTURE

TMResultM CheckCaptureData (StringS &cap_ref, UnsignedM &expected_word_count, UnsignedM1D &expected_data)
{
    TMResultM capture_result = TM_PASS;

    BoolM expected_time_out (false);
    BoolM actual_time_out = DIGITAL.WaitForCapture(cap_ref);
    if (actual_time_out != expected_time_out) {
        StringS DlogComment = "Testing timeout for: ";
        DlogComment += cap_ref;
        IntS MinorId (100);
        TMResultM local_result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        DLOG.AccumulateResults (capture_result, local_result);
    }

    UnsignedM actual_word_count;
    DIGITAL.ReadCaptureWordCount(cap_ref, actual_word_count, expected_word_count);
    if (actual_word_count != expected_word_count) {
        StringS DlogComment = "Testing word count for: ";
        DlogComment += cap_ref;
        IntS MinorId (101);
        TMResultM local_result = DLOG.Value (actual_word_count, expected_word_count, expected_word_count, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        DLOG.AccumulateResults (capture_result, local_result);
    }

    unsigned int num_words = expected_word_count[*(ActiveSites.Begin())];
    UnsignedM1D actual_data(num_words);
    DIGITAL.ReadCapture(cap_ref, actual_data, expected_data);
    if (actual_data != expected_data) {
        StringS DlogComment = "Testing capture data for: ";
        DlogComment += cap_ref;
        IntS MinorId (102);
        for (int kk=0; kk<expected_data.GetSize(); ++kk) {
            TMResultM local_result = DLOG.Value (actual_data[kk], expected_data[kk], expected_data[kk], UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
            DLOG.AccumulateResults (capture_result, local_result);
        }
    }
    return capture_result;
}

//----------------------------------------------------------------------------

TEST(PeriodCheck_Ports_13)
{
    OpVar op_var = OpVar::Find("En_PeriodCheck_Ports_13");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PeriodCheck_Ports_13 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << endl << "Start of DSP Capture with period walk on Ports 1 and 3" << endl << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "SetupCapPorts13");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "PatCapPorts13";

    StringS DlogComment("PatCapPorts13");
    TMResultM resultM = DIGITAL.TestPattern("PatCapPorts13", DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", "Executing PatCapPorts13");

    // Setup stuff for DSP-Capture
    int num_words = 256;
    UnsignedM1D expected_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_data.GetSize(); ++ii)
            expected_data[site_no][ii] = ((ii & 0xff) << 8) | (ii & 0xff);  // Port 3 (8b) | Port 1 (8b) 
    }
    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_pins("PG_X_P13_DSP");
    StringS cap_ref ("CREF13");
    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];
    int start_step = 0;
    int stop_step = num_steps;

    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        // Display current period/frequency setting
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        snprintf (buff1, sizeof(buff1), "%d:%d", ii, num_steps);
        snprintf (buff2, sizeof(buff2), "  DSP capture period walk on ports 13, step: %7s, period value: %fns, frequency: %fMHz", buff1, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff2);
        if ((ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  DSP Capture period walk on ports 13, step: %7s\n", buff1);

        DIGITAL.StartCapture (cap_ref);
        TMResultM burst_result = DIGITAL.TestPattern("PatCapPorts13", DigitalBurstModes(), true);
        if (burst_result != TM_PASS) {
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        }
        // Check functional results
        CHECK(burst_result == TM_PASS);

        // Check DSP capture results
        TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
        CHECK(capture_result == TM_PASS);

        // Breakpoint handling
        if (RunTime.BreakpointActive("PeriodWalk"))
            RunTime.Breakpoint("PeriodWalk", "PatCapPorts13");
        if ((burst_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_Func")))
            RunTime.Breakpoint("PeriodWalk_OnFail_Func", "PatCapPorts13");
        if ((capture_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_DSP")))
            RunTime.Breakpoint("PeriodWalk_OnFail_DSP", "PatCapPorts13");
    }
    DIGITAL.ClearAllCaptures();
    walk_periods.Restore(false);
}

//----------------------------------------------------------------------------

TEST(PeriodCheck_Ports_02)
{
    OpVar op_var = OpVar::Find("En_PeriodCheck_Ports_02");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PeriodCheck_Ports_02 Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << endl << "Start of DSP Capture with period walk on Ports 0 and 2" << endl << endl;
	}
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "SetupCapPorts02");
    CHECK(setupObjects.Valid());

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "PatCapPorts02";

    StringS DlogComment("PatCapPorts02");
    TMResultM resultM = DIGITAL.TestPattern("PatCapPorts02", DigitalBurstModes(), true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", "Executing PatCapPorts02");

    // Setup stuff for DSP-Capture
    int num_words = 256;
    UnsignedM1D expected_data(num_words);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        UTL::SITE site_no = *siteItr;
        for (int ii=0; ii<expected_data.GetSize(); ++ii)
            expected_data[site_no][ii] = ((ii & 0xff) << 8) | (ii & 0xff);  // Port 2 (8b) | Port 0 (8b) 
    }
    UnsignedM expected_word_count(num_words);
    UTL::PinML dsp_pins("PG_Y_P02_DSP");
    StringS cap_ref ("CREF02");
    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;


    char buff1[1024];
    char buff2[1024];
    int start_step = 0;
    int stop_step = num_steps;

    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int ii=start_step; ii<=stop_step; ++ii) {
        SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);

        // Display current period/frequency setting
        FloatM tper_floatM = axis_tper.GetValue(ii);
        double tper_value = double(tper_floatM[first_active_site]);
        snprintf (buff1, sizeof(buff1), "%d:%d", ii, num_steps);
        snprintf (buff2, sizeof(buff2), "  DSP Capture period walk on ports 02, step: %7s, period value: %fns, frequency: %fMHz", buff1, tper_value * 1e9, 1e-6 / tper_value);
        DLOG.Text (buff2);
        if ((ii != 0) && ((ii % 16) == 0))
            fprintf (stdout, "  DSP Capture period walk on ports 02, step: %7s\n", buff1);

        DIGITAL.StartCapture (cap_ref);
        TMResultM burst_result = DIGITAL.TestPattern("PatCapPorts02", DigitalBurstModes(), true);
        if (burst_result != TM_PASS) {
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), burst_result, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        }
        // Check functional results
        CHECK(burst_result == TM_PASS);

        // Check DSP capture results
        TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
        CHECK(capture_result == TM_PASS);

        // Breakpoint handling
        if (RunTime.BreakpointActive("PeriodWalk"))
            RunTime.Breakpoint("PeriodWalk", "PatCapPorts02");
        if ((burst_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_Func")))
            RunTime.Breakpoint("PeriodWalk_OnFail_Func", "PatCapPorts02");
        if ((capture_result != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail_DSP")))
            RunTime.Breakpoint("PeriodWalk_OnFail_DSP", "PatCapPorts02");
    }
    DIGITAL.ClearAllCaptures();
    walk_periods.Restore(false);
}

#endif

//----------------------------------------------------------------------------

#if TEST_PERIOD_WALK

TEST(PeriodCheck)
{
    OpVar op_var = OpVar::Find("En_PeriodCheck");
    if (op_var.Valid()) {
        const Expression expr = op_var.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == false)) {
            cout << " ** PeriodCheck Test is bypassed **" << endl;
            CHECK(false);
            return;
        }
	else {
	    cout << endl << "Start of Period Walk test with deep pattern" << endl << endl;
	}
    }

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    CallbackFunction CB(ExecBurst);
    ActiveBurst = "PatSearch";

    StringS DlogComment = "PatSearch";
    TMResultM resultM = DIGITAL.TestPattern("PatSearch", true);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if (RunTime.BreakpointActive("PeriodWalk"))
        RunTime.Breakpoint("PeriodWalk", "PatSearch");

    Search walk_periods;
    Axis axis_tper = Axis::Find("Axis_per");
    walk_periods.SetAxis(axis_tper);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    char buff1[1024];
    char buff2[1024];
    int num_loops = 1;
    int start_step = 0;
    int stop_step = num_steps;

    if (period_walk_start_step != -1)
	if ((period_walk_start_step >= start_step) && (period_walk_start_step <= stop_step))
	    start_step = period_walk_start_step;
        else
            CHECK(false);

    if (period_walk_stop_step != -1)
	if ((period_walk_stop_step >= start_step) && (period_walk_stop_step <= stop_step))
	    stop_step = period_walk_stop_step;
        else
            CHECK(false);

    for (int jj=0; jj<num_loops; ++jj) {
        for (int ii=start_step; ii<=stop_step; ++ii) {
            SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
            CHECK(execute_result == SEARCH_NO_ERRORS);

            // Display current period/frequency setting
            FloatM tper_floatM = axis_tper.GetValue(ii);
            double tper_value = double(tper_floatM[first_active_site]);
            snprintf (buff1, sizeof(buff1), "%d:%d", ii, num_steps);
            snprintf (buff2, sizeof(buff2), "  Deep pattern period walk, step: %7s, period value: %fns, frequency: %fMHz", buff1, tper_value * 1e9, 1e-6 / tper_value);
            DLOG.Text (buff2);
            if ((ii != 0) && ((ii % 16) == 0))
                fprintf (stdout, "  Deep pattern period walk, step: %7s\n", buff1);

            TMResultM resultM = DIGITAL.TestPattern("PatSearch", true);
            if (resultM != TM_PASS) {
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            }
            CHECK(resultM == TM_PASS);

            // Breakpoint handling
            if (RunTime.BreakpointActive("PeriodWalk"))
                RunTime.Breakpoint("PeriodWalk", buff2);

            if ((resultM != TM_PASS) && (RunTime.BreakpointActive("PeriodWalk_OnFail")))
                RunTime.Breakpoint("PeriodWalk_OnFail", buff2);
        }
    }
    cout << endl << "End Period Walk test" << endl << endl;
}

#endif

