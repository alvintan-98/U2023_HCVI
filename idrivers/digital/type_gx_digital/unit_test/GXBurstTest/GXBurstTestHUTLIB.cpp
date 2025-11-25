//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      GXBurstTestHUTLIB.cpp
//
// Description:
//      Enginerring unit test for testing GX PatternBurst operation based on Dmd PatternBurst.
//
//      GX Sequencer Micro Instruction coverage by different Th PatternBursts.
//           RPT:                         Th1,Th2, Th3, Th4, Th5, Th12, Th13, Th14, Th16
//           LOOP_CPU, ENDLOOP_CPU :                    Th8, Th11 
//           SETFLAG(F1), COND F1, CJGX LoopStart1:     Th9
//           SETFLAG(F2), COND F2, CJGX LoopStart2:     Th9
//           SETFLAG(F3), COND F3, CJGX LoopStart3:     Th9
//           SETFLAG(F1), COND F1, CJGX LoopStart1:     Th9
//           RPT_CPU                                    Th10
//           CLOOPA n, CENDLOOPA F1, SETFLAG(F2)        Th13,TH14,TH15
//           CLOOPB n, CENDLOOPB F2, SETFLAG(F3)        Th13,TH14,TH15
//           LOOPA n,  ENDLOOPA                         Th15
//           STOP_IDLE                                  Th17
//           STOP_FAIL                                  Th18
//           STOP_KA                                    Th19
//           USEQ
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include <unit_test/LtxUtso.h>

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "dev/UnisonDriver.h"
#include <cstdint>
#include <TIPattern.hxx>


// *****************************************************************************

// Set the environment variable GXBurstTestHUT_DEBUG before executing the test. (e.g., $ setenv GXBurstTestHUT_DEBUG 0x1; GXBurstTestEUTLIB.ut)
// BIT_0  = 0x0000000000000001 - To enable ENABLE_BURST_TEST
// BIT_1  = 0x0000000000000002 - To enable ENABLE_MATCH_LOOP_TEST
// BIT_2  = 0x0000000000000004 - To enable ENABLE_SCAN_TEST
// BIT_3  = 0x0000000000000008 - To enable ENABLE_JMPJSR_TEST
// BIT_4  = 0x0000000000000010 - To enable ENABLE_FAILLOG_TEST
// BIT_5  = 0x0000000000000020 - To enable ENABLE_FLAGS_TEST
// BIT_6  = 0x0000000000000040 - To enable ENABLE_DATALOG_TEST
// BIT_7  = 0x0000000000000080 - To enable ENABLE_CONDLOOP_TEST
// BIT_8  = 0x0000000000000100 - To enable ENABLE_KA_TEST
// BIT_9  = 0x0000000000000200 - To enable ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS_TEST
// BIT_10 = 0x0000000000000400 - To enable ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WIH_RPT_SHORT_SEGMENTS_TEST
// BIT_11 = 0x0000000000000800 - To enable ENABLE_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST_TEST
// BIT_12 = 0x0000000000001000 - To enable ENABLE_WALKING_FAIL_TEST
// BIT_13 = 0x0000000000002000 - To enable ENABLE_JSR_MSPG_TEST  
// BIT_14 = 0x0000000000004000 - To enable ENABLE_RPT_FW_BUG_TEST
// BIT_15 = 0x0000000000008000 - To enable ENABLE_BURST_ABORT_ON_TIMEOUT_TEST
// BIT_16 = 0x0000000000010000 - To enable ENABLE_TC_OFF_ON_TEST
// BIT_17 = 0x0000000000020000 - To enable ENABLE_COMPARE_MODE_TEST
// BIT_18 = 0x0000000000040000 - To enable ENABLE_JMPJSR_HWMS_TEST
// BIT_19 = 0x0000000000080000 - To enable ENABLE_MATCH_LOOP_HWMS_TEST
// BIT_20 = 0x0000000000100000 - To enable ENABLE_RPT_CPU_BUG_TEST
// BIT_21 = 0x0000000000200000 - To enable ENABLE_SPR166073_TEST
// BIT_22 = 0x0000000000400000 - To enable ENABLE_KA_BUG_TEST
// BIT_23 = 0x0000000000800000 - To enable ENABLE_SYSTEMCHECK_TEST
// BIT_24 = 0x0000000001000000 - To enable ENABLE_ENDOFTEST_EVENT
// BIT_25 = 0x0000000002000000 - To enable ENABLE_STARTENDMOD8_TEST
// BIT_26 = 0x0000000004000000 - To enable ENABLE_TESTBURST_NEGATIVE
// BIT_27 = 0x0000000008000000 - To enable ENABLE_JMPJSR_TEST_SPR165489
// BIT_28 = 0x0000000010000000 - To enable ENABLE_FAILLOG_TEST_BP (breakpoint in GXFailLogTest)
// BIT_29 = 0x0000000020000000 - To enable ENABLE_16CHANNELS_TEST
// BIT_30 = 0x0000000040000000 - To enable ENABLE_STOP_INFO_TEST
// BIT_31 = 0x0000000080000000 - To enable ENABLE_DUMP_INFO
// BIT_32 = 0x0000000100000000 - To enagle ENABLE_FRMTO_SPR166424_TEST

namespace {
    bool systemFail = false;
    bool testLastWaitForPatternResult = false;
    uint64_t hut_debug_code = 0;
    const uint64_t ENABLE_BURST_TEST                                               = 0x0000000000000001ULL;
    const uint64_t ENABLE_MATCH_LOOP_TEST                                          = 0x0000000000000002ULL;
    const uint64_t ENABLE_SCAN_TEST                                                = 0x0000000000000004ULL;
    const uint64_t ENABLE_JMPJSR_TEST                                              = 0x0000000000000008ULL;
    const uint64_t ENABLE_FAILLOG_TEST                                             = 0x0000000000000010ULL;
    const uint64_t ENABLE_FLAGS_TEST                                               = 0x0000000000000020ULL;
    const uint64_t ENABLE_DATALOG_TEST                                             = 0x0000000000000040ULL;
    const uint64_t ENABLE_CONDLOOP_TEST                                            = 0x0000000000000080ULL;
    const uint64_t ENABLE_KA_TEST                                                  = 0x0000000000000100ULL;
    const uint64_t ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS_TEST    = 0x0000000000000200ULL;
    const uint64_t ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WIH_RPT_SHORT_SEGMENTS_TEST = 0x0000000000000400ULL;
    const uint64_t ENABLE_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST_TEST              = 0x0000000000000800ULL;
    const uint64_t ENABLE_WALKING_FAIL_TEST                                        = 0x0000000000001000ULL;        
    const uint64_t ENABLE_JSR_MSPG_TEST                                            = 0x0000000000002000ULL;
    const uint64_t ENABLE_RPT_FW_BUG_TEST                                          = 0x0000000000004000ULL;
    const uint64_t ENABLE_BURST_ABORT_ON_TIMEOUT_TEST                              = 0x0000000000008000ULL;
    const uint64_t ENABLE_TC_OFF_ON_TEST                                           = 0x0000000000010000ULL;
    const uint64_t ENABLE_COMPARE_MODE_TEST                                        = 0x0000000000020000ULL;
    const uint64_t ENABLE_JMPJSR_HWMS_TEST                                         = 0x0000000000040000ULL;  
    const uint64_t ENABLE_MATCH_LOOP_HWMS_TEST                                     = 0x0000000000080000ULL;
    const uint64_t ENABLE_RPT_CPU_BUG_TEST                                         = 0x0000000000100000ULL;
    const uint64_t ENABLE_SPR166073_TEST                                           = 0x0000000000200000ULL;
    const uint64_t ENABLE_KA_BUG_TEST                                              = 0x0000000000400000ULL;
    const uint64_t ENABLE_SYSTEMCHECK_TEST                                         = 0x0000000000800000ULL;
    const uint64_t ENABLE_ENDOFTEST_EVENT                                          = 0x0000000001000000ULL;
    const uint64_t ENABLE_STARTENDMOD8_TEST                                        = 0x0000000002000000ULL;
    const uint64_t ENABLE_TESTBURST_NEGATIVE                                       = 0x0000000004000000ULL;
    const uint64_t ENABLE_JMPJSR_TEST_SPR165489                                    = 0x0000000008000000ULL;
    const uint64_t ENABLE_FAILLOG_TEST_BP                                          = 0x0000000010000000ULL;
    const uint64_t ENABLE_16CHANNELS_TEST                                          = 0x0000000020000000ULL;
    const uint64_t ENABLE_STOP_INFO_TEST                                           = 0x0000000040000000ULL;
    const uint64_t ENABLE_DUMP_INFO                                                = 0x0000000080000000ULL;
    const uint64_t ENABLE_FRMTO_SPR166424_TEST                                     = 0x0000000100000000ULL;
    const uint64_t ENABLE_SPR167751_TEST                                           = 0x0000000200000000ULL;
    const uint64_t ENABLE_SPR181900_TEST                                           = 0x0000000400000000ULL;
    const uint64_t ENABLE_IGNORE_COUNT_TEST                                        = 0x0000000800000000ULL;
    const int32 Th1CycleCount  = 1074; 
    const int32 Pat1CycleCount = 1361; 
    const int32 PatternBurst_257CycleCount = Pat1CycleCount*257;
    const int32 Pat1Pat11CycleCount = 1104;                                          
    const int32 Th2StopOnCycleCount = 30000;
    const int32 Pat2CycleCount = 62179;
    const int32 Th3TotalCycleCount  = 602;
    const int32 Th3InibitCycleCount = 2;
    const int32 Th3CycleCount = Th3TotalCycleCount - Th3InibitCycleCount;
    const int32 Th4CycleCount  = Th3CycleCount;
    const int32 Th5CycleCount  = 575; 
    const int32 Th5aCycleCount = 64137;
    const int32 Th5aCheckLabelCycleCount = 63853;
    const int32 Pat3StopOnFailCycleCount = 51 - Th3InibitCycleCount;
    const int32 Pat3CycleCount = 602 - Th3InibitCycleCount;
    const int32 Pat3aCycleCount = 274;
    const int32 Pat3bCycleCount = 282;
    const int32 Pat3cCycleCount = 274;
    const int32 Pat3dCycleCount = 274;
    const int32 pat0CycleCount  = 597;
    const int32 pat0HWMSCycleCount = 160;
    const int32 Th0CheckLabelCycle = 313;
    const int32 JumpBurstMSCycleCount = 237;
    const int32 rptCount        = 402000143;  
    const int32 Pat_NestedJSRBeforeStartCount = 104;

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
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "Fail_Connection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "Fail_Connection", UTL_VOID, -11001, ER_PASS, true);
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
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "Fail_Connection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "Fail_Connection", UTL_VOID, -12001, ER_PASS, true);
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
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "Fail_Connection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "Fail_Connection", UTL_VOID, -13001, ER_PASS, true);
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
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // GX only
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

void Breakpoint(const char* BPName, uint64_t hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}

//----------------------------------------------------------------------------
bool IsBreakpointSet(const char* BPName, uint64_t hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

// ---------------------------------------------------------------------------
// *****************************************************************************
void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    if (!(hut_debug_code & ENABLE_FAILLOG_TEST_BP)) return;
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
    if (!(hut_debug_code & ENABLE_FAILLOG_TEST_BP)) return;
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

void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if (!(hut_debug_code & ENABLE_DUMP_INFO)) return;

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

void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if (!(hut_debug_code & ENABLE_DUMP_INFO)) return;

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

void DumpScanInfo(const DigitalScanInfoStruct& ScanInfo)
{
    if (!(hut_debug_code & ENABLE_DUMP_INFO)) return;

    std::cout << "ScanInfo:" << std::endl;
    std::cout << "    Burst: "         << ScanInfo.Burst.GetName() << std::endl;
    std::cout << "    BurstCount: "    << ScanInfo.BurstCount      << std::endl;
    std::cout << "    BurstName: "     << ScanInfo.BurstName       << std::endl;
    std::cout << "    ExpectAlias: "   << ScanInfo.ExpectAlias     << std::endl;
    std::cout << "    FailCount: "     << ScanInfo.FailCount       << std::endl;
    std::cout << "    FailPin: "       << ScanInfo.FailPin         << std::endl;
    std::cout << "    NumRecords: "    << ScanInfo.NumRecords      << std::endl;
    std::cout << "    PatternCounts: " << ScanInfo.PatternCounts   << std::endl;
    std::cout << "    PatternIndex: "  << ScanInfo.PatternIndex    << std::endl;
    std::cout << "    Patterns: "      << ScanInfo.Patterns        << std::endl;
    std::cout << "    PatternVec: "    << ScanInfo.PatternVec      << std::endl;
    std::cout << "    Pins: "          << ScanInfo.Pins            << std::endl;
    std::cout << "    ScanBit: "       << ScanInfo.ScanBit         << std::endl;
    std::cout << "    ScanRegister: "  << ScanInfo.ScanRegister    << std::endl;
    std::cout << "    Setup: "         << ScanInfo.Setup.GetName() << std::endl;
    std::cout << "    TestName: "      << ScanInfo.TestName        << std::endl;
    std::cout << "    TotalFails: "    << ScanInfo.TotalFails      << std::endl;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        SITE site = *siteItr;
        std::cout << "Site: " << site << std::endl;
        const UnsignedS1D siteFailCount = ScanInfo.FailCount[site];
        const UnsignedS1D siteFailPin   = ScanInfo.FailPin[site];
        const IntS1D sitePatternIndex = ScanInfo.PatternIndex[site];
        const IntS1D sitePatternVec = ScanInfo.PatternVec[site];
        const IntS1D siteScanBit = ScanInfo.ScanBit[site];
        const IntS1D siteScanRegister = ScanInfo.ScanRegister[site];
        const int siteNumRecords = ScanInfo.NumRecords[site];
        std::cout << "    FC - FailCount, FP - FailPin, PI - PatternIndex, PV - PatternVec, SR - ScanRegister, SB - ScanBit" << std::endl;
        std::cout << "    NumRecords[site] = " << siteNumRecords << std::endl;
        for (int rec = 0; rec < siteNumRecords; ++rec) {
            std::cout << "    [" << rec << "] : "
                      << "FC: " << siteFailCount[rec]
                      << ", FP: " << siteFailPin[rec]
                      << ", PI: " << sitePatternIndex[rec]
                      << ", PV: " << sitePatternVec[rec]
                      << ", SR: " << siteScanRegister[rec]
                      << ", SB: " << siteScanBit[rec]
                      << std::endl;
        }
    }
}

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

// ***************************************************************************** *************************

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    int numImas(SYS.GetNumberOfIMAModules());
    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    std::cout << "ActiveAdapterName = " << ActiveAdapterName << std::endl;

    std::string adapterName((numImas > 1) ? (isVtap ? "AutoConfig_SlotNSeg1Site1_SlotNSeg2Site2_SlotNSeg3Site3_Mima_DxV" : "AutoConfig_SlotNSeg1Site1_SlotNSeg2Site2_SlotNSeg3Site3_Mima") : "AutoConfig_SlotNSeg1Site1_SlotNSeg2Site2_SlotNSeg3Site3");
    {
        BaseSymbol *symb = TR_FindSymbol(adapterName.c_str());
        if (symb != NULL)
        {
            std::cout << "Selecting Loadboard: "<< adapterName << std::endl;    
            EV_CURTP->SetActiveLoadboard(symb);
        }
    }
    
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
    std::cout << "ActiveSites:";
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) 
        cout << "Site_" << *siteItr << ", ";
    std::cout << std::endl << "LoadedSites: ";
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) 
        cout << "Site_" << *siteItr << ", ";
    std::cout << std::endl;
    
}

//----------------------------------------------------------------------------
// This must be the second test so as it can setup the HUT based on operator variable
TEST(GXBurstTestInit)
{
    cout << endl << endl << "Start of TEST(GXBurstTestInit)" << endl;

    hut_debug_code = 0;
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL); // To have all sites start with default passing state
    const char *HUT_DEBUG_STRING = getenv("GXBurstTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "GXBurstTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            uint64_t HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_BURST_TEST",                                               ENABLE_BURST_TEST                                               },
            { "ENABLE_MATCH_LOOP_TEST",                                          ENABLE_MATCH_LOOP_TEST                                          },
            { "ENABLE_SCAN_TEST",                                                ENABLE_SCAN_TEST                                                },
            { "ENABLE_JMPJSR_TEST",                                              ENABLE_JMPJSR_TEST                                              },
            { "ENABLE_FAILLOG_TEST",                                             ENABLE_FAILLOG_TEST                                             },
            { "ENABLE_FLAGS_TEST",                                               ENABLE_FLAGS_TEST                                               },
            { "ENABLE_DATALOG_TEST",                                             ENABLE_DATALOG_TEST                                             },
            { "ENABLE_CONDLOOP_TEST",                                            ENABLE_CONDLOOP_TEST                                            },
            { "ENABLE_KA_TEST",                                                  ENABLE_KA_TEST                                                  },
            { "ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS_TEST",    ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS_TEST    },
            { "ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WIH_RPT_SHORT_SEGMENTS_TEST", ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WIH_RPT_SHORT_SEGMENTS_TEST },
            { "ENABLE_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST_TEST",              ENABLE_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST_TEST              },
            { "ENABLE_WALKING_FAIL_TEST",                                        ENABLE_WALKING_FAIL_TEST                                        },
            { "ENABLE_BURST_ABORT_ON_TIMEOUT_TEST",                              ENABLE_BURST_ABORT_ON_TIMEOUT_TEST                              },
            { "ENABLE_TC_OFF_ON_TEST",                                           ENABLE_TC_OFF_ON_TEST                                           },
            { "ENABLE_COMPARE_MODE_TEST",                                        ENABLE_COMPARE_MODE_TEST                                        },
            { "ENABLE_JSR_MSPG_TEST",                                            ENABLE_JSR_MSPG_TEST                                            },
            { "ENABLE_RPT_FW_BUG_TEST",                                          ENABLE_RPT_FW_BUG_TEST                                          },
            { "ENABLE_RPT_CPU_BUG_TEST",                                         ENABLE_RPT_CPU_BUG_TEST                                         },
            { "ENABLE_SPR166073_TEST",                                           ENABLE_SPR166073_TEST                                           },
            { "ENABLE_KA_BUG_TEST",                                              ENABLE_KA_BUG_TEST                                              },
            { "ENABLE_SYSTEMCHECK_TEST",                                         ENABLE_SYSTEMCHECK_TEST                                         },
            { "ENABLE_FAILLOG_TEST_BP",                                          ENABLE_FAILLOG_TEST_BP                                          },
            { "ENABLE_ENDOFTEST_EVENT",                                          ENABLE_ENDOFTEST_EVENT                                          },
            { "ENABLE_JMPJSR_HWMS_TEST",                                         ENABLE_JMPJSR_HWMS_TEST                                         },
            { "ENABLE_MATCH_LOOP_HWMS_TEST",                                     ENABLE_MATCH_LOOP_HWMS_TEST                                     },
            { "ENABLE_16CHANNELS_TEST",                                          ENABLE_16CHANNELS_TEST                                          },
            { "ENABLE_TESTBURST_NEGATIVE",                                       ENABLE_TESTBURST_NEGATIVE                                       },
            { "ENABLE_JMPJSR_TEST_SPR165489",                                    ENABLE_JMPJSR_TEST_SPR165489                                    },
            { "ENABLE_STARTENDMOD8_TEST",                                        ENABLE_STARTENDMOD8_TEST                                        },
            { "ENABLE_STOP_INFO_TEST",                                           ENABLE_STOP_INFO_TEST                                           },
            { "ENABLE_DUMP_INFO",                                                ENABLE_DUMP_INFO                                                },
            { "ENABLE_FRMTO_SPR166424_TEST",                                     ENABLE_FRMTO_SPR166424_TEST                                     },
            { "ENABLE_SPR167751_TEST",                                           ENABLE_SPR167751_TEST                                           },
            { "ENABLE_SPR181900_TEST",                                           ENABLE_SPR181900_TEST                                           },
            { "ENABLE_IGNORE_COUNT_TEST",                                        ENABLE_IGNORE_COUNT_TEST                                        }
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
        std::cout << "GXBurstTestHUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
    std::cout << "ActiveAdapterName = " << TestProg.GetActiveAdapterboard().GetName() << std::endl;
 
    cout << "End of TEST(GXBurstTestInit)" << endl;
}

// This should be the 1st TEST to ensure these variables gets set correctly
TEST(SetGlobalDebugEnvironment)
{
    cout << endl << endl << "Start of TEST(SetGlobalDebugEnvironment)" << endl;

    DisplayEvents("Dump GX Hardware Events");

    cout << "End of TEST(SetGlobalDebugEnvironment)" << endl;
} // TEST (SetGlobalDebugEnvironment)

TEST(GXSystemCheckTest)
{
    systemFail = false;
    testLastWaitForPatternResult = false;
    if ((!(hut_debug_code & ENABLE_SYSTEMCHECK_TEST)) || !IsOnTester())  {
        cout << endl << "Skipping TEST(GXSystemCheckTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXSystemCheckTest)" << endl;

    cout << "========================= Info =================================" << endl;

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();

    cout << endl;
    cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
    cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
    cout << "Num Pins      = " << PinML("AllPins").GetNumPins() << endl;
    cout << endl;
   
    utl_IPinML pins = UTL_GetInternalPinML("AllPins");
    
    for (utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter)
    {
        SITE siteNo = piter->GetSite();
        StringS pinName = piter->GetPinName();
        uint32_t pinIndex = piter->GetPinIndex();
        std::cout << pinName << " site:" << siteNo << " slot:" << piter->GetBoardSlot() << " chan:" << piter->GetBoardChannel() << std::endl;
     }        

 
    FloatM LoLimit(1), HiLimit(6);
    FloatS FI1(1 mA), FI2(25 mA);
    TMResultM CheckEven = CheckConnectionResistance ("EvenPins", "OddPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckEven == TM_PASS);
    TMResultM CheckOdd = CheckConnectionResistance ("OddPins", "EvenPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckOdd == TM_PASS);
    if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    if (!systemFail) {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        TMResultM resultsM;
        TMResultM resultM;
        PinML logPins("TPins");
        
        cout << "--------------------------------------"  << endl;
        cout << "  Performing TestPattern(SystemCheckPat)" << endl;
        cout << "--------------------------------------"  << endl;
        resultM = DIGITAL.TestPattern(StringS("SystemCheckPat"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, 1024), true);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Connection", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        testLastWaitForPatternResult = true;

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
                systemFail = true;
            }
        }
 
        if (IsOnTester()) {
            int32 numCycle = 128;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == numCycle);
            if (cycleCount != numCycle) {
                systemFail = true;
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << numCycle << endl;
            }
        }

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternPinInfo(patternPinInfo);
        CHECK(patternPinInfo.Pins != UTL_VOID);
        int numRecords;
        if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) 
            numRecords = 60;
        else
            numRecords = 8;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == numRecords);
            if (patternPinInfo.NumRecords[*siteItr] != numRecords) {
                std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr] << ".  Expected = 60." << std::endl;
                systemFail = true;
            } else {
                if (patternPinInfo.NumRecords[*siteItr] == numRecords) {
                    int pinFail = 1;
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int pp = 0; pp < numRecords; pp++) {
                            if (pp == pinFail) 
                                CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][ii][pp]);
                            else
                                CHECK_EQUAL(true, patternPinInfo.PinStatus[*siteItr][ii][pp]);
                        }
                        pinFail += 2;
                        if (pinFail >= numRecords)
                            pinFail = 1;
                    }
                }
                for (int ii = 0; ii < 2; ii++) { // fail lo then fail hi
                    CHECK_EQUAL(".F..............................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL("...F............................................................", patternPinInfo.DatalogChar[*siteItr][1]);
                    CHECK_EQUAL(".....F..........................................................", patternPinInfo.DatalogChar[*siteItr][2]);
                    CHECK_EQUAL(".......F........................................................", patternPinInfo.DatalogChar[*siteItr][3]);
                    if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                        CHECK_EQUAL(".........F......................................................", patternPinInfo.DatalogChar[*siteItr][4]);
                        CHECK_EQUAL("...........F....................................................", patternPinInfo.DatalogChar[*siteItr][5]);
                        CHECK_EQUAL(".............F..................................................", patternPinInfo.DatalogChar[*siteItr][6]);
                        CHECK_EQUAL("...............F................................................", patternPinInfo.DatalogChar[*siteItr][7]);
                        CHECK_EQUAL(".................F..............................................", patternPinInfo.DatalogChar[*siteItr][8]);                    
                        CHECK_EQUAL("...................F............................................", patternPinInfo.DatalogChar[*siteItr][9]);
                        CHECK_EQUAL(".....................F..........................................", patternPinInfo.DatalogChar[*siteItr][10]);
                        CHECK_EQUAL(".......................F........................................", patternPinInfo.DatalogChar[*siteItr][11]);
                        CHECK_EQUAL(".........................F......................................", patternPinInfo.DatalogChar[*siteItr][12]);
                        CHECK_EQUAL("...........................F....................................", patternPinInfo.DatalogChar[*siteItr][13]);
                        CHECK_EQUAL(".............................F..................................", patternPinInfo.DatalogChar[*siteItr][14]);
                        CHECK_EQUAL("...............................F................................", patternPinInfo.DatalogChar[*siteItr][15]);
                        CHECK_EQUAL(".................................F..............................", patternPinInfo.DatalogChar[*siteItr][16]);
                        CHECK_EQUAL("...................................F............................", patternPinInfo.DatalogChar[*siteItr][17]);
                        CHECK_EQUAL(".....................................F..........................", patternPinInfo.DatalogChar[*siteItr][18]);
                        CHECK_EQUAL(".......................................F........................", patternPinInfo.DatalogChar[*siteItr][19]);
                        CHECK_EQUAL(".........................................F......................", patternPinInfo.DatalogChar[*siteItr][20]);
                        CHECK_EQUAL("...........................................F....................", patternPinInfo.DatalogChar[*siteItr][21]);
                        CHECK_EQUAL(".............................................F..................", patternPinInfo.DatalogChar[*siteItr][22]);
                        CHECK_EQUAL("...............................................F................", patternPinInfo.DatalogChar[*siteItr][23]);
                        CHECK_EQUAL(".................................................F..............", patternPinInfo.DatalogChar[*siteItr][24]);
                        CHECK_EQUAL("...................................................F............", patternPinInfo.DatalogChar[*siteItr][25]);
                        CHECK_EQUAL(".....................................................F..........", patternPinInfo.DatalogChar[*siteItr][26]);
                        CHECK_EQUAL(".......................................................F........", patternPinInfo.DatalogChar[*siteItr][27]);
                        CHECK_EQUAL(".........................................................F......", patternPinInfo.DatalogChar[*siteItr][28]);
                        CHECK_EQUAL("...........................................................F....", patternPinInfo.DatalogChar[*siteItr][29]);
                    }
                }
            }
        }

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(SystemCheckPat)\n"));
    }
    cout << "End of TEST(GXSystemCheckTest)" << endl;
}

