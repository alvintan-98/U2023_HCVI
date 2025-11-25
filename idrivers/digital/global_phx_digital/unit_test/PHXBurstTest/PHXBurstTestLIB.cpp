////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      PHXTestBurstLib.cpp
//
// Description:
//      Hardware unit test for testing Diamond PatternBurst operation.
//
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CSCSV_DigiCaptureManager.h>
#include <vector>
#include <string>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <UtlDatalogMethod.h> // for GetDatalogEnable
#include <CSCRM_ResMap.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <DMD_DigCaptMemMgr.h>

#include <unit_test/LtxUtso.h>

#include "testerbus/hwaccess/HWContext.h"
#include "registers/DPIN96.h"
#include "testerbus/resource/SlotRsrcIter.h"


using namespace std;


#define TEST_BURST              1
#define TEST_FAIL_LOG           1
#define TEST_FLAGS              1
#define TEST_DATALOG            1
#define TEST_CONDLOOP           1
#define TEST_TC_OFF_TC_ON       1
#define TEST_COMPARE_MODE       1
#define TEST_STOP_INFO          1

// *****************************************************************************

static unsigned int hut_debug_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; PHXTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in PHXTestBurst
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in PHXTestFailLog
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in PHXTestFlags
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in PHXTestDataLog

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

// ---------------------------------------------------------------------------
// This should be the 1st TEST to ensure that the correct loadboard is installed
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// ---------------------------------------------------------------------------
// This should be the 2nd TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code : " << hut_debug_code << " (0x" << std::hex << hut_debug_code << std::dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
} // TEST (SetGlobalDebugEnvironment)

bool IsBreakpointSet(const char* BPName, unsigned int hut_debug)
{
    bool brk = FALSE;
    if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName))) brk = TRUE;
    return (brk);
}

void Breakpoint(const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

void Breakpoint(const char* BPName, unsigned int hut_debug)
{
    if (hut_debug_code & hut_debug)
        EV_BreakPoint(BPName);
    else
        Breakpoint(BPName);

}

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


bool is32M(SITE site)
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCRM_ResMap* resMap = CSCRM_ResMap::getInterface();

    // get the Diamond signal ID of the first pin in the currently active Pattern Sequence pin group
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter piter = iPins.Begin(site);
    csc::SignalID signalId = UTL_DMDGetSignalID(*piter);

    // get the Diamond resource ID for the signal ID
    int dmdSite = (int) site - 1;
    std::vector<CSCRM_ResChannelPair*> *resChannels = resMap->getResChannel(signalId, dmdSite);
    csc::ResID resourceId = (*resChannels)[0]->getResource();

    // get the vector memory size of the board containing the resource ID
    CSCRM_ResourceInfo* resInfo = resMap->getResourceInfoByID(resourceId);
    csc::Slot slotNum = resInfo->getSlot();
    csc::VecMemSize memSize = instrMgr->getVMemDepth(csc::keInstrumentType_DPin96, slotNum);

    return ((memSize == CSCCardImpBase::VM_32M) || (memSize == CSCCardImpBase::VM_64M));
}

bool has32M()
{
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (is32M(*siteItr)) {
            return true;
        }
    }
    return false;
}

bool only32M()
{
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (!is32M(*siteItr)) {
            return false;
        }
    }
    return true;
}

//----------------------------------------------------------------------------
DIGITAL_COLLECT_MODE GetDigitalCollectMode(DIGITAL_COLLECT_MODE datalogOffCollectMode)
{
    bool is_on = false, is_fail = false;
    UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
    if(is_fail && datalogOffCollectMode != DIGITAL_COLLECT_ALL_PINS) 
        return DIGITAL_COLLECT_MODE::DIGITAL_COLLECT_PIN_FAILS;
    else if(is_on)
        return DIGITAL_COLLECT_MODE::DIGITAL_COLLECT_ALL_PINS;
    else
        return datalogOffCollectMode;
}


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

// ***************************************************************************** *************************

#if TEST_BURST

