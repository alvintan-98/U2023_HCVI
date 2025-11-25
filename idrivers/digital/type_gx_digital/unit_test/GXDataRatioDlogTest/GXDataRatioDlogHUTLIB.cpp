//////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      GXDRDatalogHUTLIB.cpp
//
// Description:
//      Enginerring unit test for testing GX DataRatio Datalog. Tests DataRatio 
//      > 1 patterns and datalog of them.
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


// *****************************************************************************

// Set the environment variable GXDataRatioDlogTestHUT_DEBUG before executing the test. (e.g., $ setenv GXDataRatioDlogTestHUT_DEBUG 0x1; GXBurstTestEUTLIB.ut)
// BIT_0 = 0x0000000000000001 - To enable ENABLE_SYSTEMCHECK_TEST
// BIT_1 = 0x0000000000000002 - To enable ENABLE_DUMP_INFO
// BIT_2 = 0x0000000000000004 - To enagle ENABLE_DR3_DATALOG_TEST
// BIT_3 = 0x0000000000000008 - To enagle ENABLE_DR8_DATALOG_TEST

namespace {
    bool systemFail = false;
    bool testLastWaitForPatternResult = false;
    uint64_t hut_debug_code = 0;
    const uint64_t ENABLE_SYSTEMCHECK_TEST                                         = 0x0000000000000001ULL;
    const uint64_t ENABLE_DUMP_INFO                                                = 0x0000000000000002ULL;
    const uint64_t ENABLE_DR3_DATALOG_TEST                                         = 0x0000000000000004ULL;
    const uint64_t ENABLE_DR8_DATALOG_TEST                                         = 0x0000000800000008ULL;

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
// This must be the first test so as it can setup the HUT based on operator variable
TEST(GXDRDatalogTestInit)
{
    cout << endl << endl << "Start of TEST(GXDRDatalogTestInit)" << endl;

    hut_debug_code = 0;
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL); // To have all sites start with default passing state
    const char *HUT_DEBUG_STRING = getenv("GXDataRatioDlogTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "GXDataRatioDlogTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            uint64_t HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_SYSTEMCHECK_TEST",                                         ENABLE_SYSTEMCHECK_TEST                                         },
            { "ENABLE_DUMP_INFO",                                                ENABLE_DUMP_INFO                                                },
            { "ENABLE_DR3_DATALOG_TEST",                                         ENABLE_DR3_DATALOG_TEST                                         },
            { "ENABLE_DR8_DATALOG_TEST",                                         ENABLE_DR8_DATALOG_TEST                                         }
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
        std::cout << "GXDataRatioDlogTestHUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
    cout << "End of TEST(GXDRDatalogTestInit)" << endl;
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
        int numRecords = 60;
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

        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                    "After TestPattern(SystemCheckPat)\n"));
    }
    cout << "End of TEST(GXSystemCheckTest)" << endl;
}






