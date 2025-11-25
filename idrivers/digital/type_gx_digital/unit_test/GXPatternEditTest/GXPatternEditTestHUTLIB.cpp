//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      GXPatternEditTestHUTLIB.cpp
//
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
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include <unit_test/LtxUtso.h>

#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"
#include "TIPattern.hxx"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

#define TEST_BURST                        1

// *****************************************************************************

namespace {
    bool systemFail = false;
    // Set the environment variable GXPatternEditTestHUT_DEBUG before executing the test. (e.g., $ setenv GXPatternEditTestHUT_DEBUG 0x1; GXPatternEditTestLIB.ut)
    unsigned int hut_debug_code = 0;
    const int32 Pat0CycleCount = 160;
    const int32 ScanPat0CycleCount = 552;
    const int32 ENABLE_GXSystemCheckTest             = 0x00000001;
    const int32 ENABLE_GXPatternVectorDataEdit       = 0x00000002;
    const int32 ENABLE_GXPatternMicroInstructionEdit = 0x00000004;
    const int32 ENABLE_GXPatternInsertDeleteVector   = 0x00000008;
    const int32 ENABLE_WFTRefChange                  = 0x00000010;
    const int32 ENABLE_GXAddLoop                     = 0x00000020;
    const int32 ENABLE_GXPatternScanVectorDataEdit   = 0x00000040;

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

bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
   bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

void Breakpoint(const char* BPName, unsigned int hut_debug)
{
   if (hut_debug_code & hut_debug)
      EV_BreakPoint(BPName);
   else
      Breakpoint(BPName);
}

// ---------------------------------------------------------------------------
// *****************************************************************************

bool SetupEntryObject(const char *Name)
{
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL) {
        switch (symb -> GetType()) {
            case EV_PAT_SETUP: {
                EVO_PatSetup *setup = (EVO_PatSetup *)symb;
                // Per Niraj:::ev_RunTime. SetLastPatSetup(setup, true);
                boolean stat = symb -> Execute();
                // TODO .. temp code until we decide who will SetActivePins
                PatternSetup setup1 = RunTime.GetActivePatternSetup();
                setup1.SetActivePins("TPins");
                setup -> LoadTiming();
                // ev_RunTime.RegisterPatSetup(setup);
                ret = true;
                OpVar OpVar = OpVar::Find("TPins");
                if (OpVar.Valid()) {
                    const Expression expr = OpVar.GetContent();
                    if (expr.GetType() == SV_PIN) {
                        PinML ee_tpins = expr.GetPinValue();
                        setup1.SetActivePins(ee_tpins);
                    }
                }
            }
            break;
            case EV_THREAD:
            break;
            case EV_SPEC:
            break;
            case EV_MASK:
                ((EVO_Mask *) symb) -> Setup();
                ret = true;
            break;
            case EV_LEVELS:
                symb -> Execute();
                ret = true;
            break;
            case EV_NEW_FLOW:
                ((EVO_Flow *)symb) -> ExecPrep();
                ret = true;
                cout << "SetupEntryObject " << Name << " type = EV_FLOW ret = " << ret << endl;
            break;
            case EV_FLOWNODE:
                ev_RunTime.RegisterFlowNode((EVO_FlowNode *) symb);
                ((EVO_FlowNode *) symb) -> ExecSpec();
                ret = true;
            break;
        }
    }
    if (ret == false) cout << "Failed to exec object " << Name << endl;
    return ret;
}

int32 getTotalCycleCount(const PinML& pins)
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
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// ***************************************************************************** *************************


