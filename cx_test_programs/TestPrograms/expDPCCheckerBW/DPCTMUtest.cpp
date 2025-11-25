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
// | Software Module Name  :	DPCTMUtest.cpp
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
// |				high and low comparator to the TMU Bus lines, Arm, Stop, and Stop.
// |
// |				The test is performed as a 3 step process by connecting the 
// |				appropriate channels high or low comparator output to the TMU Bus.  
// |				The verification is performed simply by reading the TMU Bus lines 
// |				statically.
// |
// |					1) Verify all channels high and low comparator outputs can be 
// |					   connected to the TMU Bus line "Arm"
// |					2) Verify all channels high and low comparator outputs can be 
// |					   connected to the TMU Bus line "Start"
// |					3) Verify all channels high and low comparator outputs can be 
// |					   connected to the TMU Bus line "Stop"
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

int DPCTMUtest (int slot, int dlogNumber)
{

 bool			test_failed 			= false;
 bool			sub_test_failed 		= false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 char			channel_arm[32]			= "1";
 char			channel_arm_check[32]	= "1";
 char			channel_start[32]		= "1";
 char			channel_start_check[32]	= "1";
 char			channel_stop[32] 		= "1";
 char			channel_stop_check[32]	= "1";

 unsigned short read_tmu_enable,
				read_tmu_bus,
				read_tmu_bus_arm,
				expect_read_tmu_arm,
				read_tmu_bus_start,
				expect_read_tmu_start,
				read_tmu_bus_stop,
				expect_read_tmu_stop;
 int			arm_channel,
				check_arm_channel,
				start_channel,
				check_start_channel,
				stop_channel,
				check_stop_channel,
				check_data,
				check_comparator;
 int			HIGH_COMP_TRUE = 0x1,
				HIGH_COMP_FALSE = 0x0,
				LOW_COMP_TRUE = 0x1,
				LOW_COMP_FALSE = 0x0,
				LOW = 0,
				HIGH = 1;
 double 		pin_vil,
				pin_vih,
				pin_vol,
				pin_voh;
 DDP_PIN_VALUE	data_value_to_test,
				data_value_init;
 DDP_TMU_COMP	pick_tmu_comp;


	sprintf (buff, "DPC TMU Bus Test ...");
	ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_TMU_BUS_TEST)) {
		sprintf (buff,"...DPC TMU Bus Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC TMU Bus Test");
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

	// High and Low comparator test on ARM multiplexer
		sprintf (buff, "  DPC TMU Arm Multiplexer Test ...");
		ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

		for (check_comparator = LOW; check_comparator <= HIGH; check_comparator++) {
			pick_tmu_comp = DDP_TMU_COMP_HIGH;
			if (check_comparator == LOW)
				pick_tmu_comp = DDP_TMU_COMP_LOW;
			for (check_data = LOW; check_data <= HIGH; check_data++) {
				if (check_data == LOW) {
					data_value_to_test = DDP_DATA_LOW;
					data_value_init   = DDP_DATA_HIGH;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_HIGH);
				} // if check_data
				else {
					data_value_to_test = DDP_DATA_HIGH;
					data_value_init   = DDP_DATA_LOW;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_LOW);
				} // else check_data

				for (arm_channel = 0; arm_channel <= 15; arm_channel++) {
					sprintf(channel_arm, "%d", arm_channel+1);
					ddp->SetPatternPinControl (channel_arm, data_value_to_test);
					for (check_arm_channel = 0; check_arm_channel <= 15; check_arm_channel++) {
						sprintf(channel_arm_check, "%d", check_arm_channel+1);
						ddp->TMUArmChannel ( channel_arm_check, DDP_TMU_RISING, pick_tmu_comp);
						read_tmu_enable = GETREG (dpc, slot, DPC_TMU_ENABLE);
						SETREG (dpc, slot, DPC_TMU_ENABLE, read_tmu_enable | 0x8); // enable tmu bus read
						read_tmu_bus = GETREG (dpc, slot, DPC_TMU_READ);
						read_tmu_bus_arm = read_tmu_bus & 0x1;
						if (check_arm_channel == arm_channel) {
							expect_read_tmu_arm = check_data;
							if (check_comparator == LOW)
								expect_read_tmu_arm = (!check_data & 0x1);
						} // if check_arm_channel
						else {
							expect_read_tmu_arm = (!check_data & 0x1);
							if (check_comparator == LOW)
								expect_read_tmu_arm = check_data;
						} // else check_arm_channel
						if (read_tmu_bus_arm != expect_read_tmu_arm) { 
							test_failed = true;
							sub_test_failed = true;
							sprintf (buff,"    TMU ARM Bus on Channel %d FAILED", arm_channel);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
							sprintf (buff,"      ARM bus for channel %d Expected 0x%.1X Read 0x%.1X",check_arm_channel, expect_read_tmu_arm, read_tmu_bus_arm);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
						} // if read_tmu_bus_arm
					} // for check_arm_channel
					ddp->SetPatternPinControl (channel_arm, data_value_init);
				} // for arm
			} // for check_data
		} // for check_comparator

		if (sub_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ...DPC TMU Arm Multiplexer Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"  ...DPC TMU Arm Multiplexer Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC TMU Arm Multiplexer Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// High and LOW comparator test on START multiplexer
		sub_test_failed = false;
		sprintf (buff, "  DPC TMU Start Multiplexer Test ...");
		ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

		for (check_comparator = LOW; check_comparator <= HIGH; check_comparator++) {
			pick_tmu_comp = DDP_TMU_COMP_HIGH;
			if (check_comparator == LOW)
				pick_tmu_comp = DDP_TMU_COMP_LOW;
			for (check_data = LOW; check_data <= HIGH; check_data++) {
				if (check_data == LOW) {
					data_value_to_test = DDP_DATA_LOW;
					data_value_init   = DDP_DATA_HIGH;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_HIGH);
				} // if check_data
				else {
					data_value_to_test = DDP_DATA_HIGH;
					data_value_init   = DDP_DATA_LOW;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_LOW);
				} // else check_data

				for (start_channel = 0; start_channel <= 15; start_channel++) {
					sprintf(channel_start, "%d", start_channel+1);
					ddp->SetPatternPinControl (channel_start, data_value_to_test);
					for (check_start_channel = 0; check_start_channel <= 15; check_start_channel++) {
						sprintf(channel_start_check, "%d", check_start_channel+1);
						ddp->TMUDelay (DDP_TMU_CHANNEL_ARM, channel_start_check, DDP_TMU_RISING, channel_start_check, DDP_TMU_RISING, pick_tmu_comp, pick_tmu_comp, 300e-9, 300e-9);
						read_tmu_enable = GETREG (dpc, slot, DPC_TMU_ENABLE);
						SETREG (dpc, slot, DPC_TMU_ENABLE, read_tmu_enable | 0x8); // enable tmu bus read
						read_tmu_bus = GETREG (dpc, slot, DPC_TMU_READ);
						read_tmu_bus_start = (read_tmu_bus & 0x2) >> 1;
						if (check_start_channel == start_channel) {
							expect_read_tmu_start = check_data;
							if (check_comparator == LOW)
								expect_read_tmu_start = (!check_data & 0x1);
						} // if check_start_channel
						else {
							expect_read_tmu_start = (!check_data & 0x1);
							if (check_comparator == LOW)
								expect_read_tmu_start = check_data;
						} // else check_start_channel
						if (read_tmu_bus_start != expect_read_tmu_start) { 
							test_failed = true;
							sub_test_failed = true;
							sprintf (buff,"    TMU Start Bus on Channel %d FAILED", start_channel);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
							sprintf (buff,"      Start bus for channel %d Expected 0x%.1X Read 0x%.1X",check_start_channel, expect_read_tmu_start, read_tmu_bus_start);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
						} // if read_tmu_bus_start
					} // for check_start_channel
					ddp->SetPatternPinControl (channel_start, data_value_init);
				} // for start
			} // for check_data
		} // for check_comparator

		if (sub_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ...DPC TMU Start Multiplexer Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"  ...DPC TMU Start Multiplexer Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC TMU Start Multiplexer Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);


	// High and LOW comparator test on STOP multiplexer
		sub_test_failed = false;
		sprintf (buff, "  DPC TMU Stop Multiplexer Test ...");
		ShowTraceMessage(buff,MESSAGE_TYPE_INFO);

		for (check_comparator = LOW; check_comparator <= HIGH; check_comparator++) {
			pick_tmu_comp = DDP_TMU_COMP_HIGH;
			if (check_comparator == LOW)
				pick_tmu_comp = DDP_TMU_COMP_LOW;
			for (check_data = LOW; check_data <= HIGH; check_data++) {
				if (check_data == LOW) {
					data_value_to_test = DDP_DATA_LOW;
					data_value_init   = DDP_DATA_HIGH;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_HIGH);
				} // if check_data
				else {
					data_value_to_test = DDP_DATA_HIGH;
					data_value_init   = DDP_DATA_LOW;
					ddp->SetPatternPinControl (INPUTS, DDP_DATA_LOW);
				} // else check_data

				for (stop_channel = 0; stop_channel <= 15; stop_channel++) {
					sprintf(channel_stop, "%d", stop_channel+1);
					ddp->SetPatternPinControl (channel_stop, data_value_to_test);
					for (check_stop_channel = 0; check_stop_channel <= 15; check_stop_channel++) {
						sprintf(channel_stop_check, "%d", check_stop_channel+1);
						ddp->TMUDelay (DDP_TMU_CHANNEL_ARM, channel_stop_check, DDP_TMU_RISING, channel_stop_check, DDP_TMU_RISING, pick_tmu_comp, pick_tmu_comp, 300e-9, 300e-9);
						read_tmu_enable = GETREG (dpc, slot, DPC_TMU_ENABLE);
						SETREG (dpc, slot, DPC_TMU_ENABLE, read_tmu_enable | 0x8); // enable tmu bus read
						read_tmu_bus = GETREG (dpc, slot, DPC_TMU_READ);
						read_tmu_bus_stop = (read_tmu_bus & 0x4) >> 2;

						if (check_stop_channel == stop_channel) {
							expect_read_tmu_stop = check_data;
							if (check_comparator == LOW)
								expect_read_tmu_stop = (!check_data & 0x1);
						} // if check_stop_channel
						else {
							expect_read_tmu_stop = (!check_data & 0x1);
							if (check_comparator == LOW)
								expect_read_tmu_stop = check_data;
						} // else check_stop_channel
						if (read_tmu_bus_stop != expect_read_tmu_stop) { 
							test_failed = true;
							sub_test_failed = true;
							sprintf (buff,"    TMU Stop Bus on Channel %d FAILED", stop_channel);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
							sprintf (buff,"      Stop bus for channel %d Expected 0x%.1X Read 0x%.1X",check_stop_channel, expect_read_tmu_stop, read_tmu_bus_stop);
							ShowTraceMessage (buff,MESSAGE_TYPE_DEBUG);
						} // if read_tmu_bus_stop
					} // for check_stop_channel
					ddp->SetPatternPinControl (channel_stop, data_value_init);
				} // for stop
			} // for check_data
		} // for check_comparator

		if (sub_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ...DPC TMU Stop Multiplexer Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"  ...DPC TMU Stop Multiplexer Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC TMU Stop Multiplexer Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp->ClearUserPinControl (INPUTS);
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);
	
	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC TMU Bus Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC TMU Bus Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC TMU Bus Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCTMUtest

