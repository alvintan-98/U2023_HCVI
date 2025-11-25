////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      SharedGX1D96MixDigitalTestLIB.cpp
//
// Description:
//      Hardware unit test for testing mixed digital GX1 and D96 operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <API/DPS16.h>
#include <CInstrumentManager.h>

#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"

// Set the environment variable SharedDatalogTestHUT_DEBUG before executing the test. (e.g., $ setenv SharedDatalogTestHUT_DEBUG 0x1; SharedDatalogTestHUT.ut)
// BIT_16 = 0x00010000 - To enable DUMP_DATALOG_STRUCTS
// BIT_17 = 0x00020000 - To enable DUMP_CAPTURE_STRUCTS
// BIT_18 = 0x00040000 - To enable DUMP_UNISON_STRUCTS

// ---------------------------------------------------------------------------

namespace {
    unsigned int DUMP_DATALOG_STRUCTS = 0x00010000;
    unsigned int DUMP_CAPTURE_STRUCTS = 0x00020000;
    unsigned int DUMP_UNISON_STRUCTS  = 0x00040000;

    unsigned int RUN_D96              = 0x00000001;
    unsigned int RUN_GX1              = 0x00000002;
    unsigned int RUN_Mix              = 0x00000004;
    unsigned int RUN_Trig             = 0x00000008;
    unsigned int RUN_Skip             = 0x00000010;
    unsigned int ENABLE_SYSTEM_CHECK  = 0x00000020;

    const int32 PatternD96_Fail_NumFailCycleCount = 5;
    const int32 PatternGX1_Fail_NumFailCycleCount = 13; 
    const int32 PatternMix_Fail_NumFailCycleCount = 7; //  (19,28,36,43,51,60,67)
    const int32 PatternMix_GX1_Fail_NumFailCycleCount = 4;
    const int32 PatternMix_D96_Fail_NumFailCycleCount = 2;
    const IntS  MaxFails = 20;

    unsigned int hut_debug_code = 0;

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

/////////////////////////////////////////////////////////////////////////////////////////
static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------

class TestGroupSegmentContext {
public:
    TestGroupSegmentContext(const char* flownode_name);
    ~TestGroupSegmentContext();
private:
    EVO_FlowNode* flow_node_ptr;
    EVO_Test *test_ptr;
};

TestGroupSegmentContext::TestGroupSegmentContext(const char* flownode_name) :
    flow_node_ptr(NULL), test_ptr(NULL)
{
    BaseSymbol *symb1 = TR_FindSymbol(flownode_name);
    bool ret = false;
    if ((symb1 != NULL) && (symb1->GetType() == EV_FLOWNODE)) {
        flow_node_ptr = (EVO_FlowNode *)symb1;
        BaseSymbol *symb2 = flow_node_ptr->GetExecuteObj();
        if (symb2 != NULL) {
            switch (symb2->GetType()) {
                case EV_CTEST:
                case EV_ETEST:
                case EV_UTEST:
                    test_ptr = (EVO_Test *)symb2;
                    // Set the Test Segment Context, at the beginning of TestGroup execution
                    test_ptr->SetTestSegmentContext(true);
                    break;
            }
        }
    }
}

TestGroupSegmentContext::~TestGroupSegmentContext()
{
    if (test_ptr != NULL) {
        // Release the Test Segment Context, at the end of TestGroup execution
        test_ptr->ReleaseTestSegmentContext(true);
    }
}

//----------------------------------------------------------------------------

static void DumpArrayOfIntS(const std::string prefix, const ArrayOfIntS& ArrayIntS)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    int arrayints_size = ArrayIntS.GetSize();
    std::cout << prefix << "ArrayIntS.GetSize () = " << arrayints_size << ", Data = [ ";
    for (RArrayOfIntSIter iter = ArrayIntS.Begin(); !iter.End(); ++iter) {
        std::cout << *iter << ", ";
    }
    std::cout << "]" << std::endl;
}