TEST(GXBurstTest)
{
    if (!(hut_debug_code & ENABLE_BURST_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXBurstTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXBurstTest)" << endl;
    const bool enableDlog = true;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");

        if (testLastWaitForPatternResult) {
            cout << "--------------------------------------"  << endl;
            cout << "Performing WaitForPatternResult(TM_FAIL) after Pattern Setup" << endl;
            cout << "As patternSetup is the same, WaitForPatternResult should return last valid result which is TM_FAIL" << endl;
            cout << "--------------------------------------"  << endl;
            resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK(resultM == TM_FAIL);
            if (resultM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }
        }

        cout << "--------------------------------------"  << endl;
        cout << "  Performing Basic/Contact TestPattern(Th0)" << endl;
        cout << "--------------------------------------"  << endl;
        resultM = DIGITAL.TestPattern(StringS("Th0"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0CycleCount);
            if (cycleCount != pat0CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th0)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Th1)" << endl;
        cout << "-------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }


        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst",
                    StringS("After TestPattern(Th1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1.Pat11)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1.Pat11"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat1Pat11CycleCount);
            if (cycleCount != Pat1Pat11CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat1.Pat11)\n"));

        cout << "-------------------------------------------------------------"  << endl;
        cout << "  Performing TestPattern(Th2) with PatternRow & StopOnCount"    << endl;
        cout << "-------------------------------------------------------------"  << endl;

        resultM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th2StopOnCycleCount);
            if (cycleCount != Th2StopOnCycleCount) {
                cout << "Long burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2StopOnCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst",
                    StringS("After TestPattern(Th2)\n"));

        cout << "-------------------------------------------------------------"<< endl;
        cout << "  Performing TestPattern(Pat2)" << endl;
        cout << "-------------------------------------------------------------"<< endl;

        resultM = DIGITAL.TestPattern(StringS("Pat2"), false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat2CycleCount);
            if (cycleCount != Pat2CycleCount) {
                cout << "Long burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat2)\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with errors"   << endl;
        cout << "-------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th3"), false, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst",
                    StringS("After TestPattern(Th3) with errors\n"));
        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat3) with errors"  << endl;
        cout << "-------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat3"), false, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat3) with errors\n"));

        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Th5) with PatternRow & IgnoreFail Regions"   << endl;
        cout  << "--------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th5"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th5CycleCount);
            if (cycleCount != Th5CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th5CycleCount << endl;
            }
        }
 
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th5) with PatternRow and ignore fail regions\n"));

        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Pat3b) with IgnoreFail Regions then Fail"   << endl;
        cout  << "--------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat3b"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat3bCycleCount);
            if (cycleCount != Pat3bCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat3bCycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat3b) with ignore fail regions\n"));

        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Pat3c) with IgnoreFail Regions"   << endl;
        cout  << "--------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat3c"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat3cCycleCount);
            if (cycleCount != Pat3cCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat3cCycleCount << endl;
            }
        }

        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Th5a) with 3 Patterns: Pat0, Pat1, and Pat2 "<< endl;
        cout  << "--------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th5a"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th5aCycleCount);
            if (cycleCount != Th5aCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th5aCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th5a) with 3 pattterns Pat0, Pat1 and Pat2\n"));


        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Th5Bypas) with 3 Patterns: Pat0, Bypass Pat1, and Bypass Pat2"<< endl;
        cout  << "--------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th5Bypas"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0CycleCount);
            if (cycleCount != pat0CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << pat0CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th5Bypas) with 3 pattterns: Pat0, Bypass Pat1, and Bypass Pat2\n"));
                    
                    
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }


        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Th1)\n"));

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th2StopOnCycleCount);
            if (cycleCount != Th2StopOnCycleCount) {
                cout << "Long burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2StopOnCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Th2) with PatternRow and StopOnCount\n"));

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "normal burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Pat1)\n"));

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Th3)\n"));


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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Pat3)\n"));

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2a), ReadPatternStatus()"   << endl;
        cout << "-----------------------------------------------------" << endl;

        unsigned int poll_cnt = 0;
        double timeoutLimit = DIGITAL.GetTimeout();
        time_t startTime= time(NULL);
        DIGITAL.StartPattern(StringS("Th2a"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        do {
            poll_cnt++;
                time_t now = time(NULL);
                double globalElapsedTime = now - startTime;
                if ( globalElapsedTime >= timeoutLimit ) {
                    cout << "Timeout after StartPattern" << endl;
                    DIGITAL.AbortPattern();
                }
                DIGITAL.ReadPatternStatus(status);
        } while (status == DIGITAL_PATTERN_RUNNING); 
        cout
                << "After StartPattern, number of times status polled before idle = "
                << poll_cnt << endl;
        DIGITAL.ReadPatternStatus(status);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After StartPattern(Th2a) ReadPatternStatus()\n"));

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2a), WaitForPattern()"   << endl;
        cout << "--------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th2a"));  
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (RunTime.BreakpointActive("AfterBurstAbort"))
            RunTime.Breakpoint("AfterBurstAbort",
                    StringS("After StartPattern(Th2a) WaitForPattern()\n"));

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2a), WaitForPatternResult()"   << endl;
        cout << "--------------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th2a"));
        resultM = DIGITAL.WaitForPatternResult(TM_TIMEOUT);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        CHECK(resultM == TM_TIMEOUT);
        if (resultM != TM_TIMEOUT) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurstAbort"))
            RunTime.Breakpoint("AfterBurstAbort", StringS(
                    "After StartPattern(Th2a) WaitForPatternResult()\n"));
        cout << "-------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2a) infinite loop, AbortPattern()" << endl;
        cout << "-------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th2a"));
        TIME.Wait(1.0);
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst",
                    StringS("After StartPattern(Th2a), AbortPattern()\n"));

        cout << "------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3Pass) with IgnoreCount"   << endl;
        cout << "------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th3Pass"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat3dCycleCount);
            if (cycleCount != Pat3dCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat3dCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th3Pass) with IgnoreCount defined in Burst\n"));

        cout << "------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3Fail) with IgnoreCount"   << endl;
        cout << "------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th3Fail"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat3dCycleCount);
            if (cycleCount != Pat3dCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat3dCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th3Fail) with IgnoreCount defined in Burst\n"));

        cout << "------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th4) with IgnoreCount"   << endl;
        cout << "------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th4"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th4CycleCount);
            if (cycleCount != Th4CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th4CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th4) with IgnoreCount defined in Burst\n"));


        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3, Modes(EXEC_TO_END, IgnoreCount=160)) PASS"   << endl;
        cout << "--------------------------------------------" << endl;

        int ignoreCount = 160; // failed from 49,50
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th3, IgnoreCount=160) from Modes\n"));
        cout << "--------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat3, Modes(EXEC_TO_END, IgnoreCount=160)) PASS"  << endl;
        cout << "--------------------------------------------" << endl;

        ignoreCount = 160;
        resultM = DIGITAL.TestPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat3, IgnoreCount=160)\n"));
        Sites savedSites = ActiveSites;

        // Check out SPR 154625

        cout << "-------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat3) Check out SPR 154625"  << endl;
        cout << "-------------------------------------------------------" << endl;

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Pat3)\n"));

        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3, Modes(EXEC_TO_END, IgnoreCount=49)) FAIL"   << endl;
        cout << "---------------------------------------------" << endl;
        ignoreCount = 49;
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
                ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }
        // SPR159248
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
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After StartPattern(Th3, IgnoreCount)\n"));


        cout << "---------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat3, Modes(EXEC_TO_END, IgnoreCount=49)) FAIL"  << endl;
        cout << "---------------------------------------------" << endl;
        ignoreCount = 49;
        DIGITAL.StartPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount));
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        :"TM_TIMEOUT"))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat3CycleCount);
            if (cycleCount != Pat3CycleCount) {
                cout << "Failing burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat3CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After StartPattern(Pat3, IgnoreCount)\n"));

        if (hut_debug_code & ENABLE_RPT_FW_BUG_TEST) {
            cout << "--------------------------------------"  << endl;
            cout << "  Performing TestPattern(Th0CheckLabel)" << endl;
            cout << "--------------------------------------"  << endl;

            resultM = DIGITAL.TestPattern(StringS("Th0CheckLabel"), true, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th0CheckLabelCycle);
                if (cycleCount != Th0CheckLabelCycle) {
                    cout << "Normal burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << Th0CheckLabelCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Th0CheckLabel)\n"));

            cout << "--------------------------------------"  << endl;
            cout << "  Performing TestPattern(Th0CheckLabel1)" << endl;
            cout << "--------------------------------------"  << endl;

            resultM = DIGITAL.TestPattern(StringS("Th0CheckLabel1"), true, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
                int32 Th0CheckLabel1Cycle = 200;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th0CheckLabel1Cycle);
                if (cycleCount != Th0CheckLabel1Cycle) {
                    cout << "Normal burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << Th0CheckLabel1Cycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Th0CheckLabel1)\n"));
        }

        cout  << "--------------------------------------------------------------------" << endl;
        cout  << "  Performing TestPattern(Th5aCheckLabel) with 3 Patterns: Th0CheckLabel, Pat1, and Pat2 "<< endl;
        cout  << "--------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th5aCheckLabel"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th5aCheckLabelCycleCount);
            if (cycleCount != Th5aCheckLabelCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th5aCheckLabelCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th5aCheckLabel) with 3 pattterns Pat0CheckLabel, Pat1 and Pat2\n"));

        cout << "----------------------------------------------" << endl;
        cout << " Running patterns TestPattern(RptPat) with RPTI)" << endl;
        cout << "----------------------------------------------" << endl;
        int32 expectedCycleCount = rptCount;
        DIGITAL.SetTimeout(5); 
        resultM = DIGITAL.TestPattern(StringS("RptPat"), true, TM_TIMEOUT);
        DLOG.Functional(pins, resultM, UTL_VOID,"Fail_Auto",UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_TIMEOUT);
        if (resultM != TM_TIMEOUT) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                 cout << "Site " << *siteItr << " Pass/Fail status = "
                      << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : "TM_TIMEOUT"))
                      << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount <= expectedCycleCount);
            if (cycleCount > expectedCycleCount) {
                cout << "Long burst (TestPattern) RPTI cycle count = "
                        << cycleCount;
                cout << ".  Expected <= " << expectedCycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurstAbort"))
            RunTime.Breakpoint("AfterBurstAbort", StringS(
                    "After TestPattern(RptPat) RPTI\n")); 


        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat_NestedJSRBeforeStart)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th_NestedJSRBeforeStart"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat_NestedJSRBeforeStartCount);
            if (cycleCount != Pat_NestedJSRBeforeStartCount) {
                cout << "NestedJSRBeforeStart burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << Pat_NestedJSRBeforeStartCount << endl;
            }
        }


        if (RunTime.BreakpointActive("AfterBurstNestedJSR"))
            RunTime.Breakpoint("AfterBurstNestedJSR", StringS("After TestPattern(Th_NestedJSRBeforeStart)\n"));


        // Get the simulated count for the Pat_NestedJSRBeforeStart and verify it is the same as the count when
        // run on the tester.
        EVO_TIPattern *nestedJsrPat = reinterpret_cast<EVO_TIPattern*>(TR_FindSymbol("Pat_NestedJSRBeforeStart", EV_TI_PATTERN));
        CHECK(nestedJsrPat != NULL);
        PatternLV* nestedJsrPatSrc = nestedJsrPat->GetGenericPatternLVI(0);
        CHECK(nestedJsrPatSrc != NULL);

        EV_SegmentLookup* segLookup = nestedJsrPatSrc->GetSegmentLookup();
        CHECK(segLookup != NULL);
    
        int32 start_ii;
        int32 end_ii;
        unsigned32 cycles;
        int64 dur;
        int istatus = segLookup->GetStartStop (25,37, start_ii, end_ii, cycles, dur);
        CHECK_EQUAL(0, istatus);
        CHECK_EQUAL(Pat_NestedJSRBeforeStartCount, cycles);

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(PatternBurst_257)" << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("PatternBurst_257"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == PatternBurst_257CycleCount);
            if (cycleCount != PatternBurst_257CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << PatternBurst_257CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(PatternBurst_257)\n"));


    }
    ev_RunTime.Zap(TRUE);

    cout << "End of TEST(GXBurstTest)" << endl;
}

TEST(GXStartEndMod8LabelLoadTest)
{
    if (!(hut_debug_code & ENABLE_STARTENDMOD8_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXStartEndMod8LabelLoadTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXStartEndMod8LabelLoadTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        TMResultM resultM;

        const char *StartLabelTh[] = { "CheckStartFirstVec", "CheckStartSecondVec", "CheckStartThirdVec", "CheckStartFourthVec", \
                                  "CheckStartFifthVec", "CheckStartSixthVec", "CheckStartSeventhVec", "CheckStartEighthVec" };

        const char *StopLabelTh[] = {"CheckEndFirstVec", "CheckEndSecondVec", "CheckEndThirdVec", "CheckEndFourthVec", \
                                    "CheckEndFifthVec", "CheckEndSixthVec", "CheckEndSeventhVec", "CheckEndEighthVec" };
        unsigned int StartThCycleCount[] = { 1384, 1273, 1151, 1018, 874, 719, 553, 376 };
        unsigned int StopThCycleCount[] =  { 1384, 1382, 1379, 1375, 1370, 1364, 1357, 1349 };

        cout << "--------------------------------------"  << endl;
        cout << "  Performing TestPattern(StartLabelTh)" << endl;
        cout << "--------------------------------------"  << endl;
        for (int i = 0; i < 8; i++) {
            resultM = DIGITAL.TestPattern(StringS(StartLabelTh[i]), true, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == StartThCycleCount[i]);
                if (cycleCount != StartThCycleCount[i]) {
                    cout << "Normal burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << StartThCycleCount[i] << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(StartLabelTh)\n"));
        }
        cout << "--------------------------------------"  << endl;
        cout << "  Performing TestPattern(StopLabelTh)" << endl;
        cout << "--------------------------------------"  << endl;
        for (int i = 0; i < 8; i++) {
            resultM = DIGITAL.TestPattern(StringS(StopLabelTh[i]), true, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == StopThCycleCount[i]);
                if (cycleCount != StopThCycleCount[i]) {
                    cout << "Normal burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << StopThCycleCount[i] << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(StopLabelTh)\n"));
        }
    }
    cout << "End of TEST(GXStartEndMod8LabelLoadTest)" << endl;
}

