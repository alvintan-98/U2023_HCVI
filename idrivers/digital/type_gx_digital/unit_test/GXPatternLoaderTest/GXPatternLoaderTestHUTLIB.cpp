////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXPatternLoaderTestHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////

//#include <unit_test/LtxSutMacros.h>
#include <TIPattern.hxx>

#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"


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

#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/time.h>

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace Cosmos;

namespace {
    bool systemFail = false;
    // Set the environment variable GXPatternLoaderTestHUT_DEBUG before executing the test. (e.g., $ setenv GXPatternLoaderTestHUT_DEBUG 0x1; GXPatternLoaderTestLIB.ut)
    unsigned int hut_debug_code = 0;
    const int32 ENABLE_GXSystemCheckTest           = 0x00000001;
    const int32 ENABLE_GXPatternLoaderTest         = 0x00000002;
    const int32 ENABLE_GXPatternLoaderMSPGTest     = 0x00000004;
    const int32 ENABLE_GXPatternLoaderKapTest      = 0x00000008;
    const int32 ENABLE_GXPatternLoaderDecodeTest   = 0x00000010;
    const int32 ENABLE_GXPatternLoaderCheckModLoad = 0x00000020;
    const int32 ENABLE_GXPatternIncEditTest        = 0x00000040;
    const int32 ENABLE_GXPatternLoaderDR8Test      = 0x00000080;
    const int32 ENABLE_GXPatternLoaderDR3Test      = 0x00000100;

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

const char *SetupNames[] = {
	"DIGSetup1"
};


const unsigned int MaxPatternPerSetup = 7;
struct PatternLoadInfoStruct {
    char PatName[256];
    bool ExpectedResult;
    unsigned int ExpectedCount;
    
};

const unsigned int Setup2offset = 7;
const unsigned int MaxPatternPerSetup2 = 2;
const unsigned int TotalPats = MaxPatternPerSetup+MaxPatternPerSetup2;
PatternLoadInfoStruct PatternLoaderPatternInfo[TotalPats] = {
      { "DIGFormats", true, 2620041 },
      { "DIGPat1", true, 6 },
      { "DIGPat128", true, 4783469 },
      { "DIGPat8kminus1", true, 5728447 },
      { "DIGPat10k", true, 22422 },
      { "DIGPat7Blocks", true, 112110 },
      { "MSDIAllFormatJSRI", true, 539},
      { "JumpPatMS", true, 0 },
      { "PatMS", true, 0 },
};


PatternLoadInfoStruct KapPatternLoaderPatternInfo[] = {
      { "GXKapPatTest"},
      { "GXPatKap" },
};
const unsigned int NumKapPats = sizeof(KapPatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);


PatternLoadInfoStruct DecodePatErrorInfo[] = {
      { "DIGPatDecode"}
};
const unsigned int NumDecodePats = sizeof(DecodePatErrorInfo) / sizeof(PatternLoadInfoStruct);

PatternLoadInfoStruct DR8PatternLoaderPatternInfo[] = {
      { "DIGPatDR8"},
};
const unsigned int NumDR8Pats = sizeof(DR8PatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);

PatternLoadInfoStruct DR3PatternLoaderPatternInfo[] = {
      { "DIGPatDR3"},
};
const unsigned int NumDR3Pats = sizeof(DR3PatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);


// *****************************************************************************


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

// ---------------------------------------------------------------------------

// This should be the 2nd TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("GXPatternLoaderTestHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "GXPatternLoaderTestHUT_DEBUG (input string) : " << HUT_DEBUG_STRING 
                  << " - hut_debug_code = " << hut_debug_code << " (0x" 
                  << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_GXSystemCheckTest",           ENABLE_GXSystemCheckTest            },
            { "ENABLE_GXPatternLoaderTest",         ENABLE_GXPatternLoaderTest          },
            { "ENABLE_GXPatternLoaderMSPGTest",     ENABLE_GXPatternLoaderMSPGTest      },
            { "ENABLE_GXPatternLoaderKapTest",      ENABLE_GXPatternLoaderKapTest       },
            { "ENABLE_GXPatternLoaderDecodeTest",   ENABLE_GXPatternLoaderDecodeTest       },
            { "ENABLE_GXPatternLoaderCheckModLoad", ENABLE_GXPatternLoaderCheckModLoad  },
            { "ENABLE_GXIncEditTest",               ENABLE_GXPatternIncEditTest  },
            { "ENABLE_GXPatternLoaderDR8Test",      ENABLE_GXPatternLoaderDR8Test  },
            { "ENABLE_GXPatternLoaderDR3Test",      ENABLE_GXPatternLoaderDR3Test  }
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
} // TEST (SetGlobalDebugEnvironment)

