/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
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

bool pin_load_vc_verify (int slot, double vc);
bool pin_load_i_verify (int slot, double expected_current, DDP_PMU_I_RANGE pmu_range, double force_voltage);
bool analog_verify_voltage (double measured[], double expected, double guardband);
bool analog_verify_current (char test_name_buff[], char slot_num_buff[], double measured[], double expected, double guardband);


int DPCPinLoadtest (int slot, int dlogNumber)
{
 bool				test_failed 	= false,
					sub_test_failed = false;
 char				buff[128],
					test_name_buff[128],
					slot_num_buff[32];
 int				vc_volt_mode,
					voltage_mode,
					current_pol;
 double 			vc,
					current,
					force_voltage;
 DDP_PMU_I_RANGE	pmu_range;


	sprintf (buff,"DPC Pin Load Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_PIN_LOAD_TEST)) {
		sprintf (buff,"...DPC Pin Load Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
	   return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Pin Load Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the pattern file
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent( buff);

	// init the DD System
		dd_init();

	// load the hram with F's and trigger it	
		hram_init (slot, 40);

	// Test Commutate Voltage
		sprintf (buff,"  DPC Commutate Voltage Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_LOW);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
		for (vc_volt_mode = 0; vc_volt_mode <= 3; vc_volt_mode++) {
			switch (vc_volt_mode) 
			{
				case 0:
					vc = 0.0;
					break;
				case 1:
					vc = 0.4;
					break;
				case 2:
					vc = 2.4;
					break;
				case 3:
					vc = 6.0;
					break;
				} // switch vc_volt_mode
			ddp->SetRef (OUTPUTS, DDP_VC, vc, CAL_DC_FLAG);

			if (pin_load_vc_verify (slot, vc))
				sub_test_failed = true;
		} // for vc_volt_mode

		// Clean up
			ddp->ClearRelays(); 
			ddp->ClearUserPinControl (OUTPUTS);

		if (sub_test_failed) {
			tester->SetFailed();
			test_failed = true;
			sprintf (buff,"  ...DPC Commutate Voltage Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"  ...DPC Commutate Voltage Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Commutate Voltage Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Test Source and Sink Current
		sprintf (buff,"  DPC Source/Sink Current Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		sub_test_failed = false;

		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_LOW);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);

		ddp->SetRef (OUTPUTS, DDP_IOL, 0.0, CAL_DC_FLAG); //set Iol = 0.0a
		ddp->SetRef (OUTPUTS, DDP_IOH, 0.0, CAL_DC_FLAG); //set Ioh = 0.0a
		ddp->SetRef (OUTPUTS, DDP_VOL, 0.0, CAL_DC_FLAG); //set Vol = 0.0v
		ddp->SetRef (OUTPUTS, DDP_VOH, 4.0, CAL_DC_FLAG); //set Voh = 4.0v
		ddp->SetRef (OUTPUTS, DDP_VC,  2.0, CAL_DC_FLAG); //set Vc	= 2.0v

		// Connect the PMU to the bus
			ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_1MA, 0);					// pmu force 0v
			ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);

		// At low current levels the offset of the load bridge voltage can be as much as 100mV.
		// prior to calibration, this value dwarfs the actual currnet level and may even change the sign.
		// Due to this offset voltage at the load bridge, we are only testing one high current level.
		for (voltage_mode = 0; voltage_mode <= 1; voltage_mode++) {
			switch (voltage_mode) 
			{
				case 0:
					force_voltage = 4.0;
					current_pol = 1;
					break;
				case 1:
					force_voltage = 0.0;
					current_pol = -1;
					break;
			} // switch voltage_mode

			current = 20.0*1e-3;
			pmu_range = DDP_I_RANGE_40MA;

			ddp->SetRef (OUTPUTS, DDP_IOL, current, CAL_DC_FLAG); //set Iol
			ddp->SetRef (OUTPUTS, DDP_IOH, current, CAL_DC_FLAG); //set Ioh

			if (pin_load_i_verify (slot, current_pol*current, pmu_range, force_voltage))
				sub_test_failed = true;
		} // for voltage_mode

		if (sub_test_failed) {
			tester->SetFailed();
			test_failed = true;
			sprintf (buff,"  ...DPC Source/Sink Current Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if sub_test_failed
		else {
			sprintf (buff,"  ...DPC Source/Sink Current Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else sub_test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Source/Sink Current Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp->ClearUserPinControl (OUTPUTS);
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Pin Load Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Pin Load Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Pin Load Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCPinLoadtest


bool pin_load_vc_verify (int slot, double vc)
{
 bool		test_failed 	= false;
 char		channel_name[32] = "0";
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];
 int		i,
			number_errors = 0;
 double 	measured[1],
			expected;
 double 	guardband		= 0.125;		// 125mv
	

	// Connect the PMU
		// Don't hot switch the PMU
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
		ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);

	// begin the measurement process
		for (i=16; i >= 1; i--) {
			// close the driver relay to the bus and make the measurement
				ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
				ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
				WaitmSec(3);
				ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
				WaitmSec(10);											// Wait for PMU to settle
			sprintf(channel_name, "%d", 17-i);
			ddp->PMUMeasure (channel_name, measured);					// remove the first measurement and keep the second
			expected = vc;

			if (analog_verify_voltage (measured, expected, guardband)) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff,"    DPC Pin Load Channel %d w/Vc = %.2fv FAILED", (16-i), vc);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"      Expected = %.2fv Measured = %.2fv Guardband = +/-%.2fv", vc, measured[0], (guardband));
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    DPC Pin Load Test ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					// Disconnect the PMU and don't hot switch it
						ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
						ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
						ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
					break;
				} // if tester
			}	// if analog_verify
			// Don't hot switch the PMU
				ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
				ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
				ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_OPEN);

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Commutate Voltage on Channel %d w/Vc = %.2fv", (16-i), vc);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, measured[0], (expected-guardband), (expected+guardband), U_V, slot_num_buff);
		} // for i
	return test_failed;
} // pin_load_vc_verify