//----------------------------------------------------------------------------
TEST(GXPatternEditTestInit)
{
    // This must be the second test
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("GXPatternEditTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "GXPatternEditTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING
                  << " - hut_debug_code = " << hut_debug_code << " (0x"
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_GXSystemCheckTest",             ENABLE_GXSystemCheckTest             },
            { "ENABLE_GXPatternVectorDataEdit",       ENABLE_GXPatternVectorDataEdit       },
            { "ENABLE_GXPatternMicroInstructionEdit", ENABLE_GXPatternMicroInstructionEdit },
            { "ENABLE_GXPatternInsertDeleteVector",   ENABLE_GXPatternInsertDeleteVector   },
            { "ENABLE_WFTRefChange",                  ENABLE_WFTRefChange                  },
            { "ENABLE_GXAddLoop",                     ENABLE_GXAddLoop                     },
            { "ENABLE_GXPatternScanVectorDataEdit",   ENABLE_GXPatternScanVectorDataEdit   }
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
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }

    if( IsEUT() )
        CHECK(SetupEntryObject("FlowBurst_OnStart_0_0__0"));
}

//
// The vectorData can contain spaces. This function skips over spaces to
// find the correct data.
int GetAliasCharIndex (string vectorData, int pinIndex, int cycle, int dataRatio)
{
    int dataIndex = pinIndex * dataRatio + (cycle-1) % dataRatio;
    for (int idx = 0, nonSpaceIndex = 0; idx < vectorData.size(); idx++) {
        if ( (dataIndex == nonSpaceIndex) && (vectorData[idx] != ' ') )
            return idx;
        nonSpaceIndex += (vectorData[idx] == ' ') ? 0 : 1;
    }
    return -1;
}


// Get the cycle and first failing pin from the CycleData
static void GetCaptureFailPin (DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode, int failIndex, int &cycle, int &pin)
{
    cycle = -1;
    pin = -1;
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    SiteIter siteItr = ActiveSites.Begin();             // we are only looking at one site

    unsigned cycleCnt = CycleData.CycleCount[*siteItr];
    unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

    cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][failIndex] : failIndex + 1;

    int sigCnt = 0;
    for (int pinIdx = 0; pinIdx < nPins; pinIdx++) {
        unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? failIndex : pinIdx;
        unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pinIdx : failIndex;
        unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
        unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
        if (CycleData.Data[*siteItr][word] & bit) {
            pin = pinIdx;
        }
    }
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