//----------------------------------------------------------------------------

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

void CheckPatternMemoryInfo(std::string patName, 
			    unsigned int slot, 
			    std::vector<unsigned int > chansToDump,
			    const char* subname,
			    bool displayVecLocs,
			    int domainId = 0,
			    int dataRatio = 1)
{

    IMPORT_UT_CONTEXT();

    UTLDigitalSlice digSlice(domainId,dataRatio);
    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(patName.c_str(), digSlice);
    CHECK(patlv != NULL);
    unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs = patlv->GetPatternSize();

    // Dump Segment 1 for Pattern
    std::string seg1DumpName(patName);
    if (subname != NULL)
	seg1DumpName += "_Seg1"+ std::string(subname) + ".dump";
    else
	seg1DumpName += "_Seg1.dump";
    FILE *fp = fopen(seg1DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 1, parStartAddr, parNumVecs, chansToDump, displayVecLocs);
    fclose(fp);

    // Dump Segment 2 for Pattern
    std::string seg2DumpName(patName);
    if (subname != NULL)
	seg2DumpName += "_Seg2"+ std::string(subname) + ".dump";
    else
	seg2DumpName += "_Seg2.dump";

    fp = fopen(seg2DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 2, parStartAddr, parNumVecs, chansToDump, displayVecLocs);
    fclose(fp);

    // Dump Segment 3 for Pattern
    std::string seg3DumpName(patName);
    if (subname != NULL)
	seg3DumpName += "_Seg3"+ std::string(subname) + ".dump";
    else
	seg3DumpName += "_Seg3.dump";
    fp = fopen(seg3DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 3" << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 3, parStartAddr, parNumVecs, chansToDump, displayVecLocs);
    fclose(fp);

    // compare the pattern memory for first segment
    std::string parSeg1diffCmd;
    parSeg1diffCmd.clear();
    parSeg1diffCmd += "diff -q ";
    parSeg1diffCmd += seg1DumpName;
    parSeg1diffCmd += " ";
    parSeg1diffCmd += seg1DumpName;
    parSeg1diffCmd += ".gold";

    std::string parSeg2diffCmd;
    parSeg2diffCmd.clear();
    parSeg2diffCmd += "diff -q ";
    parSeg2diffCmd += seg2DumpName;
    parSeg2diffCmd += " ";
    parSeg2diffCmd += seg2DumpName;
    parSeg2diffCmd += ".gold";

    std::string parSeg3diffCmd;
    parSeg3diffCmd += "diff -q ";
    parSeg3diffCmd += seg3DumpName;
    parSeg3diffCmd += " ";
    parSeg3diffCmd += seg3DumpName;
    parSeg3diffCmd += ".gold";

    CHECK(system(parSeg1diffCmd.c_str()) == 0);
    CHECK(system(parSeg2diffCmd.c_str()) == 0);
    CHECK(system(parSeg3diffCmd.c_str()) == 0);
    

}


int32 getTotalCycleCountFunc(const PinML& pins)
{
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.SetFilter(GX::GXDigitalSupport::GetGXHWAttrFilter());
    const LTXC::Core::Resource myRsrcs(ipins.GetFilteredTesterBusResource());
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    const int regAddr = LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB;
    int32 val = reg.read(regAddr);
    return val;
}

// #define TESTReadDMA_INTERRUPT 1

#if defined(TESTReadDMA_INTERRUPT)
TEST(ReadDMAIterrupt)
{
    std::cout << "DMA Interrupt Test " << std::endl;
    PinML pins("AllPins");

    utl_IPinML iPins= UTL_GetInternalPinML(pins);
    // Disable NULL_PINS and pins not of this hwType
    Core::Resource patRsrc = iPins.GetFilteredTesterBusResource();

    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());
    std::vector<unsigned int> buffer;
    int dmaLength = 200000000;
    buffer.resize(dmaLength);
    
    for (LTXC::Core::SegmentRsrcIter segItr(patRsrc); !segItr.atEnd(); ++segItr) {
        
        // loop to recover from dma interrupt
        long long TryLimit = 3;
        ArrayOfInt dmaBuffer((int *)buffer.data(),  dmaLength, false);
        
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                
                LTXC::Core::Resource rsrc(segItr.getFirstResourceItem());
                
                int slot = rsrc.getSlotId();
                int site = rsrc.getSiteId();
                reg.setResource(rsrc);
                reg.dmaRead(LTXC::PHX_GX1::SEG1::CPIN::SBUS_LFSR, dmaBuffer);
                std::cout << "DMARead succeeded, read = " << dmaBuffer.size() << " words of data " << std::endl;
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt &err) {
                std::cout << "DmaRead interrupted , retrying tryCount = " << tryCount << std::endl;
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
    }
}

