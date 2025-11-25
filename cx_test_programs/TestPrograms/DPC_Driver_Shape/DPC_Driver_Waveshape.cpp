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
// | Test Program Name:			DPC Driver Shape Program for Dynamic Digital Subsystem
// |							Pin Card (956-0193-00) and Sequencer Card (956-0194-00)
// |
// | Software Module Name :		DPC_Driver_Waveshape.cpp
// |	Called by:				DPC_Driver_Shape.cpp
// |
// | Software Modules Used:		DPC_Calac_pattern_test.ds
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
// | 30_Oct-2001    DL,B  
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPC_Driver_Shape.h"
//#include "TDS510A.h"


// GPIB
bool HP53132A_Init ( void );
void HP53132A_NPW_Setup(void);
void HP53132A_PPW_Setup(void);
void HP53132A_Rise_Time_Setup(void);
void HP53132A_Fall_Time_Setup(void);
void HP53132A_Freq_Setup( void );
void HP53132A_Read_Mean( double *result);
void HP53132A_Read( double *result );




void Counter_Waveshape_Measurements (int channel_to_test, dpc_measurements test_type, double dblTimeBase, double * dblMeas);
void TMU_Waveshape_Measurements (int channel_to_test, dpc_measurements test_type, double dblTimeBase, double * dblMeas, int tmu_average_num);

int DPC_Driver_Waveshape(int slot, int dlog_Test_Number)
{
  bool			test_failed = false,
				int_test_failed = false;
  char			test_name_buff[128],
				slot_num_buff[128],
				buff[128],
				swing_voltage[128];
  int			dlogNumber,
				channel_to_test,
				swing,
				tmu_average_num,
				intAddrGPIB = INTADDRGPIB;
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
				dblTimeBase = DBLTIMEBASE,
				dblMeasured_value,
				dblNPW_Error,
				edge_dly;
  all_waveshapes	gWaveShapes[MAX_CHAN];
  dpc_measurements	test_type;

	sprintf (buff,"DPC Driver Waveshape Test ...");
	TraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_WAVESHAPE_TEST)) {
		sprintf (buff,"...DPC Driver Waveshape Test in SLOT %d SKIPPED", slot);
		TraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// Load the format_pattern_test micro-code
		sprintf(buff, GetFilePath(DPC_WAVESHAPE_PATTERN_TEST_NAME));
		ddp->PatternLoad (buff);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();
		ddp->ClearRelays();
		ddp->SetUserPinControl (ALLPINS, DDP_LOAD_OFF);
		ddp->Format (ALLPINS, DDP_RZ);

	// Rise/Fall Time Test
		dlogNumber = dlog_Test_Number;
		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "  DPC Driver Rise/Fall Time Test ...");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			TraceMessage (test_name_buff, MESSAGE_TYPE_INFO);
			tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

			tmu_average_num = (tester->GetModeVarInt (TMU_AVERAGE_NUM));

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
					TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
					gWaveShapes[channel_to_test].RiseTime[swing] = dblMeasured_value;
					sprintf (test_name_buff, "    Rise Time Measured Cal on Channel %d w/ %s swing",channel_to_test, swing_voltage);
					if (!tester->DLog (AUTONUM, test_name_buff, gWaveShapes[channel_to_test].RiseTime[swing], UN_CAL_RISE_LO_LIMIT, UN_CAL_RISE_HI_LIMIT, U_ns, slot_num_buff))
						int_test_failed = true;
					ddp-> ForceIdle();
				} // for channel_to_test

			// Fall Time uncalibrated measurement
				for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
					test_type = FALL_TIME;
					TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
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
						TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
						rise_time = dblMeasured_value - gWaveShapes[channel_to_test].RiseTime[swing];
						sprintf (test_name_buff, "    Rise Time Test on Channel %d w/ %s swing",channel_to_test, swing_voltage);
						if (!tester->DLog (AUTONUM, test_name_buff, rise_time, rise_lo_limit, rise_hi_limit, U_ns, slot_num_buff))
							int_test_failed = true;
						ddp-> ForceIdle();
					} // for channel_to_test

				// Fall Time Test
					test_type = FALL_TIME;
					for (channel_to_test = 0; channel_to_test <= 15; channel_to_test++) {
						TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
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
				TraceMessage (buff, MESSAGE_TYPE_ERROR);
				sprintf (test_name_buff, "  ...DPC Driver Rise/Fall Time Test");
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
			} // if test_failed
			else {
				sprintf (buff,"  ...DPC Driver Rise/Fall Time Test in SLOT %d PASSED", slot);
				TraceMessage (buff, MESSAGE_TYPE_INFO);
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
			TraceMessage (test_name_buff, MESSAGE_TYPE_INFO);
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
				TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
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
				TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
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
							TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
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
							TMU_Waveshape_Measurements (channel_to_test, test_type, dblTimeBase, &dblMeasured_value, tmu_average_num);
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
			TraceMessage (buff, MESSAGE_TYPE_ERROR);
			sprintf (test_name_buff, "  ...DPC Driver Pulse Width Test");
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(dlogNumber, test_name_buff, slot_num_buff);
		} // if test_failed
		else {
			sprintf (buff,"  ...DPC Driver Pulse Width Test in SLOT %d PASSED", slot);
			TraceMessage (buff, MESSAGE_TYPE_INFO);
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
		TraceMessage (buff, MESSAGE_TYPE_ERROR);
		sprintf (test_name_buff, "  DPC Driver Waveshape Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlog_Test_Number, test_name_buff, slot_num_buff);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Driver Waveshape Test in SLOT %d PASSED", slot);
		TraceMessage (buff, MESSAGE_TYPE_INFO);
		sprintf (test_name_buff, "  DPC Driver Waveshape Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlog_Test_Number, test_name_buff, slot_num_buff);
	} // else test_failed

	return !test_failed;
} // DPC_Driver_Waveshape