TEST(PHXTestBurst)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    std::cout << std::endl << std::endl << "Start of PHX Burst HUT tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        const int32 Th1CycleCount = has32M() ? 75 : 78;
        const int32 VPat1CycleCount = has32M() ? 76 : 79;
        const int32 VPat1Pat11CycleCount = has32M() ? 43 : 46;
        const int32 Th2StopOnCycleCount = 300000;
        const int32 VPat2CycleCount = 301602;
        const int32 VPat2StopOnCycleCount = 20000;
        const int32 Th3CycleCount = has32M() ? 352 : 355;
        const int32 Th4CycleCount = 352;
        const int32 Th5CycleCount = has32M() ? 352 : 355;
        const int32 Th6CycleCount = has32M() ? 34 : 37;
        const int32 Th7CycleCount = 91;

        PinML pins("AllPins");
        PinML logPins("Lbus");
        DIGITAL.SetTimeout(2);
        // Note: SetMultisiteMode() is ignored on Diamond, so GetMultisiteMode() remains unchanged
        //CHECK(DIGITAL.GetMultisiteMode() == DIGITAL_EXEC_SYNCHRONOUS);
        // DIGITAL.SetMultisiteMode(DIGITAL_EXEC_MULTISITE);
        // CHECK(DIGITAL.GetMultisiteMode() == DIGITAL_EXEC_SYNCHRONOUS);

        TMResultM resultsM;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(Th1)" << endl;
        cout << "-------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Th1"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th1)\n"));

        // EV_BreakPoint("After TestPattern(Th1)");

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(VPat1)" << endl;
        cout << "-------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("VPat1"), true, TM_PASS);

        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == VPat1CycleCount);
            if (cycleCount != VPat1CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << VPat1CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(VPat1)\n"));

        cout << "-------------------------------" << endl;
        cout << "  Performing TestPattern(VPat1.Pat11)" << endl;
        cout << "-------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("VPat1.Pat11"), true, TM_PASS);

        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == VPat1Pat11CycleCount);
            if (cycleCount != VPat1Pat11CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << VPat1Pat11CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(VPat1.Pat11)\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th2) with PatternRow & StopOnCount" << endl;
        cout << "-------------------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Th2"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th2StopOnCycleCount);
            if (cycleCount != Th2StopOnCycleCount) {
                cout << "Long burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2StopOnCycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th2)\n"));

        cout << "-------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(VPat2)" << endl;
        cout << "-------------------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("VPat2"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == VPat2CycleCount);
            if (cycleCount != VPat2CycleCount) {
                cout << "Long burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << VPat2CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(VPat2)\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with errors" << endl;
        cout << "-------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Th3"), false, TM_FAIL);
        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(Th3)\n"));

        cout << "-------------------------------------------" << endl;
        cout << "  Performing TestPattern(VPat3) with errors" << endl;
        cout << "-------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("VPat3"), false, TM_FAIL);
        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        if (RunTime.BreakpointActive("AfterBurst")) RunTime.Breakpoint("AfterBurst", StringS("After TestPattern(VPat3)\n"));

        cout << "--------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th5) with PatternRow & IgnoreFail Regions" << endl;
        cout << "--------------------------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Th5"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th5CycleCount);
            if (cycleCount != Th5CycleCount) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th5CycleCount << endl;
            }
        }
        // EV_BreakPoint("After TestPattern(Th5)");

            int ignoreCount = 0;

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th1)" << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th1"));
        resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultsM == TM_NOTEST);
        if (resultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th1CycleCount);
            if (cycleCount != Th1CycleCount) {
                cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th1CycleCount << endl;
            }
        }

        cout << "----------------------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th2) with PatternRow & StopOnCount" << endl;
        cout << "----------------------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th2"));
        DigitalPatternStatusM status;
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultsM == TM_NOTEST);
        if (resultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th2StopOnCycleCount);
            if (cycleCount != Th2StopOnCycleCount) {
                cout << "Long burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2StopOnCycleCount << endl;
            }
        }

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(VPat1)" << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("VPat1"));
        resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultsM == TM_NOTEST);
        if (resultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == VPat1CycleCount);
            if (cycleCount != VPat1CycleCount) {
                cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << VPat1CycleCount << endl;
            }
        }

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th3)" << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th3"));
        resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultsM == TM_NOTEST);
        if (resultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        cout << "----------------------------------" << endl;
        cout << "  Performing ExecutePattern(VPat3)" << endl;
        cout << "----------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("VPat3"));
        resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultsM == TM_NOTEST);
        if (resultsM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST")))
                << ".  Expected = TM_NOTEST" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th3CycleCount);
            if (cycleCount != Th3CycleCount) {
                cout << "Failing burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th3CycleCount << endl;
            }
        }

        cout << "-----------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), ReadPatternStatus()" << endl;
        cout << "-----------------------------------------------------" << endl;

        unsigned int poll_cnt = 0;
        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        while (status == DIGITAL_PATTERN_RUNNING) {
            poll_cnt++;
            DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th2StopOnCycleCount);
            if (cycleCount != Th2StopOnCycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2StopOnCycleCount << endl;
            }
        }

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPattern()" << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th2StopOnCycleCount);
            if (cycleCount != Th2StopOnCycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2StopOnCycleCount << endl;
            }
        }

        cout << "--------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), WaitForPatternResult()" << endl;
        cout << "--------------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        resultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        // Repeated call to WaitForPatternResult() should return the previous result
        resultsM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            cout << "  Repeated calls to WaitForPatternResult() should return the previous result" << endl;
        }

        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th2StopOnCycleCount);
            if (cycleCount != Th2StopOnCycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th2StopOnCycleCount << endl;
            }
        }

        cout << "-------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th2), Abort Pattern()" << endl;
        cout << "-------------------------------------------------" << endl;

        DIGITAL.StartPattern(StringS("Th2"));
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount < Th2StopOnCycleCount);
            if (cycleCount >= Th2StopOnCycleCount) {
                cout << "Long burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected < " << Th2StopOnCycleCount << endl;
            }
        }

        cout << "------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th7) with MatchVector" << endl;
        cout << "------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Th7"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        //      TODO: Because of match vector, this will fail until Gary provides UserVector to TesterVector conversion
        if (onTester) {
            int32 cycleCount = instrMgr->getOmniCycleCount();
            CHECK(cycleCount == Th7CycleCount);
            if (cycleCount != Th7CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th7CycleCount << endl;
            }
        }
        // EV_BreakPoint("After TestPattern(Th7)");

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th6) with User Stop & MatchVector" << endl;
        cout << "------------------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Th6"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == Th6CycleCount);
            if (cycleCount != Th6CycleCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << Th6CycleCount << endl;
            }
        }
        // EV_BreakPoint("After TestPattern(Th6)");

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(VPat4.Pat44) label before MatchVector" << endl;
        cout << "------------------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("VPat4.Pat44"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == 55);
            if (cycleCount != 55) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = 55" << endl;
            }
        }

        cout << "------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(VPat4.Pat55) label after MatchVector" << endl;
        cout << "------------------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("VPat4.Pat55"), false, TM_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == 48);
            if (cycleCount != 48) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = 48" << endl;
            }
        }

        // only perform these tests if the adapter board references a 32M DPIN96 board
        if (only32M()) {

            cout << "------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th4) with IgnoreCount" << endl;
            cout << "------------------------------------------------" << endl;

            resultsM = DIGITAL.TestPattern(StringS("Th4"), false, TM_PASS);
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            if (onTester) {
                int32 cycleCount = instrMgr->getTotalCycleCount();
                CHECK(cycleCount == Th4CycleCount);
                if (cycleCount != Th4CycleCount) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th4CycleCount << endl;
                }
            }
            // EV_BreakPoint("After TestPattern(Th4) with IgnoreCount");

            cout << "--------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th3, IgnoreCount)" << endl;
            cout << "--------------------------------------------" << endl;

            int ignoreCount = 20;
            resultsM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(ignoreCount), false, TM_PASS);
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            if (onTester) {
                int32 cycleCount = instrMgr->getTotalCycleCount();
                CHECK(cycleCount == Th3CycleCount);
                if (cycleCount != Th3CycleCount) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th3CycleCount << endl;
                }
            }
            // EV_BreakPoint("After TestPattern(Th3, Modes) with IgnoreCount");


            cout << "--------------------------------------------" << endl;
            cout << "  Performing TestPattern(VPat3, IgnoreCount)" << endl;
            cout << "--------------------------------------------" << endl;

            ignoreCount = 20;
            resultsM = DIGITAL.TestPattern(StringS("VPat3"), DigitalBurstModes(ignoreCount), false, TM_PASS);
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            if (onTester) {
                int32 cycleCount = instrMgr->getTotalCycleCount();
                CHECK(cycleCount == Th3CycleCount);
                if (cycleCount != Th3CycleCount) {
                    cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th3CycleCount << endl;
                }
            }
            //            EV_BreakPoint("After TestPattern(VPat3, Modes) with IgnoreCount");

            ignoreCount = 0;

            cout << "---------------------------------------------" << endl;
            cout << "  Performing StartPattern(Th3, IgnoreCount)" << endl;
            cout << "---------------------------------------------" << endl;

            ignoreCount = 19;
            DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(ignoreCount));
            resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK(resultsM == TM_FAIL);
            if (resultsM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }

            // Repeated call to WaitForPatternResult() should return the previous result
            resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK(resultsM == TM_FAIL);
            if (resultsM != TM_FAIL) {
                cout << "  Repeated calls to WaitForPatternResult() should return the previous result" << endl;
            }

            if (onTester) {
                int32 cycleCount = instrMgr->getTotalCycleCount();
                CHECK(cycleCount == Th3CycleCount);
                if (cycleCount != Th3CycleCount) {
                    cout << "Failing burst (StartPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th3CycleCount << endl;
                }
            }

            cout << "---------------------------------------------" << endl;
            cout << "  Performing StartPattern(VPat3, IgnoreCount)" << endl;
            cout << "---------------------------------------------" << endl;

            ignoreCount = 19;
            DIGITAL.StartPattern(StringS("VPat3"), DigitalBurstModes(ignoreCount));
            resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK(resultsM == TM_FAIL);
            if (resultsM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }
            if (onTester) {
                int32 cycleCount = instrMgr->getTotalCycleCount();
                CHECK(cycleCount == Th3CycleCount);
                if (cycleCount != Th3CycleCount) {
                    cout << "Failing burst (StartPattern) cycle count = " << cycleCount;
                    cout << ".  Expected = " << Th3CycleCount << endl;
                }
            }
        }

        int first_active_site(-1), second_active_site(-1);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            if (first_active_site == -1) {
                first_active_site = *siteItr;
            }
            else if (second_active_site == -1) {
                second_active_site = *siteItr;
                break;
            }
        }

        // Run match tests only when there are at least two sites active
        if (onTester && (second_active_site != -1)) { // START SERIAL MATCH TEST

            cout << "----------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th7) with Serialized MatchVector (Pass/Pass) " << endl;
            cout << "----------------------------------------------------------------------" << endl;

            resultsM = DIGITAL.TestPattern(StringS("Th7"), false, TM_PASS);
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }

            Sites SavedSites = ActiveSites;
            // Serialize sites
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                RunTime.SetActiveSites(*siteItr);
                resultsM = DIGITAL.TestPattern(StringS("Th7"), false, TM_PASS);
                CHECK(resultsM == TM_PASS);
                if (resultsM != TM_PASS) cout << "Site " << *siteItr << " Serialized Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }

            // restore active sites
            RunTime.SetActiveSites(SavedSites);

        } // END SERIAL MATCH TEST

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Testing Unsupported D96 APIs " << endl;
        cout << "----------------------------------------------------------------------" << endl;

        // testing unsupported APIs for error handling
        DIGITAL.SetJSRIAddress(StringM("VPat4.Pat44"));
        (void) DIGITAL.GetJSRIAddress(); // This will NOT produce an error because reading from cache is not an invalid operation
        DIGITAL.SetActiveKeepAlivePattern(Pattern("VPat1"));
        (void) DIGITAL.GetActiveKeepAlivePattern();
        DIGITAL.ClearActiveKeepAlivePattern();
    }
    std::cout << "End of PHX Burst HUT tests" << std::endl;
}

#endif

#if TEST_FAIL_LOG

