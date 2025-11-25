////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Chi Jones
// Module:      DMDMicroInstrTestLib.cpp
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
#include <CInstrumentManager.h>
#include <vector>
#include <string>
#include <CSCRM_ResMap.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class


#include <unit_test/LtxUtso.h>

#define TEST_MICRO_INSTR     1

// *****************************************************************************

static unsigned int hut_debug_code = 0;
// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; DMDTestBurstLIB.ut)
// BIT_0  = 0x00000001 - To enable the BreakPoint after the test in DMDTestBurst
// BIT_8  = 0x00000100 - To enable the BreakPoint after the test in DMDTestFailLog
// BIT_16 = 0x00010000 - To enable the BreakPoint after the test in DMDTestFlags
// BIT_24 = 0x01000000 - To enable the BreakPoint after the test in DMDTestDataLog

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

// ---------------------------------------------------------------------------

// This should be the 1st TEST to ensure these variables gets set correctly
TEST (SetGlobalDebugEnvironment)
{
    std::cout << "SetGlobalDebugEnvironment " <<  std::endl;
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

bool is32M(SITE site)
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    CSCRM_ResMap* resMap = CSCRM_ResMap::getInterface();

    // get the Diamond signal ID of the first pin in the currently active Pattern Sequence pin group
    PinML pins = RunTime.GetActivePatternSetup().GetPatternPins();
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    utl_IPinMLIter piter = iPins.Begin(site);
    csc::SignalID signalId = UTL_DMDGetSignalID(*piter);
    if (!signalId) return true;
    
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

bool only32M()
{
    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr) {
        if (!is32M(*siteItr)) {
            return false;
        }
    }
    return true;
}

bool has32M()
{
    return (is32M(SITE_1) || is32M(SITE_2));
}


// ***************************************************************************** *************************

#if TEST_MICRO_INSTR