TEST(GXMatchLoopTest)
{
    if (!(hut_debug_code & ENABLE_MATCH_LOOP_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXMatchLoopTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXMatchLoopTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        {
            // Match Loop Test
            ////////////////////////////////////////////////////////////////////////////
            uint32_t maxWords = 100;
            PinML sendPins("P014+P012+P010+P008+P006+P004+P002+P000");
            UnsignedM1D sendData(maxWords);

            cout << "--------------------------------------"  << endl;
            cout << "  Performing MatchLoop TestPattern(Th22) using DspSend on DrivePins:" << endl;
            cout << "           Pass Match on first iteration" << endl;
            cout << "--------------------------------------"  << endl;

            // Pass the match on 1st iteration
            sendData.SetValue(0, 0x00005555);
            for (uint32_t wordNo = 1; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }

           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_1st", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_1st", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_1st");

           resultM = DIGITAL.TestPattern(StringS("Th22"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 910;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(cycleCount, expectedCycle);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on first iteration\n"));
      
           cout << "--------------------------------------"  << endl;
           cout << "  Performing MatchLoop TestPattern(Th22) using DspSend on DrivePins:" << endl;
           cout << "           Pass Match on 25th iteration" << endl;
           cout << "--------------------------------------"  << endl;

           // Pass the match on 25th iteration
           for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
           {
               sendData.SetValue(wordNo, 0);
           }
           sendData.SetValue(24, 0x00005555);

           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_25th", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_25th", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_25th");

           resultM = DIGITAL.TestPattern(StringS("Th22"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 5830;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on 25th iteration\n"));

           cout << "--------------------------------------"  << endl;
           cout << "  Performing MatchLoop TestPattern(Th22) using DspSend on DrivePins:" << endl;
           cout << "           Pass Match on 50th iteration" << endl;
           cout << "--------------------------------------"  << endl;

           // Pass the match on last iteration
           for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
           {
               sendData.SetValue(wordNo, 0);
           }
           sendData.SetValue(49, 0x00005555);
           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_50th", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_50th", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_50th");

           resultM = DIGITAL.TestPattern(StringS("Th22"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 10955; // 49: 10955 // 98: 21000; // 99: 21205;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on 50th iteration\n"));

           cout << "--------------------------------------"  << endl;
           cout << "  Performing MatchLoop TestPattern(Th22) using DspSend on DrivePins:" << endl;
           cout << "                       Pass Match on Last Iteration" << endl;
           cout << "--------------------------------------"  << endl;

           // Pass the match on last iteration
           for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
           {
               sendData.SetValue(wordNo, 0);
           }
           sendData.SetValue(99, 0x00005555);
           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_last", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_last", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_last");

           resultM = DIGITAL.TestPattern(StringS("Th22"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 21205; // 21005 *** 63: 13285 start to fail on 64: 14030  65: 14235 70: 15260 90: 19360  98: 21000; 99: 21205;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on last iteration \n"));

            cout << "--------------------------------------"  << endl;
            cout << "  Performing MatchLoop TestPattern(Th22) using DspSend on DrivePins:" << endl;
            cout << "                  Fail on all iterations" << endl;
            cout << "--------------------------------------"  << endl;

            // Fail the match loop
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }

           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Fail", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Fail", sendData);
           DIGITAL.StartSend("MatchDrivePins_Fail");

           resultM = DIGITAL.TestPattern(StringS("Th22"), true, TM_FAIL);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                   RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
               int32 expectedCycle = 21005;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: fail match loop test\n"));
        }
    }
    // Disconnect
    // DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);

    cout << "End of TEST(GXMatchLoopTest)" << endl;
}

TEST(GXMatchLoopTest_HWMS)
{
    if (!(hut_debug_code & ENABLE_MATCH_LOOP_HWMS_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXMatchLoopTest_HWMS)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXMatchLoopTest_HWMS)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1_HWMS");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        {
            // Match Loop Test
            ////////////////////////////////////////////////////////////////////////////
            uint32_t maxWords = 100;
            PinML sendPins("P014+P012+P010+P008+P006+P004+P002+P000");
            UnsignedM1D sendData(maxWords);

            cout << "--------------------------------------"  << endl;
            cout << "  Performing MatchLoop TestPattern(Th22_HWMS) using DspSend on DrivePins:" << endl;
            cout << "           Pass Match on first iteration" << endl;
            cout << "--------------------------------------"  << endl;

            // Pass the match on 1st iteration
            sendData.SetValue(0, 0x00005555);
            for (uint32_t wordNo = 1; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }

           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_1st", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_1st", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_1st");

           resultM = DIGITAL.TestPattern(StringS("Th22_HWMS"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 910;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(cycleCount, expectedCycle);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on first iteration\n"));
      
           cout << "--------------------------------------"  << endl;
           cout << "  Performing MatchLoop TestPattern(Th22_HWMS) using DspSend on DrivePins:" << endl;
           cout << "           Pass Match on 25th iteration" << endl;
           cout << "--------------------------------------"  << endl;

           // Pass the match on 25th iteration
           for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
           {
               sendData.SetValue(wordNo, 0);
           }
           sendData.SetValue(24, 0x00005555);

           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_25th", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_25th", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_25th");

           resultM = DIGITAL.TestPattern(StringS("Th22_HWMS"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 5830;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on 25th iteration\n"));

           cout << "--------------------------------------"  << endl;
           cout << "  Performing MatchLoop TestPattern(Th22_HWMS) using DspSend on DrivePins:" << endl;
           cout << "           Pass Match on 50th iteration" << endl;
           cout << "--------------------------------------"  << endl;

           // Pass the match on last iteration
           for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
           {
               sendData.SetValue(wordNo, 0);
           }
           sendData.SetValue(49, 0x00005555);
           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_50th", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_50th", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_50th");

           resultM = DIGITAL.TestPattern(StringS("Th22_HWMS"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 10955; // 49: 10955 // 98: 21000; // 99: 21205;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on 50th iteration\n"));

           cout << "--------------------------------------"  << endl;
           cout << "  Performing MatchLoop TestPattern(Th22_HWMS) using DspSend on DrivePins:" << endl;
           cout << "                       Pass Match on Last Iteration" << endl;
           cout << "--------------------------------------"  << endl;

           // Pass the match on last iteration
           for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
           {
               sendData.SetValue(wordNo, 0);
           }
           sendData.SetValue(99, 0x00005555);
           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_last", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Pass_last", sendData);
           DIGITAL.StartSend("MatchDrivePins_Pass_last");

           resultM = DIGITAL.TestPattern(StringS("Th22_HWMS"), true, TM_PASS);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
               int32 expectedCycle = 21205; // 21005 *** 63: 13285 start to fail on 64: 14030  65: 14235 70: 15260 90: 19360  98: 21000; 99: 21205;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: pass match on last iteration \n"));

            cout << "--------------------------------------"  << endl;
            cout << "  Performing MatchLoop TestPattern(Th22_HWMS) using DspSend on DrivePins:" << endl;
            cout << "                  Fail on all iterations" << endl;
            cout << "--------------------------------------"  << endl;

            // Fail the match loop
            for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
            {
                sendData.SetValue(wordNo, 0);
            }

           DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Fail", "MatchDrivePins", maxWords);
           DIGITAL.LoadSend("MatchDrivePins_Fail", sendData);
           DIGITAL.StartSend("MatchDrivePins_Fail");

           resultM = DIGITAL.TestPattern(StringS("Th22_HWMS"), true, TM_FAIL);
           DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                   resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                   RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
               int32 expectedCycle = 21005;
               int32 cycleCount = getTotalCycleCountFunc(pins);
               CHECK_EQUAL(expectedCycle, cycleCount);
               if (cycleCount != expectedCycle) {
                   cout << "MatchLoop Burst (TestPattern) cycle count = "
                           << cycleCount;
                   cout << ".  Expected = " << expectedCycle << endl;
               }
           }
           
           if (RunTime.BreakpointActive("AfterMatchTest"))
               RunTime.Breakpoint("AfterMatchTest", StringS(
                       "After MatchTest: fail match loop test\n"));
        }

        cout << "----------------------------------------------" << endl;
        cout << " Performing WaitForPatternResult() With HWMS" << endl;
        cout << "----------------------------------------------" << endl;

        BoolM flagM(true);
        DigitalPatternStatusM patstat;
        BoolM Fstatus;
        TMResultM simResult(TM_TIMEOUT);
        Sites SavedSites = ActiveSites;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            DIGITAL.StartPattern("PatInfLoopHWMSOn");
            if (IsOnTester()) {                
                // wait for F1 to be set
                Fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
                CHECK(Fstatus == false);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);

                // Clear Flag F1 for one site at a time, leaving rest of the sites unchanged
                flagM[*siteItr] = false;
                
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, flagM);
                Fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, flagM);
                CHECK(Fstatus == false);
                simResult[*siteItr] = TM_PASS;
                TMResultM result = DIGITAL.WaitForPatternResult(simResult);                
                CHECK(result == simResult);
                if (result != simResult) {
                    for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                        cout << "Site " << *sItr << " Pass/Fail status = "
                                        << ((result[*sItr] == TM_PASS) ? "TM_PASS"
                                         : (result[*sItr] == TM_FAIL) ? "TM_FAIL"
                                         : (result[*sItr] == TM_NOTEST) ? "TM_NOTEST"
                                         : "TM_TIMEOUT")
                             << ".  Expected = " << simResult[*sItr] << endl;
                    }
                }
                std::cout << "SITE = " << *siteItr << " FlagM = " << flagM << " TMResult = " << result << std::endl;

                if (RunTime.BreakpointActive("AfterWaitForPatternResult_HWMS"))
                     RunTime.Breakpoint("AfterWaitForPatternResult_HWMS", "After WaitForFlag(DIGITAL_FLAG_F1, ...)\n");
            }
        }
        
        RunTime.SetActiveSites(SavedSites);
        for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
            DIGITAL.StartPattern("PatInfLoopHWMSOn");
            if (IsOnTester()) {  
                // Start out with TM_NOTEST for all sites
                simResult = TM_NOTEST;
                TMResultM result(TM_NOTEST);              
                // wait for F1 to be set
                Fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
                CHECK(Fstatus == false);
                DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
                CHECK(patstat == DIGITAL_PATTERN_RUNNING);
                // clear F1 flag
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
                Fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
                CHECK(Fstatus == false);
                RunTime.SetActiveSites(*siteItr);
                simResult[*siteItr] = TM_PASS;
                result = DIGITAL.WaitForPatternResult(simResult);   
                CHECK(result == simResult);
                if (result != simResult) {
                    for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                        cout << "Site " << *sItr << " Pass/Fail status = "
                                        << ((result[*sItr] == TM_PASS) ? "TM_PASS"
                                         : (result[*sItr] == TM_FAIL) ? "TM_FAIL"
                                         : (result[*sItr] == TM_NOTEST) ? "TM_NOTEST"
                                         : "TM_TIMEOUT")
                             << ".  Expected = " << simResult[*sItr] << endl;
                    }
                }

                RunTime.SetActiveSites(SavedSites);
                std::cout << "SITE = " << *siteItr << " FlagM = " << flagM << " TMResult = " << result << std::endl;
                if (RunTime.BreakpointActive("AfterWaitForPatternResult_HWMS"))
                     RunTime.Breakpoint("AfterWaitForPatternResult_HWMS", "After WaitForFlag(DIGITAL_FLAG_F1, ...)\n");
            }
        }

        cout << "----------------------------------------------" << endl;
        cout << " Performing WaitForPatternResult() With Non-HWMS" << endl;
        cout << "----------------------------------------------" << endl;

        flagM = true;
        simResult = TM_TIMEOUT;
        DIGITAL.StartPattern("PatInfLoopHWMSOff");
        if (IsOnTester()) {
            // wait for F1 to be set
            Fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(Fstatus == false);
            DIGITAL.ReadPatternStatus(patstat, UTL_VOID);
            CHECK(patstat == DIGITAL_PATTERN_RUNNING);

            // Clear Flag F1 
            flagM = false;
            DIGITAL.SetFlag(DIGITAL_FLAG_F1, flagM);
            Fstatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, flagM);
            CHECK(Fstatus == false);
            simResult = TM_PASS;
            TMResultM result = DIGITAL.WaitForPatternResult(simResult);                
            CHECK(result == simResult);
            if (result != simResult) {
                for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
                    cout << "Site " << *sItr << " Pass/Fail status = "
                                    << ((result[*sItr] == TM_PASS) ? "TM_PASS"
                                     : (result[*sItr] == TM_FAIL) ? "TM_FAIL"
                                     : (result[*sItr] == TM_NOTEST) ? "TM_NOTEST"
                                     : "TM_TIMEOUT")
                         << ".  Expected = " << simResult[*sItr] << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterWaitForPatternResult_HWMS"))
                 RunTime.Breakpoint("AfterWaitForPatternResult_HWMS", "After WaitForFlag(DIGITAL_FLAG_F1, ...)\n");
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }

    cout << "End of TEST(GXMatchLoopTest_HWMS)" << endl;
}

struct pack_fail_info_t {
    unsigned int cycle;
    unsigned int fword1;
    unsigned int fword2;
};

TEST(GXScanPatternTest)
{
    if (!(hut_debug_code & ENABLE_SCAN_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXScanPatternTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXScanPatternTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {   
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        DigitalPackedFailsStruct cycleData;
        PinML logPins("TPins"); 
        int nPins = logPins.GetNumPins();
        {

            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst16_1)" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern("ScanBurst16_1");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
                int32 ScanBurstCycle = 652;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurstCycle);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            // SPR 159208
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
            
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After StartPattern(ScanBurst16_1)\n"));

            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(ScanBurst16_2)" << endl;
            cout << "-------------------------------" << endl;
            TIME.Wait(1.0);
            resultM = DIGITAL.TestPattern("ScanBurst16_2", true, TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                    RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
                int32 ScanBurstCycle = 788;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(ScanBurstCycle, cycleCount);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst16_2 (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After TestPattern(ScanBurst16_2)\n"));  

            if (IsOnTester()) {
                cout << "-------------------------------------" << endl;
                cout << "  Performing CaptureFailCycles(ScanBurst16_2) with PackByCycle " << endl;
                cout << "-------------------------------------" << endl;
                // check captureFailCycles with pack-by-cycles format
                int numCycles = 1000;
                cycleData = DIGITAL.CaptureFailCycles(logPins, "ScanBurst16_2", 1,
                        DIGITAL_PACK_BY_CYCLE, 1, numCycles);
                int dataWordSize = nPins / 32 + ((nPins % 32) ? 1 : 0);
                struct digital_pat_info_t {
                    unsigned int cycle;
                    int vec;
                    const char *pname;
                    int foffs;
                    int sreg;
                    int sbit;
                    unsigned int fword1;
                    unsigned int fword2;
                };
                struct digital_pat_info_t scan_pat_info[] = {
                    // cycle, vec,          pname, foffs, sreg, sbit,     fword1,     fword2
                    // ----, ----, --------------, -----, ----, ----, ----------, ----------
                    {   135,    7,  "DIGScan16_2",    61,    2,    1, 0x14000000, 0x00000000 },
                    {   137,    7,  "DIGScan16_2",    61,    2,    3, 0x54000000, 0x00000000 },
                    {   176,    7,  "DIGScan16_2",    61,    2,   42, 0x01100000, 0x00000000 },
                    {   217,    7,  "DIGScan16_2",    61,    2,   83, 0x00440000, 0x00000000 },
                    {   258,    7,  "DIGScan16_2",    61,    2,  124, 0x00110000, 0x00000000 },
                    {   266,   11,  "DIGScan16_2",    80,    3,    1, 0x14000000, 0x00000000 },
                    {   268,   11,  "DIGScan16_2",    80,    3,    3, 0x54000000, 0x00000000 },
                    {   307,   11,  "DIGScan16_2",    80,    3,   42, 0x01100000, 0x00000000 },
                    {   348,   11,  "DIGScan16_2",    80,    3,   83, 0x00440000, 0x00000000 },
                    {   389,   11,  "DIGScan16_2",    80,    3,  124, 0x00110000, 0x00000000 },
                    {   401,   15,  "DIGScan16_2",    99,    4,    5, 0x40000000, 0x00000000 },
                    {   409,   15,  "DIGScan16_2",    99,    4,   13, 0x50000000, 0x00000000 },
                    {   417,   15,  "DIGScan16_2",    99,    4,   21, 0x54000000, 0x00000000 },
                    {   425,   15,  "DIGScan16_2",    99,    4,   29, 0x55000000, 0x00000000 },
                    {   433,   15,  "DIGScan16_2",    99,    4,   37, 0x55400000, 0x00000000 },
                    {   441,   15,  "DIGScan16_2",    99,    4,   45, 0x55500000, 0x00000000 },
                    {   449,   15,  "DIGScan16_2",    99,    4,   53, 0x55540000, 0x00000000 },
                    {   457,   15,  "DIGScan16_2",    99,    4,   61, 0x55550000, 0x00000000 },
                    {   465,   15,  "DIGScan16_2",    99,    4,   69, 0x00010000, 0x00000000 },
                    {   473,   15,  "DIGScan16_2",    99,    4,   77, 0x00050000, 0x00000000 },
                    {   481,   15,  "DIGScan16_2",    99,    4,   85, 0x00150000, 0x00000000 },
                    {   489,   15,  "DIGScan16_2",    99,    4,   93, 0x00550000, 0x00000000 },
                    {   497,   15,  "DIGScan16_2",    99,    4,  101, 0x01550000, 0x00000000 },
                    {   505,   15,  "DIGScan16_2",    99,    4,  109, 0x05550000, 0x00000000 },
                    {   513,   15,  "DIGScan16_2",    99,    4,  117, 0x15550000, 0x00000000 },
                    {   521,   15,  "DIGScan16_2",    99,    4,  125, 0x55550000, 0x00000000 },
                    {   532,   19,  "DIGScan16_2",   118,    5,    5, 0x40000000, 0x00000000 },
                    {   540,   19,  "DIGScan16_2",   118,    5,   13, 0x50000000, 0x00000000 },
                    {   548,   19,  "DIGScan16_2",   118,    5,   21, 0x54000000, 0x00000000 },
                    {   556,   19,  "DIGScan16_2",   118,    5,   29, 0x55000000, 0x00000000 },
                    {   564,   19,  "DIGScan16_2",   118,    5,   37, 0x55400000, 0x00000000 },
                    {   572,   19,  "DIGScan16_2",   118,    5,   45, 0x55500000, 0x00000000 },
                    {   580,   19,  "DIGScan16_2",   118,    5,   53, 0x55540000, 0x00000000 },
                    {   588,   19,  "DIGScan16_2",   118,    5,   61, 0x55550000, 0x00000000 },
                    {   596,   19,  "DIGScan16_2",   118,    5,   69, 0x00010000, 0x00000000 },
                    {   604,   19,  "DIGScan16_2",   118,    5,   77, 0x00050000, 0x00000000 },
                    {   612,   19,  "DIGScan16_2",   118,    5,   85, 0x00150000, 0x00000000 },
                    {   620,   19,  "DIGScan16_2",   118,    5,   93, 0x00550000, 0x00000000 },
                    {   628,   19,  "DIGScan16_2",   118,    5,  101, 0x01550000, 0x00000000 },
                    {   636,   19,  "DIGScan16_2",   118,    5,  109, 0x05550000, 0x00000000 },
                    {   644,   19,  "DIGScan16_2",   118,    5,  117, 0x15550000, 0x00000000 },
                    {   652,   19,  "DIGScan16_2",   118,    5,  125, 0x55550000, 0x00000000 },
                    {   663,   23,  "DIGScan16_2",   137,    6,    5, 0x40000000, 0x00000000 },
                    {   671,   23,  "DIGScan16_2",   137,    6,   13, 0x50000000, 0x00000000 },
                    {   679,   23,  "DIGScan16_2",   137,    6,   21, 0x54000000, 0x00000000 },
                    {   687,   23,  "DIGScan16_2",   137,    6,   29, 0x55000000, 0x00000000 },
                    {   695,   23,  "DIGScan16_2",   137,    6,   37, 0x55400000, 0x00000000 },
                    {   703,   23,  "DIGScan16_2",   137,    6,   45, 0x55500000, 0x00000000 },
                    {   711,   23,  "DIGScan16_2",   137,    6,   53, 0x55540000, 0x00000000 },
                    {   719,   23,  "DIGScan16_2",   137,    6,   61, 0x55550000, 0x00000000 },
                    {   727,   23,  "DIGScan16_2",   137,    6,   69, 0x00010000, 0x00000000 },
                    {   735,   23,  "DIGScan16_2",   137,    6,   77, 0x00050000, 0x00000000 },
                    {   743,   23,  "DIGScan16_2",   137,    6,   85, 0x00150000, 0x00000000 },
                    {   751,   23,  "DIGScan16_2",   137,    6,   93, 0x00550000, 0x00000000 },
                    {   759,   23,  "DIGScan16_2",   137,    6,  101, 0x01550000, 0x00000000 },
                    {   767,   23,  "DIGScan16_2",   137,    6,  109, 0x05550000, 0x00000000 },
                    {   775,   23,  "DIGScan16_2",   137,    6,  117, 0x15550000, 0x00000000 },
                    {   783,   23,  "DIGScan16_2",   137,    6,  125, 0x55550000, 0x00000000 },
                };
                int nfails = sizeof(scan_pat_info)/sizeof(scan_pat_info[0]);

                struct digital_pat_info_t scan_pat_info_16_3[] = {
                    // cycle, vec,          pname, foffs, sreg, sbit,     fword1,     fword2
                    // ----, ----, --------------, -----, ----, ----, ----------, ----------
                    {   135,    7,  "DIGScan16_3",    61,    2,    1, 0x14000000, 0x00000000 },
                    {   258,    7,  "DIGScan16_3",    61,    2,  124, 0x00110000, 0x00000000 },
                    {   266,   11,  "DIGScan16_3",    80,    3,    1, 0x14000000, 0x00000000 },
                    {   268,   11,  "DIGScan16_3",    80,    3,    3, 0x54000000, 0x00000000 },
                    {   663,   23,  "DIGScan16_3",   137,    6,    5, 0x40000000, 0x00000000 },
                    {   671,   23,  "DIGScan16_3",   137,    6,   13, 0x50000000, 0x00000000 },
                    {   679,   23,  "DIGScan16_3",   137,    6,   21, 0x54000000, 0x00000000 },
                    {   687,   23,  "DIGScan16_3",   137,    6,   29, 0x55000000, 0x00000000 },
                    {   695,   23,  "DIGScan16_3",   137,    6,   37, 0x55400000, 0x00000000 },
                    {   703,   23,  "DIGScan16_3",   137,    6,   45, 0x55500000, 0x00000000 },
                    {   711,   23,  "DIGScan16_3",   137,    6,   53, 0x55540000, 0x00000000 },
                    {   719,   23,  "DIGScan16_3",   137,    6,   61, 0x55550000, 0x00000000 },
                    {   727,   23,  "DIGScan16_3",   137,    6,   69, 0x00010000, 0x00000000 },
                    {   735,   23,  "DIGScan16_3",   137,    6,   77, 0x00050000, 0x00000000 },
                    {   743,   23,  "DIGScan16_3",   137,    6,   85, 0x00150000, 0x00000000 },
                    {   751,   23,  "DIGScan16_3",   137,    6,   93, 0x00550000, 0x00000000 },
                    {   759,   23,  "DIGScan16_3",   137,    6,  101, 0x01550000, 0x00000000 },
                    {   767,   23,  "DIGScan16_3",   137,    6,  109, 0x05550000, 0x00000000 },
                    {   775,   23,  "DIGScan16_3",   137,    6,  117, 0x15550000, 0x00000000 },
                    {   783,   23,  "DIGScan16_3",   137,    6,  125, 0x55550000, 0x00000000 },
                };
                int nfails_16_3 = sizeof(scan_pat_info_16_3)/sizeof(scan_pat_info_16_3[0]);

                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(nfails, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                    for (int fcnt = 0; fcnt < nfails; fcnt++) {
                        CHECK_EQUAL(scan_pat_info[fcnt].cycle, cycleData.FailCycles[*siteItr][fcnt]);
                        if (dataWordSize == 1)
                            CHECK_EQUAL(scan_pat_info[fcnt].fword1, cycleData.Data[*siteItr][fcnt]);
                        else {
                            CHECK_EQUAL(scan_pat_info[fcnt].fword1, cycleData.Data[*siteItr][fcnt * 2]);
                            CHECK_EQUAL(scan_pat_info[fcnt].fword2, cycleData.Data[*siteItr][fcnt * 2 + 1]);
                        }
                    }
                }

                if (RunTime.BreakpointActive("AfterBurstFail"))
                    RunTime.Breakpoint("AfterBurstFail", StringS(
                            "After CaptureFailCycles(ScanBurst16_2) PackByCycle Dumping\n"));

                cout << "-------------------------------------" << endl;
                cout << "  Performing CaptureFailCycles(ScanBurst16_2) with PackByPins " << endl;
                cout << "-------------------------------------" << endl;
                // check captureFailCycles with pack-by-pins format
                cycleData = DIGITAL.CaptureFailCycles(logPins, "ScanBurst16_2", 1,
                        DIGITAL_PACK_BY_PINS, 1, numCycles);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(nfails, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]);  // 58 fails cycle / 32 + (remainder != 0) = 1 + 1 = 2
                    int fcnt = 0;
                    for (fcnt = 0; fcnt < nfails; fcnt++)
                        CHECK_EQUAL(scan_pat_info[fcnt].cycle, cycleData.FailCycles[*siteItr][fcnt]);
                    for (int pi = 0; pi < 32; pi++) {
                        int pmask = 0x80000000 >> pi;
                        unsigned int fword1 = 0;
                        for (fcnt = 0; fcnt < 32; fcnt++)
                            fword1 |= (scan_pat_info[fcnt].fword1 & pmask) ? (0x80000000 >> fcnt) : 0;
                        CHECK_EQUAL(fword1, cycleData.Data[*siteItr][pi * 2]);
                        unsigned int fword2 = 0;
                        for (fcnt = 32; fcnt < nfails; fcnt++)
                            fword2 |= (scan_pat_info[fcnt].fword1 & pmask) ? (0x80000000 >> (fcnt - 32)) : 0;
                        CHECK_EQUAL(fword2, cycleData.Data[*siteItr][pi * 2 + 1]);
                    }
                }

                if (RunTime.BreakpointActive("AfterBurstFail"))
                    RunTime.Breakpoint("AfterBurstFail", StringS(
                            "After CaptureFailCycles(ScanBurst16_2) Dumping DataPackByPins\n"));

                cout << "--------------------------------------------------------------------" << endl;
                cout << "  Performing TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
                cout << "--------------------------------------------------------------------" << endl;

                const int maxFails = 10;
                const bool enableDlog = true;
                // check datalog results for mode DIGITAL_COLLECT_PATTERN
                TMResultM resultM = DIGITAL.TestPattern(StringS("ScanBurst16_2"),
                        DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails),
                        enableDlog);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
                CHECK(resultM == TM_FAIL);

                IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                CHECK(numPatInfoRecs == maxFails);
                if (numPatInfoRecs != maxFails)
                    cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << endl;

                DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
                DumpPatternInfo(patternInfo);

                //        CHECK(patternInfo.Burst != UTL_VOID);
                CHECK(patternInfo.Setup != UTL_VOID);
                CHECK(patternInfo.BurstName == "ScanBurst16_2");
                CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                    CHECK(patternInfo.NumRecords[*siteItr] == maxFails);
                    if (patternInfo.NumRecords[*siteItr] != maxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                                << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << maxFails << endl;
                    }

                    if (patternInfo.NumRecords[*siteItr] == maxFails) {
                        for (int fnum = 0; fnum < maxFails; fnum++) {
                            CHECK_EQUAL(scan_pat_info[fnum].cycle, patternInfo.Count[*siteItr][fnum]);
                            CHECK(patternInfo.PatternObject[*siteItr][fnum] != UTL_VOID);
                            CHECK_EQUAL(scan_pat_info[fnum].vec, patternInfo.VecOffset[*siteItr][fnum]);
                            CHECK_EQUAL(scan_pat_info[fnum].pname, patternInfo.SourceFile[*siteItr][fnum]);
                            CHECK_EQUAL(scan_pat_info[fnum].foffs, patternInfo.SourceLine[*siteItr][fnum]);  // end of scan vector instead of true source line number
                            CHECK_EQUAL(scan_pat_info[fnum].sreg, patternInfo.ScanRegister[*siteItr][fnum]);
                            CHECK_EQUAL(scan_pat_info[fnum].sbit, patternInfo.ScanBit[*siteItr][fnum]);
                        }
                    }
                }

                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS(
                            "After TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_PATTERN\n"));

                cout << "----------------------------------------------------------------------" << endl;
                cout << "  Performing TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_PIN_FAILS"   << endl;
                cout << "----------------------------------------------------------------------" << endl;

                // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
                resultM = DIGITAL.TestPattern(StringS("ScanBurst16_2"), DigitalBurstModes(
                        DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                            resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
                CHECK(resultM == TM_FAIL);

                numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                CHECK(numPatInfoRecs == maxFails);
                if (numPatInfoRecs != maxFails)
                    cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << endl;

                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                DumpPatternPinInfo(patternPinInfo);

                CHECK(patternPinInfo.Pins != UTL_VOID);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK(patternPinInfo.NumRecords[*siteItr] == maxFails);                 
                    if (patternInfo.NumRecords[*siteItr] != maxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                                << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << maxFails << endl;
                    }

                    if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                        for (int fnum = 0; fnum < maxFails; fnum++) {
                            int nfpins = 0;
                            for (int pi = 0; pi < 32; pi++) {
                                bool stat = true;
                                if (scan_pat_info[fnum].fword1 & (0x80000000 >> pi)) {
                                    stat = false;
                                    nfpins++;
                                }
                                CHECK(patternPinInfo.PinStatus[*siteItr][fnum][pi] == stat); 
                            }
                            CHECK_EQUAL(nfpins, patternPinInfo.FailingPinsCount[*siteItr][fnum]);
                        }
                    }
                }
                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS(
                           "After TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_PIN_FAILS\n"));

                cout << "---------------------------------------------------------------------" << endl;
                cout << "  Performing TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_ALL_PINS"   << endl;
                cout << "---------------------------------------------------------------------" << endl;

                // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
                resultM = DIGITAL.TestPattern(StringS("ScanBurst16_2"), DigitalBurstModes(
                        DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                            resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
                CHECK(resultM == TM_FAIL);

                numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                CHECK(numPatInfoRecs == maxFails);
                if (numPatInfoRecs != maxFails)
                    cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << endl;

                patternPinInfo = DIGITAL.GetPatternPinInfo();

                CHECK(patternPinInfo.Pins != UTL_VOID);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK(patternPinInfo.NumRecords[*siteItr] == maxFails);
                    if (patternInfo.NumRecords[*siteItr] != maxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                                << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << maxFails << endl;
                    }

                    if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                        for (int fnum = 0; fnum < maxFails; fnum++) {
                            int nfpins = 0;
                            std::string dlchar("................................................................");
                            for (int pi = 0; pi < 32; pi++) {
                                bool stat = true;
                                if (scan_pat_info[fnum].fword1 & (0x80000000 >> pi)) {
                                    stat = false;
                                    nfpins++;
                                    dlchar[pi] = 'F';
                                }
                                CHECK(patternPinInfo.PinStatus[*siteItr][fnum][pi] == stat); 
                            }
                            CHECK_EQUAL(nfpins, patternPinInfo.FailingPinsCount[*siteItr][fnum]);
                            CHECK_EQUAL(dlchar.c_str(), patternPinInfo.DatalogChar[*siteItr][fnum]);
                        }
                    }
                }

                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS(
                                "After TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_ALL_PINS\n"));

                cout << "--------------------------------------------------------------------" << endl;
                cout << "  Performing TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_SCAN"   << endl;
                cout << "--------------------------------------------------------------------" << endl;

                const int scanMaxFails = 50;
                int num_pin_cyc_fails = 0, total_pin_cyc_fails = 0, fnum;
                for (fnum = 0; fnum < nfails; fnum++) {
                    for (int pi = 0; pi < 32; pi++) {
                        if (scan_pat_info[fnum].fword1 & (0x80000000 >> pi)) {
                            total_pin_cyc_fails++;
                            if (fnum < scanMaxFails)
                                num_pin_cyc_fails++;
                        }
                    }
                }
                // check datalog results for mode DIGITAL_COLLECT_SCAN
                resultM = DIGITAL.TestPattern(StringS("ScanBurst16_2"), DigitalBurstModes(
                        DIGITAL_COLLECT_SCAN, scanMaxFails), enableDlog);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                            resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
                CHECK(resultM == TM_FAIL);

                CHECK(DIGITAL.GetScanInfoAvailable() == true);
                IntM numScanFails = DIGITAL.GetNumScanFails();
                DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
                DumpScanInfo(scanInfo);

                CHECK_EQUAL(numScanFails, scanInfo.NumRecords);
                CHECK(scanInfo.Burst != UTL_VOID);
                CHECK(scanInfo.Setup != UTL_VOID);
                CHECK(scanInfo.Patterns.GetSize() >= 1);
                CHECK(scanInfo.Patterns[0] == "DIGScan16_2");
                CHECK(scanInfo.PatternCounts.GetSize() >= 1);
                CHECK(scanInfo.Pins.GetNumPins() > 0);

                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(num_pin_cyc_fails, scanInfo.NumRecords[*siteItr]);
                    CHECK_EQUAL(total_pin_cyc_fails, scanInfo.TotalFails[*siteItr]);

                    if (scanInfo.NumRecords[*siteItr] == num_pin_cyc_fails) {
                        int cnt = 0;
                        for (int fnum = 0; fnum < numScanFails && cnt < num_pin_cyc_fails; fnum++) {
                            for (int pi = 0; pi < 32; pi++) {

                                if ((scan_pat_info[fnum].fword1 & (0x80000000 >> pi)) && (cnt < num_pin_cyc_fails)) {
                                    CHECK_EQUAL(scan_pat_info[fnum].cycle, scanInfo.FailCount[*siteItr][cnt]);
                                    CHECK_EQUAL(scanInfo.Pins.Find(logPins[pi]), scanInfo.FailPin[*siteItr][cnt]);
                                    CHECK((scanInfo.ExpectAlias[*siteItr][cnt] == 'H') || (scanInfo.ExpectAlias[*siteItr][cnt] == 'L'));
                                    CHECK_EQUAL(scan_pat_info[fnum].vec, scanInfo.PatternVec[*siteItr][cnt]);
                                    CHECK_EQUAL(scan_pat_info[fnum].sreg, scanInfo.ScanRegister[*siteItr][cnt]);
                                    CHECK_EQUAL(scan_pat_info[fnum].sbit, scanInfo.ScanBit[*siteItr][cnt]);
                                    cnt++;
                                }
                            }
                        }
                    }
                }

                numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                CHECK(numPatInfoRecs == maxFails);
                if (numPatInfoRecs != maxFails)
                    cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << endl;

                patternInfo = DIGITAL.GetPatternInfo();
                DumpPatternInfo(patternInfo);
                patternPinInfo = DIGITAL.GetPatternPinInfo();

                CHECK(patternInfo.Setup != UTL_VOID);
                CHECK(patternInfo.BurstName == "ScanBurst16_2");
                CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                    CHECK(patternInfo.NumRecords[*siteItr] == maxFails);
                    if (patternInfo.NumRecords[*siteItr] != maxFails)
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] << ".  Expected = " << maxFails << endl;

                    if (patternInfo.NumRecords[*siteItr] == maxFails) {
                        for (int fnum = 0; fnum < maxFails; fnum++) {
                            CHECK_EQUAL(scan_pat_info[fnum].cycle, patternInfo.Count[*siteItr][fnum]);
                            CHECK(patternInfo.PatternObject[*siteItr][fnum] != UTL_VOID);
                            CHECK_EQUAL(scan_pat_info[fnum].vec, patternInfo.VecOffset[*siteItr][fnum]);
                            CHECK_EQUAL(scan_pat_info[fnum].pname, patternInfo.SourceFile[*siteItr][fnum]);
                            CHECK_EQUAL(scan_pat_info[fnum].foffs, patternInfo.SourceLine[*siteItr][fnum]);
                            CHECK_EQUAL(scan_pat_info[fnum].sreg, patternInfo.ScanRegister[*siteItr][fnum]);
                            CHECK_EQUAL(scan_pat_info[fnum].sbit, patternInfo.ScanBit[*siteItr][fnum]);
                            int nfpins = 0;
                            std::string dlchar("................................................................");
                            for (int pi = 0; pi < 32; pi++) {
                                bool stat = true;
                                if (scan_pat_info[fnum].fword1 & (0x80000000 >> pi)) {
                                    stat = false;
                                    nfpins++;
                                    dlchar[pi] = 'F';
                                }
                                CHECK(patternPinInfo.PinStatus[*siteItr][fnum][pi] == stat); 
                            }
                            CHECK_EQUAL(nfpins, patternPinInfo.FailingPinsCount[*siteItr][fnum]);
                            CHECK_EQUAL(dlchar.c_str(), patternPinInfo.DatalogChar[*siteItr][fnum]);
                        }
                    }
                }

                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS(
                            "After TestPattern(ScanBurst16_2) with Datalog DIGITAL_COLLECT_SCAN\n"));

                {
                cout << "--------------------------------------------------------------------" << endl;
                cout << "  Performing TestPattern(ScanBurst16_2_3) with Datalog DIGITAL_COLLECT_SCAN"   << endl;
                cout << "--------------------------------------------------------------------" << endl;

                const int scanMaxFails = nfails + nfails_16_3; /* for DIGScan16_2, DIGScan16_3 */
                int num_pin_cyc_fails = 0, total_pin_cyc_fails = 0, fnum;
                for (fnum = 0; fnum < nfails; fnum++) {
                    for (int pi = 0; pi < 32; pi++) {
                        if (scan_pat_info[fnum].fword1 & (0x80000000 >> pi)) {
                            total_pin_cyc_fails++;
                            if (fnum < scanMaxFails)
                                num_pin_cyc_fails++;
                        }
                    }
                }
                // std::cout << "----------1. After DIGScan16_2 ----------, num_pin_cyc_fails:" << num_pin_cyc_fails << ", total_pin_cyc_fails: " << total_pin_cyc_fails << ", fnum: " << fnum << std::endl;
                for (fnum = 0; fnum < nfails_16_3; fnum++) {
                    for (int pi = 0; pi < 32; pi++) {
                        if (scan_pat_info_16_3[fnum].fword1 & (0x80000000 >> pi)) {
                            total_pin_cyc_fails++;
                            if (fnum < scanMaxFails)
                                num_pin_cyc_fails++;
                        }
                    }
                }
                // std::cout << "----------2. After DIGScan16_3 ----------, num_pin_cyc_fails:" << num_pin_cyc_fails << ", total_pin_cyc_fails: " << total_pin_cyc_fails << ", fnum: " << fnum << std::endl;
                // check datalog results for mode DIGITAL_COLLECT_SCAN
                resultM = DIGITAL.TestPattern(StringS("ScanBurst16_2_3"), DigitalBurstModes(DIGITAL_COLLECT_SCAN, scanMaxFails), enableDlog);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
                CHECK(resultM == TM_FAIL);

                CHECK(DIGITAL.GetScanInfoAvailable() == true);
                IntM numScanFails = DIGITAL.GetNumScanFails();
                DigitalScanInfoStruct scanInfo = DIGITAL.GetScanInfo();
                DumpScanInfo(scanInfo);

                CHECK_EQUAL(numScanFails, scanInfo.NumRecords);
                CHECK(scanInfo.Burst != UTL_VOID);
                CHECK(scanInfo.Setup != UTL_VOID);
                CHECK(scanInfo.Patterns.GetSize() >= 2);
                CHECK(scanInfo.Patterns[0] == "DIGScan16_2");
                CHECK(scanInfo.Patterns[1] == "DIGScan16_3");
                CHECK(scanInfo.PatternCounts.GetSize() >= 2);
                CHECK(scanInfo.Pins.GetNumPins() > 0);

                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(num_pin_cyc_fails, scanInfo.NumRecords[*siteItr]);
                    CHECK_EQUAL(total_pin_cyc_fails, scanInfo.TotalFails[*siteItr]);

                    if (scanInfo.NumRecords[*siteItr] == num_pin_cyc_fails) {
                        int cnt = 0;
                        // Check failures from DIGScan16_2,DIGScan16_3
                        for (int fnum = 0; fnum < nfails && cnt < num_pin_cyc_fails; fnum++) {
                            for (int pi = 0; pi < 32; pi++) {
                                if ((scan_pat_info[fnum].fword1 & (0x80000000 >> pi)) && (cnt < num_pin_cyc_fails)) {
                                    CHECK_EQUAL(scan_pat_info[fnum].cycle, scanInfo.FailCount[*siteItr][cnt]);
                                    CHECK_EQUAL(scanInfo.Pins.Find(logPins[pi]), scanInfo.FailPin[*siteItr][cnt]);
                                    CHECK((scanInfo.ExpectAlias[*siteItr][cnt] == 'H') || (scanInfo.ExpectAlias[*siteItr][cnt] == 'L'));
                                    CHECK_EQUAL(scan_pat_info[fnum].vec, scanInfo.PatternVec[*siteItr][cnt]);
                                    CHECK_EQUAL(scan_pat_info[fnum].sreg, scanInfo.ScanRegister[*siteItr][cnt]);
                                    CHECK_EQUAL(scan_pat_info[fnum].sbit, scanInfo.ScanBit[*siteItr][cnt]);
                                    cnt++;
                                }
                            }
                        }
                        // Check failures from DIGScan16_3
                        int DIGScan16_3_start_cycle_count = 788;
                        for (int fnum = 0; fnum < nfails_16_3 && cnt < num_pin_cyc_fails; fnum++) {
                            for (int pi = 0; pi < 32; pi++) {
                                if ((scan_pat_info_16_3[fnum].fword1 & (0x80000000 >> pi)) && (cnt < num_pin_cyc_fails)) {
                                    CHECK_EQUAL(scan_pat_info_16_3[fnum].cycle + DIGScan16_3_start_cycle_count, scanInfo.FailCount[*siteItr][cnt]);
                                    CHECK_EQUAL(scanInfo.Pins.Find(logPins[pi]), scanInfo.FailPin[*siteItr][cnt]);
                                    CHECK((scanInfo.ExpectAlias[*siteItr][cnt] == 'H') || (scanInfo.ExpectAlias[*siteItr][cnt] == 'L'));
                                    CHECK_EQUAL(scan_pat_info_16_3[fnum].vec, scanInfo.PatternVec[*siteItr][cnt]);
                                    CHECK_EQUAL(scan_pat_info_16_3[fnum].sreg, scanInfo.ScanRegister[*siteItr][cnt]);
                                    CHECK_EQUAL(scan_pat_info_16_3[fnum].sbit, scanInfo.ScanBit[*siteItr][cnt]);
                                    cnt++;
                                }
                            }
                        }
                    }
                }

                if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(ScanBurst16_2_3) with Datalog DIGITAL_COLLECT_SCAN\n"));
                }
            }

            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(ScanBurst16)" << endl;
            cout << "-------------------------------" << endl;
            TIME.Wait(1.0);
            resultM = DIGITAL.TestPattern("ScanBurst16", true, TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                    RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
                int32 ScanBurstCycle = 1440;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(ScanBurstCycle, cycleCount);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst16 (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After TestPattern(ScanBurst16)\n"));      

            cout << "-------------------------------" << endl;
            cout << "  Performing TestPattern(ScanBurst16_Rev)" << endl;
            cout << "-------------------------------" << endl;
            TIME.Wait(1.0);
            resultM = DIGITAL.TestPattern("ScanBurst16_Rev", true, TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                    RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
                int32 ScanBurstCycle = 1440;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(ScanBurstCycle, cycleCount);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst16_Rev (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After TestPattern(ScanBurst16_Rev)\n"));      
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst2) 2 channels" << endl;
            cout << "-------------------------------" << endl;

            DIGITAL.StartPattern("ScanBurst2");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
                int32 ScanBurstCycle = 2433;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurstCycle);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After StartPattern(ScanBurst2 for 2 channels)\n"));

            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst4) 4 scan channels" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern("ScanBurst4");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
                int32 ScanBurstCycle = 1000;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurstCycle);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After StartPattern(ScanBurst4)\n"));

            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst6) 6 scan channels" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern("ScanBurst6");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
                int32 ScanBurstCycle = 928;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurstCycle);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After StartPattern(ScanBurst6)\n"));

            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst8) 8 scan channels" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern("ScanBurst8");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
                int32 ScanBurstCycle = 618;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurstCycle);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After StartPattern(ScanBurst8) with 8 channels\n"));

            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst32) 32 channels" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern("ScanBurst32");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
                int32 ScanBurstCycle = 832;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurstCycle);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After StartPattern(ScanBurst32) 32 channels\n"));

            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst60) 60channels" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern("ScanBurst60");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
                int32 ScanBurstCycle = 1200;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurstCycle);
                if (cycleCount != ScanBurstCycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurstCycle << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstScan"))
                RunTime.Breakpoint("AfterBurstScan", StringS(
                        "After StartPattern(ScanBurst60) 60 channels\n"));
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }

    cout << "End of TEST(GXScanPatternTest)" << endl;
}

