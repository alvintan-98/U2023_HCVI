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
//           SETFLAG(F2), COND F2, CJMP LoopStart2437:     Th9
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
#include "MP_PatHwAccess.h"
#include "UtlDatalogMethod.h" // for GetDatalogEnable

//#include <CSCRM_ResMap.h>
#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "config/phx_mp1/MP1Globals.h"
#include <sstream>
#include <iomanip>
#include "UTL_ModelInterface.h"


#include "TIPattern.hxx"

#define UNIT_TEST 1
#include "support_lib/mp_digital/pattern_support/MP_PatternLV.h"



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
#define TEST_DUT_SAFE_MODE                                              1
#define TEST_DECIMATION_REPLICATION                                     1
#define TEST_JMP                                                        1
#define TEST_BURST_NEG                                                  1
#define TEST_FLAGS_NEG                                                  1
#define TEST_ILLEGAL_SOT                                                1
#define TEST_KEEPALIVE_LOOP                                             1
#define TEST_KEEPALIVE_NEG                                              1
#define TEST_STOP_INFO                                                  1
#define TEST_ILLEGAL_BRANCH                                             1
#define TEST_BURST_ABORT_ON_TIMEOUT_TEST                                1
#define TEST_RESOURCE_REPORT                                            1
#define DUMP_DATALOG_STRUCTS                                            1

#define TEST_INC_MAPPING                                                1
namespace
{

////////////////////////////////////////////////////////////////////////////
// Get utl_HWAttr for MP1 instrument that supports pattern triggering
utl_HWAttr& getHwAttr()
{
    static utl_HWAttr hwAttr;
    if (hwAttr.GetNumHWTypes() == 0)
    {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();

        hwAttr.Add(PM->GetHardwareType(LTXC::UTL_PHX_HWTYPE_MP1));
        hwAttr.DisableInvalidPins();
    }
    return hwAttr;
}
}

// *****************************************************************************

static unsigned int hut_debug_code = 1;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; MPTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in MPTestBurst
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in MPTestFailLog
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in MPTestFlags
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in MPTestDataLog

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

    struct KATestStruct {
    public:
        PinM drivePin;
        PinM comparePin;
        int factor;
    };

    struct StopInfoStruct
    {
    public:
        StringS Burst;
        StringS expSourceFile;
        TMResultM expResultM;
        int expCycCnt;
        int expVecOffset;
        int expSourceLine;
        int expNumRecords;
        int expFailingPinsCount;
    };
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

//----------------------------------------------------------------------------
bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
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

#if 0
//----------------------------------------------------------------------------
static void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if (DUMP_DATALOG_STRUCTS == 0)
        return;

    cout << "    PatternInfo:" << endl;
    cout << "        BurstName = " << patternInfo.BurstName << endl;
    cout << "        PatternBurst = " << patternInfo.Burst.GetName() << endl;
    cout << "        PatternSetup = " << patternInfo.Setup.GetName() << endl;
    cout << "        CollectMode = " << patternInfo.Mode << endl;
    cout << "        Result = " << patternInfo.Result << endl;
    cout << "        NumRecords = " << patternInfo.NumRecords << endl;
    cout << "        Count = " << patternInfo.Count << endl;
    cout << "        PatternObject = " << patternInfo.PatternObject << endl;
    cout << "        VecOffset = " << patternInfo.VecOffset << endl;
    cout << "        SourceFile = " << patternInfo.SourceFile << endl;
    cout << "        SourceLine = " << patternInfo.SourceLine << endl;
    cout << "        ScanRegister = " << patternInfo.ScanRegister << endl;
    cout << "        ScanBit = " << patternInfo.ScanBit << endl;

    cout << "        DomainName = " << patternInfo.DomainName << endl;
    cout << "        DataRatio = " << patternInfo.DataRatio << endl;
    cout << "        MTDCount = " << patternInfo.MTDCount << endl;
    cout << "        MTDVecOffset = " << patternInfo.MTDVecOffset << endl;
    cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine << endl;
}
#endif

#if 0
//----------------------------------------------------------------------------
static void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if (DUMP_DATALOG_STRUCTS == 0)
        return;

    cout << "    PatternPinInfo:" << endl;

    int nPins = pinInfo.Pins.GetNumPins();
    cout << "      Pins =";
    for (int i = 0; i < nPins; i++)
        cout << " " << pinInfo.Pins[i].GetName();
    cout << endl;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        cout << "      Site " << *siteItr << ":" << endl;
        int numRecs = pinInfo.NumRecords[*siteItr];
        cout << "        NumRecords = " << numRecs << endl;
        for (int rec = 0; rec < numRecs; rec++) {
            cout << "        Record " << rec << ":" << endl;
            cout << "          FailingPinsCount = " << pinInfo.FailingPinsCount[*siteItr][rec] << endl;

            cout << "          PinStatus =   ";
            for (int i = 0; i < nPins; i++)
                cout << pinInfo.PinStatus[*siteItr][rec][i];
            cout << endl;

            cout << "          DatalogChar = " << pinInfo.DatalogChar[*siteItr][rec] << endl;
        }
    }

    int numHdrs = pinInfo.HeaderPins.GetSize();
    for (int i = 0; i < numHdrs; i++) {
        PinML headerPins = pinInfo.HeaderPins[i];
        cout << "HeaderPins[" << i << "]:";
        nPins = headerPins.GetNumPins();
        for (int j = 0; j < nPins; j++)
            cout << " " << headerPins[j].GetName();
        cout << endl;
    }
}
#endif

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
//  Returns the number of sequencer instructions executed.  Example:
//  <RPT 5> followed by an <INC> follwed by a <RPT 2> yields 
//  8 sequencer cycles executed.  Not to be confused with user cycles
//  which can be obtained by the cycle count in datalogging.
//
unsigned int getSequencerCount(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());

    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB;
    unsigned int val = reg.read(regAddr);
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

bool checkHWDecRepValue(const PinML &pins, int expected_dec_rep_value)
{
    bool ret = true;
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    utl_IPinML ipins = UTL_GetInternalPinML(pins);

    char buff[4096];
    IntS MinorId (100);
    for (LTXC::Core::SegmentRsrcIter segItr(ipins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
	reg.setResource(segItr.getFirstResourceItem());
	int32 actual_dec_rep_value = reg.read(LTXC::PHX_MP1::SEG1::PAT::REPDEC_RATE);
	sprintf(buff, "Dec/Rep value on slot: %d", (*segItr).getSlotId());
	TMResultM resultM = DLOG.Value(IntS(actual_dec_rep_value), IntS(expected_dec_rep_value), IntS(expected_dec_rep_value), UTL_VOID, StringS(buff), UTL_VOID, UTL_VOID, MinorId);
	if (resultM == TM_FAIL)
	    ret = false;
    }
    return ret;
}

//----------------------------------------------------------------------------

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
TEST(MPTestBurstInit)
{
    // This must be the second test

    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");

    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << endl;
    } // if (HUT_DEBUG_STRING != NULL)
}

#if TEST_BURST

TEST(MPTestBurst)
{
    cout << endl << "Start of MP Burst tests" << endl << endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        TMResultM resultM;
        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);        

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
        // SPR159248 
        // Calling WaitForPatternResult() again and this should return the same result
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            cout << "Repeat call WaitForPatternResult() should return the same TM_PASS result as previous one." << endl;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2), WaitForPatternResult()\n"));

        cout << "-----------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th9) flag loop, Abort Pattern()  " << endl;
        cout << "-----------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th9")); // start an infinite pattern burst based on a Flag loop
	TIME.Wait(0.05);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th9) flag loop, Abort Pattern()\n"));

        cout << "---------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th8) CPU loop, Abort Pattern()  " << endl;
        cout << "---------------------------------------------------------" << endl;

        DIGITAL.TestPattern(StringS("Th8")); // start an infinite pattern burst based on CPU loop
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th8), CPU loop Abort Pattern()\n"));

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
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount), true, TM_PASS);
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
        resultM = DIGITAL.TestPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount), true, TM_PASS);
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

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3, IgnoreCount)" << endl;
        cout << "-------------------------------------------" << endl;

        ignoreCount = 40;
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount), true, TM_PASS);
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

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3, IgnoreCount)"   << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount), true);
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
        // SPR159248
        // Calling WaitForPatternResult() again and this should also return TM_FAIL
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            cout << "Repeat call WaitForPatternResult() should return the same TM_FAIL result as previous one." << endl;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th3, IgnoreCount)\n"));

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3, IgnoreCount+1)"  << endl;
        cout << "---------------------------------------------" << endl;

        ignoreCount = 32;
        DIGITAL.StartPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount), true);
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
    }
    cout << endl << "End of MP Burst tests" << endl;
}

#endif

#if TEST_FAIL_LOG

TEST(MPTestFailLog)
{
    cout << endl << "Start of MP Fail Log tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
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

        TMResultM resultM;
        cout << "--------------------------------------"  << endl;
        cout << "Performing WaitForPatternResult(TM_FAIL) after Pattern Setup" << endl;
        cout << "As patternSetup is the same, WaitForPatternResult should return last valid result which is TM_FAIL" << endl;
        cout << "--------------------------------------"  << endl;
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                : ((resultM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                                : "TM_TIMEOUT")))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
  

        DigitalPackedFailsStruct cycleData;

        // can only be run on the tester because it depends on specific hardware behavior
        if (IsSim()) {
            cout << endl << "Simulation: Skipping MP Fail Log Loop tests" << endl;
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

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3), startCycle = 0  " << endl;
            cout << "-------------------------------------" << endl;

            // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 0, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2, cycleData.CycleCount[*siteItr]);
            }

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3), startCycle = -1  " << endl;
            cout << "-------------------------------------" << endl;

            // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, -1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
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
    cout << endl << "End of MP Fail Log tests" << endl;
}

#endif

#if TEST_FLAGS
TEST(MPTestFlags)
{
    cout << endl << "Start of MP Flags tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;
        TMResultM results;
        DigitalPatternStatusM digPatStatus;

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
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, 24);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(24, cycles[*siteItr]);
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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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
    cout << endl << "End of MP Flags tests" << endl;
}

#endif

#if TEST_DATALOG