TEST(PHXTestFailLog)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    std::cout << std::endl << std::endl << "Start of PHX Fail Log HUT tests" << std::endl << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        StringS Burst_Th1 = "Th1";        // "regular" pattern, no failures
        StringS Burst_Th2 = "Th2";        // long, low-speed pattern
        StringS Burst_Th3 = "Th3";        // pattern with failures (half-way-thru)
        StringS Burst_Th4 = "Th4";        // pattern with failures and ignoreCount to ignore them all

        const int32 Th1CycleCount = 78;
        const int32 Th2StopOnCycleCount = 300000;
        const int32 Th3CycleCount = 355;
        const int32 Th4CycleCount = 355;

        PinML pins("AllPins");
        PinML logPins("Lbus");
        DIGITAL.SetTimeout(2);

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        DigitalPackedFailsStruct cycleData;
        TMResultM resultsM;

        // testing unsupported APIs for error handling
        std::cout << "-------------------------------------" << std::endl;
        std::cout << "  Testing invalid pattern calls  " << std::endl;
        std::cout << "-------------------------------------" << std::endl;
        StringS pat("VPat4.Pat4");
        DIGITAL.CaptureFailCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
        DIGITAL.CaptureAllCycles(logPins, pat, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);

        // can only be run on the tester because it depends on specific hardware behavior
        if (!evc_RunTime::ConnectedToTester()) {
            std::cout << "Simulation: Skipping PHX Fail Log HUT tests" << std::endl;
        }
        else {

            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            CSCSV_DigiCaptureManager* captMgr = CSCSV_DigiCaptureManager::getInstance();

                    cout << "-------------------------------------------" << endl;
                    cout << "  Performing TestPattern(VPat3, StopOnFail)" << endl;
                    cout << "-------------------------------------------" << endl;

                    const int32 Th3CycleCount = has32M() ? 352 : 355;

                    int ignoreCount = 0;

            printf("Capture Start Address = %d\n", (int) DMD_DigCaptMemMgr::getInstance()->getNextAvailAddr());

            std::cout << "-------------------------------------" << std::endl;
            std::cout << "  Performing CaptureFailCycles(Th1)  " << std::endl;
            std::cout << "-------------------------------------" << std::endl;

            // check CaptureFailCycles with pack-by-cycle format
            int startCycle = 1;
            int numCycles = 1000;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 0);
                CHECK(cycleData.DataWordSize[*siteItr] == 0);
            }
            if (IsBreakpointSet("After CaptureFailCycles(Th1) - Dumping Fail Data Packed by Cycles:", 0x00000100)) {
                std::cout << "After CaptureFailCycles(Th1) - Dumping Fail Data Packed by Cycles:" << std::endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureFailCycles(Th1) - Dumping Fail Data Packed by Cycles:", 0x00000100);
            }

            // check CaptureFailCycles with pack-by-pins format
            startCycle = 1;
            numCycles = 1000;
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 0);
                CHECK(cycleData.DataWordSize[*siteItr] == 0);
            }
            if (IsBreakpointSet("CaptureFailCycles(Th1) - Dumping Fail Data Packed by Pins:", 0x00000100)) {
                std::cout << "CaptureFailCycles(Th1) - Dumping Fail Data Packed by Pins:" << std::endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("CaptureFailCycles(Th1) - Dumping Fail Data Packed by Pins:", 0x00000100);
            }

            std::cout << "------------------------------------" << std::endl;
            std::cout << "  Performing CaptureAllCycles(Th1)  " << std::endl;
            std::cout << "------------------------------------" << std::endl;

            // check CaptureAllCycles with pack-by-cycle format
            startCycle = 1;
            numCycles = 1000;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 75);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Cycles:", 0x00000100)) {
                std::cout << "After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Cycles:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Cycles:", 0x00000100);
            }

            // check CaptureAllCycles with pack-by-pins format
            startCycle = 1;
            numCycles = 1000;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 75);
                CHECK(cycleData.DataWordSize[*siteItr] == 3);
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Pins:", 0x00000100)) {
                std::cout << "After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Pins:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("After CaptureAllCycles(Th1) - Dumping All Cycle Data Packed by Pins:", 0x00000100);
            }

            std::cout << "---------------------------------------------------" << std::endl;
            std::cout << "  Performing CaptureAllCycles(Th1) with MaxFail=1  " << std::endl;
            std::cout << "---------------------------------------------------" << std::endl;

            // check captureAllCycles with maxFail limit = 1
            startCycle = 1;
            numCycles = 1;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 1);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) with MaxFail=1 - Dumping All Cycle Data Packed by Cycles:", 0x00000100)) {
                std::cout << "After CaptureAllCycles(Th1) with MaxFail=1 - Dumping All Cycle Data Packed by Cycles:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureAllCycles(Th1) with MaxFail=1 - Dumping All Cycle Data Packed by Cycles:", 0x00000100);
            }

            std::cout << "-------------------------------------------------------" << std::endl;
            std::cout << "  Performing CaptureAllCycles(Th1) with StartCycle=21  " << std::endl;
            std::cout << "-------------------------------------------------------" << std::endl;

            // check captureAllCycles with startCycle = 21
            startCycle = 21;
            numCycles = 1000;
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th1, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 55);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
            }
            if (IsBreakpointSet("After CaptureAllCycles(Th1) with StartCycle=21 - Dumping All Cycle Data Packed by Cycles:", 0x00000100)) {
                std::cout << "After CaptureAllCycles(Th1) with StartCycle=21 - Dumping All Cycle Data Packed by Cycles:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("After CaptureAllCycles(Th1) with StartCycle=21 - Dumping All Cycle Data Packed by Cycles:", 0x00000100);
            }

            std::cout << "-------------------------------------" << std::endl;
            std::cout << "  Performing CaptureFailCycles(Th3)  " << std::endl;
            std::cout << "-------------------------------------" << std::endl;

            // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 2);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
                CHECK(cycleData.FailCycles[*siteItr][0] == 19);
                CHECK(cycleData.FailCycles[*siteItr][1] == 20);
                CHECK(cycleData.Data[*siteItr][0] == 0x55550000);
                CHECK(cycleData.Data[*siteItr][1] == 0xffff0000);
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                std::cout << "CaptureFailCycles(Th3) - Dumping Fail Data Packed by Cycles:" << std::endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }


            // check captureFailCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_PINS, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 2);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
                CHECK(cycleData.FailCycles[*siteItr][0] == 19);
                CHECK(cycleData.FailCycles[*siteItr][1] == 20);
                CHECK(cycleData.Data[*siteItr][0] == 0x40000000);
                CHECK(cycleData.Data[*siteItr][1] == 0xc0000000);
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                std::cout << "After CaptureFailCycles(Th3) - Dumping Fail Data Packed by Pins:" << std::endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }


            std::cout << "-------------------------------------" << std::endl;
            std::cout << "  Performing CaptureFailCycles(Th3), startCount = 0  " << std::endl;
            std::cout << "-------------------------------------" << std::endl;

            // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 0, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 2);
            }


            std::cout << "-------------------------------------" << std::endl;
            std::cout << "  Performing CaptureFailCycles(Th3), startCount = -1  " << std::endl;
            std::cout << "-------------------------------------" << std::endl;

            // check captureFailCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, -1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 0);
            }



            std::cout << "----------------------------------------------------" << std::endl;
            std::cout << "  Performing CaptureFailCycles(Th3) with MaxFail=1  " << std::endl;
            std::cout << "----------------------------------------------------" << std::endl;

            // check captureFailCycles with maxFail limit = 1
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, 1);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 1);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
                CHECK(cycleData.FailCycles[*siteItr][0] == 19);
                CHECK(cycleData.Data[*siteItr][0] == 0x55550000);
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                std::cout << "After CaptureFailCycles(Th3) with MaxFail=1 - Dumping Fail Data Packed by Cycles:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }

            std::cout << "--------------------------------------------------------" << std::endl;
            std::cout << "  Performing CaptureFailCycles(Th3) with StartCycle=20  " << std::endl;
            std::cout << "--------------------------------------------------------" << std::endl;

            // check captureFailCycles with startCycle = 20
            cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 20, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 1);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
                CHECK(cycleData.FailCycles[*siteItr][0] == 20);
                CHECK(cycleData.Data[*siteItr][0] == 0xffff0000);
            }
            if (IsBreakpointSet("CaptureFailCycles(Th3)", 0x00000100)) {
                std::cout << "After CaptureFailCycles(Th3) with StartCycle=20 - Dumping Fail Data Packed by Cycles:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(Th3)", 0x00000100);
            }

            std::cout << "------------------------------------" << std::endl;
            std::cout << "  Performing CaptureAllCycles(Th3)  " << std::endl;
            std::cout << "------------------------------------" << std::endl;

            // check captureAllCycles with pack-by-cycles format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 352);
                CHECK(cycleData.DataWordSize[*siteItr] == 1);
            }
            if (IsBreakpointSet("CaptureAllCycles(Th3)", 0x00000100)) {
                std::cout << "After CaptureAllCycles(Th3) - Dumping Data Packed by Cycles:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureAllCycles(Th3)", 0x00000100);
            }

            // check captureAllCycles with pack-by-pins format
            cycleData = DIGITAL.CaptureAllCycles(logPins, Burst_Th3, 1, DIGITAL_PACK_BY_PINS, 1, 1000);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(cycleData.CycleCount[*siteItr] == 352);
                CHECK(cycleData.DataWordSize[*siteItr] == 11);
            }
            if (IsBreakpointSet("CaptureAllCycles(Th3)", 0x00000100)) {
                std::cout << "After CaptureAllCycles(Th3) - Dumping Data Packed by Pins:" << std::endl;
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
                Breakpoint("CaptureAllCycles(Th3)", 0x00000100);
            }

            if (only32M()) {

                std::cout << "-------------------------------------" << std::endl;
                std::cout << "  Performing CaptureFailCycles(Th4)  " << std::endl;
                std::cout << "-------------------------------------" << std::endl;

              cycleData = DIGITAL.CaptureFailCycles(logPins, Burst_Th4, 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
              for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                  CHECK(cycleData.CycleCount[*siteItr] == 0);
                  CHECK(cycleData.DataWordSize[*siteItr] == 0);
              }
                if (IsBreakpointSet("CaptureFailCycles(Th4)", 0x00000100)) {
                    std::cout << "After CaptureFailCycles(Th4) - Dumping Fail Data Packed by Cycles:" << std::endl;
                    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                    Breakpoint("CaptureFailCycles(Th4)", 0x00000100);
                }
            }
        }
    }
    std::cout << "End of PHX Fail Log HUT tests" << std::endl << std::endl;
}

