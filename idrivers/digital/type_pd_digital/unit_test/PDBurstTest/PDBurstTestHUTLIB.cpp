////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
//
// Module:      PDBurstTestHUTLIB.cpp
//
// Description:
//      Hardware unit test for testing PD PatternBurst operations
//
////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include <RunTimeData.hxx>
#include <unit_test/LtxUtso.h>
#include <Unison.h>
#include <UTLErrorHandlerSA.hxx>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif



#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "PD_PatternExec.h"

#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"


#include "UTL_CosmosExceptions.h"

#include <unit_test/LtxUtso.h>

#include "PD_PatternLV.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"

#include "PD3xGlobals.h"

#define LOOPBACK 1

utl_HWAttr &GetPDDigitalFilter();

//----------------------------------------------------------------------------
namespace {

    const int32 Th1CycleCount = 1058;
    const int32 Th3CycleCount = 62521;
}


static bool DBDone(false);

// setenv PD3x_HUT_MULTI_SLOT_TEST 1
bool isMultiSlotTest() {
    static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
    return multiSlotTest;
}

//----------------------------------------------------------------------------
bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    OpVar op_var = OpVar::Find("En_DumpInfo");
    if (op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) {        
        return;
    }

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
    OpVar op_var = OpVar::Find("En_DumpInfo");
    if (op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) {        
        return;
    }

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

// ---------------------------------------------------------------------------
// *****************************************************************************
void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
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

void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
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

TEST(AdapterBoardSetup)
{
    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    int numOfPd3xBoards(0);
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numImas(SYS.GetNumberOfIMAModules());
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
        if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
            ++numOfPd3xBoards;
    }
    if (numOfPd3xBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "No PD3x board in the tester" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        cout << "End of TEST(AdapterBoardSetup)" << endl;
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = ((numImas > 1) ? "PD3x_32Sites_Mima_AdapterBoard" : "PD3x_16Sites_AdapterBoard");
    } else { // multiple PD3x slots used for integration testing
        switch (numOfPd3xBoards) {
        case 1:
            AdapterObjectName = "PD3x_16Sites_AdapterBoard";
            break;
        case 2:
            AdapterObjectName = "PD3x_32Sites_AdapterBoard";
            break;
        case 3:
            AdapterObjectName = "PD3x_48Sites_AdapterBoard";
            break;
        case 4:
        default:
            AdapterObjectName = "PD3x_64Sites_AdapterBoard";
            break;
        }
    }
    
    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }

    CHECK(DBDone == true);
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

void EnableLookbackFails()
{
    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    PinML AllPins("AllPins");                               
    
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	for (int pindex = 0; pindex < numPins; pindex++) {
	    const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
            int tchannel = pinRec.GetBoardChannel();
            const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            reg.setResource(rsrc);
            
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::PSR_MODE_STB, 0x2);  // normal mode
            
            if ((tchannel % 2) == 0) {
                // make even channels drive - disable the loopback mode, mask stobe
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
            }
            else {
                // odd channels compare - enable loopback
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x64);  // odd channel compare - enable lookback mode
            }
        }
    }
}

//----------------------------------------------------------------------------