void Counter_Waveshape_Measurements (int channel_to_test, dpc_measurements test_type, double dblTimeBase, double * dblMeas)
{
 
	switch (test_type)
	{
		case POS_PULSE_WIDTH:
			HP53132A_PPW_Setup();		// set up counter for positive pulse measurement
			break;
		case NEG_PULSE_WIDTH:
			HP53132A_NPW_Setup();		// set up counter for negative pulse measurement
			break;
		case RISE_TIME: 
			HP53132A_Rise_Time_Setup();	// set up counter for rise time measurement
			break;
		case FALL_TIME:
			HP53132A_Fall_Time_Setup();	// set up counter for fall time measurement
			break;
		default:
			break;
	} // switch intStatus

	HP53132A_Read_Mean( dblMeas );		

	return;
} // Scope_WaveShape_Measurements


void TMU_Waveshape_Measurements (int channel_to_test, dpc_measurements test_type, double dblTimeBase, double * dblMeas, int tmu_average_num)
{

  char	strChannel1[128];
  int	loop_num;
  double	result;

	sprintf(strChannel1,"%u",channel_to_test+1);	// 

	switch (test_type)
	{
		case POS_PULSE_WIDTH:
			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_RISING,
						   DDP_TMU_FALLING, DDP_TMU_COMP_LOW, DDP_TMU_COMP_HIGH,
						   0.0, 150e-9, false);
			*dblMeas = 0;
			for (loop_num = 0; loop_num <= tmu_average_num; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= loop_num;
/* WORKS			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_RISING,
						   DDP_TMU_FALLING, DDP_TMU_COMP_LOW, DDP_TMU_COMP_LOW,
						   0.0, 100e-9, false);
*/
/* WORKS			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_RISING,
						   DDP_TMU_FALLING, DDP_TMU_COMP_HIGH, DDP_TMU_COMP_LOW,
						   0.0, 100e-9, false);
*/
/* WORKS			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_RISING,
						   DDP_TMU_FALLING, DDP_TMU_COMP_HIGH, DDP_TMU_COMP_HIGH,
						   0.0, 100e-9, false);
*/			
			break;
		case NEG_PULSE_WIDTH:
			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_FALLING,
						   DDP_TMU_RISING, DDP_TMU_COMP_HIGH, DDP_TMU_COMP_LOW,
						   0.0, 100e-9, false);
			*dblMeas = 0;
			for (loop_num = 0; loop_num <= tmu_average_num; loop_num++){
				ddp->BurstEnableAt( "Loop_Drive_All" );
				ddp->TMUMeasure (&result, 1.0, false);
				*dblMeas += result;
				ddp->ForceIdle();
				ddp->TMUArm();
			} // for loop_num
			*dblMeas /= loop_num;

/* WORKS			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_FALLING,
						   DDP_TMU_RISING, DDP_TMU_COMP_LOW, DDP_TMU_COMP_LOW,
						   0.0, 100e-9, false);
*/
/* WORKS			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_FALLING,
						   DDP_TMU_RISING, DDP_TMU_COMP_LOW, DDP_TMU_COMP_HIGH,
						   0.0, 100e-9, false);
*/
/* WORKS			ddp->TMUPulse( DDP_TMU_PROG_ARM, strChannel1, DDP_TMU_FALLING,
						   DDP_TMU_RISING, DDP_TMU_COMP_HIGH, DDP_TMU_COMP_HIGH,
						   0.0, 100e-9, false);
*/			
			break;
		case RISE_TIME: 
			ddp->TMURising (DDP_TMU_PROG_ARM, strChannel1, 10e-9, false);
			*dblMeas = 0;
			for (loop_num = 0; loop_num <= tmu_average_num; loop_num++){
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
			for (loop_num = 0; loop_num <= tmu_average_num; loop_num++){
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
} // TMU_WaveShape_Measurements

// 
void HP53132A_PPW_Setup(void)
{
  char	outBuf[80];

	 // abort the current measurement
		sprintf(outBuf, ":ABOR" );							// Abort the current measurement
		meterMan->Write( HP53131_GPIB , outBuf );
	 // Positive Pulsewidth on Ch 1
		sprintf(outBuf, ":FUNC 'PWID 1';:INIT:CONT OFF" );	// Enable Positive Pulse Width measurement
		meterMan->Write( HP53131_GPIB , outBuf );			// and make sure a measurement is not made until triggered

		sprintf(outBuf, ":TINT:ARM:STAR:SOUR IMM" );		// Time Interval, Arm, Start from source, immediate
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":DISP:TEXT:FEED 'CALC3'" );		// Set up display for calculated value
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER:TYPE MEAN" );			// Set up calculation, average, MEAN only
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER:COUNT 10" );			// Set up calculation, average, count 10
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER ON" );					// Enable calculation
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":TRIG:COUNT:AUTO ON" );			// Trigger the measurement
		meterMan->Write( HP53131_GPIB , outBuf );
} // HP53132A_PPW_Setup

