////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Jennifer Luo
// Module:      GXMtdPatternLoaderHUTLIB.cpp
//
// Description:
//  Hardware unit test for testing GX MTD pattern loader operation.
//
////////////////////////////////////////////////////////////////////////////////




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
#include "TIPattern.hxx"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace Cosmos;
// #define debugOuptput

const char *SetupNames[] = {
	"MTD2_PatSetupA"
};

const unsigned int MaxPatternPerSetup = 1;
struct PatternLoadInfoStruct {
    char PatName[256];
} PatternLoaderPatternInfo[MaxPatternPerSetup] = {

    { "MTD2_PatA" }
};

struct PatternLoadInfoStruct MTDScanPatternInfo[1] = {
    { "MTDScan_Pat" }
};

// *****************************************************************************

namespace {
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

// ---------------------------------------------------------------------------

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

// ---------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// ---------------------------------------------------------------------------

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    OpVar var("EnaSystemCheck");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false)) {
        cout << endl << endl << "Skipping TEST(GXSystemCheckTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(GXSystemCheckTest)" << endl;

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
bool IsDebug() {
	static bool debug = !!::getenv("DIGITAL_DEBUG");
	return debug;
}


void CheckPatternMemoryInfo(std::string patName, unsigned int slot,
			    std::vector<unsigned int > chansToDump)
{


    IMPORT_UT_CONTEXT();

    UTL::Pattern pat(patName.c_str());
    UTLPatternSupport patSupport(pat.GetIdentifier());
    int domainId = patSupport.GetDomainId(0);

    UTLDigitalSlice digSlice_d1(domainId,1);
    GX_PatternLV* patlv_d1 = GX_PatternLV::GetPatternLV(patName.c_str(), digSlice_d1);
    CHECK(patlv_d1 != NULL);
    if (patlv_d1 == NULL) return;

    unsigned int parStartAddr_d1 =   (patlv_d1->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs_d1 = patlv_d1->GetPatternSize();

    // Dump Segment 1 for Pattern
    std::string seg1DumpName(patName);
    seg1DumpName += "_Seg1.dump";
    FILE* fp = fopen(seg1DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 1, parStartAddr_d1, parNumVecs_d1, chansToDump);
    fclose(fp);

    // segment 2 is on domain index 2
    domainId = patSupport.GetDomainId(2);
    UTLDigitalSlice digSlice_d2(domainId,1);
    GX_PatternLV* patlv_d2 = GX_PatternLV::GetPatternLV(patName.c_str(), digSlice_d2);
    CHECK(patlv_d2 != NULL);
    if (patlv_d2 == NULL) return;
    unsigned int parStartAddr_d2 =   (patlv_d2->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs_d2 = patlv_d2->GetPatternSize();

    // Dump Segment 2 for Pattern
    std::string seg2DumpName(patName);
    seg2DumpName += "_Seg2.dump";
    fp = fopen(seg2DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 2, parStartAddr_d2, parNumVecs_d2, chansToDump);
    fclose(fp);

    // Segement 3 is on domain_index 1
    domainId = patSupport.GetDomainId(1);
    UTLDigitalSlice digSlice_d3(domainId,1);
    GX_PatternLV* patlv_d3 = GX_PatternLV::GetPatternLV(patName.c_str(), digSlice_d3);
    CHECK(patlv_d3 != NULL);
    if (patlv_d3 == NULL) return;
    unsigned int parStartAddr_d3 =   (patlv_d3->GetParallelPhysicalAddress()/64) * 8;
    unsigned int parNumVecs_d3 = patlv_d3->GetPatternSize();

    // Dump Segment 3 for Pattern
    std::string seg3DumpName(patName);
    seg3DumpName += "_Seg3.dump";

    fp = fopen(seg3DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp == NULL) return;

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 3" << std::endl;
    GX_PatternLV::DumpPatternMemory(fp, slot, 3, parStartAddr_d3, parNumVecs_d3, chansToDump);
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



void CheckScanPatternMemoryInfo(std::string patName, 
                                unsigned int slot, 
                                int domain_index, 
                                int seg, 
                                std::vector<unsigned int > chansToDump)
{

    IMPORT_UT_CONTEXT();

   //  Get the scan data dump file names and then get the scan data.
    UTL::Pattern pat(patName.c_str());
    UTLPatternSupport patSupport(pat.GetIdentifier());
    int domainId = patSupport.GetDomainId(domain_index);

    UTLDigitalSlice digSlice(domainId, 1);
    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(patName.c_str(), digSlice);
    CHECK(patlv != NULL);
    if (patlv == NULL) return;

    int patlvid = patlv->GetPatternLVId();
    UTLInstrPatVarSupport gxPatlv(patlvid);
    UTLSrcPatVarSupport srcPatlv = gxPatlv.GetSourcePatLV();
    int numScanElements = srcPatlv.GetPatternSize(UTL_ScanBlk);
    int scanNumVecs  = patlv->GetNumPVPGVectorsForScanChainVectors(numScanElements);

    unsigned int scanStartAddr = (patlv->GetScanPhysicalAddress()/64) * 8;

    std::string segScanDumpName(patName);
    segScanDumpName += "_Scan_Seg";
    std::ostringstream oss;
    oss << seg;
    segScanDumpName += oss.str();
    segScanDumpName += ".dump";

    std::cout << "Read scan pattern memory for " << patName << " slot " << slot << " segment " << seg << std::endl;
    FILE *fp = fopen(segScanDumpName.c_str(), "w");
    CHECK(fp != NULL);
    if (fp != NULL) {
	GX_PatternLV::DumpDspMemory(fp, slot, seg, scanStartAddr, scanNumVecs);
	fclose(fp);
    }

    // compare the scan pattern memory for segment 1
    std::string scanSegdiffCmd;

    std::string segScanGoldName(segScanDumpName);
    segScanGoldName += ".gold";

    scanSegdiffCmd += "diff -q ";
    scanSegdiffCmd += segScanDumpName;
    scanSegdiffCmd += " ";
    scanSegdiffCmd += segScanGoldName;
    int diffStatus = system(scanSegdiffCmd.c_str());
    CHECK(diffStatus == 0);

}

void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{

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

static utl_HWAttr& getGx1HwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

static int32 GetGX1CycleCount(const PinML& pins)
{
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(getGx1HwAttr());
    const LTXC::Core::Resource myRsrcs(iPins.GetFilteredTesterBusResource());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    int32 cycleCount = reg.read(LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB);
    return cycleCount;
}

bool VerifyPattern(EVO_TIPattern* tipat, GX_PatternLV* patlv, UTLDigitalSlice digSlice)
{
    tipat->EnableFlexFileSharing();
    bool verifyStatus = patlv->VerifyPattern(digSlice);
    
    EVf_FlexFile* flexfile = tipat->GetSharedFlexFile();
    tipat->DisableFlexFileSharing();
    if (flexfile != NULL) {
        flexfile->CloseFile();
        delete flexfile;
    }
    return verifyStatus;
}


TEST(GXMtdPatternLoaderTest)
{
    OpVar var("EnaGXMtdPatternLoaderTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(GXMtdPatternLoaderTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(GXMtdPatternLoaderTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

        // AllMtdPins : "AllPins_A+AllPins_C+AllPins_D"
        PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);


	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD2_PatSetupA");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {


	    DIGITAL.SetTimeout(2);
	    TMResultM resultM;

	    resultM =  DIGITAL.TestPattern(StringS("MTD2_PatA"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");

	    UTL::Pattern pat2(PatternLoaderPatternInfo[0].PatName);
	    UTLPatternSupport patSupport(pat2.GetIdentifier());
	    int domainId = patSupport.GetDomainId(0);

	    // Clear the Pattern memory
	    UTLDigitalSlice digSlice(domainId,1);
	    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(PatternLoaderPatternInfo[0].PatName, digSlice);
	    CHECK(patlv != NULL);
	    if (patlv == NULL) return;

	    unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
	    unsigned int parNumVecs = patlv->GetPatternSize();
	    
	    GX_PatternLV::ClearPatternMemory(pins, 0, parStartAddr+parNumVecs, slotList, segChanToDumpMap);


	    CHECK_EQUAL(pat2.Valid(), true);
	    bool bstatus = pat2.SetMicroInstructionForDomain(2, StringS("RPT 4"), StringS("D_50M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(2, StringS("RPT 3"), StringS("D_50M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTD2_PatAD_D_50M");
	    bstatus = pat2.SetMicroInstructionForDomain(5, StringS("RPT 10"), StringS("D_100M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(5, StringS("RPT 15"), StringS("D_100M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTD2_PatAD_D_100M");
	    bstatus = pat2.SetMicroInstructionForDomain(10, StringS("RPT 4"), StringS("D_200M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(10, StringS("RPT 5"), StringS("D_200M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTD2_PatAD_D_200M");
	    // run the pattern a verify if passes, this loads and executes the pattern.
	    resultM =  DIGITAL.TestPattern(StringS("MTD2_PatA"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterBurst");


	    std::streambuf *psbuf, *backup;
	    std::ofstream filestr;
	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {

		    CheckPatternMemoryInfo(PatternLoaderPatternInfo[ii].PatName, slot, segChanToDumpMap[slot]);
		}
	    }

	    UTLDigitalSliceIter slice = patSupport.GetDigitalSliceIter();
            for (slice.Begin(); !slice.End(); ++slice) {
                for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {

                    EVO_TIPattern *tipat = (EVO_TIPattern*)TR_FindSymbol(PatternLoaderPatternInfo[ii].PatName, EV_TI_PATTERN);
                    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(PatternLoaderPatternInfo[ii].PatName, *slice);
                    bool verifyStatus = VerifyPattern(tipat, patlv, *slice);
                    CHECK(verifyStatus == true);
                }
            }

            
	}
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);

    cout << "End of TEST(GXMtdPatternLoaderTest)" << endl;
}


TEST(GXMtdScanPatternLoaderTest)
{
    OpVar var("EnaGXMtdScanPatternLoaderTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(GXMtdScanPatternLoaderTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(GXMtdScanPatternLoaderTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

        // AllMtdPins : "AllPins_A+AllPins_C+AllPins_D"
        PinML pins("AllPins");
	std::set<int> slotList;
	std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);

        PinML dom1_pins("D_50M_Pins");
        PinML dom2_pins("D_100M_Pins");
        PinML dom3_pins("D_200M_Pins");
        int numFrames = 291;
        int d1CycPerFrame = 1;
        int d2CycPerFrame = 2;
        int d3CycPerFrame = 4;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);


	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
	UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD2_PatSetupScan");
	CHECK(setupObjects.Valid());
	if (setupObjects.Valid()) {


	    DIGITAL.SetTimeout(2);
	    TMResultM resultM;

	    resultM =  DIGITAL.TestPattern(StringS("MTDScan_Pat"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterScanBurst");

            int32 Dom1cycleCount = GetGX1CycleCount(dom1_pins);
            CHECK_EQUAL(numFrames*d1CycPerFrame, Dom1cycleCount);

            int32 Dom2cycleCount = GetGX1CycleCount(dom2_pins);
            CHECK_EQUAL(numFrames*d2CycPerFrame, Dom2cycleCount);

            int32 Dom3cycleCount = GetGX1CycleCount(dom3_pins);
            CHECK_EQUAL(numFrames*d3CycPerFrame, Dom3cycleCount);


	    UTL::Pattern pat2(MTDScanPatternInfo[0].PatName);
	    UTLPatternSupport patSupport(pat2.GetIdentifier());
	    int domainId = patSupport.GetDomainId(0);

	    // Clear the Pattern memory
	    UTLDigitalSlice digSlice(domainId,1);
	    GX_PatternLV* patlv = GX_PatternLV::GetPatternLV(MTDScanPatternInfo[0].PatName, digSlice);
	    CHECK(patlv != NULL);
	    if (patlv == NULL) return;

	    unsigned int parStartAddr =   (patlv->GetParallelPhysicalAddress()/64) * 8;
	    unsigned int parNumVecs = patlv->GetPatternSize();
	    
	    GX_PatternLV::ClearPatternMemory(pins, 0, parStartAddr+parNumVecs, slotList, segChanToDumpMap);


	    CHECK_EQUAL(pat2.Valid(), true);
	    bool bstatus = pat2.SetMicroInstructionForDomain(2, StringS("RPT 4"), StringS("D_50M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(2, StringS("RPT 3"), StringS("D_50M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTDScan_Pat_D_50M");
	    bstatus = pat2.SetMicroInstructionForDomain(5, StringS("RPT 10"), StringS("D_100M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(5, StringS("RPT 15"), StringS("D_100M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTDScan_Pat_D_100M");
	    bstatus = pat2.SetMicroInstructionForDomain(10, StringS("RPT 4"), StringS("D_200M"));
	    CHECK_EQUAL(bstatus, true);
	    bstatus = pat2.SetMicroInstructionForDomain(10, StringS("RPT 5"), StringS("D_200M"));
	    CHECK_EQUAL(bstatus, true);
	    Breakpoint("AfterModMTDScan_Pat_D_200M");
	    // run the pattern a verify if passes, this loads and executes the pattern.
	    resultM =  DIGITAL.TestPattern(StringS("MTDScan_Pat"), true, TM_PASS);
	    CHECK_EQUAL (TM_PASS,resultM);
	    Breakpoint("AfterScanBurst2");

            Dom1cycleCount = GetGX1CycleCount(dom1_pins);
            CHECK_EQUAL(numFrames*d1CycPerFrame, Dom1cycleCount);

            Dom2cycleCount = GetGX1CycleCount(dom2_pins);
            CHECK_EQUAL(numFrames*d2CycPerFrame, Dom2cycleCount);

            Dom3cycleCount = GetGX1CycleCount(dom3_pins);
            CHECK_EQUAL(numFrames*d3CycPerFrame, Dom3cycleCount);


	    std::streambuf *psbuf, *backup;
	    std::ofstream filestr;
	    
	    unsigned int slotIndex = 0;
	    // Dump pattern memory for each segments and each slot
	    for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter, slotIndex++ ) {
		unsigned int slot = *iter;
		for ( unsigned int ii = 0; ii < MaxPatternPerSetup; ii++ ) {

		    CheckPatternMemoryInfo(MTDScanPatternInfo[ii].PatName, slot, segChanToDumpMap[slot]);
                    CheckScanPatternMemoryInfo(MTDScanPatternInfo[ii].PatName, slot, 1, 3, segChanToDumpMap[slot]);
		}
	    }
	}


    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);

    cout << "End of TEST(GXMtdScanPatternLoaderTest)" << endl;
}


struct DLMtdSliceRec {
    int count;
    int offset;
};

struct DLMtdRec {
    int numSlices;
    DLMtdSliceRec sliceData[5];
};

struct DLPinFailRec {
    int numFails;
    const char* failStr;
};

struct DLRec {
    int count;
    int vecOffset;
    const char* srcFile;
    int srcLine;
    int scanReg;
    int scanBit;
    DLMtdRec mtdRec;
    DLPinFailRec pinFails;
};



struct DLRec dr2288Expect[] = {
    { 17, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{5, 2}, {17, 2}}},        {1,  "................L..............."} },  // [0]
    { 18, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{5, 2}, {18, 2}}},        {1,  "................L..............."} },  // [1]
    { 19, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{5, 2}, {19, 2}}},        {1,  "................L..............."} },  // [2]
    { 20, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{5, 2}, {20, 2}}},        {1,  "................L..............."} },  // [3]
    { 21, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{6, 2}, {21, 2}}},        {2,  "........L.......L..............."} },  // [4]
    { 22, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{6, 2}, {22, 2}}},        {2,  "........L.......L..............."} },  // [5]
    { 23, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{6, 2}, {23, 2}}},        {2,  "........L.......L..............."} },  // [6]
    { 24, 2, "DIGPatDR2288_Fail", 33, -1, -1, {2, {{6, 2}, {24, 2}}},        {2,  "........L.......L..............."} },  // [7]
    { 49, 6, "DIGPatDR2288_Fail", 39, -1, -1, {2, {{13, 6}, {49, 6}}},       {1,  ".........L......................"} },  // [8]
    { 61, 7, "DIGPatDR2288_Fail", 41, -1, -1, {2, {{16, 7}, {61, 7}}},       {1,  ".........L......................"} },  // [9]
    { 89, 11, "DIGPatDR2288_Fail", 46, -1, -1, {2, {{23, 11}, {89, 11}}},     {1,  "................L..............."} },  // [10]
    { 98, 12, "DIGPatDR2288_Fail", 48, -1, -1, {2, {{25, 12}, {98, 12}}},     {1,  "................L..............."} },  // [11]
    { 107, 13, "DIGPatDR2288_Fail", 50, -1, -1, {2, {{27, 13}, {107, 13}}},  {1,  "................L..............."} },  // [12]
    { 116, 14, "DIGPatDR2288_Fail", 52, -1, -1, {2, {{29, 14}, {116, 14}}},  {1,  "................L..............."} },  // [13]
    { 125, 15, "DIGPatDR2288_Fail", 54, -1, -1, {2, {{32, 15}, {125, 15}}},  {1,  "................H..............."} },  // [14]
    { 134, 16, "DIGPatDR2288_Fail", 56, -1, -1, {2, {{34, 16}, {134, 16}}},  {1,  "................L..............."} },  // [15]
    { 143, 17, "DIGPatDR2288_Fail", 58, -1, -1, {2, {{36, 17}, {143, 17}}},  {1,  "................L..............."} },  // [16]
    { 152, 18, "DIGPatDR2288_Fail", 60, -1, -1, {2, {{38, 18}, {152, 18}}},  {1,  "................L..............."} },  // [17]
    { 169, 21, "DIGPatDR2288_Fail", 65, -1, -1, {2, {{43, 21}, {169, 21}}},  {2,  ".............H.......H.........."} },  // [18]
    { 171, 21, "DIGPatDR2288_Fail", 65, -1, -1, {2, {{43, 21}, {171, 21}}},  {2,  ".............H..H..............."} },  // [19]
    { 172, 21, "DIGPatDR2288_Fail", 65, -1, -1, {2, {{43, 21}, {172, 21}}},  {2,  ".............H...H.............."} },  // [20]
    { 173, 21, "DIGPatDR2288_Fail", 65, -1, -1, {2, {{44, 21}, {173, 21}}},  {1,  ".................H.............."} },  // [21]
    { 176, 21, "DIGPatDR2288_Fail", 65, -1, -1, {2, {{44, 21}, {176, 21}}},  {1,  ".................H.............."} },  // [22]
};


TEST(GXDatalogDR2288Test)
{
    OpVar var("EnaGXMtdPatternDR2288DatalogTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(GXDatalogDR2288Test)" << endl;
        return;
    }
    cout << endl << "Start of TEST(GXDatalogDR2288Test)" << endl;

    bool savedEnhancedChars =  EV_CURTP -> GetEnableEnhancedChars();

    EV_CURTP -> SetEnableEnhancedChars(true);
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("AllPinsDR2288");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "DIGSetupDR2288");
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
        const int maxFails = 30;
        const bool enableDlog = true;
        
        
        results = DIGITAL.TestPattern(StringS("Th0_DR2288"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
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
        CHECK_EQUAL(numPatInfoRecs, 1);

        
        cout << "numPatInfoRecs: " << numPatInfoRecs << endl;                                     
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;
        
        // check that datalog pattern results contain one pass record
        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th0_DR2288");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        int numSlices = patternInfo.DataRatio.GetSize();
        CHECK_EQUAL(2, numSlices);
        int numMTDRecs = patternInfo.MTDCount.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        numMTDRecs = patternInfo.MTDVecOffset.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        numMTDRecs = patternInfo.MTDSourceLine.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        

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
                CHECK_EQUAL(90, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);

                CHECK_EQUAL(182, patternInfo.MTDCount[0][*siteItr][0]);   
                CHECK_EQUAL(90, patternInfo.MTDVecOffset[0][*siteItr][0]);   
                CHECK_EQUAL(728, patternInfo.MTDCount[0][*siteItr][1]);   
                CHECK_EQUAL(90, patternInfo.MTDVecOffset[0][*siteItr][1]);    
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
        if (RunTime.BreakpointActive("AfterBurstDR2288"))
            RunTime.Breakpoint("AfterBurstDR2288", StringS("After TestPattern(Th0_DR2288) pass datalog\n"));
        
        
        
        // test DR8 pattern with failing pins.
        results = DIGITAL.TestPattern(StringS("Th0_DR2288_FAIL"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_FAIL);
        if (results != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }
        

        if (RunTime.BreakpointActive("AfterBurstDR2288"))
            RunTime.Breakpoint("AfterBurstDR2288", StringS("After TestPattern(Th0_DR2288) fail datalog\n"));
        

        // check that datalog results contain two fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 23);
        if (numPatInfoRecs != 23) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 23" << endl;
        
        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th0_DR2288_FAIL");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 23);
            if (patternInfo.NumRecords[*siteItr] != 23) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 23." << endl;
            }
            else {

                cout << "Check PatternInfo records " << endl;
                for (int recIndex = 0; recIndex < 23; recIndex++) {
                    CHECK(patternInfo.PatternObject[*siteItr][recIndex] != UTL_VOID);
                    CHECK_EQUAL(dr2288Expect[recIndex].count, patternInfo.Count[*siteItr][recIndex]);
                    CHECK_EQUAL(dr2288Expect[recIndex].vecOffset, patternInfo.VecOffset[*siteItr][recIndex]);
                    std::string expectFile(dr2288Expect[recIndex].srcFile);
                    std::string actualFile((const char*)patternInfo.SourceFile[*siteItr][recIndex]);
                    CHECK_EQUAL(expectFile, actualFile);
                    CHECK_EQUAL(dr2288Expect[recIndex].srcLine, patternInfo.SourceLine[*siteItr][recIndex]);
                    CHECK_EQUAL(dr2288Expect[recIndex].scanReg, patternInfo.ScanRegister[*siteItr][recIndex]);
                    CHECK_EQUAL(dr2288Expect[recIndex].scanBit, patternInfo.ScanBit[*siteItr][recIndex]);
                    
                    CHECK_EQUAL(dr2288Expect[recIndex].mtdRec.sliceData[0].count, patternInfo.MTDCount[recIndex][*siteItr][0]);   
                    CHECK_EQUAL(dr2288Expect[recIndex].mtdRec.sliceData[1].count, patternInfo.MTDCount[recIndex][*siteItr][1]);   
                    CHECK_EQUAL(dr2288Expect[recIndex].mtdRec.sliceData[0].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][0]);    
                    CHECK_EQUAL(dr2288Expect[recIndex].mtdRec.sliceData[1].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][1]);

                    CHECK_EQUAL(dr2288Expect[recIndex].pinFails.numFails, patternPinInfo.FailingPinsCount[*siteItr][recIndex]);
                    std::string expectFails(dr2288Expect[recIndex].pinFails.failStr);
                    std::string actualFails((const char*)patternPinInfo.DatalogChar[*siteItr][recIndex]);
                    CHECK_EQUAL(expectFails, actualFails);
                }
            }
        }
    }
    ev_RunTime.Zap(TRUE);
    EV_CURTP -> SetEnableEnhancedChars(savedEnhancedChars);
    cout << "End of TEST(GXDatalogDR8Test)" << endl << endl;
}

