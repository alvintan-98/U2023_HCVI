////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXScanPatternLoaderHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX scan pattern anf burst loader operation.
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>


#include "PHX_GX1.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>

#include "GX_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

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


// Temporary it appears the ScanPat_SingleScanBlock is failing because
// of a pattern decompression problem. uncoment to run this failing pattern, 
// when the decompresison problem is fixed remove 
#define run_failing_test 1
 

PatternLoadInfoStruct ScanPatternLoaderPatternInfo[] = {
    { "ScanPat", false },
    { "ScanPat_PartialScanBlock", true},
    { "ScanPat_MinScanLengthPerPattern", true},
    { "ScanPat_8Chains", true},
    { "ScanPat_8Chains_48K", true},
    { "ScanPat_24Chains", true},
    { "ScanPat_24Chains_48K", true},
    { "ScanPat_16Chains", true},
    { "ScanPat_16Chains_48K", true},
    { "ScanPat_30Chains", true},
    { "ScanPat_30Chains_48K", true},

#if defined(run_failing_test)
    { "ScanPat_SingleScanBlock", true},
    { "ScanPat_SingleScanBlock2", true},
#endif
    { "ScanPat_MultiScanBlock", true},
};
const unsigned int NumScanPats = sizeof(ScanPatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);

// ---------------------------------------------------------------------------

namespace {
    bool systemFail = false;
    unsigned int hut_debug_code = 0;
    const int32 ENABLE_BASIC_TESTS                                         = 0x00000001;
    const int32 ENABLE_BLOCK_BOUNDRY_TEST                                  = 0x00000002;
    const int32 ENABLE_SYSTEM_CHECK                                        = 0x00000004;
    const int32 ENABLE_INCREMENTAL_TEST                                    = 0x00000008;
    const int32 ENABLE_SCAN_PAT_ALL_PINS                                   = 0x00000010;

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
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}


// This should be the 2nd TEST to ensure these variables gets set correctly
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
            { "EnableBlockBoundryTest", ENABLE_BLOCK_BOUNDRY_TEST},
	    { "EnaSystemCheck", ENABLE_SYSTEM_CHECK},
	    { "EnableIncEditTest", ENABLE_INCREMENTAL_TEST},
	    { "EnableAllPinsScanTest", ENABLE_SCAN_PAT_ALL_PINS},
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


const char* OpcodeName[] = {
        "INC",
        "RPTI",
        "RPT",
        "",
        "",
        "HALT",
        "HALT_FAIL",
        "SET_FLAG",
        "CLR_FLAG",
        "TRIGGER",
        "GOTO",
        "GOTO_KA",
        "LOOPHEAD",
        "LOOPEND",
        "",
        "",
        "",
        "JSR",
        "JSRI",
        "JSRM",
        "RET",
        "LSXPP",
        "EVAL"
};

const char* CondName[] = {
        "",
        "CPU",
        "GlobalSF",
        "UsrFlag1",
        "UsrFlag2",
        "UsrFlag3",
        "MSPGBSY",
        "EVALFlag"
};

const char* RspgName[] = {
        "",
        "NEXT",
        "LOOP EX"
};

const char* DspgName[] = {
        "",
        "NEXT",
        "LOOP EX"
};

const char* FcName[] = {
        "",
        "RESET",
        "CNT OFF",
        "CNT ON"
};

const char* BoolName[] = {
        "False",
        "True"
};

const char* DcName[] = {
        "",
        "CAP",
        "CAP ON",
        "CAP OFF"
};

const char* HcName[] = {
        "",
        "LOG",
        "LOG ON",
        "LOG OFF"
};

extern void EV_BreakPoint(const char*);

void ForceBreakPoint(const char* bpname)
{
    if (enable_breakpoint_on_fail)
	EV_BreakPoint(bpname);
}