TEST(PDBurstTest)
{
    OpVar op_var = OpVar::Find("En_BurstTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping PDBurstTest" << endl;
        return;
    }



    cout << endl << "Start of TEST(PDBurstTest)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());

    EnableLookbackFails();
    PinML AllPins("AllPins");                               
    
    
    DIGITAL.Connect(AllPins, DIGITAL_DCL_TO_DUT); // Connect the pins before test

    PatternSetup setup1 = RunTime.GetActivePatternSetup();
    DIGITAL.SetTimeout(2);

    UnsignedM ExpectedCycleCount;
    UnsignedM CycleCount;
    StringS DlogMsg, ActiveBurst = "Th0";
    TMResultM resultM;
    StringS ActivePat;



    DIGITAL.SetTimeout(2);

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Basic TestPattern(Th0)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
      
    ActiveBurst = "Th0";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 512;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th0)\n"));



    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(Th1)" << endl;
    cout << "-------------------------------" << endl;
    
    ActiveBurst = "Th1";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 1052;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th1)\n"));

    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(Pat1)" << endl;
    cout << "-------------------------------" << endl;
    
    ActivePat = "Pat1";
    resultM = DIGITAL.TestPattern(ActivePat, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 1059;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1)\n"));
    
    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(Pat1.Pat11)" << endl;
    cout << "-------------------------------" << endl;
    
    ActivePat = "Pat1.Pat11";
    resultM = DIGITAL.TestPattern(ActivePat, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 1024;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat1.Pat11)\n"));

    cout << "-------------------------------------------------------------"  << endl;
    cout << "  Performing TestPattern(Th2) LongBurst with PatternRow & StopOnCount"    << endl;
    cout << "-------------------------------------------------------------"  << endl;
    
    ActiveBurst = "Th2";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 30000;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th2)\n"));

    cout << "---------------------------------------" << endl;
    cout << "  Performing TestPattern(Pat2) LongBurst" << endl;
    cout << "---------------------------------------" << endl;
    
    ActivePat = "Pat2";
    resultM = DIGITAL.TestPattern(ActivePat, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 62514;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
       RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat2)\n"));

    cout << "-------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th3) with failures"  << endl;
    cout << "-------------------------------------------" << endl;
    
    ActiveBurst = "Th3";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
    CHECK(resultM == TM_FAIL);
    if (resultM != TM_FAIL) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_FAIL);    
    }

    ExpectedCycleCount = Th3CycleCount;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3) with failures\n"));

    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(Pat3) with failures" << endl;
    cout << "-------------------------------" << endl;
    
    ActivePat = "Pat3";
    resultM = DIGITAL.TestPattern(ActivePat, true, TM_FAIL);
    CHECK(resultM == TM_FAIL);
    if (resultM != TM_FAIL) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_FAIL);    
    }

    ExpectedCycleCount = Th3CycleCount;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat3) with failures\n"));


    cout << "-------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th3, Ignorecount)"  << endl;
    cout << "-------------------------------------------" << endl;
    
    ActiveBurst = "Th3";
    int IgnoreCount = 22020; // failed at 22008
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(IgnoreCount), true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = Th3CycleCount;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3, IgnoreCount)\n"));




    cout << "-------------------------------" << endl;
    cout << "  Performing TestPattern(Pat3, Ignorecount)" << endl;
    cout << "-------------------------------" << endl;
    
    ActivePat = "Pat3";
    IgnoreCount = 22020; // failed at 22008
    resultM = DIGITAL.TestPattern(ActivePat, DigitalBurstModes(IgnoreCount), true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = Th3CycleCount;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat3, IgnoreCount)\n"));

    cout << "---------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th4) Pat3 with IgnoreCount in Pattern Burst"  << endl;
    cout << "---------------------------------------------------------------" << endl;
    
    ActiveBurst = "Th4";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = Th3CycleCount;   
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th4) with IgnoreCount in PatternBurst\n"));

    cout << "-------------------------------------------" << endl;
    cout << "  Performing TestPattern(Pat4) with IgnoreFail Region"  << endl;
    cout << "-------------------------------------------" << endl;
    
    ActivePat = "Pat4";
    resultM = DIGITAL.TestPattern(ActivePat, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 62517;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }


    cout << "------------------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(Pat4a) with IgnoreFail Region followed by fails"  << endl;
    cout << "------------------------------------------------------------------------" << endl;
    
    ActivePat = "Pat4a";
    resultM = DIGITAL.TestPattern(ActivePat, true, TM_PASS);
    CHECK(resultM == TM_FAIL);
    if (resultM != TM_FAIL) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 62517;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Pat4a) with IgnoreFail Region and then fails\n"));


    cout << "-------------------------------------------" << endl;
    cout << "  Performing TestPattern(Th5) with PatternRow & IgnoreFail Region"  << endl;
    cout << "-------------------------------------------" << endl;
    
    ActiveBurst = "Th5";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 62517;   
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th5) with IgnoneFail Region\n"));


    cout  << "--------------------------------------------------------------------" << endl;
    cout  << "  Performing TestPattern(Th6) with 3 Patterns: Pat0, Pat1, and Pat2 "<< endl;
    cout  << "--------------------------------------------------------------------" << endl;
    
    ActiveBurst = "Th6";
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 64085;   
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th6)\n"));



    Sites SavedSites = ActiveSites;
    DigitalPatternStatusM patternStatus;
    cout  << "--------------------------------------------------------------------" << endl;
    cout  << "  Performing TestPattern(Th2a) with InfiniteLoop"<< endl;
    cout  << "--------------------------------------------------------------------" << endl;
    
    ActiveBurst = "Th2a";
    DIGITAL.SetTimeout(0.1);
    SavedSites = ActiveSites;
    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_TIMEOUT);
    CHECK(resultM == TM_TIMEOUT);
    if (resultM != TM_TIMEOUT) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th2a) with InfiniteLoop\n"));
    
    // Make sure that loaded sites are idle
    RunTime.SetActiveSites(LoadedSites);
    DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, patternStatus);
    RunTime.SetActiveSites(SavedSites);


    ActiveBurst = "Th2a";
    DIGITAL.SetTimeout(0.1);
    // Run one active site at a time
    for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {

        RunTime.SetActiveSites(*siteItr);

        cout << "--------------------------------------------------------------"  << endl;
        cout << "  Performing TestPattern with InfiniteLoop with active site = " << *siteItr << endl;
        cout << "--------------------------------------------------------------"  << endl;
	
	resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_TIMEOUT);
	CHECK(resultM == TM_TIMEOUT);
	if (RunTime.BreakpointActive("AfterBurst"))
	    RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th2a) with InfiniteLoop\n"));
	
        // Make sure that loaded sites are idle
        RunTime.SetActiveSites(LoadedSites);
        DIGITAL.ReadPatternStatus(patternStatus, DIGITAL_PATTERN_IDLE);
        CHECK_EQUAL(DIGITAL_PATTERN_IDLE, patternStatus);
        RunTime.SetActiveSites(*siteItr);
    }    

    RunTime.SetActiveSites(SavedSites);
    DIGITAL.SetTimeout(2);



    cout << "-------------------------------" << endl;
    cout << "  Performing ExecutePattern(Th1)" << endl;
    cout << "-------------------------------" << endl;
    
    ActiveBurst = "Th1";
    DIGITAL.ExecutePattern(ActiveBurst);
    DIGITAL.WaitForPattern();

    ExpectedCycleCount = 1052;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("ExecutePattern CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th1)\n"));

    cout << "-------------------------------" << endl;
    cout << "  Performing ExecutePattern(Pat1)" << endl;
    cout << "-------------------------------" << endl;
    
    ActivePat = "Pat1";
    DIGITAL.ExecutePattern(ActivePat);
    DIGITAL.WaitForPattern();

    ExpectedCycleCount = 1059;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("ExecutePattern CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1)\n"));
    
    cout << "-------------------------------" << endl;
    cout << "  Performing ExecutePattern(Pat1.Pat11)" << endl;
    cout << "-------------------------------" << endl;
    
    ActivePat = "Pat1.Pat11";
    DIGITAL.ExecutePattern(ActivePat);
    DIGITAL.WaitForPattern();

    ExpectedCycleCount = 1024;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat1.Pat11)\n"));


    cout << "----------------------------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(Th2) with PatternRow & StopOnCount"   << endl;
    cout << "----------------------------------------------------------------" << endl;
    
    ActiveBurst = "Th2";
    DIGITAL.ExecutePattern(ActiveBurst);
    DIGITAL.WaitForPattern();
    DigitalPatternStatusM status;
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);

    ExpectedCycleCount = 30000;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("ExecutePattern CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th2)\n"));



    cout << "----------------------------------------------  " << endl;
    cout << "  Performing ExecutePattern(Th3) with failures"   << endl;
    cout << "----------------------------------------------- " << endl;
    
    ActiveBurst = "Th3";
    DIGITAL.ExecutePattern(ActiveBurst);
    DIGITAL.WaitForPattern();
    
    ExpectedCycleCount = Th3CycleCount;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("ExecutePattern CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th3)\n"));

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(Pat3) with failures" << endl;
    cout << "-----------------------------------------------" << endl;
    
    ActivePat = "Pat3";
    DIGITAL.ExecutePattern(ActivePat);
    DIGITAL.WaitForPattern();
    
    ExpectedCycleCount = Th3CycleCount;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("ExecutePattern CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Pat3)\n"));

    cout << "-----------------------------------------------------" << endl;
    cout << "  Performing StartPattern(Th2a), ReadPatternStatus()"   << endl;
    cout << "-----------------------------------------------------" << endl;
     
    unsigned int poll_cnt = 0;
    double timeoutLimit = DIGITAL.GetTimeout();
    time_t startTime= time(NULL);
    ActiveBurst = "Th2a";
    DIGITAL.StartPattern(ActiveBurst);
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
    DIGITAL.ReadPatternStatus(status);
    CHECK(status == DIGITAL_PATTERN_IDLE);
    
    if (status != DIGITAL_PATTERN_IDLE) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("StartPattern ReadPatternStatus");
        DLOG.Value(status, DIGITAL_PATTERN_IDLE, DIGITAL_PATTERN_IDLE, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2a) ReadPatternStatus()\n"));

    cout << "-----------------------------------------------------" << endl;
    cout << "  Performing StartPattern(Th2a), WaitForPattern()"   << endl;
    cout << "-----------------------------------------------------" << endl;
    
    ActiveBurst = "Th2a";
    DIGITAL.StartPattern(ActiveBurst);
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK(status == DIGITAL_PATTERN_RUNNING);
    DIGITAL.WaitForPattern();
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);
    
    if (status != DIGITAL_PATTERN_IDLE) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("StartPattern WaitForPattern");
        DLOG.Value(status, DIGITAL_PATTERN_IDLE, DIGITAL_PATTERN_IDLE, UTL_VOID, DlogMsg);    
    }
    
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2a) WaitForPattern()\n"));



    cout << "-----------------------------------------------------" << endl;
    cout << "  Performing StartPattern(Th2a), infinite loop, AbortPattern()"   << endl;
    cout << "-----------------------------------------------------" << endl;
    
    ActiveBurst = "Th2a";
    DIGITAL.StartPattern(ActiveBurst);
    TIME.Wait(1.0);
    DIGITAL.AbortPattern();
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);
    
    if (status != DIGITAL_PATTERN_IDLE) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActiveBurst  + "/" + StringS("StartPattern WaitForPattern");
        DLOG.Value(status, DIGITAL_PATTERN_IDLE, DIGITAL_PATTERN_IDLE, UTL_VOID, DlogMsg);    
    }
    
    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th2a) AbortPattern()\n"));



    cout << "------------------------------------------" << endl;
    cout << "  Performing TestPattern(RptPat) with RPTI" << endl;
    cout << "------------------------------------------" << endl;
    
    ActivePat = "RptPat";
    resultM = DIGITAL.TestPattern(ActivePat, true, TM_PASS);
    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("BurstResult");
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS);    
    }

    ExpectedCycleCount = 4000510;    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
    if (CycleCount != ExpectedCycleCount) {
        TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        DlogMsg = StringS("PDBurstTest") + "/" + ActivePat  + "/" + StringS("CycleCount");
        DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
    }

    if (RunTime.BreakpointActive("AfterBurstRPT"))
        RunTime.Breakpoint("AfterBurstRPT", StringS("After TestPattern(RptPat) with RPTI\n"));


    // Disconnect the DIGITAL
    DIGITAL.Disconnect(AllPins, DIGITAL_DCL_TO_DUT);
    
    cout << "End of TEST(PDBurstTest)" << endl;
}

//----------------------------------------------------------------------------

TEST(PDFlagsCountersTest)
{
    OpVar op_var = OpVar::Find("En_FlagsCountersTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping PDFlagsCountersTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDFlagsCountersTest)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    
    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());
    {
        EnableLookbackFails();
        // connect
        PinML pins("AllPins");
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
                if (IsOnTester()) CHECK(status == true);  // status true indicates timeout
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
                if (IsOnTester()) CHECK(status == true); // status true indicates timeout
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
                if (IsOnTester()) CHECK(status == true); // status true indicates timeout
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
                if (IsOnTester()) CHECK(status == true); // status true indicates timeout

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

        DIGITAL.SetTimeout(2);
	PinML outpins("AllComparePins");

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
            DIGITAL.ReadFlag(outpins, DIGITAL_FLAG_FAIL, pinFailFlags, true);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(true,  pinFailFlags[*siteItr][0]);
                CHECK_EQUAL(true,  pinFailFlags[*siteItr][1]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][2]);
                CHECK_EQUAL(true,  pinFailFlags[*siteItr][3]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][4]);
                CHECK_EQUAL(true,  pinFailFlags[*siteItr][5]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][6]);
                CHECK_EQUAL(true,  pinFailFlags[*siteItr][7]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][8]);
		CHECK_EQUAL(true,  pinFailFlags[*siteItr][9]);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After SetFlag / ReadFlag / WaitForFlag\n"));


        cout << "------------------------------------------------------" << endl;
        cout << "  Performing ReadCounter()"   << endl;
        cout << "------------------------------------------------------" << endl;

        // check Read of per-site CYCLE_COUNTER
	UnsignedM ExpectedCycleCount = Th3CycleCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, ExpectedCycleCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(ExpectedCycleCount[*siteItr], cycles[*siteItr]);
        }

        // check Read of per-site INHIBIT_CYCLE_COUNTER
	UnsignedM ExpectedInhibitCount = 2;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, ExpectedInhibitCount);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
	    CHECK_EQUAL(ExpectedInhibitCount[*siteItr], cycles[*siteItr]);
        }

        if (IsOnTester())
        {
            // Can not test per pin Fail Count in simulator
            // check Read of per-pin fail counts
            UnsignedM1D pinFailCounts(outpins.GetNumPins(), UnsignedM(1));
            DIGITAL.ReadCounter(outpins, DIGITAL_FAIL_COUNTER, pinFailCounts, UnsignedM(1));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

                CHECK_EQUAL(1, pinFailCounts[*siteItr][0]);    
                CHECK_EQUAL(1, pinFailCounts[*siteItr][1]);    
                CHECK_EQUAL(10, pinFailCounts[*siteItr][2]);
                CHECK_EQUAL(1, pinFailCounts[*siteItr][3]);
                CHECK_EQUAL(1, pinFailCounts[*siteItr][4]);    
                CHECK_EQUAL(1, pinFailCounts[*siteItr][5]);    
                CHECK_EQUAL(1, pinFailCounts[*siteItr][6]);
                CHECK_EQUAL(1, pinFailCounts[*siteItr][7]);
                CHECK_EQUAL(1, pinFailCounts[*siteItr][8]);    
                CHECK_EQUAL(1, pinFailCounts[*siteItr][9]);
            }
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS(
                        "After ReadCounter()\n"));

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th7) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;
        DIGITAL.SetTimeout(10);

        DIGITAL.StartPattern(StringS("Th7"));
        DIGITAL.WaitForPattern();

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
	

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
	
        DIGITAL.WaitForPattern();
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th7)\n"));
	

        cout << "------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th7) with Loop on CPU flag"   << endl;
        cout << "------------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th7"));
        DIGITAL.WaitForPattern();

        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);
	

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);
	
        DIGITAL.WaitForPattern();
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th7)\n"));	


        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th7) with Loop on CPU flag"   << endl;
        cout << "-----------------------------------------------------" << endl;

        TMResultM resultM = DIGITAL.TestPattern(StringS("Th7"), false, TM_NOTEST);
        CHECK(resultM == TM_NOTEST);

        // insure we're in the LOOP_CPU pattern loop
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        if (IsOnTester()) CHECK(status == false);

        // advance past the LOOP_CPU pattern loop
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
        CHECK(status == false);

        DIGITAL.WaitForPattern();
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th7)\n"));

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th8) with Loop on F1/F2/F3 flags"   << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th8"));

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

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th8)\n"));

        cout << "---------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th9) with Repeat on CPU flag"   << endl;
        cout << "---------------------------------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Th9"), true);
        DIGITAL.WaitForPattern();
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

        DIGITAL.WaitForPattern();
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th9)\n"));	
        // Disconnect the DIGITAL
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
     }
     cout << endl << "End of TEST(PDFlagsCountersTest)" << endl;
}
//----------------------------------------------------------------------------

TEST(PDDatalogTest)
{
    OpVar op_var = OpVar::Find("En_DatalogTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone) || !IsOnTester()) {
        cout << endl << endl << "Skipping PDDatalogTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDDatalogTest)" << endl;
    BoolM status;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    TestProg.SetDatalogFilter(DATALOG_FILTER_OFF);
    
    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());
    {
        EnableLookbackFails();
        int loopbackOffset = 6;  // extra lines in the pattern to support loopback fails
        // connect
        PinML pins("AllPins");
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
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 10);
        if (numPatInfoRecs != 10)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);

        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
	CHECK(patternInfo.Burst != UTL_VOID);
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

                CHECK_EQUAL(22008, patternInfo.Count[*siteItr][0]); // fail cycle count
                CHECK_EQUAL(22009, patternInfo.Count[*siteItr][1]);
                for (int idx = 0; idx < 8; idx++)
                    CHECK_EQUAL(22010+idx, patternInfo.Count[*siteItr][2+idx]); // fail cycle count for RPT

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK_EQUAL(11, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(12, patternInfo.VecOffset[*siteItr][1]);
                CHECK_EQUAL(13, patternInfo.VecOffset[*siteItr][2]);

                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][1]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][2]);

                CHECK_EQUAL(29+loopbackOffset, patternInfo.SourceLine[*siteItr][0]);
                CHECK_EQUAL(30+loopbackOffset, patternInfo.SourceLine[*siteItr][1]);
                CHECK_EQUAL(31+loopbackOffset, patternInfo.SourceLine[*siteItr][2]);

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
        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        resultM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
	        CHECK_EQUAL(5, patternPinInfo.FailingPinsCount[*siteItr][0]); // Number of failing pins 
		CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
		CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*siteItr][2]);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true); //true-passing pin, [fail cycle index][pin index]
		CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == false);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == false); 
		CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true); 
		CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
		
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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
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
	        CHECK_EQUAL(5, patternPinInfo.FailingPinsCount[*siteItr][0]); // Number of failing pins 
		CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
		CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*siteItr][2]);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true); //true-passing pin, [fail cycle index][pin index]
		CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == false);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == false); //true-passing pin, 
		CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true); //true-passing pin, 
		CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
		CHECK_EQUAL("...........F.F.F.F.F", patternPinInfo.DatalogChar[*siteItr][0]);
		CHECK_EQUAL("..........F...F.F.F.", patternPinInfo.DatalogChar[*siteItr][1]);
		CHECK_EQUAL("............F.......", patternPinInfo.DatalogChar[*siteItr][2]);
		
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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 10);
        if (numPatInfoRecs != 10)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        DumpPatternInfo(patternInfo);

        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
	CHECK(patternInfo.Burst != UTL_VOID);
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

                CHECK_EQUAL(22008, patternInfo.Count[*siteItr][0]); // fail cycle count
                CHECK_EQUAL(22009, patternInfo.Count[*siteItr][1]);
                for (int idx = 0; idx < 8; idx++)
                    CHECK_EQUAL(22010+idx, patternInfo.Count[*siteItr][2+idx]); // fail cycle count for RPT

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK_EQUAL(11, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL(12, patternInfo.VecOffset[*siteItr][1]);
                CHECK_EQUAL(13, patternInfo.VecOffset[*siteItr][2]);

                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][1]);
                CHECK_EQUAL("Pat3", patternInfo.SourceFile[*siteItr][2]);

                CHECK_EQUAL(29+loopbackOffset, patternInfo.SourceLine[*siteItr][0]);
                CHECK_EQUAL(30+loopbackOffset, patternInfo.SourceLine[*siteItr][1]);
                CHECK_EQUAL(31+loopbackOffset, patternInfo.SourceLine[*siteItr][2]);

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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == maxFails);
        if (numPatInfoRecs != maxFails)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails <<"."
                    << endl;

        patternPinInfo = DIGITAL.GetPatternPinInfo();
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
	        CHECK_EQUAL(5, patternPinInfo.FailingPinsCount[*siteItr][0]); // Number of failing pins 
		CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
		CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*siteItr][2]);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true); //true-passing pin, [fail cycle index][pin index]
		CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == false);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == false); 
		CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true); 
		CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
		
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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
	        CHECK_EQUAL(5, patternPinInfo.FailingPinsCount[*siteItr][0]); // Number of failing pins 
		CHECK_EQUAL(4, patternPinInfo.FailingPinsCount[*siteItr][1]);
		CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*siteItr][2]);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == true); //true-passing pin, [fail cycle index][pin index]
		CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == false);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][1][10] == false); //true-passing pin, 
		CHECK(patternPinInfo.PinStatus[*siteItr][1][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][12] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][14] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][16] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][18] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][1][19] == true);
		
		CHECK(patternPinInfo.PinStatus[*siteItr][2][10] == true); //true-passing pin, 
		CHECK(patternPinInfo.PinStatus[*siteItr][2][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][12] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][14] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][2][19] == true);
		CHECK_EQUAL("...........F.F.F.F.F", patternPinInfo.DatalogChar[*siteItr][0]);
		CHECK_EQUAL("..........F...F.F.F.", patternPinInfo.DatalogChar[*siteItr][1]);
		CHECK_EQUAL("............F.......", patternPinInfo.DatalogChar[*siteItr][2]);
		
	    }
        }			
        if (RunTime.BreakpointActive("AfterBurst"))
             RunTime.Breakpoint("AfterBurst", StringS(
                        "After StartPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS\n"));



        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) with Datalog Pass DIGITAL_COLLECT_ALL_PINS"   << endl;
        cout << "---------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
        resultM = DIGITAL.TestPattern(StringS("Th1"), DigitalBurstModes(
                DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_PASS);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << maxFails << "."
                    << endl;

        // check that datalog pattern results contain one pass record
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK_EQUAL("Th1", patternInfo.BurstName);
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_ALL_PINS);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_PASS);
            CHECK(patternInfo.NumRecords[*siteItr] == 1);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {

                cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK_EQUAL(510, patternInfo.VecOffset[*siteItr][0]);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat1");
                CHECK_EQUAL(535, patternInfo.SourceLine[*siteItr][0]);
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
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 0);
            }
        }


        if (RunTime.BreakpointActive("AfterBurst"))
             RunTime.Breakpoint("AfterBurst", StringS(
                        "After TestPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS\n"));


        cout << "-------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th10) with Loop on CPU flag and delayed fail datalog"   << endl;
        cout << "-------------------------------------------------------------------------------" << endl;
        DIGITAL.SetTimeout(5);
        resultM = DIGITAL.TestPattern(StringS("Th10"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);      
        CHECK(resultM == TM_NOTEST);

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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

        // check that datalog results contain one fail records
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;

        // check that datalog pattern results contain two fail records
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th10");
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
                CHECK_EQUAL(247, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL("Pat8", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL(271, patternInfo.SourceLine[*siteItr][0]);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
            }
        }

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
            if (patternPinInfo.NumRecords[*siteItr] != 1) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = " << maxFails << "." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 1) {
	        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[*siteItr][0]); // Number of failing pins 
		
		CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == false); //true-passing pin, [fail cycle index][pin index]
		CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);		
	    }
        }			
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th10) with Loop on CPU flag and delayed fail datalog\n"));
        
        cout << "-------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th7) with Loop on CPU flag and delayed pass datalog"    << endl;
        cout << "-------------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th7"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_NOTEST);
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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;

        // check that datalog pattern results contain one pass record
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK_EQUAL("Th7", patternInfo.BurstName);
        CHECK_EQUAL(DIGITAL_COLLECT_PIN_FAILS, patternInfo.Mode);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(TM_PASS, patternInfo.Result[*siteItr]);
            CHECK(patternInfo.NumRecords[*siteItr] == 1);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {

                cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK_EQUAL(517, patternInfo.VecOffset[*siteItr][0]);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat5");
                CHECK_EQUAL(541, patternInfo.SourceLine[*siteItr][0]);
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
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[*siteItr][0]);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th7) with Loop on CPU flag and delayed pass datalog\n"));


        cout << "--------------------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th10) with Loop on CPU flag and delayed fail datalog"   << endl;
        cout << "--------------------------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th10"), DigitalBurstModes(
                DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
 
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);

        // check that datalog results contain one fail record
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1."
                 << endl;

        // check that datalog pattern results contain one fail record
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th10");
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
                CHECK_EQUAL(247, patternInfo.VecOffset[*siteItr][0]);
                CHECK_EQUAL("Pat8", patternInfo.SourceFile[*siteItr][0]);
                CHECK_EQUAL(271, patternInfo.SourceLine[*siteItr][0]);
                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
            }
        }

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
            if (patternPinInfo.NumRecords[*siteItr] != 1) {
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = " << maxFails << "." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 1) {
	        CHECK_EQUAL(3, patternPinInfo.FailingPinsCount[*siteItr][0]); // Number of failing pins 
		
		CHECK(patternPinInfo.PinStatus[*siteItr][0][10] == false); //true-passing pin, [fail cycle index][pin index]
		CHECK(patternPinInfo.PinStatus[*siteItr][0][11] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][12] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][13] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][14] == false);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][15] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][16] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][17] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][18] == true);
		CHECK(patternPinInfo.PinStatus[*siteItr][0][19] == true);		
	    }
        }			
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th10) with Loop on CPU flag and delayed fail datalog\n"));


        cout << "--------------------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th7) with Loop on CPU flag and delayed pass datalog"    << endl;
        cout << "--------------------------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th7"), DigitalBurstModes(
             DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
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
                    resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 1);
        if (numPatInfoRecs != 1) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;

        // check that datalog pattern results contain one pass record
        patternInfo = DIGITAL.GetPatternInfo();
        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK_EQUAL("Th7", patternInfo.BurstName);
        CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK_EQUAL(TM_PASS, patternInfo.Result[*siteItr]);
            CHECK_EQUAL(1, patternInfo.NumRecords[*siteItr]);
            if (patternInfo.NumRecords[*siteItr] != 1) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {

                cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK_EQUAL(517, patternInfo.VecOffset[*siteItr][0]);
                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat5");
                CHECK_EQUAL(541, patternInfo.SourceLine[*siteItr][0]);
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
                cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                        << patternPinInfo.NumRecords[*siteItr];
                cout << ".  Expected = 1." << endl;
            } else {
                CHECK_EQUAL(0, patternPinInfo.FailingPinsCount[*siteItr][0]);
            }
        }
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th7) with Loop on CPU flag and delayed pass datalog\n"));


        // Disconnect the DIGITAL
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
     }
    cout << "End of TEST(PDDatalogTest)" << endl;
}