struct DLRec mtdDrDLExpect[] = {
    { 2, 1, "MTD_DLogPatFail",   41, -1, -1, {3, {{2, 1},   {11, 3},   {57,7 }}},  {1,  "......................L........."} },  // [0]
    { 2, 1, "MTD_DLogPatFail",   41, -1, -1, {3, {{2, 1},   {11, 3},   {58,7 }}},  {1,  "......................L........."} },  // [1]
    { 2, 1, "MTD_DLogPatFail",   41, -1, -1, {3, {{2, 1},   {11, 3},   {59,7 }}},  {1,  "......................H........."} },  // [2]
    { 2, 1, "MTD_DLogPatFail",   41, -1, -1, {3, {{2, 1},   {12, 3},   {60,7 }}},  {1,  "......................L........."} },  // [3]
    { 3, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{3, 2},   {13, 4},   {65,8}}},   {1,  "...................L............"} },  // [4]
    { 3, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{3, 2},   {13, 4},   {69,8}}},   {2,  "...................L..L........."} },  // [5]
    { 3, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{3, 2},   {13, 4},   {70,8}}},   {2,  "...................L..L........."} },  // [6]
    { 3, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{3, 2},   {14, 4},   {70,8}}},   {2,  "...................L..L........."} },  // [7]
    { 3, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{3, 2},   {14, 4},   {71,8}}},   {2,  "...................L..L........."} },  // [8]
    { 3, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{3, 2},   {14, 4},   {72,8}}},   {2,  "...................L..H........."} },  // [9]
    { 3, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{3, 2},   {15, 4},   {75,9}}},   {1,  "...................L............"} },  // [10]
    { 4, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{4, 2},   {22, 7},   {113,14}}}, {2,  "......................LL........"} },  // [11]
    { 4, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{4, 2},   {22, 7},   {116,14}}}, {1,  "......................L........."} },  // [12]
    { 4, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{4, 2},   {22, 7},   {117,14}}}, {1,  ".......................L........"} },  // [13]
    { 4, 2, "MTD_DLogPatFail",   42, -1, -1, {3, {{4, 2},   {23, 7},   {120,14}}}, {1,  ".......................L........"} },  // [14]
    { 8, 5, "MTD_DLogPatFail",   47, -1, -1, {3, {{8, 5},   {43, 14},  {225,28}}}, {2,  "..........L...................H."} },  // [15]
    { 9, 6, "MTD_DLogPatFail",   49, -1, -1, {3, {{9, 6},   {49, 16},  {257,32}}}, {1,  "...........L...................."} },  // [16]
    { 19, 12, "MTD_DLogPatFail", 59, -1, -1, {3, {{19, 12}, {109, 36}, {577,72}}}, {4,  "..........LHLL.................."} },  // [17]
    { 24, 17, "MTD_DLogPatFail", 65, -1, -1, {3, {{24, 17}, {141, 46}, {748,93}}}, {2,  "......................HH........"} },  // [17]

};

TEST(GXDatalogMTDTest)
{
    OpVar var("EnaGXMtdDatalogTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(GXDatalogMTDTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(GXDatalogMTDTest)" << endl;

    bool savedEnhancedChars =  EV_CURTP -> GetEnableEnhancedChars();

    EV_CURTP -> SetEnableEnhancedChars(true);
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("D_MTD_AllPins_DL");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD1_PatSetup_DL");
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
        const int maxFails = 30;
        const bool enableDlog = true;
        
        
        results = DIGITAL.TestPattern(StringS("MTD_Burst_DL"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_PASS" << endl;
            }
        }
        
        if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
            RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(MTD_Burst_DL) pass datalog\n"));

        //            int32 cycleCount = instrMgr->getTotalCycleCount();
        
        // check that datalog results contain one pass record
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK_EQUAL(numPatInfoRecs, 1);

        
        cout << "numPatInfoRecs: " << numPatInfoRecs << endl;                                     
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;
        
        // check that datalog pattern results contain one pass record
        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();

        if (IsDebug()) {
            cout << "Pattern Info datalog output" << endl;
            DumpPatternInfo(patternInfo);
            cout << "Pattern Info datalog output" << endl;
        }



        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "MTD_Burst_DL");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        int numSlices = patternInfo.DataRatio.GetSize();
        CHECK_EQUAL(3, numSlices);
        int numMTDRecs = patternInfo.MTDCount.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        numMTDRecs = patternInfo.MTDVecOffset.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        numMTDRecs = patternInfo.MTDSourceLine.GetSize();
        CHECK_EQUAL(1, numMTDRecs);
        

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
                CHECK_EQUAL(28, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);

                CHECK_EQUAL(35, patternInfo.MTDCount[0][*siteItr][0]);   
                CHECK_EQUAL(28, patternInfo.MTDVecOffset[0][*siteItr][0]);   
                CHECK_EQUAL(210, patternInfo.MTDCount[0][*siteItr][1]);   
                CHECK_EQUAL(69, patternInfo.MTDVecOffset[0][*siteItr][1]);    
                CHECK_EQUAL(1120, patternInfo.MTDCount[0][*siteItr][2]);   
                CHECK_EQUAL(139, patternInfo.MTDVecOffset[0][*siteItr][2]);    
            }
        }
        
        // check that datalog pin results contain one pass record
        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        if (IsDebug()) {
            cout << "Pattern pinInfo datalog output" << endl;
            DumpPatternPinInfo(patternPinInfo);
            cout << "End Pattern pinInfo datalog output" << endl;
        }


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
        if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
            RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(MTD_Burst_DL) pass datalog\n"));
        
        
        
        // test DR8 pattern with failing pins.
        results = DIGITAL.TestPattern(StringS("MTD_Burst_DLFail"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        CHECK(results == TM_FAIL);
        if (results != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                     << ".  Expected = TM_FAIL" << endl;
            }
        }
        

        if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
            RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(AfterBurstMTD_DL) fail datalog\n"));
        

        // check that datalog results contain two fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 19);
        if (numPatInfoRecs != 19) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 19" << endl;
        
        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "MTD_Burst_DLFail");
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        CHECK(patternPinInfo.Pins != UTL_VOID);
        
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 19);
            if (patternInfo.NumRecords[*siteItr] != 19) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 10." << endl;
            }
            else {

                cout << "Check PatternInfo records " << endl;
                for (int recIndex = 0; recIndex < 19; recIndex++) {
                    CHECK(patternInfo.PatternObject[*siteItr][recIndex] != UTL_VOID);

                    CHECK_EQUAL(mtdDrDLExpect[recIndex].count, patternInfo.Count[*siteItr][recIndex]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].vecOffset, patternInfo.VecOffset[*siteItr][recIndex]);
                    std::string expectFile(mtdDrDLExpect[recIndex].srcFile);
                    const char* actualFile  = (const char*)patternInfo.SourceFile[*siteItr][recIndex];
                    CHECK_EQUAL(strcmp(expectFile.c_str(), actualFile), 0);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].srcLine, patternInfo.SourceLine[*siteItr][recIndex]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].scanReg, patternInfo.ScanRegister[*siteItr][recIndex]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].scanBit, patternInfo.ScanBit[*siteItr][recIndex]);
                    
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[0].count, patternInfo.MTDCount[recIndex][*siteItr][0]);   
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[1].count, patternInfo.MTDCount[recIndex][*siteItr][1]);   
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[2].count, patternInfo.MTDCount[recIndex][*siteItr][2]);   
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[0].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][0]);    
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[1].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][1]);
                    CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[2].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][2]);

                    CHECK_EQUAL(mtdDrDLExpect[recIndex].pinFails.numFails, patternPinInfo.FailingPinsCount[*siteItr][recIndex]);
                    std::string expectFails(mtdDrDLExpect[recIndex].pinFails.failStr);
                    std::string actualFails((const char*)patternPinInfo.DatalogChar[*siteItr][recIndex]);
                    CHECK_EQUAL(expectFails.c_str(), actualFails.c_str());
                }
            }
        }
    }
    ev_RunTime.Zap(TRUE);
    EV_CURTP -> SetEnableEnhancedChars(savedEnhancedChars);
    cout << "End of TEST(GXDatalogMTDTest)" << endl << endl;
}


struct labelModsData {
    int numDomains;
    const char* domainName[3];
    int jmpVecOffset[3];
    int labelVecOffset[3];
    int count[3];
    int vecOffset[3];
};


struct  labelModsData  mtdMods[] = {
    {3, {"D_50M", "D_100M", "D_200M"}, {-1, -1, -1}, {-1, -1, -1}, {35, 210, 1120}, {28, 69, 139}},  // no jmp instructions
    {3, {"D_50M", "D_100M", "D_200M"}, {10, 18, 64}, {13, 24, 76}, {33, 193, 1025}, {28, 69, 139}},   // jmp from frame 17 to frame 20
    {3, {"D_50M", "D_100M", "D_200M"}, {10, 18, 64}, {18, 34, 96}, {28, 163, 865},  {28, 69, 139}},    // jmp from frame 17 to frame 25
    {3, {"D_50M", "D_100M", "D_200M"}, {10, 18, 64}, {28, 54, 136},{18, 103, 545},  {28, 69, 139}},   // jmp from frame 17 to frame 35
    {3, {"D_50M", "D_100M", "D_200M"}, {-1, -1, -1}, {-1, -1, -1}, {35, 210, 1120}, {28, 69, 139}},  // remove the micro-instruction and label (should be last entry to put the pattern back)
};
int numMods = 5;