TEST(GXJumpJSRITest)
{
    if (!(hut_debug_code & ENABLE_JMPJSR_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXJumpJSRITest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXJumpJSRITest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM resultM;

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(DIGPat400) with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(StringS("DIGPat400"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
            int32 DigPat400Cycle = 400;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == DigPat400Cycle);
            if (cycleCount != DigPat400Cycle) {
                cout << "Perform burst (StartPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << DigPat400Cycle << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
            RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                    "After StartPattern(DIGPat400)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(DIGPat400)  with JMP, CJMP, JSR instruction " << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("DIGPat400"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 DigPat400Cycle = 400;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == DigPat400Cycle);
            if (cycleCount != DigPat400Cycle) {
                cout << "Perform burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << DigPat400Cycle << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
            RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                    "After TestPattern(DIGPat400)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(DIGPat400)  with JMP, CJMP, JSR instruction " << endl;
        cout << "   using Set/GetJSRIAddress(): delay job till next run" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.SetTimeout(1);
        StringM LabelSet("DIGPat400.JsrLabel2");
        DIGITAL.SetJSRIAddress(LabelSet);     
        StringM LabelGet = DIGITAL.GetJSRIAddress();
        CHECK(LabelGet.Valid());
            CHECK_EQUAL(LabelSet, LabelGet);    

        TIME.Wait(1.0);
        DIGITAL.ExecutePattern("DIGPat400");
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
            int32 DigPat400Cycle = 400;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == DigPat400Cycle);
            if (cycleCount != DigPat400Cycle) {
                cout << "Perform burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << DigPat400Cycle << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
            RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                    "After ExecutePattern(DIGPat400)\n"));

        
        if (hut_debug_code & ENABLE_JSR_MSPG_TEST) {
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(JumpBurstMS) with Jump to MSPG pattern" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern(StringS("JumpBurstMS"));
            resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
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
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == JumpBurstMSCycleCount);
                if (cycleCount != JumpBurstMSCycleCount) {
                    cout << "Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << JumpBurstMSCycleCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
                RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                        "After TestPattern(JumpBurstMSCycleCount)\n"));
        }

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(CheckLimitCyclesBurst) to check 192 cycles boundary burst" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(StringS("CheckLimitCyclesBurst"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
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
        if (IsOnTester()) {
            int32 CheckLimitCyclesBurstCycle = 957;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == CheckLimitCyclesBurstCycle);
            if (cycleCount != CheckLimitCyclesBurstCycle) {
                cout << "Perform burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << CheckLimitCyclesBurstCycle << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterCheckLimitCyclesBurst"))
            RunTime.Breakpoint("AfterCheckLimitCyclesBurst", StringS(
                    "After TestPattern(CheckLimitCyclesBurst)\n"));

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(JSRIBurst_CaseA) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;
        const unsigned int maxLoop = 13;  
        StringM jsriLabel[maxLoop] = {"JSRIPat.Sub3", 
                                 "JSRIPat.Sub2", 
                                 "JSRIPat.Sub5", 
                                 "JSRIPat.Sub6",
                                 "JSRIPat.Sub4", 
                                 "JSRIPat.Sub8", 
                                 "JSRIPat.Sub1",
                                 "JSRIPat.Sub7", 
                                 "JSRIPat.Sub2", 
                                 "JSRIPat.Sub9",
                                 "JSRIPat1.Sub6_1", 
                                 "JSRIPat.Sub10",
                                 "JSRIPat1.Sub4_1"};
        unsigned int expectedCounts[maxLoop] = {136, 114, 130, 508, 406, 204, 94, 501, 114, 7012, 608, 137, 506};        
        DIGITAL.SetTimeout(5); 
        resultM = DIGITAL.TestPattern(StringS("JSRIBurst_CaseA"), false, TM_NOTEST);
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
        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterJSRIBurst"))
            RunTime.Breakpoint("AfterJSRIBurst", StringS(
                    "After WaitForFlag(CPUFLAG, true)\n"));
        int32 JSRIPatCycle = 7;
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK_EQUAL(JSRIPatCycle, cycleCount);
            if (cycleCount != JSRIPatCycle) {
                cout << "Perform burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << JSRIPatCycle << endl;
            }
        }
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.SetJSRIAddress(jsriLabel[i]);     

            // advance back LOOP_CPU pattern loop sp JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (IsOnTester()) CHECK(status == false);  

            if (RunTime.BreakpointActive("AfterJSRIBurst"))
                RunTime.Breakpoint("AfterJSRIBurst", StringS(
                        "After WaitForFlag(CPUFLAG, true)\n"));
             
            if (IsOnTester()) {
                JSRIPatCycle += expectedCounts[i];
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(JSRIPatCycle, cycleCount);
                if (cycleCount != JSRIPatCycle) {
                    cout << "Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }
            }
        }
        if (RunTime.BreakpointActive("AfterJSRIBurst"))
            RunTime.Breakpoint("AfterJSRIBurst", StringS(
                    "After StartPattern(JSRIBurst_CaseA)()\n"));

        // Abort the CPU_LOOP pattern, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th0) for transition testing"   << endl;
        cout << "------------------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th0"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
 
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0CycleCount);
            if (cycleCount != pat0CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th0)\n"));


        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(JSRIBurst_CaseB) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(3); 
        DigitalPatternStatusM patstatus;
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            DIGITAL.SetJSRIAddress(jsriLabel[i]);     
            DIGITAL.StartPattern(StringS("JSRIBurst_CaseB"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                         << ".  Expected = TM_PASS Loopi = " << i << endl;
                }
            }

            if (IsOnTester()) {
                int32 JSRIPatCycle = expectedCounts[i]+101; // TCI_OFF effect next cycle so +1
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(JSRIPatCycle, cycleCount);
                if (cycleCount != JSRIPatCycle) {
                    cout << "Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }
            }
            
            if (RunTime.BreakpointActive("AfterJSRIBurst"))
                RunTime.Breakpoint("AfterJSRIBurst", StringS(
                        "After StartPattern(JSRIBurst_CaseB)()\n"));
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << endl << "End of TEST(GXJumpJSRITest)" << endl;
}

TEST(GXJumpJSRITest_HWMS)
{
    if (!(hut_debug_code & ENABLE_JMPJSR_HWMS_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXJumpJSRITest_HWMS)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXJumpJSRITest_HWMS)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1_HWMS");
    CHECK(setupObjects.Valid());
    {

        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2); 

        BoolM flags;
        BoolM status;
        TMResultM resultM;

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing TestPattern(JSRIBurst_HWMS_CaseA) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;
        const unsigned int maxLoop1 = 4;  
        StringM jsriLabel1(""), jsriLabel2(""), jsriLabel3(""), jsriLabel4("");
        IntM expectedCount1, expectedCount2, expectedCount3, expectedCount4;
        int site_counter = 0;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr, ++site_counter) {
            SITE curSite = *siteItr;
            switch (site_counter % 3) {
            case 0:
                jsriLabel1[curSite] = "JSRIPat_HWMS.Sub3";
                jsriLabel2[curSite] = "JSRIPat_HWMS.Sub6";
                jsriLabel3[curSite] = "JSRIPat_HWMS.Sub1";
                jsriLabel4[curSite] = "JSRIPat_HWMS.Sub9";
                expectedCount1[curSite] = 136;  
                expectedCount2[curSite] = 508;
                expectedCount3[curSite] = 94;
                expectedCount4[curSite] = 7012;
                break;
            case 1:
                jsriLabel1[curSite] = "JSRIPat_HWMS.Sub2";
                jsriLabel2[curSite] = "JSRIPat_HWMS.Sub4";
                jsriLabel3[curSite] = "JSRIPat_HWMS.Sub7";
                jsriLabel4[curSite] = "JSRIPat1_HWMS.Sub6_1";
                expectedCount1[curSite] = 114;
                expectedCount2[curSite] = 406;
                expectedCount3[curSite] = 501;
                expectedCount4[curSite] = 608;
                break;
            case 2:
                jsriLabel1[curSite] =  "JSRIPat_HWMS.Sub5";
                jsriLabel2[curSite] = "JSRIPat_HWMS.Sub8";
                jsriLabel3[curSite] = "JSRIPat_HWMS.Sub2";
                jsriLabel4[curSite] = "JSRIPat_HWMS.Sub10";
                expectedCount1[curSite] = 130;
                expectedCount2[curSite] = 204;
                expectedCount3[curSite] = 114;
                expectedCount4[curSite] = 137;
                break;
            }
        }
                                                  
        resultM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMS_CaseA"), false, TM_NOTEST);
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
        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterJSRIBurst"))
            RunTime.Breakpoint("AfterJSRIBurst", StringS(
                    "After WaitForFlag(CPUFLAG, true)\n"));
        IntM JSRIPatCycle = 7;
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK_EQUAL(JSRIPatCycle, cycleCount);
            if (JSRIPatCycle != cycleCount) {
                cout << "Perform burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << JSRIPatCycle << endl;
            }
        }
        for (int i = 0; i < maxLoop1; i++)
        {
            StringM jsriLabel;
            IntM    expectedCycleCount;
            if (i == 0) {
                jsriLabel = jsriLabel1; 
                expectedCycleCount = expectedCount1;
            } else if (i == 1) {
                jsriLabel = jsriLabel2; 
                expectedCycleCount = expectedCount2;
            } else if (i == 2) {
                jsriLabel = jsriLabel3; 
                expectedCycleCount = expectedCount3;
            } else if (i == 3) {
                jsriLabel = jsriLabel4; 
                expectedCycleCount = expectedCount4;
            }
            DIGITAL.SetJSRIAddress(jsriLabel);     

            // advance back LOOP_CPU pattern loop sp JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (IsOnTester()) CHECK(status == false);  

            if (RunTime.BreakpointActive("AfterJSRIBurst"))
                RunTime.Breakpoint("AfterJSRIBurst", StringS(
                        "After WaitForFlag(CPUFLAG, true)\n"));

            if (IsOnTester()) {
                Sites save_sites = ActiveSites;
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    RunTime.SetActiveSites(*s1);
                    JSRIPatCycle[*s1] += expectedCycleCount[*s1];
                    int32 cycleCount = getTotalCycleCountFunc(pins);
                    CHECK_EQUAL(JSRIPatCycle[*s1], cycleCount);
                    if (JSRIPatCycle[*s1] != cycleCount) {
                        cout << "Perform burst (TestPattern) cycle count = "
                              << cycleCount;
                        cout << ".  Expected = " << JSRIPatCycle[*s1] << endl;
                    }
                }
                RunTime.SetActiveSites(save_sites);
            }
        }
        if (RunTime.BreakpointActive("AfterJSRIBurst"))
            RunTime.Breakpoint("AfterJSRIBurst", StringS(
                    "After StartPattern(JSRIBurst_HWMS_CaseA)()\n"));

        // Abort the CPU_LOOP pattern, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th0_HWMS) for transition testing"   << endl;
        cout << "------------------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th0_HWMS"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                           : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                        : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == pat0HWMSCycleCount);
            if (cycleCount != pat0HWMSCycleCount) {
                cout << "Normal burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << pat0HWMSCycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th0_HWMS)\n"));


        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(JSRIBurst_HWMS_CaseB) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(3);
        DigitalPatternStatusM  patstatus;
        for (int i = 0; i < maxLoop1; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            StringM jsriLabel;
            IntM    expectedCycleCount;
            if (i == 0) {
                jsriLabel = jsriLabel1; 
                expectedCycleCount = expectedCount1;
            } else if (i == 1) {
                jsriLabel = jsriLabel2; 
                expectedCycleCount = expectedCount2;
            } else if (i == 2) {
                jsriLabel = jsriLabel3; 
                expectedCycleCount = expectedCount3;
            } else if (i == 3) {
                jsriLabel = jsriLabel4; 
                expectedCycleCount = expectedCount4;
            }
            DIGITAL.SetJSRIAddress(jsriLabel);     
            DIGITAL.StartPattern(StringS("JSRIBurst_HWMS_CaseB"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                         << ".  Expected = TM_PASS Loopi = " << i << endl;
                }
            }

            if (IsOnTester()) {

                Sites save_sites = ActiveSites;
                for (SiteIter s1 = ActiveSites.Begin(); !s1.End(); ++s1) {
                    RunTime.SetActiveSites(*s1);
                    IntS JSRIPatCycle = expectedCycleCount[*s1] + 101;
                    unsigned int cycleCount = getTotalCycleCountFunc(pins);
                    CHECK_EQUAL(JSRIPatCycle, cycleCount);
                    if (JSRIPatCycle != cycleCount) {
                        cout << "Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                        cout << ".  Expected = " << JSRIPatCycle << endl;
                    }
                }
                RunTime.SetActiveSites(save_sites);
            }

            if (RunTime.BreakpointActive("AfterJSRIBurst"))
                RunTime.Breakpoint("AfterJSRIBurst", StringS(
                        "After StartPattern(JSRIBurst_HWMS_CaseB)()\n"));
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXJumpJSRITest_HWMS)" << endl;
}

TEST(GXFailLogTest)
{
    if ((!(hut_debug_code & ENABLE_FAILLOG_TEST) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXFailLogTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXFailLogTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        StringS Burst_Th1 = "Th1"; // "regular" pattern, no failures
        StringS Burst_Th2 = "Th2"; // long, low-speed pattern
        StringS Burst_Th3 = "Th3"; // pattern with failures (half-way-thru)
        StringS Burst_Th4 = "Th4"; // pattern with failures and ignoreCount to ignore them all
        StringS Burst_Th4Fail = "Th4Fail"; // pattern pat3c with failures and failOn.FailOff and ignoreCount to ignore certain fails

        PinML logPins("TPins"); // ("PinsWithoutClks"); 
        int nPins = logPins.GetNumPins();
        DigitalPackedFailsStruct cycleData;
        TMResultM resultM;
 
        // can only be run on the tester because it depends on specific hardware behavior
        {
            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th1) PackByCycle" << endl;
            cout << "-------------------------------------" << endl;

            // check CaptureFailCycles with pack-by-cycle format
            int startCycle = 1;
            int maxCycles = Th1CycleCount - (startCycle - 1);
            int numCycles = 1000 > maxCycles ? maxCycles : 1000;

            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1,
                    DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);    // 0 fails cycles
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);  // 0 fails cycle / 32 + (remainder != 0) = 0 + 0 = 0
            }

            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th1) PackByCycle Dumping\n"));

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th1) PackByPins" << endl;
            cout << "-------------------------------------" << endl;
            // check CaptureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1,
                    DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);
            }

            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th1) PackByPins Dumping\n"));
            
            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) PackByCycle " << endl;
            cout << "------------------------------------" << endl;
            int dataWordSize = nPins / 32 + ((nPins % 32) ? 1 : 0);
            // check CaptureAllCycles with pack-by-cycle format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1,
                    DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }
            //DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureAllCycles(Th1) PackByCycle Dumping\n"));

            // check CaptureAllCycles with pack-by-pins format
            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) PackByPins " << endl;
            cout << "------------------------------------" << endl;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1,
                    DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(32, cycleData.DataWordSize[*siteItr]); // numCycles / 32 + (remainder != 0) = 1000/32 + 1 = 32
            }                   
            //DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureAllCycles(Th1) PackByPins Dumping\n"));
            
            cout << "---------------------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) with MaxCycle=1  " << endl;
            cout << "---------------------------------------------------" << endl;

            // check captureAllCycles with maxFail limit = 1
            startCycle = 1;
            numCycles = 1;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1,
                    DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureAllCycles(Th1) with MaxCycle=1 Dumping\n"));
            
            cout << "-------------------------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) PackByCycle with StartCycle=25  " << endl;
            cout << "-------------------------------------------------------" << endl;

            // check captureAllCycles with startCycle = 25
            startCycle = 25;
            maxCycles =  Th1CycleCount - (startCycle - 1);
            numCycles = 1000 > maxCycles ? maxCycles : 1000;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1,
                    DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }
            
            //DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureAllCycles(Th1) PackByCycle with startCycle=25 Dumping\n"));
            
            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with PackByCycle " << endl;
            cout << "-------------------------------------" << endl;
            // check captureFailCycles with pack-by-cycles format
            numCycles = 1000;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1,
                    DIGITAL_PACK_BY_CYCLE, 1, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(102, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                CHECK_EQUAL(49, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(50, cycleData.FailCycles[*siteItr][1]);
                for (int idx = 0; idx < 100; idx++)
                    CHECK_EQUAL(51+idx, cycleData.FailCycles[*siteItr][2+idx]);
                if ((hut_debug_code & ENABLE_16CHANNELS_TEST) ) {
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][0]); //cycle49 P001, P003, 
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle49    
                    CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][2]); //cycle50 P001, P003, P005, P007
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle50
                } else {
                    // for 64chans/site
                    CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][0]); //cycle49 P001, P003, P025, P027
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle49    
                    CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][2]); //cycle50 P001, P003, P005, P007, P025, P027, P029, P031
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle50
                    CHECK_EQUAL(0x55555555, cycleData.Data[*siteItr][4]); //cycle51 P001,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31
                    CHECK_EQUAL(0x55555550, cycleData.Data[*siteItr][5]); //cycle51 P0033,35,37,39,41,43,45,47,49,51,53,55,57,59
                }
            }
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th3) PackByCycle Dumping\n"));


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3) with PackByPins, startCycle = 0 " << endl;
            cout << "-------------------------------------" << endl;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1,  DIGITAL_PACK_BY_CYCLE, 0, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(102, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3) with PackByPins, startCycle = -1 " << endl;
            cout << "-------------------------------------" << endl;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1,  DIGITAL_PACK_BY_CYCLE, -1, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
            }


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with PackByPins " << endl;
            cout << "-------------------------------------" << endl;
            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1,
                    DIGITAL_PACK_BY_PINS, 1, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(102, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(4, cycleData.DataWordSize[*siteItr]);  // 102 fails cycle / 32 + (remainder != 0) = 3 + 1 = 4
                CHECK_EQUAL(49, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(50, cycleData.FailCycles[*siteItr][1]);
                for (int idx = 0; idx < 100; idx++)
                    CHECK_EQUAL(51+idx, cycleData.FailCycles[*siteItr][2+idx]);
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][0]); // P000 pass all
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]);                                                       
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][2]);
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]);                 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][4]); // P001 fail all 102 cycles
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][5]); 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][6]);
                CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][7]);
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][12]); // P003 fail all 102 cycles
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][13]); 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][14]);
                CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][15]);
                CHECK_EQUAL(0x7FFFFFFF, cycleData.Data[*siteItr][20]); // P005 fail 101 cycles pass cycle 49
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][21]); 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][22]);
                CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][23]);
                CHECK_EQUAL(0x7FFFFFFF, cycleData.Data[*siteItr][28]); // P007 fail 101 cycles pass cycle 49
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][29]); 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][30]);
                CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][31]);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0x3FFFFFFF, cycleData.Data[*siteItr][36]); // P009 fail 100 cycles pass cycle 49, 50
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][37]); 
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][38]);
                    CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][39]);
                    CHECK_EQUAL(0x3FFFFFFF, cycleData.Data[*siteItr][44]); // P0011 fail 100 cycles pass cycle 49, 50
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][45]); 
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][46]);
                    CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][47]);
                }
            }
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);

            if (RunTime.BreakpointActive("AfterBurstFail1"))
                RunTime.Breakpoint("AfterBurstFail1", StringS(
                        "After CaptureFailCycles(Th3) Dumping DataPackByPins\n"));

            cout << "----------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with MaxFail=1  " << endl;
            cout << "----------------------------------------------------" << endl;
            // check captureFailCycles with maxFail limit = 1
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1,
                    DIGITAL_PACK_BY_CYCLE, 1, 1);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                CHECK_EQUAL(49, cycleData.FailCycles[*siteItr][0]);
                // for 64chans/site
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][0]); //cycle49 P001, P003, P025, P027
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle49    
                } else {
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][0]); //cycle49 P001, P003
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle49    
                }
            }
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail1"))
                RunTime.Breakpoint("AfterBurstFail1", StringS(
                        "After CaptureFailCycles(Th3) Dumping\n"));

            cout << "--------------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with StartCycle=49  " << endl;
            cout << "--------------------------------------------------------" << endl;
            // check captureFailCycles with startCycle = 49
            startCycle=49;  
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1,
                    DIGITAL_PACK_BY_CYCLE, startCycle, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(102, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                CHECK_EQUAL(49,cycleData.FailCycles[*siteItr][0]);
                // for 64chans/site
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][0]); //cycle49 P001, P003, P025, P027
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle49    
                    CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][2]); //cycle50 P001, P003, P005, P007, P025, P027, P029, P031)
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); // cycle 50
                    CHECK_EQUAL(0x55555555, cycleData.Data[*siteItr][4]); //cycle51 P001,3,5,7,9,11,13,15,17,19,21,23,25,27,29,31
                    CHECK_EQUAL(0x55555550, cycleData.Data[*siteItr][5]); //cycle51 P0033,35,37,39,41,43,45,47,49,51,53,55,57,59
                } else {
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][0]); //cycle49 P001, P003
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle49    
                    CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][2]); //cycle50 P001, P003, P005, P007
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); // cycle 50
                    CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][4]); //cycle51 P001,3,5,7,
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][5]); //cycle51 
                }
            }
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th3) Dumping\n"));

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3) PackByCycle  " << endl;
            cout << "------------------------------------" << endl;

            startCycle = 1;
            maxCycles = Th3CycleCount - (startCycle - 1);
            numCycles = 1000 > maxCycles ? maxCycles : 1000;
            // check captureAllCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1,
                    DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }

            //DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th3) PackByCycle\n"));


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3) with PackByPins " << endl;
            cout << "-------------------------------------" << endl;
            // check captureAllCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1,
                    DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(19, cycleData.DataWordSize[*siteItr]); // Th3CycleCount:600 / 32 + (remainder != 0)
            }

            //DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th3) PackByPins\n"));

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th4)  " << endl;
            cout << "-------------------------------------" << endl;
            numCycles = 94;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th4, 1,
                    DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);
            }
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th4) Dumping PackByCycle\n"));




            // SPR154472
            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th4Fail) with PackByPins " << endl;
            cout << "-------------------------------------" << endl;
            numCycles = 1000;
            int failCounts;
            if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) 
                failCounts = 16;
            else failCounts = 9;
            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th4Fail, 1,
                    DIGITAL_PACK_BY_PINS, 1, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(failCounts, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);  // failCounts fails cycle / 32 + (remainder != 0) = 0 + 1 = 1
                for (int fc = 0; fc < failCounts; fc++) {
                    if ((hut_debug_code & ENABLE_16CHANNELS_TEST) && (fc >= 4))
                        CHECK_EQUAL(167+fc, cycleData.FailCycles[*siteItr][fc]);
                    else
                        CHECK_EQUAL(160+fc, cycleData.FailCycles[*siteItr][fc]);
                }
                if (hut_debug_code & ENABLE_16CHANNELS_TEST) {
                    CHECK_EQUAL(0x81800000, cycleData.Data[*siteItr][1]); // P001 fail 1st, 8th and 9th cycle
                    CHECK_EQUAL(0x42000000, cycleData.Data[*siteItr][3]); // P003 fail 2th, 7th cycles
                    CHECK_EQUAL(0x24800000, cycleData.Data[*siteItr][5]); // P005 fail 3nd, 6th and 9th cycle
                    CHECK_EQUAL(0x18000000, cycleData.Data[*siteItr][7]); // P007 fail 4st, 5th cycles
                } else {
                    CHECK_EQUAL(0x80030000, cycleData.Data[*siteItr][1]); // P001 fail 1st, 15th and 16th cycle
                    CHECK_EQUAL(0x40040000, cycleData.Data[*siteItr][3]); // P003 fail 2th, 14th cycles
                    CHECK_EQUAL(0x20090000, cycleData.Data[*siteItr][5]); // P005 fail 3nd, 13th and 16th cycle
                    CHECK_EQUAL(0x10100000, cycleData.Data[*siteItr][7]); // P007 fail 4st, 12th cycles
                    CHECK_EQUAL(0x08210000, cycleData.Data[*siteItr][9]); // P009 fail 5th, 11th and 16th cycles
                    CHECK_EQUAL(0x04400000, cycleData.Data[*siteItr][11]); // P011 fail 6th, 10th cycles
                    CHECK_EQUAL(0x02810000, cycleData.Data[*siteItr][13]); // P013 fail 7th, 9th and 16 cycles
                    CHECK_EQUAL(0x01000000, cycleData.Data[*siteItr][15]); // P015 fail 8th cycle
                    CHECK_EQUAL(0x01010000, cycleData.Data[*siteItr][17]); // P017 fail 8th and 16th cycle 
                    CHECK_EQUAL(0x01000000, cycleData.Data[*siteItr][19]); // P019 fail 8th cycle
                    CHECK_EQUAL(0x01010000, cycleData.Data[*siteItr][21]); // P021 fail 8th and 16th  cycle
                    CHECK_EQUAL(0x01000000, cycleData.Data[*siteItr][23]); // P023 fail 8th cycle
                    CHECK_EQUAL(0x80030000, cycleData.Data[*siteItr][25]); // P025 fail 1st, 15th and 16th cycle
                    CHECK_EQUAL(0x40040000, cycleData.Data[*siteItr][27]); // P027 fail 2th, 14th cycles
                    CHECK_EQUAL(0x20090000, cycleData.Data[*siteItr][29]); // P029 fail 3nd, 13th and 16th cycle
                    CHECK_EQUAL(0x10100000, cycleData.Data[*siteItr][31]); // P031 fail 4st, 12th cycles
                }
            }

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th4Fail) Dumping DataPackByPins\n"));

            cout << "----------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th4Fail) with MaxFail=1  " << endl;
            cout << "----------------------------------------------------" << endl;
            // check captureFailCycles with maxFail limit = 1
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th4Fail, 1,
                    DIGITAL_PACK_BY_CYCLE, 1, 1);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                CHECK_EQUAL(160, cycleData.FailCycles[*siteItr][0]);
                if (hut_debug_code & ENABLE_16CHANNELS_TEST) {
                    CHECK_EQUAL(0x40000000, cycleData.Data[*siteItr][0]); //cycle160 P001 fail)
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle160 2nd word
                } else {
                    CHECK_EQUAL(0x40000040, cycleData.Data[*siteItr][0]); //cycle160 P001, P025 fail)
                    CHECK_EQUAL(0x00004000, cycleData.Data[*siteItr][1]); //cycle160 P49 fail)
                }
            }
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th4Fail) Dumping\n"));

            cout << "--------------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th4Fail) with StartCycle=170  " << endl;
            cout << "--------------------------------------------------------" << endl;
            // check captureFailCycles with startCycle = 100
            startCycle=170;  
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th4Fail, 1,
                    DIGITAL_PACK_BY_CYCLE, startCycle, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int startCycle = 170;
                int numFails = 6;
                if (hut_debug_code & ENABLE_16CHANNELS_TEST)  {
                    numFails = 5;
                    startCycle = 171;
                }
                CHECK_EQUAL(numFails, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                for (int i = 0; i < numFails; i++) {
                    CHECK_EQUAL(startCycle+i, cycleData.FailCycles[*siteItr][i]);
                }
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0x00400000, cycleData.Data[*siteItr][0]); //cycle170 P009
                    CHECK_EQUAL(0x40000010, cycleData.Data[*siteItr][1]); //cycle170, P033, P059                                                     
                    CHECK_EQUAL(0x01000001, cycleData.Data[*siteItr][2]); //cycle171 P007, P031
                    CHECK_EQUAL(0x00000040, cycleData.Data[*siteItr][3]); //cycle171 P057
                    CHECK_EQUAL(0x04000004, cycleData.Data[*siteItr][4]); //cycle172 P005, P029
                    CHECK_EQUAL(0x00000100, cycleData.Data[*siteItr][5]); //cycle172 P055
                    CHECK_EQUAL(0x10000010, cycleData.Data[*siteItr][6]); //cycle173 P003, P027                                                    //
                    CHECK_EQUAL(0x00000400, cycleData.Data[*siteItr][7]); //cycle173 P053
                    CHECK_EQUAL(0x40000040, cycleData.Data[*siteItr][8]); //cycle174 P001, P025                                                    //
                    CHECK_EQUAL(0x00001000, cycleData.Data[*siteItr][9]); //cycle174 P051
                    CHECK_EQUAL(0x44444444, cycleData.Data[*siteItr][10]); //cycle175 P001, P005, P009, P013, P017, P021, P025, P029                                                    //
                    CHECK_EQUAL(0x44444000, cycleData.Data[*siteItr][11]); //cycle175 P033, P037, P041, P045, P049
                } else {
                    CHECK_EQUAL(0x01000000, cycleData.Data[*siteItr][0]); //cycle171 P007
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle171 
                    CHECK_EQUAL(0x04000000, cycleData.Data[*siteItr][2]); //cycle172 P005
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle172
                    CHECK_EQUAL(0x10000000, cycleData.Data[*siteItr][4]); //cycle173 P003                                                 /
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][5]); //cycle173 
                    CHECK_EQUAL(0x40000000, cycleData.Data[*siteItr][6]); //cycle174 P001                                                   //
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][7]); //cycle174
                    CHECK_EQUAL(0x44000000, cycleData.Data[*siteItr][8]); //cycle175 P001, P005,                                                     //
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][9]); //cycle175 
                }
            }
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS(
                        "After CaptureFailCycles(Th4Fail) Dumping\n"));

        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXFailLogTest)" << endl;
}