TEST(MPTestDataLog)
{
    // can only be run on the tester because it depends on logging specific errors
    if (IsSim()) {
        cout << endl << "Simulation: Skipping MP Data Log tests" << endl;
        return;
    }

    cout << endl << "Start of MP Data Log tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    const int maxFails = 10;
    const bool enableDlog = true;

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        DigitalPatternStatusM digPatStatus;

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
                CHECK(patternInfo.VecOffset[*siteItr][1] == 7);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 97);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 140);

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

                CHECK_EQUAL("..............F...............................................", patternPinInfo.DatalogChar[*siteItr][0]);
                CHECK_EQUAL("..............F.F.............................................", patternPinInfo.DatalogChar[*siteItr][1]);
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
                CHECK(patternInfo.VecOffset[*siteItr][1] == 7);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 97);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 140);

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

                CHECK_EQUAL("..............F...............................................", patternPinInfo.DatalogChar[*siteItr][0]);
                CHECK_EQUAL("..............F.F.............................................", patternPinInfo.DatalogChar[*siteItr][1]);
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

                CHECK_EQUAL("..............F...............................................", patternPinInfo.DatalogChar[*siteItr][0]);
                CHECK_EQUAL("..............F.F.............................................", patternPinInfo.DatalogChar[*siteItr][1]);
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
                CHECK(patternInfo.SourceLine[*siteItr][0] == 37);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 38);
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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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

                cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 5);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 6);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat8");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat8");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 36);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 37);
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

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 31);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 4);
                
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
                CHECK(patternPinInfo.PinStatus[*siteItr][0][40] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][41] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][42] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][43] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][44] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][45] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][46] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][47] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][48] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][49] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][50] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][51] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][52] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][53] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][54] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][55] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][56] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][57] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][58] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][59] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][60] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][61] == false);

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
                CHECK(patternPinInfo.PinStatus[*siteItr][1][40] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][41] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][42] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][43] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][44] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][45] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][46] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][47] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][48] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][49] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][50] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][51] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][52] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][53] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][54] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][55] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][56] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][57] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][58] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][59] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][60] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][61] == false);

                StringS str;
                patternPinInfo.StuffPassFailString(str, *siteItr, 0, '.', 'F');
                //           0         10        20        30        40    46    52  56   61
                CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF......FFFFFF....FFFF.F", str);
                CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF..........FFFF.FFFFFFF", patternPinInfo.DatalogChar[0]);
                patternPinInfo.StuffPassFailString(str, *siteItr, 1, '.', 'F');
                //           0         10        20        30        40    46    52  56   61
                CHECK_EQUAL("...................F...................F...................F.F", str);
                CHECK_EQUAL("...................F...................F..........F..........F", patternPinInfo.DatalogChar[1]);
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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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

                cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 6);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat5");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 40);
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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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

                cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 5);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 6);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat8");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat8");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 36);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 37);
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
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 31);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 4);

                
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
                CHECK(patternPinInfo.PinStatus[*siteItr][0][40] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][41] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][42] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][43] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][44] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][45] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][46] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][47] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][48] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][49] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][50] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][51] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][52] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][53] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][54] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][55] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][56] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][57] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][58] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][59] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][60] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][61] == false);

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
                CHECK(patternPinInfo.PinStatus[*siteItr][1][40] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][41] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][42] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][43] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][44] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][45] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][46] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][47] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][48] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][49] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][50] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][51] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][52] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][53] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][54] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][55] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][56] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][57] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][58] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][59] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][60] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][61] == false);

                StringS str;
                patternPinInfo.StuffPassFailString(str, *siteItr, 0, '.', 'F');
                //           0         10        20        30        40    46    52  56   61
                CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF......FFFFFF....FFFF.F", str);
                CHECK_EQUAL("..........FFFFFFFFFF..........FFFFFFFFFF..........FFFF.FFFFFFF", patternPinInfo.DatalogChar[0]);
                patternPinInfo.StuffPassFailString(str, *siteItr, 1, '.', 'F');
                //           0         10        20        30        40    46    52  56   61
                CHECK_EQUAL("...................F...................F...................F.F", str);
                CHECK_EQUAL("...................F...................F..........F..........F", patternPinInfo.DatalogChar[1]);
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
        DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_RUNNING);
        CHECK(digPatStatus == DIGITAL_PATTERN_RUNNING);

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

    cout << endl << "End of MP Data Log tests" << endl;
}

#endif

#if TEST_CONDLOOP

TEST(MPTestCondLoop)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Simulation: Skipping MP Conditional Loop tests" << endl;
        return;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of MP Conditional Loop tests"  << endl << endl;

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;
        TMResultM results;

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
            cout << ".  Expected <= " << ThCycleCountMax << endl;
        }

        Breakpoint("After TestPattern(Th15) with Loop/Nested CLoop");
    }
    cout << endl << "End of MP Conditional Loops tests." << endl;
}

#endif

#if TEST_KEEPALIVE

TEST(MPTestKeepAlive)
{
    cout << endl << "Start of MP Keep Alive tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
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
        cout << "  Performing StartPattern(Th1) with KeepAlive pattern PatKapMin" << endl;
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));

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
        CHECK(kap.GetName() == "PatKapMin");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th1) with KeepAlive pattern PatKapMin\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) with KeepAlive pattern PatKapMin"  << endl;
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));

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
        CHECK(kap.GetName() == "PatKapMin");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th1) with KeepAlive pattern PatKapMin\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Th1) with KeepAlive pattern PatKapMin"   << endl;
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));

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
        CHECK(kap.GetName() == "PatKapMin");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th1) with KeepAlive pattern PatKapMin\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat1) with KeepAlive pattern PatKapMin" << endl;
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));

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
        CHECK(kap.GetName() == "PatKapMin");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Pat1) with KeepAlive pattern PatKapMin\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1) with KeepAlive pattern PatKapMin"  << endl;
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));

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
        CHECK(kap.GetName() == "PatKapMin");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1) with KeepAlive pattern PatKapMin\n"));

        DIGITAL.ClearActiveKeepAlivePattern();

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Pat1) with KeepAlive pattern PatKapMin"   << endl;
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));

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
        CHECK(kap.GetName() == "PatKapMin");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1) with KeepAlive pattern PatKapMin\n"));

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing PPMU voltage check on KeepAlive pattern"   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        std::vector<KATestStruct> KATestData;

        KATestData = {
            { "P0D0", "P1D0", 0 },
            { "P0D1", "P1D1", 1 },
            { "P0D2", "P1D2", 2 },
            { "P0D3", "P1D3", 3 },
            { "P0D4", "P1D4", 4 }
        };

        IntS MinorId (200);
        for(auto itr(KATestData.begin()), etr(KATestData.end()); itr != etr; ++itr) {
            KATestStruct KATestDatum(*itr);
            PinM drivePin(KATestDatum.drivePin);
            PinM comparePin(KATestDatum.comparePin);
            int factor(KATestDatum.factor);

            FloatM vil = DIGITAL.GetVil(drivePin);
            FloatM vih = DIGITAL.GetVih(drivePin);
            FloatM vref = DIGITAL.GetVref(comparePin); // DriveOff, VTT termiation
            if (IsSim()) {
                vil = 0.0;
                vih = 2.0;
                vref = 1.0;
            }

            FloatM expValue = 0.5*(vil + vref)+0.125*(vih - vil)*factor;
            FloatM tolerance(0.05*(vih-vil));
            FloatM loLimit = expValue - tolerance;
            FloatM hiLimit = expValue + tolerance;

            VI.Connect(comparePin, VI_TO_DUT, VI_MODE_VM);

            unsigned int numSamples = 1000;
            VI.StartMeasure(comparePin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);

            FloatM resultV;
            VI.ReadMeasureAverage(comparePin, resultV, expValue);

            resultM = DLOG.Value (comparePin, resultV, loLimit, hiLimit, UTL_VOID, "KaPatMin VI Meas", UTL_VOID, UTL_VOID, MinorId);
            CHECK(resultM == TM_PASS);
 
            VI.Disconnect(comparePin);
        }

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.ClearActiveKeepAlivePattern(); // Remove this extra call as part of SPR160229 
        DIGITAL.AbortPattern();  // Remove DIGITAL.AbortPattern as part of SPR160229 

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMax"));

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
        CHECK(kap.GetName() == "PatKapMax");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1) with KeepAlive pattern PatKapMax\n"));

        KATestData = {
            { "P0D0", "P1D0", 4 },
            { "P0D1", "P1D1", 3 },
            { "P0D2", "P1D2", 2 },
            { "P0D3", "P1D3", 1 },
            { "P0D4", "P1D4", 0 }
        };

        for(auto itr(KATestData.begin()), etr(KATestData.end()); itr != etr; ++itr) {
            KATestStruct KATestDatum(*itr);
            PinM drivePin(KATestDatum.drivePin);
            PinM comparePin(KATestDatum.comparePin);
            int factor(KATestDatum.factor);

            FloatM vil = DIGITAL.GetVil(drivePin);
            FloatM vih = DIGITAL.GetVih(drivePin);
            FloatM vref = DIGITAL.GetVref(comparePin); // DriveOff, VTT termiation
            if (IsSim()) {
                vil = 0.0;
                vih = 2.0;
                vref = 1.0;
            }

            FloatM expValue = 0.5*(vil + vref)+0.125*(vih - vil)*factor;
            FloatM tolerance(0.05*(vih-vil));
            FloatM loLimit = expValue - tolerance;
            FloatM hiLimit = expValue + tolerance;

            VI.Connect(comparePin, VI_TO_DUT, VI_MODE_VM);

            unsigned int numSamples = 1000;
            VI.StartMeasure(comparePin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);

            FloatM resultV;
            VI.ReadMeasureAverage(comparePin, resultV, expValue);

            resultM = DLOG.Value (comparePin, resultV, loLimit, hiLimit, UTL_VOID, "KaPatMax VI Meas", UTL_VOID, UTL_VOID, MinorId);
            CHECK(resultM == TM_PASS);
 
            VI.Disconnect(comparePin);
        }

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
    }
    cout << endl << "End of MP Keep Alive tests." << endl;
}

#endif

#if TEST_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST

TEST(MPTestStopIdleStopKAStopFailMicroInst)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Simulation: Skipping MP StopIdle StopKA StopFail Micro Inst tests" << endl;
        return;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of MP StopIdle StopKA StopFail Micro Inst tests" << endl << endl;

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        BoolM flags;
        TMResultM resultM;
        DigitalPatternStatusM status;
        PinML pins("AllPins");
        int32 expectCycCnt;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DIGITAL.SetTimeout(1);

        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_Idle micro instruction without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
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
            RunTime.Breakpoint("AfterStopIdle", StringS("After TestPattern(Th17) with Stop_Idle micro instruction without KA\n"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_Idle micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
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

            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);

        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th18) with Stop_Fail micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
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

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th19) with Stop_KA micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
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

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
        
        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th23) with Stop_Fail micro instruction on last vector (no fails) without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;
        const int maxFails = 10;
        resultM = DIGITAL.TestPattern(StringS("Th23"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);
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
            expectCycCnt = 32;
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

        if (RunTime.BreakpointActive("AfterStopFailBurst"))
            RunTime.Breakpoint("AfterStopFailBurst", StringS("After TestPattern(Th23 with StopFail)\n"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th23) with Stop_Fail micro instruction on last vector (no fails) with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
        resultM = DIGITAL.TestPattern(StringS("Th23"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);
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
            expectCycCnt = 32;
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

        if (RunTime.BreakpointActive("AfterStopFailBurst"))
            RunTime.Breakpoint("AfterStopFailBurst", StringS("After TestPattern(Th23 with StopFail)\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th24) with Stop_Fail micro instruction on last vector (has fails) without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th24"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);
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
            expectCycCnt = 32;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }

            // check that datalog pin results contain 1 record with 1 failing pin
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
                if (patternPinInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                } 
                else {
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true); // true: pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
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

        if (RunTime.BreakpointActive("AfterStopFailBurst"))
            RunTime.Breakpoint("AfterStopFailBurst", StringS("After TestPattern(Th24 with StopFail)\n"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th24) with Stop_Fail micro instruction on last vector (has fails) with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
        resultM = DIGITAL.TestPattern(StringS("Th24"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);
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
            expectCycCnt = 32;
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expectCycCnt);
            if (cycleCount != expectCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycCnt << endl;
            }

            // check that datalog pin results contain 1 record with 1 failing pin
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
                if (patternPinInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                } 
                else {
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true); // true: pass
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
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

        if (RunTime.BreakpointActive("AfterStopFailBurst"))
            RunTime.Breakpoint("AfterStopFailBurst", StringS("After TestPattern(Th24 with StopFail)\n"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
    }
    cout << endl << "End of MP StopIdle,StopFail,StopKA micro instruction tests." << endl;
}

#endif

#if TEST_WALKING_FAIL

TEST(MPTestWalkingFail)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (IsSim()) {
        cout << endl << "Simulation: Skipping MP Walking Fail tests" << endl;
        return;
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << endl << "Start of MP Per test channel Walking Fail test" << endl << endl;

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        TMResultM resultM;
        const int maxFails = 100;

        PinML allPins("AllPins");
        PinML logPins("PG_SE_P1_P0 + PG_SE_P3_P2 + PG_SE_P6_P4 + PG_SE_P5_P4");
        int numPins = logPins.GetNumPins();
        int pinIdx[numPins];

        //                 |        Port1           |  |        Port 3          |  |     Port 6    |  |Port 4|
        // int pinIdx[27] = { 10,11,12,13,14,15,16,17,18, 30,31,32,33,34,35,36,37,38, 55,56,57,58,59,60, 52,53,51 };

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
    cout << endl << "End of MP Per test channel Walking Fail test" << endl;
}

#endif

#if TEST_NONCONTIGUOUSBURST_KEEPALIVE_NO_SHORT_SEGMENTS

TEST(MPTestNonContiguousBurstWithKeepAlive_NoShortSegments)
{
    cout << endl << "Start of MP Non Contiguous Burst; No Short Segments tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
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
                CHECK(patternInfo.VecOffset[*siteItr][1] == 7);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 97);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 140);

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

                CHECK_EQUAL("..............F...............................................", patternPinInfo.DatalogChar[*siteItr][0]);
                CHECK_EQUAL("..............F.F.............................................", patternPinInfo.DatalogChar[*siteItr][1]);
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
    cout << endl << "End of MP Non Contiguous Burst; No Short Segments tests." << endl;
}

#endif

#if TEST_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS

TEST(MPTestNonContiguousBurstWithKeepAlive_ShortSegments)
{
    cout << endl << "Start of MP Non Contiguous Burst; With Short Segments tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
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

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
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
                CHECK(patternInfo.VecOffset[*siteItr][1] == 7);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 97);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 140);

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

                CHECK_EQUAL("..............F...............................................", patternPinInfo.DatalogChar[*siteItr][0]);
                CHECK_EQUAL("..............F.F.............................................", patternPinInfo.DatalogChar[*siteItr][1]);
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
    cout << endl << "End of MP Non Contiguous Burst; With Short Segments tests." << endl;
}

#endif

#if TEST_TC_OFF_TC_ON
TEST(MPTest_TC_OFF_TC_ON)
{
    cout << endl << "Start of MP TC_OFF TC_ON tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_Inhibit", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupInhibit");
    CHECK(setupObjects.Valid());

    cout << "--------------------------------------"  << endl;
    cout << "Performing WaitForPatternResult(TM_NOTEST) after Pattern Setup change" << endl;
    cout << "result should be TM_NOTEST" << endl;
    cout << "--------------------------------------"  << endl;
    TMResultM resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    if (resultM != TM_NOTEST) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                    << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                            : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                            : ((resultM[*siteItr] == TM_NOTEST) ? "TM_NOTEST"
                            : "TM_TIMEOUT")))
                    << ".  Expected = TM_NOTEST" << endl;
        }
    }

    FloatM period = DIGITAL.GetPeriod("WaveformTable0.T0");
    int period_factor[] = {1, 2, 4, 8, 16, 32, 64, 128};
    IntS MinorId (100);

    for(int per_idx = 0; per_idx < sizeof(period_factor) / sizeof(int); per_idx++)
    {
        DIGITAL.AdjustPeriod ("WaveformTable0.T0", FloatM(period*period_factor[per_idx]));
        FloatM periodM = DIGITAL.GetPeriod("WaveformTable0.T0");
        double period = periodM[*(ActiveSites.Begin())] * 1e9;
 
        cout << "-----------------------------------------------" << endl;
        cout << "  Setting vector period value to: " << period << "nS (DEC/REP: " << period_factor[per_idx] << ")" << endl;
        cout << "-----------------------------------------------" << endl;

        PinML pins("AllPins");
        BoolM status;
        UnsignedM cycles;
        UnsignedM expectCycles;

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 01"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_01"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*16;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        TMResultM resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*0;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 02"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_02"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*1;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*15;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 03"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_03"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*2;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*14;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 04"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_04"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*15;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*1;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 05"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_05"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*16;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*0;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 06"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_06"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*15;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*1;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 07"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_07"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*14;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*2;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 08"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_08"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*2;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*14;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 09"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_09"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*1;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*15;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 10"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_10"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*15;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*1;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 11"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_11"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*3;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*13;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 12"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_12"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*2;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*14;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 32"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_32"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*12;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*4;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 33"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_33"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*50;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*42;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 34"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_34"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*12;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*4;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing TC_OFF TC_ON test 35"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th_Inhibit_35"));

        // check Read of per-site CYCLE_COUNTER
        expectCycles = 8*128;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);

        // check Read of per-site INHIBIT_CYCLE_COUNTER
        expectCycles = 8*62;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
        resultM = DLOG.Value (cycles, expectCycles, expectCycles, UTL_VOID, "Inhibit Cycle Count", UTL_VOID, UTL_VOID, MinorId);
        CHECK(resultM == TM_PASS);
    }

    cout << endl << "End of MP TC_OFF TC_ON tests" << endl << endl;

    if (RunTime.BreakpointActive("After_TC_OFF"))
        RunTime.Breakpoint("After_TC_OFF", "After TC_OFF\n");
}

#endif

#if TEST_COMPARE_MODE

TEST(MPTestCompareMode)
{
    cout << endl << "Start of MP Compare Mode tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_CompareMode", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupCompareMode");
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

    cout << endl << "End of MP Compare Mode tests" << endl << endl;
}

#endif

#if TEST_DUT_SAFE_MODE
TEST(MP_DUT_Safe_Mode)
{
    if(!IsSim()) {
        return;
    }

    std::cout << std::endl << std::endl << "Start of DUT Safe Mode EUT tests" << std::endl;
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    cout << "-------------------------------" << endl;
    cout << "  Performing DUT Safe Mode Test" << endl;
    cout << "-------------------------------" << endl;

    utl_IPinML iPins = UTL_GetInternalPinML("AllPins");
    iPins.SetFilter(getHwAttr());
    const LTXC::Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
    LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());


    // check to make sure that DUT Safe Mode is disabled
    for (SiteIter si = LoadedSites.Begin (); !si.End (); ++si) {
        for (utl_IPinMLIter iter = iPins.Begin(*si); !iter.End(); ++iter) {
            reg.setResource((*iter).GetTesterBusResourceItem());
            unsigned int data = reg.read(LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL);
            CHECK((data & LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL_SAFE_EN) == 0);
        }
    }

    UTL_ProcessEvent(UTL_END_TEST_EVENT); 

    // check to make sure that DUT Safe Mode is enabled
    for (SiteIter si = LoadedSites.Begin (); !si.End (); ++si) {
        for (utl_IPinMLIter iter = iPins.Begin(*si); !iter.End(); ++iter) {
            reg.setResource((*iter).GetTesterBusResourceItem());
            unsigned int data = reg.read(LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL);
            CHECK((data & LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL_SAFE_EN) == LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL_SAFE_EN);
        }
    }

    UTL_ProcessEvent(UTL_START_TEST_EVENT); 

    // check to make sure that DUT Safe Mode is disabled
    for (SiteIter si = LoadedSites.Begin (); !si.End (); ++si) {
        for (utl_IPinMLIter iter = iPins.Begin(*si); !iter.End(); ++iter) {
            reg.setResource((*iter).GetTesterBusResourceItem());
            unsigned int data = reg.read(LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL);
            CHECK((data & LTXC::PHX_MP1::SEG1::PAT::PE_DRV_CTL_SAFE_EN) == 0);
        }
    }

    std::cout << "End of DUT Safe Mode EUT tests" << std::endl;
}
#endif


#if TEST_DECIMATION_REPLICATION

