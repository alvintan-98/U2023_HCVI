////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      GXScanPatternLoaderSingleSiteHUTLIB.cpp
//
// Description:
//
//  Purpose: Test scan pattern loading for scan patterns which use more than
//           64 pins per site.  This test has two sub tests:
//
//           1. GXBroadsideScanPatTest:
//
//           Test scan pattern load for full 64 channels on a single segment
//           as scan channels with use of firmware x8 mode decompression
//           engine. Modifies the patterns and executes a burst to cause the
//           pattern to load. Verifies functional pass and verifies the pattern
//          pattern memory against known good pattern memory images.
//
//           2. GXScanPatternLoaderDSPGX4X8Test
//
//           Test multiple blocks scan pattern load with 32 scan channels
//           on single segment when x4 mode firmware decompression engine
//           is applied on both first and second segments. Modifies the patterns
//           and executes a burst to cause the  pattern to load. Verifies functional
//           pass and verifies the pattern pattern memory against known good pattern
//           memory images.
//
//  Hardware unit test for testing GX scan patterns which use more than
//  64 pins per site.  This test was created by combining the
//
////////////////////////////////////////////////////////////////////////////////


//#include <unit_test/LtxSutMacros.h>


#include "PHX_GX1.h"

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>

#include "GX_PatternLV.h"

#include "GX1Globals.h"

using namespace std;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace Cosmos;

// ---------------------------------------------------------------------------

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

const char *SetupNames[] = {
    "ScanVLSISetup"
};

const char PatMemDumperPath[] = "../../../../inhouse/";

struct PatternLoadInfoStruct {
    char PatName[256];
    unsigned int ScanNumLoadLocs;
};

PatternLoadInfoStruct ScanPatternLoaderPatternInfo[] = {
    { "BroadsideScanPat",  384 },   //
};
const unsigned int NumScanPats = sizeof(ScanPatternLoaderPatternInfo) / sizeof(PatternLoadInfoStruct);


PatternLoadInfoStruct ScanPatternLoaderPatternInfo2[] = {
    { "ScanPat_36Chains",     240              },   // X4 and X8 mode using common x8 mode for load
    { "ScanPat_36Chains_48K", 48*1024*2*40/256 }    // X4 and X8 mode using common x8 mode for load
};
const unsigned int NumScanPats2 = sizeof(ScanPatternLoaderPatternInfo2) / sizeof(PatternLoadInfoStruct);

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

