// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCDrivershapetest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_waveshape_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module measures the rise, fall times, positive, and negative pulse width 
// |				for all drivers
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 30-Oct-2001    DL,B
// | 02-Jan-2001	DL.B ported from standalone test  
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
	void TMU_Waveshape_Measurements (int channel_to_test, dpc_measurements test_type, double * dblMeas, int tmu_num_samples);

int DPCDrivershapetest(int slot, int dlog_Test_Number)
{
  BOOL			test_failed = false,
				int_test_failed = false;
  char			test_name_buff[128],
				slot_num_buff[128],
				buff[128],
				swing_voltage[128];
  int			dlogNumber,
				channel_to_test,
				swing,
				tmu_num_samples;
  double		dblNPW_Error_Limit,
				rise_hi_limit,
				rise_lo_limit,
				fall_hi_limit,
				fall_lo_limit,
				pulse_width_limit,
				pulse_width_max,
				rise_time,
				fall_time,
				pos_pulse_width,
				neg_pulse_width,
				dblMeasured_value,
				dblNPW_Error,
				edge_dly;
  all_waveshapes	gWaveShapes[16];
  dpc_measurements	test_type;

	sprintf (buff,"DPC Driver Waveshape Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_DRIVER_SHAPE_TEST)) {
		sprintf (buff,"...DPC Driver Waveshape Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		dlogNumber = dlog_Test_Number;
		sprintf (test_name_buff, "DPC Driver Waveshape Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the format_pattern_test micro-code
		sprintf(buff, GetFilePath(DPC_WAVESHAPE_PATTERN_TEST_NAME));
		ddp->PatternLoad (buff);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();
		ddp->SetUserPinControl (ALLPINS, DDP_LOAD_OFF);
		ddp->Format (ALLPINS, DDP_RZ);

	// Rise/Fall Time Test
		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Driver Rise/Fall Time Test ...");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			ShowTraceMessage (test_name_buff, MESSAGE_TYPE_INFO);
			tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

			tmu_num_samples = (tester->GetModeVarInt (TMU_NUM_SAMPLES));

		// Since the TMU is not calibrated prior to running the checker, find out what the TMU 
		// thinks the rise and fall times are when the dual comparator thresholds are set to the 
		// same voltage.  Store the results in the array and dlog just for fun.

			for (swing = three_volt; swing <= five_volt; swing++) {
				switch (swing)
				{
				case one_volt:
					ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
					ddp->SetRef (ALLPINS, DDP_VIH, 1.0, true);	// driver high level
					ddp->SetRef (ALLPINS, DDP_VOL, 0.2, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 0.2, true);	// comparator high level
					sprintf (swing_voltage, "1 volt");
					break;
				case three_volt:
					ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
					ddp->SetRef (ALLPINS, DDP_VIH, 3.0, true);	// driver high level
					ddp->SetRef (ALLPINS, DDP_VOL, 0.3, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 0.3, true);	// comparator high level
					sprintf (swing_voltage, "3 volts");
					break;
				case five_volt:
					ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
					ddp->SetRef (ALLPINS, DDP_VIH, 5.0, true);	// driver high level
					ddp->SetRef (ALLPINS, DDP_VOL, 0.5, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 0.5, true);	// comparator high level
					sprintf (swing_voltage, "5 volts");
					break;
				default:
					ddp->SetRef (ALLPINS, DDP_VOL, 0.2, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 0.2, true);	// comparator high level
					sprintf (swing_voltage, "1 volt");
					break;
				} // switch

			// Rise Time uncalibrated measurement
				for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
					test_type = RISE_TIME;
					TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
					gWaveShapes[channel_to_test].RiseTime[swing] = dblMeasured_value;
					sprintf (test_name_buff, "    Rise Time Measured Cal on Channel %d w/ %s swing",channel_to_test, swing_voltage);
					if (!tester->DLog (AUTONUM, test_name_buff, gWaveShapes[channel_to_test].RiseTime[swing], UN_CAL_RISE_LO_LIMIT, UN_CAL_RISE_HI_LIMIT, U_ns, slot_num_buff))
						int_test_failed = true;
					ddp-> ForceIdle();
				} // for channel_to_test

			// Fall Time uncalibrated measurement
				for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
					test_type = FALL_TIME;
					TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
					sprintf (test_name_buff, "    Fall Time Measured Cal on Channel %d w/ %s swing",channel_to_test, swing_voltage);
					gWaveShapes[channel_to_test].FallTime[swing] = dblMeasured_value;
					if (!tester->DLog (AUTONUM, test_name_buff, gWaveShapes[channel_to_test].FallTime[swing], UN_CAL_FALL_LO_LIMIT, UN_CAL_FALL_HI_LIMIT, U_ns, slot_num_buff))
						int_test_failed = true;
					ddp-> ForceIdle();
				} // for channel_to_test
			} // for swing

			// Now make the measurement again with the dual comparators set to 10% and 90%, 
			// subtract the original measurements, and BAM, you have the results.
				for (swing = three_volt; swing <= five_volt; swing++) {
					switch (swing)
					{
					case one_volt:
						ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
						ddp->SetRef (ALLPINS, DDP_VIH, 1.0, true);	// driver high level
						ddp->SetRef (ALLPINS, DDP_VOL, 0.2, true);	// comparator low level, was 0.2
						ddp->SetRef (ALLPINS, DDP_VOH, 0.3, true);	// comparator high level,was 0.9
						rise_hi_limit = RISE_HI_LIMIT_1;
						rise_lo_limit = RISE_LO_LIMIT_1;
						fall_hi_limit = FALL_HI_LIMIT_1;
						fall_lo_limit = FALL_LO_LIMIT_1;
						sprintf (swing_voltage, "1 volts");
						break;
					case three_volt:
						ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
						ddp->SetRef (ALLPINS, DDP_VIH, 3.0, true);	// driver high level
						ddp->SetRef (ALLPINS, DDP_VOL, 0.3, true);	// comparator low level, was 0.3
						ddp->SetRef (ALLPINS, DDP_VOH, 1.1, true);	// comparator high level, was 2.7
						rise_hi_limit = RISE_HI_LIMIT_3;
						rise_lo_limit = RISE_LO_LIMIT_3;
						fall_hi_limit = FALL_HI_LIMIT_3;
						fall_lo_limit = FALL_LO_LIMIT_3;
						sprintf (swing_voltage, "3 volts");
						break;
					case five_volt:
						ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
						ddp->SetRef (ALLPINS, DDP_VIH, 5.0, true);	// driver high level
						ddp->SetRef (ALLPINS, DDP_VOL, 0.5, true);	// comparator low level, was 0.5
						ddp->SetRef (ALLPINS, DDP_VOH, 2.0, true);	// comparator high level, was 4.5
						rise_hi_limit = RISE_HI_LIMIT_5;
						rise_lo_limit = RISE_LO_LIMIT_5;
						fall_hi_limit = FALL_HI_LIMIT_5;
						fall_lo_limit = FALL_LO_LIMIT_5;
						sprintf (swing_voltage, "5 volts");
						break;
					default:
						ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
						ddp->SetRef (ALLPINS, DDP_VIH, 1.0, true);	// driver high level
						ddp->SetRef (ALLPINS, DDP_VOL, 0.1, true);	// comparator low level
						ddp->SetRef (ALLPINS, DDP_VOH, 0.4, true);	// comparator high level
						rise_hi_limit = RISE_HI_LIMIT_1;
						rise_lo_limit = RISE_LO_LIMIT_1;
						fall_hi_limit = FALL_HI_LIMIT_1;
						fall_lo_limit = FALL_LO_LIMIT_1;
						sprintf (swing_voltage, "1 volt");
						break;
					} // switch

				// Adjust limits based on factory mode testing
					if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
						rise_hi_limit *= (1-FACTORY_MODE_CORRECTION);
						rise_lo_limit *= (1+FACTORY_MODE_CORRECTION);
						fall_hi_limit *= (1-FACTORY_MODE_CORRECTION);
						fall_lo_limit *= (1+FACTORY_MODE_CORRECTION);
					} // if GetModeVarBool

				// Rise Time Test
					test_type = RISE_TIME;
					for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
						TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
						rise_time = dblMeasured_value - gWaveShapes[channel_to_test].RiseTime[swing];
						sprintf (test_name_buff, "    Rise Time Test on Channel %d w/ %s swing",channel_to_test, swing_voltage);
						if (!tester->DLog (AUTONUM, test_name_buff, rise_time, rise_lo_limit, rise_hi_limit, U_ns, slot_num_buff))
							int_test_failed = true;
						ddp-> ForceIdle();
					} // for channel_to_test

				// Fall Time Test
					test_type = FALL_TIME;
					for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
						TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
						fall_time = dblMeasured_value - gWaveShapes[channel_to_test].FallTime[swing];
						sprintf (test_name_buff, "    Fall Time Test on Channel %d w/ %s swing",channel_to_test, swing_voltage);
						if (!tester->DLog (AUTONUM, test_name_buff, fall_time, fall_lo_limit, fall_hi_limit, U_ns, slot_num_buff))
							int_test_failed = true;
						ddp-> ForceIdle();
					} // for channel_to_test
			} // for swing

			if (int_test_failed) {
				test_failed = true;
				tester->SetFailed();
				sprintf (buff,"  ...DPC Driver Rise/Fall Time Test in SLOT %d FAILED", slot);
				ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
				sprintf (test_name_buff, "  ...DPC Driver Rise/Fall Time Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
			} // if test_failed
			else {
				sprintf (buff,"  ...DPC Driver Rise/Fall Time Test in SLOT %d PASSED", slot);
				ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
				sprintf (test_name_buff, "  ...DPC Driver Rise/Fall Time Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
			} // else test_failed

	// Pulse Width Test
		// Since the TMU is not calibrated prior to running the checker, find out what the TMU 
		// thinks the positive and negative pulse widths are when the dual comparator thresholds are set to the 
		// same voltage.  Store the results in the array and dlog just for fun.
			int_test_failed = false;
			dlogNumber += 200;
		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Driver Pulse Width Test ...");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			ShowTraceMessage (test_name_buff, MESSAGE_TYPE_INFO);
			tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

		for (swing = one_volt; swing <= five_volt; swing++) {
			switch (swing)
			{
			case one_volt:
				ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
				ddp->SetRef (ALLPINS, DDP_VIH, 1.0, true);	// driver high level
				ddp->SetRef (ALLPINS, DDP_VOL, 0.2, true);	// comparator low level was 0.5
				ddp->SetRef (ALLPINS, DDP_VOH, 0.9, true);	// comparator high level was 0.5
				sprintf (swing_voltage, "1 volt");
				pulse_width_limit = PULSE_WIDTH_LIMIT_1;
				break;
			case three_volt:
				ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
				ddp->SetRef (ALLPINS, DDP_VIH, 3.0, true);	// driver high level
				ddp->SetRef (ALLPINS, DDP_VOL, 0.3, true);	// comparator low level was 1.5
				ddp->SetRef (ALLPINS, DDP_VOH, 2.7, true);	// comparator high level was 1.5
				sprintf (swing_voltage, "3 volts");
				pulse_width_limit = PULSE_WIDTH_LIMIT_3;
				break;
			case five_volt:
				ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
				ddp->SetRef (ALLPINS, DDP_VIH, 5.0, true);	// driver high level
				ddp->SetRef (ALLPINS, DDP_VOL, 0.5, true);	// comparator low level was 2.5
				ddp->SetRef (ALLPINS, DDP_VOH, 4.5, true);	// comparator high level was 2.5
				sprintf (swing_voltage, "5 volts");
				pulse_width_limit = PULSE_WIDTH_LIMIT_5;
				break;
			default:
				ddp->SetRef (ALLPINS, DDP_VOL, 0.2, true);	// comparator low level was 0.5
				ddp->SetRef (ALLPINS, DDP_VOH, 0.9, true);	// comparator high level was 0.5
				sprintf (swing_voltage, "1 volt");
				pulse_width_limit = PULSE_WIDTH_LIMIT_1;
				break;
			} // switch

		// Positive pulse width uncalibrated measurement
			test_type = POS_PULSE_WIDTH;
			ddp->Format (ALLPINS, DDP_RZ);
			edge_dly = pulse_width_limit;
			ddp->Delays( ALLPINS, "Tset1", DDP_DRIVE, 0.0*1e-9, edge_dly, false );
			for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
				TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
				gWaveShapes[channel_to_test].PosNarrowPulseWidth[swing] = dblMeasured_value - pulse_width_limit;
				sprintf (test_name_buff, "    Pos Pulse Width Measured Cal on Channel %d w/ %s swing",channel_to_test, swing_voltage);
				if (!tester->DLog (AUTONUM, test_name_buff, gWaveShapes[channel_to_test].PosNarrowPulseWidth[swing], UN_CAL_POS_WIDTH_LO_LIMIT, UN_CAL_POS_WIDTH_HI_LIMIT, U_ns, slot_num_buff))
					int_test_failed = true;
				ddp-> ForceIdle();
			} // for channel_to_test

		// Negative pulse width uncalibrated measurement
			test_type = NEG_PULSE_WIDTH;
			ddp->Format (ALLPINS, DDP_RZC);
			edge_dly = pulse_width_limit;
			ddp->Delays( ALLPINS, "Tset1", DDP_DRIVE, 0.0*1e-9, edge_dly, false );
			for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
				TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
				gWaveShapes[channel_to_test].NegNarrowPulseWidth[swing] = dblMeasured_value - pulse_width_limit;
				sprintf (test_name_buff, "    Neg Pulse Width Measured Cal on Channel %d w/ %s swing",channel_to_test, swing_voltage);
				if (!tester->DLog (AUTONUM, test_name_buff, gWaveShapes[channel_to_test].NegNarrowPulseWidth[swing], UN_CAL_NEG_WIDTH_LO_LIMIT, UN_CAL_NEG_WIDTH_HI_LIMIT, U_ns, slot_num_buff))
					int_test_failed = true;
				ddp-> ForceIdle();
			} // for channel_to_test
		} // for swing

		// Now make the measurement again with the dual comparators set to 50%, 
		// subtract the original measurements, and BAM, you have the results.
			for (swing = one_volt; swing <= five_volt; swing++) {
				switch (swing)
				{
				case one_volt:
					ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
					ddp->SetRef (ALLPINS, DDP_VIH, 1.0, true);	// driver high level
					ddp->SetRef (ALLPINS, DDP_VOL, 0.2, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 0.9, true);	// comparator high level
					pulse_width_limit  = PULSE_WIDTH_LIMIT_1;
					dblNPW_Error_Limit = NPW_ERROR_LIMIT;
					sprintf (swing_voltage, "1 volt");
					break;
				case three_volt:
					ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
					ddp->SetRef (ALLPINS, DDP_VIH, 3.0, true);	// driver high level
					ddp->SetRef (ALLPINS, DDP_VOL, 0.3, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 2.7, true);	// comparator high level
					pulse_width_limit  = PULSE_WIDTH_LIMIT_3;
					dblNPW_Error_Limit = NPW_ERROR_LIMIT;
					sprintf (swing_voltage, "3 volts");
					break;
				case five_volt:
					ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
					ddp->SetRef (ALLPINS, DDP_VIH, 5.0, true);	// driver high level
					ddp->SetRef (ALLPINS, DDP_VOL, 0.5, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 4.5, true);	// comparator high level
					pulse_width_limit  = PULSE_WIDTH_LIMIT_5;
					dblNPW_Error_Limit = NPW_ERROR_LIMIT;
					sprintf (swing_voltage, "5 volts");
					break;
				default:
					ddp->SetRef (ALLPINS, DDP_VOL, 0.2, true);	// comparator low level
					ddp->SetRef (ALLPINS, DDP_VOH, 0.9, true);	// comparator high level
					pulse_width_limit  = PULSE_WIDTH_LIMIT_1;
					dblNPW_Error_Limit = NPW_ERROR_LIMIT;
					sprintf (swing_voltage, "1 volt");
					break;
				} // switch

				// Adjust limits based on factory mode testing
					if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
						pulse_width_limit  *= (1-FACTORY_MODE_CORRECTION);
						dblNPW_Error_Limit *= (1-FACTORY_MODE_CORRECTION);
					} // if GetModeVarBool

				// Positive Pulse Width Test
					test_type = POS_PULSE_WIDTH;
					pulse_width_max = pulse_width_limit;
					ddp->Format (ALLPINS, DDP_RZ);
					for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
						sprintf (test_name_buff, "    Pos Pulse Width Test on Channel %d w/ %s swing",channel_to_test, swing_voltage);
						for( edge_dly = pulse_width_limit; edge_dly > (1.0*1e-9); edge_dly -= (0.200*1e-9) ) {
							ddp->Delays( ALLPINS, "Tset1", DDP_DRIVE, 0.0*1e-9, edge_dly, false );
							TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
							pos_pulse_width = (dblMeasured_value - gWaveShapes[channel_to_test].PosNarrowPulseWidth[swing]);
							dblNPW_Error = fabs(edge_dly - pos_pulse_width);
							if (dblNPW_Error > dblNPW_Error_Limit) {
								ddp->ForceIdle();
								break;
							} // if dblNPW_Error
							ddp-> ForceIdle();
						} // for edge_dly
						pos_pulse_width = edge_dly + 0.200*1e-9;
						if (!tester->DLog (AUTONUM, test_name_buff, pos_pulse_width, 0, pulse_width_max, U_ns, slot_num_buff))
							int_test_failed = true;
					} // for channel_to_test

				// Negative Narrow Pulse Width Test
					test_type = NEG_PULSE_WIDTH;
					pulse_width_max = pulse_width_limit;
					ddp->Format (ALLPINS, DDP_RZC);
					for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
						sprintf (test_name_buff, "    Neg Pulse Width Test on Channel %d w/ %s swing",channel_to_test, swing_voltage);
						for( edge_dly = pulse_width_limit; edge_dly > (1.0*1e-9); edge_dly -= (0.200*1e-9) ) {
							ddp->Delays( ALLPINS, "Tset1", DDP_DRIVE, 0.0 * 1e-9, edge_dly, false );
							TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
							neg_pulse_width = (dblMeasured_value - gWaveShapes[channel_to_test].NegNarrowPulseWidth[swing]);
							dblNPW_Error = fabs(edge_dly - neg_pulse_width);
							if (dblNPW_Error > dblNPW_Error_Limit) {
								ddp->ForceIdle();
								break;
							} // if dblNPW_Error
							ddp-> ForceIdle();
						} // for edge_dly
						neg_pulse_width = edge_dly + 0.200*1e-9;
						if (!tester->DLog (AUTONUM, test_name_buff, neg_pulse_width, 0, pulse_width_max, U_ns, slot_num_buff))
							int_test_failed = true;
					} // for channel_to_test
			} // for swing

		if (int_test_failed) {
			test_failed = true;
			tester->SetFailed();
			sprintf (buff,"  ...DPC Driver Pulse Width Test in SLOT %d FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
			sprintf (test_name_buff, "  ...DPC Driver Pulse Width Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
		} // if test_failed
		else {
			sprintf (buff,"  ...DPC Driver Pulse Width Test in SLOT %d PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
			sprintf (test_name_buff, "  ...DPC Driver Pulse Width Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
		} // else test_failed

	// Clean up
		ddp->ClearRelays();
		ddp->ForceIdle();

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Driver Waveshape Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		sprintf (test_name_buff, "DPC Driver Waveshape Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlog_Test_Number, test_name_buff, slot_num_buff);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Driver Waveshape Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		sprintf (test_name_buff, "DPC Driver Waveshape Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlog_Test_Number, test_name_buff, slot_num_buff);
	} // else test_failed

	return !test_failed;
} // DPCDrivershapetest


void TMU_Waveshape_Measurements (int channel_to_test, dpc_measurements test_type, double * dblMeas, int tmu_num_samples)
{

  char		strChannel1[128];
  int		loop_num;
  double	result;

	sprintf(strChannel1,"%u",channel_to_test+1);

	switch (test_type)
	{
		case POS_PULSE_WIDTH:
			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_RISING,
						   DDP_TMU_FALLING, DDP_TMU_COMP_LOW, DDP_TMU_COMP_HIGH,
						   0.0, 150e-9, false);
			*dblMeas = 0;
			for (loop_num = 0; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= loop_num;
			break;
		case NEG_PULSE_WIDTH:
			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_FALLING,
						   DDP_TMU_RISING, DDP_TMU_COMP_HIGH, DDP_TMU_COMP_LOW,
						   0.0, 100e-9, false);
			*dblMeas = 0;
			for (loop_num = 0; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= loop_num;
			break;
		case RISE_TIME: 
			ddp->TMURising (DDP_TMU_PROG_ARM, strChannel1, 10e-9, false);
			*dblMeas = 0;
			for (loop_num = 0; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= loop_num;
			break;
		case FALL_TIME:
			ddp->TMUFalling( DDP_TMU_PROG_ARM, strChannel1, 10e-9, false);
			*dblMeas = 0;
			for (loop_num = 0; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= loop_num;
			break;
		default:
			break;
	} // switch intStatus

	return;
} // TMU_Waveshape_Measurements