TEST(MPTestDecimationReplication)
{
    cout << std::endl << std::endl << "Start of MP Decimation/Replication tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    const bool enableDlog = true;
    TMResultM resultM;
    DigitalPatternStatusM status;

    FloatM period = DIGITAL.GetPeriod("WaveformTable0.T0");
    int period_factor[] = {1, 2, 4, 8, 16, 32, 64, 128};

    //-------------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------

    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th1) with DEC/REP                  " << endl;
    cout << "------------------------------------------------------------" << endl;

    for(int per_idx = 0; per_idx < sizeof(period_factor) / sizeof(int); per_idx++) {
        DIGITAL.AdjustPeriod ("WaveformTable0.T0", FloatM(period*period_factor[per_idx]));
        FloatM periodM = DIGITAL.GetPeriod("WaveformTable0.T0");
        double period = periodM[*(ActiveSites.Begin())] * 1e9;
 
        cout << "    Setting vector period value to: " << period << "nS (DEC/REP: " << period_factor[per_idx] << ")" << endl;
	if (checkHWDecRepValue(pins, period_factor[per_idx]) == false)
	    CHECK(false);

        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(pins, resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("DecRep"))
            RunTime.Breakpoint("DecRep", StringS("After TestPattern(Th1) with DEC/REP\n"));
    }

    //-------------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------

    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th1) with KAP & DEC/REP            " << endl;
    cout << "------------------------------------------------------------" << endl;

    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));
    char buff[4096];

    for(int per_idx = 0; per_idx < sizeof(period_factor) / sizeof(int); per_idx++) {
        DIGITAL.AdjustPeriod ("WaveformTable0.T0", FloatM(period*period_factor[per_idx]));
        FloatM periodM = DIGITAL.GetPeriod("WaveformTable0.T0");
        double period = periodM[*(ActiveSites.Begin())] * 1e9;
 
        cout << "    Setting vector period value to: " << period << "nS (DEC/REP: " << period_factor[per_idx] << ")" << endl;

        for (int run_idx = 1; run_idx < 3; ++run_idx) {
	    sprintf (buff, "Pattern Run Index: %d", run_idx);
            resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
            DLOG.Functional(pins, resultM, StringS(buff), UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultM == TM_PASS);

            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCount(pins);
                CHECK(cycleCount == Th1CycleCount);
                if (cycleCount != Th1CycleCount) {
                    cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th1CycleCount << endl;
                }
            }

            Pattern kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKapMin");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            if (RunTime.BreakpointActive("DecRep"))
                RunTime.Breakpoint("DecRep", StringS("After TestPattern(Th1) with KAP & DEC/REP\n"));
        }

        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
    }
    DIGITAL.ClearActiveKeepAlivePattern();

    //-------------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------

    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th3) with Datalog & DEC/REP                  " << endl;
    cout << "------------------------------------------------------------" << endl;

    for(int per_idx = 0; per_idx < sizeof(period_factor) / sizeof(int); per_idx++) {
        DIGITAL.AdjustPeriod ("WaveformTable0.T0", FloatM(period*period_factor[per_idx]));
        FloatM periodM = DIGITAL.GetPeriod("WaveformTable0.T0");
        double period = periodM[*(ActiveSites.Begin())] * 1e9;
 
        cout << "    Setting vector period value to: " << period << "nS (DEC/REP: " << period_factor[per_idx] << ")" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS

        burstName = "Th3";
        const int maxFails = 10;
        resultM = DIGITAL.TestPattern(burstName, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(pins, resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        
        if (IsOnTester()) {
            CHECK(resultM == TM_FAIL);
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 2);
            if (numPatInfoRecs != 2)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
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
        } // if (IsOnTester())

        if (RunTime.BreakpointActive("DecRep"))
            RunTime.Breakpoint("DecRep", StringS("After TestPattern(Th3) with Datalog & DEC/REP\n"));
    }

    //-------------------------------------------------------------------------------------------------------------
    //-------------------------------------------------------------------------------------------------------------

    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th4) with IgnoreCount & DEC/REP              "   << endl;
    cout << "------------------------------------------------------------" << endl;

    for(int per_idx = 0; per_idx < sizeof(period_factor) / sizeof(int); per_idx++) {
        DIGITAL.AdjustPeriod ("WaveformTable0.T0", FloatM(period*period_factor[per_idx]));
        FloatM periodM = DIGITAL.GetPeriod("WaveformTable0.T0");
        double period = periodM[*(ActiveSites.Begin())] * 1e9;

        cout << "    Setting vector period value to: " << period << "nS (DEC/REP: " << period_factor[per_idx] << ")" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th4"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == Th4CycleCount);
            if (cycleCount != Th4CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th4CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("DecRep"))
            RunTime.Breakpoint("DecRep", StringS("After TestPattern(Th4) with IgnoreCount & DEC/REP\n"));
    }
    cout << endl << "End of MP Decimation/Replication tests" << endl;
}
#endif

#if TEST_JMP
TEST(MPTestJMP)
{
    cout << endl << "Start of MP JMP tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    TMResultM results;
    DigitalPatternStatusM digPatStatus;
    UnsignedM count;

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    std::vector<int> Labels;
    std::vector<int> StartVecs;
    std::vector<int> StopOffsets;

    std::vector<double> periods = {15e-9, 10e-9};
    for(auto itrPer(periods.begin()), etrPer(periods.end()); itrPer!=etrPer; ++itrPer) {

        double period(*itrPer);
        DIGITAL.AdjustPeriod ("WaveformTable0.T0", FloatM(period));
        std::stringstream perStr;
        perStr << " using period " << period << " sec";
    
        //--------------------------------------------------------
        // Verify bursts with
        // - start labels on mod 16 +/- 1 boundaries on 2nd pattern
        // - stop labels that give stopPageOffsets of 127 and 0 on 2nd pattern
        // - multiple JMP statements on 1st and 2nd pattern
        // - at least 128 vectors after last JMP target before stop vector
        // - minimum number of vectors on 3rd pattern
        //--------------------------------------------------------
        const int numVecsPat20(322+2+4+682);
        const int numVecsPat27( 82+2+4+928); // used for startVecs 0-79
        const int numVecsPat21(322+2+4+688); // used for startVecs 80-129
        const int numVecsPat22(4);
        const int numVecsBurst(numVecsPat20 + numVecsPat21 + numVecsPat22);

        for(int startVec(0); startVec <= 128; startVec+=16) {
            int stopOffset((startVec/16)*16);
            std::vector<int> startOffsets = { 0, 1, 15 };
            for(auto itrSTO(startOffsets.begin()), etrSTO(startOffsets.end()); itrSTO!=etrSTO; ++itrSTO) {
                int startVecWithOffset(startVec + *itrSTO);
                for(int stopVec(383); stopVec <= 384; ++stopVec) {
                    int stopVecWithOffset(stopOffset + stopVec);

                    std::stringstream burst;
                    burst << "Th21_" 
                          << std::setfill('0') << std::setw(4) 
                          << startVecWithOffset << "_" 
                          << std::setfill('0') << std::setw(4) 
                          << stopVecWithOffset;

                    int numVecsThisBurst(numVecsBurst);
                    numVecsThisBurst -= (startVecWithOffset+1);
                    numVecsThisBurst -= (numVecsPat21-stopVecWithOffset+1);
                    
                    // Setup for DSP-Capture
                    int num_words = 8*(numVecsThisBurst);
                    UnsignedM1D expected_data(num_words);
                    
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        int data(-1);
                        int patNum(20);
                        UTL::SITE site_no = *siteItr;
                        for (int ii=0; ii<expected_data.GetSize(); ++ii) {
                            if((ii%8) == 0) 
                                ++data;
                            if(patNum==20) {
                                if(data == 322) // vector 321 JMP 325
                                    data = 325;
                                else if(data == 327) // vector 326 JMP 328
                                    data = 328;
                                else if(data == 332) // vector 331 JMP 333
                                    data = 333;
                                if(data >= 1017) { // end of Pat20
                                    if(startVec < 80)
                                        patNum = 27;
                                    else
                                        patNum=21;
                                    data=0;
                                }
                            }
                            if(patNum==27) {
                                if(data<startVecWithOffset) {
                                    data = startVecWithOffset;
                                }
                                else if(data == 82) // vector 81 JMP 85
                                    data = 85;
                                else if(data == 87) // vector 86 JMP 88
                                    data = 88;
                                else if(data == 92) // vector 81 JMP 93
                                    data = 93;
                                if(data >= (stopVecWithOffset+1)) { // end of Pat27
                                    patNum=22;
                                    data=0;
                                }
                            }
                            if(patNum==21) {
                                if(data<startVecWithOffset) {
                                    data = startVecWithOffset;
                                }
                                else if(data == 322) // vector 321 JMP 325
                                    data = 325;
                                else if(data == 327) // vector 326 JMP 328
                                    data = 328;
                                else if(data == 332) // vector 331 JMP 333
                                    data = 333;
                                if(data >= (stopVecWithOffset+1)) { // end of Pat21
                                    patNum=22;
                                    data=0;
                                }
                            }
                            // Pat22 just executes from vector 0 to 3
                            expected_data[site_no][ii] = (data & 0x3ff);
                        }
                    }
                    
                    UnsignedM expected_word_count(num_words);
                    UTL::PinML dsp_pins("PG_SE_P1_P0+P1CP");
                    StringS cap_ref ("CAP_REF");
                    DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);
                    DIGITAL.StartCapture (cap_ref);

                    StringS DlogComment(burst.str().c_str());
            
                    cout << "----------------------------------------" << endl;
                    cout << "  Performing " << burst.str() << perStr.str() << endl;
                    cout << "----------------------------------------" << endl;
            
                    DIGITAL.StartPattern(StringS(burst.str().c_str()), true);
                    results = DIGITAL.WaitForPatternResult(TM_PASS);
                    CHECK(results == TM_PASS);
            
                    DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_IDLE);
                    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, digPatStatus);
                    DIGITAL.AbortPattern();
            
                    UnsignedM CycleCount;
                    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, num_words);
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                        CHECK_EQUAL(num_words, CycleCount[*siteItr]);
            
                    // Check DSP capture results
                    TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
                    CHECK(capture_result == TM_PASS);
            
                    if (RunTime.BreakpointActive("AfterTh21"))
                        RunTime.Breakpoint("AfterTh21", burst.str().c_str());
                }
            }
        }

        //--------------------------------------------------------
        // Verify bursts with
        // - a single pattern
        // - start and stop labels that exercise mod 16 and mod 128 boundaries
        // - no JMP statements
        //--------------------------------------------------------
        StartVecs = { 0, 1, 15, 16, 17 };
        StopOffsets = { 3, 15, 126, 127, 128 };
        for(auto itrST(StartVecs.begin()), etrST(StartVecs.end()); itrST!=etrST; ++itrST) {
            for(auto itrSP(StopOffsets.begin()), etrSP(StopOffsets.end()); itrSP!=etrSP; ++itrSP) {
                
                int startVec(*itrST);
                int stopOffset(*itrSP);
                int stopVec(startVec+stopOffset);
                
                std::stringstream burst;
                burst << "Th22_" << std::setfill('0') << std::setw(3) << startVec << "_" << std::setfill('0') << std::setw(3) << stopVec;

                cout << "----------------------------------------" << endl;
                cout << "  Performing " << burst.str() << perStr.str() << endl;
                cout << "----------------------------------------" << endl;

                // Setup stuff for DSP-Capture
                int num_words = 8*(stopOffset+1);
                UnsignedM1D expected_data(num_words);
                
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    int data(-1);
                    UTL::SITE site_no = *siteItr;
                    for (int ii=0; ii<expected_data.GetSize(); ++ii) {
                        if((ii%8) == 0) 
                            ++data;
                        expected_data[site_no][ii] = (data+startVec & 0x3ff);
                    }
                }

                UnsignedM expected_word_count(num_words);

                UTL::PinML dsp_pins("PG_SE_P1_P0+P1CP");
                StringS cap_ref ("CAP_REF");
                DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);
                DIGITAL.StartCapture (cap_ref);
                
                DIGITAL.StartPattern(StringS(burst.str().c_str()), true);
                results = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(results == TM_PASS);
                
                DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_IDLE);
                CHECK_EQUAL(DIGITAL_PATTERN_IDLE, digPatStatus);
                DIGITAL.AbortPattern();
                
                UnsignedM CycleCount;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, num_words);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    CHECK_EQUAL(num_words, CycleCount[*siteItr]);
                
                // Check DSP capture results
                TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
                CHECK(capture_result == TM_PASS);
                
                if (RunTime.BreakpointActive("AfterTh22"))
                    RunTime.Breakpoint("AfterTh22", burst.str().c_str());
            }
        }

        //--------------------------------------------------------
        // Verify a pattern with
        // - start labels that exercise mod 16 and mod 128 boundaries
        // - multiple JMP statements
        //--------------------------------------------------------
        const int numVecsPat25(322+2+4+684);
        Labels = {0,1,15,16,17,126,127,128,129};
        for (auto itr(Labels.begin()), etr(Labels.end()); itr!=etr; ++itr) {
            
            int startVec(*itr);
            std::stringstream burst;
            burst << "Pat25.LB_" << std::setfill('0') << std::setw(4) << startVec;
            
            // Setup stuff for DSP-Capture
            int num_words = 8*(numVecsPat25-startVec);
            UnsignedM1D expected_data(num_words);
            
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int data(-1);
                UTL::SITE site_no = *siteItr;
                for (int ii=0; ii<expected_data.GetSize(); ++ii) {
                    if((ii%8) == 0) 
                        ++data;
                    if(data<startVec)
                        data = startVec;
                    else if(data == 322) // vector 321 JMP 325
                        data = 325;
                    else if(data == 327) // vector 326 JMP 328
                        data = 328;
                    else if(data == 332) // vector 331 JMP 333
                        data = 333;
                    expected_data[site_no][ii] = (data & 0x3ff);
                }
            }

            UnsignedM expected_word_count(num_words);
            UTL::PinML dsp_pins("PG_SE_P1_P0+P1CP");
            StringS cap_ref ("CAP_REF");
            DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);
            DIGITAL.StartCapture (cap_ref);

            StringS DlogComment(burst.str().c_str());
            
            cout << "----------------------------------------" << endl;
            cout << "  Performing " << burst.str() << perStr.str() << endl;
            cout << "----------------------------------------" << endl;
            
            DIGITAL.StartPattern(StringS(burst.str().c_str()), true);
            results = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(results == TM_PASS);
            
            DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_IDLE);
            CHECK_EQUAL(DIGITAL_PATTERN_IDLE, digPatStatus);
            DIGITAL.AbortPattern();
            
            UnsignedM CycleCount;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, num_words);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                CHECK_EQUAL(num_words, CycleCount[*siteItr]);
            
            // Check DSP capture results
            TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
            CHECK(capture_result == TM_PASS);
            
            if (RunTime.BreakpointActive("AfterPat25.label"))
                RunTime.Breakpoint("AfterPat25.label", burst.str().c_str());
        }

        //--------------------------------------------------------
        // Verify a pattern with
        // - start labels that exercise mod 16 and mod 128 boundaries
        // - a single JMP statement
        // Note: This test fails at label 127 with U5.1.DEV.SJ20150722 or earlier builds.
        //--------------------------------------------------------
        const int numVecsPat26(322+139);
        Labels = {0,1,15,16,17,126,127,128,129};
        for (auto itr(Labels.begin()), etr(Labels.end()); itr!=etr; ++itr) {
            
            int startVec(*itr);
            std::stringstream burst;
            burst << "Pat26.LB_" << std::setfill('0') << std::setw(3) << startVec;
            
            // Setup stuff for DSP-Capture
            int num_words = 8*(numVecsPat26-startVec);
            UnsignedM1D expected_data(num_words);
            
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int data(-1);
                UTL::SITE site_no = *siteItr;
                for (int ii=0; ii<expected_data.GetSize(); ++ii) {
                    if((ii%8) == 0) 
                        ++data;
                    if(data<startVec)
                        data = startVec;
                    else if(data == 322) // vector 321 JMP 325
                        data = 325;
                    expected_data[site_no][ii] = ((data) & 0x3ff);
                }
            }

            UnsignedM expected_word_count(num_words);
            UTL::PinML dsp_pins("PG_SE_P1_P0+P1CP");
            StringS cap_ref ("CAP_REF");
            DIGITAL.DefineParallelCapture(dsp_pins, cap_ref, num_words);
            DIGITAL.StartCapture (cap_ref);

            StringS DlogComment(burst.str().c_str());
            
            cout << "----------------------------------------" << endl;
            cout << "  Performing " << burst.str() << perStr.str() << endl;
            cout << "----------------------------------------" << endl;
            
            DIGITAL.StartPattern(StringS(burst.str().c_str()), true);
            results = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(results == TM_PASS);
            
            DIGITAL.ReadPatternStatus(digPatStatus, DIGITAL_PATTERN_IDLE);
            CHECK_EQUAL(DIGITAL_PATTERN_IDLE, digPatStatus);
            DIGITAL.AbortPattern();
            
            UnsignedM CycleCount;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, num_words);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                CHECK_EQUAL(num_words, CycleCount[*siteItr]);
            
            // Check DSP capture results
            TMResultM capture_result = CheckCaptureData (cap_ref, expected_word_count, expected_data);
            CHECK(capture_result == TM_PASS);
            
            if (RunTime.BreakpointActive("AfterPat26.label"))
                RunTime.Breakpoint("AfterPat26.label", burst.str().c_str());
        }
    }
    cout << endl << "End of MP JMP tests" << endl;
}