//----------------------------------------------------------------------------

static void DumpStringM1D(const std::string prefix, const StringM1D& DataM1D)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE site = site_iter.GetValue ();
        std::cout << prefix << "Site : " << site;
        StringS1D SiteData1D = (DataM1D != UTL_VOID) ? DataM1D[site] : (StringS1D)UTL_VOID;
        int SiteData1DSize = (SiteData1D != UTL_VOID) ? SiteData1D.GetSize () : -1;
        std::cout << ", SiteData1D.GetSize () = " << SiteData1DSize << ", Data = [" << std::endl;
        for (int ii = 0; ii < SiteData1DSize; ii++) {
            std::cout << prefix << "    [" << ii << "] = >>>>" << SiteData1D[ii] << "<<<<" << std::endl;
        } // for (int ii = 0; ...)
        std::cout << prefix << "]" << std::endl;
    }
}

//----------------------------------------------------------------------------

static void DumpUnsignedM1D(const std::string prefix, const UnsignedM1D& DataM1D)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE site = site_iter.GetValue ();
        std::cout << prefix << "Site : " << site;
        UnsignedS1D SiteData1D = (DataM1D != UTL_VOID) ? DataM1D[site] : (UnsignedS1D)UTL_VOID;
        int SiteData1DSize = (SiteData1D != UTL_VOID) ? SiteData1D.GetSize () : -1;
        std::cout << ", SiteData1D.GetSize () = " << SiteData1DSize << ", Data = [ ";
        for (int ii = 0; ii < SiteData1DSize; ii++) {
            std::cout << SiteData1D[ii] << ", ";
        } // for (int ii = 0; ...)
        std::cout << "]" << std::endl;
    }
}

//----------------------------------------------------------------------------

static void DumpArrayOfUnsignedM1D(const std::string prefix, const ArrayOfUnsignedM1D& M1DArray)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    int m1darray_size = M1DArray.GetSize();
    std::cout << prefix << "M1DArray.GetSize () = " << m1darray_size << std::endl;
    int index = 0;
    char index_buffer[32];
    for (RArrayOfUnsignedM1DIter iter = M1DArray.Begin(); !iter.End(); ++iter) {
        sprintf(index_buffer, "%d", index++);
        DumpUnsignedM1D(prefix + index_buffer, *iter);
    }
}

//----------------------------------------------------------------------------

static void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << "    PatternInfo:" << std::endl;
    std::cout << "        BurstName = "     << patternInfo.BurstName       << std::endl;
    std::cout << "        PatternBurst = "  << patternInfo.Burst.GetName() << std::endl;
    std::cout << "        PatternSetup = "  << patternInfo.Setup.GetName() << std::endl;
    std::cout << "        Result = "        << patternInfo.Result          << std::endl;
    std::cout << "        CollectMode = "   << patternInfo.Mode            << std::endl;
    std::cout << "        NumRecords = "    << patternInfo.NumRecords      << std::endl;
    std::cout << "        FailOverflow = "  << patternInfo.FailOverflow    << std::endl;
    std::cout << "        Count = "         << patternInfo.Count           << std::endl;
    DumpUnsignedM1D("            ", patternInfo.Count);
    std::cout << "        PatternObject = " << patternInfo.PatternObject   << std::endl;
    std::cout << "        VecOffset = "     << patternInfo.VecOffset       << std::endl;
    DumpUnsignedM1D("            ", patternInfo.VecOffset);
    std::cout << "        SourceFile = "    << patternInfo.SourceFile      << std::endl;
    std::cout << "        SourceLine = "    << patternInfo.SourceLine      << std::endl;
    DumpUnsignedM1D("            ", patternInfo.SourceLine);
    std::cout << "        ScanRegister = "  << patternInfo.ScanRegister    << std::endl;
    std::cout << "        ScanBit = "       << patternInfo.ScanBit         << std::endl;

    std::cout << "        DomainName = "    << patternInfo.DomainName      << std::endl;
    std::cout << "        DataRatio = "     << patternInfo.DataRatio       << std::endl;
    DumpArrayOfIntS("            ", patternInfo.DataRatio);
    std::cout << "        MTDCount = "      << patternInfo.MTDCount        << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDCount);
    std::cout << "        MTDVecOffset = "  << patternInfo.MTDVecOffset    << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDVecOffset);
    std::cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine   << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDSourceLine);
}