#endif

#if TEST_FLAGS
TEST(PHXTestFlags)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    std::cout << std::endl << "Start of PHX Flags HUT tests" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        // testing unsupported APIs for error handling
        UnsignedM count;
        UnsignedM1D counts;
        SiteIter siteItr = ActiveSites.Begin();
        flags = true;
        flags[*siteItr] = false;
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F1, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F2, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_F3, flags); // illegal to mix flag values per site
        DIGITAL.SetFlag(DIGITAL_FLAG_FAIL, false); // FAIL flag is read-only
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, true); // illegal to set CPU flag true
        status = DIGITAL.WaitForFlag(DIGITAL_FLAG_FAIL, true); // illegal to wait for FAIL flag
        BoolM1D useqFlags;
        DIGITAL.ReadFlag(pins, DIGITAL_FLAG_USEQ_F1, useqFlags, UTL_VOID);
        DIGITAL.ReadFlag(pins, DIGITAL_FLAG_USEQ_F2, useqFlags, UTL_VOID);
        DIGITAL.ReadFlag(pins, DIGITAL_FLAG_USEQ_F3, useqFlags, UTL_VOID);
        DIGITAL.ReadCounter(DIGITAL_COUNTER_CA, count, UnsignedM(0));
        DIGITAL.ReadCounter(pins, DIGITAL_COUNTER_CA, counts, UnsignedM(0));

        // can only run the rest of this test on hardware because it depends on specific hardware behavior
        if (!evc_RunTime::ConnectedToTester()) {
            std::cout << "Simulation: Skipping rest of PHX Flags HUT tests" << std::endl;
        }
        else {

            DIGITAL.SetTimeout(2);

            const int32 Th3CycleCount = has32M() ? 352 : 355;

            // check Read of per-site global FLAG_FAIL
            DIGITAL.ExecutePattern(StringS("Th3"));
            DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, flags, true);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(true, flags[*siteItr]);
            }

            // check Read of per-pin FLAG_FAIL
            BoolM1D pinFailFlags;
            DIGITAL.ReadFlag(pins, DIGITAL_FLAG_FAIL, pinFailFlags, true);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(true, pinFailFlags[*siteItr][0]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][1]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][16]);
                CHECK_EQUAL(true, pinFailFlags[*siteItr][17]);
            }

            // check Read of per-site CYCLE_COUNTER
            UnsignedM cycles;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, Th3CycleCount);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(Th3CycleCount, cycles[*siteItr]);
            }

            // check Read of per-pin fail counts
            UnsignedM1D pinFailCounts(pins.GetNumPins(), UnsignedM(10));
            DIGITAL.ReadCounter(pins, DIGITAL_FAIL_COUNTER, pinFailCounts, UnsignedM(1));
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(1, pinFailCounts[*siteItr][0]);
                CHECK_EQUAL(2, pinFailCounts[*siteItr][1]);
                CHECK_EQUAL(1, pinFailCounts[*siteItr][16]);
                CHECK_EQUAL(2, pinFailCounts[*siteItr][17]);
            }

            DIGITAL.SetTimeout(5);

            if (only32M()) {

                cout << "------------------------------------------------------" << endl;
                cout << "  Performing StartPattern(Th8) with Loop on CPU flag" << endl;
                cout << "------------------------------------------------------" << endl;

                DIGITAL.StartPattern(StringS("Th8"));
                TMResultM results = DIGITAL.WaitForPatternResult(TM_NOTEST);
                CHECK(results == TM_NOTEST);
                if (results != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
                    }
                }
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                CHECK(status == false);

                // advance past the LOOP_CPU pattern loop
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
                CHECK(status == false);

                results = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(results == TM_PASS);
                if (results != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }

                cout << "--------------------------------------------------------" << endl;
                cout << "  Performing ExecutePattern(Th8) with Loop on CPU flag" << endl;
                cout << "--------------------------------------------------------" << endl;

                DIGITAL.ExecutePattern(StringS("Th8"));
                results = DIGITAL.WaitForPatternResult(TM_NOTEST);
                CHECK(results == TM_NOTEST);
                if (results != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
                    }
                }

                // advance past the LOOP_CPU pattern loop
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
                CHECK(status == false);

                results = DIGITAL.WaitForPatternResult(TM_NOTEST);
                CHECK(results == TM_NOTEST);
                if (results != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
                    }
                }

                cout << "-----------------------------------------------------" << endl;
                cout << "  Performing TestPattern(Th8) with Loop on CPU flag" << endl;
                cout << "-----------------------------------------------------" << endl;

                results = DIGITAL.TestPattern(StringS("Th8"), false, TM_NOTEST);
                CHECK(results == TM_NOTEST);
                if (results != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
                    }
                }

                // advance past the LOOP_CPU pattern loop
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
                CHECK(status == false);

                results = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(results == TM_PASS);
                if (results != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }

                cout << "------------------------------------------------------------" << endl;
                cout << "  Performing StartPattern(Th9) with Loop on F1/F2/F3 flags" << endl;
                cout << "------------------------------------------------------------" << endl;

                DIGITAL.StartPattern(StringS("Th9"));

                // wait for F1 to be set, then clear it and wait for F1 to be clear
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
                CHECK(status == false);
                DIGITAL.SetFlag(DIGITAL_FLAG_F1, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, false);
                CHECK(status == false);

                // wait for F2 to be set, then clear it and wait for F2 to be clear
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
                CHECK(status == false);
                DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
                CHECK(status == false);

                // wait for F3 to be set, then clear it and wait for F3 to be clear
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
                CHECK(status == false);
                DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
                CHECK(status == false);

                results = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(results == TM_PASS);
                if (results != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }

                cout << "---------------------------------------------------------" << endl;
                cout << "  Performing StartPattern(Th10) with Repeat on CPU flag" << endl;
                cout << "---------------------------------------------------------" << endl;

                DIGITAL.StartPattern(StringS("Th10"));
                results = DIGITAL.WaitForPatternResult(TM_NOTEST);
                CHECK(results == TM_NOTEST);
                if (results != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
                    }
                }

                // wait for the CPU flag to be set, clear it, and wait for it to be clear
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                CHECK(status == false);
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
                CHECK(status == false);

                results = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(results == TM_PASS);
                if (results != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }

                cout << "----------------------------------------------------------------------" << endl;
                cout << "  Performing StartPattern(Th10) with Repeat on CPU flag (Site1 only)" << endl;
                cout << "----------------------------------------------------------------------" << endl;

                Sites savedSites = ActiveSites;
                RunTime.SetActiveSites(SITE_1);

                DIGITAL.StartPattern(StringS("Th10"));
                results = DIGITAL.WaitForPatternResult(TM_NOTEST);
                CHECK(results == TM_NOTEST);
                if (results != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
                    }
                }

                // wait for the CPU flag to be set, clear it, and wait for it to be clear
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                CHECK(status == false);
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
                CHECK(status == false);

                results = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(results == TM_PASS);
                if (results != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }

                //
                // now do the same thing again to make sure the sequencer was not left running due to site disabling
                //

                DIGITAL.StartPattern(StringS("Th10"));
                results = DIGITAL.WaitForPatternResult(TM_NOTEST);
                CHECK(results == TM_NOTEST);
                if (results != TM_NOTEST) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                        << ".  Expected = TM_NOTEST" << endl;
                    }
                }

                // wait for the CPU flag to be set, clear it, and wait for it to be clear
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
                CHECK(status == false);
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
                status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
                CHECK(status == false);

                results = DIGITAL.WaitForPatternResult(TM_PASS);
                CHECK(results == TM_PASS);
                if (results != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                    }
                }

                RunTime.SetActiveSites(savedSites);
            } // if (only32M())

        }
    }

    std::cout << "End of PHX Flags HUT tests" << std::endl;
}