void CheckPatternMemoryInfo(std::string patName,
                            unsigned int slot,
                            unsigned int scanNumVecs,
                            std::vector<unsigned int > chansToDump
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



    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 1" << std::endl;
    FILE *fp = fopen(seg1DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if ( fp != NULL ) {
        GX_PatternLV::DumpPatternMemory(fp, slot, 1, parStartAddr, parNumVecs, chansToDump);
        fclose(fp);
    }

    std::cout << "Read pattern memory for " << patName << " slot " << slot << " segment 2" << std::endl;
    fp = fopen(seg2DumpName.c_str(), "w");
    CHECK(fp != NULL);
    if ( fp != NULL ) {
        GX_PatternLV::DumpPatternMemory(fp, slot, 2, parStartAddr, parNumVecs, chansToDump);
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
    CHECK(system(parSeg1diffCmd.c_str()) == 0);



    // compare the pattern memory for segment 2
    std::string parSeg2diffCmd;
    std::string seg2GoldName(seg2DumpName);
    seg2GoldName += ".gold";

    parSeg2diffCmd += "diff -q ";

    parSeg2diffCmd += seg2DumpName;
    parSeg2diffCmd += " ";
    parSeg2diffCmd += seg2GoldName;
    CHECK(system(parSeg2diffCmd.c_str()) == 0);

    //  Get the scan data dump file names and then get the scan data.

    std::string seg1ScanDumpName(patName);
    seg1ScanDumpName += "_Scan_Seg1";
    seg1ScanDumpName += ".dump";

    std::string seg2ScanDumpName(patName);
    seg2ScanDumpName += "_Scan_Seg2";
    seg2ScanDumpName += ".dump";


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

    // compare the scan pattern memory for segment 1
    std::string scanSeg1diffCmd;

    std::string seg1ScanGoldName(seg1ScanDumpName);
    seg1ScanGoldName += ".gold";

    scanSeg1diffCmd += "diff -q ";
    scanSeg1diffCmd += seg1ScanDumpName;
    scanSeg1diffCmd += " ";
    scanSeg1diffCmd += seg1ScanGoldName;
    CHECK(system(scanSeg1diffCmd.c_str()) == 0);


    // compare the scan pattern memory for segment 2
    std::string scanSeg2diffCmd;

    std::string seg2ScanGoldName(seg2ScanDumpName);
    seg2ScanGoldName += ".gold";

    scanSeg2diffCmd += "diff -q ";
    scanSeg2diffCmd += seg2ScanDumpName;
    scanSeg2diffCmd += " ";
    scanSeg2diffCmd += seg2ScanGoldName;
    CHECK(system(scanSeg2diffCmd.c_str()) == 0);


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

    OpVar var("Enable_GXSystemCheckTest");
    if (var.Valid() && (var.GetContent().GetBoolValue() == false)) {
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

// ---------------------------------------------------------------------------

TEST(GXBroadsideScanPatTest)
{
    OpVar var("Enable_GXBroadsideScanPatTest");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXBroadsideScanPatTest)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXBroadsideScanPatTest)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

        PinML pins("AllPins");
        std::set<int> slotList;
        std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1",  "VTT_levels", "ScanVLSISetup");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {

            UTLDigitalSlice digSlice(0,1);
            GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(ScanPatternLoaderPatternInfo[0].PatName, digSlice);
            CHECK(patlv1 != NULL);
            unsigned int parallelStartAddr1 = (patlv1->GetParallelPhysicalAddress()/64) * 8;
            unsigned int scanStartAddr1 = (patlv1->GetScanPhysicalAddress()/64) * 8;
            int numLoadAddrToClear = ScanPatternLoaderPatternInfo[0].ScanNumLoadLocs + (scanStartAddr1-parallelStartAddr1);

            // clear the pattern memory before loading the patterns
            cout << "Clearing memory from " << parallelStartAddr1 << " to " << parallelStartAddr1+numLoadAddrToClear << endl;
            GX_PatternLV::ClearPatternMemory(pins, parallelStartAddr1, numLoadAddrToClear, slotList, segChanToDumpMap);


            DIGITAL.SetTimeout(2);
            TMResultM resultM;

            for (int scanIndex = 0; scanIndex < NumScanPats; scanIndex++) {
                // modify data in the pattern to cause it to be loaded.
                UTL::Pattern pat1(StringS(ScanPatternLoaderPatternInfo[scanIndex].PatName));
                CHECK_EQUAL(pat1.Valid(), true);
                bool bstatus = pat1.SetMicroInstruction(0, StringS("RPT 4"));
                CHECK_EQUAL(bstatus, true);
                bstatus = pat1.SetMicroInstruction(0, StringS("RPT 5"));
                CHECK_EQUAL(bstatus, true);
                // run the pattern a verify if passes, this loads and executes the pattern.
                resultM =  DIGITAL.TestPattern(StringS(ScanPatternLoaderPatternInfo[scanIndex].PatName), true, TM_PASS);
                CHECK_EQUAL (TM_PASS,resultM);
                Breakpoint("AfterBurst");
            }


            // Dump pattern memory for each segments and each slot
            for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter) {
                unsigned int slot = *iter;

                for ( unsigned int ii = 0; ii < NumScanPats; ii++ ) {
                    CheckPatternMemoryInfo(ScanPatternLoaderPatternInfo[ii].PatName, slot,
                                           ScanPatternLoaderPatternInfo[ii].ScanNumLoadLocs, segChanToDumpMap[slot]);
                }
            }
        }

    // Disconnect
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXBroadsideScanPatTest)" << endl << endl;
}

// ---------------------------------------------------------------------------