TEST(GXFlagsCountersTest)
{
    if (!(hut_debug_code & ENABLE_FLAGS_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXFlagsCountersTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXFlagsCountersTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        // testing unsupported APIs for error handling
        BoolM flags;
        BoolM status;
        UnsignedM count;
        UnsignedM1D counts;
        UnsignedM cycles;
        SiteIter siteItr = ActiveSites.Begin();
        flags = true;
        flags[*siteItr] = false;

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing SetFlag / ReadFlag / WaitForFlag"   << endl;
        cout << "-----------------------------------------------" << endl;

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
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == true);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == true);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == true);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing SetFlag / ReadFlag / WaitForFlag F1"   << endl;
        cout << "-----------------------------------------------" << endl;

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
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == true);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == true);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing SetFlag / ReadFlag / WaitForFlag F2"   << endl;
        cout << "-----------------------------------------------" << endl;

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

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == true);

        cout << "-----------------------------------------------" << endl;
        cout << "  Performing SetFlag / ReadFlag / WaitForFlag F3"   << endl;
        cout << "-----------------------------------------------" << endl;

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
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
        CHECK(status == false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
        CHECK(status == false);
        
        cout << "-----------------------------------------------" << endl;
        cout << "  Performing ReadFlag Pin FailFlag"   << endl;
        cout << "-----------------------------------------------" << endl;

        DIGITAL.SetTimeout(3);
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
                CHECK_EQUAL(true, pinFailFlags[*siteItr][1]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][2]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][3]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][4]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][5]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][6]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][7]);
                CHECK_EQUAL(false, pinFailFlags[*siteItr][8]);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(true, pinFailFlags[*siteItr][25]);
                    CHECK_EQUAL(true, pinFailFlags[*siteItr][27]);
                    CHECK_EQUAL(true, pinFailFlags[*siteItr][29]);
                    CHECK_EQUAL(true, pinFailFlags[*siteItr][31]);
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After SetFlag / ReadFlag / WaitForFlag\n"));

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing ReadCounter()"   << endl;
        cout << "------------------------------------------------------" << endl;

        // check Read of per-site CYCLE_COUNTER
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, Th3CycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(Th3CycleCount, cycles[*siteItr]);
        }

        // check Read of per-site INHIBIT_CYCLE_COUNTER
            DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, Th3InibitCycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(Th3InibitCycleCount, cycles[*siteItr]);
        }

        if (IsOnTester())
        {
            // Can not test per pin Fail Count in simulator
            // check Read of per-pin fail counts
            UnsignedM1D pinFailCounts(pins.GetNumPins(), UnsignedM(1));
            DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCounts, UnsignedM(1));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(102, pinFailCounts[*siteItr][1]);    
                CHECK_EQUAL(102, pinFailCounts[*siteItr][3]);    
                CHECK_EQUAL(101, pinFailCounts[*siteItr][5]);
                CHECK_EQUAL(101, pinFailCounts[*siteItr][7]);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(100, pinFailCounts[*siteItr][9]);
                    CHECK_EQUAL(100, pinFailCounts[*siteItr][11]);
                    CHECK_EQUAL(102, pinFailCounts[*siteItr][25]);    
                    CHECK_EQUAL(102, pinFailCounts[*siteItr][27]);    
                    CHECK_EQUAL(101, pinFailCounts[*siteItr][29]);
                    CHECK_EQUAL(101, pinFailCounts[*siteItr][31]);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After ReadCounter()\n"));

        DIGITAL.SetTimeout(10); // 5 for more pins

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th8) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th8"));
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
        CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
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
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th8)()\n"));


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
        CHECK(status == false);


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
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Th8)()\n"));


        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th8) with Loop on CPU flag"   << endl;
        cout << "-----------------------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("Th8"), false, TM_NOTEST);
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
        CHECK(status == false);

        results = DIGITAL.WaitForPatternResult(TM_PASS);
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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th8)()\n"));

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th9) with Loop on F1/F2/F3 flags"   << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th9"));

        // wait for F1 to be set, then clear it and wait for F1 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F1, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
        CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F1, false)\n");

        // wait for F2 to be set, then clear it and wait for F2 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F2, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
        CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F2, false)\n");

        // wait for F3 to be set, then clear it and wait for F3 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F3, true)\n");
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
        CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_F3, false)\n");

        results = DIGITAL.WaitForPatternResult(TM_PASS);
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
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th9)()\n"));

        cout << "---------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th10) with Repeat on CPU flag"   << endl;
        cout << "---------------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th10"), true);
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        if (hut_debug_code & ENABLE_RPT_CPU_BUG_TEST) {
            // Pendding on RPT_CPU Firmware Support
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
        }
        int th10ExpectCyclesWhileLoopCpu=45;
        int th10ExpectCycles = 75;

        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "while in CPU loop before ReadCounter()\n");

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, th10ExpectCyclesWhileLoopCpu);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(th10ExpectCyclesWhileLoopCpu, cycles[*siteItr]);
        }
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "while in CPU loop before WaitForFlag(DIGITAL_FLAG_CPU, true)\n");

        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, false)\n");

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        if (hut_debug_code & ENABLE_RPT_CPU_BUG_TEST) {
            // Pendding on RPT_CPU firmware support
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
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, th10ExpectCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(th10ExpectCycles, cycles[*siteItr]);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After StartPattern(Th10)()\n"));

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th10) with Repeat on CPU flag (Site1 only)"   << endl;
        cout << "----------------------------------------------------------------------" << endl;
        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(ActiveSites.Begin().GetValue());

        DIGITAL.StartPattern(StringS("Th10"), true);
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        if (hut_debug_code & ENABLE_RPT_CPU_BUG_TEST) {
            // Pendding on RPT_CPU firmware support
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
        }

        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, false)\n");
        results = DIGITAL.WaitForPatternResult(TM_PASS); 
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            results, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        if (hut_debug_code & ENABLE_RPT_CPU_BUG_TEST) {
            // Pendding on RPT_CPU firmware support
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

        if (RunTime.BreakpointActive("AfterBurstAbort"))
            RunTime.Breakpoint("AfterBurstAbort", StringS(
                    "After StartPattern(Th10)() Stop CPU_FLAG\n"));

        //
        //
        // now do the same thing again to make sure the sequencer was not left running due to site disabling
        //

        DIGITAL.StartPattern(StringS("Th10"), true);
        results = DIGITAL.WaitForPatternResult(TM_NOTEST);
        if (hut_debug_code & ENABLE_RPT_CPU_BUG_TEST) {
            // Pendding on RPT_CPU firmware support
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
        }

        // wait for the CPU flag to be set, clear it, and wait for it to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, true)\n");

        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
        if (RunTime.BreakpointActive("AfterWaitForFlag"))
            RunTime.Breakpoint("AfterWaitForFlag", "After WaitForFlag(DIGITAL_FLAG_CPU, false)\n");

        results = DIGITAL.WaitForPatternResult(TM_PASS);
        if (hut_debug_code & ENABLE_RPT_CPU_BUG_TEST) {
            // Pendding on RPT_CPU firmware support

            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                results, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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

        if (RunTime.BreakpointActive("AfterBurstAbort"))
            RunTime.Breakpoint("AfterBurstAbort", StringS(
                    "After StartPattern(Th10)() - Stop CPU_FLAG\n"));

        RunTime.SetActiveSites(savedSites);
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXFlagsCountersTest)" << endl;
}

TEST(GXDataLogTest)
{
    // can only be run on the tester because it depends on logging specific errors
    if (!(hut_debug_code & ENABLE_DATALOG_TEST) || systemFail || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXDataLogTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXDataLogTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        int maxFails = 10;
        const bool enableDlog = true;
 
        cout << "--------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
        cout << "--------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        TMResultM resultM = DIGITAL.TestPattern(StringS("Th3"),
                DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails),
                enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 10);
        if (numPatInfoRecs != 10)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);

        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 10);
            if (patternInfo.NumRecords[*siteItr] != 10) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 10." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 10) {

                CHECK_EQUAL(49, patternInfo.Count[*siteItr][0]);
                CHECK_EQUAL(50, patternInfo.Count[*siteItr][1]);
                for (int idx = 0; idx < 8; idx++)
                    CHECK_EQUAL(51+idx, patternInfo.Count[*siteItr][2+idx]);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK_EQUAL(31, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(32, patternInfo.VecOffset[*siteItr][1]);
                CHECK_EQUAL(33, patternInfo.VecOffset[*siteItr][2]);

                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][1]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][2]);

                CHECK_EQUAL(52, patternInfo.SourceLine[*siteItr][0]);
                CHECK_EQUAL(54, patternInfo.SourceLine[*siteItr][1]);
                CHECK_EQUAL(55, patternInfo.SourceLine[*siteItr][2]);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN\n"));

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS"   << endl;
        cout << "----------------------------------------------------------------------" << endl;
        // maxFails = 1030;
        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == maxFails);
        if (numPatInfoRecs != maxFails)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails <<"."
                    << endl;

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == maxFails);
            if (patternPinInfo.NumRecords[*siteItr] != maxFails) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = " << maxFails << "." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                //64chans/site
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(30, patternPinInfo.FailingPinsCount[*siteItr][2]);
                } else {
                    CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][2]);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    if (patternPinInfo.NumRecords[*siteItr] == 10) {
                        CHECK(patternPinInfo.PinStatus[*siteItr][0][25] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][0][27] == false);
                    }
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == false);
                    }
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][2][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                        CHECK(patternPinInfo.PinStatus[*siteItr][2][25] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][2][27] == false);
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS\n"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS"   << endl;
        cout << "---------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == maxFails);
        if (numPatInfoRecs != maxFails)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << "."
                    << endl;

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == maxFails);
            if (patternPinInfo.NumRecords[*siteItr] != maxFails) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = " << maxFails << "." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(30, patternPinInfo.FailingPinsCount[*siteItr][2]);
                } else {
                    CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][2]);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][27] == false);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == false);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][2][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][27] == false);
                    CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][1]);
                    CHECK_EQUAL(".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F....", patternPinInfo.DatalogChar[*siteItr][2]);
                } else {
                    CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][1]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][2]);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
             RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS\n"));

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th3) without Datalog"   << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th3"));

        // check datalog results are empty for ExecutePattern()
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
        if (numPatInfoRecs != 0)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0."
                    << endl;

        patternInfo = DIGITAL.GetPatternInfo();

        CHECK(patternInfo.NumRecords == 0);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Count == UTL_VOID);

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After ExecutePattern(Th3) without Datalog \n"));

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
        cout << "---------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
                DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == maxFails);
        if (numPatInfoRecs != maxFails)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << "."
                    << endl;

        patternInfo = DIGITAL.GetPatternInfo();

        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == maxFails);
            if (patternInfo.NumRecords[*siteItr] != maxFails) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = " << maxFails << "." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == maxFails) {

                CHECK_EQUAL(49, patternInfo.Count[*siteItr][0]);
                CHECK_EQUAL(50, patternInfo.Count[*siteItr][1]);
                CHECK_EQUAL(51, patternInfo.Count[*siteItr][2]);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);

                CHECK_EQUAL(31, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(32, patternInfo.VecOffset[*siteItr][1]);
                CHECK_EQUAL(33, patternInfo.VecOffset[*siteItr][2]);

                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][1]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][2]);

                CHECK(patternInfo.SourceLine[*siteItr][0] == 52);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 54);
                CHECK(patternInfo.SourceLine[*siteItr][2] == 55);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN\n"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS"   << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == maxFails);
        if (numPatInfoRecs != maxFails)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << "."
                    << endl;

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == maxFails);
            if (patternPinInfo.NumRecords[*siteItr] != maxFails) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = " << maxFails << "." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(30, patternPinInfo.FailingPinsCount[*siteItr][2]);
                } else {
                    CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][2]);
                }

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][27] == false);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == false);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][2][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][27] == false);
                    CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][1]);
                    CHECK_EQUAL(".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F....", patternPinInfo.DatalogChar[*siteItr][2]);
                } else {
                    CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][1]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][2]);
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After StartPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS\n"));

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS"   << endl;
        cout << "----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(
                DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == maxFails);
        if (numPatInfoRecs != maxFails)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << "."
                    << endl;

        patternPinInfo = DIGITAL.GetPatternPinInfo();

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 10);
            if (patternPinInfo.NumRecords[*siteItr] != 10) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = " << maxFails << "." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(30, patternPinInfo.FailingPinsCount[*siteItr][2]);
                } else {
                    CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][2]);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][25] == false); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][27] == false);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == false); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == false);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][2][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][27] == false);
                    CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][1]);
                    CHECK_EQUAL(".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F....", patternPinInfo.DatalogChar[*siteItr][2]);
                } else {
                    CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][1]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][2]);
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS\n"));

        cout << "-----------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th12) on long burst with Datalog DIGITAL_COLLECT_PATTERN"   << endl;
        cout << "-----------------------------------------------------------------------------------" << endl;

        // TODO
        DIGITAL.SetTimeout(5);
        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        resultM = DIGITAL.TestPattern(StringS("Th12"), DigitalBurstModes(
                DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK_EQUAL(1, numPatInfoRecs);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                    << endl;

        patternInfo = DIGITAL.GetPatternInfo();

        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th12");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK_EQUAL(1, patternInfo.NumRecords[*siteItr]);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                       << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 1) {
                CHECK_EQUAL(patternInfo.Count[*siteItr][0], 300063);
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.VecOffset[*siteItr][0] == 63);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat9");
                CHECK(patternInfo.SourceLine[*siteItr][0] == 88);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Th12) on long burst with Datalog DIGITAL_COLLECT_PATTERN\n"));

        cout << "-------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th11) with Loop on CPU flag and delayed fail datalog"   << endl;
        cout << "-------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th11"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);      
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
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0."
                    << endl;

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
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;

        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th11");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 1);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                cout << "cycle count (site " << (int) *siteItr << ") = "
                     << patternInfo.Count[*siteItr] << endl;
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK_EQUAL(191, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL("Pat8", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL(233, patternInfo.SourceLine[*siteItr][0]);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
            }
        }

        // check that datalog pin results contain two fail records
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
            if (patternPinInfo.NumRecords[*siteItr] != 1) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                     << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) 
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][0]); 
                else 
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][0]); // true: pass
                CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][0][1]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][2]); 
                CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][0][3]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][4]); 
                CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][0][5]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][6]); 
                CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][0][7]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][8]); 
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][9]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][10]); 
                CHECK_EQUAL(true, patternPinInfo.PinStatus[*siteItr][0][11]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][12]); 
                CHECK_EQUAL(true, patternPinInfo.PinStatus[*siteItr][0][13]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][14]); 
                CHECK_EQUAL(true, patternPinInfo.PinStatus[*siteItr][0][15]);
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][16]); 
                CHECK_EQUAL(true,  patternPinInfo.PinStatus[*siteItr][0][18]); 
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(false,  patternPinInfo.PinStatus[*siteItr][0][25]); 
                    CHECK_EQUAL(false,  patternPinInfo.PinStatus[*siteItr][0][27]);                     
                    CHECK_EQUAL(false,  patternPinInfo.PinStatus[*siteItr][0][29]); 
                    CHECK_EQUAL(false,  patternPinInfo.PinStatus[*siteItr][0][31]);
                    CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][0]);
                } else {
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th11) with Loop on CPU flag and delayed fail datalog\n"));

        cout << "-------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th8) with Loop on CPU flag and delayed pass datalog"    << endl;
        cout << "-------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th8"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0."
                 << endl;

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
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
        cout << "numPatInfoRecs: " << numPatInfoRecs << endl;
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;

        // check that datalog pattern results contain one pass record
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th8");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_PASS);
            CHECK(patternInfo.NumRecords[*siteItr] == 1);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {

                cout << "cycle count (site " << (int) *siteItr << ") = "
                        << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK_EQUAL(191, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL("Pat5", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL(233, patternInfo.SourceLine[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
            }
        }

        // check that datalog pin results contain one pass record
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
            if (patternPinInfo.NumRecords[*siteItr] != 1) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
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

        DIGITAL.StartPattern(StringS("Th11"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0."
                    << endl;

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
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;

        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th11");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 1);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {

                cout << "cycle count (site " << (int) *siteItr << ") = "
                        << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK_EQUAL(191, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL("Pat8", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL(233, patternInfo.SourceLine[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
            }
        }

        // check that datalog pin results contain two fail records
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
            if (patternPinInfo.NumRecords[*siteItr] != 1) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) 
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][0]); 
                else
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); // true: pass
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][9] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][8] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][27] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][29] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][31] == false);
                    CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][0]);                
                } else {
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][0]);                
                }
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th11) with Loop on CPU flag and delayed fail datalog\n"));

        cout << "--------------------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th8) with Loop on CPU flag and delayed pass datalog"    << endl;
        cout << "--------------------------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th8"), DigitalBurstModes(
             DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0."
                 << endl;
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
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
        CHECK_EQUAL("Th8", patternInfo.BurstName);
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th8) with Loop on CPU flag and delayed pass datalog\n"));

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3_FailOverflow) with Datalog DIGITAL_COLLECT_PIN_FAILS"   << endl;
        cout << "----------------------------------------------------------------------" << endl;
        maxFails = (hut_debug_code & ENABLE_16CHANNELS_TEST) ? 20 : 1030;
        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        resultM = DIGITAL.TestPattern(StringS("Th3_FailOverflow"),
                DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails),
                enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3_FailOverflow");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
        CHECK(patternInfo.FailOverflow == true);
        if (patternInfo.FailOverflow == true) {
            cout << "Fail overflow, max fails limited to 1023" << endl;
            maxFails = (hut_debug_code & ENABLE_16CHANNELS_TEST) ? 15 : 1023;
        }
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.FailOverflow[*siteItr] == true);
            if (patternInfo.FailOverflow[*siteItr] == true) {
                CHECK(patternInfo.NumRecords[*siteItr] == maxFails);
                if (patternInfo.NumRecords[*siteItr] != maxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << maxFails << "." << endl;
                }
            }
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXDataLogTest)" << endl;    
}

TEST(GXCondLoopTest)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if (!(hut_debug_code & ENABLE_CONDLOOP_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXCondLoopTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXCondLoopTest)" << endl;

    cout << "-----------------------------------------" << endl;
    cout << "  Entry setup: Mask1, diag_levels1, DIGSetup1  " << endl;
    cout << "-----------------------------------------" << endl;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        BoolM flags;
        BoolM status;
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th13) with CLoop on F1/F2/F3 flags" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th13"));

        // wait for F2 to be set, then clear it and wait for F2 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
        if (IsOnTester()) CHECK(status == false);

        // wait for F2 to be set, then clear it and wait for F2 to be clear
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
        if (IsOnTester()) CHECK(status == false);

        TMResultM results = DIGITAL.WaitForPatternResult(TM_PASS);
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
        int32 ThCycleCountMax = 1600536; 
        int32 cycleCount = getTotalCycleCountFunc(pins);
        CHECK(cycleCount < ThCycleCountMax);
        if (cycleCount == ThCycleCountMax) {
            cout
                    << "Normal burst (StartPattern) cycle count shows full count of "
                    << cycleCount;
            cout << ".  Expected less then full count. " << endl;
        } else {
            cout << "cycle count  = " << cycleCount << endl;
        }
        Breakpoint("After StartPattern(Th13) with CLoop on F1/F2/F3 flags.");

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th14) with CLoop no flags."        << endl;
        cout << "-------------------------------------------------------------" << endl;
        // wait for F1 to be set, then clear it and wait for F1 to be clear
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
        ThCycleCountMax = 151;
        if (IsOnTester()) { 
            cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == ThCycleCountMax);
            if (cycleCount != ThCycleCountMax) {
                cout << "Normal burst (ExecutePattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << ThCycleCountMax << endl;
            }
        }
        Breakpoint("After ExecutePattern(Th14) with CLoop no flags.");

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th15) with Loop/Nested CLoop" << endl;
        cout << "-----------------------------------------------------" << endl;
        DIGITAL.SetTimeout(5);
        DIGITAL.StartPattern(StringS("Th15"));
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        if (IsOnTester()) CHECK(status == false);
        results = DIGITAL.WaitForPatternResult(TM_PASS);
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
        ThCycleCountMax = 240712;
        cycleCount = getTotalCycleCountFunc(pins);
        CHECK(cycleCount <= ThCycleCountMax);
        if (cycleCount == ThCycleCountMax) {
            cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
            cout << ".  Expected = " << ThCycleCountMax << endl;
        }

        Breakpoint("After TestPattern(Th15) with Loop/Nested CLoop");
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXCondLoopTest)" << endl;
}