// Verify analog value with guardband
bool analog_verify_voltage (double measured[], double expected, double guardband)
{
	if ((measured[0] <= (expected+guardband)) & (measured[0] >= (expected-guardband)))
		return false;
	else
		return true;
} // analog_verify


bool pin_load_i_verify (int slot, double expected_current, DDP_PMU_I_RANGE pmu_range, double force_voltage)
{
 bool		test_failed 	= false;
 char		channel_name[32] = "0";
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];
 int		i,
			number_errors = 0;
 double 	measured_current[1];
 double 	guardband		= 15.0; // 15.0%


	// begin the measurement process
		for (i=16; i >= 1; i--) {
			// close the driver relay to the bus and make the measurement
				ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
				ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
				WaitmSec(3);
				ddp->PMUSetMeasureI (OUTPUTS, pmu_range, force_voltage);	// force voltage on a channel
				WaitmSec(10);												// Wait for PMU to settle
			sprintf(channel_name, "%d", 17-i);
			ddp->PMUMeasure (channel_name, measured_current);				// remove the first measurement and keep the second
			// create dlog test name and comment
				sprintf (test_name_buff, "  DPC Source/Sink Current on Channel %d w/Force Voltage = %.2fv", (16-i), force_voltage);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			if (analog_verify_current (test_name_buff, slot_num_buff, measured_current, expected_current, guardband)) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff,"    DPC Pin Load Channel %d w/Force Voltage = %.2fv FAILED", (16-i), force_voltage);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"      Expected = %.7fa Measured = %.7fa Guardband = +/-%.2f%%", expected_current, measured_current[0], guardband);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"    DPC Source/Sink Current Test ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					// Discconnect the PMU and don't hot switch it
						ddp->PMUSetMeasureV (OUTPUTS, pmu_range, 0);		// force 0uA on a channel
						ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
						ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
					break;
				} // if tester
			} // if analog_verify
			// Don't hot switch the PMU
				ddp->PMUSetMeasureV (OUTPUTS, pmu_range, 0);		// force 0uA on a channel
				ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
				ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		} // for i
	return test_failed;
} // pin_load_ic_verify

// Verify analog value with guardband
bool analog_verify_current (char test_name_buff[], char slot_num_buff[], double measured[], double expected, double guardband)
{
	double	expected_low_limit,
			expected_high_limit,
			expected_value,
			measured_value,
			dlog_measured_value,
			dlog_low_limit,
			dlog_high_limit;

	expected_value = expected;
	measured_value = measured[0];
	dlog_measured_value = measured[0];
	dlog_low_limit	= expected - expected_value*guardband*0.01;
	dlog_high_limit = expected + expected_value*guardband*0.01;

	if (expected <= 0) {
		expected_value = -1*expected;	// change sign
		measured_value = -1*measured[0];
		dlog_low_limit	= expected + expected*guardband*0.01;
		dlog_high_limit = expected - expected*guardband*0.01;
	} // if expected
	expected_low_limit	= expected_value - expected_value*guardband*0.01;
	expected_high_limit = expected_value + expected_value*guardband*0.01;
	tester->DLog(AUTONUM, test_name_buff, dlog_measured_value, dlog_low_limit, dlog_high_limit, U_mA, slot_num_buff);

	if ((measured_value <= expected_high_limit) & (measured_value >= expected_low_limit))
		return false; // test passed
	else
		return true;  // test failed
} // analog_verify_current