TEST(DMDTestMicroInstr)
{
    std::cout << "Start of Micro Instructions tests" << std::endl;

    bool onTester = evc_RunTime::ConnectedToTester();

    UnitTestSetupObjects setupObjects("SubFlow_OnStart_0_0__0", "MaskCom", "pwt_levels1", "DigSetup");
    CHECK(setupObjects.Valid());
    if (setupObjects.Valid()) {

        PinML pins("AllPins");
        DIGITAL.SetTimeout(2);

        TMResultM results;
        BoolM flags;
        BoolM status;

        CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
        // connect
        DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

        cout << "----------------------------------" << endl;
        cout << "  Testing micro instructions: RPT" << endl;
        cout << "----------------------------------" << endl;
        // Test for <RPT 1>, <RPT 10000>, <RPT 10000000>,
        // Test fpr RPT command on first and last line of pattern.
        // NOte that RPT on last line of pattern will act like no-op
        // TODO: Note that currently I cannot test a repeat count of greater than
        // 12,000 consistently


        results = DIGITAL.TestPattern(StringS("InstrRpt1_Burst"), true, TM_PASS);
        DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
        if (onTester) {
            int32 expectedCount = has32M() ? 10011219 : 10011222;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }

        cout << "------------------------------------" << endl;
        cout << "  Testing micro instruction RPT_CPU" << endl;
        cout << "------------------------------------" << endl;
        // test for RPT 1, RPT midrange, and RPT max


        DIGITAL.StartPattern(StringS("InstrRptCPU_Burst"));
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
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        if (only32M()) {

            cout << "------------------------------------------------------------------" << endl;
            cout << "  Testing micro instructions: CLOOPA, CENDLOOPA, Flags F1, F2, F3 " << endl;
            cout << "------------------------------------------------------------------" << endl;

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

			DIGITAL.ExecutePattern(StringS("InstrFlags_Burst"));

			if (onTester) {
				int32 expectedCount = 117;
				int32 cycleCount = instrMgr->getTotalCycleCount();
				CHECK(cycleCount == expectedCount);
				if (cycleCount != expectedCount) {
					cout << "Normal burst (ExecutePattern) cycle count = " << cycleCount;
					cout << ".  Expected = " << expectedCount << endl;
				}
			}
        }

        // TODO: The max loop count is indeterminated at this point. The documented
        // values are not correct.
        if (only32M()) {

            cout << "-------------------------------------------------------------" << endl;
            cout << " Testing micro instructions: LOOPA, ENDLOOPA, LOOPB, ENDLOOPB" << endl;
            cout << "----------------------------------------------------" << endl;

			results = DIGITAL.TestPattern(StringS("InstrLoopAB_Burst"), true, TM_PASS);

			if (onTester) {
				int32 expectedCount = 42;
				int32 cycleCount = instrMgr->getTotalCycleCount();
				CHECK(cycleCount == expectedCount);
				if (cycleCount != expectedCount) {
					cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
					cout << ".  Expected = " << expectedCount << endl;
				}
			}

			results = DIGITAL.TestPattern(StringS("InstrLoopAB1_Burst"), true, TM_PASS);

			if (onTester) {
				int32 expectedCount = 3060010;
				int32 cycleCount = instrMgr->getTotalCycleCount();
				CHECK(cycleCount == expectedCount);
				if (cycleCount != expectedCount) {
					cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
					cout << ".  Expected = " << expectedCount << endl;
				}
			}

			results = DIGITAL.TestPattern(StringS("InstrLoopAB2_Burst"), true, TM_PASS);

			if (onTester) {
				int32 expectedCount = 88;
				int32 cycleCount = instrMgr->getTotalCycleCount();
				CHECK(cycleCount == expectedCount);
				if (cycleCount != expectedCount) {
					cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
					cout << ".  Expected = " << expectedCount << endl;
				}
			}

			results = DIGITAL.TestPattern(StringS("InstrLoopAB3_Burst"), true, TM_PASS);

			if (onTester) {
				int32 expectedCount = 4000044;
				int32 cycleCount = instrMgr->getTotalCycleCount();
				CHECK(cycleCount == expectedCount);
				if (cycleCount != expectedCount) {
					cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
					cout << ".  Expected = " << expectedCount << endl;
				}
			}
        }

        if (only32M()) {
            cout << "---------------------------------------------------" << endl;
            cout << " Testing micro instructions: LOOP_CPU, ENDLOOP_CPU" << endl;
            cout << "---------------------------------------------------" << endl;

            const int maxFails = 10;
            const bool enableDlog = true;

            results = DIGITAL.TestPattern(StringS("InstrLoopCPU_Burst"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog);
            CHECK(results == TM_NOTEST);
            if (results != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                          cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : ((results[*siteItr] == TM_TIMEOUT) ? "TM_TIMEOUT" : "TM_NOTEST")))
                                          << ".  Expected = TM_NOTEST" << endl;
                }
            }

            int32 cycleCount = instrMgr->getTotalCycleCount();


            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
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
            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
            CHECK(patternPinInfo.NumRecords == 0);
            CHECK(patternPinInfo.Pins == UTL_VOID);
            CHECK(patternPinInfo.FailingPinsCount == UTL_VOID);
            CHECK(patternPinInfo.PinStatus == UTL_VOID);

            // advance past the LOOP_CPU pattern loop
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            BoolM status = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(status == false);

            // wait for pattern to complete, which should also perform delayed datalogging
            results = DIGITAL.WaitForPatternResult(TM_FAIL);
            CHECK(results == TM_FAIL);
            if (results != TM_FAIL) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
                }
            }

            // check that datalog results contain two fail records
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == 2);
                  if (numPatInfoRecs != 2) cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 2." << endl;

            // check that datalog pattern results contain two fail records
            patternInfo = DIGITAL.GetPatternInfo();
                  //        CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "InstrLoopCPU_Burst");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == 2);
                if (patternInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }
                else {
                    CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
                    CHECK(patternInfo.PatternObject[*siteItr][1] != UTL_VOID);
                    CHECK(patternInfo.VecOffset[*siteItr][0] == 18);
                    CHECK(patternInfo.VecOffset[*siteItr][1] == 19);
                    CHECK(patternInfo.SourceFile[*siteItr][0] == "InstrLoopCPU");
                    CHECK(patternInfo.SourceFile[*siteItr][1] == "InstrLoopCPU");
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
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == 2);
                if (patternPinInfo.NumRecords[*siteItr] != 2) {
                    cout << "patternPinInfo.NumRecords[" << *siteItr << "] = " << patternPinInfo.NumRecords[*siteItr];
                    cout << ".  Expected = 2." << endl;
                }
                else {

                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 16);
                    CHECK(patternPinInfo.FailingPinsCount[*siteItr][1] == 16);
                    CHECK(patternPinInfo.DatalogChar[*siteItr][0] == "FFFFFFFF........FFFFFFFF........");
                    CHECK(patternPinInfo.DatalogChar[*siteItr][1] == "FFFFFFFF........FFFFFFFF........");
                }
            }
        } // if (only32M())


        if (only32M()) {

    		cout << "---------------------------------------------------------------------------------------" << endl;
    		cout << "  Testing micro instructions: CLOOPA,CLOOPB,CENDLOOPA,CENDLOOPB,SETFLAG,F1/F2/F3 flags " << endl;
    		cout << "---------------------------------------------------------------------------------------" << endl;

            DIGITAL.SetTimeout(1);
            DIGITAL.StartPattern(StringS("InstrCLoopAB_Burst"));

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

            results = DIGITAL.WaitForPatternResult(TM_PASS);
            DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);

            CHECK(results == TM_PASS);
            if (results != TM_PASS) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
                }
            }

            if (onTester) {
                int32 expectedCount = 1600065;
                int32 cycleCount = instrMgr->getTotalCycleCount();
                CHECK(cycleCount < expectedCount);
                if (cycleCount >= expectedCount) {
                    cout << "Normal burst (StartPattern) cycle count shows full count of " << cycleCount;
                    cout << ".  Expected less then full count. " << endl;
                }
            }
        } // if (only32M())


        if (only32M()) {

        	cout << "------------------------------------------------------------" << endl;
            cout << " Testing micro instructions: COND,CJMP,F1/F2/F3 flags" << endl;
            cout << "------------------------------------------------------------" << endl;

            DIGITAL.StartPattern(StringS("InstrCJump_Burst"));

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
        }

        cout << "-----------------------------------------" << endl;
        cout << " Testing micro instructions: JMP (local)" << endl;
        cout << "-----------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("InstrJumpLocal_Burst"), true, TM_PASS);

        if (onTester) {
            int32 expectedCount = has32M() ? 130 : 133;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }


        cout << "---------------------------------------------" << endl;
        cout << " Testing micro instructions: JUMP (external)" << endl;
        cout << "---------------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("InstrJumpExt_Burst"), true, TM_PASS);

        if (onTester) {
            int32 expectedCount = has32M() ? 129 : 132;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }


        cout << "--------------------------------------" << endl;
        cout << " Testing micro instructions: STOP_IDLE" << endl;
        cout << "--------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("InstrStopIdle_Burst"), true, TM_PASS);

        if (onTester) {
            int32 expectedCount = has32M() ? 121 : 124;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
			UnsignedM inhibitCycle;
			int32 expectedInhibitCount = 0; // no TCI
			DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, inhibitCycle, expectedInhibitCount);
			CHECK_EQUAL(inhibitCycle, expectedInhibitCount); // no TCI.
        }

        cout << "------------------------------------------" << endl;
        cout << " Testing micro instructions: TC_ON, TC_OFF" << endl;
        cout << "------------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("InstrTcOnOff_Burst"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 10), true);
        DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);

		Breakpoint("TC_ON");
        if (onTester) {
            int32 expectedCount = has32M() ? 116 : 126;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
			UnsignedM cycles;
			DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycles, expectedCount);
			CHECK_EQUAL(cycles,expectedCount);
			UnsignedM inhibitCycles;
			int32 expectedInhibitCount = 11;
			DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, inhibitCycles, expectedInhibitCount);
			CHECK_EQUAL(inhibitCycles, expectedInhibitCount);
        }

        if (only32M()) {
			cout << "------------------------------------------" << endl;
			cout << " Testing micro instructions: FAIL_ON, FAIL_OFF" << endl;
			cout << "------------------------------------------" << endl;

			results = DIGITAL.TestPattern(StringS("InstrFailOnOff_Burst"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 10), true);
			DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
			CHECK(results == TM_PASS);

			if (results != TM_PASS) {
				cout << "Results = " << results << endl;
			}

			if (onTester) {
				int32 expectedCount = has32M() ? 122 : 125;
				int32 cycleCount = instrMgr->getTotalCycleCount();
				CHECK(cycleCount == expectedCount);
				if (cycleCount != expectedCount) {
					cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
					cout << ".  Expected = " << expectedCount << endl;
				}
			}

			// Expect fail one fail here.
			results = DIGITAL.TestPattern(StringS("InstrFailOnOff2_Burst"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, 10), true);
			DLOG.Functional (RunTime.GetActivePatternSetup().GetPatternPins(), results, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex () * 10000, ER_PASS);
			CHECK(results == TM_FAIL);

			if (onTester) {
				int32 expectedCount = has32M() ? 33 : 36;
				int32 cycleCount = instrMgr->getTotalCycleCount();
				CHECK(cycleCount == expectedCount);
				if (cycleCount != expectedCount) {
					cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
					cout << ".  Expected = " << expectedCount << endl;
				}
			}
        }

        cout << "-------------------------------------------------------------------------------------------------" << endl;
        cout << " Testing MatchLoop using micro instructions: SELECT, NEXT <Parallel SendRef> with SEQ flag & RPT MatchPipeline" << endl;
        cout << "-------------------------------------------------------------------------------------------------" << endl;
        // Match Loop Test
        ////////////////////////////////////////////////////////////////////////////
        uint32_t maxWords = 100;
        PinML sendPins("P0008+P0009+P0010+P0011+P0012+P0013+P0014+P0015");
        UnsignedM1D sendData(maxWords);
        
        // Pass the match on 1st iteration
        sendData.SetValue(0, 0x0000FFFF);
        for (uint32_t wordNo = 1; wordNo < maxWords; wordNo++)
        {
            sendData.SetValue(wordNo, 0);
        }

        DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_1st", "MatchDrivePins", maxWords);
        DIGITAL.LoadSend("MatchDrivePins_Pass_1st", sendData);
        DIGITAL.StartSend("MatchDrivePins_Pass_1st");
        
        cout << "           Pass Match on 1st iteration" << endl;
        results = DIGITAL.TestPattern(StringS("InstrRptMatch_Burst"), true, TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 expectedCount = 241;   // 107 * 1 + 134
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }
        if (RunTime.BreakpointActive("AfterMatchTest"))
           RunTime.Breakpoint("AfterMatchTest", StringS(
                   "After MatchTest: pass match on first iteration\n"));
        
        cout << "           Pass Match on 25th iteration" << endl;
        // Pass the match on 25th iteration
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
           sendData.SetValue(wordNo, 0);
        }
        sendData.SetValue(24, 0x0000FFFF);
        
        DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_25th", "MatchDrivePins", maxWords);
        DIGITAL.LoadSend("MatchDrivePins_Pass_25th", sendData);
        DIGITAL.StartSend("MatchDrivePins_Pass_25th");

        results = DIGITAL.TestPattern(StringS("InstrRptMatch_Burst"), true, TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 expectedCount = 2809;  // 107 * 25 + 134
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }        
        if (RunTime.BreakpointActive("AfterMatchTest"))
           RunTime.Breakpoint("AfterMatchTest", StringS(
                   "After MatchTest: pass match on 25th iteration\n"));
        
        cout << "           Pass Match on 50th iteration" << endl;
        // Pass the match on last iteration
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
           sendData.SetValue(wordNo, 0);
        }
        sendData.SetValue(49, 0x0000FFFF);
        DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_50th", "MatchDrivePins", maxWords);
        DIGITAL.LoadSend("MatchDrivePins_Pass_50th", sendData);
        DIGITAL.StartSend("MatchDrivePins_Pass_50th");
        
        results = DIGITAL.TestPattern(StringS("InstrRptMatch_Burst"), true, TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 expectedCount = 5484;   // 50 * 107 + 134
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        } 
        if (RunTime.BreakpointActive("AfterMatchTest"))
           RunTime.Breakpoint("AfterMatchTest", StringS(
                   "After MatchTest: pass match on 50th iteration\n"));
        
        cout << "           Pass Match on Last Iteration" << endl;        
        // Pass the match on last iteration
        for (uint32_t wordNo = 0; wordNo < maxWords; wordNo++)
        {
           sendData.SetValue(wordNo, 0);
        }
        sendData.SetValue(99, 0x0000FFFF);
        DIGITAL.DefineParallelSend(sendPins, "MatchDrivePins_Pass_last", "MatchDrivePins", maxWords);
        DIGITAL.LoadSend("MatchDrivePins_Pass_last", sendData);
        DIGITAL.StartSend("MatchDrivePins_Pass_last");
               
        results = DIGITAL.TestPattern(StringS("InstrRptMatch_Burst"), true, TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 expectedCount = 10834;  // 107 * 100 + 134
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }

        cout << "----------------------------------------" << endl;
        cout << " Testing micro instructions: MatchVector" << endl;
        cout << "----------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("InstrMatchVector_Burst"), true, TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 expectedCount = has32M() ? 129 : 170;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }

        cout << "----------------------------------------------" << endl;
        cout << " Testing micro instructions: MatchVector_Multi" << endl;
        cout << "----------------------------------------------" << endl;

        results = DIGITAL.TestPattern(StringS("InstrMatchVector_Multi_Burst"), true, TM_PASS);
        CHECK(results == TM_PASS);
        if (results != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        if (onTester) {
            int32 expectedCount = has32M() ? 516 : 170;
            int32 cycleCount = instrMgr->getTotalCycleCount();
            CHECK(cycleCount == expectedCount);
            if (cycleCount != expectedCount) {
                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
                cout << ".  Expected = " << expectedCount << endl;
            }
        }

        // This test currently does not run in the DMDDSPTestHUT
//        cout << "-----------------------------------------------------------" << endl;
//        cout << "Testing micro instructions: SELECT, NEXT <Parallel SendRef>" << endl;
//        cout << "-----------------------------------------------------------" << endl;
//
//
//        DIGITAL.SetTimeout(2);
//        PinML par_send_pins ("P0011+P0012+P0013+P0014+P0015");
//        DIGITAL.ClearAllSends();
//    	DIGITAL.ClearAllCaptures();
//
//        UnsignedS MaxWords = 100;
//        DIGITAL.DefineParallelSend(par_send_pins, "par_send1", "par_send1_ref", MaxWords);
//
//        UnsignedM1D data(128);
//        for(int i = 0; i< 128; i++)
//            data.SetValue(i,i);
//
//        DIGITAL.LoadSend ("par_send1", data);
//        DIGITAL.StartSend ("par_send1");
//
//        // connect
//        DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
//
//        results = DIGITAL.TestPattern(StringS("InstrNextParSend_Burst"), false, TM_PASS);
//        CHECK(results == TM_PASS);
//        if (results != TM_PASS) {
//            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
//                cout << "Site " << *siteItr << " Pass/Fail status = " << ((results[*siteItr] == TM_PASS) ? "TM_PASS" : ((results[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
//            }
//        }
//        Breakpoint("AfterParallelSend");
//        if (onTester) {
//            int32 expectedCount = has32M() ? 172: 175;
//            int32 cycleCount = instrMgr->getTotalCycleCount();
//            cout << " cycleCount = " << cycleCount << endl;
//            CHECK(cycleCount == expectedCount);
//            if (cycleCount != expectedCount) {
//                cout << "Normal burst (TestPattern) cycle count = " << cycleCount;
//                cout << ".  Expected = " << expectedCount << endl;
//            }
//        }

        if (only32M()) {
			cout << "-------------------------------------------------" << endl;
			cout << "Testing micro instructions: NEXT <Serial SendRef>" << endl;
			cout << "-------------------------------------------------" << endl;

			PinML ser_send_pin ("P0005");
			PinML ser_capt_pins ("P0005");

			DIGITAL.SetTimeout(2);
			DIGITAL.ClearAllSends();
			DIGITAL.ClearAllCaptures();

			// DEFINE
			UnsignedS SendMaxWords = 8;
			UnsignedS WordSize = 8;
			DIGITAL.DefineSerialSend(ser_send_pin, "ser_send", "serial_send_ref", SendMaxWords, WordSize, WORD_MSB_FIRST);

			//LOAD
			UnsignedM1D data(128);
			for(int i = 0; i< 8; i++) {
				data.SetValue(i,i);
			}

			DIGITAL.LoadSend ("ser_send", data);

			//START
			StringS1D DSPNames(1);
			DSPNames = "ser_send";
			DIGITAL.StartSend (DSPNames);

			TMResultM resultsM = DIGITAL.TestPattern(StringS("InstrNextSerialSend_Burst"), false, TM_PASS);
			if (resultsM != TM_PASS) {
				for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
					cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
				}
			}
			Breakpoint("AfterSerialSendOnly");
        }

        if (only32M()) {
			cout << "------------------------------------------------------" << endl;
			cout << "Testing micro instructions: NEXT <Parallel CaptureRef>" << endl;
			cout << "------------------------------------------------------" << endl;

			{
				PinML par_capt_pins ("P0027+P0028+P0029+P0030+P0031");

				DIGITAL.SetTimeout(2);
				DIGITAL.ClearAllSends();
				DIGITAL.ClearAllCaptures();

				UnsignedS MaxWords = 16;
				DIGITAL.DefineParallelCapture (par_capt_pins, "ParCapt", MaxWords);

				DIGITAL.StartCapture ("ParCapt");

				TMResultM resultsM = DIGITAL.TestPattern(StringS("InstrNextParCapt_Burst"), false, TM_PASS);
				CHECK(resultsM == TM_PASS);
				if (resultsM != TM_PASS) {
					for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
						cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
					}
				}

				BoolM TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");

				TimeoutStatus = DIGITAL.WaitForCapture ("ParCapt");
				if (TimeoutStatus.AnyEqual(true))
				{
					// The capture did not complete on one site at least.
					cout << "capture didn't finish." << endl;
				}
			}
        }

        if (only32M()) {

			cout << "----------------------------------------------------" << endl;
			cout << "Testing micro instructions: NEXT <Serial CaptureRef>" << endl;
			cout << "----------------------------------------------------" << endl;

			{
				UnsignedM1D expected_capture_data(8);

				expected_capture_data.SetValue(0, 0x0);
				expected_capture_data.SetValue(1, 0x1);
				expected_capture_data.SetValue(2, 0x2);
				expected_capture_data.SetValue(3, 0x3);
				expected_capture_data.SetValue(4, 0xfb);
				expected_capture_data.SetValue(5, 0xfa);
				expected_capture_data.SetValue(6, 0xf9);
				expected_capture_data.SetValue(7, 0xf8);

				PinML ser_capt_pins ("P0005");

				DIGITAL.SetTimeout(2);
				DIGITAL.ClearAllSends();
				DIGITAL.ClearAllCaptures();

				// DEFINE
				UnsignedS CaptMaxWords = 8;
				UnsignedS WordSize = 8;
				DIGITAL.DefineSerialCapture (ser_capt_pins, "serial_capture", "serial_capture_ref", CaptMaxWords, WordSize, WORD_MSB_FIRST);


				//START
				StringS1D DSPNames(1);

				DSPNames = "serial_capture";
				DIGITAL.StartCapture (DSPNames);


				//EXECUTE
				DIGITAL.ExecutePattern (StringS("InstrNextSerialCapt_Burst"));

				BoolM TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");

				//WAIT SERIAL CAPTURE
				TimeoutStatus = DIGITAL.WaitForCapture ("serial_capture");
				if (TimeoutStatus.AnyEqual(true))
				{
					// The capture did not complete on one site at least.
					cout << "   Serial Capture did not finish." << endl;
				}

				//READ SERIAL CAPTURE
				UnsignedM1D Capture;
				DIGITAL.ReadCapture ("serial_capture", Capture, expected_capture_data);

				for(int i = 0; i< 8; i++)
				{
				CHECK(Capture[i] == expected_capture_data[i]);
				}

			}
        }

    } //  if (setupObjects.Valid())
}

#endif