TEST(GXDatalogDR3Test)
{
    if ((!(hut_debug_code & ENABLE_DR3_DATALOG_TEST)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXDatalogDR3Test)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXDatalogDR3Test)" << endl;

    bool savedEnhancedChars =  EV_CURTP -> GetEnableEnhancedChars();

    EV_CURTP -> SetEnableEnhancedChars(true);
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("AllPins");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetupDR3");
    CHECK(setupObjects.Valid());
    
    if (setupObjects.Valid()) {
        
        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	
        PatternSetup setup1 = RunTime.GetActivePatternSetup();
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                setup1.SetActivePins(ee_tpins);
            }
        }
        
        // Run the patterns once before clearing pattern memory
        TMResultM results;
        const int maxFails = 10;
        const bool enableDlog = true;
        
        
        results = DIGITAL.TestPattern(StringS("Th0_DR3"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_PASS" << endl;
            }
        }
        
        //            int32 cycleCount = instrMgr->getTotalCycleCount();
        
        // check that datalog results contain one pass record
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        
        cout << "numPatInfoRecs: " << numPatInfoRecs << endl;                                     
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;
        
        // check that datalog pattern results contain one pass record
        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);

        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th0_DR3");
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
                CHECK_EQUAL(3295, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
            }
        }
        
        // check that datalog pin results contain one pass record
        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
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
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0_DR3) pass datalog\n"));
        
        
        
        // test DR3 pattern with failing pins.
        results = DIGITAL.TestPattern(StringS("Th0_DR3_FAIL"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_FAIL);
        if (results != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }
        
        
        // check that datalog results contain two fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 10);
        if (numPatInfoRecs != 10) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;
        
        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);
        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th0_DR3_FAIL");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 10);
            if (patternInfo.NumRecords[*siteItr] != 10) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 10." << endl;
            }
            else {
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][4] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][5] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][6] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][7] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][8] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][9] != UTL_VOID);
                CHECK_EQUAL(patternInfo.Count[*siteItr][0] , 18);
                CHECK_EQUAL(patternInfo.Count[*siteItr][1] , 19);
                CHECK_EQUAL(patternInfo.Count[*siteItr][2] , 23);
                CHECK_EQUAL(patternInfo.Count[*siteItr][3] , 40);
                CHECK_EQUAL(patternInfo.Count[*siteItr][4] , 41);
                CHECK_EQUAL(patternInfo.Count[*siteItr][5] , 42);
                CHECK_EQUAL(patternInfo.Count[*siteItr][6] , 52);
                CHECK_EQUAL(patternInfo.Count[*siteItr][7] , 53);
                CHECK_EQUAL(patternInfo.Count[*siteItr][8] , 54);
                CHECK_EQUAL(patternInfo.Count[*siteItr][9] , 64);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][0] , 5);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][1] , 6);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][2] , 7);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][3] , 13);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][4] , 13);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][5] , 13);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][6] , 17);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][7] , 17);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][8] , 17);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][9] , 21);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][2] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][3] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][4] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][5] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][6] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][7] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][8] == "DIGPatDR3Fail");
                CHECK(patternInfo.SourceFile[*siteItr][9] == "DIGPatDR3Fail");
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][0] , 24);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][1] , 27);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][2] , 30);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][3] , 38);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][4] , 38);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][5] , 38);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][6] , 44);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][7] , 44);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][8] , 44);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][9] , 50);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][4] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][5] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][6] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][7] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][8] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][9] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][4] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][5] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][6] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][7] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][8] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][9] == -1);
            }
        }
        
        // check that datalog pin results contain two fail records
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 10);
            if (patternPinInfo.NumRecords[*siteItr] != 10) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 10." << endl;
            }
            else {
                
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][2] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][3] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][4] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][5] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][6] == 2);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][7] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][8] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][9] == 3);
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][0] , "...H............................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][1] , ".....L..........................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][2] , ".....H..........................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][3] , ".............H..................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][4] , ".............H..................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][5] , ".............H..................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][6] , ".......................L...................L....................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][7] , "...........................................L....................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][8] , ".......................H........................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][9] , ".L.........L...........L........................................");
            }
        }
    }
    EV_CURTP -> SetEnableEnhancedChars(savedEnhancedChars);
    cout << "End of TEST(GXDatalogDR3Test)" << endl << endl;
}



TEST(GXDatalogDR8Test)
{
    if ((!(hut_debug_code & ENABLE_DR8_DATALOG_TEST)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXDatalogDR8Test)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXDatalogDR8Test)" << endl;

    bool savedEnhancedChars =  EV_CURTP -> GetEnableEnhancedChars();

    EV_CURTP -> SetEnableEnhancedChars(true);
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("AllPins");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetupDR8");
    CHECK(setupObjects.Valid());
    
    if (setupObjects.Valid()) {
        
        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	
        PatternSetup setup1 = RunTime.GetActivePatternSetup();
        OpVar OpVar = OpVar::Find("TPins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if (expr.GetType() == SV_PIN) {
                PinML ee_tpins = expr.GetPinValue();
                setup1.SetActivePins(ee_tpins);
            }
        }
        
        // Run the patterns once before clearing pattern memory
        TMResultM results;
        const int maxFails = 20;
        const bool enableDlog = true;
        
        
        results = DIGITAL.TestPattern(StringS("Th0_DR8"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_PASS" << endl;
            }
        }
        
        //            int32 cycleCount = instrMgr->getTotalCycleCount();
        
        // check that datalog results contain one pass record
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        
        cout << "numPatInfoRecs: " << numPatInfoRecs << endl;                                     
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;
        
        // check that datalog pattern results contain one pass record
        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th0_DR8");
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
                CHECK_EQUAL(1258, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
            }
        }
        
        // check that datalog pin results contain one pass record
        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternPinInfo(patternPinInfo);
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
        if (RunTime.BreakpointActive("AfterBurstDR8"))
            RunTime.Breakpoint("AfterBurstDR8", StringS("After TestPattern(Th0_DR8) pass datalog\n"));
        
        
        
        // test DR8 pattern with failing pins.
        results = DIGITAL.TestPattern(StringS("Th0_DR8_FAIL"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_FAIL);
        if (results != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }
        

        if (RunTime.BreakpointActive("AfterBurstDR8"))
            RunTime.Breakpoint("AfterBurstDR8", StringS("After TestPattern(Th0_DR8) fail datalog\n"));
        
        // check that datalog results contain two fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 16);
        if (numPatInfoRecs != 16) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 16" << endl;
        
        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);
        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th0_DR8_FAIL");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 16);
            if (patternInfo.NumRecords[*siteItr] != 16) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 16." << endl;
            }
            else {
                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][2] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][3] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][4] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][5] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][6] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][7] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][8] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][9] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][10] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][11] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][12] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][13] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][14] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][15] != UTL_VOID);
                CHECK_EQUAL(patternInfo.Count[*siteItr][0] , 25);
                CHECK_EQUAL(patternInfo.Count[*siteItr][1] , 26);
                CHECK_EQUAL(patternInfo.Count[*siteItr][2] , 27);
                CHECK_EQUAL(patternInfo.Count[*siteItr][3] , 28);
                CHECK_EQUAL(patternInfo.Count[*siteItr][4] , 29);
                CHECK_EQUAL(patternInfo.Count[*siteItr][5] , 30);
                CHECK_EQUAL(patternInfo.Count[*siteItr][6] , 31);
                CHECK_EQUAL(patternInfo.Count[*siteItr][7] , 32);
                CHECK_EQUAL(patternInfo.Count[*siteItr][8] , 73);
                CHECK_EQUAL(patternInfo.Count[*siteItr][9] , 80);
                CHECK_EQUAL(patternInfo.Count[*siteItr][10] , 82);
                CHECK_EQUAL(patternInfo.Count[*siteItr][11] , 87);
                CHECK_EQUAL(patternInfo.Count[*siteItr][12] , 91);
                CHECK_EQUAL(patternInfo.Count[*siteItr][13] , 94);
                CHECK_EQUAL(patternInfo.Count[*siteItr][14] , 100);
                CHECK_EQUAL(patternInfo.Count[*siteItr][15] , 101);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][0] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][1] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][2] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][3] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][4] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][5] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][6] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][7] , 3);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][8] , 9);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][9] , 9);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][10] , 10);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][11] , 10);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][12] , 11);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][13] , 11);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][14] , 12);
                CHECK_EQUAL(patternInfo.VecOffset[*siteItr][15] , 12);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][2] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][3] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][4] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][5] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][6] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][7] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][8] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][9] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][10] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][11] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][12] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][13] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][14] == "DIGPatDR8Fail");
                CHECK(patternInfo.SourceFile[*siteItr][15] == "DIGPatDR8Fail");
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][0] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][1] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][2] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][3] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][4] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][5] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][6] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][7] , 22);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][8] , 30);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][9] , 30);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][10] , 32);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][11] , 32);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][12] , 34);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][13] , 34);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][14] , 36);
                CHECK_EQUAL(patternInfo.SourceLine[*siteItr][15] , 36);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][2] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][3] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][4] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][5] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][6] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][7] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][8] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][9] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][10] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][11] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][12] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][13] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][14] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][15] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][2] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][3] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][4] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][5] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][6] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][7] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][8] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][9] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][10] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][11] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][12] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][13] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][14] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][15] == -1);
            }
        }
        
        // check that datalog pin results contain two fail records
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 16);
            if (patternPinInfo.NumRecords[*siteItr] != 16) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 10." << endl;
            }
            else {
                
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 4);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 3);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][2] == 2);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][3] == 2);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][4] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][5] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][6] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][7] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][8] == 3);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][9] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][10] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][11] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][12] == 1);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][13] == 2);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][14] == 2);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][15] == 1);
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][0] , ".H.....H.....H...H..............................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][1] , ".H.....H.....H..................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][2] , ".H.....L........................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][3] , ".H.....H........................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][4] , ".H..............................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][5] , ".L..............................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][6] , ".H..............................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][7] , ".H..............................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][8] , ".....H.....H.H..................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][9] , "...........L....................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][10] , ".....H..........................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][11] , "...........H....................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][12] , ".....H..........................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][13] , "...........H.H..................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][14] , ".....L.....H....................................................");
                CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][15] , "...........H....................................................");
            }
        }
    }
    EV_CURTP -> SetEnableEnhancedChars(savedEnhancedChars);
    cout << "End of TEST(GXDatalogDR8Test)" << endl << endl;
}