#endif

#if TEST_DATALOG

TEST(PHXTestDataLog)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    // can only be run on the tester because it depends on logging specific errors
    if (!evc_RunTime::ConnectedToTester()) {
        std::cout << std::endl << std::endl << "Skipping PHX Data Log HUT tests" << std::endl;
        return;
    }

    std::cout << std::endl << std::endl;
    std::cout << "Start of PHX Data Log HUT tests" << std::endl;

    const int maxFails = 10;
    const bool enableDlog = true;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        DIGITAL.SetTimeout(599);

        // connect
        PinML pins("AllPins");
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        cout << "--------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN" << endl;
        cout << "--------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        TMResultM resultsM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);

        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
        // DumpPatternInfo(patternInfo);

        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternInfo.Count[*siteItr][0] == 19);
                CHECK(patternInfo.Count[*siteItr][1] == 20);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 18);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 19);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 30);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 31);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS" << endl;
        cout << "----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        resultsM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        // DumpPatternInfo(patternInfo);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

        DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
        // DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 16);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 32);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);

                CHECK(patternPinInfo.DatalogChar[*siteItr][0] == ".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F");
                CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
            }
        }

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th16) with exactly one single fail" << endl;
        cout << "----------------------------------------------------------------------" << endl;
        {
            // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
            resultsM = DIGITAL.TestPattern(StringS("Th16"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 1), enableDlog);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultsM == TM_FAIL);

            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 1);
            if (numPatInfoRecs != 1)
                cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;

            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Th16");
            CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

            patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
                if (patternInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                }
            }
        }

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
        resultsM = DIGITAL.TestPattern(StringS("Th3"), DigitalBurstModes(DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        // DumpPatternInfo(patternInfo);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_ALL_PINS));

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        // DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 16);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 32);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);

                CHECK(patternPinInfo.DatalogChar[*siteItr][0] == ".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F");
                CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
            }
        }

        cout << "--------------------------------------------------" << endl;
        cout << "  Performing ExecutePattern(Th3) without Datalog" << endl;
        cout << "--------------------------------------------------" << endl;

        DIGITAL.ExecutePattern(StringS("Th3"));

        // check datalog results are empty for ExecutePattern()
        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 0);
        if (numPatInfoRecs != 0) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        // DumpPatternInfo(patternInfo);

        CHECK(patternInfo.NumRecords == 0);
        CHECK(patternInfo.Result == TM_NOTEST);
        CHECK(patternInfo.Mode == UTL_VOID);
        CHECK(patternInfo.Count == UTL_VOID);

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        // DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.NumRecords == 0);
        CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
        CHECK(patternPinInfo.PinStatus == UTL_VOID);

        cout << "---------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_PATTERN" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();

        //        CHECK(patternInfo.Burst != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th3");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternInfo.Count[*siteItr][0] == 19);
                CHECK(patternInfo.Count[*siteItr][1] == 20);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 18);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 19);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat3");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat3");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 30);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 31);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        cout << "-----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_PIN_FAILS" << endl;
        cout << "-----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PIN_FAILS
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
        resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        // DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 16);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 32);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);

                CHECK(patternPinInfo.DatalogChar[*siteItr][0] == ".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F");
                CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
            }
        }

        cout << "----------------------------------------------------------------------" << endl;
        cout << "  Performing StartPattern(Th3) with Datalog DIGITAL_COLLECT_ALL_PINS" << endl;
        cout << "----------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_ALL_PINS
        DIGITAL.StartPattern(StringS("Th3"), DigitalBurstModes(DIGITAL_COLLECT_ALL_PINS, maxFails), enableDlog);
        resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternPinInfo = DIGITAL.GetPatternPinInfo();
        // DumpPatternPinInfo(patternPinInfo);

        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternPinInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 16);
                CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 32);

                CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == false);
                CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);

                CHECK(patternPinInfo.DatalogChar[*siteItr][0] == ".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F");
                CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
            }
        }

        cout << "-----------------------------------------------------------------------------------" << endl;
        cout << "  Performing TestPattern(Th12) on long burst with Datalog DIGITAL_COLLECT_PATTERN" << endl;
        cout << "-----------------------------------------------------------------------------------" << endl;

        // check datalog results for mode DIGITAL_COLLECT_PATTERN
        resultsM = DIGITAL.TestPattern(StringS("Th12"), DigitalBurstModes(DIGITAL_COLLECT_PATTERN, maxFails), enableDlog);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_FAIL);

        numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == 2);
        if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

        patternInfo = DIGITAL.GetPatternInfo();
        // DumpPatternInfo(patternInfo);

        CHECK(patternInfo.Setup != UTL_VOID);
        CHECK(patternInfo.BurstName == "Th12");
        CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PATTERN));

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == 2);
            if (patternInfo.NumRecords[*siteItr] != 2) {
                cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                cout << ".  Expected = 2." << endl;
            }

            if (patternInfo.NumRecords[*siteItr] == 2) {

                CHECK(patternInfo.Count[*siteItr][0] == 100011);
                CHECK(patternInfo.Count[*siteItr][1] == 100012);

                CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);

                CHECK(patternInfo.VecOffset[*siteItr][0] == 60);
                CHECK(patternInfo.VecOffset[*siteItr][1] == 61);

                CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat9");
                CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat9");

                CHECK(patternInfo.SourceLine[*siteItr][0] == 72);
                CHECK(patternInfo.SourceLine[*siteItr][1] == 73);

                CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);

                CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
            }
        }

        if (only32M()) {

            cout << "-------------------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th11) with Loop on CPU flag and delayed fail datalog" << endl;
            cout << "-------------------------------------------------------------------------------" << endl;

            resultsM = DIGITAL.TestPattern(StringS("Th11"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultsM == TM_NOTEST);
            if (resultsM != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
                }
            }

            // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
            //            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            //            CHECK(numPatInfoRecs == 0);
            //            if (numPatInfoRecs != 0) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

            // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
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
            // DumpPatternPinInfo(patternPinInfo);
            CHECK(patternPinInfo.NumRecords == 0);
            CHECK(patternPinInfo.Pins == UTL_VOID);
            CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
            CHECK(patternPinInfo.PinStatus == UTL_VOID);

            // advance past the LOOP_CPU pattern loop
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);

            // wait for pattern to complete, which should also perform delayed datalogging
            resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK(resultsM == TM_FAIL);
            if (resultsM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }

            // check that datalog results contain two fail records
            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 2);
            if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

            // check that datalog pattern results contain two fail records
            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Th11");
            CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }
                else {

                    //cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.VecOffset[*siteItr][0] == 18);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 19);
                    CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat8");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat8");
                    CHECK(patternInfo.SourceLine[*siteItr][0] == 30);
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 31);
                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                }
            }

            // check that datalog pin results contain two fail records
            patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
                if (patternPinInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }
                else {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 16);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 32);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);

                    CHECK(patternPinInfo.DatalogChar[*siteItr][0] == ".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F");
                    CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
                }
            }

            cout << "-------------------------------------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th8) with Loop on CPU flag and delayed pass datalog" << endl;
            cout << "-------------------------------------------------------------------------------" << endl;

            resultsM = DIGITAL.TestPattern(StringS("Th8"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultsM == TM_NOTEST);
            if (resultsM != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
                }
            }

            // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
            //            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            //            CHECK(numPatInfoRecs == 0);
            //            if (numPatInfoRecs != 0) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

            // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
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
            // DumpPatternPinInfo(patternPinInfo);

            CHECK(patternPinInfo.NumRecords == 0);
            CHECK(patternPinInfo.Pins == UTL_VOID);
            CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
            CHECK(patternPinInfo.PinStatus == UTL_VOID);

            // advance past the LOOP_CPU pattern loop
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);

            // wait for pattern to complete, which should also perform delayed datalogging
            resultsM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }

            // check that datalog results contain one pass record
            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 1);
            if (numPatInfoRecs != 1) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;

            // check that datalog pattern results contain one pass record
            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Th8");
            CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_PASS);
                CHECK(patternInfo.NumRecords[*siteItr] == 1);
                if (patternInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                }
                else {

//                    cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.VecOffset[*siteItr][0] == 20);
                    CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat5");
                    CHECK(patternInfo.SourceLine[*siteItr][0] == 35);
                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                }
            }

            // check that datalog pin results contain one pass record
            patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
                if (patternPinInfo.NumRecords[*siteItr] != 1) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 1." << endl;
                }
                else {
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 0);
                }
            }

            cout << "--------------------------------------------------------------------------------" << endl;
            cout << "  Performing StartPattern(Th11) with Loop on CPU flag and delayed fail datalog" << endl;
            cout << "--------------------------------------------------------------------------------" << endl;

            DIGITAL.StartPattern(StringS("Th11"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultsM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultsM == TM_NOTEST);
            if (resultsM != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
                }
            }

            // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
            //            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            //            CHECK(numPatInfoRecs == 0);
            //            if (numPatInfoRecs != 0) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

            // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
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
            // DumpPatternPinInfo(patternPinInfo);
            CHECK(patternPinInfo.NumRecords == 0);
            CHECK(patternPinInfo.Pins == UTL_VOID);
            CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
            CHECK(patternPinInfo.PinStatus == UTL_VOID);

            // advance past the LOOP_CPU pattern loop
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);

            // wait for pattern to complete, which should also perform delayed datalogging
            resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK(resultsM == TM_FAIL);
            if (resultsM != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }

            // check that datalog results contain two fail records
            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 2);
            if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

            // check that datalog pattern results contain two fail records
            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "Th11");
            CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }
                else {

//                    cout << "cycle count (site " << (int) *siteItr << ") = " << patternInfo.Count[*siteItr] << endl;

                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.VecOffset[*siteItr][0] == 18);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 19);
                    CHECK(patternInfo.SourceFile[*siteItr][0] == "Pat8");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "Pat8");
                    CHECK(patternInfo.SourceLine[*siteItr][0] == 30);
                    CHECK(patternInfo.SourceLine[*siteItr][1] == 31);
                    CHECK(patternInfo.ScanRegister[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanRegister[*siteItr][1] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][0] == -1);
                    CHECK(patternInfo.ScanBit[*siteItr][1] == -1);
                }
            }

            // check that datalog pin results contain two fail records
            patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
                if (patternPinInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }
                else {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 16);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 32);

                    CHECK(patternPinInfo.PinStatus[*siteItr][0][0] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][2] == true);
                    CHECK(patternPinInfo.PinStatus[*siteItr][0][3] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][0] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][1] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][2] == false);
                    CHECK(patternPinInfo.PinStatus[*siteItr][1][3] == false);

                    CHECK(patternPinInfo.DatalogChar[*siteItr][0] == ".F.F.F.F.F.F.F.F.F.F.F.F.F.F.F.F");
                    CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF");
                }
            }

            cout << "--------------------------------------------------------------------------------" << endl;
            cout << "  Performing StartPattern(Th8) with Loop on CPU flag and delayed pass datalog" << endl;
            cout << "--------------------------------------------------------------------------------" << endl;

            DIGITAL.StartPattern(StringS("Th8"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            resultsM = DIGITAL.WaitForPatternResult(TM_NOTEST);
            CHECK(resultsM == TM_NOTEST);
            if (resultsM != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                    << ".  Expected = TM_NOTEST" << endl;
                }
            }

            // check that number of datalog records is zero because of early exit due to "Loop on CPU flag"
            numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 0);
            if (numPatInfoRecs != 0) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 0." << endl;

            // check that datalog pattern results are empty because of early exit due to "Loop on CPU flag"
            patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);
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
            // DumpPatternPinInfo(patternPinInfo);
            CHECK(patternPinInfo.NumRecords == 0);
            CHECK(patternPinInfo.Pins == UTL_VOID);
            CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
            CHECK(patternPinInfo.PinStatus == UTL_VOID);

            // advance past the LOOP_CPU pattern loop
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);

            // wait for pattern to complete, which should also perform delayed datalogging
            resultsM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(resultsM == TM_PASS);
            if (resultsM != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }

        }
    }
    std::cout << "End of PHX Data Log HUT tests" << std::endl;
}