#endif

#if TEST_BURST_NEG
TEST(MPTestBurstNeg)
{
    cout << endl << "Start of MP Burst negative tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    cout << "-----------------------------------------------------------" << endl;
    cout << "  Performing StartPattern(Th9) flag loop, Start another burst for error check  " << endl;
    cout << "-----------------------------------------------------------" << endl;

    DIGITAL.StartPattern(StringS("Th9")); // start an infinite pattern burst based on a Flag loop
    TIME.Wait(0.05);
    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK(status == DIGITAL_PATTERN_RUNNING);
    DIGITAL.StartPattern(StringS("Th2")); // start another pattern to get the error message.

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th9) flag loop, Start another burst for error check\n"));

    // Make sure that the attempt to start another pattern did not interupt the existing one.
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK(status == DIGITAL_PATTERN_RUNNING);

    DIGITAL.AbortPattern();
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    cout << endl << "End of MP Burst negative tests" << endl;
}

#endif

#if TEST_FLAGS_NEG
TEST(MPTestFlagsNeg)
{
    cout << endl << "Start of MP Flags negative tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM1D useqFlags;
        if (IsSim()) {
            DIGITAL.ReadFlag(pins, DIGITAL_FLAG_USEQ_F1, useqFlags, UTL_VOID);
            DIGITAL.ReadFlag(pins, DIGITAL_FLAG_USEQ_F2, useqFlags, UTL_VOID);
            DIGITAL.ReadFlag(pins, DIGITAL_FLAG_USEQ_F3, useqFlags, UTL_VOID);
        }
    }
    cout << endl << "End of MP Flags negative tests" << endl;
}

#endif

#if TEST_ILLEGAL_SOT
TEST(MPTestIllegalSot)
{
    if(!IsEUT())
        return;

    cout << endl << "Start of MP Illegal SOT tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    // should generate error messages
    UnitTestSetupObjects setupObjects("TestGroup_IllegalSOT", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupIllegalSOT");
    CHECK(setupObjects.Valid());

    std::vector<const char*> FailBursts = {
        "Th30_JMP_Fail_01",           // fails "minimum of 128 vectors after the jump-to label"
        "Th30_JMP_Fail_02",           // jumps to a label outside the vectors executed by this burst
        "Th30_JMP_Fail_03",           // jumps to a label in a different pattern
        "Th30_CJMP_Fail_01",          // fails "minimum of 128 vectors after the jump-to label"
        "Th30_CJMP_Fail_02",          // jumps to a label outside the vectors executed by this burst
        "Th30_CJMP_Fail_03",          // jumps to a label in a different pattern
        "Th30_ENDLOOP_CPU_Fail_01",   // fails "minimum of 128 vectors after the jump-to label"
        "Th30_ENDLOOP_CPU_Fail_02",   // ENDLOOP_CPU fails "must be within the vectors executed by a burst." FIXME this error condition is not detected. See SPR159152.
        "Th30_ENDLOOP_CPU_Fail_03" }; // LOOP_CPU fails "must be within the vectors executed by a burst"

    // should generate error messages
    for(auto itr(FailBursts.begin()), etr(FailBursts.end()); itr != etr; ++itr)
        DIGITAL.StartPattern(StringS(*itr));

    std::vector<const char*> PassBursts = {
        "Th30_JMP_Pass_01",           // only has 127 vectors after the jump-to label but is last pattern in burst
        "Th30_JMP_Pass_02",           // passes "minimum of 128 vectors after the jump-to label"
        "Th30_CJMP_Pass_01",          // only has 127 vectors after the jump-to label but is last pattern in burst
        "Th30_CJMP_Pass_02",          // passes "minimum of 128 vectors after the jump-to label"
        "Th30_ENDLOOP_CPU_Pass_01",   // only has 127 vectors after the jump-to label but is last pattern in burst
        "Th30_ENDLOOP_CPU_Pass_02" }; // passes "minimum of 128 vectors after the jump-to label"

    // should not generate error messages
    for(auto itr(PassBursts.begin()), etr(PassBursts.end()); itr != etr; ++itr)
        DIGITAL.StartPattern(StringS(*itr)); 

    cout << endl << "End of MP Illegal SOT tests" << endl;
}

#endif

#if TEST_KEEPALIVE_LOOP
TEST(MPTestKeepAliveLoop)
{
    if(IsEUT())
        return;

    cout << endl << "Start of MP Keep Alive Loop tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    DIGITAL.SetTimeout(1);

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    Pattern kap;

    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing ExecutePattern(Pat1) with KeepAlive pattern PatKapLoop"   << endl;
    cout << "--------------------------------------------------------------"   << endl;

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.ExecutePattern(StringS("Pat1"));
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop"));

    DIGITAL.ExecutePattern(StringS("Pat1"));
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "PatKapLoop");

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("Pat1 with PatKapLoop before VI.StartMeasure\n"));

    PinM drivePin("P0D4");
    PinM comparePin("P1D4");
    FloatM vil = DIGITAL.GetVil(drivePin);
    FloatM vih = DIGITAL.GetVih(drivePin);
    FloatM vref = DIGITAL.GetVref(comparePin); // DriveOff, VTT termination
    if (IsSim()) {
        vil = 0.0;
        vih = 2.0;
        vref = 1.0;

    }

    VI.Connect(comparePin, VI_TO_DUT, VI_MODE_VM);
        
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("Pat1 with PatKapLoop after VI.Connect\n"));

    unsigned int numSamples = 1000;

    FloatM fractionHigh(0.8); // pattern has ratio of 4 highs to 1 low -> 4/(4+1) = 0.8
    FloatM voltageRange(vih-vil);
    FloatM expValue = (fractionHigh*voltageRange+vref)/2.0;
    FloatM tolerance(0.05*voltageRange);
    FloatM loLimit = expValue - tolerance;
    FloatM hiLimit = expValue + tolerance;

    VI.StartMeasure( comparePin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("Pat1 with PatKapLoop after VI.StartMeasure\n"));

    FloatM resultV;
    VI.ReadMeasureAverage(comparePin, resultV, expValue);

	IntS MinorId (300);
    resultM = DLOG.Value (comparePin, resultV, loLimit, hiLimit, UTL_VOID, "KAP VI Meas", UTL_VOID, UTL_VOID, MinorId);
    CHECK(resultM == TM_PASS);

    VI.Disconnect(comparePin);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("Pat1 with PatKapLoop after VI.ReadMeadureAverage\n"));

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();

    cout << endl << "End of MP Keep Alive with pattern PatKapLoop tests" << endl;
}