TEST(GXScanPatternLoaderDSPGX4X8Test)
{
    OpVar var("Enable_GXScanPatternLoaderDSPGX4X8Test");
    if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << "Skipping TEST(GXScanPatternLoaderDSPGX4X8Test)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXScanPatternLoaderDSPGX4X8Test)" << endl;

    try {
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

        PinML pins("DIG2Pins");
        std::set<int> slotList;
        std::map<int, std::vector<unsigned int> > segChanToDumpMap;

        DIGITAL.SetTimeout(2);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        UnitTestSetupObjects setupObjects("Flow1_OnStart_0_0__0", "Mask1",  "VTT_levels2", "ScanVLSISetup2");
        CHECK(setupObjects.Valid());
        if (setupObjects.Valid()) {
            DIGITAL.SetTimeout(2);
            TMResultM resultM;


            for (int scanIndex = 0; scanIndex < NumScanPats2; scanIndex++) {
                // modify data in the pattern to cause it to be loaded.
                // run the pattern a verify if passes, this loads and executes the pattern.
                resultM =  DIGITAL.TestPattern(StringS(ScanPatternLoaderPatternInfo2[scanIndex].PatName), true, TM_FAIL);
                CHECK_EQUAL (TM_FAIL,resultM);
                Breakpoint("AfterBurst");
            }


            UTLDigitalSlice digSlice(0,1);
            GX_PatternLV* patlv1 = GX_PatternLV::GetPatternLV(ScanPatternLoaderPatternInfo2[0].PatName, digSlice);
            CHECK(patlv1 != NULL);
            unsigned int scanStartAddr1 = (patlv1->GetParallelPhysicalAddress()/64) * 8;

            GX_PatternLV* patlv2 = GX_PatternLV::GetPatternLV(ScanPatternLoaderPatternInfo2[NumScanPats2-1].PatName, digSlice);
            CHECK(patlv2 != NULL);
            unsigned int scanStartAddr2 = (patlv2->GetScanPhysicalAddress()/64) * 8;
            int numLoadAddrToClear = (scanStartAddr2 - scanStartAddr1) + ScanPatternLoaderPatternInfo2[NumScanPats2-1].ScanNumLoadLocs;

            // clear the pattern memory before loading the patterns
            cout << "Clearing memory from " << scanStartAddr1 << " to " << scanStartAddr1+numLoadAddrToClear << endl;
            GX_PatternLV::ClearPatternMemory(pins, scanStartAddr1, numLoadAddrToClear, slotList, segChanToDumpMap);



            for (int scanIndex = 0; scanIndex < NumScanPats2; scanIndex++) {
                // modify data in the pattern to cause it to be loaded.
                UTL::Pattern pat1(StringS(ScanPatternLoaderPatternInfo2[scanIndex].PatName));
                CHECK_EQUAL(pat1.Valid(), true);
                bool bstatus = pat1.SetMicroInstruction(0, StringS("RPT 4"));
                CHECK_EQUAL(bstatus, true);
                bstatus = pat1.SetMicroInstruction(0, StringS("RPT 5"));
                CHECK_EQUAL(bstatus, true);
                // run the pattern a verify if passes, this loads and executes the pattern.
                resultM =  DIGITAL.TestPattern(StringS(ScanPatternLoaderPatternInfo2[scanIndex].PatName), true, TM_FAIL);
                CHECK_EQUAL (TM_FAIL,resultM);
                Breakpoint("AfterBurst");
            }


            // Dump pattern memory for each segments and each slot
            for ( std::set<int>::iterator iter = slotList.begin(); iter != slotList.end(); ++iter) {
                unsigned int slot = *iter;

                for ( unsigned int ii = 0; ii < NumScanPats2; ii++ ) {
                    CheckPatternMemoryInfo(ScanPatternLoaderPatternInfo2[ii].PatName, slot,
                                           ScanPatternLoaderPatternInfo2[ii].ScanNumLoadLocs, segChanToDumpMap[slot]);
                }
            }
        }

    // Disconnect
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID)

    cout << "End of TEST(GXScanPatternLoaderDSPGX4X8Test)" << endl << endl;
}

// ---------------------------------------------------------------------------