//----------------------------------------------------------------------------

static void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << "    PatternPinInfo:" << std::endl;
    std::cout << "        Pins = "             << pinInfo.Pins             << std::endl;
    std::cout << "        NumRecords = "       << pinInfo.NumRecords       << std::endl;
    std::cout << "        FailingPinsCount = " << pinInfo.FailingPinsCount << std::endl;
    DumpUnsignedM1D("            ", pinInfo.FailingPinsCount);
    std::cout << "        PinStatus = "        << pinInfo.PinStatus        << std::endl;
    std::cout << "        DatalogChar = "      << pinInfo.DatalogChar      << std::endl;
    DumpStringM1D("            ", pinInfo.DatalogChar);
}

//----------------------------------------------------------------------------

void DumpCaptureByPinNames(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    int num_domains = CycleData.Data.GetSize();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < num_domains; di++) {
            int nPins = Pins[di].GetNumPins();
            unsigned cycleCnt = CycleData.CycleCount[di][*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[di][*siteItr];

            printf("  ---- Domain %s DataRatio %d, Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (const char *)CycleData.DomainNames[di], (int)CycleData.DataRatio[di], (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[di][*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[di][*siteItr][cyc] : cyc + 1;
                printf("    Cycle %d, Pins:", cycle);
                int sigCnt = 0;
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    if (CycleData.Data[di][*siteItr][word] & bit) {
                        StringS signalName = Pins[di][pin].GetName();
                        printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                    }
                }
                printf("\n");
            }
        }
    }
}

//----------------------------------------------------------------------------

void DumpCaptureAsTable(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    int num_domains = CycleData.Data.GetSize();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < num_domains; di++) {
            int nPins = Pins[di].GetNumPins();

            unsigned cycleCnt = CycleData.CycleCount[di][*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[di][*siteItr];

            printf("  ---- Domain %s DataRatio %d, Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (const char *)CycleData.DomainNames[di], (int)CycleData.DataRatio[di], (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[di][*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[di][*siteItr][cyc] : cyc + 1;
                printf("    Cycle %-4d: ", cycle);
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    printf("%d", (CycleData.Data[di][*siteItr][word] & bit) ? 1 : 0);
                }
                printf("\n");
            }
        }
    }
}

// ---------------------------------------------------------------------------
const double invalidFloat = DIGITAL.GetInvalidFloatValue();

const char* toString(double value)
{ 
    // Yeah, this is a hack!  But for a test case, I wanted a cheap way to convert values in printf() to
    // engineering notation strings.  It supports up to 10 calls before reusing the internal buffers.
    static char buf[10][32];
    static int bufNum = 0;
    char* curBuf;

    curBuf = &buf[bufNum][0];
    bufNum = (bufNum+1) % 10;
    sprintf(curBuf, (value == invalidFloat) ? "INVALID_FLOAT" : "%fns", value * 1e9);
    return curBuf;
}

// ---------------------------------------------------------------------------

static StringS BurstName("");
static int ignoreCount(0);