#endif

#if TEST_KEEPALIVE_NEG
TEST(MPTestKeepAliveNeg)
{
    if(IsEUT())
        return;

    cout << endl << "Start of MP Keep Alive Negative tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    DIGITAL.SetTimeout(1);

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    Pattern kap;

    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing ExecutePattern(Pat1) without KeepAlive pattern"   << endl;
    cout << "--------------------------------------------------------------"   << endl;

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.ExecutePattern(StringS("Pat1"));
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    // Verify OK to set any KAP pattern while pattern status is not DIGITAL_PATTERN_KAP
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop")); // expect no error message
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));  // expect no error message
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop")); // expect no error message

    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing ExecutePattern(Pat1) with KeepAlive pattern PatKapLoop"   << endl;
    cout << "--------------------------------------------------------------"   << endl;

    DIGITAL.ExecutePattern(StringS("Pat1"));
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "PatKapLoop");

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("Pat1 with PatKapLoop before VI.StartMeasure\n"));

    // Verify OK to set the same KAP pattern while pattern status = DIGITAL_PATTERN_KAP
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop")); // expect no error message

    // The error message should not occur here.
    DIGITAL.ExecutePattern(StringS("Pat1"));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    // Verify error after setting a different KAP pattern while pattern status = DIGITAL_PATTERN_KAP
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin")); // expect no error message
    
    // The error message should occur here.
    DIGITAL.ExecutePattern(StringS("Pat1"));
    DIGITAL.AbortPattern();

    // The error message should not occur here.
    DIGITAL.ExecutePattern(StringS("Pat1"));

    // Note that DIGITAL.SetActiveKeepAlivePattern() to a different KAP pattern succeeded
    // even though DIGITAL.ExecutePattern() found it to be illegal.
    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "PatKapMin");

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    // Transition from Pat1 to Pat2
    // The error message should not occur here.
    DIGITAL.ExecutePattern(StringS("Pat2"));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    // Verify that user can switch KAP provided they use AbortPattern in between.
    DIGITAL.AbortPattern();
    
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    // Verify OK to set the same KAP pattern while pattern status = DIGITAL_PATTERN_KAP
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop")); // expect no error message

    // The error message should not occur here.
    DIGITAL.ExecutePattern(StringS("Pat1"));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();

    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing ExecutePattern(Th0) without KeepAlive pattern"   << endl;
    cout << "--------------------------------------------------------------"   << endl;

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.ExecutePattern(StringS("Th0"));
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    // Verify OK to set any KAP pattern while pattern status is not DIGITAL_PATTERN_KAP
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop")); // expect no error message
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin"));  // expect no error message
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop")); // expect no error message

    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing ExecutePattern(Th0) with KeepAlive pattern PatKapLoop"   << endl;
    cout << "--------------------------------------------------------------"   << endl;

    DIGITAL.ExecutePattern(StringS("Th0"));
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "PatKapLoop");

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("Th0 with PatKapLoop before VI.StartMeasure\n"));

    // Verify OK to set the same KAP pattern while pattern status = DIGITAL_PATTERN_KAP
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapLoop")); // expect no error message

    // The error message should not occur here.
    DIGITAL.ExecutePattern(StringS("Th0"));

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    // Verify error after setting a different KAP pattern while pattern status = DIGITAL_PATTERN_KAP
    DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKapMin")); // expect no error message
    
    // The error message should occur here.
    DIGITAL.ExecutePattern(StringS("Th0"));
    DIGITAL.AbortPattern();

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();

    cout << endl << "End of MP Keep Alive Negative tests" << endl;
}

#endif

#if TEST_STOP_INFO
TEST(MPTestStopInfo)
{
    if(IsEUT())
        return;

    cout << endl << "Start of MP Stop Info tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    DIGITAL.SetTimeout(1);

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    std::vector<StopInfoStruct> stopInfoStructs;
    stopInfoStructs = {
        //                                          cyc    vec    src num fail
        // Burst               Pat     Res          cnt    off   line rec  cnt
        // ------------------  -----   -------   ------  -----   ---- --- ----
        { "Th_StopFail_00_1", "Pat35", TM_FAIL,      24,     2,    79,  1,   0 },
        { "Th_StopFail_01_1", "Pat35", TM_FAIL,      24,     6,   125,  1,   1 },
        { "Th_StopFail_10_1", "Pat36", TM_FAIL,    2928,   365,  4073,  1,   0 },
        { "Th_StopFail_11_1", "Pat36", TM_FAIL,    2928,   731,  8102,  1,   1 },
        { "Th_StopFail_00_2", "Pat36", TM_FAIL,    2928,   365,  4073,  1,   0 },
        { "Th_StopFail_01_2", "Pat36", TM_FAIL,    2928,   731,  8102,  1,   1 },
        { "Th_StopIdle_00_1", "Pat35", TM_PASS,      24,    10,   171,  1,   0 },
        { "Th_StopIdle_01_1", "Pat35", TM_FAIL,      24,    14,   217,  1,   1 },
        { "Th_StopIdle_10_1", "Pat36", TM_PASS,    2928,  1097, 12131,  1,   0 },
        { "Th_StopIdle_11_1", "Pat36", TM_FAIL,    2928,  1463, 16160,  1,   1 },
        { "Th_StopIdle_00_2", "Pat36", TM_PASS,    2928,  1097, 12131,  1,   0 },
        { "Th_StopIdle_01_2", "Pat36", TM_FAIL,    2928,  1463, 16160,  1,   1 }
    };
        
    TMResultM resultM;
    DigitalPatternStatusM status;
    const int maxFails = 10;

    for(auto itr(stopInfoStructs.begin()), etr(stopInfoStructs.end()); itr != etr; ++itr) {
        StopInfoStruct stopInfoStruct(*itr);
        StringS burst(stopInfoStruct.Burst);

        StringS expSourceFile(stopInfoStruct.expSourceFile);
        TMResultM expResultM(stopInfoStruct.expResultM);
        int expCycCnt(stopInfoStruct.expCycCnt);
        int expVecOffset(stopInfoStruct.expVecOffset);
        int expSourceLine(stopInfoStruct.expSourceLine);
        int expNumRecords(stopInfoStruct.expNumRecords);
        int expFailingPinsCount(stopInfoStruct.expFailingPinsCount);

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing TestPattern(" <<  burst << ")"  << endl;
        cout << "--------------------------------------------------------------"   << endl;

        resultM = DIGITAL.TestPattern(burst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, expResultM);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == expResultM);
        if (resultM != expResultM) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                         : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = " << expResultM << endl;
            }
        }

        Breakpoint("After ExecutePattern TEST_STOP_INFO.");

        if (IsOnTester()) {

            int32 cycleCount = getTotalCycleCount(pins);
            CHECK(cycleCount == expCycCnt);
            if (cycleCount != expCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expCycCnt << endl;
            }

            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

                CHECK(patternPinInfo.NumRecords[*siteItr] == expNumRecords);
                if (patternPinInfo.NumRecords[*siteItr] != expNumRecords) { 
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << expNumRecords << endl;
                }
                else {
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == expFailingPinsCount);
                    if (patternPinInfo.FailingPinsCount[*siteItr][0] != expFailingPinsCount) {
                        cout << "patternPinInfo.FailingPinsCount[" << *siteItr << "][0] = " << patternPinInfo.FailingPinsCount[*siteItr][0];
                        cout << ".  Expected = " << expFailingPinsCount << endl;
                    }
                    else {
                        if(expFailingPinsCount) {
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == false); // true: pass
                        }
                        else {
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                        }
                    }
                }
            }

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == expResultM);
                if(patternInfo.Result[*siteItr] != expResultM) {
                    cout << "patternInfo.Result[" << *siteItr << "] = " << patternInfo.Result[*siteItr];
                    cout << ".  Expected = " << expResultM << "." << endl;
                }

                CHECK(patternInfo.VecOffset[*siteItr] == expVecOffset);
                if(patternInfo.VecOffset[*siteItr] != expVecOffset) {
                    cout << "patternInfo.VecOffset[" << *siteItr << "] = " << patternInfo.VecOffset[*siteItr];
                    cout << ".  Expected = " << expVecOffset << "." << endl;
                }

                CHECK(patternInfo.SourceFile[*siteItr] == expSourceFile);
                if (patternInfo.SourceFile[*siteItr] != expSourceFile) { 
                    cout << "patternInfo.SourceFile[" << *siteItr << "] = " << patternInfo.SourceFile[*siteItr];
                    cout << ".  Expected = " << expSourceFile << endl;
                }

                CHECK(patternInfo.SourceLine[*siteItr] == expSourceLine);
                if(patternInfo.SourceLine[*siteItr] != expSourceLine) {
                    cout << "patternInfo.SourceLine[" << *siteItr << "] = " << patternInfo.SourceLine[*siteItr];
                    cout << ".  Expected = " << expSourceLine << "." << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterBurstStopInfo"))
                RunTime.Breakpoint("AfterBurstStopInfo", burst);
        }
    }

    cout << endl << "End of MP Stop Info tests" << endl;
}