void CheckPatternMemoryInfo(std::string patName, 
			    unsigned int slot,  
			    unsigned int scanNumVecs, 
			    std::vector<unsigned int > chansToDump,
			    bool displayVectors
			    )
{
    IMPORT_UT_CONTEXT();

    UTLDigitalSlice digSlice(0,1);
    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(patName.c_str(), digSlice);
    CHECK(patlv != NULL);
    unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
    unsigned int scanStartAddr = (patlv->GetScanPhysicalAddress()/64) * 8;
    unsigned int parNumVecs = patlv->GetPatternSize();


    std::string seg1DumpName(patName);
    seg1DumpName += "_Parallel_Seg1";
    seg1DumpName += ".dump";

    std::string seg2DumpName(patName);
    seg2DumpName += "_Parallel_Seg2";
    seg2DumpName += ".dump";

    std::string seg3DumpName(patName);
    seg3DumpName += "_Parallel_Seg3";
    seg3DumpName += ".dump";


    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    FILE *fp = fopen(seg1DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if ( fp != NULL ) {
	GX_PatternLV::DumpPatternMemory(fp, slot, 1, parStartAddr, parNumVecs, chansToDump, displayVectors);
	fclose(fp);
    }

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    fp = fopen(seg2DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if ( fp != NULL ) {
	GX_PatternLV::DumpPatternMemory(fp, slot, 2, parStartAddr, parNumVecs, chansToDump, displayVectors);
	fclose(fp);
    }

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 3" << std::endl;
    fp = fopen(seg3DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if ( fp != NULL ) {
	GX_PatternLV::DumpPatternMemory(fp, slot, 3, parStartAddr, parNumVecs, chansToDump, displayVectors);
	fclose(fp);
    }

    // compare the pattern memory for segment 1

    std::string parSeg1diffCmd;
    std::string seg1GoldName(seg1DumpName);
    seg1GoldName += ".gold";
    
    parSeg1diffCmd += "diff -q ";
    parSeg1diffCmd += seg1DumpName;
    parSeg1diffCmd += " ";
    parSeg1diffCmd += seg1GoldName;
    int diffStatus = system(parSeg1diffCmd.c_str());
    CHECK(diffStatus == 0);
    if (diffStatus != 0)
	ForceBreakPoint("Fail Mem Diff");



    // compare the pattern memory for segment 2
    std::string parSeg2diffCmd;
    std::string seg2GoldName(seg2DumpName);
    seg2GoldName += ".gold";

    parSeg2diffCmd += "diff -q ";

    parSeg2diffCmd += seg2DumpName;
    parSeg2diffCmd += " ";
    parSeg2diffCmd += seg2GoldName;
    diffStatus = system(parSeg2diffCmd.c_str());
    CHECK(diffStatus == 0);
    if (diffStatus != 0)
	ForceBreakPoint("Fail Mem Diff");

    // compare the pattern memory for segment 3
    std::string parSeg3diffCmd;
    std::string seg3GoldName(seg3DumpName);
    seg3GoldName += ".gold";

    parSeg3diffCmd += "diff -q ";
    parSeg3diffCmd += seg3DumpName;
    parSeg3diffCmd += " ";
    parSeg3diffCmd += seg3GoldName;
    diffStatus = system(parSeg3diffCmd.c_str());
    CHECK(diffStatus == 0);
    if (diffStatus != 0)
	ForceBreakPoint("Fail Mem Diff");

    //  Get the scan data dump file names and then get the scan data.

    std::string seg1ScanDumpName(patName);
    seg1ScanDumpName += "_Scan_Seg1";
    seg1ScanDumpName += ".dump";

    std::string seg2ScanDumpName(patName);
    seg2ScanDumpName += "_Scan_Seg2";
    seg2ScanDumpName += ".dump";

    std::string seg3ScanDumpName(patName);
    seg3ScanDumpName += "_Scan_Seg3";
    seg3ScanDumpName += ".dump";

    std::cout << "Read scan pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    fp = fopen(seg1ScanDumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp != NULL) {
	GX_PatternLV::DumpDspMemory(fp, slot, 1, scanStartAddr, scanNumVecs);
	fclose(fp);
    }

    std::cout << "Read scan pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    fp = fopen(seg2ScanDumpName.c_str(), "w");
    CHECK(fp != NULL);
    if ( fp != NULL ) {
    	GX_PatternLV::DumpDspMemory(fp, slot, 2, scanStartAddr, scanNumVecs);
        fclose(fp);
    }

    std::cout << "Read scan pattern memory for " << patName << " slot " << slot << " segment 3" << std::endl;
    fp = fopen(seg3ScanDumpName.c_str(), "w");
    CHECK(fp != NULL);
    if ( fp != NULL ) {
    	GX_PatternLV::DumpDspMemory(fp, slot, 3, scanStartAddr, scanNumVecs);
        fclose(fp);
    }

    // compare the scan pattern memory for segment 1
    std::string scanSeg1diffCmd;

    std::string seg1ScanGoldName(seg1ScanDumpName);
    seg1ScanGoldName += ".gold";

    scanSeg1diffCmd += "diff -q ";
    scanSeg1diffCmd += seg1ScanDumpName;
    scanSeg1diffCmd += " ";
    scanSeg1diffCmd += seg1ScanGoldName;
    diffStatus = system(scanSeg1diffCmd.c_str());
    CHECK(diffStatus == 0);
    if (diffStatus != 0)
	ForceBreakPoint("Fail Mem Diff");

    // compare the scan pattern memory for segment 2
    std::string scanSeg2diffCmd;

    std::string seg2ScanGoldName(seg2ScanDumpName);
    seg2ScanGoldName += ".gold";

    scanSeg2diffCmd += "diff -q ";
    scanSeg2diffCmd += seg2ScanDumpName;
    scanSeg2diffCmd += " ";
    scanSeg2diffCmd += seg2ScanGoldName;
    diffStatus = system(scanSeg2diffCmd.c_str());
    CHECK(diffStatus == 0);
    if (diffStatus != 0)
	ForceBreakPoint("Fail Mem Diff");

    // compare the scan pattern memory for segment 3
    std::string scanSeg3diffCmd;

    std::string seg3ScanGoldName(seg3ScanDumpName);
    seg3ScanGoldName += ".gold";

    scanSeg3diffCmd += "diff -q ";
    scanSeg3diffCmd += seg3ScanDumpName;
    scanSeg3diffCmd += " ";
    scanSeg3diffCmd += seg3ScanGoldName;
    diffStatus = system(scanSeg3diffCmd.c_str());
    CHECK(diffStatus == 0);
    if (diffStatus != 0)
	ForceBreakPoint("Fail Mem Diff");


}

#if 0

void WriteMemory(std::set<int>& slotList, unsigned int segNum, unsigned int Loc, unsigned int data)
{
    Core::Register &reg = Core::HWContext::getCurrentThreadHWContext().getRegister();

    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter) {
	unsigned int slot = *iter;
	LTXC::Core::Instrument *instr(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
	if ( instr ) {
	    LTXC::Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
	    reg.setRegisterBus(regBus);
	    
	    reg.write(VMEM_DAT_P, Loc & VMEM_DAT_P_ADR);
	    reg.write(VMEM_DAT, data);
	    reg.write(VLC_CSR, VLC_CSR_FLUSH);
	}
    }
}

#endif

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

TEST(GXScanPatternLoaderHUT)
{
    if ((!(hut_debug_code & ENABLE_BASIC_TESTS)) || systemFail) {
        cout << endl << "Skipping TEST(GXScanPatternLoaderHUT)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXScanPatternLoaderHUT)" << endl;

    try {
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

            std::set<int> slotList;
            std::map<int, std::vector<unsigned int> > segChanToDumpMap;

	    UTLDigitalSlice digSlice(0,1);
	    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(ScanPatternLoaderPatternInfo[NumScanPats-1].PatName, digSlice);
	    CHECK(patlv != NULL);
	    unsigned int scanStartAddr = (patlv->GetScanPhysicalAddress()/64) * 8;

	    int patlvid = patlv->GetPatternLVId();
	    UTLInstrPatVarSupport gxPatlv(patlvid);
	    UTLSrcPatVarSupport srcPatlv = gxPatlv.GetSourcePatLV();
	    int numScanElements = srcPatlv.GetPatternSize(UTL_ScanBlk);
	    int numLoadLocs  = patlv->GetNumPVPGVectorsForScanChainVectors(numScanElements);
	    int numLoadAddrToClear = scanStartAddr +  numLoadLocs;

	    // clear the pattern memory before loading the patterns
	    GX_PatternLV::ClearPatternMemory(allPins, 0, numLoadAddrToClear, slotList, segChanToDumpMap);
	    //	    WriteMemory(slotList, 1, 507856, 0xABCDDCB);
	    //	    WriteMemory(slotList, 2, 507856, 0xABCDDCB);
	    //	    WriteMemory(slotList, 3, 507856, 0xABCDDCB);

	    

	    Breakpoint("After ClearPatternMemory");
	    
	    DIGITAL.SetTimeout(2);
	    TMResultM resultM;

	    for ( unsigned int ii = 0; ii < NumScanPats; ii++ ) {


		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(StringS(ScanPatternLoaderPatternInfo[ii].PatName));
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 10"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
		CHECK_EQUAL(bstatus, true);
		// run the pattern a verify if passes, this loads and executes the pattern.
		resultM =  DIGITAL.TestPattern(StringS(ScanPatternLoaderPatternInfo[ii].PatName), true, TM_PASS);
		CHECK_EQUAL (TM_PASS,resultM);
		if (resultM != TM_PASS) {
		    ForceBreakPoint("Fail function test");
		}
		Breakpoint("After Modify");
	    }


	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		
		std::string parSeg1diffCmd, parSeg2diffCmd, scanSeg1diffCmd, scanSeg2diffCmd;
		for ( unsigned int ii = 0; ii < NumScanPats; ii++ ) {

		    GX_PatternLV* cpatlv = GX_PatternLV::GetPatternLV(ScanPatternLoaderPatternInfo[ii].PatName, digSlice);
		    CHECK(cpatlv != NULL);
		    
		    int cpatlvid = cpatlv->GetPatternLVId();
		    UTLInstrPatVarSupport cgxPatlv(cpatlvid);
		    UTLSrcPatVarSupport csrcPatlv = cgxPatlv.GetSourcePatLV();
		    int cnumScanElements = csrcPatlv.GetPatternSize(UTL_ScanBlk);
		    int numLoadLocsPat  = cpatlv->GetNumPVPGVectorsForScanChainVectors(cnumScanElements);

		    CheckPatternMemoryInfo(ScanPatternLoaderPatternInfo[ii].PatName, slot, 
					   numLoadLocsPat, segChanToDumpMap[slot], ScanPatternLoaderPatternInfo[ii].displayVectors);
		}
	    }
	}
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXScanPatternLoaderHUT)" << endl << endl;
}









enum GXEditOp {
    EditInsertVec,
    EditDeleteVec,
    EditVector,
    EditDeleteLabels,
    EditAddLabel,
    EditNone,
};


struct PatEditOperation {
    GXEditOp     Operation;
    int          vecOffset;
    int          numVecs;
    const char*  vectorAliases;
    const char*   microInstr;
    const char*  wftRef;
    bool         expectPass;
    bool         Translate;
    int          incCount;
};

struct PatEditStruct {
    PatternLoadInfoStruct patData;
    unsigned              startCount;
    int                   numEdits;
    PatEditOperation      PatOperation[60];
};


PatEditStruct patModData[] = {
    { { "ScanPat" ,true} , 800, 16,
      {

      // edit parallel vector data
      { EditVector, 2, 1, "111111111111XXXXXXXXXXXX111111111111XXXXXXXXXXXX111111XXXXXXCCCC", NULL, NULL, true, true },   // modify Aliases on 1 vector
      { EditVector, 6, 1, "100110001110LLLHHLLLHHHL100100010000HLLHLLLHLLLL0101LHLHXX01CCCC", NULL, NULL, false, true },  // modify Aliases on 6 vector, make it fail
      { EditVector, 6, 1, "100110001110HLLHHLLLHHHL100100010000HLLHLLLHLLLL0101LHLHXX01CCCC", NULL, NULL, true, true },   // modify Aliases on 6 vector, pass again

      // edit scan vector data
      { EditVector, 12, 1, "01101100011100001111000001111100000011111100000111110000111100110100110001110000111100000111110000001111110000011111000011110011;00110001110000111100000111110000001111110000011111000011110011010011000111000011110000011111000000111111000001111100001111001101;11000111000011110000011111000000111111000001111100001111001101001100011100001111000001111100000011111100000111110000111100011101;LHHLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHH;LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLH;HHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLLHHHLH;", NULL, NULL, true, true },   // modify Aliases on 1 vector
      { EditVector, 20, 1, "11001100011100001111000001111100000011111100000111110000111100110100110001110000111100000111110000001111110000011111000011110011;00110001110000111100000111110000001111110000011111000011110011010011000111000011110000011111000000111111000001111100001111001101;11000111000011110000011111000000111111000001111100001111001101001100011100001111000001111100000011111100000111110000111100011101;LHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHH;LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLH;HHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLLHHHLH;", NULL, NULL,  false, true },
      { EditVector, 20, 1, "01001100011100001111000001111100000011111100000111110000111100110100110001110000111100000111110000001111110000011111000011110011;00110001110000111100000111110000001111110000011111000011110011010011000111000011110000011111000000111111000001111100001111001101;11000111000011110000011111000000111111000001111100001111001101001100011100001111000001111100000011111100000111110000111100011101;LHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHH;LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLH;HHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLLHHHLH;", NULL, NULL,  true, true },
      { EditVector, 12, 1, "01001100011100001111000001111100000011111100000111110000111100110100110001110000111100000111110000001111110000011111000011110011;00110001110000111100000111110000001111110000011111000011110011010011000111000011110000011111000000111111000001111100001111001101;11000111000011110000011111000000111111000001111100001111001101001100011100001111000001111100000011111100000111110000111100011101;LHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHH;LLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLH;HHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLHHLHLLHHLLLHHHLLLLHHHHLLLLLHHHHHLLLLLLHHHHHHLLLLLHHHHHLLLLHHHHLLLHHHLH;", NULL, NULL,  true, true },

      { EditVector, 4, 1, NULL, "rpt 100", NULL,  true, true, 99},  
      { EditInsertVec, 22, 4, "100111101001HLLHHHXXHLLH101101101001HLHHLHHXHLLH111111HHHHHHCCCC", NULL, "T0",  true, true },
      { EditVector, 23, 1, NULL, "rpt 500000", NULL,  true, true, 499999},  
      { EditVector, 23, 1, NULL, "Nop",  NULL,  true, true, -499999},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 23, 1, NULL, "rpt 100000", NULL,  true, true, 99999},  
      { EditVector, 23, 1, NULL, "Nop",  NULL,  true, true, -99999},                                                                                                                            // modify WFTref on 1 vector
      { EditDeleteVec, 22, 4, NULL, NULL, NULL,  true, true},
      { EditVector, 4, 1, NULL, "NOP", NULL,  true, true, -99},  
      { EditVector, 2, 1, "000000000000LLLLLLLLLLLL000000000000LLLLLLLLLLLLXXXXXX000000CCCC", NULL, NULL, true, true },   // modify Aliases on 1 vector
      
      },
    },
};



