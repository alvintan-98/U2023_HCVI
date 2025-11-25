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
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

CCV_STATE DPCTMUtest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: TMU Bus Arm");

 char			buff[128];
 char			test_name_buff[128];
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
 BOOL           sub_test_passed = TRUE;
 BOOL           testPassed      = TRUE;
 int			arm_channel,
				check_arm_channel,
				start_channel,
				check_start_channel,
				stop_channel,
				check_stop_channel,
				check_data,
				check_comparator,
                offset = 0,
                offset2 = 0;
 int			LOW = 0,
				HIGH = 1;
 double 		pin_vil,
				pin_vih,
				pin_vol,
				pin_voh;
 DDP_PIN_VALUE	data_value_to_test,
				data_value_init;
 DDP_TMU_COMP	pick_tmu_comp;

	// Load the pattern file
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);
		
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
		tester->WaitmSec(2);

	// High and Low comparator test on ARM multiplexer
        sprintf (test_name_buff, "DPC TMU Arm Multiplexer Test");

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
                offset = abs(DPCCK_AUTONUM) * (1 + (check_comparator * 2 + check_data) * 16);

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

                        offset2 = (check_arm_channel == 0) ? offset : DPCCK_AUTONUM;
                        if (read_tmu_bus_arm != expect_read_tmu_arm)
                        {
						    sprintf (buff,"For Channel %d with comparator %d and data %d", check_arm_channel + 1, check_comparator, check_data);
                            sub_test_passed &= tester->DLog(offset2, test_name_buff, read_tmu_bus_arm, expect_read_tmu_arm, expect_read_tmu_arm, U_HEX16, buff, slot, arm_channel + 1);
                        }
					} // for check_arm_channel
					ddp->SetPatternPinControl (channel_arm, data_value_init);
				} // for arm
			} // for check_data
		} // for check_comparator

		testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, sub_test_passed, TRUE, TRUE, U_BOOL, "Result", slot, 0);

	// High and LOW comparator test on START multiplexer
        tester->DLogTestTitle("dpc_ck: TMU Bus Start");
		sub_test_passed = TRUE;
        sprintf (test_name_buff, "DPC TMU Start Multiplexer Test");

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
                offset = abs(DPCCK_AUTONUM) * (1 + (check_comparator * 2 + check_data) * 16);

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

                        offset2 = (check_start_channel == 0) ? offset : DPCCK_AUTONUM;
                        if (read_tmu_bus_start != expect_read_tmu_start)
                        {
						    sprintf (buff,"For Channel %d with comparator %d and data %d", check_start_channel + 1, check_comparator, check_data);
                            sub_test_passed &= tester->DLog(offset2, test_name_buff, read_tmu_bus_start, expect_read_tmu_start, expect_read_tmu_start, U_HEX16, buff, slot, start_channel + 1);
                        }
					} // for check_start_channel
					ddp->SetPatternPinControl (channel_start, data_value_init);
				} // for start
			} // for check_data
		} // for check_comparator

		testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, sub_test_passed, TRUE, TRUE, U_BOOL, "Result", slot, 0);

	// High and LOW comparator test on STOP multiplexer
        tester->DLogTestTitle("dpc_ck: TMU Bus Stop");
		sub_test_passed = TRUE;
        sprintf (test_name_buff, "DPC TMU Stop Multiplexer Test");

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
                offset = abs(DPCCK_AUTONUM) * (1 + (check_comparator * 2 + check_data) * 16);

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

                        offset2 = (check_stop_channel == 0) ? offset : DPCCK_AUTONUM;
                        if (read_tmu_bus_stop != expect_read_tmu_stop)
                        {
						    sprintf (buff,"For Channel %d with comparator %d and data %d", check_stop_channel + 1, check_comparator, check_data);
                            sub_test_passed &= tester->DLog(offset2, test_name_buff, read_tmu_bus_stop, expect_read_tmu_stop, expect_read_tmu_stop, U_HEX16, buff, slot, stop_channel + 1);
                        }
					} // for check_stop_channel
					ddp->SetPatternPinControl (channel_stop, data_value_init);
				} // for stop
			} // for check_data
		} // for check_comparator

		testPassed &= tester->DLog(DPCCK_AUTONUM, test_name_buff, sub_test_passed, TRUE, TRUE, U_BOOL, "Result", slot, 0);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp->ClearUserPinControl (INPUTS);
		patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);
	
    tester->DLogFlush(); // Flush buffer before it overflow shared memory buffer of 500k.

	return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPCTMUtest

