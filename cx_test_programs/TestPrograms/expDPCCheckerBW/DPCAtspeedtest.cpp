// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2001 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCAtspeedtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_atspeed_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to run the dynamic Didital system at 33Mhz.
// |
// |				The test is performed by driving data on one channel and receiving data on another via the pmu bus.
// |				2 channel pairs are tested as follows:
// |					Channel  0 drives, channel  1 receives
// |					Channel  2 drives, channel  3 receives
// |					Channel  4 drives, channel  5 receives
// |					Channel  6 drives, channel  7 receives
// |					Channel  8 drives, channel  9 receives
// |					Channel 10 drives, channel 11 receives
// |					Channel 12 drives, channel 13 receives
// |					Channel 14 drives, channel 15 receives
// |
// |				The test is performed as a 2 step process.
// |					1) Verify all channels pass.
// |					2) Verify all channels fail.
// |					3) Verify mask mode without fails
// |					4) Verify mask mode with fails
// |
// |				Verify drive & compare without fails:
// |					Each drive/receive channels are tested for drive and compare data.  No failures are expected.
// |
// |				Verify drive & compare with fails:
// |					Each drive/receive channels are tested for drive and compare data.  Failures are expected on each channel
// |
// |				Verify mask mode without fails:
// |					A mask mode vector is enabled in the pattern to prevent failures from being detected.
// |					The compare during this mask mode enabled vector would normally have passed and 
// |					should continue to pass.  Channel 0 is driven to channel 1.
// |
// |				Verify mask mode with fails:
// |					The test should cause one error, the un-masked vector.  A mask mode vector is enabled in the 
// |					pattern to prevent a failure from being detected during that vector.
// |					The compare during this mask mode enabled vector would normally have caused a failure.
// |					Channel 0 is driven to channel 1.
// |
// |				The accumulated fail register (AFR) and the accumulated fail latch (AFL),
// |				are used to verify system operation.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02_Aug-2001    DL.B  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCChecker.h"
#include "DpcExtern.h"

#ifndef WIN32
	#include "TraceMessage.h"
	#include "DLog.h"
#endif


// Local Utilities
	void atspeed_setup ();