static utl_HWAttr &GetGXHWAttrFilter()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
} 


void validateCycleCount(const PinML& pins, int expectedCount)
{
    IMPORT_UT_CONTEXT();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GetGXHWAttrFilter());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB;
    int32 val = reg.read(regAddr);
    CHECK_EQUAL(expectedCount, val);
}

void TestGXPatternLoad(const char* testName, const char* testGroupName, const char* patSetupName, int numPatterns, PatEditStruct* patModData)

{
    IMPORT_UT_CONTEXT();
    bool checkResults = true;
    /*
    OpVar tr_var("CheckTestResults");
    if (tr_var.Valid() && (tr_var.GetContent().GetBoolValue() == false))
	checkResults = false;
    */

    cout << "====================================================================================="  << endl;
    cout <<  "Start of " << testName << " PatternLoad tests" << endl;
    cout << "====================================================================================="  << endl << endl;

    PinML pins("AllPins");
    bool ShowResults = (TestProg.GetDatalogFilter() == DATALOG_FILTER_ON) ? true : false;
    UnitTestSetupObjects setupObjects(testGroupName, "Mask1", "VTT_levels", patSetupName);

    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;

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
	
	
        DIGITAL.SetTimeout(2);
        TMResultM resultM;
        PinML logPins("OutPins1+OutPins2");
        logPins *= pins;
        PatternSetup patSetup(patSetupName);
        CHECK(patSetup.Valid());
        unsigned int patCycles = 0, cycleCount = 0;
        int expectedFails = 0, error_code;
        bool has_fail = false;

        for (int patIndex = 0; patIndex < numPatterns; patIndex++) {
    	    const char* PatName = patModData[patIndex].patData.PatName;
	    int expectedCount = patModData[patIndex].startCount;

	    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatName, EV_TI_PATTERN);
	    CHECK(tipat!= NULL);
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    bool bstatus = false;

	    UTLDigitalSlice digSlice(0,1);
	    GX_PatternLV* gxPatLV = GX_PatternLV::GetPatternLV(PatName, digSlice);

	    for (int editIndex = 0; editIndex < patModData[patIndex].numEdits; editIndex++) {
		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;
		switch (patModData[patIndex].PatOperation[editIndex].Operation) {
		case EditVector: 
		    {
			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Aliases " << endl;
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }
			    if (patModData[patIndex].PatOperation[editIndex].microInstr  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit Micro = " << patModData[patIndex].PatOperation[editIndex].microInstr << endl;
				bstatus = generic_patlv->SetMicroInstruction(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].microInstr));
				CHECK(bstatus==true);
				expectedCount += patModData[patIndex].PatOperation[editIndex].incCount;

			    }
			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset + offset << ", Edit WFTRef = " << patModData[patIndex].PatOperation[editIndex].wftRef << endl;
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }
			}
		    }
		    break;
		case EditInsertVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", InsertVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			bstatus = generic_patlv->InsertVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);

			for (int offset = 0; offset < patModData[patIndex].PatOperation[editIndex].numVecs; offset++) {
			    if (patModData[patIndex].PatOperation[editIndex].vectorAliases  != NULL) {
				bstatus = generic_patlv->SetVectorAliases(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].vectorAliases));
				CHECK(bstatus==true);
			    }

			    if (patModData[patIndex].PatOperation[editIndex].wftRef  != NULL) {
				bstatus = generic_patlv->SetWFTRef(patModData[patIndex].PatOperation[editIndex].vecOffset+offset, std::string(patModData[patIndex].PatOperation[editIndex].wftRef));
				CHECK(bstatus==true);
			    }

			}
			expectedCount += patModData[patIndex].PatOperation[editIndex].numVecs;
		    }
		    break;
		case EditDeleteVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", DeleteVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			int istatus =  generic_patlv->DeleteVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);
			CHECK(istatus==0);
			expectedCount -= patModData[patIndex].PatOperation[editIndex].numVecs;
			expectedCount += patModData[patIndex].PatOperation[editIndex].incCount;
		    }
		    break;


		case EditDeleteLabels: 
		    {
			cout << "  Modify " << PatName << " Delete label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label;
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;

		case EditAddLabel: 
		    {
			cout << "  Modify " << PatName << " Add label at vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << endl;
			std::string label(patModData[patIndex].PatOperation[editIndex].vectorAliases);
			bstatus = generic_patlv->SetLabel(patModData[patIndex].PatOperation[editIndex].vecOffset, label);
			CHECK(bstatus==true);
		    }
		    break;

		}
		if (patModData[patIndex].PatOperation[editIndex].Translate == false) continue;

		if (patModData[patIndex].PatOperation[editIndex].Operation != EditNone)
		    cout << "----------------------------------------------------------------------------"  << endl;


		if (patModData[patIndex].PatOperation[editIndex].Operation == EditNone)
		    cout << "  Test PatternName = " << PatName << endl;
		resultM = DIGITAL.TestPattern(StringS(PatName), true, (patModData[patIndex].PatOperation[editIndex].expectPass)?TM_PASS:TM_FAIL);
		DLOG.Functional(logPins, resultM, UTL_VOID, "FailUnX1", UTL_VOID, 20, ER_PASS);
		if (checkResults) {
		    if (patModData[patIndex].PatOperation[editIndex].expectPass) {
			CHECK(resultM == TM_PASS);
			// check the count and verify it is the expected count.
			validateCycleCount(pins, expectedCount);
		    }
		    else
        	        CHECK(resultM == TM_FAIL);
		    
		    if (patModData[patIndex].PatOperation[editIndex].expectPass && resultM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
			    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
		    }
		}
		
		if (RunTime.BreakpointActive("AfterBurst"))
		    RunTime.Breakpoint("AfterBurst", StringS("Incremental Edit\n"));
		
		bool verifyStatus = gxPatLV->VerifyPattern(digSlice);
		CHECK(verifyStatus == true);
	    }
	}
    }
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}