#endif

#if TEST_BURST_ABORT_ON_TIMEOUT_TEST
TEST(MPPatternBurstAbortUponTimeoutTest)
{
    if(IsEUT())
        return;

    cout << endl << "Start of MP Pattern Burst Abort Upon Timeout test" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetTimeout(0.1);
    TMResultM resultM;
    const bool enableDlog = true;
    Sites SavedSites = ActiveSites;
    DigitalPatternStatusM patternStatus;

    cout << "--------------------------------------"  << endl;
    cout << "  Performing TestPattern(PatInfLoop) with ActiveSites" << endl;
    cout << "--------------------------------------"  << endl;

    // When an active site is found to timeout it's pattern sequencer is stopped for loaded sites
    //
    resultM = DIGITAL.TestPattern(StringS("PatInfLoop"), enableDlog, TM_TIMEOUT);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                    RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_TIMEOUT, resultM);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After PatInfLoop\n"));

    // Make sure that loaded sites are idle
    RunTime.SetActiveSites(LoadedSites);
    DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, patternStatus);
    RunTime.SetActiveSites(SavedSites);

    // Run one active site at a time
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {

        RunTime.SetActiveSites(*siteItr);

        cout << "--------------------------------------"  << endl;
        cout << "  Performing TestPattern(PatInfLoop) with active site = " << *siteItr << endl;
        cout << "--------------------------------------"  << endl;

        // When an active site is found to timeout it's pattern sequencer is stopped for loaded sites
        //
        resultM = DIGITAL.TestPattern(StringS("PatInfLoop"), enableDlog, TM_TIMEOUT);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                        RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_TIMEOUT);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After PatInfLoop\n"));

        // Make sure that loaded sites are idle
        RunTime.SetActiveSites(LoadedSites);
        DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
        CHECK_EQUAL(DIGITAL_PATTERN_IDLE, patternStatus);
        RunTime.SetActiveSites(*siteItr);
    }
    RunTime.SetActiveSites(SavedSites);

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    cout << endl << "End of MP Pattern Burst Abort Upon Timeout tests" << endl;
}

#endif

#if TEST_RESOURCE_REPORT

namespace {

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};

TEST(MPTestResourceReport1)
{
    if(!IsEUT())
        return;

    cout << endl << "Start of MP Resource Report SOT Test 1" << endl << endl;
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "DigSetup");
    CHECK(setupObjects.Valid());
    CheckReport("DigSetup");
}