TEST(PDCondLoopTest)
{
    OpVar op_var = OpVar::Find("En_CondLoopTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping PDCondLoopTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDCondLoopTest)" << endl;
    
    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());
    {
        EnableLookbackFails();
        // connect
        PinML pins("AllPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
    
        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th11) with CLoop on F1/F2/F3 flags" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th11"));

        // wait for F2 to be set, then clear it and wait for F2 to be clear
        BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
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

        DIGITAL.WaitForPattern();
        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th11) with CLoop on F1/F2/F3 flags\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th12) with CLoop no flags."        << endl;
        cout << "-------------------------------------------------------------" << endl;
	BoolM flags;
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
        DIGITAL.ExecutePattern(StringS("Th12"));
        UnsignedM ExpectedCycleCount = 518;
	UnsignedM CycleCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
        CHECK_EQUAL(ExpectedCycleCount, CycleCount);
        if (CycleCount != ExpectedCycleCount) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            StringS DlogMsg = StringS("PDBurstTest") + "/" + StringS("Th12")  + "/" + StringS("ExecutePattern CycleCount");
            DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(Th12) with CLoop no flags\n"));

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th13) with Loop/Nested CLoop" << endl;
        cout << "-----------------------------------------------------" << endl;
        DIGITAL.SetTimeout(5);
        DIGITAL.StartPattern(StringS("Th13"));
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
        if (IsOnTester()) CHECK(status == false);
        DIGITAL.WaitForPattern();
        ExpectedCycleCount = 2139;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
        CHECK(CycleCount <= ExpectedCycleCount);
        if (CycleCount != ExpectedCycleCount) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            StringS DlogMsg = StringS("PDBurstTest") + "/" + StringS("Th13")  + "/" + StringS("StartPattern CycleCount");
            DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
        }

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(Th13) with Loop/Nested CLoop\n"));
        // Disconnect the DIGITAL
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }	    
    cout << "End of TEST(PDCondLoopTest)" << endl;
}

TEST(PDKeepAliveTest)
{
    OpVar op_var = OpVar::Find("En_KeepAliveTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping PDKeepAliveTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDKeepAliveTest)" << endl;
    
    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());
    {
        EnableLookbackFails();
        // connect
        PinML pins("AllPins");
	BoolM flags;
	DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(1);
        TMResultM resultM;
        DigitalPatternStatusM status;
        Pattern kap;

        //-------------------------------------------------------------------
        // Tests running threads
        //-------------------------------------------------------------------


        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th1) with No Active KAP pattern   " << endl;
        cout << "------------------------------------------------------------" << endl;

        cout << " Run the pattern with StartPattern and no active KAP pattern first, verify status is IDLE" << endl;
        DIGITAL.ClearActiveKeepAlivePattern();
        DIGITAL.StartPattern(StringS("Th1"), true);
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
                                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                                                : "TM_NOTEST")))
                        << ".  Expected = TM_PASS" << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After StartPattern(Th1) with no active KAP\n"));



        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th1) with KeepAlive pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        cout << "Set the active KAPattern to PatKap and run the Th1 burst using StartPattern" << endl;

        DIGITAL.StartPattern(StringS("Th1"), true);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        cout << "Verify ActiveKAPpattern and status is running KAP" << endl;
        CHECK(status == DIGITAL_PATTERN_KAP);
        cout << "Verify PatternResult is TM_PASS" << endl;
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
        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After StartPattern(Th1) with active KAP pattern PatKap\n"));
        

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) with KeepAlive pattern PatKap running, no active KAP"  << endl;
        cout << "------------------------------------------------------------" << endl;
        DIGITAL.ClearActiveKeepAlivePattern();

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
        cout << "Verify the PatternStatus is IDLE, no active kap pattern the burst should stoap" << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After StartPattern(Th1, KAP Running) with no active KAP\n"));


        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th1) with activeKAP pattern PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;


        cout << "Set the active KAPattern to PatKap and run the Th1 using TestPattern " << endl;
        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        resultM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        
        CHECK_EQUAL(TM_PASS, resultM);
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

        cout << "Verify ActiveKAPpattern and status is running KAP" << endl;
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After TestPattern(Th1) with active KAP pattern PatKap\n"));


        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Th1) with KeepAlive pattern PatKap running, No active KAP"   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        cout << "Clear the Active KAP and execute Th1 with ExecutePattern and KAP running" << endl;
        DIGITAL.ClearActiveKeepAlivePattern();


        DIGITAL.ExecutePattern(StringS("Th1"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        cout << "Verify the PatternStatus is IDLE, no active kap pattern the burst should stop" << endl;
        CHECK(status == DIGITAL_PATTERN_IDLE);



        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Th1), active KAP = PatKap         "   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        cout << "Set the active KAPattern to PatKap and run the Th1 using ExecutePattern " << endl;
        DIGITAL.ExecutePattern(StringS("Th1"));
        DIGITAL.WaitForPattern();
        cout << "Verify ActiveKAPpattern and status is running KAP" << endl;
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);



        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After ExecutePattern(Th1) with KeepAlive pattern PatKap\n"));


        cout << "--------------------------------------------------------------"   << endl;
        cout << "  Performing ExecutePattern(Th1), KAP Running, active KAP = PatKap         "   << endl;
        cout << "--------------------------------------------------------------"   << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        cout << "Set the active KAPattern to PatKap and run the Th1 using ExecutePattern " << endl;
        DIGITAL.ExecutePattern(StringS("Th1"));
        DIGITAL.WaitForPattern();
        cout << "Verify ActiveKAPpattern and status is running KAP" << endl;
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);


        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After ExecutePattern(Th1) with KeepAlive pattern PatKap\n"));



        //-------------------------------------------------------------------
        // Tests running patterns instead of threads
        //-------------------------------------------------------------------


        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat1) KAP runnig PatKap, no active KAP" << endl;
        cout << "------------------------------------------------------------" << endl;

        cout << "Clear the Active KAP and execute Pat1 with StartPattern and KAP running" << endl;
        DIGITAL.ClearActiveKeepAlivePattern();


        DIGITAL.StartPattern(StringS("Pat1"), true);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        cout << "Verify the PatternStatus is IDLE, no active kap pattern the burst should stop" << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        CHECK_EQUAL(TM_PASS, resultM);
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

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After ExecutePattern(Th1) with KeepAlive pattern PatKap\n"));


        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Pat1), active KAP PatKap" << endl;
        cout << "------------------------------------------------------------" << endl;


        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        cout << "Set the active KAPattern to PatKap and run the Pat1 using StartPattern " << endl;

        DIGITAL.StartPattern(StringS("Pat1"), true);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
            resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        cout << "Verify ActiveKAPpattern and status is running KAP" << endl;
        kap = DIGITAL.GetActiveKeepAlivePattern();
        CHECK(kap.GetName() == "PatKap");
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        CHECK_EQUAL(TM_PASS, resultM);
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

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After StartPattern(Pat1) with KeepAlive pattern PatKap\n"));


        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1) with KeepAlive running, no active KAP"  << endl;
        cout << "------------------------------------------------------------" << endl;

         cout << "Clear the Active KAP and execute Pat1 with TestPattern and KAP running" << endl;
        DIGITAL.ClearActiveKeepAlivePattern();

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


        cout << "Verify the PatternStatus is IDLE, no active kap pattern the burst should stop" << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);



        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1), active KAP = PatKap"  << endl;
        cout << "------------------------------------------------------------" << endl;

         cout << "Set the active KAPattern to PatKap and run the Pat1 using TestPattern " << endl;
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
        cout << "Verify ActiveKAPpattern and status is running KAP" << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After TestPattern(Pat1) with KeepAlive pattern PatKap\n"));


        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1), KAP running, active KAP = PatKap"  << endl;
        cout << "------------------------------------------------------------" << endl;

         cout << "Set the active KAPattern to PatKap and run the Pat1 using TestPattern " << endl;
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
        cout << "Verify ActiveKAPpattern and status is running KAP" << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After TestPattern(Pat1) with KeepAlive pattern PatKap\n"));



        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Pat1), KAP running, not active KAP " << endl;
        cout << "------------------------------------------------------------" << endl;
        DIGITAL.ClearActiveKeepAlivePattern();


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

        cout << "Verify the PatternStatus is IDLE, no active kap pattern the burst should stop" << endl;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterBurstKAP"))
            RunTime.Breakpoint("AfterBurstKAP", StringS("After ExecutePattern(Pat1) with KeepAlive pattern PatKap\n"));
        // Disconnect the DIGITAL
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);	
    }
    cout << "End of TEST(PDKeepAliveTest)" << endl;
}


