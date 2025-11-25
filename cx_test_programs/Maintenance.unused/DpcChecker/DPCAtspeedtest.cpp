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
// | Description:	This module verifies the ability to run the dynamic Digital system at 33Mhz.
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
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	void atspeed_setup ();


CCV_STATE DPCAtspeedtest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: At Speed");

    BOOL			accumulated_fail_latch;
    char			buff[128];
    char			test_name_buff[128];
    unsigned short  failed_channels[1];
    int			    num_fails,
                    channel_to_test,
                    expected_channel_to_fail,
                    offset = 0,
                    testid1,
                    testid2,
                    testid3;
    CCV_STATE       test_status = CCV_PASSED;
    BOOL            testPassed  = TRUE;

	// Load the pattern file 
		const char *patPath = tester->GetFilePath(ATSPEED_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);

	// Init the dynamic digital system
		dd_init();
	
	// Set the timing set delays and periods
		atspeed_setup ();

	// Test all channels "pass"
        tester->DLogTestMessage(0, "DPC AtSpeed Pass Test");

        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;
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
            
			sprintf (test_name_buff, "DPC AtSpeed Pass Test");
            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testid1, test_name_buff, accumulated_fail_latch, FALSE, FALSE, U_INT, buff, slot, channel_to_test+1);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid2, test_name_buff, failed_channels[0], 0, 0, U_HEX16, buff, slot, channel_to_test+1);

            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(testid3, test_name_buff, num_fails, 0, 0, U_INT, buff, slot, channel_to_test+1);

		} // for channel_to_test
			
		if ( !testPassed) {
			test_status 	= CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}


	// Test all channels "fail"
        tester->DLogTestMessage(0, "DPC AtSpeed Fail Test");
        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;

		testPassed = TRUE;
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

			sprintf (test_name_buff, "DPC AtSpeed Fail Test");
            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(testid1, test_name_buff, accumulated_fail_latch, TRUE, TRUE, U_INT, buff, slot, channel_to_test+1);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(testid2, test_name_buff, failed_channels[0], expected_channel_to_fail, expected_channel_to_fail, U_HEX16, buff, slot, channel_to_test+1);
		} // for channel_to_test

		if ( !testPassed) {
			test_status 	= CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}



////// Test "mask without Fails"
        tester->DLogTestMessage(0, "DPC Atspeed Mask without Fails Test");
        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;

		testPassed = TRUE;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		// Run the pattern at the "mask_no_fails" label.  All channels should pass
        safe_burst ("mask_no_fails", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR)
		// to verify correct operation.
        accumulated_fail_latch = ddp->ReadAFL();
        ddp->ReadAFR (AFRPINS, failed_channels);
        num_fails = ddp->HRAMNumberFailures();

        sprintf (test_name_buff, "DPC AtSpeed Mask without Fails Test");
        sprintf (buff, "Accumulated Fail Latch (AFL)"); 
        testPassed &= tester->DLog(testid1, test_name_buff, accumulated_fail_latch, FALSE, FALSE, U_INT, buff, slot, 0);

        sprintf (buff, "Accumulated Fail Register (AFR)");
        testPassed &= tester->DLog(testid2, test_name_buff, failed_channels[0], 0, 0, U_HEX16, buff, slot, 0);

        sprintf (buff, "Number of Failures"); 
        testPassed &= tester->DLog(testid3, test_name_buff, num_fails, 0, 0, U_INT, buff, slot, 0);

        if ( !testPassed) {
			test_status 	= CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}



////// Test "mask with Fails"
        tester->DLogTestMessage(0, "DPC AtSpeed Mask with Fails Test");
        testid1 = abs(DPCCK_AUTONUM) * ++offset;
        testid2 = abs(DPCCK_AUTONUM) * ++offset;
        testid3 = abs(DPCCK_AUTONUM) * ++offset;
		testPassed = TRUE;
		ddp->ClearFails(); 
		ddp->ClearAFR(ALLPINS);

		// Run the pattern at the "mask_with_fails" label.
        safe_burst ("mask_with_fails", PATTERN_BURST_TIME_OUT);

		// Read the Accumulated Fail Latch (AFL), the Accumulated Fail Register (AFR) 
		// to verify correct operation.
        accumulated_fail_latch = ddp->ReadAFL();
        ddp->ReadAFR (AFRPINS, failed_channels);
        num_fails = ddp->HRAMNumberFailures();

        sprintf (test_name_buff, "DPC AtSpeed Mask with Fails Test");
        sprintf (buff, "Accumulated Fail Latch (AFL)"); 
        testPassed &= tester->DLog(testid1, test_name_buff, accumulated_fail_latch, TRUE, TRUE, U_INT, buff, slot, 0);

        sprintf (buff, "Accumulated Fail Register (AFR)");
        testPassed &= tester->DLog(testid2, test_name_buff, failed_channels[0], 0x0002, 0x0002, U_HEX16, buff, slot, 0);

        sprintf (buff, "Number of Failures"); 
        testPassed &= tester->DLog(testid3, test_name_buff, num_fails, 1, 1, U_INT, buff, slot, 0);

		if ( !testPassed) {
			test_status 	= CCV_FAILED;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return CCV_ABORTED;
		}

	// Clean up 	  
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		patPath = tester->GetFilePath(ATSPEED_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	return test_status;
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