TEST(GXModLabelMTDTest)
{
    OpVar var("EnaGXModLabelMtdTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping TEST(GXModLabelMTDTest)" << endl;
        return;
    }
    cout << endl << "Start of TEST(GXModLabelMTDTest)" << endl;

    bool savedEnhancedChars =  EV_CURTP -> GetEnableEnhancedChars();

    EV_CURTP -> SetEnableEnhancedChars(true);
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    PinML pins("D_MTD_AllPins_DL");
    std::set<int> slotList;
    std::map<int, std::vector<unsigned int> > segChanToDumpMap;
    
    DIGITAL.SetTimeout(2);
    
    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_2__0", "ACMask", "DCMask", "FuncLevels", "MTD1_PatSetup_DL");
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
        const int maxFails = 30;
        const bool enableDlog = true;
        
        UTL::Pattern patObj("MTD_DLogPat");

        for (int modIndex = 0; modIndex < numMods; modIndex++) {
            
            // Modify micro-instruction and label location for all domains, first time a new label
            // is added, subsiquent calls the label is moved.
            for (int domainIndex = 0; domainIndex < mtdMods[modIndex].numDomains; domainIndex++) {
                int jmpLoc = mtdMods[modIndex].jmpVecOffset[domainIndex];
                int labelLoc = mtdMods[modIndex].labelVecOffset[domainIndex];
                if (jmpLoc != -1) {
                    int previousLoc = (modIndex >0) ? mtdMods[modIndex-1].jmpVecOffset[domainIndex] : -1;
                    //                    if (jmpLoc != previousLoc) 
                    {
                        bool status = patObj.SetMicroInstructionForDomain(jmpLoc, "JMP jmpLabel", mtdMods[modIndex].domainName[domainIndex]);
                        CHECK(status == true);
                    }
                }
                else if (modIndex > 0) {
                    int previousLoc = mtdMods[modIndex-1].jmpVecOffset[domainIndex];
                    // clear the micro-instruction
                    bool status = patObj.SetMicroInstructionForDomain(previousLoc, "NOP", mtdMods[modIndex].domainName[domainIndex]);
                    CHECK(status == true);
                }
                if (labelLoc != -1) {
                    // add / move the label
                    bool status = patObj.SetLabelForDomain(labelLoc, 0, "jmpLabel", mtdMods[modIndex].domainName[domainIndex]);
                    CHECK(status == true);
                }
                else if (modIndex > 0) {
                    int previousLoc = mtdMods[modIndex-1].labelVecOffset[domainIndex];
                    // remove the label
                    bool status = patObj.SetLabelForDomain(previousLoc, 0, UTL_VOID, mtdMods[modIndex].domainName[domainIndex]);
                    CHECK(status == true);
                }
            }
        
            results = DIGITAL.TestPattern(StringS("MTD_Burst_DL"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            CHECK(results == TM_PASS);
            if (results != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                         << ".  Expected = TM_PASS" << endl;
                }
            }
            
            if (RunTime.BreakpointActive("AfterBurstMTD_DL"))
                RunTime.Breakpoint("AfterBurstMTD_DL", StringS("After TestPattern(MTD_Burst_DL) pass datalog\n"));

            UnsignedM expectCycles = mtdMods[modIndex].count[0];
            UnsignedM counter = 0;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
            CHECK_EQUAL(expectCycles, counter);

            
            // check that datalog results contain one pass record
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK_EQUAL(numPatInfoRecs, 1);
            
            
            cout << "numPatInfoRecs: " << numPatInfoRecs << endl;                                     
            if (numPatInfoRecs != 1)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                     << endl;
            
            // check that datalog pattern results contain one pass record
            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "MTD_Burst_DL");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
            
            int numSlices = patternInfo.DataRatio.GetSize();
            CHECK_EQUAL(3, numSlices);
            int numMTDRecs = patternInfo.MTDCount.GetSize();
            CHECK_EQUAL(1, numMTDRecs);
            numMTDRecs = patternInfo.MTDVecOffset.GetSize();
            CHECK_EQUAL(1, numMTDRecs);
            numMTDRecs = patternInfo.MTDSourceLine.GetSize();
            CHECK_EQUAL(1, numMTDRecs);
            
            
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
                    CHECK_EQUAL(28, patternInfo.VecOffset[*siteItr][0]);
                    CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                    CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
                    
                    for (int domainIndex = 0; domainIndex < mtdMods[modIndex].numDomains; domainIndex++) {
                        CHECK_EQUAL(mtdMods[modIndex].count[domainIndex], patternInfo.MTDCount[0][*siteItr][domainIndex]);   
                        CHECK_EQUAL(mtdMods[modIndex].vecOffset[domainIndex], patternInfo.MTDVecOffset[0][*siteItr][domainIndex]);   
                    }
                }


#if defined(debugOuptput)
                DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
                int numRecs = patternPinInfo.NumRecords[*siteItr];
                    for (int recIndex = 0; recIndex < numRecs; recIndex++) {
                        
                        cout << "Count[" << recIndex <<"] = " << patternInfo.Count[*siteItr][recIndex] << endl;
                        cout << "vecOffset[" << recIndex <<"] = " << patternInfo.VecOffset[*siteItr][recIndex] << endl;
                        
                        for (int domainIndex = 0; domainIndex < mtdMods[modIndex].numDomains; domainIndex++) {
                            cout << "mtdRec.count[" << recIndex <<"] = " << patternInfo.MTDCount[recIndex][*siteItr][domainIndex] << endl;   
                            cout << "mtdRec.offset[" << recIndex <<"] = " << patternInfo.MTDCount[recIndex][*siteItr][domainIndex] << endl;   
                            cout << "numFails[" << recIndex <<"] = "  << patternPinInfo.FailingPinsCount[*siteItr][recIndex] << endl;
                            cout << "failStr[" << recIndex <<"] = "  << (const char*)patternPinInfo.DatalogChar[*siteItr][recIndex] << endl;;
                        }
                    }
#endif

            }
        }
    }
    ev_RunTime.Zap(TRUE);
    EV_CURTP -> SetEnableEnhancedChars(savedEnhancedChars);
    cout << "End of TEST(GXModLabelMTDTest)" << endl << endl;
}