#endif

#if TEST_CONDLOOP

TEST(PHXTestCondLoop)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    // can only be run on the tester because it depends on specific hardware behavior
    if (!evc_RunTime::ConnectedToTester()) {
        std::cout << std::endl << "Skipping PHX Conditional Loop HUT tests" << std::endl;
        return;
    }

    std::cout << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    std::cout << "Start of PHX Conditional Loop HUT tests" << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    {
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;

        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        if (only32M()) {

            CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
            DIGITAL.SetTimeout(1);

            cout << "------------------------------------------------------------" << endl;
            cout << "  Performing StartPattern(Th13) with CLoop on F1/F2/F3 flags" << endl;
            cout << "------------------------------------------------------------" << endl;

            DIGITAL.StartPattern(StringS("Th13"));

            // wait for F2 to be set, then clear it and wait for F2 to be clear
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(status == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, false);
            CHECK(status == false);

            // wait for F2 to be set, then clear it and wait for F2 to be clear
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, true);
            CHECK(status == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_F3, false);
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F3, false);
            CHECK(status == false);

            TMResultM results = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(results == TM_PASS);
            if (results != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            int32 ThCycleCountMax = 1600065;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount < ThCycleCountMax);
            if (cycleCount >= ThCycleCountMax) {
                cout << "Normal burst (StartPattern) cycle count = " << cycleCount;
                cout << ".  Expected less then " << ThCycleCountMax << endl;
            }
            Breakpoint("After StartPattern(Th13) with CLoop on F1/F2/F3 flags.");

            cout << "-------------------------------------------------------------" << endl;
            cout << "  Performing ExecutePattern(Th14) with CLoop no flags." << endl;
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
            ThCycleCountMax = 117;
            cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == ThCycleCountMax);
            if (cycleCount != ThCycleCountMax) {
                cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << ThCycleCountMax << endl;
            }
            Breakpoint("After ExecutePattern(Th14) with CLoop no flags.");

            cout << "-----------------------------------------------------" << endl;
            cout << "  Performing TestPattern(Th15) with Loop/Nested CLoop" << endl;
            cout << "-----------------------------------------------------" << endl;

            DIGITAL.StartPattern(StringS("Th15"));
            status = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            DIGITAL.SetFlag(DIGITAL_FLAG_F2, false);
            CHECK(status == false);
            results = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK(results == TM_PASS);
            if (results != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }
            ThCycleCountMax = 160200;
            cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount <= ThCycleCountMax);
            if (cycleCount == ThCycleCountMax) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << ThCycleCountMax << endl;
            }

            Breakpoint("After TestPattern(Th15) with Loop/Nested CLoop");
        }
    }
    std::cout << std::endl << "End of PHX Conditional Loop HUT tests." << std::endl;
}