TEST(GXKeepAliveTest)
{
    if (!(hut_debug_code & ENABLE_KA_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXKeepAliveTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXKeepAliveTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        BoolM flags;
        TMResultM resultM;
        DigitalPatternStatusM status;
        Pattern kap;
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th1) without KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst StartPattern(Th1) cycle count without KA = "
                        << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        } 
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                   "After StartPattern(Th1) without KeepAlive pattern PatKap()\n"));

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "------------------------------------------------------------" << endl;
            cout << "  Performing StartPattern(Th1) with KeepAlive pattern PatKap" << endl;
            cout << "------------------------------------------------------------" << endl;

            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

            DIGITAL.StartPattern(StringS("Th1"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th1CycleCount);
                if (cycleCount != Th1CycleCount) {
                    cout << "Normal burst StartPattern(Th1) cycle count with KA= "
                            << cycleCount;
                    cout << ".  Expected = " << Th1CycleCount << endl;
                }
            }

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th1) with KeepAlive pattern PatKap()\n"));
            DIGITAL.ClearActiveKeepAlivePattern();
        }

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) without KeepAlive pattern PatKap"  << endl;
        cout << "------------------------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                       << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                               : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                               : "TM_NOTEST")))
                       << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst TestPattern(Th1) cycle count without KA = "
                        << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Th1) without KeepAlive pattern PatKap()\n"));

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th1) with KeepAlive pattern PatKap"  << endl;
            cout << "------------------------------------------------------------" << endl;

            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                                : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                        : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th1CycleCount);
                if (cycleCount != Th1CycleCount) {
                    cout << "Normal burst TestPattern(Th1) cycle count with KA = "
                            << cycleCount;
                    cout << ".  Expected = " << Th1CycleCount << endl;
                }
            }

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                            "After TestPattern(Th1) with KeepAlive pattern PatKap()\n"));
            DIGITAL.ClearActiveKeepAlivePattern();
        }

        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Th1) without KeepAlive pattern PatKap"   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        DIGITAL.ExecutePattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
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
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst ExecutePattern(Th1) cycle count without KA = "
                            << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Th1) without KeepAlive pattern PatKap()\n"));

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "--------------------------------------------------------------"   << endl;
            cout << "  Performing ExecutePattern(Th1) with KeepAlive pattern PatKap"   << endl;
            cout << "--------------------------------------------------------------"   << endl;
            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            DIGITAL.ExecutePattern(StringS("Th1"));
            resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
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
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th1CycleCount);
                if (cycleCount != Th1CycleCount) {
                    cout << "Normal burst ExecutePattern(Th1) cycle count with KA = "
                                << cycleCount;
                    cout << ".  Expected = " << Th1CycleCount << endl;
                }
            }
            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                            "After ExecutePattern(Th1) with KeepAlive pattern PatKap()\n"));

            DIGITAL.ClearActiveKeepAlivePattern();
        }

        cout << "------------------------------------------------------------"  << endl;
        cout << "  Performing StartPattern(Pat1) without KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------"  << endl;

        DIGITAL.StartPattern(StringS("Pat1"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst StartPattern(Pat1) cycle count without KA = "
                        << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Pat1) without KeepAlive pattern PatKap()\n"));

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "------------------------------------------------------------"  << endl;
            cout << "  Performing StartPattern(Pat1) with KeepAlive pattern PatKap" << endl;
            cout << "------------------------------------------------------------"  << endl;
            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            DIGITAL.StartPattern(StringS("Pat1"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                                : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                        : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Pat1CycleCount);
                if (cycleCount != Pat1CycleCount) {
                    cout << "Normal burst StartPattern(Pat1) cycle count with KA = "
                            << cycleCount;
                        cout << ".  Expected = " << Pat1CycleCount << endl;
                }
            }

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
                
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            if (RunTime.BreakpointActive("AfterBurst"))
                    RunTime.Breakpoint("AfterBurst", StringS(
                            "After StartPattern(Pat1) with KeepAlive pattern PatKap()\n"));
            DIGITAL.ClearActiveKeepAlivePattern();
        }

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1) without KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst TestPattern(Pat1) cycle count without KA = "
                       << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(Pat1) without KeepAlive pattern PatKap()\n"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Pat1) with KeepAlive pattern PatKap" << endl;
            cout << "------------------------------------------------------------" << endl;
            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Pat1CycleCount);
                if (cycleCount != Pat1CycleCount) {
                    cout << "Normal burst TestPattern(Pat1) cycle count with KA = "
                            << cycleCount;
                        cout << ".  Expected = " << Pat1CycleCount << endl;
                }
            }

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                            "After TestPattern(Pat1) with KeepAlive pattern PatKap()\n"));
                DIGITAL.ClearActiveKeepAlivePattern();
        }

        cout << "---------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Pat1) without KeepAlive pattern PatKap"   << endl;
        cout << "---------------------------------------------------------------"   << endl;

        DIGITAL.ExecutePattern(StringS("Pat1"));        
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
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
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst ExecutePattern(Pat1) cycle count without KA = "
                        << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After ExecutePattern(Pat1) without KeepAlive pattern PatKap()\n"));

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "---------------------------------------------------------------"   << endl;
            cout << "  Performing ExecutePattern(Pat1) with KeepAlive pattern PatKap"   << endl;
            cout << "---------------------------------------------------------------"   << endl;

            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            DIGITAL.ExecutePattern(StringS("Pat1"));
            resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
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
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Pat1CycleCount);
                if (cycleCount != Pat1CycleCount) {
                    cout << "Normal burst ExecutePattern(Pat1) cycle count with KA = "
                            << cycleCount;
                    cout << ".  Expected = " << Pat1CycleCount << endl;
                }
            }
            
            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);
            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After ExecutePattern(Pat1) with KeepAlive pattern PatKap()\n"));

            DIGITAL.ClearActiveKeepAlivePattern();
        }
 
        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th1) without KeepAlive pattern PatKap continue" << endl;
        cout << "------------------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst StartPattern(Th1) cycle count without KA = "
                        << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After StartPattern(Th1) without KeepAlive pattern PatKap()\n"));

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "------------------------------------------------------------" << endl;
            cout << "  Performing StartPattern(Th1) with KeepAlive pattern PatKap continue" << endl;
            cout << "------------------------------------------------------------" << endl;
            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            DIGITAL.StartPattern(StringS("Th1"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th1CycleCount);
                if (cycleCount != Th1CycleCount) {
                    cout << "Normal burst TestPattern(Th1) cycle count with KA = "
                            << cycleCount;
                    cout << ".  Expected = " << Th1CycleCount << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th1) with KeepAlive pattern PatKap()\n"));

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            resultM = DIGITAL.TestPattern(StringS("Pat1"), true, TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Pat1CycleCount);
                if (cycleCount != Pat1CycleCount) {
                    cout << "Normal burst TestPattern(Pat1) cycle count with KA = "
                            << cycleCount;
                    cout << ".  Expected = " << Pat1CycleCount << endl;
                }
            }

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Pat1) with KeepAlive pattern PatKap() continue\n"));

            DIGITAL.ClearActiveKeepAlivePattern();
        }

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th1) without KeepAlive pattern PatKap/PatKap2 continue\n" << endl;
        cout << "------------------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th1"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst StartPattern(Th1) cycle count without KA = "
                        << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After StartPattern(Th1) without KeepAlive pattern PatKap()\n"));

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "------------------------------------------------------------" << endl;
            cout << "  Performing StartPattern(Th1) with KeepAlive pattern PatKap/PatKap2 continue\n" << endl;
            cout << "------------------------------------------------------------" << endl;
            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            DIGITAL.StartPattern(StringS("Th1"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th1CycleCount);
                if (cycleCount != Th1CycleCount) {
                    cout << "Normal burst StartPattern(Th1) cycle count with KA PatKap  = "
                            << cycleCount;
                    cout << ".  Expected = " << Th1CycleCount << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th1) with KeepAlive pattern PatKap()\n"));

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK(kap.GetName() == "PatKap");
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap2"));

            DIGITAL.StartPattern(StringS("Pat1"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Pat1CycleCount);
                if (cycleCount != Pat1CycleCount) {
                    cout << "Normal burst StartPattern(Pat1) cycle count with KA PatKap2 = "
                            << cycleCount;
                    cout << ".  Expected = " << Pat1CycleCount << endl;
                }
            }

            kap = DIGITAL.GetActiveKeepAlivePattern();
            CHECK_EQUAL("PatKap2", kap.GetName());
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS(
                        "StartPattern(Th1) with KeepAlive pattern PatKap/PatKap2 continue\n"));


            // Test modification of pattern while Keep Alive is running. There was a problem loading
            // the pattern while KAP is active because of a HW decompression firmware bug. this tests
            // verifies the firmware has been fixed.
            UTL::Pattern pat("Pat1");
            pat.SetMicroInstruction(0, "RPT 240");
            DIGITAL.StartPattern(StringS("Pat1"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurstKA", StringS(
                        "StartPattern(Th1) with after modifcation with KAP running \n"));

            // put the pattern back
            pat.SetMicroInstruction(0, "RPT 250");
            DIGITAL.StartPattern(StringS("Pat1"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);

            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.AbortPattern();

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurstKA", StringS(
                        "StartPattern(Th1) with after modifcation with KAP running \n"));

        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXKeepAliveTest)" << endl;
}

TEST(GXTestNonContiguousBurstWithKeepAlive_ShortSegments)
{
    if ((!(hut_debug_code & ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WITH_SHORT_SEGMENTS_TEST) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXTestNonContiguousBurstWithKeepAlive_ShortSegments)" << endl;
        return;
    }
    cout << endl << "Start of TEST(GXTestNonContiguousBurstWithKeepAlive_ShortSegments)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML logPins("TPins"); 
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
 
        const int32 Th16aCycleCount = 2049 /*Pat14*/ + 2049 /*Pat15*/;
        const int32 Th16bCycleCount = 2049 /*Pat15*/ + 2049 /*Pat14*/;
        const int32 Th16cCycleCount = 2049 /*Pat15*/ + 2049 /*Pat14*/ + 259 /*Pat3*/;
        const int32 failCycle1 = 2049 + 2049 + 27;
        const int32 failCycle2 = 2049 + 2049 + 28;
        const int32 failCycle3 = 2049 + 2049 + 29;
        DigitalPackedFailsStruct cycleData;
        const int maxFails = 10;
        const bool enableDlog = true;

        TMResultM resultM;
        DigitalPatternStatusM status;
        DIGITAL.SetTimeout(2);
        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16a) Pat14/Pat15 Burst without KeepAlive" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16a"), enableDlog, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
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
            resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th16bCycleCount);
            if (cycleCount != Th16bCycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th16bCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16b) Pat15/Pat14 Burst without KeepAlive\n"));
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "---------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with KeepAlive" << endl;
            cout << "---------------------------------------------------------------------" << endl;

            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            resultM = DIGITAL.TestPattern(StringS("Th16c"), enableDlog, TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th16cCycleCount);
                if (cycleCount != Th16cCycleCount) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th16cCycleCount << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterBurst"))
                RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with KeepAlive\n"));

            cout << "----------------------------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with Datalog DIGITAL_COLLECT_PATTERN" << endl;
            cout << "----------------------------------------------------------------------------------------" << endl;
            resultM = DIGITAL.TestPattern(StringS("Th16c"),
                DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog, TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th16cCycleCount);
                if (cycleCount != Th16cCycleCount) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th16cCycleCount << endl;
                }
            }
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == maxFails);
            if (numPatInfoRecs != maxFails)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            DumpPatternInfo(patternInfo);

            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Th16c");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == maxFails);
                if (patternInfo.NumRecords[*siteItr] != maxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 10." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == maxFails) {
                    CHECK_EQUAL(patternInfo.Count[*siteItr][0], failCycle1);
                    CHECK_EQUAL(patternInfo.Count[*siteItr][1], failCycle2);
                    for (int idx = 0; idx < maxFails-2; idx++)
                        CHECK_EQUAL(patternInfo.Count[*siteItr][2+idx], failCycle3+idx);

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);

                    CHECK_EQUAL(patternInfo.VecOffset[*siteItr][0], 31);
                    CHECK_EQUAL(patternInfo.VecOffset[*siteItr][1], 32);
                    CHECK_EQUAL(patternInfo.VecOffset[*siteItr][2], 33);

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");
                    CHECK(patternInfo.SourceFile[*siteItr][2] == "Pat3");

                    CHECK_EQUAL(patternInfo.SourceLine[*siteItr][0], 52);
                    CHECK_EQUAL(patternInfo.SourceLine[*siteItr][1], 54);
                    CHECK_EQUAL(patternInfo.SourceLine[*siteItr][2], 55);

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                }
            }

            cout << "--------------------------------------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th16c) Pat15/Pat14/Pat3 Burst with Datalog DIGITAL_COLLECT_PIN_FAILS and KAP" << endl;
            cout << "--------------------------------------------------------------------------------------------------" << endl;

            // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
            resultM = DIGITAL.TestPattern(StringS("Th16c"),
                DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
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
            CHECK(numPatInfoRecs == maxFails);
            if (numPatInfoRecs != maxFails)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            DumpPatternPinInfo(patternPinInfo);

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == maxFails);
                if (patternInfo.NumRecords[*siteItr] != maxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 10." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == maxFails) {
                    if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                        CHECK_EQUAL(patternPinInfo.FailingPinsCount[*siteItr][0], 4);
                        CHECK_EQUAL(patternPinInfo.FailingPinsCount[*siteItr][1], 8);
                        for (int idx = 0; idx < maxFails-2; idx++)
                            CHECK_EQUAL(patternPinInfo.FailingPinsCount[*siteItr][2+idx], 30);
                    } else {
                        CHECK_EQUAL(patternPinInfo.FailingPinsCount[*siteItr][0], 2);
                        CHECK_EQUAL(patternPinInfo.FailingPinsCount[*siteItr][1], 4);
                        for (int idx = 0; idx < maxFails-2; idx++)
                            CHECK_EQUAL(patternPinInfo.FailingPinsCount[*siteItr][2+idx], 4);
                    }
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == false);
                    if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == false);
                    }
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][4] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][5] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][6] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][7] == false);
                    if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                        CHECK(patternPinInfo.PinStatus[*siteItr][2][25] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][2][27] == false);
                        CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][0]);
                        CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][1]);
                        CHECK_EQUAL(".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F....", patternPinInfo.DatalogChar[*siteItr][2]);                 
                    } else {
                        CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                        CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][1]);
                        CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][2]);                 
                    }
                }
            }
            cout << "------------------------------------------------------------------"  << endl;
            cout << "  Performing CaptureFailCycles(Th16c) Pat15/Pat14/Pat3 Burst with KAP"  << endl;
            cout << "------------------------------------------------------------------"  << endl;
    
            // check captureFail Cycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16c", 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(102, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(2, cycleData.DataWordSize[*siteItr]); // 62 pins / 32 + (remainder != 0)
                CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
                for (int idx = 0; idx < 100; idx++) 
                    CHECK_EQUAL(failCycle3+idx, cycleData.FailCycles[*siteItr][2+idx]);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][0]); //cycle51 P001, P003, P025, P027 
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle51    
                    CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][2]); //cycle52 P001, P003, P005, P007, P025. P027, P029, P031
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle52 0x00000000
                    CHECK_EQUAL(0x55555555, cycleData.Data[*siteItr][4]); //cycle53 P001,3,5,7,9,11,13,15,17.19,21,23,25,27,29,31
                    CHECK_EQUAL(0x55555550, cycleData.Data[*siteItr][5]); //cycle53 P031,33,35,37,39,41,43,45,47,49,51,53,55,57,59
                } else {
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][0]); //cycle51 P001, P003 
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); //cycle51    
                    CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][2]); //cycle52 P001, P003, P005, P007
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); //cycle52 0x00000000
                    CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][4]); //cycle53 P001,3,5,7
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][5]); //cycle53 
               }
            }

            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After TestPattern(Th16c) Dumping\n"));

            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16c", 1, DIGITAL_PACK_BY_PINS, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(102, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(4, cycleData.DataWordSize[*siteItr]);
                CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
                for (int idx = 0; idx < 100; idx++) 
                    CHECK_EQUAL(failCycle3+idx, cycleData.FailCycles[*siteItr][2+idx]);
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][0]); // P000 pass all
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]);                                                       
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][2]);
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]);                 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][4]); // P001 fail all 102 cycles
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][5]); 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][6]);
                CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][7]);
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][12]); // P003 fail all 102 cycles
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][13]); 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][14]);
                CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][15]);
                CHECK_EQUAL(0x7FFFFFFF, cycleData.Data[*siteItr][20]); // P005 fail 101 cycles pass cycle 49
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][21]); 
                CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][22]);
                CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][23]);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0x7FFFFFFF, cycleData.Data[*siteItr][28]); // P007 fail 101 cycles pass cycle 49
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][29]); 
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][30]);
                    CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][31]);
                    CHECK_EQUAL(0x3FFFFFFF, cycleData.Data[*siteItr][36]); // P009 fail 100 cycles pass cycle 49, 50
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][37]); 
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][38]);
                    CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][39]);
                    CHECK_EQUAL(0x3FFFFFFF, cycleData.Data[*siteItr][44]); // P0011 fail 100 cycles pass cycle 49, 50
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][45]); 
                    CHECK_EQUAL(0xFFFFFFFF, cycleData.Data[*siteItr][46]);
                    CHECK_EQUAL(0xFC000000, cycleData.Data[*siteItr][47]);
                }
            }

            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th16c) Dumping with KA\n"));

            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.AbortPattern();
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXTestNonContiguousBurstWithKeepAlive_ShortSegments)" << endl;
}

TEST(GXNonContiguousBurstWithKeepAliveTest_WithRPTShortSegments)
{
    if ((!(hut_debug_code & ENABLE_NONCONTIGUOUSBURST_KEEPALIVE_WIH_RPT_SHORT_SEGMENTS_TEST) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXNonContiguousBurstWithKeepAliveTest_WithRPTShortSegments)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXNonContiguousBurstWithKeepAliveTest_WithRPTShortSegments)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
 
        PinML logPins("TPins"); //("PinsWithoutClks");
        int nPins = logPins.GetNumPins();
 
        const int32 Th16CycleCount = 817// Th1: Pat1.Pat11-EndSA       
        + 60095 // Pat2: Label1-Label2
        + 260 //Pat3a: Label1-Label2        
        + 330 //Pat3f: Label1-Label2
        + 575 //Pat3a: 
        + 354;//Pat3f:begin-Label2

        const int32 failCycle1 = 61349;
        const int32 failCycle2 = 61350;
        const int32 failCycle3 = 62278;
        const int32 failCycle4 = 62279;
        DigitalPackedFailsStruct cycleData;
        const int maxFails = 10;
        const bool enableDlog = true;

        TMResultM resultM;
        DigitalPatternStatusM status;
        DIGITAL.SetTimeout(2);

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th16) Non-contiguous Burst without KeepAlive" << endl;
        cout << "--------------------------------------------------------------------" << endl;
        DIGITAL.ExecutePattern(StringS("Th16"));
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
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
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

            if (IsOnTester()) {
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th16CycleCount);
                if (cycleCount != Th16CycleCount) {
                    cout << "Failing burst (ExecutePattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << Th16CycleCount << endl;
                }
            }
        
        if (RunTime.BreakpointActive("AfterBurstTh16"))
            RunTime.Breakpoint("AfterBurstTh16", StringS(
                    "After ExecutePattern(Th16) Non-contiguous Burst without KeepAlive\n"));

        cout << "-------------------------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) Pat1/Pat2/Pat3a/Pat3f/Pat3a/Pat3f Non-contiguous Burst without KeepAlive" << endl;
        cout << "-------------------------------------------------------------------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th16"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                        << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                        : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_FAIL" << endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th16CycleCount);
            if (cycleCount != Th16CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = "
                     << cycleCount;
                cout << ".  Expected = " << Th16CycleCount << endl;
            }
        }
        
        if (RunTime.BreakpointActive("AfterBurstTh16"))
            RunTime.Breakpoint("AfterBurstTh16", StringS(
                    "After TestPattern(Th16) Non-contiguous Burst without KeepAlive\n"));

        cout << "----------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PATTERN" << endl;
        cout << "----------------------------------------------------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th16"), DigitalBurstModes(
                DIGITAL_COLLECT_PATTERN, 100), enableDlog, TM_FAIL);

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
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK_EQUAL(Th16CycleCount, cycleCount);
            if (cycleCount != Th16CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << Th16CycleCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterBurstTh16"))
            RunTime.Breakpoint("AfterBurstTh16", StringS(
                    "After TestPattern(Th16) Non-contiguous Burst without KeepAlive\n"));
        
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 4);
        if (numPatInfoRecs != 4)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4."
                    << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);

        if (RunTime.BreakpointActive("AfterBurstTh16"))
            RunTime.Breakpoint("AfterBurstTh16", StringS(
                    "After TestPattern(Th16) non-contiguous burst\n"));


        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th16");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK_EQUAL(patternInfo.NumRecords[*siteItr], 4);
            if (patternInfo.NumRecords[*siteItr] != 4) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 4." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 4) {
                CHECK_EQUAL(patternInfo.Count[*siteItr][0], failCycle1);
                CHECK_EQUAL(patternInfo.Count[*siteItr][1], failCycle2);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 31);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 32);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3f");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3f");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 52);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 54);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }
        if (RunTime.BreakpointActive("AfterBurstTh16"))
            RunTime.Breakpoint("AfterBurstTh16", StringS(
                    "After TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PATTERN\n"));

        cout << "--------------------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PIN_FAILS" << endl;
        cout << "--------------------------------------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        resultM = DIGITAL.TestPattern(StringS("Th16"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
        CHECK(resultM == TM_FAIL);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 4);
        if (numPatInfoRecs != 4)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4."
                    << endl;

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 4);
            if (patternInfo.NumRecords[*siteItr] != 4) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 4." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 4) {
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][2]);
                    CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][3]);
                } else {
                    CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][0]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
                    CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][2]);
                    CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][3]);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) { 
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][29] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][31] == false);
                }
                CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][2][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][5] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][2][7] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][0] == true); 
                CHECK(patternPinInfo.PinStatus[*siteItr][3][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][4] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][5] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][6] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][3][7] == false);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][25] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][27] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][29] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][31] == false);
                    CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][1]);                 
                    CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][2]);
                    CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][3]);                 
                } else {
                    CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][1]);                 
                    CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][2]);
                    CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][3]);                 
                }
            }
        }
        if (RunTime.BreakpointActive("AfterBurstTh16"))
            RunTime.Breakpoint("AfterBurstTh16", StringS(
                    "After TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PIN_FAILS\n"));
        cout << "------------------------------------------------------------------"  << endl;
        cout << "  Performing CaptureFailCycles(Th16) DIGITAL_PACK_BY_CYCLE Non-contiguous Burst without KA"  << endl;
        cout << "------------------------------------------------------------------"  << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        int dataWordSize = nPins / 32 + ((nPins % 32) ? 1 : 0);
        // check captureFail Cycles with pack-by-cycles format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16", 1,
                DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(4, cycleData.CycleCount[*siteItr]); // Pat3f executed twice and failed 2 cycles each time
            CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
            CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
            CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
            CHECK_EQUAL(failCycle3, cycleData.FailCycles[*siteItr][2]);
            CHECK_EQUAL(failCycle4, cycleData.FailCycles[*siteItr][3]);
            if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][0]); // first fail cycle 32bits for Pin1,3,25,27
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); // first fail cycle last 32bits
                CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][2]); // second fail cycle P1,3,5,7,25,27,29,31
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); // second fail cycle last 32bits
                CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][4]); // third fail cycle
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][5]); // third fail cycle
                CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][6]); // fourth fail cycle      
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][7]); // fourth fail cycles
            } else {
                CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][0]); // first fail cycle 32bits for Pin1,3
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); // first fail cycle last 32bits
                CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][2]); // second fail cycle P1,3,5,7
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); // second fail cycle last 32bits
                CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][4]); // third fail cycle
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][5]); // third fail cycle
                CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][6]); // fourth fail cycle      
                CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][7]); // fourth fail cycles
            }
        }
        DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
        if (RunTime.BreakpointActive("AfterBurstFail"))
            RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th16) dumping \n"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        cout << "------------------------------------------------------------------"  << endl;
        cout << "  Performing CaptureFailCycles(Th16) DIGITAL_PACK_BY_PINS Non-contiguous Burst without KA"  << endl;
        cout << "------------------------------------------------------------------"  << endl;
        // check captureFailCycles with pack-by-pins format
        cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16", 1,
                DIGITAL_PACK_BY_PINS, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(cycleData.CycleCount[*siteItr] == 4); // Pat3f executed twice and failed 2 cycles each time
            CHECK(cycleData.DataWordSize[*siteItr] ==1); //
            CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
            CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
            CHECK_EQUAL(failCycle3, cycleData.FailCycles[*siteItr][2]);
            CHECK_EQUAL(failCycle4, cycleData.FailCycles[*siteItr][3]);   
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][0]); // P000 pass all
            CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][1]); // P001 fail four cycles
            CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][2]); // P002 pass
            CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][3]); // P003 fail four cycles 
            CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][5]); // P005 fail 2 cycles 
            CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][7]); // P007 fail 2 cycles 
            if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][25]); // P025 fail 4 cycle
                CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][27]); // P027 fail 4cycle
                CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][29]); // P029 fail 2 cycle
                CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][31]); // P031 fail 2 cycle
            }
        }

        DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
        if (RunTime.BreakpointActive("AfterBurst16"))
            RunTime.Breakpoint("AfterBurst16", StringS(
                    "Performing CaptureFailCycles(Th16) Non-contiguous Burst without KA\n"));

        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
            cout << "----------------------------------------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th16) Pat1/Pat2/Pat3a/Pat3f/Pat3a/Pat3f Non-contiguous Burst with KeepAlive" << endl;
            cout << "----------------------------------------------------------------------------------------------------" << endl;
            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            resultM = DIGITAL.TestPattern(StringS("Th16"), enableDlog, TM_FAIL);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == Th16CycleCount);
                if (cycleCount != Th16CycleCount) {
                    cout << "Failing burst (ExecutePattern) cycle count = "
                         << cycleCount;
                    cout << ".  Expected = " << Th16CycleCount << endl;
                }
            }

            if (RunTime.BreakpointActive("AfterBurstTh16"))
                RunTime.Breakpoint("AfterBurstTh16", StringS(
                        "After TestPattern(Th16) Non-contiguous Burst with KeepAlive\n"));

            cout << "----------------------------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PATTERN and KAP" << endl;
            cout << "----------------------------------------------------------------------------------------" << endl;
            DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            resultM = DIGITAL.TestPattern(StringS("Th16"), DigitalBurstModes(
                    DIGITAL_COLLECT_PATTERN, 100), enableDlog, TM_FAIL);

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
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(Th16CycleCount, cycleCount);
                if (cycleCount != Th16CycleCount) {
                    cout << "Failing burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << Th16CycleCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstTh16"))
                RunTime.Breakpoint("AfterBurstTh16", StringS(
                        "After TestPattern(Th16) Non-contiguous Burst with KeepAlive: SetKA, Burst, Burst\n"));
            
            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 4);
            if (numPatInfoRecs != 4)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4."
                        << endl;

            patternInfo = DIGITAL.GetPatternInfo();
            if (RunTime.BreakpointActive("AfterBurstTh16"))
                RunTime.Breakpoint("AfterBurstTh16", StringS(
                        "After TestPattern(Th16) non-contiguous burst\n"));


            //        CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Th16");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK_EQUAL(patternInfo.NumRecords[*siteItr], 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                            << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternInfo.NumRecords[*siteItr] == 4) {
                    CHECK_EQUAL(failCycle1, patternInfo.Count[*siteItr][0]);
                    CHECK_EQUAL(failCycle2, patternInfo.Count[*siteItr][1]);
                    CHECK_EQUAL(failCycle3, patternInfo.Count[*siteItr][2]);
                    CHECK_EQUAL(failCycle4, patternInfo.Count[*siteItr][3]);

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);

                    CHECK(patternInfo.VecOffset[*siteItr][0] == 31);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 32);
                    CHECK(patternInfo.VecOffset[*siteItr][2] == 31);
                    CHECK(patternInfo.VecOffset[*siteItr][3] == 32);

                    CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3f");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3f");
                    CHECK(patternInfo.SourceFile[*siteItr][2] == "Pat3f");
                    CHECK(patternInfo.SourceFile[*siteItr][3] == "Pat3f");
                                                                     
                    CHECK(patternInfo.SourceLine[*siteItr][0] == 52);
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 54);
                    CHECK(patternInfo.SourceLine[*siteItr][2] == 52);
                    CHECK(patternInfo.SourceLine[*siteItr][3] == 54);

                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);

                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
                }
            }
            if (RunTime.BreakpointActive("AfterBurstTh16"))
                RunTime.Breakpoint("AfterBurstTh16", StringS(
                        "After TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PATTERN\n"));

            cout << "--------------------------------------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PIN_FAILS and KAP" << endl;
            cout << "--------------------------------------------------------------------------------------------------" << endl;

            // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
            resultM = DIGITAL.TestPattern(StringS("Th16"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
            CHECK(resultM == TM_FAIL);
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 4);
            if (numPatInfoRecs != 4)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 4."
                    << endl;

            patternPinInfo = DIGITAL.GetPatternPinInfo();

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 4);
                if (patternInfo.NumRecords[*siteItr] != 4) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                        << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 4." << endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == 4) {
                    if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                        CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][0]);
                        CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][1]);
                        CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][2]);
                        CHECK_EQUAL(8, patternPinInfo.FailingPinsCount[*siteItr][3]);
                    } else {
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][0]);
                        CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
                        CHECK_EQUAL(2, patternPinInfo.FailingPinsCount[*siteItr][2]);
                        CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][3]);
                    }
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][4] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][5] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][6] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][7] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == true); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][4] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][5] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][6] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][7] == false);
                    if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][25] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][1][27] == false);
                    }
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][0] == true); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][4] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][5] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][6] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][2][7] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][0] == true); 
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][4] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][5] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][6] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][3][7] == false);
                    if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                        CHECK(patternPinInfo.PinStatus[*siteItr][3][25] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][3][27] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][3][29] == false);
                        CHECK(patternPinInfo.PinStatus[*siteItr][3][31] == false);
                        CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][0]);
                        CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][1]);                 
                        CHECK_EQUAL(".F.F.....................F.F....................................", patternPinInfo.DatalogChar[*siteItr][2]);
                        CHECK_EQUAL(".F.F.F.F.................F.F.F.F................................", patternPinInfo.DatalogChar[*siteItr][3]);                 
                    } else {
                        CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][0]);
                        CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][1]);                 
                        CHECK_EQUAL(".F.F............................................................", patternPinInfo.DatalogChar[*siteItr][2]);
                        CHECK_EQUAL(".F.F.F.F........................................................", patternPinInfo.DatalogChar[*siteItr][3]);                 
                    }
                }
            }
            if (RunTime.BreakpointActive("AfterBurstTh16"))
                RunTime.Breakpoint("AfterBurstTh16", StringS(
                        "After TestPattern(Th16) Non-contiguous Burst with Datalog DIGITAL_COLLECT_PIN_FAILS\n"));
            cout << "------------------------------------------------------------------"  << endl;
            cout << "  Performing CaptureFailCycles(Th16) DIGITAL_PACK_BY_CYCLE Non-contiguous Burst with KAP"  << endl;
            cout << "------------------------------------------------------------------"  << endl;
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            // check captureFail Cycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16", 1,
                DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 4); // Pat3f executed twice and failed 2 cycles each time
                CHECK(cycleData.DataWordSize[*siteItr] ==2); // 62 pins / 32 + (remainder != 0)???
                CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
                CHECK_EQUAL(failCycle3, cycleData.FailCycles[*siteItr][2]);
                CHECK_EQUAL(failCycle4, cycleData.FailCycles[*siteItr][3]);
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][0]); // first fail cycle 32bits for Pin1,3,25,27
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); // first fail cycle last 32bits
                    CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][2]); // second fail cycle P1,3,5,7.25.27.29.31
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); // second fail cycle last 32bits
                    CHECK_EQUAL(0x50000050, cycleData.Data[*siteItr][4]); // third fail cycle
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][5]); // third fail cycle
                    CHECK_EQUAL(0x55000055, cycleData.Data[*siteItr][6]); // fourth fail cycle                                                   //
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][7]); // fourth fail cycles
                } else {
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][0]); // first fail cycle 32bits for Pin1,3      
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][1]); // first fail cycle last 32bits
                    CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][2]); // second fail cycle P1,3,5,7
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][3]); // second fail cycle last 32bits
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][4]); // third fail cycle
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][5]); // third fail cycle
                    CHECK_EQUAL(0x55000000, cycleData.Data[*siteItr][6]); // fourth fail cycle                                                   //
                    CHECK_EQUAL(0x00000000, cycleData.Data[*siteItr][7]); // fourth fail cycles
                }
            }
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th16) dumping \n"));

            cout << "------------------------------------------------------------------"  << endl;
            cout << "  Performing CaptureFailCycles(Th16) DIGITAL_PACK_BY_PINS Non-contiguous Burst with KAP"  << endl;
            cout << "------------------------------------------------------------------"  << endl;
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
            CHECK(status == DIGITAL_PATTERN_KAP);

            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, "Th16", 1,
                DIGITAL_PACK_BY_PINS, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 4); // Pat3f executed twice and failed 2 cycles each time
                CHECK(cycleData.DataWordSize[*siteItr] ==1); //
                CHECK_EQUAL(failCycle1, cycleData.FailCycles[*siteItr][0]);
                CHECK_EQUAL(failCycle2, cycleData.FailCycles[*siteItr][1]);
                CHECK_EQUAL(failCycle3, cycleData.FailCycles[*siteItr][2]);
                CHECK_EQUAL(failCycle4, cycleData.FailCycles[*siteItr][3]);            
                CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][1]); // P001 fail four cycles
                CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][3]); // P003 fail four cycles
                CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][5]); // P005 fail 2 cycles
                CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][7]); // P007 fail 2 cycles
                if (!(hut_debug_code & ENABLE_16CHANNELS_TEST)) {
                    CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][25]); // P025 fail 4 cycle
                    CHECK_EQUAL(0xF0000000, cycleData.Data[*siteItr][27]); // P027 fail 4 cycle
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][29]); // P029 fail 2 cycle
                    CHECK_EQUAL(0x50000000, cycleData.Data[*siteItr][31]); // P031 fail 2 cycle
                }
            }

            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterBurst16"))
                RunTime.Breakpoint("AfterBurst16", StringS(
                       "Performing CaptureFailCycles(Th16) Non-contiguous Burst with KAP\n"));
            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.AbortPattern();
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXNonContiguousBurstWithKeepAliveTest_WithRPTShortSegments)" << endl;
}

TEST(GXStopIdleStopKAStopFailMicroInstTest)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if ((!(hut_debug_code & ENABLE_STOP_IDLE_STOP_KA_STOP_FAIL_MICRO_INST_TEST) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXStopIdleStopKAStopFailMicroInstTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXStopIdleStopKAStopFailMicroInstTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        BoolM flags;
        TMResultM resultM;
        int32 expectCycleCnt;
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_Idle micro instruction without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
        resultM = DIGITAL.TestPattern(StringS("Th17"), false, TM_PASS);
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
            expectCycleCnt = 8;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycleCnt << endl;
            }
        }

        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th17) with Stop_Idle micro instruction without KA"));
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_Idle micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th17"), false, TM_PASS);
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
                expectCycleCnt = 8;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == expectCycleCnt);
                if (cycleCount != expectCycleCnt) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << expectCycleCnt << endl;
                }
            }

            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (RunTime.BreakpointActive("AfterBurstStopIFK"))
                RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                        "After TestPattern(Th17) with Stop_Idle micro instruction with KA"));

            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.AbortPattern();
        }

        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th18) with Stop_Fail micro instruction without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th18"), false, TM_FAIL);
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
            expectCycleCnt = 8; 
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycleCnt << endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th18) with Stop_Fail micro instruction without KA"));
        if (hut_debug_code & ENABLE_KA_BUG_TEST) {
        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th18) with Stop_Fail micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
            resultM = DIGITAL.TestPattern(StringS("Th18"), false, TM_FAIL);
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
                expectCycleCnt = 8; 
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == expectCycleCnt);
                if (cycleCount != expectCycleCnt) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << expectCycleCnt << endl;
                }
            }

            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
            CHECK(status == DIGITAL_PATTERN_IDLE);

            if (RunTime.BreakpointActive("AfterBurstStopIFK"))
                RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                        "After TestPattern(Th18) with Stop_Fail micro instruction with KA"));

            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.AbortPattern();
        }

        cout << "------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th19) with Stop_KA micro instruction without KA setup" << endl;
        cout << "------------------------------------------------------------------------------" << endl;
        resultM = DIGITAL.TestPattern(StringS("Th19"), false, TM_PASS);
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
            expectCycleCnt = 8; 
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycleCnt << endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
       
        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th19) with Stop_KA micro instruction without KA"));
        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th19) with Stop_KA micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th19"), false, TM_PASS);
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
            expectCycleCnt = 8; 
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << expectCycleCnt << endl;
                }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th19) with Stop_KA micro instruction with KA"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
       
        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17_StopIdleAtLast) with Stop_Idle micro instruction at last vector without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
        resultM = DIGITAL.TestPattern(StringS("Th17_StopIdleAtLast"), false, TM_PASS);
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
            expectCycleCnt = 328;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycleCnt << endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th17_StopIdleAtLast) with Stop_Idle micro instruction at the last vector without KA"));

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17_StopIdleAtLast) with Stop_Idle micro instruction at last vector with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th17_StopIdleAtLast"), false, TM_PASS);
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
            expectCycleCnt = 328;
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycleCnt << endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th17_StopIdleAtLast) with Stop_Idle micro instruction at last vector with KA"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();

        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th18_StopFailAtLast) with Stop_Fail micro instruction at last vector without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th18_StopFailAtLast"), false, TM_FAIL);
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
            expectCycleCnt = 220; 
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycleCnt << endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th18_StopFailAtLast) with Stop_Fail micro instruction at last vector without KA"));
        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th18_StopFailAtLast) with Stop_Fail micro instruction at last vector with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th18_StopFailAtLast"), false, TM_FAIL);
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
            expectCycleCnt = 220; 
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expectCycleCnt);
            if (cycleCount != expectCycleCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectCycleCnt << endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstStopIFK"))
            RunTime.Breakpoint("AfterBurstStopIFK", StringS(
                    "After TestPattern(Th18_StopFailAtLast) with Stop_Fail micro instruction at last vector with KA"));

        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.AbortPattern();
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXStopIdleStopKAStopFailMicroInstTest)" << endl;
}

TEST(GXTestWalkingFail)
{
    // can only be run on the tester because it depends on specific hardware behavior
    if ((!(hut_debug_code & ENABLE_WALKING_FAIL_TEST) || systemFail)|| !IsOnTester()) {
        cout << endl << "Skipping TEST(GXTestWalkingFail)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXTestWalkingFail)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        PinML logPins;
        BoolM flags;
        TMResultM resultM;
        int firstFailCycle = 1;
        int maxFails = 100;
        const int pinFailPos[] = { 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 45, 47, 49, 51, 53, 55, 57, 59};
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        DIGITAL.ClearActiveKeepAlivePattern();

        if (hut_debug_code & ENABLE_16CHANNELS_TEST)
            logPins = "P001+P003+P005+P007";
        else
            logPins = "OutPins1+OutPins2+P049+P051+P053+P055+P057+P059";
        cout << "------------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th20) & CaptureFailCycle with per test channel walking fail" << endl;
        cout << "------------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th20"), false, TM_PASS);
        CHECK(resultM == TM_PASS);
        if (RunTime.BreakpointActive("AfterBurstWalk"))
             RunTime.Breakpoint("AfterBurstWalk", StringS(
                     "After TestPattern(Th20) Pass"));


        Sites savedSites = ActiveSites;
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            for (int i = 0; i < logPins.GetNumPins(); i++) {
                FloatM1D saveVohValue = DIGITAL.GetVoh(logPins);
                RunTime.SetActiveSites(siteItr.GetValue());
                DIGITAL.SetVoh(logPins[i].GetName(), 4.0); // All CompareHigh will fail
                RunTime.SetActiveSites(savedSites);
                // check datalog results per site; only one site should fail
                resultM = DIGITAL.TestPattern(StringS("Th20"), DigitalBurstModes(
                        DIGITAL_COLLECT_PIN_FAILS, maxFails), true, TM_FAIL);
                CHECK_EQUAL(resultM[*siteItr], TM_FAIL);
                if (resultM[*siteItr] != TM_FAIL) {
                    for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                        cout << "Site " << *s2Itr << " Pass/Fail status = "
                                << ((resultM[*s2Itr] == TM_PASS) ? "TM_PASS"
                                        : ((resultM[*s2Itr] == TM_FAIL) ? "TM_FAIL"
                                                : "TM_TIMEOUT"))
                                << ".  Expected = TM_FAIL" << endl;
                    }
                }

                IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
                CHECK(numPatInfoRecs == 1);
                if (numPatInfoRecs != 1)
                    cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                            << endl;

                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                DumpPatternPinInfo(patternPinInfo);
                CHECK(patternPinInfo.Pins != UTL_VOID);
                for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                    if (*s2Itr == *siteItr) {
                        CHECK(resultM[*s2Itr] == TM_FAIL);

                        CHECK_EQUAL(1, patternPinInfo.NumRecords[*s2Itr]);
                        if (patternPinInfo.NumRecords[*s2Itr] != 1) {
                            cout << "patternPinInfo.NumRecords[" << *s2Itr << "] = "
                                << patternPinInfo.NumRecords[*s2Itr];
                            cout << ".  Expected = 1." << endl;
                        }

                        if (patternPinInfo.NumRecords[*s2Itr] == 1) {
                            CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*s2Itr][0]);
                            for (int k = 0; k < logPins.GetNumPins(); k++) {
                                int pos = pinFailPos[k];
                                if ((k == i) && (*s2Itr == *siteItr))
                                    CHECK(patternPinInfo.PinStatus[*s2Itr][0][pos] == false); // true: pass
                                else
                                    CHECK(patternPinInfo.PinStatus[*s2Itr][0][pos] == true);
                            }
                        }
                    }
                    //else {
                    //    CHECK(resultM[*s2Itr] == TM_PASS);
                    //    CHECK_EQUAL(0, patternPinInfo.NumRecords[*s2Itr]);
                    //}
                }

                // check captureFailCycles with pack-by-pins format
                DigitalPackedFailsStruct cycleData;
                cycleData = DIGITAL.CaptureFailCycles(logPins, "Th20", 1,
                        DIGITAL_PACK_BY_PINS, 1, 1000);
                CHECK_EQUAL(cycleData.CycleCount[*siteItr], 1); 
                CHECK_EQUAL(cycleData.DataWordSize[*siteItr], 1); 
                CHECK_EQUAL(cycleData.FailCycles[*siteItr][0], (firstFailCycle + i));

                for (int k = 0; k < logPins.GetNumPins(); k++) {
                    for (SiteIter s2Itr = ActiveSites.Begin(); !s2Itr.End(); ++s2Itr) {
                        if ((k == i) && (*s2Itr == *siteItr)) { // only one pin of that one active site would fail
                            CHECK_EQUAL(0x80000000, cycleData.Data[*siteItr][k]);
                        //} else {
                        //    CHECK_EQUAL(0, cycleData.Data[*siteItr][k]); // All other channels pass
                        }
                    }
                }
                if (RunTime.BreakpointActive("AfterBurstWalk"))
                    RunTime.Breakpoint("AfterBurstWalk", StringS(
                            "After SetVoh(), TestPattern(Th20)"));

                DIGITAL.SetVoh(logPins, saveVohValue);
            }
            //RunTime.SetActiveSites(savedSites);
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXTestWalkingFail)" << endl;
}

TEST(GXTest_TC_OFF_TC_ON)
{
    if ((!(hut_debug_code & ENABLE_TC_OFF_ON_TEST) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXTest_TC_OFF_TC_ON)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXTest_TC_OFF_TC_ON)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatternSetupInhibit");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    BoolM status;
    UnsignedM cycles;
    int expectCycles;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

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

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 01"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_01"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 16;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 0;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 02"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_02"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 1;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 15;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 03"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_03"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 2;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 14;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 04"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_04"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 15;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 1;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 05"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_05"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 16;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 0;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 06"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_06"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 15;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 1;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 07"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_07"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 14;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 2;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 08"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_08"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 2;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 14;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 09"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_09"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 1;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 15;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 10"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_10"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 15;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 1;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 11"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_11"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 3;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 13;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 12"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_12"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 2;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 14;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 32"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_32"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 12;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 4;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 33"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_33"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 50;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 42;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 34"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_34"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 12;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 4;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 35"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_35"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 128;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 62;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    if (RunTime.BreakpointActive("After_TC_OFF"))
        RunTime.Breakpoint("After_TC_OFF", "After TC_OFF\n");
    
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    cout << "End of TEST(GXTest_TC_OFF_TC_ON)" << endl;
}

TEST(GXTestCompareMode)
{
    if ((!(hut_debug_code & ENABLE_COMPARE_MODE_TEST) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXTestCompareMode)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXTestCompareMode)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatternSetupCompareMode");
    CHECK(setupObjects.Valid());

    PinML pins("P002+P003+P004+P005");
    PinML logPins("P002+P003+P004+P005");
    PinM P003("P003");
    PinM P005("P005");

    DigitalPackedFailsStruct cycleData;
    TMResultM resultM;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode)  " << endl;
        cout << "-------------------------------------" << endl;

        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P003));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P005));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P005 on cycles 32 and 41
            CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P005
            CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][0]); // P005 on cycle 32
            CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][1]); // P005 on cycle 41
            CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][0]); // P005 on cycle 32
            CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][1]); // P005 on cycle 41
        }
        if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP)) {
            cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP);
        }
    }
    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P003 = CMP_MODE_PATTERN " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetCompareMode(P003, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P003));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P005));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(3,          cycleData.CycleCount  [*siteItr]);    // P003 on cycles 16 and 41, P005 on cycles 32 and 41 = {16, 32, 41}
            CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P003 and P005
            CHECK_EQUAL(16,         cycleData.FailCycles  [*siteItr][0]); // P003 on cycle 16
            CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][1]); // P005 on cycle 32
            CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][2]); // P003 and P005 on cycle 41
            CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][0]); // P003 on cycle 16
            CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][1]); // P005 on cycle 32
            CHECK_EQUAL(0x50000000, cycleData.Data        [*siteItr][2]); // P003 and P005 on cycle 41
        }
        if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP)) {
            cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP);
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P005 = CMP_MODE_MASK " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetCompareMode(P005, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P003));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P005));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P003 on cycles 16 and 41
            CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P003
            CHECK_EQUAL(16,         cycleData.FailCycles  [*siteItr][0]); // P003 on cycle 16
            CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][1]); // P003 on cycle 41
            CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][0]); // P003 on cycle 16
            CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][1]); // P003 on cycle 41
        }
        if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP)) {
            cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP);
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P003 and P005 = CMP_MODE_MASK " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetCompareMode(P003, cmpMode);
        DIGITAL.SetCompareMode(P005, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(P003));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(P005));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(0,          cycleData.CycleCount  [*siteItr]);    // no fails
            CHECK_EQUAL(0,          cycleData.DataWordSize[*siteItr]);    // no fails
        }
        if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP)) {
            cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP);
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) Restore to original " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetCompareMode(P005, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P003));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P005));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P005 on cycles 32 and 41
            CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P005
            CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][0]); // P005 on cycle 32
            CHECK_EQUAL(41,         cycleData.FailCycles  [*siteItr][1]); // P005 on cycle 41
            CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][0]); // P005 on cycle 32
            CHECK_EQUAL(0x10000000, cycleData.Data        [*siteItr][1]); // P005 on cycle 41
        }
        if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP )) {
            cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", ENABLE_FAILLOG_TEST_BP);
        }
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    cout << "End of TEST(GXTestCompareMode)" << endl;
}

TEST(GXTestEndOfTestEvent)
{
    if ((!(hut_debug_code & ENABLE_ENDOFTEST_EVENT) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXTestEndOfTestEvent)" << endl;
        return;
    }
    std::cout << std::endl << std::endl << "Start of TEST(GXTestEndOfTestEvent)" << std::endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th8) with Loop on CPU flag"   << endl;
        cout << "--------------------------------------------------------" << endl;
        BoolM status;
        TMResultM results;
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
        CHECK(status == false);

        // run both on simulator and tester
        utl_IPinML iPins = UTL_GetInternalPinML("AllPins");
        iPins.SetFilter(GetGXHWAttrFilter());
        UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing ProcessEvent(UTL_DRIVER_END_OF_TEDT) event"   << endl;
        cout << "--------------------------------------------------------" << endl;
        LTXC::Core::HWContext& hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
        LTXC::Core::Register &reg(hwc.getRegister());
        dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

        // check to make sure that EndOfTest are already halt the sequencer
        for (SiteIter si = LoadedSites.Begin (); !si.End (); ++si) {
            for (utl_IPinMLIter iter = iPins.Begin(*si); !iter.End(); ++iter) {
                reg.setResource((*iter).GetTesterBusResourceItem());
                unsigned int data = reg.read(LTXC::PHX_GX1::SEG1::STG::VGEN_CSR);
                CHECK_EQUAL(data, 0);
            }
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXTestEndOfTestEvent)" << endl;
}

TEST(GXTestBurstNeg)
{
    if ((!(hut_debug_code & ENABLE_TESTBURST_NEGATIVE) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXTestBurstNeg)" << endl;
        return;
    }
    std::cout << std::endl << std::endl << "Start of TEST(GXTestBurstNeg)" << std::endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());

    if (setupObjects.Valid()) {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): delay job till next run: test fail as invalid label" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.SetTimeout(1);
        StringM InvalidLabel("DIGPat400.JsrLabel1");
        SiteIter siteItr = ActiveSites.Begin();
        InvalidLabel[*siteItr] = "DIGPat400.JsrLabel2";
        DIGITAL.SetJSRIAddress(InvalidLabel); // no error because extended validation is false
        DIGITAL.TestPattern("DIGPat400"); // no error because extended validation is false
        //DIGITAL.AbortPattern();

        cout << "-------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2a), StartPatter(Pat0) while sequencer is running" << endl;
        cout << "  Expected error -- Test issue AbortPattern() to stop sequencer" << endl;
        cout << "-------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th2a"));
        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.StartPattern(StringS("Pat0")); // start another pattern to get the error message.

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2a) infinite loop, Start another burst for error check\n"));

        // Make sure that the attempt to start another pattern did not interupt the existing one.
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpCacheErrorTh) with out of jsr/jump cache error" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(StringS("JumpCacheErrorTh"));
        TMResultM resultM = DIGITAL.WaitForPatternResult(TM_TIMEOUT);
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
        if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
            RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                    "After TestPattern(JumpCacheErrorTh)\n"));
                                                                    
        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(JumpCacheRetErrorTh) with ret jsr/jump cache error" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(StringS("JumpCacheRetErrorTh"));
        resultM = DIGITAL.WaitForPatternResult(TM_TIMEOUT);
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
        if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
            RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                    "After StartPattern(JumpCacheRetErrorTh)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(LoopCacheErrorTh) with out of loop cache error" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(StringS("LoopCacheErrorTh"));

        resultM = DIGITAL.WaitForPatternResult(TM_TIMEOUT);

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
        if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
            RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                    "After StartPattern(LoopCacheErrorTh)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(LoopCacheEndErrorTh) with end loop cache error" << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(StringS("LoopCacheEndErrorTh"));
        resultM = DIGITAL.WaitForPatternResult(TM_TIMEOUT);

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
        if (RunTime.BreakpointActive("AfterBurstJmpJsr"))
            RunTime.Breakpoint("AfterBurstJmpJsr", StringS(
                    "After StartPattern(LoopCacheEndErrorTh)\n"));

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(GXTestBurstNeg)" << endl;
}

TEST(GXTestStopInfo)
{
    if (!(hut_debug_code & ENABLE_STOP_INFO_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXTestStopInfo)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXTestStopInfo)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());

    // connect
    PinML pins("TPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(1);
    const int maxFails = 10;
    const bool enableDlog = true;

    TMResultM resultM;
    DigitalPatternStatusM status;

    // Burst name format: Th_<TestedMicroInstr>_<1=MicroInstrOnLastVector><1=HasFail>_<NumPatsInBurst>

    std::vector<StopInfoStruct> stopInfoStructs = {
        //                                                             cyc    vec    src num fail
        // Burst               Pat                        Res          cnt    off   line rec  cnt
        // ------------------  -------------------------  -------   ------  -----   ---- --- ----
        { "Th_StopFail_00_1", "Pat_StopNotOnLastVector",  TM_FAIL,       3,     2,    21,  1,   0 },
        { "Th_StopFail_01_1", "Pat_StopNotOnLastVector",  TM_FAIL,       3,     6,    26,  1,   1 },
        { "Th_StopFail_10_1", "Pat_StopIsOnLastVector",   TM_FAIL,     263,     7,    26,  1,   0 },
        { "Th_StopFail_11_1", "Pat_StopIsOnLastVector",   TM_FAIL,     263,    15,    35,  1,   1 },
        { "Th_StopFail_00_2", "Pat_StopIsOnLastVector",   TM_FAIL,     263,     7,    26,  1,   0 },
        { "Th_StopFail_01_2", "Pat_StopIsOnLastVector",   TM_FAIL,     263,    15,    35,  1,   1 },

        { "Th_StopIdle_00_1", "Pat_StopNotOnLastVector",  TM_PASS,       3,    10,    31,  1,   0 },
        { "Th_StopIdle_01_1", "Pat_StopNotOnLastVector",  TM_FAIL,       3,    14,    36,  1,   1 },
        { "Th_StopIdle_10_1", "Pat_StopIsOnLastVector",   TM_PASS,     263,    23,    44,  1,   0 },
        { "Th_StopIdle_11_1", "Pat_StopIsOnLastVector",   TM_FAIL,     263,    31,    53,  1,   1 },
        { "Th_StopIdle_00_2", "Pat_StopIsOnLastVector",   TM_PASS,     263,    23,    44,  1,   0 },
        { "Th_StopIdle_01_2", "Pat_StopIsOnLastVector",   TM_FAIL,     263,    31,    53,  1,   1 },

        { "Th_StopKA_00_1",   "Pat_StopNotOnLastVector",  TM_PASS,       3,    18,    41,  1,   0 },
        { "Th_StopKA_01_1",   "Pat_StopNotOnLastVector",  TM_FAIL,       3,    22,    46,  1,   1 },
        { "Th_StopKA_10_1",   "Pat_StopKaNoFail",         TM_PASS,     263,     7,    26,  1,   0 },
        { "Th_StopKA_11_1",   "Pat_StopKaHasFail",        TM_FAIL,     263,     7,    26,  1,   1 },
        { "Th_StopKA_00_2",   "Pat_StopKaNoFail",         TM_PASS,     263,     7,    26,  1,   0 },
        { "Th_StopKA_01_2",   "Pat_StopKaHasFail",        TM_FAIL,     263,     7,    26,  1,   1 }
    };
        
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

        resultM = DIGITAL.TestPattern(burst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, expResultM);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ((expResultM == TM_PASS) ? ER_PASS : ER_FAIL));
        CHECK(resultM == expResultM);
        if (resultM != expResultM) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                         : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = " << expResultM << endl;
            }
        }

        if (IsOnTester()) {

            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == expCycCnt);
            if (cycleCount != expCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expCycCnt << endl;
            }

            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            DumpPatternPinInfo(patternPinInfo);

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
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false); // true: pass
                        }
                        else {
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == true);
                        }
                    }
                }
            }

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            DumpPatternInfo(patternInfo);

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
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
    cout << "End of TEST(GXTestStopInfo)" << endl;
}

