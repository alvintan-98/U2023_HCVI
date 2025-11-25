////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Denise Nguyen 
// Module:      DMDMaxFailModeTestLIB.cpp
//
// Description:
//      Hardware unit test for testing Diamond new Max Fail Mode operation.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif


#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

#include <CInstrumentManager.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <stdio.h>
#include "testerbus/manager/TesterBusIf.h"

#include <unit_test/LtxUtso.h>

using namespace std;

const int Pat0CycleCount = 70;
const int Pat1CycleCount = 266;
const int Pat0Fail[]  = {13, 14, 14, 15};
// There are more than 100 fails in pat1 and more than 15 fails per site), however we only want to datalog first 100 fails record
// Since max 15 fails datalog mode only available for PHX tester, each site will only log the first 15 fails 
// in dmd tester on the other hand, site 4 will exhausted the first 100 fails in the log, and so other sites will have nothing
const int PhxPat1Fail[] = {15, 15, 15, 15};
const int DmdPat1Fail[] = {0, 0, 0, 100 };
const int Pat1FailCapture[] = {27, 38, 68, 119} ;


void Breakpoint(const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}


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
// This must be the first test
static bool isPhxTester = false;

TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")){
    	isPhxTester = true;
    	CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
    }
}

// ***************************************************************************** *************************

TEST(DPINMaxFailModeTest)
{
    std::cout << std::endl << std::endl << "Start of DPINMaxFailModeTest" << std::endl;

    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("Levels0", "PatSetup_0");
    CHECK_EQUAL(setupObjects.Valid(), true);
    {
        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM resultsM;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pattern_0): number of fails on each pin on the site is less than per pin limit" << endl;
        cout << "-------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("PatBurst_Pattern_0"), true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        DigitalPatternStatusM status;
        DigitalPatternInfoStruct patternInfo;
        DigitalPatternPinStruct patternPinInfo;
        DigitalPackedFailsStruct cycleData;


        if (onTester) {
            int cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Pat0CycleCount);
            if (cycleCount != Pat0CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat0CycleCount << endl;
            }
            patternInfo = DIGITAL.GetPatternInfo();
            patternPinInfo = DIGITAL.GetPatternPinInfo();
            {
                CHECK(patternInfo.Setup != UTL_VOID);
                CHECK(patternInfo.BurstName == StringS("PatBurst_Pattern_0"));
                CHECK_EQUAL( DIGITAL_COLLECT_ALL_PINS, patternInfo.Mode);  
                CHECK(patternInfo.FailOverflow == false);
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    CHECK_EQUAL(TM_FAIL, patternInfo.Result[*siteItr]);
                    CHECK_EQUAL(false, patternInfo.FailOverflow[*siteItr]);
                    CHECK_EQUAL(Pat0Fail[(*siteItr)-1], patternInfo.NumRecords[*siteItr]);
                    if (patternInfo.NumRecords[*siteItr] != Pat0Fail[(*siteItr)-1]) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << Pat0Fail[(*siteItr)-1] << "." << endl;
                    }
                }
            }
        


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles()  " << endl;
            cout << "-------------------------------------" << endl;
           
            cycleData = DIGITAL.CaptureFailCycles("AllPins", StringS("PatBurst_Pattern_0"), 1,
                    DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(Pat0Fail[(*siteItr)-1], cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
            }

        }

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Pattern_1) number of fails for some pins on the site is more than the limit" << endl;
        cout << "-------------------------------" << endl;
        bool enableDlog = true;
        const int maxFails = 100;
        resultsM = DIGITAL.TestPattern(StringS("PatBurst_Pattern_1"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }


        if (onTester) {
            int cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Pat1CycleCount);
            if (cycleCount != Pat1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Pat1CycleCount << endl;
            }
            patternInfo = DIGITAL.GetPatternInfo();
            patternPinInfo = DIGITAL.GetPatternPinInfo();
            {
                CHECK(patternInfo.Setup != UTL_VOID);
                CHECK(patternInfo.BurstName == StringS("PatBurst_Pattern_1"));
                CHECK_EQUAL( DIGITAL_COLLECT_ALL_PINS, patternInfo.Mode);  
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    if (isPhxTester) {
                        CHECK_EQUAL(true, patternInfo.FailOverflow[*siteItr]);
                        CHECK_EQUAL(PhxPat1Fail[*siteItr - 1], patternInfo.NumRecords[*siteItr]);
                        if (patternInfo.NumRecords[*siteItr] != PhxPat1Fail[*siteItr - 1]) {
                            cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                                 << patternInfo.NumRecords[*siteItr];
                            cout << ".  Expected = " << PhxPat1Fail[*siteItr - 1] << "." << endl;
                        }
                    } else {
                        CHECK_EQUAL(false, patternInfo.FailOverflow[*siteItr]);
                        CHECK_EQUAL(DmdPat1Fail[*siteItr - 1], patternInfo.NumRecords[*siteItr]);
                        if (patternInfo.NumRecords[*siteItr] != DmdPat1Fail[*siteItr - 1]) {
                            cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                                 << patternInfo.NumRecords[*siteItr];
                            cout << ".  Expected = " << DmdPat1Fail[*siteItr - 1] << "." << endl;
                        }
                    }
                }
            }
        


            cout << "-------------------------------------" << endl;
            cout << "  Performing CaptureFailCycles()  " << endl;
            cout << "-------------------------------------" << endl;
           
            cycleData = DIGITAL.CaptureFailCycles("AllPins", StringS("PatBurst_Pattern_1"), 1,
                    DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(Pat1FailCapture[*siteItr - 1], cycleData.CycleCount[*siteItr]);
                CHECK_EQUAL(1, cycleData.DataWordSize[*siteItr]);
            }
        }        
    }
    cout << endl << "End of DPINMaxFailModeTest)" << endl;
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed
    
}
