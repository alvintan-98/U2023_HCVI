//*************************************************************************************
//*                                                           
//*          Confidential and Proprietary.  Copyright 2012 by LTXC,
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
//* Module:  PdbCheck.cpp
//*
//* Purpose: DCV test cases for the persistent diags database.
//*
//* History:
//*          03/08/2016 - Created.
//*
//*************************************************************************************
#include "PdbCheck.h"
#include "TestIDRegistry.h"			// for localRegistry[]

using namespace DCV;
using namespace UTL; // For Unison data type



namespace {
	// This var indicates which channel(s) should fail in a given run of the
	// test.  It is incremented / changed by the test itself.  Its value is the
	// sum of all failing channel numbers.
	unsigned int fail_channel_mask = 0;
	unsigned int taskDelay = 0;
};

class PdbTest
{
	public:
	PdbTest() {};
	~PdbTest() {};
	void  DoTest(int slot, GenericDlog *dlog); 
};

void PdbTestTask::InitParams()
{
	AddCharParameter("TASK_DELAY_USEC", "TASK_DELAY_USEC",  static_cast<UnsignedS>(0));
}

//**********************************************************************************
//*
//**********************************************************************************
void
PdbTestTask::DCVTaskExecute()        // Used to execute a Task
{

	std::unique_ptr<PdbTest> run_test(new PdbTest);


	//Get all pins that match the Hardware Type Attribute in Task Description
	const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();

	// Find the slot number associated with the first pin.  We only need to
	// test one slot for the PDB check.
	// for (utl_IPinMLIter pinsIter = testPins.Begin(); !pinsIter.End(); pinsIter++)
	utl_IPinMLIter pinsIter = taskConfiguredIPinML.Begin();
	int slotNum = (*pinsIter).GetBoardSlot();

	UnsignedS delay;
	bool status = GetCharParameter("TASK_DELAY_USEC", delay);
	taskDelay = delay;
	run_test->DoTest(slotNum, m_dlog); 

} // end PdbTestTask::DCVTaskExecute()


void
PdbTest::DoTest(int slot, GenericDlog *dlog) 
{

	int                 test_id = 100;

	const unsigned int  chan = 0;
	const unsigned int  MAX_CHANNELS = 197;  // larger than any actual DMDx instrument

	dlog->useRegistry(localRegistry);
	dlog->DLogTestTitle("PDB Test");

	unsigned int actual = 0;    // the "actual" value to DLog
	unsigned int expect = 0;    // Expected / target / passing value.
	if (fail_channel_mask != 0) {
		actual = 1;
	}

	// The way this loop is designed, the test will datalog on only 1 channel
	// the first time it's run, and on additional channels for each subsequent
	// run / loop iteration.  That's by design.  While it is "conditional
	// datalogging," this is a PDB test, and since it logs integer values only,
	// there's no concern about integrity of the STDF file.
	for (unsigned int chan=0; chan < fail_channel_mask; chan++) {
		if (fail_channel_mask & chan) {
			actual = 1;  // simulate fail
		}
		else {
			actual = 0;  // simulate pass
		}
		dlog->DLog(test_id,
						slot, chan,
						actual, expect,
						0 /*low limit*/,  0 /*high limit*/,
						DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "PDB Test");
	}

	if (taskDelay > 0)  {

		// If the user requested a task delay (via char param), then insert it
		// here.  The delay occurs once per task (i.e. SMC+ task iteration), not
		// once per channel.
		LTXC::Cosmos::MicroSecDelay::wait(taskDelay);
	}

	fail_channel_mask++;
	if (fail_channel_mask > MAX_CHANNELS) {
		// Reset to 0, so the channel number cannot grow indefinitely (internal
		// Unison data structures have finite size limits).  MAX_CHANNELS was
		// chosen because it's not a power of 2, and it's larger than any actual
		// DMDx instrument.
		fail_channel_mask = 0;
	}


} // end PdbTest::DoTest