TEST(GXScanPatternIncEditTest)
{
    if ((!(hut_debug_code & ENABLE_INCREMENTAL_TEST)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXScanPatternIncEditTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXScanPatternIncEditTest)" << endl;

    TestGXPatternLoad("GXScanPatternIncEditTest","Flow1_OnStart_0_0__0", "ScanVLSISetup", EV_DIM(patModData), patModData);
}






TEST(GXScanBlockBoundryTest)
{
    if ((!(hut_debug_code & ENABLE_BLOCK_BOUNDRY_TEST)) || systemFail) {
	cout << "Skipping GXScanBlockBoundryTest" << endl;
	return;
    }

    std::string testName("GXScanBlockBoundryTest");
    cout << endl << "Start of TEST(GXScanBlockBoundryTest)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "VTT_levels", "ScanVLSISetup2");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

	PinML allPins("DIG3Pins");
	DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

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
	    DIGITAL.SetCompareMode ("SOutPins_30", DIGITAL_CMP_MODE_PATTERN);
	}

	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;
	    

	UTLDigitalSlice digSlice(0,1);
	GX_PatternLV* patlv = GX_PatternLV::GetPatternLV("GXScanPat_BlockBoundryCheck", digSlice);
	CHECK(patlv != NULL);
	unsigned int scanStartAddr = (patlv->GetScanPhysicalAddress()/64) * 8;

	int patlvid = patlv->GetPatternLVId();
	UTLInstrPatVarSupport gxPatlv(patlvid);
	UTLSrcPatVarSupport srcPatlv = gxPatlv.GetSourcePatLV();
	int numScanElements = srcPatlv.GetPatternSize(UTL_ScanBlk);
	int numLoadLocs  = patlv->GetNumPVPGVectorsForScanChainVectors(numScanElements);
	int numLoadAddrToClear = scanStartAddr +  numLoadLocs;
	
	// clear the pattern memory before loading the patterns
	GX_PatternLV::ClearPatternMemory(allPins, 0, numLoadAddrToClear, slotList, segChanToDumpMap);
	Breakpoint("After BlockBountry ClearPatternMemory");
	    
	DIGITAL.SetTimeout(2);
	
	// modify data in the pattern to cause it to be loaded.
	UTL::Pattern pat(StringS("GXScanPat_BlockBoundryCheck"));
	CHECK_EQUAL(pat.Valid(), true);
	bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 4"));
	CHECK_EQUAL(bstatus, true);
	// run the pattern a verify if passes, this loads and executes the pattern.
	TMResultM resultM = DIGITAL.TestPattern("GXScanPat_BlockBoundryCheck", true, TM_PASS);
	CHECK_EQUAL (TM_PASS,resultM);
	if (resultM != TM_PASS) {
	    ForceBreakPoint("Fail function test");
	}
	Breakpoint("After BlockBountry  Modify");
	    
	unsigned int slotIndex = 0;
	// Dump pattern memory for each segments and each slot
	for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
	    unsigned int slot = *iter;
	    
	    CheckPatternMemoryInfo("GXScanPat_BlockBoundryCheck", slot, 
				   numLoadLocs, segChanToDumpMap[slot], true);
	}

	bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
	CHECK_EQUAL(bstatus, true);

    }
    cout << "End of TEST(GXScanBlockBoundryTest)" << endl << endl;
}