#endif

#if TEST_TC_OFF_TC_ON
TEST(PHXTestTC_OFF_TC_ON)
{
    cout << endl << "Start of PHX TC_OFF TC_ON HUT tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "PatternSetupInhibit");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    BoolM status;
    UnsignedM cycles;
    int expectCycles;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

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
    expectCycles = 8;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8;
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
    expectCycles = 8;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 8;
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
    expectCycles = 10;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 6;
    DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    cout << "-----------------------------------------------" << endl;
    cout << "  Performing TC_OFF TC_ON test 32"   << endl;
    cout << "-----------------------------------------------" << endl;

    DIGITAL.ExecutePattern(StringS("Th_Inhibit_32"));

    // check Read of per-site CYCLE_COUNTER
    expectCycles = 13;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK_EQUAL(expectCycles, cycles[*siteItr]);
    }

    // check Read of per-site INHIBIT_CYCLE_COUNTER
    expectCycles = 3;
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

    cout << endl << "End of PHX TC_OFF TC_ON HUT tests" << endl << endl;

    if (RunTime.BreakpointActive("After_TC_OFF"))
        RunTime.Breakpoint("After_TC_OFF", "After TC_OFF\n");
}
#endif

#if TEST_COMPARE_MODE
TEST(PHXTestCompareMode)
{
	bool IsOnTester = evc_RunTime::ConnectedToTester();
    cout << endl << "Start of PHX Compare Mode HUT tests" << endl << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);


    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "PatternSetupCompareMode");
    CHECK(setupObjects.Valid());

    PinML pins("P0020+P0021+P0022+P0023");
    PinML logPins("P0021+P0023");
    PinM P0021("P0021");
    PinM P0023("P0023");

    DigitalPackedFailsStruct cycleData;
    TMResultM resultsM;

    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetTimeout(2);

    {
		cout << "------------------------------------------------------------------" << endl;
		cout << "  Performing BurstTest(PatternBurstCompareMode_P021Fail)  " << endl;
		cout << "------------------------------------------------------------------" << endl;

        if (IsOnTester) {
            CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P0021));
        }

		DIGITAL.StartPattern(StringS("PatternBurstCompareMode_P021Fail"));
		resultsM = DIGITAL.WaitForPatternResult(TM_PASS);
		CHECK(resultsM == TM_PASS);
		if (resultsM != TM_PASS) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
				cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_PASS" << endl;
			}
		}
		// Testing fail flag
		cout << "------------------------------------------------------------------" << endl;
		cout << "  Performing BurstTest(PatternBurstCompareMode_P021Fail)  " << endl; 
		cout << "------------------------------------------------------------------" << endl;

		BoolM flags;
		DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, flags, false);
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
			CHECK_EQUAL(false, flags[*siteItr]);
		}

		if (RunTime.BreakpointActive("CaptureFailCycles(PatternBurstCompareMode)"))
			RunTime.Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", "CaptureFailCycles(PatternBurstCompareMode)\n");
		{
	    cout << "---------------------------------------------" << endl;
		cout << " Set Compare Mode to DIGITAL_CMP_MODE_PATTERN" << endl;
		cout << "---------------------------------------------" << endl;
		DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_PATTERN);
		DIGITAL.SetCompareMode(P0021, cmpMode);
		DIGITAL.StartPattern(StringS("PatternBurstCompareMode_P021Fail"));
		resultsM = DIGITAL.WaitForPatternResult(TM_FAIL);
		CHECK(resultsM == TM_FAIL);
		if (resultsM != TM_FAIL) {
			for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
				cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT" : "TM_NOTEST"))) << ".  Expected = TM_FAIL" << endl;
			}
		}
		BoolM flags;
		DIGITAL.ReadFlag(DIGITAL_FLAG_FAIL, flags, true);
		for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
			CHECK_EQUAL(true, flags[*siteItr]);
		}

		}
		{
		// restore to orignal setting.
		DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_MASK);
		DIGITAL.SetCompareMode(P0021, cmpMode);
		}
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode)  " << endl;
        cout << "-------------------------------------" << endl;

        if (IsOnTester) {
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P0021));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P0023));
        }

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P023 on cycles 32 and 40
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P023
                CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][0]); // P023 on cycle 32
                CHECK_EQUAL(40,         cycleData.FailCycles  [*siteItr][1]); // P023 on cycle 40
                CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][0]); // P023 on cycle 32
                CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][1]); // P023 on cycle 40
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P0021 = CMP_MODE_PATTERN " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetCompareMode(P0021, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P0021));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P0023));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(3,          cycleData.CycleCount  [*siteItr]);    // P021 on cycles 16 and 40, P023 on cycles 32 and 40 = {16, 32, 40}
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P021 and P023
                CHECK_EQUAL(16,         cycleData.FailCycles  [*siteItr][0]); // P021 on cycle 16
                CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][1]); // P023 on cycle 32
                CHECK_EQUAL(40,         cycleData.FailCycles  [*siteItr][2]); // P021 and P023 on cycle 40
                CHECK_EQUAL(0x80000000, cycleData.Data        [*siteItr][0]); // P021 on cycle 16
                CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][1]); // P023 on cycle 32
                CHECK_EQUAL(0xC0000000, cycleData.Data        [*siteItr][2]); // P021 and P023 on cycle 40
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P0023 = CMP_MODE_MASK " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetCompareMode(P0023, cmpMode);

        if (IsOnTester) {
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P0021));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P0023));
        }

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P021 on cycles 16 and 40
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P021
                CHECK_EQUAL(16,         cycleData.FailCycles  [*siteItr][0]); // P021 on cycle 16
                CHECK_EQUAL(40,         cycleData.FailCycles  [*siteItr][1]); // P021 on cycle 40
                CHECK_EQUAL(0x80000000, cycleData.Data        [*siteItr][0]); // P021 on cycle 16
                CHECK_EQUAL(0x80000000, cycleData.Data        [*siteItr][1]); // P021 on cycle 40
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) P021 and P023 = CMP_MODE_MASK " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_MASK);
        DIGITAL.SetCompareMode(P0021, cmpMode);
        DIGITAL.SetCompareMode(P0023, cmpMode);

        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(P0021));
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(P0023));

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(0,          cycleData.CycleCount  [*siteItr]);    // no fails
                CHECK_EQUAL(0,          cycleData.DataWordSize[*siteItr]);    // no fails
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    {
        cout << "-------------------------------------" << endl;
        cout << "  Performing CaptureFailCycles(PatternBurstCompareMode) Restore to original " << endl;
        cout << "-------------------------------------" << endl;

        DigitalCmpModeM1D cmpMode(1, DIGITAL_CMP_MODE_PATTERN);
        DIGITAL.SetCompareMode(P0023, cmpMode);

        if (IsOnTester) {
        CHECK_EQUAL(DIGITAL_CMP_MODE_MASK,    DIGITAL.GetCompareMode(P0021));
        CHECK_EQUAL(DIGITAL_CMP_MODE_PATTERN, DIGITAL.GetCompareMode(P0023));
        }

        cycleData = DIGITAL.CaptureFailCycles(logPins, StringS("PatternBurstCompareMode"), 1, DIGITAL_PACK_BY_CYCLE, 1, 1000);
        if (IsOnTester) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK_EQUAL(2,          cycleData.CycleCount  [*siteItr]);    // P023 on cycles 32 and 40
                CHECK_EQUAL(1,          cycleData.DataWordSize[*siteItr]);    // P023
                CHECK_EQUAL(32,         cycleData.FailCycles  [*siteItr][0]); // P023 on cycle 32
                CHECK_EQUAL(40,         cycleData.FailCycles  [*siteItr][1]); // P023 on cycle 40
                CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][0]); // P023 on cycle 32
                CHECK_EQUAL(0x40000000, cycleData.Data        [*siteItr][1]); // P023 on cycle 40
            }
            if (IsBreakpointSet("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100)) {
                cout << "CaptureFailCycles(PatternBurstCompareMode) - Dumping Fail Data Packed by Cycles:" << endl;
                DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
                Breakpoint("CaptureFailCycles(PatternBurstCompareMode)", 0x00000100);
            }
        }
    }

    cout << endl << "End of PHX Compare Mode HUT tests" << endl << endl;
}
#endif