void HP53132A_NPW_Setup( void )
{
  char	outBuf[80];

	// abort the current measurement
		sprintf(outBuf, ":ABOR" );							// Abort the current measurement
		meterMan->Write(HP53131_GPIB, outBuf);

	// Negative Pulsewidth on Ch 1
		sprintf(outBuf, ":FUNC 'NWID 1';:INIT:CONT OFF" );	// 
		meterMan->Write( HP53131_GPIB , outBuf );

		sprintf(outBuf, ":TINT:ARM:STAR:SOUR IMM" );
		meterMan->Write( HP53131_GPIB , outBuf );

		sprintf(outBuf, ":DISP:TEXT:FEED 'CALC3'" );
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER:TYPE MEAN" );
		meterMan->Write( HP53131_GPIB, outBuf );
		sprintf(outBuf, ":CALC3:AVER:COUNT 10" );
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER ON" );
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":TRIG:COUNT:AUTO ON" );
		meterMan->Write( HP53131_GPIB , outBuf );
} // HP53132A_NPW_Setup

void HP53132A_Rise_Time_Setup( void )
{
  char	outBuf[80];

	 // abort the current measurement
		sprintf(outBuf, ":ABOR" );							// Abort the current measurement
		meterMan->Write( HP53131_GPIB , outBuf );

	// Rise Time on Ch 1
		sprintf(outBuf, ":FUNC 'RISE:TIME 1';:INIT:CONT OFF" );	// Enable Positive Pulse Width measurement
		meterMan->Write( HP53131_GPIB , outBuf );			// and make sure a measurement is not made until triggered

		sprintf(outBuf, ":TINT:ARM:STAR:SOUR IMM" );		// Time Interval, Arm, Start from source, immediate
		meterMan->Write( HP53131_GPIB , outBuf );

		sprintf(outBuf, ":DISP:TEXT:FEED 'CALC3'" );		// Set up display for calculated value
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER:TYPE MEAN" );			// Set up calculation, average, MEAN only
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER:COUNT 10" );			// Set up calculation, average, count 10
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER ON" );					// Enable calculation
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":TRIG:COUNT:AUTO ON" );			// Trigger the measurement
		meterMan->Write( HP53131_GPIB , outBuf );
} // HP53132A_Rise_Time_Setup

