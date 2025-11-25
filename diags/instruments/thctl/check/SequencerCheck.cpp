//*************************************************************************************
//*
//*          Confidential and Proprietary.  Copyright 2010 by LTXC,
//*                         Milpitas, California.
//*  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States.
//*                         All Rights Reserved.
//*
//*    LTXC reserves all rights, title and interest with respect to copying,
//*    modification or the distribution of such software programs and associated
//*    documentation.
//*
//*************************************************************************************
//*
//* Module:  SequencerCheck.cpp
//*
//* Purpose: DCV test cases for DMDx data sequencer use
//*
//* History:
//*          07/28/2010 - Created.
//*
//*************************************************************************************
#include "SequencerCheck.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "SYSTEMDiag.h"
#include "DcvPmu.h"                     // for g_pmu
#include "TestIDRegistry.h"			// for localRegistry[]
#include "UTLDataSeqManager.h"			// for UTL_DataSeqManager


using namespace DCV;
using namespace UTL; // For Unison data type
using namespace LTXC::THCTL::SEG2::THC;  // For register names

const int seqdebug = 0;



class SequencerTest
{
	public:
	SequencerTest() {};
	~SequencerTest() {};
	void  DoTest(unsigned thc_map);
};

//**********************************************************************************
//*
//**********************************************************************************
void
SequencerTestTask::DCVTaskExecute()        // Used to execute a Task
{
	unsigned int	map = 0;

	std::unique_ptr<SequencerTest> run_test(new SequencerTest);


	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

	for (int slot = 0; slot < MAX_PHX_SLOTS; slot++)
	{
		if (!TestSlot(slot)) continue;

		if (slot == FIRST_THCTL_SLOT)
            map |= 0x0001;
		else if (slot == SECOND_THCTL_SLOT)
            map |= 0x0100;
	}

	run_test->DoTest(map);

} // end SequencerTestTask::DCVTaskExecute()


static void test_seq01(unsigned int thc_map, std::shared_ptr<GenericDlog> dlog, bool record, bool start)
{
    if (seqdebug) {
        std::cout << "test_seq01 record=" << record<< " start=" << start <<std::endl;
    }

    bool                timedOut = false;

    int                 test_id = 0;

    unsigned int        reg_data = 0;
    char                test_name[80];
    const unsigned int  slot = FIRST_THCTL_SLOT;
    const unsigned int  segment = 2;
    double cpu_timeout = 2.0;

    // First Sequence:  Close two relays.
    reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_DC_DMM ,  30/*slot*/, segment, 0);
    dlog->DLog(20 /*test_id*/,
            slot, 0 /*chan*/,
            reg_data /*actual*/, 0x0 /*expect*/,
            0 /*low limit*/,  0 /*high limit*/,
            DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "TH_DC_DMM before sequence");
    if(record) {
        SEQ.SetTimeout(0.524);   // recording timeout, in seconds
        SEQ.BeginRecording("Seq01");
        UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", true);
        UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", true);
        SEQ.EndRecording();
        SEQ.SetTimeout(cpu_timeout);   // run timeout, in seconds
        if (seqdebug) {
           std::cout << "Seq State Before" << std::endl;
           UTL_DataSeqManager::getInstance().display();
        }
    }
    if(start) {
        SEQ.Start("Seq01");
        if (UTL_SYSTEMDIAG::TesterSimulated()) {
            timedOut = false;
        }
        else {
            timedOut = SEQ.Wait();
        }
        if (timedOut) {
            dlog->DLogFailMessage(slot, 0 /*chan*/, 10 /*test ID*/,
                                  "", "Data Sequencer timed out!  seq01");
        }
        SEQ.Stop();
        if (seqdebug) {
            std::cout << "Seq State After" << std::endl;
            UTL_DataSeqManager::getInstance().display();
        }

        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_DC_DMM ,  30/*slot*/, segment, 0);
        dlog->DLog(25 /*test_id*/,
                   slot, 0 /*chan*/,
                   reg_data /*actual*/, 0x0500 /*expect*/,
                   0x0500 /*low limit*/,  0x0500 /*high limit*/,
                   DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "TH_DC_DMM after starting sequence seq01");
    }
    else {
        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_DC_DMM ,  30/*slot*/, segment, 0);
        dlog->DLog(26 /*test_id*/,
                   slot, 0 /*chan*/,
                   reg_data /*actual*/, 0x0000 /*expect*/,
                   0x0000 /*low limit*/,  0x0000 /*high limit*/,
                   DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "TH_DC_DMM after NOT starting sequence seq01");
    }

    // Return the relays to the open state before finishing.
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", false);
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", false);
}

static void test_seq02(unsigned int thc_map, std::shared_ptr<GenericDlog> dlog, bool record, bool start)
{
    if (seqdebug) {
        std::cout << "test_seq02 record=" << record<< " start=" << start <<std::endl;
    }

    bool                timedOut = false;

    int                 test_id = 0;

    unsigned int        reg_data = 0;
    char                test_name[80];
    const unsigned int  slot = FIRST_THCTL_SLOT;
    const unsigned int  segment = 2;
    double cpu_timeout = 2.0;


    double delay2=500e-6;
    std::cout << "delay value = " << delay2 << std::endl;

    if(record) {
        // Next Sequence:  Close relays, sequencer delays, and force a voltage.
        SEQ.SetTimeout(0.524);   // Synchronization timeout that gets inserted in the sequence
        SEQ.BeginRecording("Seq02");
#if 0
        if ((thc_map & 0x0001) != 0)
#endif
            UTL_SYSTEMDIAG::InitDCSubSystem(FIRST_THCTL_SLOT);

        // 2012-02-11.  System Driver sequence.  If the sequencer delays are
        // included, it will result in sequencer timeouts when run.  Without the
        // delays, it will run without error.  Even one delay is okay, but a
        // second delay will cause a timeout.
        {
            const unsigned slot = FIRST_THCTL_SLOT;
            UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", true);
            UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", true);
            SEQ.QueueDelay("Wait_Relay1", .0021845);   // 0x1111 clock ticks
            SEQ.Wait("Wait_Relay1");
            // Close the same relays again.  It's a sequencer test, not a relay test.
            UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", true);
            UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", true);
            // A delay here of 100 usec was worked, but 500 usec caused a timeout.
            //SEQ.QueueDelay("Wait_Relay2", 0.004369);   // 0x2222 clock ticks
            //SEQ.QueueDelay("Wait_Relay2", 500e-9);   // 500 nsec, 1 tick (passed)
            //SEQ.QueueDelay("Wait_Relay2", delay2);   //
            //SEQ.Wait("Wait_Relay2");
            UTL_SYSTEMDIAG::SetVoltageForceConfig(slot, 8.0, 16.0);
            UTL_SYSTEMDIAG::ForceVoltageDAC(slot, 8.0, 16.0);
            UTL_SYSTEMDIAG::ForceVoltageDAC(slot, 0.0, 16.0);
        }
        SEQ.EndRecording();

        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_DC_DMM ,  30/*slot*/, segment, 0);
        dlog->DLog(41 /*test_id*/,
                   slot, 0 /*chan*/,
                   reg_data /*actual*/, 0x0 /*expect*/,
                   0x0 /*low limit*/,  0x0 /*high limit*/,
                   DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "TH_DC_DMM before sequence seq02");

    }
    if(start) {
        // Set the timeout used for tag->append in the physical driver.
        // This is needed only for debugging.  Normally, the timeout is
        // fixed in the driver.
        SEQ.SetTimeout(cpu_timeout);   // run timeout, in seconds
        if (seqdebug) {
            std::cout << "Seq State Before" << std::endl;
            UTL_DataSeqManager::getInstance().display();
        }
        SEQ.Start("Seq02");
        if (UTL_SYSTEMDIAG::TesterSimulated()) {
            timedOut = false;
        }
        else {
            timedOut = SEQ.Wait();
        }
        if (timedOut) {
            dlog->DLogFailMessage(slot, 0 /*chan*/, 10 /*test ID*/,
                                  "", "Data Sequencer timed out! seq02");
        }
        SEQ.Stop();
        if (seqdebug) {
            std::cout << "Seq State After" << std::endl;
            UTL_DataSeqManager::getInstance().display();
        }
        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_DC_DMM ,  30/*slot*/, segment, 0);
        dlog->DLog(42 /*test_id*/,
                   slot, 0 /*chan*/,
                   reg_data /*actual*/, 0x0500 /*expect*/,
                   0x0500 /*low limit*/,  0x0500 /*high limit*/,
                   DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "TH_DC_DMM after starting sequence seq02");
        dlog->DLog(43 /*test_id*/,
                   slot, 0 /*chan*/,
                   timedOut /*actual*/, false /*expect*/,
                   false /*low limit*/,  false /*high limit*/,
                   DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "System Driver sequence timeout status");
    }
    else {
        reg_data = UTL_SYSTEMDIAG::ReadRegister(TH_DC_DMM ,  30/*slot*/, segment, 0);
        dlog->DLog(44 /*test_id*/,
                   slot, 0 /*chan*/,
                   reg_data /*actual*/, 0x0000 /*expect*/,
                   0x0000 /*low limit*/,  0x0000 /*high limit*/,
                   DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "TH_DC_DMM after NOT starting sequence seq02");
    }

    // Return the relays to the open state before finishing.
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BHF_DHF_N", false);
    UTL_SYSTEMDIAG::SetRelay(slot, "O_BLF_DLF_N", false);
}
void
SequencerTest::DoTest(unsigned int thc_map)
{
    bool                timedOut = false;

    int                 test_id = 0;

    unsigned int        reg_data = 0;
    char                test_name[80];
    const unsigned int  slot = FIRST_THCTL_SLOT;
    const unsigned int  segment = 2;
	const unsigned int  chan = 0;
    double cpu_timeout = 2.0;


	std::shared_ptr<GenericDlog> dlog(new GenericDlog);
	dlog->useRegistry(localRegistry);
    sprintf(test_name, "Data Sequencer Test for THCTL");
    dlog->DLogTestTitle(test_name);

	// Initialize DC subsystem (not in a sequence)
    g_pmu->init(slot);

    //--------------------------------------
    //                       record  start
    //                       ------  ------
    test_seq01(thc_map, dlog, true,  true);
    test_seq02(thc_map, dlog, true,  true);
    test_seq01(thc_map, dlog, false, true);
    test_seq02(thc_map, dlog, false, true);
    SEQ.DeleteAll();

    //--------------------------------------
    //                       record  start
    //                       ------  ------
    test_seq01(thc_map, dlog, true,  false);
    test_seq02(thc_map, dlog, true,  true);
    test_seq01(thc_map, dlog, false, true);
    test_seq02(thc_map, dlog, false, true);
    SEQ.DeleteAll();

    //--------------------------------------
    //                       record  start
    //                       ------  ------
    test_seq02(thc_map, dlog, true,  true);
    test_seq01(thc_map, dlog, true,  true);
    test_seq02(thc_map, dlog, false, true);
    test_seq01(thc_map, dlog, false, true);
    SEQ.DeleteAll();

    //--------------------------------------
    //                       record  start
    //                       ------  ------
    test_seq02(thc_map, dlog, true,  false);
    test_seq01(thc_map, dlog, true,  true);
    test_seq02(thc_map, dlog, false, true);
    test_seq01(thc_map, dlog, false, true);
    SEQ.DeleteAll();

    //test_seq03(thc_map, dlog);
    //test_seq04(thc_map, dlog);

    SEQ.DeleteAll();

    g_pmu->init(slot);

    dlog->DLog(0 /*test_id*/,
            slot, 0 /*chan*/,
            0 /*actual*/, 0 /*expect*/,
            0 /*low limit*/,  0 /*high limit*/,
            DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Sequencer Test");



} // end SequencerTest::DoTest