#if TEST_STOP_INFO
TEST(PHXTestStopInfo)
{
    cout << endl << "Start of PHX Stop Info HUT tests" << endl << endl;
	bool IsOnTester = evc_RunTime::ConnectedToTester();

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());

    PinML pins("AllPins");
    DIGITAL.SetTimeout(1);

    // connect
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    std::vector<StopInfoStruct> stopInfoStructs;
    stopInfoStructs = {
        //                                       cyc  vec  src num fail
        // Burst              Pat       Res      cnt  off line rec  cnt
        // ------------------ --------- -------  ---  --- ---- --- ----
        { "Th_StopIdle_00_1", "Pat20a", TM_PASS,   5,   2,  12,  1,   0 },
        { "Th_StopIdle_01_1", "Pat20b", TM_FAIL,   5,   2,  12,  1,   1 },
        { "Th_StopIdle_10_1", "Pat21a", TM_PASS,   6,   3,  13,  1,   0 },
        { "Th_StopIdle_11_1", "Pat21b", TM_FAIL,   6,   3,  13,  1,   1 },
        { "Th_StopIdle_00_2", "Pat21a", TM_PASS,   6,   3,  13,  1,   0 },
        { "Th_StopIdle_01_2", "Pat21b", TM_FAIL,   6,   3,  13,  1,   1 }
    };
        
    TMResultM resultM;
    DigitalPatternStatusM status;
    const int maxFails = 10;
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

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

        resultM = DIGITAL.TestPattern(burst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), true, expResultM);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(),
                        resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == expResultM);
        if (resultM != expResultM) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = "
                     << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                         : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                     << ".  Expected = " << expResultM << endl;
            }
        }

        if (IsOnTester) {

            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expCycCnt);
            if (cycleCount != expCycCnt) {
                cout << "Failing burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expCycCnt << endl;
            }

            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            // DumpPatternPinInfo(patternPinInfo);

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
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][31] == false); // true: pass
                        }
                        else {
                            CHECK(patternPinInfo.PinStatus[*siteItr][0][31] == true);
                        }
                    }
                }
            }

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            // DumpPatternInfo(patternInfo);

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
    cout << "End of PHX Stop Info HUT tests" << endl;
}
#endif




TEST(PHXTestPatternExit)
{
    std::cout << std::endl << "Start of PHX TestPatternExeit HUT tests" << std::endl;

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
	
        PinML pins("AllPins");
        BoolM flags;
        BoolM status;
	
        // testing unsupported APIs for error handling
        UnsignedM count;
        UnsignedM1D counts;
        SiteIter siteItr = ActiveSites.Begin();
        flags = true;
	
        // can only be run on the tester because it depends on specific hardware behavior
        if (!evc_RunTime::ConnectedToTester()) {
            std::cout << "Simulation: Skipping rest of PHX Flags HUT tests" << std::endl;
        }
	else {
	    

	    DIGITAL.SetTimeout(2);
	    
	    // Test setting F1 flag after stop
	    TMResultM results = DIGITAL.TestPattern(StringS("ThExitTest1"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		  if (results[*siteItr] == TM_NOTEST)
		      std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
                }
            }
            Breakpoint("After TestPattern(ThExitTest1)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, false);
	    CHECK(flags == false);


	    // Test setting F2 flag after stop
            results = DIGITAL.TestPattern(StringS("ThExitTest2"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    if (results[*siteItr] == TM_NOTEST)
			std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
                }
            }
            Breakpoint("After TestPattern(ThExitTest2)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, false);
	    CHECK(flags == false);


	    // Test setting F3 flag after stop
            results = DIGITAL.TestPattern(StringS("ThExitTest3"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    if (results[*siteItr] == TM_NOTEST)
			std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
                }
            }
            Breakpoint("After TestPattern(ThExitTest3)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, false);
	    CHECK(flags == false);


	    // Test setting CPU flag after stop  (using setflag)
            results = DIGITAL.TestPattern(StringS("ThExitTest4"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    if (results[*siteItr] == TM_NOTEST)
			std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
                }
            }
            Breakpoint("After TestPattern(ThExitTest4)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
	    CHECK(flags == false);


	    // Test setting CPU flag after stop (using rpt_cpu)
            results = DIGITAL.TestPattern(StringS("ThExitTest5"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    if (results[*siteItr] == TM_NOTEST)
			std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
                }
            }
            Breakpoint("After TestPattern(ThExitTest5)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, flags, false);
	    CHECK(flags == false);


	    // Test clearing F1 flag after stop
            results = DIGITAL.TestPattern(StringS("ThExitTest6"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    if (results[*siteItr] == TM_NOTEST)
			std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
                }
            }
            Breakpoint("After TestPattern(ThExitTest6)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, flags, true);
	    CHECK(flags == true);


	    // Test clearing F2 flag after stop
            results = DIGITAL.TestPattern(StringS("ThExitTest7"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    if (results[*siteItr] == TM_NOTEST)
			std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
		}
            }
            Breakpoint("After TestPattern(ThExitTest7)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, flags, true);
	    CHECK(flags == true);


	    // Test clearing F3 flag after stop
            results = DIGITAL.TestPattern(StringS("ThExitTest8"), false, TM_PASS);
            CHECK(results != TM_NOTEST);
            if (results == TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
		    if (results[*siteItr] == TM_NOTEST)
			std::cout << "Site " << *siteItr << " Pass/Fail status = " <<  "TM_NOTEST.  Expected = TM_PASS" << std::endl;
                }
            }
            Breakpoint("After TestPattern(ThExitTest8)");
	    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, flags, true);
	    CHECK(flags == true);
        }

    std::cout << "End of PHX Flags HUT tests" << std::endl;
}


// -----------------------------------------------------------------------------------
// Test the state of the IC_SCOP_TP1 register. A new options has been added to the 
// local_options.cfg/options.cfg in the user_controls section (dpin96_enable_pf_on_tp1) to 
// set the IC_SCOP_TP1 to PF (Async fails to BI) or BOC_0.  This test verifies that
// the value of IC_SCOP_TP1 is set correctly.  In this test the dpin96_enable_pf_on_tp1
// is false, thus we expect IC_SCOP_TP1 to be BOC_0.  (SPR179408)
// -----------------------------------------------------------------------------------
TEST(VerifyTP1State)
	
{
    if (!evc_RunTime::ConnectedToTester()) {
        std::cout << "Simulation: Skipping VerifyTP1State test" << std::endl;
        return;
    }
    
    using namespace LTXC;
    using namespace Cosmos;
    using namespace DMD_DPIN96;
    using namespace DMD;
    
    std::cout << "Start of VerifyTP1State HUT test" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    
    Core::Resource all_res("DD1096");
    csc::UINT32 currentValue = 0;
    csc::UINT32 tp1Value = 0xFFFFFFFF;
    
    for (Core::SlotRsrcIter rItr(all_res); !rItr.atEnd(); ++rItr) {
        const Core::Resource rsrc = rItr->getFirstResourceItem();
        reg.setResource(rsrc);
        currentValue = reg.read(DPIN96_IC::IC_SCOP_TP1);
        if (tp1Value == 0xFFFFFFFF)
            tp1Value = currentValue;
        CHECK_EQUAL(currentValue, tp1Value);
    }
    
    CHECK_EQUAL(tp1Value, dpin96::IC_SCOP_TP1_BOC_0);
    std::cout << "End of VerifyTP1State HUT test" << std::endl;
}