void HP53132A_Fall_Time_Setup( void )
{
  char	outBuf[80];

	 // abort the current measurement
		sprintf(outBuf, ":ABOR" );							// Abort the current measurement
		meterMan->Write( HP53131_GPIB , outBuf );
 
	// Fall Time on Ch 1
		sprintf(outBuf, ":FUNC 'FALL:TIME 1';:INIT:CONT OFF" );	// Enable Positive Pulse Width measurement
		meterMan->Write( HP53131_GPIB , outBuf );			// and make sure a measurement is not made until triggered

		sprintf(outBuf, ":TINT:ARM:STAR:SOUR IMM" );		// Time Interval, Arm, Start from source, immediate
		meterMan->Write( HP53131_GPIB , outBuf );

		sprintf(outBuf, ":DISP:TEXT:FEED 'CALC3'" );		// Set up display for calculated value
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER:TYPE MEAN" );			// Set up calculation, average, MEAN only
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER:COUNT 10" );			// Set up calculation, average, count 10
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":CALC3:AVER ON" );					// Enable calculation
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":TRIG:COUNT:AUTO ON" );			// Trigger the measurement
		meterMan->Write( HP53131_GPIB , outBuf );
} // HP53132A_Fall_Time_Setup



void HP53132A_Read_Mean( double *result)
{
  char	outBuf[80], recBuf[40];

	sprintf(outBuf, ":INIT;*OPC" );		// start taking meas; Oper Complete?
	meterMan->Write( HP53131_GPIB , outBuf );
	sprintf(outBuf, "*OPC?");
	do {
		meterMan->Write( HP53131_GPIB , "*OPC?" );
		meterMan->Read( HP53131_GPIB, recBuf , 20);
	}
	while (recBuf[0] != '1');

	sprintf(outBuf, ":CALC3:DATA?");
	meterMan->Write( HP53131_GPIB , ":CALC3:DATA?" );
	meterMan->Read(HP53131_GPIB, recBuf , 40);
	 // convert buffer to return value
	sscanf( recBuf, "%lf", result );
}	// HP53132A_readMean


bool HP53132A_Init ( void )
{
  char	recBuf[42];
  char	*str_found;

  STISTATUS i_status;

	recBuf[0] = 0x00;
	i_status = meterMan->FindDevice (HP53131_GPIB);
	meterMan->Write(HP53131_GPIB, "*IDN?");
	meterMan->Read(HP53131_GPIB, recBuf, 42);
	str_found = strstr (recBuf, "53132A");
	if (str_found != NULL) {
		meterMan->Write(HP53131_GPIB, "*RST");
		meterMan->Write(HP53131_GPIB, "*CLS");
		meterMan->Write(HP53131_GPIB, "*SRE 0");
		meterMan->Write(HP53131_GPIB, "*ESE 0");
		meterMan->Write(HP53131_GPIB, ":STAT:PRES");
		return true;
	}
	return false;
}

void HP53132A_Freq_Setup( void )
{
  char	outBuf[80];

	sprintf(outBuf, ":CALC3:AVER OFF" );		//turn off averaging
	meterMan->Write( HP53131_GPIB , outBuf );
	 // frequency on Ch 1
		sprintf(outBuf, ":FUNC 'FREQ 1';:INIT:CONT ON" );
		meterMan->Write( HP53131_GPIB , outBuf );
	 // abort the current measurement
		sprintf(outBuf, ":ABOR;:INIT:CONT ON" );
		meterMan->Write( HP53131_GPIB , outBuf );
	 // Gate time of 1.0 seconds
		sprintf(outBuf, ":FREQ:ARM:STAR:SOUR IMM" );
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":FREQ:ARM:STOP:SOUR TIM" );
		meterMan->Write( HP53131_GPIB , outBuf );
		sprintf(outBuf, ":FREQ:ARM:STOP:TIM 1.0" );
		meterMan->Write( HP53131_GPIB , outBuf );
}	// HP53132A_Freq_setup

void HP53132A_Read( double *result )
{
  char	recBuf[40];

	 // initiate measurement and read frequency
		meterMan->Write( HP53131_GPIB, ":READ?");
		meterMan->Read( HP53131_GPIB, recBuf, 40 );
	 // convert buffer to return value
		sscanf( recBuf, "%lf", result );
}	// HP53132A_Read