TEST(PDStopIdleKAFailTest)
{
    OpVar op_var = OpVar::Find("En_StopIdleStopFailStopKATest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping PDMatchLoopTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDStopIdleStopKAStopFailTest)" << endl;
    
    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());
    {
        EnableLookbackFails();
        BoolM flags;
        TMResultM resultM;
        UnsignedM ExpectedCycleCount, CycleCount;
        // connect
        PinML pins("AllPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th15) with Stop_Idle micro instruction without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        DIGITAL.ClearActiveKeepAlivePattern();
        resultM = DIGITAL.TestPattern(StringS("Th15"), false, TM_PASS);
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
            ExpectedCycleCount = 8;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("PDStopIdleKAFailTest") + "/" + StringS("Th15")  + "/" + StringS("STOP IDLE without KA CycleCount");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopTest"))
            RunTime.Breakpoint("AfterStopTest", StringS(
                    "After TestPattern(Th15) with Stop_Idle micro instruction without KA"));
		    
        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th15) with Stop_Idle micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));
        resultM = DIGITAL.TestPattern(StringS("Th15"), false, TM_PASS);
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
            ExpectedCycleCount = 8;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("PDStopIdleKAFailTest") + "/" + StringS("Th15")  + "/" + StringS("STOP IDLE With KA CycleCount");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopTest"))
            RunTime.Breakpoint("AfterStopTest", StringS(
                    "After TestPattern(Th15) with Stop_Idle micro instruction with KA"));
        DIGITAL.ClearActiveKeepAlivePattern();
	DIGITAL.AbortPattern();

        cout << "--------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) with Stop_Fail micro instruction without KA" << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Th16"), false, TM_FAIL);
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
            ExpectedCycleCount = 8;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("PDStopIdleKAFailTest") + "/" + StringS("Th15")  + "/" + StringS("STOP FAIL Without KA CycleCount");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopTest"))
            RunTime.Breakpoint("AfterStopTest", StringS(
                    "After TestPattern(Th15) with Stop_Fail micro instruction without KA"));
		    
        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) with Stop_Fail micro instruction with KA" << endl;
        cout << "-----------------------------------------------------------------------" << endl;
        DIGITAL.SetActiveKeepAlivePattern(Pattern("PatKap"));

        resultM = DIGITAL.TestPattern(StringS("Th16"), false, TM_FAIL);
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
            ExpectedCycleCount = 8;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("PDStopIdleKAFailTest") + "/" + StringS("Th16")  + "/" + StringS("STOP FAIL With KA CycleCount");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopTest"))
            RunTime.Breakpoint("AfterStopTest", StringS(
                    "After TestPattern(Th16) with Stop_Fail micro instruction with KA"));
		    
        DIGITAL.ClearActiveKeepAlivePattern();
	DIGITAL.AbortPattern();

        cout << "------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_KA micro instruction without KA setup" << endl;
        cout << "------------------------------------------------------------------------------" << endl;
        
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
            ExpectedCycleCount = 8;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("PDStopIdleKAFailTest") + "/" + StringS("Th17")  + "/" + StringS("STOP_KA without KA CycleCount");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterStopTest"))
            RunTime.Breakpoint("AfterStopTest", StringS(
                    "After TestPattern(Th17) with Stop_KA micro instruction without KA"));		    

        cout << "------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th17) with Stop_KA micro instruction with KA setup" << endl;
        cout << "------------------------------------------------------------------------------" << endl;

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
            ExpectedCycleCount = 8;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("PDStopIdleKAFailTest") + "/" + StringS("Th17")  + "/" + StringS("STOP_KA With KA CycleCount");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }
        
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
        CHECK(status == DIGITAL_PATTERN_KAP);

        if (RunTime.BreakpointActive("AfterStopTest"))
            RunTime.Breakpoint("AfterStopTest", StringS(
                    "After TestPattern(Th17) with Stop_KA micro instruction with KA"));
        DIGITAL.ClearActiveKeepAlivePattern();
	DIGITAL.AbortPattern();
        // Disconnect the DIGITAL
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    }
    cout << "End of TEST(PDStopIdleKAFailTest)" << endl;
}

