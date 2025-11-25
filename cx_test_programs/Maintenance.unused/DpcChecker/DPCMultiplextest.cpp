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
// | Software Module Name  :	DPCMultiplextest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_muxed_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the ability to multiplex even channels on odd channels.
// |				The test drives and compares adjacent even and odd channels.
// |
// |				Each channel is verified against itself through the use of timing sets and the ability
// |				to drive data from period N into period N+1. The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				The accumulated fail register (AFR) and the accumulated fail latch (AFL),
// |				are verified.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	void multiplex_setup (int slot);
	void DPCMultiplextestCleanUp ( int slot );

CCV_STATE DPCMultiplextest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Multiplex");

 BOOL			accumulated_fail_latch;
 char			buff[128],
				trig_name[16],
				clock_name[16],
				test_name_buff[128],
				slot_num_buff[128];
 const char			*chanOdd;
 const char			*chanEven;
 unsigned short failed_channels[1],read_sync_bus,limit_low=0x0000,limit_high=0x0000;
 BOOL           testPassed = TRUE;
 int 			num_fails;
 int 			mode;
  unsigned long chanCounterOdd[1],chanCounterEven[1];
	
	sprintf (test_name_buff,"DPC Multiplex Test");

	// Init the DD system
	multiplex_setup (slot);

	// Temporary fix for the first compare cycle
	ddp->SetPatternPinControl("Allpins", DDP_DRIVER_ON);

	// load the hram with F's and trigger it	
	hram_init (slot, 40);

	// Run the pattern at the "start" label.	All channels should pass
	safe_burst ("start", PATTERN_BURST_TIME_OUT);

	accumulated_fail_latch = ddp->ReadAFL();
	ddp->ReadAFR (AFRPINS, failed_channels);
	num_fails = ddp->HRAMNumberFailures();

    sprintf (buff, "Accumulated Fail Latch (AFL)"); 
    testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, accumulated_fail_latch, 
                       FALSE, FALSE, U_INT, buff, slot, 0);

    sprintf (buff, "Number of Failures"); 
    testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, num_fails, 
                       0, 0, U_INT, buff, slot, 0);

	// ReadAFR Test
	for (mode = 0; mode < 3; mode++) {
	// Run the pattern at the "start_even_X" label. Test EVEN Channels
		for (int i = 0; i < 8; i ++) {
			switch (i) {
			case 0:
				if (mode == 0) {
					limit_low = 0x0003;
					safe_burst ("start_even_1", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x0001;
					safe_burst ("start_odd_1", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0x0003;
					safe_burst ("start_both_1", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "1";
				chanEven = "2";
				break;
			case 1:
				if (mode == 0) {
					limit_low = 0x000C;
					safe_burst ("start_even_2", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x0004;
					safe_burst ("start_odd_2", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0x000C;
					safe_burst ("start_both_2", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "3";
				chanEven = "4";
				break;
			case 2:
				if (mode == 0) {
					limit_low = 0x0030;
					safe_burst ("start_even_4", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x0010;
					safe_burst ("start_odd_4", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0x0030;
					safe_burst ("start_both_4", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "5";
				chanEven = "6";
				break;
			case 3:
				if (mode == 0) {
					limit_low = 0x00C0;
					safe_burst ("start_even_8", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x0040;
					safe_burst ("start_odd_8", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0x00C0;
					safe_burst ("start_both_8", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "7";
				chanEven = "8";
				break;
			case 4:
				if (mode == 0) {
					limit_low = 0x0300;
					safe_burst ("start_even_10", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x0100;
					safe_burst ("start_odd_10", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0x0300;
					safe_burst ("start_both_10", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "9";
				chanEven = "10";
				break;
			case 5:
				if (mode == 0) {
					limit_low = 0x0C00;
					safe_burst ("start_even_20", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x0400;
					safe_burst ("start_odd_20", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0x0C00;
					safe_burst ("start_both_20", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "11";
				chanEven = "12";
				break;
			case 6:
				if (mode == 0) {
					limit_low = 0x3000;
					safe_burst ("start_even_40", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x1000;
					safe_burst ("start_odd_40", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0x3000;
					safe_burst ("start_both_40", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "13";
				chanEven = "14";
				break;
			case 7:
				if (mode == 0) {
					limit_low = 0xC000;
					safe_burst ("start_even_80", PATTERN_BURST_TIME_OUT);
				}
				else if (mode == 1) {
					limit_low = 0x4000;
					safe_burst ("start_odd_80", PATTERN_BURST_TIME_OUT);
				}
				else {
					limit_low = 0xC000;
					safe_burst ("start_both_80", PATTERN_BURST_TIME_OUT);
				}
				chanOdd = "15";
				chanEven = "16";
				break;
			default:
				break;
			}
			int channel = i * 2;
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			ddp->ReadFailCounter (chanOdd, chanCounterOdd);
			ddp->ReadFailCounter (chanEven, chanCounterEven);

            int condition = 1; // true
			sprintf (buff, "DPC ReadFailCounter");
			if (mode == 0) {
				if (chanCounterOdd[0] != chanCounterEven[0]) {
                    condition = 0;
					sprintf (buff, "DPC ReadFailCounter EVEN Ch. %s",chanEven);
				}
			}
			else if (mode == 1) {
				if ((chanCounterOdd[0] != 1) && (chanCounterEven[0] != 0)) {
                    condition = 0;
					sprintf (buff, "DPC ReadFailCounter ODD Ch. %s",chanEven);
				}
			}
			else {
				if ((chanCounterOdd[0] != 2) && (chanCounterEven[0] != 1)) {
                    condition = 0;
					sprintf (buff, "DPC ReadFailCounter BOTH Ch. %s, %s",chanEven,chanOdd);
				}
			}
            testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, condition, 
                       1, 1, U_INT, buff, slot, channel+1);

            sprintf (buff, "Accumulated Fail Register (AFR)");
            testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, failed_channels[0], 
                               limit_low, limit_low, U_HEX16, buff, slot, channel+1);

            sprintf (buff, "Accumulated Fail Latch (AFL)"); 
            testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, accumulated_fail_latch, 
                               TRUE, TRUE, U_INT, buff, slot, channel+1);

            sprintf (buff, "Number of Failures"); 
            testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, num_fails, 
                               1, 1, U_INT, buff, slot, channel+1);

			ddp->ClearAFR(ALLPINS);
		}
	}

	// Test GetCompHigh and GetCompLow
	ddp->ClearRelays ();
	ddp->SetRef (ODD, DDP_VIL, 2.0, CAL_DC_FLAG);	// driver low level
	ddp->SetRef (ODD, DDP_VIH, 4.0, CAL_DC_FLAG);	// driver high level
	ddp->SetRef (ODD, DDP_VOL, 1.0, CAL_DC_FLAG);	// comparator low level
	ddp->SetRef (ODD, DDP_VOH, 2.0, CAL_DC_FLAG);	// comparator high level
	ddp->SetUserPinControl (ODD, DDP_DRIVER_ON);
	ddp->SetUserPinControl (ODD, DDP_DATA_HIGH);
	ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_OFF);
	WaitmSec (10);

	sprintf (buff, "GetCompHigh HIGH");
	ddp->GetCompHigh ("Inputs",&limit_high);
    testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, limit_high, 
                   0x00FF, 0x00FF, U_INT, buff, slot, 0);

	sprintf (buff, "GetCompLow LOW");
	ddp->GetCompLow ("Inputs",&limit_low);
    testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, limit_low, 
                   0x0000, 0x0000, U_INT, buff, slot, 0);

	ddp->SetRef (ODD, DDP_VIL, 1.0, CAL_DC_FLAG);	// driver low level
	ddp->SetRef (ODD, DDP_VIH, 5.0, CAL_DC_FLAG);	// driver high level
	ddp->SetRef (ODD, DDP_VOL, 5.0, CAL_DC_FLAG);	// comparator low level
	ddp->SetRef (ODD, DDP_VOH, 7.0, CAL_DC_FLAG);	// comparator high level
	ddp->SetUserPinControl (ODD, DDP_DRIVER_ON);
	ddp->SetUserPinControl (ODD, DDP_DATA_LOW);
	WaitmSec (10);

	ddp->GetCompHigh ("Inputs",&limit_high);
	sprintf (buff, "GetCompHigh LOW");
    testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, limit_high, 
                   0x0000, 0x0000, U_INT, buff, slot, 0);
 
	ddp->GetCompLow ("Inputs",&limit_low);
	sprintf (buff, "GetCompLow HIGH");
    testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, limit_low, 
                   0x00FF, 0x00FF, U_INT, buff, slot, 0);

	ddp->SetRef (INPUTS,  DDP_VIL, 0.0, CAL_DC_FLAG);	// driver low level
	ddp->SetRef (INPUTS,  DDP_VIH, 4.0, CAL_DC_FLAG);	// driver high level
	ddp->SetRef (OUTPUTS, DDP_VOL, 1.0, CAL_DC_FLAG);	// comparator low level was 1.5
	ddp->SetRef (OUTPUTS, DDP_VOH, 3.0, CAL_DC_FLAG);	// comparator high level
    

	// SyncBusMasterEnable Test
    tester->DLogTestTitle("dpc_ck: Multiplex SyncBusMasterEnable");

	ddp->SyncBusMasterDisable (SYNCBUS_LINE_1);			// Make Sure we Start At DISABLE State);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_2);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_3);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_4);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_5);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_6);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_7);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_8);
	tester->WaitmSec(2);

	read_sync_bus = GETREG (dpc, slot, DPC_SYNC_ENABLE);
	sprintf (slot_num_buff, "SyncBusMasterEnable Test in slot %d, ",slot);
	if (read_sync_bus != 0x0000)
		sprintf (buff, "FAILED Initial Set Up");
	else
		sprintf (buff, "PASSED Initial Set Up");
	tester->DLog (DPCCK_AUTONUM, test_name_buff, read_sync_bus, 0x0000, 0x0000, U_HEX16, buff, slot, 0);

	SETREG (dpc, slot, DPC_SYNC_SELECT_0, 0x0000);
	SETREG (dpc, slot, DPC_SYNC_SELECT_1, 0x0000);
	SETREG (dpc, slot, DPC_SYNC_SELECT_2, 0x0000);
	SETREG (dpc, slot, DPC_SYNC_SELECT_3, 0x0000);
	read_sync_bus = 0;

	for (int channel=0; channel< 16; channel++)
	{
		sprintf (trig_name, "%d", channel+1);
		sprintf (clock_name, "%d", channel+1);

		int i = channel;
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_1, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_0);
		if (channel & 1) {			// Even Channels
			sprintf (buff, "Line 1 first half");
			testPassed &= tester->DLog (abs(DPCCK_AUTONUM), test_name_buff, (read_sync_bus & 0x000F),
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 1 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x00F0) >> 4,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		ddp->SyncBusMasterEnable (SYNCBUS_LINE_2, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_0);
		if (channel & 1) {
			sprintf (buff, "Line 2 first half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x0F00) >> 8,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 2 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0xF000) >> 12,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		ddp->SyncBusMasterEnable (SYNCBUS_LINE_3, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_1);
		if (channel & 1) {
			sprintf (buff, "Line 3 first half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x000F),
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 3 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x00F0) >> 4,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		ddp->SyncBusMasterEnable (SYNCBUS_LINE_4, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_1);
		if (channel & 1) {
			sprintf (buff, "Line 4 first half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x0F00) >> 8,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 4 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0xF000) >> 12,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		ddp->SyncBusMasterEnable (SYNCBUS_LINE_5, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_2);
		if (channel & 1) {
			sprintf (buff, "Line 5 first half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x000F),
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 5 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x00F0) >> 4,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		ddp->SyncBusMasterEnable (SYNCBUS_LINE_6, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_2);
		if (channel & 1) {
			sprintf (buff, "Line 6 first half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x0F00) >> 8,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 6 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0xF000) >> 12,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		ddp->SyncBusMasterEnable (SYNCBUS_LINE_7, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_3);
		if (channel & 1) {
			sprintf (buff, "Line 7 first half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x000F),
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 7 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x00F0) >> 4,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		ddp->SyncBusMasterEnable (SYNCBUS_LINE_8, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_3);
		if (channel & 1) {
			sprintf (buff, "Line 8 first half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0x0F00) >> 8,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
			sprintf (buff, "Line 8 second half");
			testPassed &= tester->DLog (DPCCK_AUTONUM, test_name_buff, (read_sync_bus & 0xF000) >> 12,
                           (i-1), (i-1), U_HEX16, buff, slot, channel+1);
            if ( !testPassed)
                break;
		}

		SETREG (dpc, slot, DPC_SYNC_SELECT_0, 0x0000);
		SETREG (dpc, slot, DPC_SYNC_SELECT_1, 0x0000);
		SETREG (dpc, slot, DPC_SYNC_SELECT_2, 0x0000);
		SETREG (dpc, slot, DPC_SYNC_SELECT_3, 0x0000);
		read_sync_bus = 0;
	}

	// M.R. 10-30
	// Clean up
	DPCMultiplextestCleanUp (slot);

    tester->DLogFlush(); // Flush buffer before it overflow shared memory buffer of 500k.

	return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPCMultiplextest


void multiplex_setup (int slot)
{
// unsigned short 	reg_read;
 
	// The period and edge delays are programmed as shown below:
	//													16 1  2  3	4  5  6  7	8  9  10 11 12 13 14 15 16
	//	T0												T0												T0
	//	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|  |  |  |	|
	//
	// Tset1 Odd Channels Drive Period	
	// Driver_En	____________________________________|~~~~~~~~~~~~~~|_________________________________
	// Drive_Data	____________________________________|~~~~~~~~~~~~~~|_________________________________
	// Compare_Window ________________________________________|~~|_______________________________________
	//
	// Tset1 Even Channels Drive Period  
	// Driver_En	___________________________________________________|~~~~~~~~~~~~~~|
	// Drive_Data	___________________________________________________|~~~~~~~~~~~~~~|__________________
	// Compare_Window _______________________________________________________|~~|________________________
	//
	// Tset2 Odd Channels Drive Period	
	// Driver_En	________________________________________________________________________|~~|_________
	// Drive_Data	________________________________________________________________________|~~|_________
	// Compare_Window ___________________________________________|~~|____________________________________
	//
	// Tset2 Even Channels Drive Period  
	// Driver_En	________________________________________________________________________|~~|_________
	// Drive_Data	________________________________________________________________________|~~|_________
	// Compare_Window __________________________________________________________|~~|_____________________
	//

	// Load the Multiplex pattern test micro-code
		const char *patPath = tester->GetFilePath(MUXED_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM );
		ddp->PatternCurrent(patPath);

	// Initialize the DDsystem
		dd_init();
		ddp->C0Clock (TSET1, 16);				// Set C0 = 16 mclk periods
		ddp->T0Clock (TSET1, 1);				// Set T0 = 16 mclk periods
		ddp->C0Clock (TSET2, 16);				// Set C0 = 16 mclk periods
		ddp->T0Clock (TSET2, 1);				// Set T0 = 16 mclk periods

		ddp->Format (OUTPUTS, DDP_NRZ); 		// set NRZ format

	// 1/MCLK_FREQ = T0/T0Divisor, T0 = 16 ticks, T0/2 = 8 ticks
	// Set up timing system.  Drive beginning at N+1 and compare in N+1
	// Drive Enable Window: 	start = 16 mclk's, width = 5 mclk's; stop = 21 mclk's
		ddp->Delays (ODD, TSET1, DDP_HIZ,		(1/MCLK_FREQ)*16, (1/MCLK_FREQ)*21,CAL_AC_FLAG);
		// Drive Data Window:		start = 16 mclk, width = 5 mclk's; stop = 21 mclk's
		ddp->Delays (ODD, TSET1, DDP_DRIVE, (1/MCLK_FREQ)*16, (1/MCLK_FREQ)*21,CAL_AC_FLAG);
		// Compare Window: start = 18 mclk's, width = 1 mclk; stop = 19 mclk's
		ddp->Delays (ODD, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*18, (1/MCLK_FREQ)*19,CAL_AC_FLAG);

	// Drive Enable Window:   start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
	// OR start = t_start + T0/2 and stop = t_stop + T0/2, i.e. 21 = 8 + 13 ticks etc.
		ddp->Delays (EVEN, TSET1, DDP_HIZ,	 (1/MCLK_FREQ)*13, (1/MCLK_FREQ)*18,CAL_AC_FLAG);
		// Drive Data Window:	start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
		ddp->Delays (EVEN, TSET1, DDP_DRIVE,	 (1/MCLK_FREQ)*13, (1/MCLK_FREQ)*18,CAL_AC_FLAG);
		// Compare Window: start = 23 mclk's, width = 1 mclk; stop = 24 mclk's
		ddp->Delays (EVEN, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*15, (1/MCLK_FREQ)*16,CAL_AC_FLAG);
		// Drive Enable Window:   start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
		ddp->Delays (ODD, TSET2, DDP_HIZ,	 (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,CAL_AC_FLAG);
		// Drive Data Window:	start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
		ddp->Delays (ODD, TSET2, DDP_DRIVE, (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,CAL_AC_FLAG);
		// Compare Window: start = 3 mclk's, width = 1 mclk; stop = 4 mclk's
		ddp->Delays (ODD, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*3, (1/MCLK_FREQ)*4,CAL_AC_FLAG);

	// Drive Enable Window:   start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
		ddp->Delays (EVEN, TSET2, DDP_HIZ,	 (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
	// Drive Data Window:	start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
		ddp->Delays (EVEN, TSET2, DDP_DRIVE, (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
	// Compare Window: start = 8 mclk's, width = 1 mclk; stop = 9 mclk's
		ddp->Delays (EVEN, TSET2, DDP_COMPARE, 0.0, ((1/MCLK_FREQ)*1),CAL_AC_FLAG);

	return;
} // multiplex_setup

void DPCMultiplextestCleanUp ( int slot )
{
 unsigned short reg_read,
				channel;

	ddp->SyncBusMasterDisable (SYNCBUS_LINE_1);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_2);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_3);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_4);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_5);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_6);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_7);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_8);
	ddp->ForceIdle();
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();

	//	disable multiplex mode
		for (channel = 0; channel <= 15; channel++) {
			reg_read = GETPINREG ( dpc, slot, channel, DPC_CHAN_CONTROL );
			SETPINREG ( dpc, slot, channel, DPC_CHAN_CONTROL, (reg_read & (!0x40)));
		} // for channel

	// unload pattern
		const char *patPath = tester->GetFilePath(MUXED_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);
	return;
} // DPCMultiplextestCleanUp