// ---------------------------------------------------------------------------

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    if (!(hut_debug_code & ENABLE_GXSystemCheckTest)) {
        cout << "Skipping TEST(GXSystemCheckTest)" << endl << endl;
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

TEST(GXPatternVectorDataEdit)
{
    if ((!(hut_debug_code & ENABLE_GXPatternVectorDataEdit)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXPatternVectorDataEdit)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXPatternVectorDataEdit)" << endl;

    int domainId = 0;
    int dataRatio = 1; //only data ratio 1 for now

    map<char,char> flipAliasMap;
    flipAliasMap['0'] = '1';
    flipAliasMap['1'] = '0';
    flipAliasMap['L'] = 'H';
    flipAliasMap['H'] = 'L';


    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    SetupEntryObject("FlowBurst_OnStart_0_0__0");
    SetupEntryObject("MaskTiming");
    SetupEntryObject("diag_levels");
    SetupEntryObject("DIGSetup");

    PinML pins("AllPins");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if ( !tipat_ptr )
        return;
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    CHECK(patternLV);
    if ( !patternLV )
        return;
    EV_HeaderId headerId = patternLV->GetDefaultHeaderId();
    EVO_SignalHeader *header = headerId.GetHeader ();
    CHECK(header);
    if ( !header )
        return;
    //
    // Get the pin list from the signal header. We need a list of pins in that order
    PinML patternPins = UTL_GetPinMLFromPgid(header->GetSignalPins());
    CHECK(patternPins.Valid());
    // patternPins defined as
    //__PinGroup InPins1 {
        //    __Group = __Expression { __String = "P000+P002+P004+P006+P008+P010+P012+P014+P016+P018+P020+P022"; }
    //}
    //__PinGroup OutPins1 {
        //    __Group = __Expression { __String = "P001+P003+P005+P007+P009+P011+P013+P015+P017+P019+P021+P023"; }
    //}
    //__PinGroup InPins2 {
        //    __Group = __Expression { __String = "P024+P026+P028+P030+P032+P034+P036+P038+P040+P042+P044+P046"; }
    //}
    //__PinGroup OutPins2 {
        //    __Group = __Expression { __String = "P025+P027+P029+P031+P033+P035+P037+P039+P041+P043+P045+P047"; }
    //}
    //__PinGroup BidPins {
        //    __Group = __Expression { __String = "P048+P050+P052+P054+P056+P058+P049+P051+P053+P055+P057+P059"; }
    //}
    //__PinGroup Clks {
        //    __Group = __Expression { __String = "P060+P061+P062+P063"; }
    //}
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int cycles = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, cycles);

    if ( RunTime.BreakpointActive("AfterTestPattern") )
        RunTime.Breakpoint("AfterTestPattern", StringS("After TestPattern(Pat0)\n"));

    PinML logPins("P000+P002+P004+P006+P008+P010+P012+P014+P001+P003+P005+P007+P009+P011+P013+P015");
    //
    // Loop over pins, it would take too long to check every one, just do every
    // 7th one.
    for ( int logPinIndex = 0; logPinIndex < logPins.GetNumPins(); logPinIndex++ ) {
        unsigned int failPin = logPinIndex;
        // Skip null pins
        if ( logPinIndex >=8 )
            failPin = failPin + 4;

        // Loop over cycles, it would take too long to modify every one, so
        // just try every 7th one. failCycle is referenced to 1.
        // We are starting on the 2nd cycle because this pattern has some of the
        // compares masked in the first cycle.
        for ( int failCycle = 2; failCycle < cycles; failCycle += 7 ) {
            string originalAliasData;
            // Get the vector data for this cycle
            int vectorOffset = (failCycle-1)/dataRatio;
            CHECK(patternLV->GetVectorAliases(vectorOffset, originalAliasData));
            string newAliasData = originalAliasData;
            // Flip vector data
            int aliasOffset = GetAliasCharIndex (originalAliasData, failPin, failCycle, dataRatio);
            char aliasChar = originalAliasData[aliasOffset];
            //
            // only do the test for aliases in the map (0, 1, L, H)
            if (flipAliasMap.count(aliasChar) == 0)
                continue;
            //
            // Change 0->1 1->0 L->H H->L, This should cause a failure on this cycle/pin
            char newAliasChar = flipAliasMap[aliasChar];
            newAliasData[aliasOffset] = newAliasChar;
            //
            // Set the changed alias data into the pattern
            CHECK(patternLV->SetVectorAliases(vectorOffset, newAliasData));
            //
            // Use capture fails to verify that the pin/cycle that we modified is now
            // failing. Before the pattern executes, this will do a PWT Resolve and reload the pattern.
            DigitalPackedFailsStruct cycleData;
            cycleData = DIGITAL.CaptureFailCycles(logPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, cycles);
            if ( !IsSim() ) {
                //
                // There should be 1 failure
                CHECK_EQUAL(1, cycleData.CycleCount);
                if ( cycleData.CycleCount == 0 ) {
                    continue;
                }

                int cycle = -1, pin = -1;
                GetCaptureFailPin (cycleData, logPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
                CHECK_EQUAL(failCycle, cycle);
                if ( (aliasChar == 'H') || (aliasChar == 'L') ) {
                    CHECK_EQUAL (logPinIndex, pin);
                    if (logPinIndex != pin) {
                        // We got a fail, so call this function to give a little more info
                        cout << "Expected failure on cycle=" << failCycle << " Pin=" << logPins[logPinIndex].GetText() << endl;
                        DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                    }
                }
            }
            //
            // restore original vector data and check for pass
            CHECK(patternLV->SetVectorAliases(vectorOffset, originalAliasData));
            CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
            cycles = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
            CHECK_EQUAL (Pat0CycleCount, cycles);
        }
    }

    cout << "End of TEST(GXPatternVectorDataEdit)" << endl << endl;
}

// ---------------------------------------------------------------------------

//
// This test adds some RPT micro instructions to the vector and verifies that the cycle count
// changes appropriately
TEST(GXPatternMicroInstructionEdit)
{
    if ((!(hut_debug_code & ENABLE_GXPatternMicroInstructionEdit)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXPatternMicroInstructionEdit)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXPatternMicroInstructionEdit)" << endl;

    int domainId = 0;
    int dataRatio = 1;

    CHECK(SetupEntryObject("DIGSetup"));
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if ( !tipat_ptr )
        return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
    //
    // Modify each of the vectors to Repeat 10
    int numVectors = originalCycleCount / dataRatio;
    for (int rptVector = 0; rptVector < numVectors; rptVector+=3)
    {
        CHECK_EQUAL (true, patternLV->SetMicroInstruction(rptVector, "RPT 10")); // repeat 10x, adding 9xdataRatio cycles
        int updatedCycleCount = originalCycleCount + (9 * dataRatio);
        CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        int cycles = IsSim() ? updatedCycleCount : getTotalCycleCount(patternPins);
        CHECK_EQUAL (updatedCycleCount, cycles);
        CHECK_EQUAL (true, patternLV->SetMicroInstruction(rptVector, ""));
        CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
        cycles = IsSim() ? originalCycleCount : getTotalCycleCount(patternPins);
        CHECK_EQUAL (originalCycleCount, cycles);
    }

    cout << "End of TEST(GXPatternMicroInstructionEdit)" << endl << endl;
}

// ---------------------------------------------------------------------------

TEST(GXPatternInsertDeleteVector)
{
    if ((!(hut_debug_code & ENABLE_GXPatternInsertDeleteVector)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXPatternInsertDeleteVector)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXPatternInsertDeleteVector)" << endl;

    int domainId = 0;
    int dataRatio = 1;

    CHECK(SetupEntryObject("DIGSetup"));
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if ( !tipat_ptr)
        return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);

    //
    // Insert a new (failing) vector
    int vectorOffset = 3, failPin = 13, failCycle = vectorOffset * dataRatio + 1;
    int skipPinOffset = 4;
    string vectorData;
    CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
    int aliasOffset = GetAliasCharIndex (vectorData, failPin, failCycle, dataRatio); // find the right character to modify
    char aliasChar = vectorData[aliasOffset];
    CHECK_EQUAL ('L', vectorData[aliasOffset]);                                      // should be an L
    vectorData[aliasOffset] = 'H';                                                   // modify it to make a failure
    CHECK_EQUAL(0, patternLV->InsertVector (vectorOffset));                          // insert a new vector
    CHECK(patternLV->SetVectorAliases(vectorOffset, vectorData));                    // set the failing alias info
    CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T0")); // set the waveform table
    CHECK(SetupEntryObject("DIGSetup"));
    CHECK_EQUAL (TM_FAIL, DIGITAL.TestPattern(patternName.c_str(), true, TM_FAIL));
    Breakpoint("AfterInsert");

    PinML logPins("P000+P002+P004+P006+P008+P010+P012+P014+P001+P003+P005+P007+P009+P011+P013+P015");
    //
    // Run the capture fails driver to verify the expected failure
    DigitalPackedFailsStruct cycleData;
    cycleData = DIGITAL.CaptureFailCycles(logPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, originalCycleCount+1);
    // verify the extra cycles from the inserted vector
    int updatedCycleCount = IsSim() ? (Pat0CycleCount+dataRatio) : getTotalCycleCount(logPins);
//    int updatedCycleCount = IsSim() ? (Pat0CycleCount+dataRatio) : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount+dataRatio, updatedCycleCount);
    if ( !IsSim() ) {
        //
        // There should be 1 failure
        CHECK_EQUAL(1, cycleData.CycleCount);

        int cycle = -1, pin = -1;
        GetCaptureFailPin(cycleData, logPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
        CHECK_EQUAL(failCycle, cycle);
        if ( aliasChar == 'H' || aliasChar == 'L' ) {
            CHECK_EQUAL(failPin-skipPinOffset, pin);
            if ( (failPin-skipPinOffset) != pin ) {
                // We got a fail, so call this function to give a little more info
                cout << "Expected failure on cycle=" << failCycle << " Pin=" << patternPins[failPin-skipPinOffset].GetText() << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            }
        }
    }
    //
    // Delete the inserted vector
    CHECK_EQUAL (0, patternLV->DeleteVector(vectorOffset));
    //
    // Verify passing execution
    //
    // Check for initial pass
    CHECK(SetupEntryObject("DIGSetup"));
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterDelete");

    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);

    cout << "End of TEST(GXPatternInsertDeleteVector)" << endl << endl;
}