int DPCAtspeedtest (int slot, int dlogNumber)
{
 BOOL			test_failed = false,
				int_test_failed = false,
				accumulated_fail_latch;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 unsigned short failed_channels[1];
 int			num_fails,
				channel_to_test,
				expected_channel_to_fail;


	sprintf (buff,"DPC AtSpeed Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_ATSPEED_TEST)) {
		sprintf (buff,"...DPC AtSpeed Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC AtSpeed Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the pattern file 
		sprintf(buff, GetFilePath(ATSPEED_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();
	
	// Set the timing set delays and periods
		atspeed_setup ();

	// Test all channels "pass"
		sprintf (buff,"  DPC AtSpeed Pass Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		for (channel_to_test = 0; channel_to_test <= 14; channel_to_test = channel_to_test + 2) {
			// Clear all fails
				ddp->ClearFails();
				ddp->ClearAFR(ALLPINS);

			// close the driven channel relays to the bus
				ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
				ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
			// close the receiving channel relays to the bus
				ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
				ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
				WaitmSec(3);

			switch (channel_to_test) 
			{
				case 0:
					ddp->BurstEnableAt( "p_chan_0" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 2:
					ddp->BurstEnableAt( "p_chan_2" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 4:
					ddp->BurstEnableAt( "p_chan_4" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 6:
					ddp->BurstEnableAt( "p_chan_6" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 8:
					ddp->BurstEnableAt( "p_chan_8" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 10:
					ddp->BurstEnableAt( "p_chan_10" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 12:
					ddp->BurstEnableAt( "p_chan_12" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 14:
					ddp->BurstEnableAt( "p_chan_14" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
			} // switch channel_to_test

		// open the driven channel relays to the bus
			ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		// open the receiving channel relays to the bus
			ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_BUS_CONNECT, DDP_RELAY_OPEN);
			WaitmSec(3);
	
		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the number of fails
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1) || (num_fails != 0)) {
				int_test_failed = true;
				sprintf ( buff,"  AtSpeed Pass Test FAILED, %d times expected 0 failures on Channel %d", num_fails, (channel_to_test + 1));
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X AFR Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch
		} // for channel_to_test
			
		if (int_test_failed) {
			tester->SetFailed();
			test_failed 	= true;
			sprintf (buff,"  ...DPC AtSpeed Pass Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if int_test_failed
		else {
			sprintf (buff,"  ...DPC AtSpeed Pass Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC AtSpeed Pass Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);


	// Test all channels "fail"
		sprintf (buff,"  DPC AtSpeed Fail Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		int_test_failed = false;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		for (channel_to_test = 0; channel_to_test <= 14; channel_to_test = channel_to_test + 2) {
			// Clear all fails
				ddp->ClearFails();
				ddp->ClearAFR(ALLPINS);

			// close the driven channel relays to the bus
				ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
				ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
			// close the receiving channel relays to the bus
				ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
				ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
				WaitmSec(3);

			switch (channel_to_test) 
			{
				case 0:
					expected_channel_to_fail = 0x0002;
					ddp->BurstEnableAt( "f_chan_0" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 2:
					expected_channel_to_fail = 0x0008;
					ddp->BurstEnableAt( "f_chan_2" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 4:
					expected_channel_to_fail = 0x0020;
					ddp->BurstEnableAt( "f_chan_4" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 6:
					expected_channel_to_fail = 0x0080;
					ddp->BurstEnableAt( "f_chan_6" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 8:
					expected_channel_to_fail = 0x0200;
					ddp->BurstEnableAt( "f_chan_8" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 10:
					expected_channel_to_fail = 0x0800;
					ddp->BurstEnableAt( "f_chan_10" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 12:
					expected_channel_to_fail = 0x2000;
					ddp->BurstEnableAt( "f_chan_12" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
				case 14:
					expected_channel_to_fail = 0x8000;
					ddp->BurstEnableAt( "f_chan_14" );
					WaitmSec(100);		// burst pattern for 100ms
					ddp->ForceIdle();
					break;
			} // switch channel_to_test

		// open the driven channel relays to the bus
			ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, (16 - channel_to_test), DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		// open the receiving channel relays to the bus
			ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, (16 - (channel_to_test + 1)), DDP_BUS_CONNECT, DDP_RELAY_OPEN);
			WaitmSec(3);
	
		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR), and the number of fails
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch != TRUE) || (failed_channels[0] != expected_channel_to_fail)) {
				int_test_failed = true;
				sprintf ( buff,"  AtSpeed Fail Test FAILED on Channel %d", (channel_to_test + 1));
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X AFR Expected = 0x%.4X", accumulated_fail_latch, failed_channels[0], expected_channel_to_fail);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch
		} // for channel_to_test

		if (int_test_failed) {
			tester->SetFailed();
			test_failed 	= true;
			sprintf (buff,"  ...DPC AtSpeed Fail Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if int_test_failed
		else {
			sprintf (buff,"  ...DPC AtSpeed Fail Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC AtSpeed Fail Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Test "mask without Fails"
		sprintf (buff,"  DPC Atspeed Mask without Fails Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		int_test_failed = false;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		// Run the pattern at the "mask_no_fails" label.  All channels should pass
			safe_burst ("mask_no_fails", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR)
		// to verify correct operation.
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == TRUE) || (failed_channels[0] != 0) || (num_fails != 0)) {
				int_test_failed = true;
				sprintf ( buff,"  AtSpeed Mask without Fails Test FAILED %d times Expected 0 failures", num_fails);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0000", accumulated_fail_latch, failed_channels[0]);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch

		if (int_test_failed) {
			tester->SetFailed();
			test_failed 	= true;
			sprintf (buff,"  ...DPC AtSpeed Mask without Fails Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if int_test_failed
		else {
			sprintf (buff,"  ...DPC AtSpeed Mask without Fails Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC AtSpeed Mask without Fails Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Test "mask with Fails"
		sprintf (buff,"  DPC AtSpeed Mask with Fails Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		int_test_failed = false;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		// Run the pattern at the "mask_with_fails" label.
			safe_burst ("mask_with_fails", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR) 
		// to verify correct operation.
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch != TRUE) || (failed_channels[0] != 0x0002) || (num_fails != 1)) {
				int_test_failed = true;
				sprintf ( buff,"  AtSpeed Mask with Fails Test FAILED %d times Expected 1 failure", num_fails);
				ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
				sprintf ( buff,"    AFL = 0x%x AFR = 0x%.4X Expected = 0x0002", accumulated_fail_latch, failed_channels[0]);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if accumulated_fail_latch

		if (int_test_failed) {
			tester->SetFailed();
			test_failed 	= true;
			sprintf (buff,"  ...DPC AtSpeed Mask with Fails Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return TEST_FAILED;
		} // if int_test_failed
		else {
			sprintf (buff,"  ...DPC AtSpeed Mask with Fails Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else int_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC AtSpeed Mask with Fails Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up 	  
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		sprintf(buff, GetFilePath(ATSPEED_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC AtSpeed Test in SLOT %d FAILED",slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC AtSpeed Test in SLOT %d PASSED",slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC AtSpeed Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCTsettest

void atspeed_setup ()
{
	/////////////////////////////////////////////////////////////////////////////
	//
	// The period and edge delays are programmed as shown below:
	//
	//				   T0                   T0
	//				   |      |      |      |
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~|_
	// Drive_Data  ____|~~~~~~~~~~~~~~~~~~~~|_
	// Compare_Window ________________________
	//
	// Tset2 Compare Period
	// Driver_En   ______________________|~|___
	// Drive_Data  ______________________|~|___
	// Compare_Window _______________|~|_______


	// Set up the C0 and T0 clock periods
		ddp->C0Clock (TSET1,  3); 	// Set C0 = 3 mclk periods
		ddp->C0Clock (TSET2,  3); 	// Set C0 = 3 mclk periods

		ddp->T0Clock (TSET1,  1);	// Set T0 = 3 mclk periods
		ddp->T0Clock (TSET2,  1);	// Set T0 = 3 mclk periods

	ddp->Format (OUTPUTS, DDP_NRZ); 		// set NRZ format

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, stop = 30ns
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ,     0, 30*1e-9,CAL_AC_FLAG);
		// Drive Data Window:	start = 0ns, stop = 30ns
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   0, 30*1e-9,CAL_AC_FLAG);
		// Compare Window: start = 0ns, stop = 0ns
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 0, 0,CAL_AC_FLAG);

	// Set up Compare period with TSET 2
		// Drive Enable Window: start = 27ns stop = 30ns
			ddp->Delays (ALLPINS, TSET2, DDP_HIZ,     25*1e-9, 30*1e-9,CAL_AC_FLAG);
		// Drive Data Window:	start = 27ns stop = 30ns
			ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,   25*1e-9, 30*1e-9,CAL_AC_FLAG);
		// Compare Window: start = 20ns, stop = 25ns
			ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, 20*1e-9, 25*1e-9,CAL_AC_FLAG);
	return;
} // atspeed_setup