TEST(GXScanAllPinsScanTest)
{
    if ((!(hut_debug_code & ENABLE_SCAN_PAT_ALL_PINS)) || systemFail) {
	cout << "Skipping GXScanAllPinsScanTest" << endl;
	return;
    }

    std::string testName("GXScanAllPinsScanTest");
    cout << endl << "Start of TEST(GXScanAllPinsScanTest)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "VTT_levels", "ScanVLSISetupAll");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

	cout << endl << "setupObjects good" << endl;

	PinML allPins("AllPins");
	PinML scanOutPins("ScanOutPins");
	DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);

	std::cout << "before TestPattern" << endl;


	const int maxFails = 3;
	const bool enableDlog = true;
		
	TMResultM resultM = DIGITAL.TestPattern(StringS("ScanPat_AllPinsScanHugeChain"),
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
	CHECK(patternInfo.Setup != UTL_VOID);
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
		CHECK_EQUAL(11, patternInfo.Count[*siteItr][0]);
		CHECK_EQUAL(1, patternInfo.VecOffset[*siteItr][0]);
		CHECK_EQUAL(1, patternInfo.ScanRegister[*siteItr][0]);
		CHECK_EQUAL(10, patternInfo.ScanBit[*siteItr][0]);
		CHECK_EQUAL(9858, patternInfo.Count[*siteItr][1]);
		CHECK_EQUAL(1, patternInfo.VecOffset[*siteItr][1]);
		CHECK_EQUAL(1, patternInfo.ScanRegister[*siteItr][1]);
		CHECK_EQUAL(9857, patternInfo.ScanBit[*siteItr][1]);
		CHECK_EQUAL(1129480, patternInfo.Count[*siteItr][2]);
		CHECK_EQUAL(1, patternInfo.VecOffset[*siteItr][2]);
		CHECK_EQUAL(1, patternInfo.ScanRegister[*siteItr][2]);
		CHECK_EQUAL(1129479, patternInfo.ScanBit[*siteItr][2]);

	    }
	}

	Breakpoint("After ScanPatAllPins");

	DIGITAL.Disconnect(allPins, DIGITAL_DCL_TO_DUT);
	cout << "End of TEST(GXScanAllPinsScanTest)" << endl << endl;
    }
}