TEST(GXPatternBurstAbortUponTimeoutTest)
{
    if (!(hut_debug_code & ENABLE_BURST_ABORT_ON_TIMEOUT_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXPatternBurstAbortUponTimeoutTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXPatternBurstAbortUponTimeoutTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
    CHECK(setupObjects.Valid());

    // connect
    PinML pins("TPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetTimeout(0.1);
    TMResultM resultM;
    const bool enableDlog = true;
    Sites SavedSites = ActiveSites;
    DigitalPatternStatusM patternStatus;

    cout << "--------------------------------------"  << endl;
    cout << "  Performing TestPattern(Pat_InfiniteLoop) with ActiveSites" << endl;
    cout << "--------------------------------------"  << endl;

    // When an active site is found to timeout it's pattern sequencer is stopped for loaded sites
    //
    resultM = DIGITAL.TestPattern(StringS("Pat_InfiniteLoop"), enableDlog, TM_TIMEOUT);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                    RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_TIMEOUT, resultM);
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After Pat_InfiniteLoop\n"));

    // Make sure that loaded sites are idle
    RunTime.SetActiveSites(LoadedSites);
    DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, patternStatus);
    RunTime.SetActiveSites(SavedSites);

    // Run one active site at a time
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {

        RunTime.SetActiveSites(*siteItr);

        cout << "--------------------------------------"  << endl;
        cout << "  Performing TestPattern(Pat_InfiniteLoop) with active site = " << *siteItr << endl;
        cout << "--------------------------------------"  << endl;

        // When an active site is found to timeout it's pattern sequencer is stopped for loaded sites
        //
        resultM = DIGITAL.TestPattern(StringS("Pat_InfiniteLoop"), enableDlog, TM_TIMEOUT);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                        RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_TIMEOUT);
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After Pat_InfiniteLoop\n"));

        // Make sure that loaded sites are idle
        RunTime.SetActiveSites(LoadedSites);
        DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
        CHECK_EQUAL(DIGITAL_PATTERN_IDLE, patternStatus);
        RunTime.SetActiveSites(*siteItr);
    }
    RunTime.SetActiveSites(SavedSites);

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
    cout << "End of TEST(GXPatternBurstAbortUponTimeoutTest)" << endl;
}

TEST(SPR166073_JSRPatTest)
{
    if (!(hut_debug_code & ENABLE_SPR166073_TEST) || systemFail) {
        cout << endl << "Skipping TEST(SPR166073_JSRPatTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(SPR166073_JSRPatTest)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatSetup_SPR166073");
    CHECK(setupObjects.Valid());

    // connect
    PinML pins("TPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetTimeout(1.0);
    TMResultM resultM;
    const int32 jsrpat_Total_CycleCount  = 90742; // =128+97+128+117+128+144+128+412+128+1514+128+54444+128+12760+128+20228+2
    const int32 jsrpat_User_CycleCount   = 56221; // =  1+94+  0+114+  0+140+  0+406+  0+ 508+  0+54324+  0+  411+  0+  223+0
    const int32 jsrpat_InhibitCycleCount = jsrpat_Total_CycleCount - jsrpat_User_CycleCount;

    cout << "--------------------------------------"  << endl;
    cout << "  Performing TestPattern(JSRBurst_SPR166073) with JSR pattern" << endl;
    cout << "--------------------------------------"  << endl;

    resultM = DIGITAL.TestPattern(StringS("JSRBurst_SPR166073"), true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, "Fail_Auto", UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_PASS, resultM);
    if (IsOnTester()) {
        int32 cycleCount = getTotalCycleCountFunc(pins);
        CHECK(cycleCount == jsrpat_User_CycleCount);
        if (cycleCount != jsrpat_User_CycleCount) {
            cout << "Normal burst (TestPattern) cycle count = " << cycleCount << ".  Expected = " << jsrpat_User_CycleCount << endl;
        }
    }

    UnsignedM TestCountValue, SimTestCountValue(jsrpat_User_CycleCount);
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, TestCountValue, SimTestCountValue);
    resultM = DLOG.Value(TestCountValue, SimTestCountValue, SimTestCountValue, UTL_VOID, "JSRBurst_SPR166073 - DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, ...)", UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10100);
    CHECK_EQUAL(TM_PASS, resultM);

    UnsignedM InhibitCountValue, SimInhibitCountValue(jsrpat_InhibitCycleCount);
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, InhibitCountValue, SimInhibitCountValue);
    resultM = DLOG.Value(InhibitCountValue, SimInhibitCountValue, SimInhibitCountValue, UTL_VOID, "JSRBurst_SPR166073 - DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, ...)", UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10200);
    CHECK_EQUAL(TM_PASS, resultM);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After JSRBurst_SPR166073\n"));

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE);
    cout << "End of TEST(SPR166073_JSRPatTest)" << endl;
}
TEST(GXSetJSRIAddressExtValidation)
{
    if ((!(hut_debug_code & ENABLE_TESTBURST_NEGATIVE) || systemFail) || !IsOnTester()) {
        cout << endl << "Skipping TEST(GXSetJSRIAddressExtValidation)" << endl;
        return;
    }
    std::cout << std::endl << std::endl << "Start of TEST(GXSetJSRIAddressExtValidation)" << std::endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1_HWMS");
    CHECK(setupObjects.Valid());

    if (setupObjects.Valid()) {

        //----------------------------------------------------------------------
        // Start a non-PerSite burst with JSRI that goes into a CPU loop (pattern is "busy")
        // so that the calls to DIGITAL.SetJSRIAddress attempt to program hardware.
        //----------------------------------------------------------------------
        bool savedExtendedValidationMode(EV_CURTP->GetExtendedValidationMode());
        BoolM status;
        TMResultM resultM;
        resultM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMSOff"), false, TM_NOTEST);
        CHECK(resultM == TM_NOTEST);

        // Insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): HWMS off test for label not known as valid subroutine start address with Extended Validation = false." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.SetJSRIAddress(StringS("JSRIPat_HWMSOff.JSRI_CaseA")); // Expect no error message

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): HWMS off test for label not known as valid subroutine start address with Extended Validation = true." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(true);
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        DIGITAL.SetJSRIAddress(StringS("JSRIPat_HWMSOff.JSRI_CaseA")); // Expect extended validation error message

        // Abort the CPU_LOOP pattern
        DIGITAL.AbortPattern();

        // Disable Extended Validation
        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);

        //----------------------------------------------------------------------
        // Start a PerSite burst with JSRI that goes into a CPU loop (pattern is "busy")
        // so that the calls to DIGITAL.SetJSRIAddress attempt to program hardware.
        //----------------------------------------------------------------------
        resultM = DIGITAL.TestPattern(StringS("JSRIBurst_HWMS_CaseA"), false, TM_NOTEST);
        CHECK(resultM == TM_NOTEST);

        // Insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);

        // JSRI Address with mix of valid labels; some are valid subroutine start address and some are not
        StringM jsriLabel("JSRIPat_HWMS.Sub1"); // A valid subroutine start addresses
        jsriLabel[*ActiveSites.Begin()] = "JSRIPat_HWMS.JSRI_CaseA"; // A valid label but not a valid subroutine start addresss

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): HWMS on test for label mix known and not known as valid subroutine start address with Extended Validation = false." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(false);
        UTL_DRIVER_MANAGER::SetExtendedValidation(false);
        DIGITAL.SetJSRIAddress(jsriLabel);  // Expect no error message

        cout << "-------------------------------" << endl;
        cout << "  Performing SetJSRIAddress(): HWMS on test for label mix known and not known as valid subroutine start address with Extended Validation = true." << endl;
        cout << "-------------------------------" << endl;
        EV_CURTP->SetExtendedValidationMode(true);
        UTL_DRIVER_MANAGER::SetExtendedValidation(true);
        DIGITAL.SetJSRIAddress(jsriLabel); // Expect extended validation error message

        // Restore to valid single value
        jsriLabel = "JSRIPat_HWMSOff.Sub1";
        DIGITAL.SetJSRIAddress(jsriLabel);

        // Abort the CPU_LOOP pattern
        DIGITAL.AbortPattern();

        // Restore Extended Validation
        EV_CURTP->SetExtendedValidationMode(savedExtendedValidationMode);
        UTL_DRIVER_MANAGER::SetExtendedValidation(savedExtendedValidationMode);
    }
    ev_RunTime.Zap(TRUE);    
    cout << "End of TEST(GXSetJSRIAddressExtValidation)" << endl;
}


TEST(GXJumpJSRITest_SPR165489)
{
    if (!(hut_debug_code & ENABLE_JMPJSR_TEST_SPR165489) || systemFail) {
        cout << endl << "Skipping TEST(GXJumpJSRITest_SPR165489)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXJumpJSRITest_SPR165489)" << endl;

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1_SPR165489");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        BoolM flags;
        BoolM status;
        TMResultM resultM;

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(JSRIBurst_SPR165489_CaseA) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;
        const unsigned int maxLoop = 3;  
        StringM jsriLabel[maxLoop] = {"JSRIPat_SPR165489.Sub1", 
                                 "JSRIPat_SPR165489.Sub2",
                                 "JSRIPat_SPR165489.Sub3" };
        unsigned int expectedCounts[maxLoop] = {1, 147, 157};        
        DIGITAL.SetTimeout(5); 
        resultM = DIGITAL.TestPattern(StringS("JSRIBurst_SPR165489_CaseA"), false, TM_NOTEST);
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
        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
        if (RunTime.BreakpointActive("AfterJSRIBurst_SPR165489"))
            RunTime.Breakpoint("AfterJSRIBurst_SPR165489", StringS(
                    "After WaitForFlag(CPUFLAG, true)\n"));
        int32 JSRIPatCycle = 3;
        if (IsOnTester()) {
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK_EQUAL(JSRIPatCycle, cycleCount);
            if (cycleCount != JSRIPatCycle) {
                cout << "Perform burst (TestPattern) cycle count = "
                        << cycleCount;
                cout << ".  Expected = " << JSRIPatCycle << endl;
            }
        }
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.SetJSRIAddress(jsriLabel[i]);     

            // advance back LOOP_CPU pattern loop sp JSRI is used
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);  
            if (IsOnTester()) CHECK(status == false);  

            if (RunTime.BreakpointActive("AfterJSRIBurst_SPR165489"))
                RunTime.Breakpoint("AfterJSRIBurst_SPR165489", StringS(
                        "After WaitForFlag(CPUFLAG, true)\n"));
             
            if (IsOnTester()) {
                JSRIPatCycle += expectedCounts[i];
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(JSRIPatCycle, cycleCount);
                if (cycleCount != JSRIPatCycle) {
                    cout << "i = " << i << " Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }
            }
        }
        if (RunTime.BreakpointActive("AfterJSRIBurst_SPR165489"))
            RunTime.Breakpoint("AfterJSRIBurst_SPR165489", StringS(
                    "After StartPattern(JSRIBurst_SPR165489_CaseA)()\n"));

        // Abort the CPU_LOOP pattern, as we are done testing JSRI under CPU_LOOP
        DIGITAL.AbortPattern();
        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(JSRIBurst_SPR165489_CaseB) to test JSRI before start pattern"   << endl;
        cout << "------------------------------------------------------" << endl;

        DIGITAL.SetTimeout(3); 
        DigitalPatternStatusM patstatus;
        for (int i = 0; i < maxLoop; i++)
        {
            DIGITAL.ReadPatternStatus(patstatus, DIGITAL_PATTERN_IDLE);
            CHECK(patstatus == DIGITAL_PATTERN_IDLE);
            DIGITAL.SetJSRIAddress(jsriLabel[i]);     
            DIGITAL.StartPattern(StringS("JSRIBurst_SPR165489_CaseB"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                         << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                   : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                         << ".  Expected = TM_PASS Loopi = " << i << endl;
                }
            }

            if (IsOnTester()) {
                int32 JSRIPatCycle = expectedCounts[i] + 3; 
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK_EQUAL(JSRIPatCycle, cycleCount);
                if (cycleCount != JSRIPatCycle) {
                    cout << "i = " << i <<  " Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << JSRIPatCycle << endl;
                }
            }
            
            if (RunTime.BreakpointActive("AfterJSRIBurst_SPR165489"))
                RunTime.Breakpoint("AfterJSRIBurst_SPR165489", StringS(
                        "After StartPattern(JSRIBurst_SPR165489_CaseB)()\n"));
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    ev_RunTime.Zap(TRUE);    
    cout << endl << "End of TEST(GXJumpJSRITest_SPR165489)" << endl;
}


TEST(SPR166424_Test)
{
    if (!(hut_debug_code & ENABLE_FRMTO_SPR166424_TEST) || systemFail) {
        cout << endl << "Skipping TEST(SPR166424_Test)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(SPR166424_Test)" << endl;

    const bool enableDlog = true;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatSetup_SPR166424");
    CHECK(setupObjects.Valid());
    {
        // connect
        PinML pins("TPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        DIGITAL.SetTimeout(1);
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;
        TMResultM resultM;
        PinML logPins("TPins");

        {
            cout << "-------------------------------------------------------------"  << endl;
            cout << "  Performing TestPattern(SOCBurst_SPR166424) StopOnCount with TC_OFF and TC_ON"    << endl;
            cout << "-------------------------------------------------------------"  << endl;

            resultM = DIGITAL.TestPattern(StringS("SOCBurst_SPR166424"), false, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            UnsignedM cycleCount, inhibitCycleCount;
            UnsignedM simCycleCount(100);
            UnsignedM simInhibitCount(20);
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount, simCycleCount);
            local_result = DLOG.Value(cycleCount, simCycleCount, cycleCount, UTL_VOID, "ReadCounter(DIGITAL_CYCLE_COUNTER)", UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000);
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(cycleCount, simCycleCount);
            if (cycleCount != simCycleCount) {
                cout << "Error Performing SOCBurst_SPR166424 burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << simCycleCount << endl;
            }
            DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, inhibitCycleCount, simInhibitCount);
            local_result = DLOG.Value(inhibitCycleCount, simInhibitCount, inhibitCycleCount, UTL_VOID, "ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER)", UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10100);
            test_result = DLOG.AccumulateResults(test_result, local_result);
            CHECK_EQUAL(inhibitCycleCount, simInhibitCount);
            if (inhibitCycleCount != simInhibitCount) {
                cout << "Error Performing SOCBurst_SPR166424 burst (TestPattern) inhibit cycle count = " << inhibitCycleCount;
                cout << ".  Expected = " << simInhibitCount << endl;
            }

            if (RunTime.BreakpointActive("AfterBurst_SPR166424"))
                RunTime.Breakpoint("AfterBurst_SPR166424",
                        StringS("After TestPattern(SOCBurst_SPR166424)\n"));
        }

        {
            //        Frame Timout Loop Test
            ////////////////////////////////////////////////////////////////////////////
            uint32_t maxWords = 20;
            PinML sendPins("P014+P012+P010+P008+P006+P004+P002+P000");
         
            cout << "--------------------------------------"  << endl;
            cout << "  Performing Frame Timeout Error TestPattern(FRMTOBurst_SPR166424) using MSPG & DspSend on DrivePins:" << endl;
            cout << "--------------------------------------"  << endl;
            // Init data on all sites to be zeros
            UnsignedM1D sendData(maxWords, 0);
            SiteIter siteItr = ActiveSites.Begin();
            // Site1, site3 Pass the match on 1st iteration, site 2 didn't match until cycle 18
            sendData[*siteItr][0]  = 0x00000055; ++siteItr;
            sendData[*siteItr][17] = 0x00000055; ++siteItr;
            sendData[*siteItr][0]  = 0x00000055;

            DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_MSPG", "MatchDrivePins", maxWords);
            DIGITAL.LoadSend("MatchDrivePins_MSPG", sendData);
            DIGITAL.StartSend("MatchDrivePins_MSPG");

            DIGITAL.StartPattern(StringS("FRMTOBurst_SPR166424"));
            resultM = DIGITAL.WaitForPatternResult(IsSim() ? TM_PASS : TM_TIMEOUT);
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

            if (RunTime.BreakpointActive("AfterBurst_SPR166424"))
                RunTime.Breakpoint("AfterBurst_SPR166424",
                       StringS("After TestPattern(FRMTOBurst_SPR166424)\n"));
        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    ev_RunTime.Zap(TRUE);
    cout << endl << "End of TEST(SPR166424_Test)" << endl;
}

TEST(SPR181900_JSRPatTest)
{
    if (!(hut_debug_code & ENABLE_SPR181900_TEST) || systemFail) {
        cout << endl << "Skipping TEST(SPR181900_JSRPatTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(SPR181900_JSRPatTest)" << endl;
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatSetup_SPR181900");
    CHECK(setupObjects.Valid());

    // connect
    PinML pins("TPins");
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetTimeout(1.0);
    TMResultM resultM;
    StringS DlogMsg;

    cout << "--------------------------------------"  << endl;
    cout << "  Performing TestPattern(JSRBurst_SPR181900) with JSR pattern" << endl;
    cout << "--------------------------------------"  << endl;

    resultM = DIGITAL.TestPattern(StringS("JSRPat_SPR181900.Pat_Start"), true, TM_PASS);
    CHECK_EQUAL(TM_PASS, resultM);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("SPR181900_JSRPatTest BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    if (RunTime.BreakpointActive("AfterBurst_SPR181900"))
        RunTime.Breakpoint("AfterBurst_SPR181900", StringS("After JSRBurst_SPR181900\n"));
	
    UnsignedM cycleCount, expectedCycleCount =  234; // =  3+226+3+2
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount, expectedCycleCount);
    CHECK(cycleCount == expectedCycleCount);
    if (cycleCount != expectedCycleCount) {
        cout << "Actual cycle count = " << cycleCount;
        cout << ".  Expected = " << expectedCycleCount << endl;
    }

    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
       
    cout << "End of TEST(SPR181900_JSRPatTest)" << endl;
}


// This test verifies that ignore count is turned off when running a pattern
// in a different pattern setup after ingore count was enabled. There was a bug which
// caused ignore count to remain enabled if it was set using one PatternSetup,and
// the different PatternSetup was used to run a pattern with ignmoreCount = 0, then
// a pattern was run from the original PatternSetup with ignoreCount - 0. This would
// cause ignoreCount to be on using the original value instead of 0.
TEST(GXTestIgnoreCount)
{
    if (!(hut_debug_code & ENABLE_IGNORE_COUNT_TEST) || systemFail) {
        cout << endl << "Skipping TEST(GXTestIgnoreCount)" << endl;
        return;
    }
    cout << "Start of TEST(GXTestIgnoreCount)" << endl;
    
    // connect
    PinML pins("TPins");
    {
        const bool enableDlog = true;
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());

        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        TMResultM resultsM;
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("TPins");
        
        cout << "--------------------------------------------" << endl;
        cout << "  Enable Ignore Count 160 cycles for PatternSetup DIGSetup1" << endl;
        cout << "--------------------------------------------" << endl;

        int ignoreCount = 160;
        resultM = DIGITAL.TestPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst IC=160"))
            RunTime.Breakpoint("AfterBurst IC=160", StringS(
                    "After TestPattern(Pat3, IgnoreCount=160)\n"));
    }

    // execute a pattern in another PatternSetup, this used to cause the ignoreCount value
    // for the next test to be set incorrectly
    {
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatternSetupInhibit");
        CHECK(setupObjects.Valid());
        
        PinML pins("AllPins");
        BoolM status;
        UnsignedM cycles;
        int expectCycles;
        
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        
        cout << "-----------------------------------------------" << endl;
        cout << "  Execute Pattern from PatternSetup - PatternSetupInhibit with IngoreCount = 0"   << endl;
        cout << "-----------------------------------------------" << endl;
        
        DIGITAL.ExecutePattern(StringS("Th_Inhibit_01"));
        
    }


    {
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
        CHECK(setupObjects.Valid());
        
        // Test IgnoreCount = 0
        cout << "--------------------------------------------" << endl;
        cout << "  Execute Pat3 with IgnoreCount=0, pattern should FAIL"  << endl;
        cout << "--------------------------------------------" << endl;


        int ignoreCount = 0; // failed from 49,50

        // This pattern should fail with ignnoreCount = 0, it would pass before the fix from SPR185612
        // because the ignoreCount value remained set to 160 from the previous test useing this 
        // PatternSetup
        TMResultM resultM = DIGITAL.TestPattern(StringS("Pat3"), DigitalBurstModes(
                ignoreCount), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, "Fail_Auto", UTL_VOID,
                RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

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
            int32 cycleCount = getTotalCycleCountFunc(pins);
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst IC=0"))
            RunTime.Breakpoint("AfterBurst IC=0", StringS(
                    "After TestPattern(Pat3, IgnoreCount=0)\n"));
        Sites savedSites = ActiveSites;


    }

    ev_RunTime.Zap(TRUE);

    cout << "End of TEST(GXTestIgnoreCount)" << endl;
}

// This test is using different adapterboard, so please place them at the end
TEST(SPR167751_Test)
{
    if (!(hut_debug_code & ENABLE_SPR167751_TEST) || systemFail) {
        cout << endl << "Skipping TEST(SPR167751_Test)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(SPR167751_Test)" << endl;
    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    std::cout << "ActiveAdapterName = " << ActiveAdapterName << std::endl;
    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    int numImas(SYS.GetNumberOfIMAModules());
    std::string adapterBoardName((numImas > 1) ? (isVtap ? "AutoConfig_Mix_Mima_DxV" : "AutoConfig_Mix_Mima") : "AutoConfig_Mix");
    {
        BaseSymbol *symb = TR_FindSymbol(adapterBoardName.c_str());
        if (symb != NULL)
        {
            std::cout << "Select Adapterboard = " << adapterBoardName << std::endl;
            EV_CURTP->SetActiveLoadboard(symb);
        }
        else {
           cout << endl << "Skipping TEST(SPR167751_Test)" << endl;
           return;
        }
    }
    Sites SavedSites = ActiveSites;
    const bool enableDlog = true;
    {
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatSetupSeg12_SPR167751");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid())
        {
           // connect
            PinML pins("First16Pins");
            cout << "ActiveSites: " << ActiveSites << endl;
 
            DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
            TMResultM resultsM;
            DIGITAL.SetTimeout(2);
            TMResultM resultM;
            
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(MSPGBurst_SPR167751) with Jump to MSPG pattern" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern(StringS("MSPGBurst_SPR167751"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }
            if (IsOnTester()) {
                int32 MSPGBurstCycleCount = 317;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == MSPGBurstCycleCount);
                if (cycleCount != MSPGBurstCycleCount) {
                    cout << "Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << MSPGBurstCycleCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstSPR"))
                RunTime.Breakpoint("AfterBurstSPR", StringS(
                        "Break prior setupObjects get destructed\n"));
            DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        }
    }
    if (RunTime.BreakpointActive("AfterBurstSPR"))
            RunTime.Breakpoint("AfterBurstSPR", StringS(
                   "Break after setupObjects get destructed\n"));
    
    {
        ////////////////////////////////////////////////////////////////////////////
        // Scan burst with 3 segments       
        ////////////////////////////////////////////////////////////////////////////
        cout << "setupObject all 3 segments" << endl;
        
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatSetupSeg123_SPR167751");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid())
        {   
            // connect
            PinML pins("First16Pins");
            DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
            DIGITAL.SetTimeout(2);
            TMResultM resultM;
            
            cout << "ActiveSites: " << ActiveSites << endl;
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(ScanBurst_SPR167751)" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern("ScanBurst_SPR167751");
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                               : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }

            if (IsOnTester()) {
                int32 ScanBurst_SPR167751Cycle = 637;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == ScanBurst_SPR167751Cycle);
                if (cycleCount != ScanBurst_SPR167751Cycle) {
                    cout << "Perform ScanBurst (StartPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << ScanBurst_SPR167751Cycle << endl;
                }
            }
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                cout << "Repeat call WaitForPatternResult() should return the same TM_PASS result as previous one." << endl;
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                       : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                               : "TM_NOTEST")))
                            << ".  Expected = TM_PASS" << endl;
                }
            }  

            if (RunTime.BreakpointActive("AfterBurstSPR"))
                RunTime.Breakpoint("AfterBurstSPR", StringS(
                        "Break prior setupObject get destructed\n"));
        
            DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        }
        // Disable other sites so that the frame segment wont get clear for seg 2 and 3 after setupObjects get destructed
        RunTime.SetActiveSites(*(ActiveSites.Begin())); 
    }
    if (RunTime.BreakpointActive("AfterBurstSPR"))
            RunTime.Breakpoint("AfterBurstSPR", StringS(
                   "Break after setupObject get destructed\n"));
    {           
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "PatSetupSeg12_SPR167751");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid())
        {
            // connect
            PinML pins("First16Pins");
            DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
            TMResultM resultsM;
            DIGITAL.SetTimeout(2);
            TMResultM resultM;
            
            cout << "ActiveSites: " << ActiveSites << endl;
            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(MSPGBurst_SPR167751) with Jump to MSPG pattern" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern(StringS("MSPGBurst_SPR167751"));
            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultM == TM_PASS);
            if (resultM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = "
                            << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                                    : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                                            : ((resultM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT"
                                                    : "TM_NOTEST")))
                            << ".  Expected = TM_TIMEOUT" << endl;
                }
            }
            if (IsOnTester()) {
                int32 MSPGBurstCycleCount = 317;
                int32 cycleCount = getTotalCycleCountFunc(pins);
                CHECK(cycleCount == MSPGBurstCycleCount);
                if (cycleCount != MSPGBurstCycleCount) {
                    cout << "Perform burst (TestPattern) cycle count = "
                            << cycleCount;
                    cout << ".  Expected = " << MSPGBurstCycleCount << endl;
                }
            }
            if (RunTime.BreakpointActive("AfterBurstSPR"))
                RunTime.Breakpoint("AfterBurstSPR", StringS(
                        "Break prior setupObject get destructed\n"));
            
            DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
        }
    }
    RunTime.SetActiveSites(SavedSites);
    {
        // Switch back to original adapterboard
        {
            BaseSymbol *symb = TR_FindSymbol((const char *) ActiveAdapterName);
            if (symb != NULL)
            {
                EV_CURTP->SetActiveLoadboard(symb);
            }
        }
    }
    cout << endl << "End of TEST(SPR167751_Test)" << endl;
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
}