static TMResultM DoTestPattern()
{
    return DIGITAL.TestPattern(BurstName, true, TM_PASS); 
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
TEST(PHXTestBurstInit)
{
    // This must be the second test (to configure various debug bits/controls)
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("SharedDatalogTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "SharedDatalogTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "DUMP_DATALOG_STRUCTS", DUMP_DATALOG_STRUCTS },
            { "DUMP_CAPTURE_STRUCTS", DUMP_CAPTURE_STRUCTS },
            { "DUMP_UNISON_STRUCTS",  DUMP_UNISON_STRUCTS  },
            { "RUN_D96",              RUN_D96              },
            { "RUN_GX1",              RUN_GX1              },
            { "RUN_Mix",              RUN_Mix              },
            { "ENABLE_SYSTEM_CHECK",  ENABLE_SYSTEM_CHECK  }
        };
        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
                else if ((expr.GetType() == SV_UINT) && (expr.GetIntValue() > 0)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }

            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // else part of if (HUT_DEBUG_STRING != NULL)
} // TEST(PHXTestBurstInit)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    if ((hut_debug_code & ENABLE_SYSTEM_CHECK) == 0) {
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

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_Burst_Test)
{
    if (((hut_debug_code & RUN_D96) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 1) PHX - D96 Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.1) TestPattern(PatternD96_Fail) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail";
        StringS SourceFileName("D96_Pattern_Fail");
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "PatternD96_Fail");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount );
                if (patternInfo.NumRecords[*siteItr] != PatternD96_Fail_NumFailCycleCount) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << PatternD96_Fail_NumFailCycleCount << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.1) TestPattern(PatternD96_Fail_datalog)\n"));
        }

    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.2) TestPattern(PatternD96_Fail_Overflow) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail_Overflow";
        StringS SourceFileName("D96_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "PatternD96_Fail_Overflow");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.2) TestPattern(PatternD96_Fail_Overflow_datalog)\n"));
        }

    }
    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.3) TestPattern(PatternD96_Fail_Overflow) with datalog with SITE1" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_1);
        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail_Overflow";
        StringS SourceFileName("D96_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                if (patternInfo.FailOverflow[*siteItr] == false) {
                    CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                    if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << newMaxFails << "." << endl;
                    }
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.3) TestPattern(PatternD96_Fail_datalog for SITE1)\n"));
        }
        RunTime.SetActiveSites(savedSites);

    }


    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 Burst Tests" << std::endl;

} // TEST(PHX_TestGroupD96_Burst_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_Burst_Test)
{
    if (((hut_debug_code & RUN_GX1) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 2) PHX - GX1 Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);       

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 2.1) TestPattern(PatternGX1_Fail) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Fail";
        StringS SourceFileName("GX1_Pattern_Fail");
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount );
                if (patternInfo.NumRecords[*siteItr] != PatternGX1_Fail_NumFailCycleCount) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << PatternGX1_Fail_NumFailCycleCount << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (2.1) TestPattern(PatternGX_Fail_datalog)\n"));
        }

    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 2.2) TestPattern(PatternGX1_Fail_Overflow) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Fail_Overflow";
        StringS SourceFileName("GX1_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "PatternGX1_Fail_Overflow");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "Fail overflow, max fails limited to 15" << endl;
                newMaxFails = 15;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                if (patternInfo.FailOverflow[*siteItr] == true) {
                    CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                    if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << newMaxFails << "." << endl;
                    }
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (2.2) TestPattern(PatternGX1_Fail_Overflow_datalog)\n"));
        }
    }
    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 2.3) TestPattern(PatternGX1_Fail_Overflow) with datalog with SITE1" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_1);
        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Fail_Overflow";
        StringS SourceFileName("GX1_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "PatternGX1_Fail_Overflow");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1023;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                if (patternInfo.FailOverflow[*siteItr] == true) {
                    CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                    if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << newMaxFails << "." << endl;
                    }
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (2.3) TestPattern(PatternGX1_Fail_datalog for SITE1)\n"));
        }
        RunTime.SetActiveSites(savedSites);

    }

    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 Burst Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_Burst_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_Burst_Test)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 3) PHX - Mixed Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.1) TestPattern(PatternMix_Fail_D96) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_D96";
        StringS SourceFileName = "Mix_Pattern_Fail_D96";            
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_D96_Fail_NumFailCycleCount );
                if (patternInfo.NumRecords[*siteItr] != PatternMix_D96_Fail_NumFailCycleCount) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << PatternMix_D96_Fail_NumFailCycleCount << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After 3.1) TestPattern(PatternMix_Fail_D96)\n"));
        }    
    }
    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.2) TestPattern(PatternMix_Fail_D96_Overflow) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_D96_Overflow";
        StringS SourceFileName = "Mix_Pattern_Fail_D96_Overflow";            
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After 3.2) TestPattern(PatternMix_Fail_D96_Overflow)\n"));
        }
    }
    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.3) TestPattern(PatternMix_Fail_D96_Overflow) with datalog for SITE1" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_1);

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_D96_Overflow";
        StringS SourceFileName = "Mix_Pattern_Fail_D96_Overflow";            
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.73 TestPattern(PatternMix_Fail_D96_Overflow) SITE1\n"));
        }
        RunTime.SetActiveSites(savedSites);
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.4) TestPattern(PatternMix_Fail_GX1) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_GX1";
        StringS SourceFileName = "Mix_Pattern_Fail_GX1";            
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_GX1_Fail_NumFailCycleCount );
                if (patternInfo.NumRecords[*siteItr] != PatternMix_GX1_Fail_NumFailCycleCount) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << PatternMix_GX1_Fail_NumFailCycleCount << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After 3.4) TestPattern(PatternMix_Fail_GX1)\n"));
        }    
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.5) TestPattern(PatternMix_Fail_GX1_Overflow) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_GX1_Overflow";
        StringS SourceFileName = "Mix_Pattern_Fail_GX1_Overflow";            
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "GX1 Fail overflow, max fails limited to 15" << endl;
                newMaxFails = 15;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.5) TestPattern(PatternMix_Fail_GX1_Overflow)\n"));
        }
    }
    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.6) TestPattern(PatternMix_Fail_GX1_Overflow) with datalog for SITE1" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_1);

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_GX1_Overflow";
        StringS SourceFileName = "Mix_Pattern_Fail_GX1_Overflow";            
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "GX1 Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1023;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.6) TestPattern(PatternMix_Fail_GX1_Overflow) SITE1\n"));
        }
        RunTime.SetActiveSites(savedSites);

    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.7) TestPattern(PatternMix_Fail) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail";
        StringS SourceFileName = "Mix_Pattern_Fail";            
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount );
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Fail_NumFailCycleCount) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << PatternMix_Fail_NumFailCycleCount << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After 3.7) TestPattern(PatternMix_Fail)\n"));
        }    
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.8) TestPattern(PatternMix_Fail_Overflow) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_Overflow";
        StringS SourceFileName("Mix_Pattern_Fail_Overflow");
        int newMaxFails = 1500;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "Mixed Fail overflow, max fails limited to 15 for GX1" << endl;
                newMaxFails = 45; // with first 30 fails from D96
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                if (patternInfo.FailOverflow[*siteItr] == true) {
                    CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                    if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << newMaxFails << "." << endl;
                    }
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.8) TestPattern(PatternMix_Fail_Overflow)\n"));
        }
    }



    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.9) TestPattern(PatternMix_Fail_Overflow) with datalog for SITE1" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        Sites savedSites = ActiveSites;
        RunTime.SetActiveSites(SITE_1);

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_Overflow";
        StringS SourceFileName("Mix_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "GX1 Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1100;  // for previous extra D96 fails
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                if (patternInfo.FailOverflow[*siteItr] == true) {
                    CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                    if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << newMaxFails << "." << endl;
                    }
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.9) TestPattern(PatternMix_Fail_Overflow) SITE1\n"));
        }
        RunTime.SetActiveSites(savedSites);
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital TestGroupMix Burst Tests" << std::endl;

} // TEST(PHX_TestGroupMix_Burst_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