#else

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

TEST(GXPatternLoaderTest)
{
    if ((!(hut_debug_code & ENABLE_GXPatternLoaderTest)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternLoaderTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternLoaderTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

	UnitTestSetupObjects setupObjects("DIGTest__0", "Mask1", "diag_levels", "DIGSetup1");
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

	    DIGITAL.SetTimeout(20);
	    TMResultM resultM;


	    // Run the patterns once before modifying them
	    for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {

		// run the pattern a verify if passes, this loads and executes the pattern.
		resultM =  DIGITAL.TestPattern(StringS(PatternLoaderPatternInfo[ii].PatName), true, TM_PASS);
		CHECK_EQUAL (TM_PASS,resultM);
		Breakpoint("AfterBurst1");
	    }

	    
	    // Clear the Pattern memory

	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < MaxPatternPerSetup; pindex++ ) {

		UTLDigitalSlice digSlice(0,1);
		GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(PatternLoaderPatternInfo[pindex].PatName, digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		GX_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");
	    
	    
	    // Modify the patterns and run them to cause them to be reloaded.
	    for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {

		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(StringS(PatternLoaderPatternInfo[ii].PatName));
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 4"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
		CHECK_EQUAL(bstatus, true);
		// run the pattern a verify if passes, this loads and executes the pattern.
		resultM =  DIGITAL.TestPattern(StringS(PatternLoaderPatternInfo[ii].PatName), true, TM_PASS);
		CHECK_EQUAL (TM_PASS,resultM);

		unsigned int patCount = getTotalCycleCountFunc(pins);
		CHECK_EQUAL (patCount, PatternLoaderPatternInfo[ii].ExpectedCount);

		Breakpoint("AfterBurst2");
	    }



	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		
		for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {
		    CheckPatternMemoryInfo(PatternLoaderPatternInfo[ii].PatName, slot, segChanToDumpMap[slot], NULL, false);
		}
	    }

	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXPatternLoaderTest)" << endl << endl;
}

// ---------------------------------------------------------------------------

TEST(GXPatternLoaderMSPGTest)
{
    if ((!(hut_debug_code & ENABLE_GXPatternLoaderMSPGTest)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternLoaderMSPGTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternLoaderMSPGTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1");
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

	    DIGITAL.SetTimeout(2);
	    TMResultM resultsM;

	    // Run the patterns before clearing memory
	    TMResultM resultM;
            DIGITAL.StartPattern(StringS("JumpBurstMS"));
            resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
	    Breakpoint("AfterBurstMS");

	    // clear the pattern memory before loading the patterns (memory for JumpBurstMS and PatMS
	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < MaxPatternPerSetup2; pindex++ ) {

		UTLDigitalSlice digSlice(0,1);
		GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(PatternLoaderPatternInfo[Setup2offset+pindex].PatName, digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		GX_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");
	    

	    DIGITAL.SetTimeout(10);

	    // modify data in the pattern to cause it to be loaded.
	    UTL::Pattern pat1(StringS("JumpPatMS"));
	    CHECK_EQUAL(pat1.Valid(), true);
	    bool bstatus = pat1.SetMicroInstruction(0, StringS("RPT 337"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat1.SetMicroInstruction(0, StringS("RPT 336"));
	    CHECK_EQUAL(bstatus, true);
	    UTL::Pattern pat2(StringS("PatMS"));
	    CHECK_EQUAL(pat2.Valid(), true);
	    bstatus = pat2.SetMicroInstruction(10, StringS("RPT 101"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstruction(10, StringS("RPT 100"));
	    CHECK_EQUAL(bstatus, true);


            cout << "-------------------------------" << endl;
            cout << "  Performing StartPattern(JumpBurstMS) with Jump to MSPG pattern" << endl;
            cout << "-------------------------------" << endl;
            DIGITAL.StartPattern(StringS("JumpBurstMS"));
            resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
	    //            CHECK(resultM == TM_FAIL);
	    Breakpoint("AfterBurstMS");



	    // read the data that was loaded into the pattern memory and verify it is correct.

	    std::streambuf *psbuf, *backup;
	    std::ofstream filestr;
	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;

		for ( unsigned int ii = Setup2offset; ii < Setup2offset+MaxPatternPerSetup2; ii++ ) {
		    if ( strcmp(PatternLoaderPatternInfo[ii].PatName, "") == 0 )
			continue;
		    
		    CheckPatternMemoryInfo(PatternLoaderPatternInfo[ii].PatName, slot,
					 segChanToDumpMap[slot], NULL, false);
		    
		}
	    }

            DIGITAL.AbortPattern();

	}

	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXPatternLoaderMSPGTest)" << endl << endl;
}

// ---------------------------------------------------------------------------

TEST(GXPatternLoaderKapTest)
{
    if ((!(hut_debug_code & ENABLE_GXPatternLoaderKapTest)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternLoaderKapTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternLoaderKapTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup1Kap");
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
	    TMResultM resultM;
	    TMResultM resultsM;

            DIGITAL.ClearActiveKeepAlivePattern();
	    resultM =  DIGITAL.TestPattern(StringS("GXKapPatTest"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");

	    // clear the pattern memory before loading the patterns (memory for JumpBurstMS and PatMS
	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < NumKapPats; pindex++ ) {

		UTLDigitalSlice digSlice(0,1);
		GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(KapPatternLoaderPatternInfo[pindex].PatName, digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		GX_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");


            DIGITAL.SetActiveKeepAlivePattern(Pattern("GXPatKap"));

	    // Modify the patterns and run them to cause the pattern to be loaded.
	    for ( unsigned int ii = 0; ii < NumKapPats; ii++ ) {

		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(StringS(KapPatternLoaderPatternInfo[ii].PatName));
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 6"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
		CHECK_EQUAL(bstatus, true);
		// run the pattern a verify if passes, this loads and executes the pattern.
	    }

	    resultM =  DIGITAL.TestPattern(StringS("GXKapPatTest"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("After Modify");


            DIGITAL.ClearActiveKeepAlivePattern();
            DIGITAL.AbortPattern();

	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		
		for ( unsigned int ii = 0; ii < NumKapPats; ii++ ) {
		    CheckPatternMemoryInfo(KapPatternLoaderPatternInfo[ii].PatName, slot, segChanToDumpMap[slot], NULL, false);
		}
	    }
	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXPatternLoaderKapTest)" << endl << endl;
}



TEST(GXPatternLoaderDEC0DETest)
{
    if ((!(hut_debug_code & ENABLE_GXPatternLoaderDecodeTest)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternLoaderDecodeTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternLoaderDecodeTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetupDecode");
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
	    TMResultM resultM;
	    TMResultM resultsM;

	    resultM =  DIGITAL.TestPattern(StringS(DecodePatErrorInfo[0].PatName), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");


	    // clear the pattern memory before loading the patterns.
	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < NumDecodePats; pindex++ ) {

		UTLDigitalSlice digSlice(0,1);
		GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(DecodePatErrorInfo[pindex].PatName, digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		GX_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");


	    // Modify the patterns and run them to cause the pattern to be loaded.
	    for ( unsigned int ii = 0; ii < NumDecodePats; ii++ ) {

		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(StringS(DecodePatErrorInfo[ii].PatName));
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 6"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
		CHECK_EQUAL(bstatus, true);

		// run the pattern a verify if passes, this loads and executes the pattern.
		resultM =  DIGITAL.TestPattern(StringS(DecodePatErrorInfo[ii].PatName), true, TM_PASS);
		CHECK_EQUAL (TM_PASS,resultM);
		Breakpoint("After Modify DecodePat");
	    }


	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		
		for ( unsigned int ii = 0; ii < NumDecodePats; ii++ ) {
		    CheckPatternMemoryInfo(DecodePatErrorInfo[ii].PatName, slot, segChanToDumpMap[slot], NULL, true);
		}
	    }
	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXPatternLoaderDecodeTest)" << endl << endl;
}




// ---------------------------------------------------------------------------

// This check is used to make sure loading on non modulo 8 boundaries is working correctly.
// The pattern initially contains 8 blocks of data where the first 7 are full blocks. The
// test will delete one vector out of each of the 7 full blocks to make there sizes be:
// which will cause the blocks to all be loaded at differnt mod locations.
TEST(GXPatternLoaderCheckModLoad)
{
    if ((!(hut_debug_code & ENABLE_GXPatternLoaderCheckModLoad)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternLoaderCheckModLoad)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternLoaderCheckModLoad)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
	PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

	UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1", "diag_levels", "DIGSetup2");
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

	    DIGITAL.SetTimeout(10);
	    TMResultM resultM;

	    EVO_TIPattern *tipat = (EVO_TIPattern*) TR_FindSymbol ( "DIGPatBlocksModBoundaries", EV_TI_PATTERN);
	    CHECK(tipat != NULL);
	    
	    PatternLV* generic_patlv = tipat->GetGenericPatternLVI(0);
	    CHECK(generic_patlv != NULL);
	    
	    UTL::Pattern pat(StringS("DIGPatBlocksModBoundaries"));
	    CHECK_EQUAL(pat.Valid(), true);
	    bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 7"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat.SetMicroInstruction(0, StringS("RPT 8"));
	    CHECK_EQUAL(bstatus, true);
	    

	    // Run the pattern once before deleteing the vectors.
	    resultM =  DIGITAL.TestPattern(StringS("DIGPatBlocksModBoundaries"), true, TM_PASS);
	    Breakpoint("AfterBoundariesLoad1");
	    int32 initialCount = getTotalCycleCountFunc(pins);

	    
	    // Clear the Pattern memory
	    UTLDigitalSlice digSlice(0,1);
	    GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV("DIGPatBlocksModBoundaries", digSlice);
	    CHECK(patlv1 != NULL);
	    unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
	    unsigned int parNumVecs1 = patlv1->GetPatternSize();
	    //	    printf ("PatternSize before delete = %d, src pattern size = %d\n", parNumVecs1, generic_patlv->GetPatternSize());
	    
	    // clear the pattern memory before loading the patterns
	    cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs1 << endl;
	    Breakpoint("BeforeClearPatMem");
	    GX_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs1, slotList, segChanToDumpMap);
	    Breakpoint("AfterClearPatMem");
	    
	    
	    DIGITAL.SetTimeout(2);
	    // Modify the patterns and run them to cause them to be reloaded.
	    
	    // modify data in the pattern to cause it to be loaded.

	    int istatus = 0;
	    istatus = generic_patlv->DeleteVector(8191, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*2, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*3, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*4, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*5, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*6, 1);
	    CHECK(istatus == 0);

	    istatus = generic_patlv->DeleteVector(8191*7, 1);
	    CHECK(istatus == 0);


	    // run the pattern a verify if passes, this loads and executes the pattern.
	    resultM =  DIGITAL.TestPattern(StringS("DIGPatBlocksModBoundaries"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBoundariesLoad2");
	    int32 modCount = getTotalCycleCountFunc(pins);
	    printf ("initialCount = %d, ModCount = %d \n", initialCount, modCount);
	    CHECK (modCount == initialCount-106);

	    unsigned int parNumVecs2 = patlv1->GetPatternSize();
	    printf ("PatternSize after delete = %d, src pattern size = %d\n", parNumVecs1, generic_patlv->GetPatternSize());
	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		CheckPatternMemoryInfo("DIGPatBlocksModBoundaries", slot, segChanToDumpMap[slot], NULL, true);
	    }

	    // put the original pattern back (revert the pattern object to the original upf file contents).
	    const char* upfPath = tipat->GetOrigEpfPathName();
	    CHECK(upfPath != NULL);
	    const char* unoPath = tipat->GetEvoPathName();
	    CHECK(unoPath != NULL);
	    const char* fileName = tipat->GetFileName();
	    CHECK(fileName != NULL);
	    EV_Cpgid cpgid = tipat->GetCpgid();
	    const char* pgname = cpgid.GetName();

	    istatus = tipat->RemapPattern(upfPath, unoPath, fileName, pgname, 0);
	    CHECK(istatus == 0);

	    // Run the pattern once before deleteing the vectors.
	    resultM =  DIGITAL.TestPattern(StringS("DIGPatBlocksModBoundaries"), true, TM_PASS);
	    Breakpoint("AfterBoundariesLoad3");

	    int32 modCount2 = getTotalCycleCountFunc(pins);
	    printf ("initialCount = %d, ModCount2 = %d \n", initialCount, modCount2);
	    CHECK (modCount2 == initialCount);

	    unsigned int parNumVecs3 = patlv1->GetPatternSize();
	    printf ("PatternSize after Remap = %d, src pattern size = %d\n", parNumVecs1, generic_patlv->GetPatternSize());

	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		CheckPatternMemoryInfo("DIGPatBlocksModBoundaries", slot, segChanToDumpMap[slot], "Orig", true);
	    }


	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXPatternLoaderCheckModLoad)" << endl << endl;
}


TEST(GXPatternLoaderDR8Test)
{
    if ((!(hut_debug_code & ENABLE_GXPatternLoaderDR8Test)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternLoaderDR8Test)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternLoaderDR8Test)" << endl;

    try {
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
	    TMResultM resultM;
	    TMResultM resultsM;

            DIGITAL.ClearActiveKeepAlivePattern();
	    resultM =  DIGITAL.TestPattern(StringS("DIGPatDR8"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");



	    // clear the pattern memory before loading the patterns.
	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < NumDR8Pats; pindex++ ) {

		UTLDigitalSlice digSlice(0,8);
		GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(DR8PatternLoaderPatternInfo[pindex].PatName, digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		GX_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");



	    // Modify the pattern and run them to cause the pattern to be loaded.
	    for ( unsigned int ii = 0; ii < NumDR8Pats; ii++ ) {

		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(StringS(DR8PatternLoaderPatternInfo[ii].PatName));
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 6"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS("RPT 5"));
		CHECK_EQUAL(bstatus, true);
		// run the pattern a verify if passes, this loads and executes the pattern.
	    }

	    resultM =  DIGITAL.TestPattern(StringS("DIGPatDR8"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("After Modify");
	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		
		for ( unsigned int ii = 0; ii < NumDR8Pats; ii++ ) {
		    CheckPatternMemoryInfo(DR8PatternLoaderPatternInfo[ii].PatName, slot, segChanToDumpMap[slot], NULL, false, 0, 8);
		}
	    }
	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXPatternLoaderDR8Test)" << endl << endl;
}



TEST(GXPatternLoaderDR3Test)
{
    if ((!(hut_debug_code & ENABLE_GXPatternLoaderDR3Test)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternLoaderDR3Test)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternLoaderDR3Test)" << endl;

    try {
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
	    TMResultM resultM;
	    TMResultM resultsM;

            DIGITAL.ClearActiveKeepAlivePattern();
	    resultM =  DIGITAL.TestPattern(StringS("DIGPatDR3"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");


	    // clear the pattern memory before loading the patterns.
	    Breakpoint("BeforeClearPatMem");
	    for ( unsigned int pindex = 0; pindex < NumDR3Pats; pindex++ ) {

		UTLDigitalSlice digSlice(0,3);
		GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(DR3PatternLoaderPatternInfo[pindex].PatName, digSlice);
		CHECK(patlv1 != NULL);
		unsigned int parStartAddr1 =   (patlv1->GetParallelPhysicalAddress()/64) * 8;
		unsigned int parNumVecs = patlv1->GetPatternSize();
	    
		// clear the pattern memory before loading the patterns
		cout << "Clearing memory from " << parStartAddr1 << " to " << parStartAddr1+parNumVecs << endl;
		GX_PatternLV::ClearPatternMemory(pins, parStartAddr1 , parNumVecs, slotList, segChanToDumpMap);
	    }
	    Breakpoint("AfterClearPatMem");


	    // Modify the pattern and run them to cause the pattern to be loaded.
	    for ( unsigned int ii = 0; ii < NumDR3Pats; ii++ ) {

		// modify data in the pattern to cause it to be loaded.
		UTL::Pattern pat(StringS(DR3PatternLoaderPatternInfo[ii].PatName));
		CHECK_EQUAL(pat.Valid(), true);
		bool bstatus = pat.SetMicroInstruction(0, StringS("RPT 6"));
		CHECK_EQUAL(bstatus, true);
		bstatus = pat.SetMicroInstruction(0, StringS(""));
		CHECK_EQUAL(bstatus, true);
		// run the pattern a verify if passes, this loads and executes the pattern.
	    }

	    resultM =  DIGITAL.TestPattern(StringS("DIGPatDR3"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("After Modify");
	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		
		for ( unsigned int ii = 0; ii < NumDR3Pats; ii++ ) {
		    CheckPatternMemoryInfo(DR3PatternLoaderPatternInfo[ii].PatName, slot, segChanToDumpMap[slot], NULL, false, 0, 3);		}
	    }
	}
	ev_RunTime.Zap(TRUE);
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXPatternLoaderDR3Test)" << endl << endl;
}


enum XSEditOp {
    EditInsertVec,
    EditDeleteVec,
    EditVector,
    EditDeleteLabels,
    EditAddLabel,
    EditNone,
};


struct PatEditOperation {
    XSEditOp     Operation;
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
    { { "DIGPat128" ,true} , 4783469, 44,
      {
      { EditVector, 2, 1, "111111111111XXXXXXXXXXXX111111111111XXXXXXXXXXXX111111XXXXXXCCCC", NULL, NULL, true, true },   // modify Aliases on 1 vector
      { EditVector, 6, 1, "100011100001LLLLHHHLLLLH000100001011LLLHLLLLHLHH111000HHHLLLCCCC", NULL, NULL, false, true },   // modify Aliases on 1 vector, make it fail
      { EditVector, 6, 1, "001100011100LLHHLLLHHHLL001000100001LLHLLLHLLLLH001100LLHHLLCCCC", NULL, NULL, true, true },   // modify Aliases on 1 vector, pass again
      { EditVector, 8, 1, NULL, NULL, "T1",  true, true},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 5, 1, NULL, "rpt 10", NULL,  true, true, 9},                                                                                                                        // modify micro-instruction  on 1 vector
      { EditInsertVec, 15, 11, "000111000011LLLHHHLLLLHH001000010110LLHLLLLHLHHLXXXXXX101010CCCC", NULL, "T2",  true, true },
      { EditDeleteVec, 15, 6, NULL, NULL, NULL,  true, true},
      { EditVector, 4, 1, NULL, "rpt 100", NULL,  true, true, 96},  
      { EditInsertVec, 20, 41, "101001100011XXHLLHHLLLHH101001000100HXHLLHLLLHLLHHLLHH110011CCCC", NULL, "T2",  true, true },
      { EditVector, 22, 1, NULL, "LoopA 100", NULL,  true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 25, 1, NULL, "EndLoopA",  NULL,  true, true, 396},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 28, 1, NULL, "LoopB 50",  NULL,  true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 31, 1, NULL, "EndLoopB",  NULL,  true, true, 196},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 26, 1, NULL, "SetFlag(F1)",  NULL,  true, true},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 28, 1, NULL, "CLoopB 50",  NULL,  true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 31, 1, NULL, "CEndLoopB F1",  NULL,  true, true},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 22, 1, NULL, "Nop",  NULL,  true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 25, 1, NULL, "Nop",  NULL,  true, true, -396},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 23, 1, NULL, "rpt 500000", NULL,  true, true, 499999},  
      { EditVector, 23, 1, NULL, "Nop",  NULL,  true, true, -499999},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 23, 1, NULL, "rpt 100000", NULL,  true, true, 99999},  
      { EditVector, 23, 1, NULL, "Nop",  NULL,  true, true, -99999},                                                                                                                            // modify WFTref on 1 vector
      { EditDeleteVec, 4, 1, NULL, NULL, NULL,  true, true, -99},
      { EditInsertVec, 40, 100, "000000010000LLLLLLLHLLLL000000001100LLLLLLLLHHLLLLLLHL000010CCCC", NULL, "T2",  true, true },   // modify Aliases on 1 vector
      { EditVector, 10, 1, NULL, "Nop", NULL,  true, true},                                                                                                                   // modify micro-instruction  on 1 vector
      { EditVector, 25, 1, NULL, "Nop", NULL,  true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 27, 1, NULL, "Nop", NULL,  true, false},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 30, 1, NULL, "Nop", NULL,  true, true, -196},                                                                                                                            // modify WFTref on 1 vector
      { EditDeleteLabels, 0, 1, NULL, NULL, NULL,  true, true},
      { EditInsertVec, 4, 1, "101001100011XXHLLHHLLLHH101001000100HXHLLHLLLHLLHHLLHH110011CCCC", NULL, "T2",  true, true },   // modify Aliases on 1 vector
      { EditVector, 5, 1, NULL, "Nop", NULL,  true, true, -9},                                                                                                                            // modify WFTref on 1 vector
      { EditVector, 4, 1, NULL, "rpt 100", NULL,  true, true, 99},  
      { EditVector, 100, 1, NULL, "rpt 200000", NULL,  true, true, 199999},  
      { EditVector, 120, 1, NULL, "rpt 1000", NULL,  true, true, 999},  
      { EditVector, 80, 1, NULL, "rpt 3000", NULL,  true, true, 2999},  
      { EditVector, 2, 1, "000000000000LLLLLLLLLLLL000000000000LLLLLLLLLLLLXXXXXX000000CCCC", NULL, NULL,  true, true },   // modify Aliases on 1 vector
      { EditAddLabel, 0, 1,  "cpm0vlS", NULL, NULL,  true, true},
      { EditVector, 100, 1, NULL, "Nop", NULL,  true, true, -199999},                                                                                                                   // modify micro-instruction  on 1 vector
      { EditVector, 80, 1, NULL, "Nop", NULL,  true, true, -2999},                                                                                                                   // modify micro-instruction  on 1 vector
      { EditVector, 101, 1, "011110100110LHHHXXHLLHHL110110100101HHLHHXHLLHLLLHLHLH010101CCCC", NULL, NULL,  false, true },   // modify Aliases on 1 vector
      { EditDeleteVec, 20, 141, NULL, NULL, NULL,  true, true, -999},
      { EditVector, 4, 1, "010011000111XHLLHHLLLHHH010010001000XHLLHLLLHLLL101010XXXXXXCCCC", "RPT 4", "T0",  true, true, -96},  
      { EditVector, 8, 1, NULL, NULL, "T0",  true, true},                                                                                                                            // modify WFTref on 1 vector
      { EditDeleteVec, 15, 5, NULL, NULL, NULL,  true, true},
      },
    },
};

PatEditStruct patModData2[] = {
    { { "DIGPatDR8" ,true} , 20672, 2,
      {
	  { EditInsertVec, 2, 1, "00000000 00000000 00000000 00000000 00000000 00000000 00000001 00000010 00000100 10001000 01010000 00100000          LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLH LLLLLLHL LLLLLHLL HLLLHLLL LHLHLLLL LLHLLLLL          01100000 01100000 10010000 10010000 00001000 00001000 00000100 00000100 00000010 00000010 00000001 00000001          LHHLLLLL LHHLLLLL HLLHLLLL HLLHLLLL LLLLHLLL LLLLHLLL LLLLLHLL LLLLLHLL LLLLLLHL LLLLLLHL LLLLLLLH LLLLLLLH            00000000 00000000 00000000 00000000 00000000 00000000 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL        CCCCCCCC CCCCCCCC CCCCCCCC CCCCCCCC", NULL, "", true, true },   // insert vector into a full block
	  { EditDeleteVec, 2, 1, NULL, NULL, NULL,  true, true},
      }
    },
};

PatEditStruct patModData3[] = {
    { { "DIGPatDR3" ,true} , 9975, 2,
      {
	  { EditInsertVec, 2, 1, "010 010 010 010 010 010 010 010 010 010 010 010     LXX LXX LXX LXX LXX LXX LXX LXX LXX LXX LXX LXX     010 010 010 010 010 010 010 010 010 010 010 010     LXX LXX LXX LXX LXX LXX LXX LXX LXX LXX LXX LXX     X10 X10 X10 X10 X10 X10 0XX 0XX 0XX 0XX 0XX 0XX     CCC CCC CCC CCC", NULL, "", true, true },   // insert vector into a full block
	  { EditDeleteVec, 2, 1, NULL, NULL, NULL,  true, true},
      }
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

void TestGXPatternLoad(const char* testName, const char* testGroupName, const char* patSetupName, int numPatterns, PatEditStruct* patModData, int dataRatio =1)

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
    UnitTestSetupObjects setupObjects(testGroupName, "Mask1", "diag_levels", patSetupName);

    CHECK(setupObjects.Valid());
    {
        TMResultM resultsM;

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

	    UTLDigitalSlice digSlice(0,dataRatio);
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
			expectedCount += (patModData[patIndex].PatOperation[editIndex].numVecs)*dataRatio;
		    }
		    break;
		case EditDeleteVec:
		    {
			cout << "  Modify " << PatName << " vec = " << patModData[patIndex].PatOperation[editIndex].vecOffset << ", DeleteVector num vectors = " << patModData[patIndex].PatOperation[editIndex].numVecs << endl;
			int istatus =  generic_patlv->DeleteVector(patModData[patIndex].PatOperation[editIndex].vecOffset, patModData[patIndex].PatOperation[editIndex].numVecs);
			CHECK(istatus==0);
			expectedCount -= (patModData[patIndex].PatOperation[editIndex].numVecs)*dataRatio;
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
		    
		    if (patModData[patIndex].patData.ExpectedResult && resultM != TM_PASS) {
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


TEST(GXPatternIncEditTest)
{
    if ((!(hut_debug_code & ENABLE_GXPatternIncEditTest)) || (systemFail)) {
	cout << endl << "Skipping TEST(GXPatternIncEditTest)" << endl << endl;
	return;
    }
    cout << endl << "Start of TEST(GXPatternIncEditTest)" << endl;

    TestGXPatternLoad("GXPatternIncEditTest","Flow1_OnStart_0_0__0", "DIGSetup1", EV_DIM(patModData), patModData);
    TestGXPatternLoad("GXPatternIncEditTestDR8","Flow1_OnStart_0_0__0", "DIGSetupDR8", EV_DIM(patModData2), patModData2, 8);
    TestGXPatternLoad("GXPatternIncEditTestDR3","Flow1_OnStart_0_0__0", "DIGSetupDR3", EV_DIM(patModData3), patModData3, 3);
}


#endif