TEST(PDJmpJsrTest)
{
    OpVar op_var = OpVar::Find("En_JmpJsrTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << endl << "Skipping PDJmpJsrTest" << endl;
        return;
    }
    cout << endl << "Start of TEST(PDJmpJsrTest)" << endl;
    
    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());
    {
        EnableLookbackFails();
        BoolM flags;
        TMResultM resultM;
        UnsignedM ExpectedCycleCount, CycleCount;
        // connect
        PinML pins("AllPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);

        cout << "-------------------------------" << endl;
        cout << "  Performing StartPattern(Pat14) with JMP JSR micro-instructions " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.StartPattern(StringS("Pat14"));
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        if (IsOnTester()) {
            ExpectedCycleCount = 449;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("StartPattern") + "/" + StringS("Pat14")  + "/" + StringS("JMPJSR");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterJmpJsrTest"))
            RunTime.Breakpoint("AfterJmpJsrTest", StringS(
                    "After StartPattern(Pat14) with Jmp Jsr"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pat14) with JMP JSR micro-instructions " << endl;
        cout << "-------------------------------" << endl;

        resultM = DIGITAL.TestPattern(StringS("Pat14"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                resultM, UTL_VOID, UTL_VOID, UTL_VOID,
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
            ExpectedCycleCount = 449;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("TestPattern") + "/" + StringS("Pat14")  + "/" + StringS("JMPJSR");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterJmpJsrTest"))
            RunTime.Breakpoint("AfterJmpJsrTest", StringS(
                    "After TestPattern(Pat14) with Jmp Jsr"));
	

        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat15) with JSRI micro-instruction " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.SetTimeout(1);
        StringM LabelSet("Pat15.JsriLabel");
        DIGITAL.SetJSRIAddress(LabelSet);     
        StringM LabelGet = DIGITAL.GetJSRIAddress();
        CHECK(LabelGet.Valid());
	CHECK_EQUAL(LabelSet, LabelGet);    

        TIME.Wait(1.0);
        DIGITAL.ExecutePattern("Pat15");
        DIGITAL.WaitForPattern();
        if (IsOnTester()) {
            ExpectedCycleCount = 221;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("ExecutePattern") + "/" + StringS("Pat15")  + "/" + StringS("JSRI");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterJmpJsrTest"))
            RunTime.Breakpoint("AfterJmpJsrTest", StringS(
                    "After ExecutePattern(Pat15) with JSRI"));
		    
        cout << "-------------------------------" << endl;
        cout << "  Performing ExecutePattern(Pat16) with CJSR micro-instruction " << endl;
        cout << "-------------------------------" << endl;
        DIGITAL.SetTimeout(1);
        DIGITAL.ExecutePattern("Pat16");
        DIGITAL.WaitForPattern();
        if (IsOnTester()) {
            ExpectedCycleCount = 230;
	    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
	    CHECK_EQUAL(ExpectedCycleCount, CycleCount);
            if (CycleCount != ExpectedCycleCount) {
            	TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
            	StringS DlogMsg = StringS("ExecutePattern") + "/" + StringS("Pat16")  + "/" + StringS("CJSR");
            	DLOG.Value(CycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, DlogMsg);    
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (RunTime.BreakpointActive("AfterJmpJsrTest"))
            RunTime.Breakpoint("AfterJmpJsrTest", StringS(
                    "After ExecutePattern(Pat16) with CJSR"));
        // Disconnect the DIGITAL
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(PDJmpJsrTest)" << endl;
}

TEST(PDFailLogTest)
{
    OpVar op_var = OpVar::Find("En_FailLogTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (!DBDone)) {
        cout << endl << "Skipping TEST(PDFailLogTest)" << endl;
        return;
    }
    cout << endl << endl << "Start of TEST(PDFailLogTest)" << endl;

    UnitTestSetupObjects setup_objects ("TestGroup_Digital", "ACMask" , "DCMask", "PatSetup_Digital", "BasicLevels");
    CHECK(setup_objects.Valid());
    {
        EnableLookbackFails();
        // connect
        PinML pins("AllPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetTimeout(2);
        StringS Burst_Th1 = "Th1"; // "regular" pattern, no failures
        StringS Burst_Th2 = "Th2"; // long, low-speed pattern
        StringS Burst_Th3 = "Th3"; // pattern with failures (half-way-thru)
        StringS Burst_Th4 = "Th4"; // pattern with failures and ignoreCount to ignore them all
        StringS Burst_Th3Fail = "Th3Fail"; // pattern Pat3Fail
        StringS Burst_Th3FailIC = "Th3FailIC"; // pattern Pat3Fail

	PinML logPins("AllComparePins");
        int nPins = logPins.GetNumPins();
        DigitalPackedFailsStruct cycleData;
        DigitalPackedFailsStructArray cycleDataArr;
        TMResultM resultM;
        bool checkSim = false;
 
        // can only be run on the tester because it depends on specific hardware behavior
        {
            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th1) PackByCycle" << endl;
            cout << "-------------------------------------" << endl;

            // check CaptureFailCycles with pack-by-cycle format
            int startCycle = 1;
            int maxCycles = Th1CycleCount - (startCycle - 1);
            int numCycles = 1000 > maxCycles ? maxCycles : 1000;

            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);    // 0 fails cycles
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);  // 0 fails cycle / 32 + (remainder != 0) = 0 + 0 = 0
            }

            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th1) PackByCycle Dumping\n"));

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th1) PackByPins" << endl;
            cout << "-------------------------------------" << endl;
            // check CaptureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);
            }

            DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th1) PackByPins Dumping\n"));
            
            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) PackByCycle " << endl;
            cout << "------------------------------------" << endl;
            int dataWordSize = nPins / 32 + ((nPins % 32) ? 1 : 0);
            // check CaptureAllCycles with pack-by-cycle format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureAllCycles(Th1) PackByCycle Dumping\n"));

            // check CaptureAllCycles with pack-by-pins format
            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) PackByPins " << endl;
            cout << "------------------------------------" << endl;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(32, cycleData.DataWordSize[*siteItr]); // numCycles / 32 + (remainder != 0) = 1000/32 + 1 = 32
            }                   
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureAllCycles(Th1) PackByPins Dumping\n"));
            
            cout << "---------------------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) with MaxCycle=1  " << endl;
            cout << "---------------------------------------------------" << endl;

            // check captureAllCycles with maxFail limit = 1
            startCycle = 1;
            numCycles = 1;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS( "After CaptureAllCycles(Th1) with MaxCycle=1 Dumping\n"));
            
            cout << "-------------------------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th1) PackByCycle with StartCycle=25  " << endl;
            cout << "-------------------------------------------------------" << endl;

            // check captureAllCycles with startCycle = 25
            startCycle = 25;
            maxCycles =  Th1CycleCount - (startCycle - 1);
            numCycles = 1000 > maxCycles ? maxCycles : 1000;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
            }
            
            //DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureAllCycles(Th1) PackByCycle with startCycle=25 Dumping\n"));
            
            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with PackByCycle " << endl;
            cout << "-------------------------------------" << endl;
            // check captureFailCycles with pack-by-cyclcomparees format
            numCycles = 1000;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(12, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                    CHECK_EQUAL(22008, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][0]);
                    CHECK_EQUAL(22009, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][1]);
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(22010+idx, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][2+idx]);

                    CHECK_EQUAL(0x55400000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); //cycle 22008 C02, C04, C06, C06, C10
                    CHECK_EQUAL(0x8A800000, (checkSim) ? 0 : cycleData.Data[*siteItr][1]); //cycle 22009 C01, C05, C07, C09
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(0x20000000, (checkSim) ? 0 : cycleData.Data[*siteItr][2+idx]); // cycke 22010 .. 22019, C03
                }
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            }


            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3) PackByCycle\n"));


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureDomainFailCycles(Th3) with PackByCycle " << endl;
            cout << "-------------------------------------" << endl;
            // check captureFailCycles with pack-by-cyclcomparees format
            numCycles = 1000;
            cycleDataArr = DIGITAL.CaptureDomainFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                CHECK_EQUAL(1, cycleDataArr.Data.GetSize());
                CHECK_EQUAL(1, cycleDataArr.DataWordSize.GetSize());
                CHECK_EQUAL(1, cycleDataArr.DataRatio.GetSize());
                CHECK_EQUAL(1, cycleDataArr.DataRatio[0]);
                CHECK_EQUAL(1, cycleDataArr.FailCycles.GetSize());
                CHECK_EQUAL(1, cycleDataArr.CycleCount.GetSize());
                
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(12, cycleDataArr.CycleCount[0][*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleDataArr.DataWordSize[0][*siteItr]);
                    CHECK_EQUAL(22008, (checkSim) ? 0 : cycleDataArr.FailCycles[0][*siteItr][0]);
                    CHECK_EQUAL(22009, (checkSim) ? 0 : cycleDataArr.FailCycles[0][*siteItr][1]);
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(22010+idx, (checkSim) ? 0 : cycleDataArr.FailCycles[0][*siteItr][2+idx]);

                    CHECK_EQUAL(0x55400000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][0]); //cycle 22008 C02, C04, C06, C06, C10
                    CHECK_EQUAL(0x8A800000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][1]); //cycle 22009 C01, C05, C07, C09
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(0x20000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][2+idx]); // cycke 22010 .. 22019, C03
                }
            }


            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureDomainFailCycles(Th3) PackByCycle\n"));

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with PackByPins " << endl;
            cout << "-------------------------------------" << endl;
            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_PINS, 1, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(12, (checkSim) ? 0 : cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);  // 12 fails cycle / 32 + (remainder != 0) = 3 + 1 = 1
                    CHECK_EQUAL(22008, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][0]);
                    CHECK_EQUAL(22009, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][1]);
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(22010+idx, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][2+idx]);
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); // C01 fails cycle (fail Index = 1) 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][1]); // C02 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x3FF00000, (checkSim) ? 0 : cycleData.Data[*siteItr][2]); // C03 fails cycle (fail index = 2,3,4,5,6,7,8,9,10,11)
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][3]); // C04 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleData.Data[*siteItr][4]); // C05 fails cycle (fail Index = 1) 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][5]); // C06 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleData.Data[*siteItr][6]); // C07 fails cycle (fail Index = 1)
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][7]); // C08 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleData.Data[*siteItr][8]); // C09 fails cycle (fail Index = 1) 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][9]); // C10 fails cycle (fail Index = 0)
                }
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
            }


            if (RunTime.BreakpointActive("AfterBurstFail1"))
                RunTime.Breakpoint("AfterBurstFail1", StringS("After CaptureFailCycles(Th3) PackByPins\n"));

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureDomainFailCycles(Th3) with PackByPins " << endl;
            cout << "-------------------------------------" << endl;
            // check captureFailCycles with pack-by-pins format
            cycleDataArr = DIGITAL.CaptureDomainFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_PINS, 1, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                CHECK_EQUAL(1, cycleDataArr.Data.GetSize());
                CHECK_EQUAL(1, cycleDataArr.DataWordSize.GetSize());
                CHECK_EQUAL(1, cycleDataArr.DataRatio.GetSize());
                CHECK_EQUAL(1, cycleDataArr.DataRatio[0]);
                CHECK_EQUAL(1, cycleDataArr.FailCycles.GetSize());
                CHECK_EQUAL(1, cycleDataArr.CycleCount.GetSize());
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(12, (checkSim) ? 0 : cycleDataArr.CycleCount[0][*siteItr]);
                    CHECK_EQUAL(1, cycleDataArr.DataWordSize[0][*siteItr]);  // 12 fails cycle / 32 + (remainder != 0) = 3 + 1 = 1
                    CHECK_EQUAL(22008, (checkSim) ? 0 : cycleDataArr.FailCycles[0][*siteItr][0]);
                    CHECK_EQUAL(22009, (checkSim) ? 0 : cycleDataArr.FailCycles[0][*siteItr][1]);
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(22010+idx, (checkSim) ? 0 : cycleDataArr.FailCycles[0][*siteItr][2+idx]);
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][0]); // C01 fails cycle (fail Index = 1) 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][1]); // C02 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x3FF00000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][2]); // C03 fails cycle (fail index = 2,3,4,5,6,7,8,9,10,11)
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][3]); // C04 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][4]); // C05 fails cycle (fail Index = 1) 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][5]); // C06 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][6]); // C07 fails cycle (fail Index = 1) 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][7]); // C08 fails cycle (fail Index = 0)
                    CHECK_EQUAL(0x40000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][8]); // C09 fails cycle (fail Index = 1) 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleDataArr.Data[0][*siteItr][9]); // C10 fails cycle (fail Index = 0)
                }
            }


            if (RunTime.BreakpointActive("AfterBurstFail1"))
                RunTime.Breakpoint("AfterBurstFail1", StringS("After CaptureDomainFailCycles(Th3) PackByPins\n"));



            cout << "----------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with MaxFail=1  " << endl;
            cout << "----------------------------------------------------" << endl;
            // check captureFailCycles with maxFail limit = 1
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, 1);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                     CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                    CHECK_EQUAL(22008, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][0]);
                    CHECK_EQUAL(0x55400000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); //cycle 22008 C02, C04, C06, C06, C10
                }
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            }
            if (RunTime.BreakpointActive("AfterBurstFail1"))
                RunTime.Breakpoint("AfterBurstFail1", StringS("After CaptureFailCycles(Th3) MaxFail = 1 \n"));

            cout << "--------------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3) with StartCycle=22008  " << endl;
            cout << "--------------------------------------------------------" << endl;
            // check captureFailCycles with startCycle = 22008
            startCycle=22008;  
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, startCycle, 1000);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(12, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                    CHECK_EQUAL(22008, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][0]);
                    CHECK_EQUAL(22009, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][1]);
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(22010+idx, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][2+idx]);
                    
                    CHECK_EQUAL(0x55400000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); //cycle 22008 C02, C04, C06, C06, C10
                    CHECK_EQUAL(0x8A800000, (checkSim) ? 0 : cycleData.Data[*siteItr][1]); //cycle 22009 C01, C05, C07, C09
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(0x20000000, (checkSim) ? 0 : cycleData.Data[*siteItr][2+idx]); // cycke 22010 .. 22019, C03
                }
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            }

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3) Start 22008\n"));

            cout << "------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3) PackByCycle  " << endl;
            cout << "------------------------------------" << endl;

            startCycle = 1;
            maxCycles = Th3CycleCount - (startCycle - 1);
            numCycles = 1000 > maxCycles ? maxCycles : 1000;
            // check captureAllCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]); 
                    for (int idx = 0; idx < 10; idx++)
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][idx]); // first 1000 cycles all pass
                }
            }
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3) PackByCycle\n"));

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3) with PackByPins " << endl;
            cout << "-------------------------------------" << endl;
            // check captureAllCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(numCycles, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(32, cycleData.DataWordSize[*siteItr]); // 1000 / 32 + (remainder != 0)
                    for (int idx = 0; idx < 32; idx++)
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][idx]); // first 1000 cycles all pass
                }
            }

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3) PackByPins\n"));

            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th4)  " << endl;
            cout << "-------------------------------------" << endl;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th4, 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(0, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(0, cycleData.DataWordSize[*siteItr]);
                }

                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
            }

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th4) Dumping PackByCycle\n"));


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3FailIC) with PackByPins " << endl;
            cout << "-------------------------------------" << endl;
            numCycles = 1000;
            int failCounts = 1000;
            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3Fail, 1, DIGITAL_PACK_BY_PINS, 1, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(failCounts, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(32, cycleData.DataWordSize[*siteItr]);  // failCounts fails cycle / 32 + (remainder != 0) = 0 + 1 = 1

                    // test fail cycles
                    int index = 0;
                    int failIndex = 0;
                    for (index = 0; index < 10; index++) {
                        CHECK_EQUAL(12+index, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][failIndex++]);
                    }
                    CHECK_EQUAL(33, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][failIndex++]);
                    CHECK_EQUAL(2036, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][failIndex++]);
                    CHECK_EQUAL(22040, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][failIndex++]);
                    CHECK_EQUAL(22041, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][failIndex++]);
                    for (index = 0; index < 986; index++) {
                        CHECK_EQUAL(22042+index, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][failIndex++]);
                    }
                    
                    // test pin data (cyles failing per pin, 1000 fails -> 32 fail recs per pin)

                    int failCycleIndex = 1;
                    // C01 fails (cycles 12, 33
                    CHECK_EQUAL(0x80240000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); // C01 fail  cycle index 1, 11  (1..32)
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C01 not fails

                    // C02 fails (cycles 13, 22040,  failIndex 2, 13
                    CHECK_EQUAL(0x40080000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C02 fail  cycle index 2, 13  (1..32)
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C02 no failsd

                    // C03 fails (cycles 14, 2036, 22042 .. ,  failIndex 3, 12
                    CHECK_EQUAL(0x2013FFFF, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C03 fail  cycle index 3, 12, 15..  (1..32)
                    for (int failWordIndex = 0; failWordIndex < 30; failWordIndex++) 
                        CHECK_EQUAL(0xFFFFFFFF, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C03 all cycles failed failsd
                    CHECK_EQUAL(0xFF000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C03 fail  8 more cycles failed

                    // C04 fails (cycles 15, 2036, 22040, 25045, 41050 .. ,  failIndex 4, 12, 13, 3015, 19017 ...
                     CHECK_EQUAL(0x10180000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C04 fail  cycle index 4, 12, 13
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C04 no failsd

                    // C05 fails (cycles 16, 22041, failIndex 5, 14
                    CHECK_EQUAL(0x08040000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C05 fail  cycle index 5, 14
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C04 no failsd

                    // C06 fails (cycles 17, 22040, failIndex 6, 13
                    CHECK_EQUAL(0x04080000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C06 fail  cycle index 6, 13
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C06 no failsd

                    // C07 fails (cycles 18, 22041, failIndex 7, 14
                    CHECK_EQUAL(0x02040000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C07 fail  cycle index 7, 14
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C07 no failsd

                    // C08 fails (cycles 19, 2036, 22040, failIndex 8, 12, 13
                    CHECK_EQUAL(0x01180000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C07 fail  cycle index 6, 13
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C07 no failsd

                    // C09 fails (cycles 20, 22041, failIndex 9, 14
                    CHECK_EQUAL(0x00840000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C08 fail  cycle index 9, 14
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C08 no failsd

                    // C10 fails (cycles 21, 22040, failIndex 10, 13
                    CHECK_EQUAL(0x00480000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C10 fail  cycle index 10, 13
                    for (int failWordIndex = 0; failWordIndex < 31; failWordIndex++) 
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // C10 no failsd

 
                }
            }

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3Fail) Dumping DataPackByPins\n"));

            cout << "----------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3FailIC) with MaxFail=1  " << endl;
            cout << "----------------------------------------------------" << endl;
            // check captureFailCycles with maxFail limit = 1
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3FailIC, 1, DIGITAL_PACK_BY_CYCLE, 1, 1);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(1, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);
                    CHECK_EQUAL(12, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][0]);
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); //cycle 12 C01 fail)
                }
            }
             
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3FailIC) Dumping\n"));

            cout << "--------------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3FailIC) with StartCycle=17  " << endl;
            cout << "--------------------------------------------------------" << endl;
            // check captureFailCycles with startCycle = 17
            startCycle=17;  
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3FailIC, 5, DIGITAL_PACK_BY_CYCLE, startCycle, 50000);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    int startCycle = 17;
                    int numFails = 23012;
                    CHECK_EQUAL(numFails, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(dataWordSize, cycleData.DataWordSize[*siteItr]);


                    // check cycle fails
                    int index = 0;
                    for (index = 0; index < 5; index++) {
                        CHECK_EQUAL(startCycle+index, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index]);
                    }
                    CHECK_EQUAL(33, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    CHECK_EQUAL(2036, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    CHECK_EQUAL(22040, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    CHECK_EQUAL(22041, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    int cycle = 0;
                    for (cycle = 22042; cycle < 25042; cycle++) {
                        CHECK_EQUAL(cycle, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    }
                    CHECK_EQUAL(25045, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    for (cycle = 25047; cycle < 41047;  cycle++) {
                        CHECK_EQUAL(cycle, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    }
                    CHECK_EQUAL(41048, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    for (cycle = 41050; cycle < 45050;  cycle++) {
                        CHECK_EQUAL(cycle, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    }
                    CHECK_EQUAL(45053, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    

                    // check pin fails

                    CHECK_EQUAL(0x04000000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); //cycle 17 C06
                    CHECK_EQUAL(0x02000000, (checkSim) ? 0 : cycleData.Data[*siteItr][1]); //cycle 18 C07
                    CHECK_EQUAL(0x01000000, (checkSim) ? 0 : cycleData.Data[*siteItr][2]); //cycle 19 C08
                    CHECK_EQUAL(0x00800000, (checkSim) ? 0 : cycleData.Data[*siteItr][3]); //cycle 20 C09
                    CHECK_EQUAL(0x00400000, (checkSim) ? 0 : cycleData.Data[*siteItr][4]); //cycle 21 C10
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][5]); //cycle 33 C01
                    CHECK_EQUAL(0x31000000, (checkSim) ? 0 : cycleData.Data[*siteItr][6]); //cycle 2036 C03 C04 C08
                    CHECK_EQUAL(0x55400000, (checkSim) ? 0 : cycleData.Data[*siteItr][7]); //cycle 22040  C02,C04,C06,C08,C10
                    CHECK_EQUAL(0x8A800000, (checkSim) ? 0 : cycleData.Data[*siteItr][8]); //cycle 22041  C01,C05,C07,C09
                    int failCycleIndex = 9;
                    int failIndex = 0;
                    for (failIndex = 0; failIndex < 3000; failIndex++) 
                        CHECK_EQUAL(0x20000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cycle 22042..25041, fail C03
                    CHECK_EQUAL(0xF3C00000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cycle 25045, Fail C01, C02, C03, C04, C07, C08, C09, C10
                    for (failIndex = 0; failIndex < 16000; failIndex++) 
                        CHECK_EQUAL(0x0E000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cycle 25047..41046, fail C05, C06, C07
                    CHECK_EQUAL(0x00800000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]);     // Cycle 41048, fail C09
                    for (failIndex = 0; failIndex < 4000; failIndex++) 
                        CHECK_EQUAL(0x12000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cyle 41050..45049, fail C04, C07 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]);     // Cycle 45053, fail C01
                }
            }
            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS( "After CaptureFailCycles(Th3FailIC) Dumping\n"));


            cout << "----------------------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles(Th3Fail) with MaxFail=24000  " << endl;
            cout << "----------------------------------------------------" << endl;

            int maxFailsHW = 10000;
            startCycle = 22;
            numCycles = 45055 - startCycle +1;
            int numExecs = numCycles/maxFailsHW +1;
            failCounts = 23007;
            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3Fail, numExecs, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(failCounts, cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);  

                    // check cycle fails
                    int index = 0;
                    CHECK_EQUAL(33, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    CHECK_EQUAL(2036, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    CHECK_EQUAL(22040, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    CHECK_EQUAL(22041, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    int cycle = 0;
                    for (cycle = 22042; cycle < 25042; cycle++) {
                        CHECK_EQUAL(cycle, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    }
                    CHECK_EQUAL(25045, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    for (cycle = 25047; cycle < 41047;  cycle++) {
                        CHECK_EQUAL(cycle, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    }
                    CHECK_EQUAL(41048, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    for (cycle = 41050; cycle < 45050;  cycle++) {
                        CHECK_EQUAL(cycle, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    }
                    CHECK_EQUAL(45053, (checkSim) ? 0 : cycleData.FailCycles[*siteItr][index++]);
                    

                    // check pin fails

                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][0]); //cycle 33 C01
                    CHECK_EQUAL(0x31000000, (checkSim) ? 0 : cycleData.Data[*siteItr][1]); //cycle 2036 C03 C04 C08
                    CHECK_EQUAL(0x55400000, (checkSim) ? 0 : cycleData.Data[*siteItr][2]); //cycle 22040  C02,C04,C06,C08,C10
                    CHECK_EQUAL(0x8A800000, (checkSim) ? 0 : cycleData.Data[*siteItr][3]); //cycle 22041  C01,C05,C07,C09
                    int failCycleIndex = 4;
                    int failIndex = 0;
                    for (failIndex = 0; failIndex < 3000; failIndex++) 
                        CHECK_EQUAL(0x20000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cycle 22042..25041, fail C03
                    CHECK_EQUAL(0xF3C00000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cycle 25045, Fail C01, C02, C03, C04, C07, C08, C09, C10
                    for (failIndex = 0; failIndex < 16000; failIndex++) 
                        CHECK_EQUAL(0x0E000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cycle 25047..41046, fail C05, C06, C07
                    CHECK_EQUAL(0x00800000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]);     // Cycle 41048, fail C09
                    for (failIndex = 0; failIndex < 4000; failIndex++) 
                        CHECK_EQUAL(0x12000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]); // Cyle 41050..45049, fail C04, C07 
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][failCycleIndex++]);     // Cycle 45053, fail C01
 
                }
            }




            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3Fail, maxFails = 24000)\n"));
            

            cout << "----------------------------------------------------" << endl;
            cout << "  Performing CaptureAllCycles(Th3Fail) with MaxFail=24000  " << endl;
            cout << "----------------------------------------------------" << endl;

            maxFailsHW = 10000;
            startCycle= 22;
            numCycles = 45055 - startCycle +1;
            numExecs = numCycles/maxFailsHW +1;
            failCounts = 23007;
            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3Fail, numExecs, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            if ((checkSim == true) || IsOnTester()) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(numCycles, (checkSim) ? 0 : cycleData.CycleCount[*siteItr]);
                    CHECK_EQUAL(1, (checkSim) ? 0 : cycleData.DataWordSize[*siteItr]);  

                    for (int idx = 0; idx < 11; idx++)
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][idx]); // all pass, cycle index 0..10
                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][11]); // C01 fail cycle index 11
                    for (int idx = 0; idx < 2002; idx++)
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][12+idx]); // all pass, cycle index 12..2013

                    CHECK_EQUAL(0x31000000, (checkSim) ? 0 : cycleData.Data[*siteItr][2014]); // C03, C04, C08 fail cycle index 2014
                    for (int idx = 0; idx < 20003; idx++)
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][2015+idx]); // all pass, cycle index 2015..22017


                    CHECK_EQUAL(0x55400000, (checkSim) ? 0 : cycleData.Data[*siteItr][22018]); // C02, C04, C06, C08, C10, fail  cycle index 20018
                    CHECK_EQUAL(0x8A800000, (checkSim) ? 0 : cycleData.Data[*siteItr][22019]); // C01, C05, C07, C09,  fail  cycle index 20019
                    for (int fc = 0; fc < 3000; fc++)
                        CHECK_EQUAL(0x20000000, (checkSim) ? 0 : (checkSim) ? 0 : cycleData.Data[*siteItr][22020+fc]); // C03, fail cycle index 22020..250019

                    for (int idx = 0; idx < 3; idx++)
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][25020+idx]); // all pass, cycle index 250020..250022


                    CHECK_EQUAL(0xF3C00000, (checkSim) ? 0 : cycleData.Data[*siteItr][25023]); // C01, C02, C03, C04, C07, C08, C09, C10,  fail cycle index 230023
                    CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][25024]); // all pass, cycle index 250024
                    for (int fc = 0; fc < 16000; fc++)
                        CHECK_EQUAL(0x0E000000, (checkSim) ? 0 : (checkSim) ? 0 : cycleData.Data[*siteItr][25025+fc]); // C05, C06, C07, fail cycle index 25025..41024
                    CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][41025]); // all pass, cycle index  41025
                    CHECK_EQUAL(0x00800000, (checkSim) ? 0 : cycleData.Data[*siteItr][41026]); // C09,  fail cycle index 41026
                    CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][41027]); // all pass, cycle index  41027
                    for (int fc = 0; fc < 4000; fc++)
                        CHECK_EQUAL(0x12000000, (checkSim) ? 0 : (checkSim) ? 0 : cycleData.Data[*siteItr][41028+fc]); // C04, C07, fail cycle index 41028..45027
                    for (int idx = 0; idx < 3; idx++)
                        CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][45028+idx]); // all pass, cycle index  45028..45030

                    CHECK_EQUAL(0x80000000, (checkSim) ? 0 : cycleData.Data[*siteItr][45031]); // C01,  fail cycle index 54031
                    CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][45032]); // all pass, cycle index  45032
                    CHECK_EQUAL(0x00000000, (checkSim) ? 0 : cycleData.Data[*siteItr][45033]); // all pass, cycle index  45033

                }
            }

            if (RunTime.BreakpointActive("AfterBurstFail"))
                RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(Th3Fail, maxFails = 24000)\n"));
            
            

        }
        DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    }
    cout << "End of TEST(PDFailLogTest)" << endl;
}
















