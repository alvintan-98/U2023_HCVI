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

bool pmu_verify (double measured_current[], double expected_current, double guardband_current, double measured_voltage[], double expected_voltage, double guardband_voltage);

int DPCPMUtest (int slot, int dlogNumber)
{
 bool				test_failed 	= false;
 bool				sub_test_failed = false;
 char				buff[128],
					test_name_buff[128],
					slot_num_buff[32];
 int				current_range;
 double 			pmu_measured_volts[1],
					pmu_measured_current[1],
					ovi_measured_current[1],
					ovi_measured_volts[1],
					pmu_force_current_value,
					pmu_force_voltage_value,
					ovi_current_clamp,
					ovi_force_volts,
					ovi_force_current_value;
 VI_RANGES 		    ovi_range;
 DDP_PMU_I_RANGE	pmu_range;

 double				guardband_current = 15, // 15%
					guardband_voltage = 15; // 15%

	sprintf (buff,"DPC PMU Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_PMU_TEST)) {
		sprintf (buff,"...DPC PMU Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC PMU Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the burst_compare_pattern_test micro-code
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent( buff);

    // Init Ovi
        ovi->BoardInit (2);

	// init the DD System
		dd_init();

	// load the hram with F's and trigger it	
		hram_init (slot,40);

	// Init some stuff
		ddp->ClearRelays(); 
		ovi->SetVoltage (2, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA );	// ovi force 0V
		ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 				// pmu force 0uA

	// Connect the PMU and OVI channel 1 to the cal bus
		ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
		ovi->SetRelays (2, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);

	// PMU force current measure voltage test
		sprintf (buff,"  DPC PMU Force Current, Measure Voltage Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

		for (current_range = 0; current_range <= 3; current_range++) {
			switch (current_range) 
			{
				case 0:
					pmu_range = DDP_I_RANGE_10UA;
					pmu_force_current_value = 5*1e-6;

					ovi_range = OVI_RANGE_50UA;
					ovi_current_clamp = 50*1e-6;
					break;
				case 1:
					pmu_range = DDP_I_RANGE_100UA;
					pmu_force_current_value = 100*1e-6;

					ovi_range = OVI_RANGE_500UA;
					ovi_current_clamp = 500*1e-6;
					break;
				case 2:
					pmu_range = DDP_I_RANGE_1MA;
					pmu_force_current_value = 0.5*1e-3;

					ovi_range = OVI_RANGE_5MA;
					ovi_current_clamp = 5*1e-3;
					break;
				case 3:
					pmu_range = DDP_I_RANGE_40MA;
					pmu_force_current_value = 20*1e-3;

					ovi_range = OVI_RANGE_50MA;
					ovi_current_clamp = 50*1e-3;
					
					break;
				} // switch current_range
			ovi_force_volts = 5.0;
			ovi->SetVoltage (2, 1, ovi_force_volts, ovi_current_clamp, -ovi_current_clamp, ovi_range );
			ddp->PMUSetMeasureV (OUTPUTS, pmu_range, pmu_force_current_value);	// PMU force current
			ovi->GateOn(2, 1);
			WaitmSec(10);													// Wait for PMU to settle
			ovi->MeasureCurrent (2, 1, ovi_measured_current, 1, 1); 			// OVI measure current
			ddp->PMUMeasure ("1", pmu_measured_volts);							// PMU Measure volts
			ovi->GateOff(2,1);
			if (pmu_verify (ovi_measured_current, pmu_force_current_value, guardband_current, pmu_measured_volts, ovi_force_volts, guardband_voltage)) {
				sub_test_failed = true;
				test_failed = true;
				sprintf (buff,"    DPC PMU Force Current, Measure Voltage on Current Range = %d FAILED", current_range);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"      PMU Force Current = %.6fA OVI Measured Current = %.6fA Guardband = +/-%.1f%%", pmu_force_current_value, -1*(ovi_measured_current[0]), guardband_current);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"      OVI Force Voltage = %.3fV PMU Measured Voltage = %.3fV Guardband = +/-%.1f%%", ovi_force_volts, pmu_measured_volts[0], guardband_voltage);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if pmu_verify

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC PMU Force Current, Measuring Current Test on Current Range = %d", current_range);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, -ovi_measured_current[0], (pmu_force_current_value - pmu_force_current_value*guardband_current*0.01), (pmu_force_current_value + pmu_force_current_value*guardband_current*0.01), U_mA, slot_num_buff);
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC PMU Force Current, Measuring Voltage Test on Current Range = %d", current_range);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, pmu_measured_volts[0], (ovi_force_volts - ovi_force_volts*guardband_voltage*0.01), (ovi_force_volts + ovi_force_volts*guardband_voltage*0.01), U_V, slot_num_buff);
		} // for current_range

		// clean up
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0*1e-6);		 // pmu force 0uA
			ovi->SetVoltage (2, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); // ovi force 0V

		if (sub_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ...DPC PMU Force Current, Measure Voltage Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if test_failed
		else {
			sprintf (buff,"  ...DPC PMU Force Current, Measure Voltage Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC PMU Force Current, Measure Voltage Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// PMU force voltage measure current test
		sprintf (buff,"  DPC PMU Force Voltage, Measure Current Test ...");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		
		sub_test_failed = false;
		for (current_range = 0; current_range <= 3; current_range++) {
			switch (current_range) 
			{
				case 0:
					pmu_range = DDP_I_RANGE_10UA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_5UA;
					ovi_current_clamp = 5*1e-6;
					ovi_force_current_value = 5*1e-6;
					break;
				case 1:
					pmu_range = DDP_I_RANGE_100UA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_500UA;
					ovi_current_clamp = 500*1e-6;
					ovi_force_current_value = 100*1e-6;
					break;
				case 2:
					pmu_range = DDP_I_RANGE_1MA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_5MA;
					ovi_current_clamp = 5*1e-3;
					ovi_force_current_value = 0.5*1e-3;
					break;
				case 3:
					pmu_range = DDP_I_RANGE_40MA;
					pmu_force_voltage_value = 5.0;

					ovi_range = OVI_RANGE_50MA;
					ovi_current_clamp = 50*1e-3;
					ovi_force_current_value = 20*1e-3;
					break;
				} // switch current_range

				ddp->PMUSetMeasureI (OUTPUTS, pmu_range, pmu_force_voltage_value);		// pmu force voltage
				ovi->SetCurrent (2, 1, ovi_force_current_value, 7.0, -7.0, ovi_range);	// ovi force current
				ovi->GateOn(2, 1);
				WaitmSec(10);															// Wait for PMU to settle
				ovi->MeasureVoltage (2, 1, ovi_measured_volts, 1, 1);
				ddp->PMUMeasure ("1", pmu_measured_current);
				ovi->GateOff(2,1);

				if (pmu_verify (pmu_measured_current, ovi_force_current_value, guardband_current, ovi_measured_volts, pmu_force_voltage_value, guardband_voltage)) {
					sub_test_failed = true;
					test_failed = true;
					sprintf (buff,"    DPC PMU Force Voltage, Measure Current on Current Range = %d FAILED", current_range);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					sprintf (buff,"      PMU Force Voltage = %.3fV OVI Measured Voltage = %.3fV Guardband = +/-%.1f%%", pmu_force_voltage_value, ovi_measured_volts[0], guardband_voltage);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
					sprintf (buff,"      OVI Force Current = %.6fA PMU Measured Current = %.6fA Guardband = +/-%.1f%%", ovi_force_current_value, -1*(pmu_measured_current[0]), guardband_current);
					ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				} // if pmu_verify

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC PMU Force Voltage, Measuring Voltage Test on Current Range = %d", current_range);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, ovi_measured_volts[0], (pmu_force_voltage_value - pmu_force_voltage_value*guardband_voltage*0.01), (pmu_force_voltage_value + pmu_force_voltage_value*guardband_voltage*0.01), U_V, slot_num_buff);
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC PMU Force Voltage, Measuring Current Test on Current Range = %d", current_range);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, -pmu_measured_current[0], (ovi_force_current_value - ovi_force_current_value*guardband_current*0.01), (ovi_force_current_value + ovi_force_current_value*guardband_current*0.01), U_mA, slot_num_buff);
			} // for current_range

		// clean up
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0*1e-6);		 // pmu force 0uA
			ovi->SetVoltage (2, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); // ovi force 0V

		if (sub_test_failed) {
			tester->SetFailed();
			sprintf (buff,"  ...DPC PMU Force Voltage, Measure Current Test FAILED");
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if test_failed
		else {
			sprintf (buff,"  ...DPC PMU Force Voltage, Measure Current Test PASSED");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else test_failed

		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC PMU Force Voltage, Measure Current Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ovi->SetRelays (2, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC PMU Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC PMU Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC PMU Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCPMUtest

// Verify measured values with guardband
bool pmu_verify (double measured_current[], double expected_current, double guardband_current, double measured_voltage[], double expected_voltage, double guardband_voltage)
{
	double		expected_current_low_limit, 
				expected_current_high_limit,
				expected_voltage_low_limit,
				expected_voltage_high_limit,
				current;


	current = -1*(measured_current[0]); // must change the sign since positive current is referenced from the forcing instrument

	expected_current_low_limit	= expected_current - expected_current*guardband_current*0.01;
	expected_current_high_limit = expected_current + expected_current*guardband_current*0.01;
	expected_voltage_low_limit	= expected_voltage - expected_voltage*guardband_voltage*0.01;
	expected_voltage_high_limit = expected_voltage + expected_voltage*guardband_voltage*0.01; 
	
	if (((current <= expected_current_high_limit) & (current >= expected_current_low_limit)) &
		((measured_voltage[0] <= expected_voltage_high_limit) & (measured_voltage[0] >= expected_voltage_low_limit)))
		return false;	// test passed
	else
		return true;	// test failed
} // pmu_verify

/*
	// w/ meter, force 5uA on the ovi, force 5 volts on pmu, measure current with pmu, measure volts with ovi
		// Connect the PMU to the cal bus and ovi to the cal bus
			ddp->ClearRelays(); 
			ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (OUTPUTS, 1, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
			ovi->SetRelays (2, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
			sba->SetBusRelays (0xFEED);
			
		ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_10UA, 7.0);		// force 7V
		ovi->SetCurrent (2, 1, 7*1e-6, 8.0, -8.0, OVI_RANGE_50UA);	// force 7uA
		ovi->GateOn(2, 1);
		WaitmSec(10);											// Wait for PMU to settle
		ovi->MeasureVoltage (2, 1, ovi_measured_volts, 1, 1);
		ddp->PMUMeasure ("1", pmu_measured_current);
		ovi->GateOff(2,1);
		sba->SetBusRelays (0xFFFF);

*/