// ---------------------------------------------------------------------------

// TODO: need to update the following comments when working on this test
// This test has dubious value on MPT. You can't really have more than one waveform table, so
// the value of switching them is limited. My original plan for this test was to switch every
// WFTRef in the pattern to one that fails and verify the failure. However, the default vector
// is still using the original WFTRef and that causes the waveform compiler to fail. I cannot
// modify the default vector currently because the API to do that is not working. I can resume
// this effort when Gary fixes it.
//
TEST (WFTRefChange)
{
    if ((!(hut_debug_code & ENABLE_WFTRefChange)) || (systemFail)) {
        cout << endl << "Skipping TEST(WFTRefChange)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(WFTRefChange)" << endl;

    int domainId = 0;
    int dataRatio = 1;

    CHECK(SetupEntryObject("DIGSetup"));
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if (!tipat_ptr) return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterWFTTest1");
    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
    //
    // Modify WFTRef (to one that fails)
    // need the change the default vector as well to completely get rid of the original WFTRef
    const char *defVec = patternLV->GetDefaultVectorString();
    CHECK_EQUAL (0, patternLV->SetDefaultVector (defVec, "T1", "__DFSEG____Pat0_PinList__sh"));
    for (int vectorOffset = 0; vectorOffset < 8; vectorOffset++)
    {
        string vectorData;
        CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
        CHECK_EQUAL(0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T1"));
    }

    CHECK(SetupEntryObject("DIGSetup"));
    CHECK_EQUAL (TM_FAIL, DIGITAL.TestPattern(patternName.c_str(), true, TM_FAIL));
    Breakpoint("AfterWFTTest2");

    // Change the WFTRef back and verify pass
    CHECK_EQUAL (0, patternLV->SetDefaultVector (defVec, "T1", "__DFSEG____Pat0_PinList__sh"));
    for (int vectorOffset = 0; vectorOffset < 8; vectorOffset++)
    {
        string vectorData;
        CHECK(patternLV->GetVectorAliases(vectorOffset, vectorData));                    // copy some vector data
        CHECK_EQUAL (0, patternLV->ChangeWaveformRef(vectorOffset, vectorData.c_str(), "T0", true));
    }
    CHECK(SetupEntryObject("DIGSetup"));
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterWFTTest3");

    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);

    cout << "End of TEST(WFTRefChange)" << endl << endl;
}

// ---------------------------------------------------------------------------

// Some more complex uinstruction changes
TEST(GXAddLoop)
{
    if ((!(hut_debug_code & ENABLE_GXAddLoop)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXAddLoop)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXAddLoop)" << endl;

    int domainId = 0;
    int dataRatio = 1;

    CHECK(SetupEntryObject("DIGSetup"));
    string patternName("Pat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if ( !tipat_ptr )
        return;
    PinML patternPins = tipat_ptr->GetPatternPins();
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    //
    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest1");


    int originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);
    //
    // Add a label
    CHECK_EQUAL(0, patternLV->AddLabel(4, "LabelA"));
    // Add a jump
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(2, "JMP LabelA"));

    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest2");


    originalCycleCount = IsSim() ? (Pat0CycleCount-dataRatio) : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount-dataRatio, originalCycleCount);
    //
    // This should be the same as the last one, since we are skipping vector 3
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(10, "RPT 10"));

    // TODO: need further investigation
    // Remove the jump: works when running from optool, but not work when running from command line.
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(2, ""));

    //
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest3");


    originalCycleCount = IsSim() ? (Pat0CycleCount+9*dataRatio) : getTotalCycleCount(patternPins);
    // fail if running from command line which is one cycle less than expected.
    // works fine if running from optool
    CHECK_EQUAL (Pat0CycleCount+9*dataRatio, originalCycleCount);

    //
    // Remove the RPT
    CHECK_EQUAL(true, patternLV->SetMicroInstruction(10, ""));
    //
    // Remove the label
    CHECK_EQUAL(0, patternLV->RemoveLabel("LabelA"));
    //
    // Run the pattern and check to expected cycle count change
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    Breakpoint("AfterTest4");

    originalCycleCount = IsSim() ? Pat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (Pat0CycleCount, originalCycleCount);

    cout << "End of TEST(GXAddLoop)" << endl << endl;
}

// ---------------------------------------------------------------------------

struct scanData {
    int initialCount;
    int vecOffset;
};


TEST(GXPatternScanVectorDataEdit)
{
    if ((!(hut_debug_code & ENABLE_GXPatternScanVectorDataEdit)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXPatternScanVectorDataEdit)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXPatternScanVectorDataEdit)" << endl;

    int domainId = 0;
    int dataRatio = 1; //only data ratio 1 for now

    map<char,char> flipAliasMap;
    flipAliasMap['0'] = '1';
    flipAliasMap['1'] = '0';
    flipAliasMap['L'] = 'H';
    flipAliasMap['H'] = 'L';


    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    SetupEntryObject("FlowBurst_OnStart_0_0__0");
    SetupEntryObject("MaskTiming");
    SetupEntryObject("diag_levels");
    SetupEntryObject("DIGSetup");

    PinML pins("AllPins");

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    string patternName("ScanPat0");
    EVO_TIPattern *tipat_ptr = (EVO_TIPattern*)TR_FindSymbol(patternName.c_str(), EV_TI_PATTERN);
    CHECK(tipat_ptr);
    if ( !tipat_ptr )
        return;
    PatternLV *patternLV = tipat_ptr->GetGenericPatternLV(domainId);
    CHECK(patternLV);
    if ( !patternLV )
        return;
    EV_HeaderId headerId = patternLV->GetDefaultHeaderId();
    EVO_SignalHeader *header = headerId.GetHeader ();
    CHECK(header);
    if ( !header )
        return;
    //
    // Get the pin list from the signal header. We need a list of pins in that order
    PinML patternPins = UTL_GetPinMLFromPgid(header->GetSignalPins());
    CHECK(patternPins.Valid());

    // Check for initial pass
    CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
    int cycles = IsSim() ? ScanPat0CycleCount : getTotalCycleCount(patternPins);
    CHECK_EQUAL (ScanPat0CycleCount, cycles);

    if ( RunTime.BreakpointActive("AfterTestScanPattern") )
        RunTime.Breakpoint("AfterTestScanPattern", StringS("After TestPattern(ScanPat0)\n"));

    PinML logPins("P002+P003");
    // Modify data on each of the scan vectors in the pattern and verify the pattern fails
    // on the correct cycle.  Loop through scan vectors first, then modify ScanIn to fail,
    // ScanOut to pass, and revert to orignal value for each of n cycles on a scan vector
    // modify data every 11 cycles on the scan vector.

    std::vector<scanData> scanVecInfo =    { {  9, 8 }, {145, 17 }, {281, 26 },  {417, 35 }};
    std::vector<scanData>::iterator vIter;

    int scan_vec_cycle_offset = 0;
    for (vIter = scanVecInfo.begin(); vIter != scanVecInfo.end(); vIter++) {
        int vectorOffset = vIter->vecOffset;
        std::string originalAliasData;

        CHECK(patternLV->GetVectorAliases(vectorOffset, originalAliasData));
        CHECK(originalAliasData.empty() == false);
        std::string newAliasData = originalAliasData;

        for (int scan_offset = 0; scan_offset < 128; scan_offset += 11) {

            // flip the input pin, expect fail
            int aliasOffset = scan_offset + scan_vec_cycle_offset;
            char aliasChar = originalAliasData[aliasOffset];

            // only do the test for aliases in the map (0, 1, L, H)
            CHECK (flipAliasMap.count(aliasChar) != 0);
            //
            // Change 0->1 1->0 L->H H->L, This should cause a failure on this cycle/pin
            char newAliasChar = flipAliasMap[aliasChar];
            newAliasData[aliasOffset] = newAliasChar;

            // Set the changed alias data into the pattern
            CHECK(patternLV->SetVectorAliases(vectorOffset, newAliasData));

            // Use capture fails to verify that the pin/cycle that we modified is now
            // failing. Before the pattern executes, this will do a PWT Resolve and reload the pattern.
            DigitalPackedFailsStruct cycleData;
            cycleData = DIGITAL.CaptureFailCycles(logPins, patternName.c_str(), 1, DIGITAL_PACK_BY_PINS, 1, cycles);
            if ( !IsSim() ) {
                //
                // There should be 1 failure
                CHECK_EQUAL(1, cycleData.CycleCount);
                if ( cycleData.CycleCount == 0 ) {
                    continue;
                }

                int cycle = -1, pin = -1;
                int failCycle = vIter->initialCount+ scan_offset + scan_vec_cycle_offset;
                GetCaptureFailPin (cycleData, logPins, DIGITAL_PACK_BY_PINS, 0, cycle, pin);
                CHECK_EQUAL(failCycle, cycle);
                if ( (aliasChar == 'H') || (aliasChar == 'L') ) {
                    CHECK_EQUAL (1,  pin);
                    if (pin != 1 ) {
                        // We got a fail, so call this function to give a little more info
                        cout << "Expected failure on cycle=" << failCycle << " Pin=" << logPins[1].GetText() << endl;
                        DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                    }
                }
            }


            // flip the output pin expect pass
            aliasOffset = scan_offset + scan_vec_cycle_offset +129;
            aliasChar = originalAliasData[aliasOffset];

            // only do the test for aliases in the map (0, 1, L, H)
            CHECK (flipAliasMap.count(aliasChar) != 0);
            //
            // Change 0->1 1->0 L->H H->L, This should cause a failure on this cycle/pin
            newAliasChar = flipAliasMap[aliasChar];
            newAliasData[aliasOffset] = newAliasChar;

            // Set the changed alias data into the pattern
            CHECK(patternLV->SetVectorAliases(vectorOffset, newAliasData));
            CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
            cycles = IsSim() ? ScanPat0CycleCount : getTotalCycleCount(patternPins);
            CHECK_EQUAL (ScanPat0CycleCount, cycles);


            // revert to original expect pass
            CHECK(patternLV->SetVectorAliases(vectorOffset, originalAliasData));
            CHECK_EQUAL (TM_PASS, DIGITAL.TestPattern(patternName.c_str(), true, TM_PASS));
            cycles = IsSim() ? ScanPat0CycleCount : getTotalCycleCount(patternPins);
            CHECK_EQUAL (ScanPat0CycleCount, cycles);
        }

        scan_vec_cycle_offset++;
    }

    cout << "End of TEST(GXPatternScanVectorDataEdit)" << endl << endl;
}

// ---------------------------------------------------------------------------
