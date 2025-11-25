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
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	void TMU_Waveshape_Measurements (int channel_to_test, dpc_measurements test_type, double * dblMeas, int tmu_num_samples);

CCV_STATE DPCDrivershapetest(int slot, int dlog_Test_Number) // parameter dlog_Test_Number not used
{
    tester->DLogTestTitle("dpc_ck: Driver Shape");

  char			test_name_buff[128],
				swing_voltage[128];
  BOOL          testPassed      = TRUE;
  int           channel_to_test,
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

        tester->DLogTestMessage(0, "DPC Driver Waveshape Test");

	// Load the format_pattern_test micro-code
		const char *patPath = tester->GetFilePath(DPC_WAVESHAPE_PATTERN_TEST_NAME);
		ddp->PatternLoad (patPath);
		ddp->PatternCurrent(patPath);

	// Init the dynamic digital system
		dd_init();
	// The period and edge delays are programmed as shown below:
	//
	//				   T0							 T0	
	//				   |  |  |	|  |  |  |	|  |  |  | 
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|_________
	// Drive_Data  _______|~~~~~~~~~~~~~~|_____________________
	// Compare_Window ____|~|_________________________________
	//

	// Set up the clocks 
		ddp->C0Clock (TSET1, 5);			  // Set C0 = 5 mclk periods(10nS)
		ddp->T0Clock (TSET1, 2);			  // Set T0 = 2 c0clk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Drive Enable Window:
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 100.0*1e-9, true);
	// Drive Data Window:
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, 10.0*1e-9, 60.0*1e-9, true);
	// Compare Window:
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 10.0*1e-9, 15.0*1e-9, true);

		ddp->SetUserPinControl (ALLPINS, DDP_LOAD_OFF);
		ddp->Format (ALLPINS, DDP_RZ);

	// Rise/Fall Time Test
        tester->DLogTestMessage(0, "DPC Driver Rise/Fall Time Test");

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
				tester->WaitmSec(2); // let setref levels settle

			// Rise Time uncalibrated measurement
				for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
					test_type = RISE_TIME;
					TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
					gWaveShapes[channel_to_test].RiseTime[swing] = dblMeasured_value;
					sprintf (test_name_buff, "    Rise Time Measured Cal on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
					testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 1, test_name_buff, gWaveShapes[channel_to_test].RiseTime[swing], UN_CAL_RISE_LO_LIMIT, UN_CAL_RISE_HI_LIMIT, U_ns, NULL, slot, channel_to_test+1);
					ddp-> ForceIdle();
				} // for channel_to_test

			// Fall Time uncalibrated measurement
				for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
					test_type = FALL_TIME;
					TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
					sprintf (test_name_buff, "    Fall Time Measured Cal on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
					gWaveShapes[channel_to_test].FallTime[swing] = dblMeasured_value;
					testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 2, test_name_buff, gWaveShapes[channel_to_test].FallTime[swing], UN_CAL_FALL_LO_LIMIT, UN_CAL_FALL_HI_LIMIT, U_ns, NULL, slot, channel_to_test+1);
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

					tester->WaitmSec(2); // let levels settle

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
						sprintf (test_name_buff, "    Rise Time Test on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
						testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 3, test_name_buff, rise_time, rise_lo_limit, rise_hi_limit, U_ns, NULL, slot, channel_to_test+1);
						ddp-> ForceIdle();
					} // for channel_to_test

				// Fall Time Test
					test_type = FALL_TIME;
					for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
						TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
						fall_time = dblMeasured_value - gWaveShapes[channel_to_test].FallTime[swing];
						sprintf (test_name_buff, "    Fall Time Test on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
						testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 4, test_name_buff, fall_time, fall_lo_limit, fall_hi_limit, U_ns, NULL, slot, channel_to_test+1);
						ddp-> ForceIdle();
					} // for channel_to_test
			} // for swing

	// Pulse Width Test
		// Since the TMU is not calibrated prior to running the checker, find out what the TMU 
		// thinks the positive and negative pulse widths are when the dual comparator thresholds are set to the 
		// same voltage.  Store the results in the array and dlog just for fun.

            tester->DLogTestMessage(0, "DPC Driver Pulse Width Test");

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
			tester->WaitmSec(2); // let levels settle

		// Positive pulse width uncalibrated measurement
			test_type = POS_PULSE_WIDTH;
			ddp->Format (ALLPINS, DDP_RZ);
			edge_dly = pulse_width_limit;
			ddp->Delays( ALLPINS, "Tset1", DDP_DRIVE, 0.0*1e-9, edge_dly, false );
			for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
				TMU_Waveshape_Measurements (channel_to_test, test_type, &dblMeasured_value, tmu_num_samples);
				gWaveShapes[channel_to_test].PosNarrowPulseWidth[swing] = dblMeasured_value - pulse_width_limit;
				sprintf (test_name_buff, "    Pos Pulse Width Measured Cal on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
				testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 5, test_name_buff, gWaveShapes[channel_to_test].PosNarrowPulseWidth[swing], UN_CAL_POS_WIDTH_LO_LIMIT, UN_CAL_POS_WIDTH_HI_LIMIT, U_ns, NULL, slot, channel_to_test+1);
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
				sprintf (test_name_buff, "    Neg Pulse Width Measured Cal on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
				testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 6, test_name_buff, gWaveShapes[channel_to_test].NegNarrowPulseWidth[swing], UN_CAL_NEG_WIDTH_LO_LIMIT, UN_CAL_NEG_WIDTH_HI_LIMIT, U_ns, NULL, slot, channel_to_test+1);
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
				tester->WaitmSec(2); // let levels settle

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
						sprintf (test_name_buff, "    Pos Pulse Width Test on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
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
						testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 7, test_name_buff, pos_pulse_width, 0.0, pulse_width_max, U_ns, NULL, slot, channel_to_test+1);
					} // for channel_to_test

				// Negative Narrow Pulse Width Test
					test_type = NEG_PULSE_WIDTH;
					pulse_width_max = pulse_width_limit;
					ddp->Format (ALLPINS, DDP_RZC);
					for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
						sprintf (test_name_buff, "    Neg Pulse Width Test on Channel %d w/ %s swing",channel_to_test+1, swing_voltage);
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
						testPassed &= tester->DLog (abs(DPCCK_AUTONUM) * 8, test_name_buff, neg_pulse_width, 0.0, pulse_width_max, U_ns, NULL, slot, channel_to_test+1);
					} // for channel_to_test
			} // for swing

	// Clean up
		ddp->ClearRelays();
		ddp->ForceIdle();

	return testPassed ? CCV_PASSED : CCV_FAILED;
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
			for (loop_num = 1; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= tmu_num_samples;
			break;
		case NEG_PULSE_WIDTH:
			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_FALLING,
						   DDP_TMU_RISING, DDP_TMU_COMP_HIGH, DDP_TMU_COMP_LOW,
						   0.0, 100e-9, false);
			*dblMeas = 0;
			for (loop_num = 1; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= tmu_num_samples;
			break;
		case RISE_TIME: 
			ddp->TMURising (DDP_TMU_PROG_ARM, strChannel1, 10e-9, false);
			*dblMeas = 0;
			for (loop_num = 1; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= tmu_num_samples;
			break;
		case FALL_TIME:
			ddp->TMUFalling( DDP_TMU_PROG_ARM, strChannel1, 10e-9, false);
			*dblMeas = 0;
			for (loop_num = 1; loop_num <= tmu_num_samples; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= tmu_num_samples;
			break;
		default:
			break;
	} // switch intStatus

	return;
} // TMU_Waveshape_Measurements
