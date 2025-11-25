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
// | Software Module Name  :	DPCSynctest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the connection path from any channels 
// |				high comparator to all 8 SyncBus Clock and Trigger lines independently.
// |
// |				The test is performed as a 2 step process by connecting the 
// |				appropriate channels comparator output to each of the 8 SyncBus 
// |				lines independently.
// |				The verification is performed simply by reading the SyncBus lines 
// |				statically.
// |
// |					1) Verify all channels high comparator output can be 
// |					   connected to each of the 8 SyncBus "Clock" lines independently.
// |					2) Verify all channels high comparator output can be 
// |					   connected to each of the 8 SyncBus "Trigger" lines independently.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

CCV_STATE DPCSynctest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Sync Bus Clock");

 bool	sync_line_failed		= false;
 char	buff[128],
		test_name_buff[128];
 char	drive_clock_channel_string[32] = "1";
 char	drive_trigger_channel_string[32] = "1";

 unsigned short read_sync_bus,
				read_sync_bus_clock,
				expect_read_sync_clock,
				read_sync_bus_trigger,
				expect_read_sync_trigger;
 BOOL           testPassed  = TRUE;
 CCV_STATE      test_status = CCV_PASSED;
 int 			drive_clock_channel,
				check_clock_channel,
				drive_trigger_channel,
				check_trigger_channel,
				select_clock_channel,
				check_data,
				sync_bus_line,
				check_sync_bus_line,
				LOW = 0,
				HIGH = 1,
                offset = 0,
				number_errors = 0;
 double 		pin_vil,
				pin_vih,
				pin_vol,
				pin_voh;
 DDP_PIN_VALUE	data_value_to_test,
				data_value_init;

	// Load the pattern file
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternLoad (patPath,DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);
		
	// init the DD System

		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_1);
		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_2);
		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_3);
		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_4);
		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_5);
		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_6);
		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_7);
		sba->SyncBusMasterDisable(slot, SYNCBUS_LINE_8);
		tester->WaitmSec(2);
		dd_init();

		pin_vil = 0.0;
		pin_vih = 4.0;
		pin_vol = 1.0;
		pin_voh = 3.0;

		ddp->SetRef (INPUTS, DDP_VIL, pin_vil);
		ddp->SetRef (INPUTS, DDP_VIH, pin_vih);
		ddp->SetRef (OUTPUTS, DDP_VOL, pin_vol);
		ddp->SetRef (OUTPUTS, DDP_VOH, pin_voh);
		ddp->SetPatternPinControl (INPUTS, DDP_DATA_LOW);
		ddp->SetPatternPinControl (INPUTS, DDP_LOAD_OFF);
		ddp->SetPatternPinControl (INPUTS, DDP_DRIVER_ON);
		tester->WaitmSec(2);

	// Sync bus clock multiplexer test
        sprintf (test_name_buff, "DPC Sync Bus Clock Multiplexer Test");

		for (check_sync_bus_line = 0; check_sync_bus_line <= 7; check_sync_bus_line++) {
			sync_bus_line = 1;

			for (check_data = LOW; check_data <= HIGH; check_data++) {
				if (check_data == LOW) {
					data_value_to_test = DDP_DATA_LOW;
					data_value_init   = DDP_DATA_HIGH;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_HIGH);
				} // if check_data
				else {
					data_value_to_test = DDP_DATA_HIGH;
					data_value_init    = DDP_DATA_LOW;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_LOW);
				} // else check_data
                offset = abs(DPCCK_AUTONUM) * (1 + (check_sync_bus_line * 2 + check_data) * 16);

				for (drive_clock_channel = 0; drive_clock_channel <= 15; drive_clock_channel++) {
					sprintf(drive_clock_channel_string, "%d", drive_clock_channel+1);
					ddp->SetPatternPinControl (drive_clock_channel_string, data_value_to_test);
					for (check_clock_channel = 0; check_clock_channel <= 15; check_clock_channel++) {
						// Enable the Sync Bus Line
							SETREG (dpc, slot, DPC_SYNC_ENABLE, (sync_bus_line << check_sync_bus_line)); // was 0x1
						// Set the Polarity Positive
							SETREG (dpc, slot, DPC_SYNC_POLAR, 0x0);
						// Select the Sync Bus Clock Line
							SETREG (dpc, slot, DPC_SYNC_SELECT_0, (check_clock_channel | (check_clock_channel << 8)));
							SETREG (dpc, slot, DPC_SYNC_SELECT_1, (check_clock_channel | (check_clock_channel << 8)));
							SETREG (dpc, slot, DPC_SYNC_SELECT_2, (check_clock_channel | (check_clock_channel << 8)));
							SETREG (dpc, slot, DPC_SYNC_SELECT_3, (check_clock_channel | (check_clock_channel << 8)));

						read_sync_bus = GETREG (dpc, slot, DPC_SYNC_READ);
						read_sync_bus_clock = (read_sync_bus >> check_sync_bus_line) & 0x1;
						if (check_clock_channel == drive_clock_channel) {
							expect_read_sync_clock = check_data;
						} // if check_clock_channel
						else {
							expect_read_sync_clock = (!check_data & 0x1);
						} // else check_clock_channel

						if (read_sync_bus_clock != expect_read_sync_clock) { 
                            // log only in case of failure, to avoid excessive datalogging
						    sprintf (buff,"For Channel %d with drive data %d connected to line %d", check_clock_channel + 1, check_data, check_sync_bus_line + 1);
							testPassed &= tester->DLog( (check_clock_channel == 0) ? offset : DPCCK_AUTONUM, test_name_buff, read_sync_bus_clock, expect_read_sync_clock, expect_read_sync_clock, U_HEX16, buff, slot, drive_clock_channel + 1);
							sync_line_failed = true;
							number_errors++;
						}
					} // for check_clock_channel
					ddp->SetPatternPinControl (drive_clock_channel_string, data_value_init);
				} // for clock
			} // for check_data

			if (sync_line_failed) {
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
					tester->DLogFailMessage(slot,0,DPCCK_AUTONUM, test_name_buff, "ABORTED");
					break;
				} // if tester
			} // if sync_line_failed
			sync_line_failed = false;

		} // for check_sync_bus_line

		testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, testPassed, TRUE, TRUE, U_BOOL, "Result", slot, 0);

	if ( !testPassed)
	{
		test_status = CCV_FAILED;
	}

    tester->DLogTestTitle("dpc_ck: Sync Bus Trigger");

	// Sync bus trigger multiplexer test
		ddp->SetPatternPinControl (INPUTS, DDP_DATA_LOW);
		ddp->SetPatternPinControl (INPUTS, DDP_LOAD_OFF);
		ddp->SetPatternPinControl (INPUTS, DDP_DRIVER_ON);

		testPassed = TRUE;
		number_errors = 0;
        sprintf (test_name_buff, "DPC Sync Bus Trigger Multiplexer Test");

		for (check_sync_bus_line = 0; check_sync_bus_line <= 7; check_sync_bus_line++) {
			sync_bus_line = 1;

			for (check_data = LOW; check_data <= HIGH; check_data++) {
				if (check_data == LOW) {
					data_value_to_test = DDP_DATA_LOW;
					data_value_init    = DDP_DATA_HIGH;
					ddp->SetPatternPinControl (INPUTS, data_value_init);
				} // if check_data
				else {
					data_value_to_test = DDP_DATA_HIGH;
					data_value_init    = DDP_DATA_LOW;
					ddp->SetPatternPinControl (INPUTS, data_value_init);
				} // else check_data
                offset = abs(DPCCK_AUTONUM) * (1 + (check_sync_bus_line * 2 + check_data) * 16);

				for (drive_trigger_channel = 0; drive_trigger_channel <= 15; drive_trigger_channel++) {
					sprintf(drive_trigger_channel_string, "%d", drive_trigger_channel+1);	// make it one based for API
					ddp->SetPatternPinControl (drive_trigger_channel_string, data_value_to_test);
					for (check_trigger_channel = 0; check_trigger_channel <= 15; check_trigger_channel++) {
						// Enable the Sync Bus Line
							SETREG (dpc, slot, DPC_SYNC_ENABLE, 0xFF);// (sync_bus_line << check_sync_bus_line)); // was 0x1
						// Set the Polarity Positive
							SETREG (dpc, slot, DPC_SYNC_POLAR, 0x0);
							select_clock_channel = (drive_trigger_channel + 1 ) & 0xF;
						// Select the Sync Bus trigger channel to check and select the next channels clock.
							SETREG (dpc, slot, DPC_SYNC_SELECT_0, (select_clock_channel | (check_trigger_channel << 4) | (select_clock_channel << 8) | (check_trigger_channel << 12)));
							SETREG (dpc, slot, DPC_SYNC_SELECT_1, (select_clock_channel | (check_trigger_channel << 4) | (select_clock_channel << 8) | (check_trigger_channel << 12)));
							SETREG (dpc, slot, DPC_SYNC_SELECT_2, (select_clock_channel | (check_trigger_channel << 4) | (select_clock_channel << 8) | (check_trigger_channel << 12)));
							SETREG (dpc, slot, DPC_SYNC_SELECT_3, (select_clock_channel | (check_trigger_channel << 4) | (select_clock_channel << 8) | (check_trigger_channel << 12)));

						// Strobe the trigger with the clock
							sprintf(drive_clock_channel_string, "%d", (select_clock_channel+1)); // make it one based for API
							ddp->SetPatternPinControl (drive_clock_channel_string, DDP_DATA_LOW);
							ddp->SetPatternPinControl (drive_clock_channel_string, DDP_DATA_HIGH);
							ddp->SetPatternPinControl (drive_clock_channel_string, DDP_DATA_LOW);

						read_sync_bus = GETREG (dpc, slot, DPC_SYNC_READ);
						read_sync_bus_trigger = (read_sync_bus >> (check_sync_bus_line+8)) & 0x1;
						if (check_trigger_channel == drive_trigger_channel) {
							expect_read_sync_trigger = check_data;
						} // if check_trigger_channel
						else {
							expect_read_sync_trigger = !check_data;
						} // else check_trigger_channel

                        int offset2 = (check_trigger_channel == 0) ? offset : DPCCK_AUTONUM;
						if (check_trigger_channel != select_clock_channel) {
                            if (read_sync_bus_trigger != expect_read_sync_trigger) { 
                                // log only in case of failure, to avoid excessive datalogging
						        sprintf (buff,"For Channel %d with drive data %d connected to line %d", check_trigger_channel + 1, check_data, check_sync_bus_line + 1);
								testPassed &= tester->DLog(offset2, test_name_buff, read_sync_bus_trigger, expect_read_sync_trigger, expect_read_sync_trigger, U_HEX16, buff, slot, drive_trigger_channel + 1);
                                sync_line_failed = true;
                                number_errors++;
                            }
						} // if check_trigger_channel
					} // for check_trigger_channel
					ddp->SetPatternPinControl (INPUTS, data_value_init);
				} // for trigger
			} // for check_data

			if (sync_line_failed) {
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
					tester->DLogFailMessage(slot,0,DPCCK_AUTONUM, test_name_buff, "ABORTED");
					break;
				} // if tester
			} // if sync_line_failed
			sync_line_failed = false;

		} // for check_sync_bus_line

		testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, testPassed, TRUE, TRUE, U_BOOL, "Result", slot, 0);

		if ( !testPassed)
		{
			test_status = CCV_FAILED;
		}

	// Clean up 
		// Disable the Sync Bus Line
			SETREG (dpc, slot, DPC_SYNC_ENABLE, 0x00);
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp->ClearUserPinControl (INPUTS);
		patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_1, SBA_SS_CPU);
		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_2, SBA_SS_CPU);
		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_3, SBA_SS_CPU);
		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_4, SBA_SS_CPU);
		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_5, SBA_SS_CPU);
		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_6, SBA_SS_CPU);
		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_7, SBA_SS_CPU);
		sba->SyncBusMasterEnable(slot, SYNCBUS_LINE_8, SBA_SS_CPU);
	
    tester->DLogFlush(); // Flush buffer before it overflow shared memory buffer of 500k.

	return test_status;
} // DPCSynctest