TEST(MPTestResourceReport2)
{
    if(!IsEUT())
        return;

    cout << endl << "Start of MP Resource Report SOT Test 2" << endl << endl;
    UnitTestSetupObjects setupObjects("TestGroup_CompareMode", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupCompareMode");
    CHECK(setupObjects.Valid());
    CheckReport("PatternSetupCompareMode");
}

TEST(MPTestResourceReport3)
{
    if(!IsEUT())
        return;

    cout << endl << "Start of MP Resource Report SOT Test 3" << endl << endl;
    UnitTestSetupObjects setupObjects("TestGroup_Inhibit", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupInhibit");
    CHECK(setupObjects.Valid());
    CheckReport("PatternSetupInhibit");
}

#endif

#if TEST_ILLEGAL_BRANCH
TEST(MPTestIllegalBranch)
{
    if(!IsEUT())
        return;

    cout << endl << "Start of MP Illegal Branch tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    //--------------------------------------------------------------------------
    // Should generate error messages for bursts
    UnitTestSetupObjects setupObjects("TestGroup_IllegalBranch", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupIllegalBranch");
    CHECK(setupObjects.Valid());

    //--------------------------------------------------------------------------
    // Should not generate error messages
    std::vector<const char*> PassBursts = {
        "Th_BranchJmp_01_PASS",
        "Th_BranchCJmp_01_PASS",
        "Th_BranchLoopA_01_PASS",
        "Th_BranchLoopA_03_PASS",
        "Th_BranchCLoopA_01_PASS",
        "Th_BranchCLoopA_03_PASS",
        "Th_BranchLoopB_01_PASS",
        "Th_BranchLoopB_03_PASS",
        "Th_BranchCLoopB_01_PASS",
        "Th_BranchCLoopB_03_PASS",
        "Th_BranchLoopCpu_01_PASS",
        "Th_BranchLoopCpu_03_PASS",
    };

    for(auto itr(PassBursts.begin()), etr(PassBursts.end()); itr != etr; ++itr)
        DIGITAL.StartPattern(StringS(*itr)); 

    //--------------------------------------------------------------------------
    // Should generate error messages for bursts and patterns
    std::vector<const char*> FailBursts = {
        "Th_BranchJmp_02_FAIL",
        "Th_BranchJmp_03_FAIL",
        "PatBranchJmp",
        "PatBranchJmp_8192_ErrOnLastVecMinus1",
        "PatBranchJmp_8192_ErrOnLastVec",
        "PatBranchJmp_8193_ErrOnLastVecMinus1",
        "PatBranchJmp_8193_ErrOnLastVec",
        "Th_BranchJmp_2_pats_FAIL_PASS",
        "Th_BranchJmp_2_pats_FAIL_FAIL",
        "Th_BranchCJmp_02_FAIL",
        "Th_BranchCJmp_03_FAIL",
        "PatBranchCJmp",
        "Th_BranchLoopA_02_FAIL",
        "PatBranchLoopA",
        "Th_BranchCLoopA_02_FAIL",
        "PatBranchCLoopA",
        "Th_BranchLoopB_02_FAIL",
        "PatBranchLoopB",
        "Th_BranchCLoopB_02_FAIL",
        "PatBranchCLoopB",
        "Th_BranchLoopCpu_02_FAIL",
        "PatBranchLoopCpu",
    };

    for(auto itr(FailBursts.begin()), etr(FailBursts.end()); itr != etr; ++itr)
        DIGITAL.StartPattern(StringS(*itr));

    cout << endl << "End of MP Illegal Branch tests" << endl;
}

#endif


#if TEST_INC_MAPPING

int NumPatsLoaded = 0;

void vldCallback( unsigned int * vldStream, unsigned int len )
{
    
    // only interested in OPCODE packets at this time
    if ( ( *vldStream & 0xf0000000 ) == 0x60000000 ) {
	NumPatsLoaded++;

	// get # of opcodes
	int numOpCodes = (*vldStream & 0x00003fff) + 1; // zero based

    }
}


// This test verifies that a pattern will be reloaded if the timeset mapping for the
// pattern was modified.
TEST(TestDirtyReload)

{
    if (IsSim() == false) return;

    using namespace LTXC;
    using namespace MP;

    NumPatsLoaded = 0;
    
    MP_PatternLV::testPortRegisterVldCallback( &vldCallback );
    cout << endl << endl << "Start of TestDirtyReload test" << endl;

    {
        UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }

    EVO_TIPattern* tipat = (EVO_TIPattern*)TR_FindSymbol("PatIncrAliasMap1", EV_TI_PATTERN);
    CHECK(tipat != NULL);

    PatternLV* genpatlv = tipat->GetGenericPatternLVI(0);
    CHECK(genpatlv != NULL);
    EV_Pgid patPins = genpatlv->GetLVPins();

    EV_Cpgid cpgid = tipat->GetCpgid();
    int namespaceId = (int)cpgid;
    UTLDigitalSlice slice(0, 8);

    LTXC::MP::NSResourceAllocator *pResAlloc = LTXC::MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceId);
    const LTXC::MP::NSResourceAllocatorSlice *pResAllocSlice = (pResAlloc != NULL) ? pResAlloc->GetSlice(slice) : NULL;

    std::map<int, MP_DataLookUp>  pinToMPPinData;

    // get the original contents of the data lookup
    int numPins = 0;
    int* patPinList = patPins.GetPinList(numPins);
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
        int pgid = patPinList[pinIndex];
        pinToMPPinData[pgid] = pResAllocSlice->GetPatternData( pgid);
    }


    // Verifiy the patern was loaded
    CHECK_EQUAL(1, NumPatsLoaded);

    
    // load pattern with modified alias data, verify that this does not cause the original mapping to change.
    {
        UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrAliasMapEdit2_PatSetup");
        CHECK(setupObjects.Valid());
    }


    // Verifiy the patern was loaded
    CHECK_EQUAL(2, NumPatsLoaded);

    // get the new contents of the data lookup
    std::map<int, MP_DataLookUp>  newPinToMPPinData;
    numPins = 0;
    patPinList = patPins.GetPinList(numPins);
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
        int pgid = patPinList[pinIndex];
        newPinToMPPinData[pgid] = pResAllocSlice->GetPatternData( pgid);
    }


    // verify the original mappings did not change
    bool lookupModified = false;
    std::map<int, MP_DataLookUp>::iterator lookupIter;
    for (lookupIter = pinToMPPinData.begin(); lookupIter != pinToMPPinData.end(); lookupIter++) {
        int pgid = lookupIter->first;
        MP_DataLookUp newDataLookup = newPinToMPPinData[pgid];
        MP_DataLookUp dataLookup = lookupIter->second;
        MP_DataLookUp::iterator dataIter;
        for (dataIter = dataLookup.begin(); dataIter != dataLookup.end(); dataIter++) {
            unsigned int gcell = dataIter->first;
            unsigned char ltsa = dataIter->second;
            unsigned char newLtsa = newDataLookup[gcell];
            if (newLtsa != ltsa)
                lookupModified = true;
        }
    }
    CHECK(lookupModified == false);
    

    // switch back to original pattern, because the mapping did not change this will not cause the pattern to reload
    {
        UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrAliasMapEdit1_PatSetup");
        CHECK(setupObjects.Valid());
    }

    // Verifiy the patern was not re-loaded the original timeset mapping this the same as the original load
    CHECK_EQUAL(2, NumPatsLoaded);

    // get the new contents of the data lookup
    std::map<int, MP_DataLookUp>  newPinToMPPinData2;
    numPins = 0;
    patPinList = patPins.GetPinList(numPins);
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
        int pgid = patPinList[pinIndex];
        newPinToMPPinData2[pgid] = pResAllocSlice->GetPatternData( pgid);
    }

    // verify the contents of the lookup is different than the original lookup.
    lookupModified = false;
    for (lookupIter = pinToMPPinData.begin(); lookupIter != pinToMPPinData.end(); lookupIter++) {
        int pgid = lookupIter->first;
        MP_DataLookUp newDataLookup = newPinToMPPinData2[pgid];
        MP_DataLookUp dataLookup = lookupIter->second;
        MP_DataLookUp::iterator dataIter;
        for (dataIter = dataLookup.begin(); dataIter != dataLookup.end(); dataIter++) {
            unsigned int gcell = dataIter->first;
            unsigned char ltsa = dataIter->second;
            unsigned char newLtsa = newDataLookup[gcell];
            if (newLtsa != ltsa)
                lookupModified = true;
        }
    }
    CHECK(lookupModified == false);


    
    // Test RPTI lookup changes


    //    CurrentPatternLoadTransactionCount  =-1;
    {
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrRPTI1_PatSetup");
    CHECK(setupObjects.Valid());
    }

    EVO_TIPattern* tipat1 = (EVO_TIPattern*)TR_FindSymbol("PatIncrRepeatI1", EV_TI_PATTERN);
    CHECK(tipat1 != NULL);

    EV_Cpgid cpgid1 = tipat1->GetCpgid();
    int namespaceId1 = (int)cpgid1;


    LTXC::MP::NSResourceAllocator *pResAllocRptI = LTXC::MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceId1);
    const LTXC::MP::NSResourceAllocatorSlice *pResAllocSliceRptI = (pResAllocRptI != NULL) ? pResAllocRptI->GetSlice(slice) : NULL;
    CHECK(pResAllocSliceRptI != NULL);


    // get the original contents of the rpti lookup;
    const std::map<unsigned int, int> rptILookup = pResAllocSliceRptI->GetRPTIAddr();
            

    // Verify a pattern was loaded
    CHECK_EQUAL(3, NumPatsLoaded);

    // verify RPTI assignments
    int loadIndex =0;
    std::map<unsigned int, int>& globalRptIAddr = (std::map<unsigned int, int>&)pResAllocSliceRptI->GetRPTIAddr();
    CHECK_EQUAL(3, globalRptIAddr.size());

    loadIndex = globalRptIAddr[2200000-2];
    CHECK_EQUAL(loadIndex, 0);
    loadIndex = globalRptIAddr[2300000-2];
    CHECK_EQUAL(loadIndex ,1);
    loadIndex = globalRptIAddr[2800000-2];
    CHECK_EQUAL(loadIndex ,2);


    {
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrRPTI2_PatSetup");
    CHECK(setupObjects.Valid());
    }


    globalRptIAddr = (std::map<unsigned int, int>&)pResAllocSliceRptI->GetRPTIAddr();

     // verify the pattern was loaded.
    CHECK_EQUAL(4, NumPatsLoaded);

    // verify RPTI assignments
    CHECK_EQUAL(7, globalRptIAddr.size());
    loadIndex = globalRptIAddr[2200000-2];
    CHECK_EQUAL(loadIndex , 0);
    loadIndex = globalRptIAddr[2300000-2];
    CHECK_EQUAL(loadIndex , 1);
    loadIndex = globalRptIAddr[2800000-2];
    CHECK_EQUAL(loadIndex , 2);
    loadIndex = globalRptIAddr[1500000-2];
    CHECK_EQUAL(loadIndex , 3);
    loadIndex = globalRptIAddr[3300000-2];
    CHECK_EQUAL(loadIndex , 4);
    loadIndex = globalRptIAddr[3400000-2];
    CHECK_EQUAL(loadIndex , 5);
    loadIndex = globalRptIAddr[8300000-2];
    CHECK_EQUAL(loadIndex , 6);


    {
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrRPTI1_PatSetup");
    CHECK(setupObjects.Valid());
    }


    globalRptIAddr = (std::map<unsigned int, int>&)pResAllocSliceRptI->GetRPTIAddr();

    // verify no extra patterns loads occured when IncrRPTI1_PatSetup was run again (the orignal mapping
    // is unchanged for PatIncrRepeatI1
    CHECK_EQUAL(4, NumPatsLoaded);


    // verify RPTI assignments
    CHECK_EQUAL(7, globalRptIAddr.size());
    loadIndex = globalRptIAddr[2200000-2];
    CHECK_EQUAL(loadIndex , 0);
    loadIndex = globalRptIAddr[2300000-2];
    CHECK_EQUAL(loadIndex , 1);
    loadIndex = globalRptIAddr[2800000-2];
    CHECK_EQUAL(loadIndex , 2);
    loadIndex = globalRptIAddr[1500000-2];
    CHECK_EQUAL(loadIndex , 3);
    loadIndex = globalRptIAddr[3300000-2];
    CHECK_EQUAL(loadIndex , 4);
    loadIndex = globalRptIAddr[3400000-2];
    CHECK_EQUAL(loadIndex , 5);
    loadIndex = globalRptIAddr[8300000-2];
    CHECK_EQUAL(loadIndex , 6);



    // Test DirectionId lookup changes

    // CurrentPatternLoadTransactionCount  =-1;
    {
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrDirId1_PatSetup");
    CHECK(setupObjects.Valid());
    }


    // get the DirIds used by the PatIncrDirId1 pattern.
    EVO_TIPattern* tipatDirId1 = (EVO_TIPattern*)TR_FindSymbol("PatIncrDirId1", EV_TI_PATTERN);
    CHECK(tipatDirId1 != NULL);
    PatternLV* patlvDirId1 = tipatDirId1->GetGenericPatternLVI(0);
    std::vector<int> patDirIds1;
    std::vector<int> patDirIdusage;
    patlvDirId1->GetDirIds(patDirIds1, patDirIdusage);
    
    EV_Cpgid cpgidDirId1 = tipatDirId1->GetCpgid();
    int namespaceIdDirId1 = (int)cpgidDirId1;
    
    LTXC::MP::NSResourceAllocator *pResAllocDirId = LTXC::MP::RsrcAllocManager::Instance()->GetResourceAllocator(namespaceIdDirId1);
    const LTXC::MP::NSResourceAllocatorSlice *pResAllocSliceDirId = (pResAllocRptI != NULL) ? pResAllocDirId->GetSlice(slice) : NULL;
    CHECK(pResAllocSliceDirId != NULL);


    // Verify the pattern was loaded.
    CHECK_EQUAL(5, NumPatsLoaded);
    
    // get the mapping for the dirids for this pattern
    std::map<unsigned int, int> dirIdtoDirIndex;
    std::vector<int>::iterator dirIdIter;
    for (dirIdIter = patDirIds1.begin(); dirIdIter != patDirIds1.end(); dirIdIter++) {
        unsigned int dirId = *dirIdIter;
        int dirIdIndex = pResAllocSliceDirId->GetIOSMapEntryIndex(dirId);
        dirIdtoDirIndex[dirId] = dirIdIndex;
    }


    {
        // execute the PatIncrDirId2 pattern. This pattern causes the DirId mapping to be modified.
        UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrDirId2_PatSetup");
        CHECK(setupObjects.Valid());
    }

    // verify the pattern was loaded when IncrDirId2_PatSetup was executed.
    CHECK_EQUAL(6, NumPatsLoaded);


    // get the DirIds used by the PatIncrDirId2 pattern.
    EVO_TIPattern* tipatDirId2 = (EVO_TIPattern*)TR_FindSymbol("PatIncrDirId2", EV_TI_PATTERN);
    CHECK(tipatDirId2 != NULL);
    PatternLV* patlvDirId2 = tipatDirId2->GetGenericPatternLVI(0);
    std::vector<int> patDirIds2;
    patlvDirId2->GetDirIds(patDirIds2, patDirIdusage);
    

    
    // get the mapping for the dirids for this pattern
    std::map<unsigned int, int> dirIdtoDirIndex2;
    for (dirIdIter = patDirIds2.begin(); dirIdIter != patDirIds2.end(); dirIdIter++) {
        unsigned int dirId = *dirIdIter;
        int dirIdIndex = pResAllocSliceDirId->GetIOSMapEntryIndex(dirId);
        dirIdtoDirIndex2[dirId] = dirIdIndex;
    }

    // verify the mapping for the PatIncrDirId1 was modified by loading the PatIncrDirId2 pattern;
    bool mappingModified = false;
    for (dirIdIter = patDirIds1.begin(); dirIdIter != patDirIds1.end(); dirIdIter++) {
        unsigned int dirId = *dirIdIter;
        int dirIdIndex = pResAllocSliceDirId->GetIOSMapEntryIndex(dirId);
        int origDirIdIndex = dirIdtoDirIndex[dirId];
        if (dirIdIndex != origDirIdIndex)
            mappingModified = true;
    }
    CHECK_EQUAL(true, mappingModified);

    // update the mapping for the PatIncrDirId1 pattern
    // get the mapping for the dirids for this pattern
    dirIdtoDirIndex.clear();
    for (dirIdIter = patDirIds1.begin(); dirIdIter != patDirIds1.end(); dirIdIter++) {
        unsigned int dirId = *dirIdIter;
        int dirIdIndex = pResAllocSliceDirId->GetIOSMapEntryIndex(dirId);
        dirIdtoDirIndex[dirId] = dirIdIndex;
    }


    {
        // re-execute the original pattern and verify the pattern was reloaded because the dirid mapping changed.
        UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskTiming", "MaskLevels", "Levels0", "IncrDirId1_PatSetup");
        CHECK(setupObjects.Valid());
    }
    
    // verify the pattern was not reloaded after IncrDirId1_PatSetup was re-executed (the orignal mapping for 
    // PatIncrDirId1 was not modified by the IncrDirId1_PatSetup.
    CHECK_EQUAL(7, NumPatsLoaded);

    // verify the mapping for the original pattern did not change by reloading PatIncrDirId1 pattern
    for (dirIdIter = patDirIds1.begin(); dirIdIter != patDirIds1.end(); dirIdIter++) {
        unsigned int dirId = *dirIdIter;
        int dirIdIndex = pResAllocSliceDirId->GetIOSMapEntryIndex(dirId);
        int origDirIdIndex = dirIdtoDirIndex[dirId];
        CHECK_EQUAL(origDirIdIndex, dirIdIndex);
    }

    // verify the mapping for PatIncrDirId2 did not change by executing the PatIncrDirId1 pattern
    for (dirIdIter = patDirIds2.begin(); dirIdIter != patDirIds2.end(); dirIdIter++) {
        unsigned int dirId = *dirIdIter;
        int dirIdIndex = pResAllocSliceDirId->GetIOSMapEntryIndex(dirId);
        int origDirIdIndex = dirIdtoDirIndex2[dirId];
        CHECK_EQUAL(origDirIdIndex, dirIdIndex);
    }


}

#endif // TEST_INC_MAPPING

