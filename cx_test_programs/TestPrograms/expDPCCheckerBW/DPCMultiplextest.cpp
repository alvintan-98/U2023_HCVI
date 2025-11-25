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
// |				Each channel is verfied against itself thru the use of timing sets and the ability
// |				to drive data from period N into period N+1.  The drive data of a channel driven 
// |				into period N+1 is compared to itself also in period N+1.
// |
// |				The accumulated fail register (AFR) and the accumulated fail latch (AFL),
// |				are verified.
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
	void multiplex_setup (int slot);
	void DPCMultiplextestCleanUp ( int slot );

int DPCMultiplextest (int slot, int dlogNumber)
{
 BOOL			test_failed 	= false;
 BOOL			accumulated_fail_latch;
 char			buff[128],
				trig_name[16],
				clock_name[16],
				test_name_buff[128],
				slot_num_buff[128];
 unsigned short failed_channels[1],read_sync_bus,limit_low=0x0000,limit_high=0x0000,i;
 int			num_fails,mode, status = TRUE;

	
	sprintf (buff,"DPC Multiplex Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_MULTIPLEX_TEST)) {
		sprintf (buff,"...DPC Multiplex Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Multiplex Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Init the DD system
		multiplex_setup (slot);

	// load the hram with F's and trigger it	
		hram_init (slot, 40);

	// Run the pattern at the "start" label.	All channels should pass
	safe_burst ("start", PATTERN_BURST_TIME_OUT);

	accumulated_fail_latch = ddp->ReadAFL();
	ddp->ReadAFR (AFRPINS, failed_channels);
	num_fails = ddp->HRAMNumberFailures();

	if ((accumulated_fail_latch == TRUE) || (failed_channels[0] >= 1)) {
		test_failed = true;
		sprintf ( buff,"FAILED, HRAM = %d AFL = 0x%x AFR = 0x%.4X Expct 0", num_fails, accumulated_fail_latch, failed_channels[0]);
		tester->DLog (AUTONUM,"    DPC Multiplex Test",buff);
	} // if accumulated_fail_latch
// M.R. 10-30
	// ReadAFR Test
	Dlog_OFF (TRUE);
	for (mode = 0; mode < 3; mode++) {
	// Run the pattern at the "start_even_X" label. Test EVEN Channels
		for (i = 0; i < 8; i ++) {
			switch (i) {
			case 0:
				if (mode == 0)
					safe_burst ("start_even_1", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_1", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_1", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0001;
				break;
			case 1:
				if (mode == 0)
					safe_burst ("start_even_2", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_2", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_2", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0002;
				break;
			case 2:
				if (mode == 0)
					safe_burst ("start_even_4", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_4", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_4", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0004;
				break;
			case 3:
				if (mode == 0)
					safe_burst ("start_even_8", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_8", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_8", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0008;
				break;
			case 4:
				if (mode == 0)
					safe_burst ("start_even_10", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_10", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_10", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0010;
				break;
			case 5:
				if (mode == 0)
					safe_burst ("start_even_20", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_20", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_20", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0020;
				break;
			case 6:
				if (mode == 0)
					safe_burst ("start_even_40", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_40", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_40", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0040;
				break;
			case 7:
				if (mode == 0)
					safe_burst ("start_even_80", PATTERN_BURST_TIME_OUT);
				else if (mode == 1)
					safe_burst ("start_odd_80", PATTERN_BURST_TIME_OUT);
				else
					safe_burst ("start_both_80", PATTERN_BURST_TIME_OUT);
				limit_low = 0x0080;
				break;
			default:
				break;
			}
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if ((accumulated_fail_latch == FALSE) || (num_fails == 0)) {
				test_failed = true;
				Dlog_OFF (FALSE);
				sprintf (buff, "ACC. LATCH %d, NUM. FAILURES %d", accumulated_fail_latch, num_fails);
				tester->DLog (AUTONUM, "  DPC Multiplex Test FAILED", buff);
				continue;
			} // if accumulated_fail_latch
			if (mode == 0)
				sprintf (slot_num_buff, "EVEN Pins DPC in SLOT %d", slot);
			else if (mode == 1)
				sprintf (slot_num_buff, "ODD Pins DPC in SLOT %d", slot);
			else
				sprintf (slot_num_buff, "ALL Pins DPC in SLOT %d", slot);
			if (!tester->DLog (AUTONUM, "  DPC Multiplex_Test", failed_channels[0], limit_low, limit_low, U_HEX16, slot_num_buff)) {
				test_failed = true;
				Dlog_OFF (FALSE);
				tester->DLog (AUTONUM, "  DPC Multiplex_Test", failed_channels[0], limit_low, limit_low, U_HEX16, slot_num_buff);
			}
			ddp->ClearAFR(ALLPINS);
		}
	}
	Dlog_OFF (TRUE);
	// Test GetCompHigh and GetCompLow
	ddp->ClearRelays ();
	ddp->SetRef (ODD,  DDP_VIL,2.0, CAL_DC_FLAG);	// driver low level
	ddp->SetRef (ODD,  DDP_VIH, 4.0, CAL_DC_FLAG);	// driver high level
	ddp->SetRef (ODD, DDP_VOL, 1.0, CAL_DC_FLAG);	// comparator low level
	ddp->SetRef (ODD, DDP_VOH, 2.0, CAL_DC_FLAG);	// comparator high level
	ddp->SetUserPinControl (ODD, DDP_DRIVER_ON);
	ddp->SetUserPinControl (ODD, DDP_DATA_HIGH);
	ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_OFF);
	WaitmSec (10);
	sprintf (slot_num_buff, "GetCompHigh HIGH in SLOT %d, ",slot);
	ddp->GetCompHigh ("Inputs",&limit_high);
	if (!tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_high, 0x00FF, 0x00FF, U_HEX16, slot_num_buff)) {
		test_failed = true;
		Dlog_OFF (FALSE);
		tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_high, 0x00FF, 0x00FF, U_HEX16, slot_num_buff);
	}
	sprintf (slot_num_buff, "GetCompLow LOW in SLOT %d, ",slot);
	ddp->GetCompLow ("Inputs",&limit_low);
	if (!tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_low, 0x0000, 0x0000, U_HEX16, slot_num_buff)) {
		test_failed = true;
		Dlog_OFF (FALSE);
		tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_low, 0x0000, 0x0000, U_HEX16, slot_num_buff);
	}
	ddp->SetRef (ODD,  DDP_VIL,1.0, CAL_DC_FLAG);	// driver low level
	ddp->SetRef (ODD,  DDP_VIH, 5.0, CAL_DC_FLAG);	// driver high level
	ddp->SetRef (ODD, DDP_VOL, 5.0, CAL_DC_FLAG);	// comparator low level
	ddp->SetRef (ODD, DDP_VOH, 7.0, CAL_DC_FLAG);	// comparator high level
	ddp->SetUserPinControl (ODD, DDP_DRIVER_ON);
	ddp->SetUserPinControl (ODD, DDP_DATA_LOW);
	WaitmSec (10);
	ddp->GetCompHigh ("Inputs",&limit_high);
	sprintf (slot_num_buff, "GetCompHigh LOW in SLOT %d, ",slot);
	if (!tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_high, 0x0000, 0x0000, U_HEX16, slot_num_buff)) {
		test_failed = true;
		Dlog_OFF (FALSE);
		tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_high, 0x0000, 0x0000, U_HEX16, slot_num_buff);
	}
	ddp->GetCompLow ("Inputs",&limit_low);
	sprintf (slot_num_buff, "GetCompLow HIGH Test in SLOT %d, ",slot);
	if (!tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_low, 0x00FF, 0x00FF, U_HEX16, slot_num_buff)) {
		test_failed = true;
		Dlog_OFF (FALSE);
		tester->DLog(AUTONUM, "  DPC Multiplex_Test", limit_low, 0x00FF, 0x00FF, U_HEX16, slot_num_buff);
	}
	ddp->SetRef (INPUTS,  DDP_VIL, 0.0, CAL_DC_FLAG);	// driver low level
	ddp->SetRef (INPUTS,  DDP_VIH, 4.0, CAL_DC_FLAG);	// driver high level
	ddp->SetRef (OUTPUTS, DDP_VOL, 1.0, CAL_DC_FLAG);	// comparator low level was 1.5
	ddp->SetRef (OUTPUTS, DDP_VOH, 3.0, CAL_DC_FLAG);	// comparator high level
	// SyncBusMasterEnable Test
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_1);			// Make Sure we Start At DISABLE State);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_2);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_3);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_4);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_5);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_6);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_7);
	ddp->SyncBusMasterDisable (SYNCBUS_LINE_8);
	read_sync_bus = GETREG (dpc, slot, DPC_SYNC_ENABLE);
	sprintf (slot_num_buff, "SynBusMasterEnable Test in SLOT %d, ",slot);
	if (read_sync_bus != 0x0000)
		sprintf (buff, "FAILED Initial Set Up Slot %d", slot);
	else
		sprintf (buff, "PASSED Initial Set Up Slot %d", slot);
	Dlog_OFF (FALSE);
	tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", read_sync_bus, 0x0000, 0x0000, U_HEX16, buff);
	Dlog_OFF (TRUE);
	SETREG (dpc, slot, DPC_SYNC_SELECT_0, 0x0000);
	SETREG (dpc, slot, DPC_SYNC_SELECT_1, 0x0000);
	SETREG (dpc, slot, DPC_SYNC_SELECT_2, 0x0000);
	SETREG (dpc, slot, DPC_SYNC_SELECT_3, 0x0000);
	read_sync_bus = 0;
	Dlog_OFF (TRUE);
	for (i = 0; i < 16; i++) {
		sprintf (trig_name, "%d", i+1);
		sprintf (clock_name, "%d", i+1);
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_1, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_0);
		if ((i+1)%2 == 0) {			// Even Channels
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", (read_sync_bus & 0x000F), (i-1), (i-1), U_HEX16, "Line 1")) {
				status = FALSE;
				sprintf (buff, "FAILED Line 1, read 0x%x", (read_sync_bus & 0x000F));
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x00F0) >> 4), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 1, read 0x%x", (read_sync_bus & 0x000F) >> 4);
				break;
			}
		}
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_2, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_0);
		if ((i+1)%2 == 0) {
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x0F00) >> 8), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 2, read 0x%x", (read_sync_bus & 0x000F) >> 8);
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0xF000) >> 12), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 2, read 0x%x", (read_sync_bus & 0x000F) >> 12);
				break;
			}
		}
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_3, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_1);
		if ((i+1)%2 == 0) {
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", (read_sync_bus & 0x000F), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 3, read 0x%x", (read_sync_bus & 0x000F));
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x00F0) >> 4), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 3, read 0x%x", (read_sync_bus & 0x000F) >> 4);
				break;
			}
		}
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_4, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_1);
		if ((i+1)%2 == 0) {
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x0F00) >> 8), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 4, read 0x%x", (read_sync_bus & 0x000F) >> 8);
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0xF000) >> 12), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 4, read 0x%x", (read_sync_bus & 0x000F) >> 12);
				break;
			}
		}
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_5, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_2);
		if ((i+1)%2 == 0) {
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", (read_sync_bus & 0x000F), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 5, read 0x%x", (read_sync_bus & 0x000F));
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x00F0) >> 4), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 5, read 0x%x", (read_sync_bus & 0x000F) >> 4);
				break;
			}
		}
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_6, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_2);
		if ((i+1)%2 == 0) {
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x0F00) >> 8), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 6, read 0x%x", (read_sync_bus & 0x000F) >> 8);
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0xF000) >> 12), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 6, read 0x%x", (read_sync_bus & 0x000F) >> 12);
				break;
			}
		}
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_7, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_3);
		if ((i+1)%2 == 0) {
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", (read_sync_bus & 0x000F), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 7, read 0x%x", (read_sync_bus & 0x000F));
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x00F0) >> 4), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 7, read 0x%x", (read_sync_bus & 0x000F) >> 4);
				break;
			}
		}
		ddp->SyncBusMasterEnable (SYNCBUS_LINE_8, DDP_CHANNEL, trig_name, clock_name);
		read_sync_bus = GETREG (dpc, slot, DPC_SYNC_SELECT_3);
		if ((i+1)%2 == 0) {
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0x0F00) >> 8), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 8, read 0x%x", (read_sync_bus & 0x000F)  >> 8);
				break;
			}
			if (!tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", ((read_sync_bus & 0xF000) >> 12), (i-1), (i-1), U_HEX16)) {
				status = FALSE;
				sprintf (buff, "FAILED Line 8, read 0x%x", (read_sync_bus & 0x000F) >> 12);
				break;
			}
		}
		SETREG (dpc, slot, DPC_SYNC_SELECT_0, 0x0000);
		SETREG (dpc, slot, DPC_SYNC_SELECT_1, 0x0000);
		SETREG (dpc, slot, DPC_SYNC_SELECT_2, 0x0000);
		SETREG (dpc, slot, DPC_SYNC_SELECT_3, 0x0000);
		read_sync_bus = 0;
	}
	Dlog_OFF (FALSE);
	if (!status) {
		tester->SetFailed ();
		test_failed = true;
		tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", buff);
	}
	else
		tester->DLog (AUTONUM, "  DPC SyncBusMasterEnable Test", "PASSED");
	// M.R. 10-30
	// Clean up
	DPCMultiplextestCleanUp (slot);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Multiplex Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		tester->DLog(dlogNumber, "DPC Multiplex Test", "FAILED");
	} // if test_failed
	else {
		sprintf (buff,"...DPC Multiplex Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		tester->DLog(dlogNumber, "DPC Multiplex Test", "PASSED");
	} // else test_failed

	return !test_failed;
} // DPCMultiplextest


void multiplex_setup (int slot)
{
 char				buff[128];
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
		sprintf(buff, GetFilePath(MUXED_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM );
		ddp->PatternCurrent( buff);

	// Initialize the DDsystem
		dd_init();
		ddp->C0Clock (TSET1, 16);				// Set C0 = 16 mclk periods
		ddp->T0Clock (TSET1, 1);				// Set T0 = 16 mclk periods
// M.R. 10-30
		ddp->C0Clock (TSET2, 16);				// Set C0 = 16 mclk periods
		ddp->T0Clock (TSET2, 1);				// Set T0 = 16 mclk periods
// M.R. 10-30
		ddp->Format (OUTPUTS, DDP_NRZ); 		// set NRZ format

	// 1/MCLK_FREQ = T0/T0Divisor, T0 = 16 ticks, T0/2 = 8 ticks
	// Set up timing system.  Drive beginning at N+1 and compare in N+1

		// Drive Enable Window: 	start = 16 mclk's, width = 5 mclk's; stop = 21 mclk's
			ddp->Delays (ODD, TSET1, DDP_HIZ,		(1/MCLK_FREQ)*16, (1/MCLK_FREQ)*21,CAL_AC_FLAG);
		// Drive Data Window:		start = 16 mclk, width = 5 mclk's; stop = 21 mclk's
			ddp->Delays (ODD, TSET1, DDP_DRIVE, (1/MCLK_FREQ)*16, (1/MCLK_FREQ)*21,CAL_AC_FLAG);
		// Compare Window: start = 18 mclk's, width = 1 mclk; stop = 19 mclk's
			ddp->Delays (ODD, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*18, (1/MCLK_FREQ)*19,CAL_AC_FLAG);

// M.R. 10-30
	// Drive Enable Window:   start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
	// OR start = t_start + T0/2 and stop = t_stop + T0/2, i.e. 21 = 8 + 13 ticks etc.
	ddp->Delays (EVEN, TSET1, DDP_HIZ,	 (1/MCLK_FREQ)*13, (1/MCLK_FREQ)*18,CAL_AC_FLAG);
	// Drive Data Window:	start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
	ddp->Delays (EVEN, TSET1, DDP_DRIVE,	 (1/MCLK_FREQ)*13, (1/MCLK_FREQ)*18,CAL_AC_FLAG);
	// Compare Window: start = 23 mclk's, width = 1 mclk; stop = 24 mclk's
	ddp->Delays (EVEN, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*15, (1/MCLK_FREQ)*16,CAL_AC_FLAG);
// M.R. 10-30
		// Drive Enable Window:   start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
//			ddp->Delays (EVEN, TSET1, DDP_HIZ,	 (1/MCLK_FREQ)*21, (1/MCLK_FREQ)*26,CAL_AC_FLAG);
		// Drive Data Window:	start = 21 mclk's, width = 5 mclk's; stop = 26 mclk's
//			ddp->Delays (EVEN, TSET1, DDP_DRIVE,	 (1/MCLK_FREQ)*21, (1/MCLK_FREQ)*26,CAL_AC_FLAG);
		// Compare Window: start = 23 mclk's, width = 1 mclk; stop = 24 mclk's
//			ddp->Delays (EVEN, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*23, (1/MCLK_FREQ)*24,CAL_AC_FLAG);

		// Drive Enable Window:   start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
			ddp->Delays (ODD, TSET2, DDP_HIZ,	 (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,CAL_AC_FLAG);
		// Drive Data Window:	start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
			ddp->Delays (ODD, TSET2, DDP_DRIVE, (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,CAL_AC_FLAG);
		// Compare Window: start = 3 mclk's, width = 1 mclk; stop = 4 mclk's
			ddp->Delays (ODD, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*3, (1/MCLK_FREQ)*4,CAL_AC_FLAG);
// M.R. 10-30
	// Drive Enable Window:   start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
	ddp->Delays (EVEN, TSET2, DDP_HIZ,	 (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
	// Drive Data Window:	start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
	ddp->Delays (EVEN, TSET2, DDP_DRIVE, (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
	// Compare Window: start = 8 mclk's, width = 1 mclk; stop = 9 mclk's
	ddp->Delays (EVEN, TSET2, DDP_COMPARE, 0.0, ((1/MCLK_FREQ)*1),CAL_AC_FLAG);
// M.R. 10-30
		// Drive Enable Window:   start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
//			ddp->Delays (EVEN, TSET2, DDP_HIZ,	 (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,CAL_AC_FLAG);
		// Drive Data Window:	start = 12 mclk's, width = 1 mclk; stop = 13 mclk's
//			ddp->Delays (EVEN, TSET2, DDP_DRIVE,	 (1/MCLK_FREQ)*12, (1/MCLK_FREQ)*13,CAL_AC_FLAG);
		// Compare Window: start = 8 mclk's, width = 1 mclk; stop = 9 mclk's
//			ddp->Delays (EVEN, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*8, (1/MCLK_FREQ)*9,CAL_AC_FLAG);

		// Enable multiplex mode on all channels
//			 for (channel = 0; channel <= 15; channel++) {
//				reg_read = GETPINREG ( dpc, slot, channel, DPC_CHAN_CONTROL );
//				SETPINREG ( dpc, slot, channel, DPC_CHAN_CONTROL, (reg_read | 0x40));
//			} // for channel
	return;
} // multiplex_setup

void DPCMultiplextestCleanUp ( int slot )
{
 char			buff[128];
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
		sprintf(buff, GetFilePath(MUXED_PATTERN_NAME));
		ddp->PatternUnLoad (buff);
	return;
} // DPCMultiplextestCleanUp