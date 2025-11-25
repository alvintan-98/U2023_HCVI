////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Bob Turner
// Module:  DMD_StoredStateLib.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include <UnisonDriver.h>
#include <DMD_DigCaptMemMgr.h>
#include <DMD_TimingStoredState.h>
#include <DMD_StoredState.h>
#include <CInstrumentManager.h>
#include <vector>

#include <unit_test/LtxUtso.h>
// ***************************************************************************** 


// ***************************************************************************** 

TEST(DMD_DigCaptMemMgrTest)
{
    std::cout << std::endl << "Start of DMD_DigCaptMemMgr HUT tests" << std::endl;

    DMD_DigCaptMemMgr * captMemMgr = DMD_DigCaptMemMgr::getInstance();
//    captMemMgr->debugDump(stdout);
    const int initialAddr = captMemMgr->getNextAvailAddr();
    const int initialAllocSize = captMemMgr->getAllocSize();
    const int initialFreeSize = captMemMgr->getFreeSize();

    int seg1 = captMemMgr->allocate(10);
    int seg2 = captMemMgr->allocate(20);
    int seg3 = captMemMgr->allocate(30);
//    captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 60);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 3);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 0);

    captMemMgr->deallocate(seg2);
//    captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 60);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 2);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 1);

    seg2 = captMemMgr->allocate(20);
//    captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 60);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 3);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 0);

    captMemMgr->deallocate(seg2);
//    captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 60);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 2);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 1);

    seg2 = captMemMgr->allocate(25);
//    captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 85);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 3);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 1);

    captMemMgr->deallocate(seg1);
//    captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 85);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 2);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 2);

    captMemMgr->deallocate(seg2);
//     captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 60);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 1);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 2);

    captMemMgr->deallocate(seg3);
//     captMemMgr->debugDump(stdout);
    // Freed up everything, should be at initial state
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 0);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize);

    seg1 = captMemMgr->allocate(10);
    seg2 = captMemMgr->allocate(20);
    captMemMgr->deallocate(seg2);
    captMemMgr->deallocate(seg1);
//    captMemMgr->debugDump(stdout);
    CHECK(captMemMgr->getNextAvailAddr() == initialAddr + 0);
    CHECK(captMemMgr->getAllocSize() == initialAllocSize + 0);
    CHECK(captMemMgr->getFreeSize() == initialFreeSize + 0);
}

// ***************************************************************************** 

TEST(DMD_TimingStoredStateTest)
{
    std::cout << "Start of DMD_TimingStoredState HUT tests" << std::endl;

    DMD_DigCaptMemMgr * captMemMgr = DMD_DigCaptMemMgr::getInstance();
    const int initialAddr = captMemMgr->getNextAvailAddr();

    // simulate time and format indeces used for four stored states
    DMD_TimingStoredState even, odd, all, none;
    CHECK(even.openRecording() == true);       // even time/format indeces
    CHECK(odd.openRecording() == true);        // odd time/format indeces
    CHECK(all.openRecording() == true);        // all time/format indeces
    CHECK(none.openRecording() == true);       // no time/format indeces
    for (int i = 0; i < 64; i++) {
        switch (i % 4) {
            case 0: even.markTimeSetUsed(i); break;
            case 1: odd.markTimeSetUsed(i); break;
            case 2: even.markFormatSetUsed(i); break;
            case 3: odd.markFormatSetUsed(i); break;
        }
    }
    for (int i = 0; i < 256; i++) {
        all.markTimeSetUsed(i);
        all.markFormatSetUsed(i);
    }

    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    std::vector<csc::UINT32> timeSetsUsed, formatSetsUsed;
    int numRecords, numHeaders;

    // For each stored state, close the recording which writes the indeces to the hardware and
    // initiates stored state creation.  After the creation, read back the indeces directly from
    // hardware and check.
    // printf("Capturing Stored State 'even':\n");
    CHECK(even.closeRecording() == true);
    // DumpTimingStoredStateData(even);
    instrMgr->getTimingStoredStateTsetBitmap(timeSetsUsed);
    instrMgr->getTimingStoredStateFsetBitmap(formatSetsUsed);
    CHECK(timeSetsUsed.size() == 16 && formatSetsUsed.size() == 16);
    CHECK(timeSetsUsed[0] == 0 && timeSetsUsed[1] == 4 && timeSetsUsed[2] == 8 && timeSetsUsed[3] == 12);
    CHECK(formatSetsUsed[0] == 2 && formatSetsUsed[1] == 6 && formatSetsUsed[2] == 10 && formatSetsUsed[3] == 14);
    CHECK(even.getCaptAddr() == initialAddr + 0);
    CHECK(even.getCaptSize() == 0xc01);

    // printf("Capturing Stored State 'odd':\n");
    CHECK(odd.closeRecording() == true);
    // DumpTimingStoredStateData(odd);
    instrMgr->getTimingStoredStateTsetBitmap(timeSetsUsed);
    instrMgr->getTimingStoredStateFsetBitmap(formatSetsUsed);
    CHECK(timeSetsUsed.size() == 16 && formatSetsUsed.size() == 16);
    CHECK(timeSetsUsed[0] == 1 && timeSetsUsed[1] == 5 && timeSetsUsed[2] == 9 && timeSetsUsed[3] == 13);
    CHECK(formatSetsUsed[0] == 3 && formatSetsUsed[1] == 7 && formatSetsUsed[2] == 11 && formatSetsUsed[3] == 15);
    CHECK(odd.getCaptAddr() == initialAddr + 0xc01);
    CHECK(odd.getCaptSize() == 0xc01);

    // printf("Capturing Stored State 'all':\n");
    CHECK(all.closeRecording() == true);
    // DumpTimingStoredStateData(all);
    instrMgr->getTimingStoredStateTsetBitmap(timeSetsUsed);
    instrMgr->getTimingStoredStateFsetBitmap(formatSetsUsed);
    CHECK(timeSetsUsed.size() == 256 && formatSetsUsed.size() == 256);
    CHECK(timeSetsUsed[0] == 0 && timeSetsUsed[1] == 1 && timeSetsUsed[2] == 2 && timeSetsUsed[3] == 3);
    CHECK(formatSetsUsed[0] == 0 && formatSetsUsed[1] == 1 && formatSetsUsed[2] == 2 && formatSetsUsed[3] == 3);
    CHECK(all.getCaptAddr() == initialAddr + 0x1802);
    CHECK(all.getCaptSize() == 0x9001);

    // printf("Capturing Stored State 'none':\n");
    CHECK(none.closeRecording() == true);
    // DumpTimingStoredStateData(none);
    instrMgr->getTimingStoredStateTsetBitmap(timeSetsUsed);
    instrMgr->getTimingStoredStateFsetBitmap(formatSetsUsed);
    CHECK(timeSetsUsed.size() == 0 && formatSetsUsed.size() == 0);
    CHECK(none.getCaptAddr() == initialAddr + 0xa803);
    CHECK(none.getCaptSize() == 1);

    // restore stored states
    // printf("Restoring Stored State 'even'\n");
    CHECK(even.restore() == true);
    // DumpTimingStoredStateData(even);

    // printf("Restoring Stored State 'odd'\n");
    CHECK(odd.restore() == true);
    // DumpTimingStoredStateData(odd);

    // printf("Restoring Stored State 'all'\n");
    CHECK(all.restore() == true);
    // DumpTimingStoredStateData(all);

    // printf("Restoring Stored State 'none'\n");
    CHECK(none.restore() == true);
    // DumpTimingStoredStateData(none);

    // recapture and restore empty recordings to check for DCM memory re-use
    // printf("Capturing Stored State 'even'\n");
    CHECK(even.openRecording() == true);
    CHECK(even.closeRecording() == true);
    // DumpTimingStoredStateData(even);
    CHECK(even.getCaptAddr() == initialAddr + 0);
    CHECK(even.getCaptSize() == 1);

    // printf("Capturing Stored State 'odd'\n");
    CHECK(odd.openRecording() == true);
    CHECK(odd.closeRecording() == true);
    // DumpTimingStoredStateData(odd);
    CHECK(odd.getCaptAddr() == initialAddr + 0xc01);
    CHECK(odd.getCaptSize() == 1);

    // printf("Capturing Stored State 'all'\n");
    CHECK(all.openRecording() == true);
    CHECK(all.closeRecording() == true);
    // DumpTimingStoredStateData(all);
    CHECK(all.getCaptAddr() == initialAddr + 0x1802);
    CHECK(all.getCaptSize() == 1);

    // printf("Capturing Stored State 'none'\n");
    CHECK(none.openRecording() == true);
    CHECK(none.closeRecording() == true);
    // DumpTimingStoredStateData(none);
    CHECK(none.getCaptAddr() == initialAddr + 0xa803);
    CHECK(none.getCaptSize() == 1);

    // printf("Restoring Stored State 'even'\n");
    CHECK(even.restore() == true);
    // DumpTimingStoredStateData(even);

    // printf("Restoring Stored State 'odd'\n");
    CHECK(odd.restore() == true);
    // DumpTimingStoredStateData(odd);

    // printf("Restoring Stored State 'all'\n");
    CHECK(all.restore() == true);
    // DumpTimingStoredStateData(all);

    // printf("Restoring Stored State 'none'\n");
    CHECK(none.restore() == true);
    // DumpTimingStoredStateData(none);
}

// ***************************************************************************** 

TEST(DMD_StoredStateTest)
{
    std::cout << "Start of DMD_StoredState HUT tests" << std::endl;

    DMD_StoredStateMgr* ssMgr = DMD_StoredStateMgr::getInstance();
    const bool useHardwareStoredStates = true;

    unsigned int ss1 = ssMgr->createStoredState(useHardwareStoredStates);
    unsigned int ss2 = ssMgr->createStoredState(useHardwareStoredStates);
    CHECK(ss2 == ss1 + 1);

    // check for deletion and re-use of ids
    CHECK(ssMgr->deleteStoredState(ss2) == true);
    CHECK(ssMgr->deleteStoredState(ss2) == true);       // okay: duplicate delete requests are silently ignored
    CHECK(ssMgr->openStoredState(ss2) == false);        // error: ss2 has already been deleted
    unsigned int ss3 = ssMgr->createStoredState(useHardwareStoredStates);
    CHECK(ss3 == ss2);

    CHECK(ssMgr->openStoredState(ss3) == true);
    CHECK(ssMgr->openStoredState(ss1) == true);         // okay: ss3 is silently closed
    CHECK(ssMgr->openStoredState(ss1) == true);         // okay: ss1 is silently closed and re-opened

    // the following is a hack to simulate four timing sets being used, plus two VIL/VIH settings
    utl_IPinML pins;
    FloatM value0(0), value1(1), value2(2), value3(3), value4(4), value5(5);
    DMD_StoredState *ssPtr = DMD_Param_mcl_exec::Instance()->getCurrentStoredState();
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value0, 0, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value1, 1, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value2, 2, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value3, 3, 0);
    ssPtr->addRecord(0, 0, DIG_VIH, pins, value4, 0, 0);
    ssPtr->addRecord(0, 0, DIG_VIL, pins, value5, 0, 0);

    // close the stored state which initiates the creation of a hardware timing stored state
    CHECK(ssMgr->closeCurrentStoredState() == true);
    CHECK(ssMgr->closeCurrentStoredState() == true);    // okay: duplicate close requests are silently ignored

    // Check that the replay queue contains the correct records.  There should be no timing records
    // because this stored state uses timing hardware stored states.
    int numRecs = ssMgr->getNumStoredStateRecords(ss1);
    CHECK(numRecs == 2);
    for (int i = 0; i < numRecs; i++) {
        CHECK(ssMgr->getStoredStateRecordValue(ss1, i) == (FloatM) i+4);
    }

    // restore the hardware timing stored state
    CHECK(ssMgr->executeStoredState(ss1) == true);

    // check for error conditions
    CHECK(ssMgr->executeStoredState(ss3) == true);     // okay: ss3 is empty, but that's okay
    CHECK(ssMgr->deleteStoredState(ss3) == true);       // okay; state is closed and deleted
    CHECK(ssMgr->deleteStoredState(ss3) == true);       // okay: duplicate delete requests are silently ignored
    CHECK(ssMgr->executeStoredState(ss3) == false);     // error: ss3 has been deleted

    // create a stored state without using hardware stored states
    unsigned int ss4 = ssMgr->createStoredState(false);
    CHECK(ssMgr->openStoredState(ss4) == true);
    ssPtr = DMD_Param_mcl_exec::Instance()->getCurrentStoredState();
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value0, 0, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value1, 1, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value2, 2, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value3, 3, 0);
    ssPtr->addRecord(0, 0, DIG_VIH, pins, value4, 0, 0);
    ssPtr->addRecord(0, 0, DIG_VIL, pins, value5, 0, 0);
    CHECK(ssMgr->closeCurrentStoredState() == true);

    // check that the replay queue contains the correct records
    numRecs = ssMgr->getNumStoredStateRecords(ss4);
    CHECK(numRecs == 6);
    for (int i = 0; i < numRecs; i++) {
        CHECK(ssMgr->getStoredStateRecordValue(ss4, i) == (FloatM) i);
    }

    // cleaup so we can run again without problems
    CHECK(ssMgr->deleteStoredState(ss1) == true);
    CHECK(ssMgr->getNumStoredStateRecords(ss1) == -1);  // error: ss1 has been deleted
    CHECK(ssMgr->deleteStoredState(ss4) == true);
}

# if 0
TEST(DMD_ConcurrentStoredStateTest)
{
    std::cout << "Start of DMD_StoredState HUT tests" << std::endl;

    DMD_StoredStateMgr* ssMgr = DMD_StoredStateMgr::getInstance();
    const bool useHardwareStoredStates = true;

    unsigned int ss1 = ssMgr->createStoredState(useHardwareStoredStates);
    unsigned int ss2 = ssMgr->createStoredState(useHardwareStoredStates);
    CHECK(ss2 == ss1 + 1);

    // check for deletion and re-use of ids
    CHECK(ssMgr->deleteStoredState(ss2) == true);
    unsigned int ss3 = ssMgr->createStoredState(useHardwareStoredStates);
    CHECK(ss3 == ss2);

    CHECK(ssMgr->openStoredState(ss1) == true);
    ev_RunTime.SetActiveSection( 1 );

    // check error conditions
    CHECK(ssMgr->openStoredState(ss1) == false);
    CHECK(ssMgr->openStoredState(ss3) == false);
    CHECK(ssMgr->deleteStoredState(ss1) == false);

    // the following is a hack to simulate four timing sets being used, plus two VIL/VIH settings
    utl_IPinML pins;
    FloatM value0(0), value1(1), value2(2), value3(3), value4(4), value5(5);
    DMD_StoredState *ssPtr = DMD_Param_mcl_exec::Instance()->getCurrentStoredState();
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value0, 0, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value1, 1, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value2, 2, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value3, 3, 0);
    ssPtr->addRecord(0, 0, DIG_VIH, pins, value4, 0, 0);
    ssPtr->addRecord(0, 0, DIG_VIL, pins, value5, 0, 0);

    // close the stored state which initiates the creation of a hardware timing stored state
    CHECK(ssMgr->closeCurrentStoredState() == true);
    CHECK(ssMgr->closeCurrentStoredState() == false);

    // Check that the replay queue contains the correct records.  There should be no timing records
    // because this stored state uses timing hardware stored states.
    int numRecs = ssMgr->getNumStoredStateRecords(ss1);
    CHECK(numRecs == 2);
    for (int i = 0; i < numRecs; i++) {
        CHECK(ssMgr->getStoredStateRecordValue(ss1, i) == (FloatM) i+4);
    }

    // restore the hardware timing stored state
    CHECK(ssMgr->executeStoredState(ss1) == true);

    // check for error conditions
    CHECK(ssMgr->executeStoredState(ss3) == false);
    CHECK(ssMgr->deleteStoredState(ss3) == true);
    CHECK(ssMgr->executeStoredState(ss3) == false);

    // create a stored state without using hardware stored states
    unsigned int ss4 = ssMgr->createStoredState(false);
    CHECK(ssMgr->openStoredState(ss4) == true);
    ssPtr = DMD_Param_mcl_exec::Instance()->getCurrentStoredState();
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value0, 0, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value1, 1, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value2, 2, 0);
    ssPtr->addRecord(0, 0, DIG_TG1, pins, value3, 3, 0);
    ssPtr->addRecord(0, 0, DIG_VIH, pins, value4, 0, 0);
    ssPtr->addRecord(0, 0, DIG_VIL, pins, value5, 0, 0);
    CHECK(ssMgr->closeCurrentStoredState() == true);

    // check that the replay queue contains the correct records
    numRecs = ssMgr->getNumStoredStateRecords(ss4);
    CHECK(numRecs == 6);
    for (int i = 0; i < numRecs; i++) {
        CHECK(ssMgr->getStoredStateRecordValue(ss4, i) == (FloatM) i);
    }
}
# endif



