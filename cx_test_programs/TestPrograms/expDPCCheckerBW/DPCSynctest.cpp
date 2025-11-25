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


int DPCSynctest (int slot, int dlogNumber)
{

 bool	test_failed 			= false;
 bool	sub_test_failed 		= false;
 bool	sync_line_failed		= false;
 char	buff[128],
		test_name_buff[128],
		slot_num_buff[32];
 char	drive_clock_channel_string[32] = "1";
 char	drive_trigger_channel_string[32] = "1";
 char	select_channel_string[32]= "1";
 char	channel_clock_check[32]	= "1";
 char	channel_trigger_check[32]= "1";

 unsigned short read_sync_bus,
				read_sync_bus_clock,
				expect_read_sync_clock,
				read_sync_bus_trigger,
				expect_read_sync_trigger;
 int			drive_clock_channel,
				check_clock_channel,
				drive_trigger_channel,
				check_trigger_channel,
				select_clock_channel,
				check_data,
				sync_bus_line,
				check_sync_bus_line,
				LOW = 0,
				HIGH = 1,
				number_errors = 0;
 double 		pin_vil,
				pin_vih,
				pin_vol,
				pin_voh;
 DDP_PIN_VALUE	data_value_to_test,
				data_value_init;


	sprintf (buff, "DPC Sync Bus Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_SYNC_BUS_TEST)) {
		sprintf (buff,"...DPC Sync Bus Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Sync Bus Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the pattern file
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff,DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);
		
	// init the DD System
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

	// Sync bus clock multiplexer test
		sprintf (buff, "  DPC Sync Bus Clock Multiplexer Test ...");
		ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

		for (check_sync_bus_line = 0; check_sync_bus_line <= 7; check_sync_bus_line++) {
			sync_bus_line = 1;
			sprintf (buff, "    DPC Sync Bus Clock Line %d Test ...", check_sync_bus_line);
			ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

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
							test_failed = true;
							sub_test_failed = true;
							sync_line_failed = true;
							number_errors++;
							sprintf (buff,"    Sync Bus Clock on Channel %d w/ drive data %d FAILED", drive_clock_channel, check_data);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
							sprintf (buff,"      Sync Bus Clock for Channel %d Expected 0x%.1X Read 0x%.1X",check_clock_channel, expect_read_sync_clock, read_sync_bus_clock);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
						} // if read_tmu_bus_clock
					} // for check_clock_channel
					ddp->SetPatternPinControl (drive_clock_channel_string, data_value_init);
				} // for clock
			} // for check_data

			if (sync_line_failed) {
				tester->SetFailed();
				sprintf (buff, "    ...DPC Sync Bus Clock Line %d FAILED", check_sync_bus_line);
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    Sync Bus Clock Line Verification ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					break;
				} // if tester
			} // if sync_line_failed
			else {
				sprintf (buff, "    ...DPC Sync Bus Clock Line %d PASSED", check_sync_bus_line);
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sync_line_failed
			sync_line_failed = false;

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Sync Bus Clock Line %d", check_sync_bus_line);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // for check_sync_bus_line

		if (sub_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ...DPC Sync Bus Clock Multiplexer Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"  ...DPC Sync Bus Clock Multiplexer Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Sync Bus Clock Multiplexer Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Sync bus trigger multiplexer test
		ddp->SetPatternPinControl (INPUTS, DDP_DATA_LOW);
		ddp->SetPatternPinControl (INPUTS, DDP_LOAD_OFF);
		ddp->SetPatternPinControl (INPUTS, DDP_DRIVER_ON);

		sub_test_failed = false;
		number_errors = 0;
		sprintf (buff, "  DPC Sync Bus Trigger Multiplexer Test ...");
		ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

		for (check_sync_bus_line = 0; check_sync_bus_line <= 7; check_sync_bus_line++) {
			sync_bus_line = 1;
			sprintf (buff, "    DPC Sync Bus Trigger Line %d Test ...", check_sync_bus_line);
			ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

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
						if (check_trigger_channel != select_clock_channel) {
							if (read_sync_bus_trigger != expect_read_sync_trigger) { 
								test_failed = true;
								sub_test_failed = true;
								sync_line_failed = true;
								number_errors++;
								sprintf (buff,"    Sync Bus Trigger on Channel %d w/ drive data %d FAILED", drive_trigger_channel, check_data);
								ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
								sprintf (buff,"      Sync Bus Trigger for Channel %d Expected 0x%.1X Read 0x%.1X",check_trigger_channel, expect_read_sync_trigger, read_sync_bus_trigger);
								ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
							} // if read_tmu_bus_trigger
						} // if check_trigger_channel
					} // for check_trigger_channel
					ddp->SetPatternPinControl (INPUTS, data_value_init);
				} // for trigger
			} // for check_data

			if (sync_line_failed) {
				tester->SetFailed();
				sprintf (buff, "    ...DPC Sync Bus Trigger Line %d FAILED", check_sync_bus_line);
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    Sync Bus Trigger Line Verification ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					break;
				} // if tester
			} // if sync_line_failed
			else {
				sprintf (buff, "    ...DPC Sync Bus Trigger Line %d PASSED", check_sync_bus_line);
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			} // else sync_line_failed
			sync_line_failed = false;

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Sync Bus Trigger Line %d", check_sync_bus_line);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		} // for check_sync_bus_line

		if (sub_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ...DPC Sync Bus Trigger Multiplexer Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"  ...DPC Sync Bus Trigger Multiplexer Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Sync Bus Trigger Multiplexer Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up 
		// Disable the Sync Bus Line
			SETREG (dpc, slot, DPC_SYNC_ENABLE, 0x00);
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp->ClearUserPinControl (INPUTS);
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);
	
	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Sync Bus Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Sync Bus Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name and comment
		sprintf (test_name_buff, "DPC Sync Bus Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCSynctest


