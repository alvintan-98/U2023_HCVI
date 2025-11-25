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
// | Test Program Name:			Ddp AC Verification Program for Dynamic Digital Subsystem
// |							Pin Card (956-0193-00) and Sequencer Card (956-0194-00)
// |
// | Software Module Name :		Ddp_Drive_WaveShape.cpp
// |	Called by:				Level_2_Tests.cpp
// |
// | Software Modules Used:		DPC_C0_pattern_test.ds ??
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau and John Gilday
// |
// | Description:	This module measures and calculate the AC Driver Narrow Pulse Width
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_Oct-2001    JCG  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"
#include "TDS510A.h"

int Scope_WaveShape_Measurements (int channel_to_test, char strTestType[], double dblTimeBase, double * dblMeas);
int Ddp_Driver_NPW(int dlogNumber, int channel_to_test);

int Ddp_Drive_WaveShape(int dlogNumber, short channel_to_test)
{
  char			test_name_buff[128],
				comment_buff[128],
				strChannel[50];
  int			intStatus = 0,
				skip_driver_waveshape_test;
  double		dblVil = 0.0,
				dblVih = 2.4,
				dblTimeBase = DBLTIMEBASE;

	// Get skip test mode variable
		skip_driver_waveshape_test = tester->GetModeVarBool (SKIP_DRIVE_WAVESHAPE_TEST);

	// create test name, comment, and dlog if skipped test.  Also test set up for 1st channel
		if (channel_to_test == 0) {
			sprintf (test_name_buff, "Drive Edge Placement Test");
			sprintf (comment_buff, "Error +/- 2 nS");
			TraceMessage (strcat(test_name_buff,"..."), MESSAGE_TYPE_INFO);
			if (skip_driver_waveshape_test) {
				sprintf (test_name_buff, "Driver Waveshape Test");
				sprintf (comment_buff," SKIPPED");
				TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
				tester->DLog(dlogNumber, test_name_buff, comment_buff);
				return TEST_SKIPPED;
			} // if GetModeVarBool 
		} // if channel_to_test

	// Skip test if you should for all other channels
		if (skip_driver_waveshape_test)
			return TEST_SKIPPED;

		intStatus = ConfigTds510aForMeas(gpib_address, dblVil, dblVih);
		if (intStatus != 0) 
			return TEST_ABORTED;

		// Move channel probe message to user for 1st channel
		intStatus = Move_Channel_Probe (Channel_1, channel_to_test);
		if (intStatus == PBR_CANCEL) 
			return TEST_ABORTED;

	// Set up digital system and burst pattern
		dd_init();							// Set up the levels, delays and formats
		ddp->ClearRelays();
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
		sprintf(strChannel,"%u",channel_to_test+1);	// 
		ddp->PinRelayState( strChannel, DDP_DRIVE_SENSE );

		intStatus= Ddp_Driver_NPW(dlogNumber, channel_to_test);
		if (intStatus == TEST_ABORTED)
			return TEST_ABORTED;


    ddp->ClearRelays();

	if (g_passFlag)
		return TEST_PASSED;
	else
		return TEST_FAILED;
} // Ddp_Drive_WaveShape

int Ddp_Driver_NPW(int dlogNumber, int channel_to_test)
{
  char			buff[128],
				strCommand[80],
				strTestType[15];
  short 		intSlot,
				intPin;
  int			intStatus = 0;
  double		dblVil = 0.0,
				dblVih = 2.4,
				dblTimeBase = DBLTIMEBASE,
				dblMeasured_value,
				dblNPW_Error,
				edge_dly;

	for( edge_dly = 10.0 * 1e-9; edge_dly > (1.0 * 1e-9); edge_dly -= (0.200 * 1e-9) ) {
		ddp->Delays( "Allpins", "Tset1", DDP_DRIVE, 0.0 * 1e-9, edge_dly, true );

	// Positive Narrow Pulse Width Test
		ddp->Format (ALLPINS, DDP_CLKE); 	// set CLKE format
		WaitmSec(10);
		ddp->BurstEnableAt( "Loop_DriveAll" );

		// Set-up scope measure mode
			strcpy(strTestType, "pwidth");

		intStatus = Scope_WaveShape_Measurements (channel_to_test, strTestType, dblTimeBase, &dblMeasured_value);
		if (intStatus == TEST_ABORTED)
			return TEST_ABORTED;
		if (intStatus == TEST_PASSED) {
			gWaveShapes[channel_to_test].PosNarrowPulseWidth = dblMeasured_value;
			dblNPW_Error = edge_dly - dblMeasured_value;
			g_passFlag &= tester->DLog ((dlogNumber+((channel_to_test)*5)), "dblPosNPW_Error", dblNPW_Error, 0, dblNPW_Error_Limit, U_ns, "");
			if (dblNPW_Error > dblNPW_Error_Limit) {
				ddp->ForceIdle();
				break;
			}
		}
		else {
			gWaveShapes[channel_to_test].PosNarrowPulseWidth = CAL_ERROR_VAL;				
			tester->PromptBox("The PosNarrowPulseWidth data will be set to -0.001.", PB_OK);
		} // else intStatus
		ddp->ForceIdle();


	// Negative Narrow Pulse Width Test
		ddp->Format (ALLPINS, DDP_CLKEC); 	// set CLKEC format
		WaitmSec(10);
		ddp->BurstEnableAt( "Loop_DriveAll" );

		// Set-up scope measure mode
			strcpy(strTestType, "nwidth");

		intStatus = Scope_WaveShape_Measurements (channel_to_test, strTestType, dblTimeBase, &dblMeasured_value);
		if (intStatus == TEST_ABORTED)
			return TEST_ABORTED;
		if (intStatus == TEST_PASSED) {
			gWaveShapes[channel_to_test].NegNarrowPulseWidth = dblMeasured_value;
			dblNPW_Error = edge_dly - dblMeasured_value;
			g_passFlag &= tester->DLog ((dlogNumber+((channel_to_test)*5)+1), "dblNegNPW_Error", dblNPW_Error, 0, dblNPW_Error_Limit, U_ns, "");
			if (dblNPW_Error > dblNPW_Error_Limit) {
				ddp->ForceIdle();
				break;
			}
		}
		else {
			gWaveShapes[channel_to_test].NegNarrowPulseWidth = CAL_ERROR_VAL;				
			tester->PromptBox("The NegNarrowPulseWidth data will be set to -0.001.", PB_OK);
		} // else intStatus
		ddp->ForceIdle();
	}

	//DataLog the measurments
	intSlot = channel_to_test / 16;
	intSlot = DPCSlotNum[intSlot];
	sprintf(buff,"%u",intSlot);
	strcpy(strCommand, "Slot ");
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	intPin = (channel_to_test % 16) + 1;
	sprintf(buff,"%u",intPin);
	strcat (strCommand, buff);

	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		g_passFlag &= tester->DLog ((dlogNumber+((channel_to_test)*5)), "PosNarrowPulseWidth", gWaveShapes[channel_to_test].PosNarrowPulseWidth, NPW_LO_LIMIT_CAL, NPW_HI_LIMIT_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "NegNarrowPulseWidth", gWaveShapes[channel_to_test].NegNarrowPulseWidth, NPW_LO_LIMIT_CAL, NPW_HI_LIMIT_CAL, U_ns, strCommand);
	} // if GetModeVarBool
	else {
		g_passFlag &= tester->DLog ((dlogNumber+((channel_to_test)*5)), "PosNarrowPulseWidth", gWaveShapes[channel_to_test].PosNarrowPulseWidth, NPW_LO_LIMIT, NPW_HI_LIMIT, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "NegNarrowPulseWidth", gWaveShapes[channel_to_test].NegNarrowPulseWidth, NPW_LO_LIMIT, NPW_HI_LIMIT, U_ns, strCommand);
	} // else GetModeVarBool

	return TEST_PASSED;

} // Ddp_Driver_NPW

int Scope_WaveShape_Measurements (int channel_to_test, char strTestType[], double dblTimeBase, double * dblMeas)
{
 BOOL			measurement_no_good  = false,
				measurement_not_done = true;
 char			strCommand[80];
 int			intStatus;
 
	while ( measurement_not_done ) {
	intStatus = AcquireTds510aMeas(gpib_address, strTestType, dblTimeBase, dblMeas);
	switch (intStatus) 
	{
		case intAcquireErr:
			ddp->ForceIdle();
			return TEST_ABORTED;
			break;
		case intNoSigDetect:
			strcpy(strCommand, "No Signal was detected. Check probe connection, and try again(YES), continue(NO), or exit(CANCEL).");
			intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
			switch (intStatus)
			{
				case PBR_YES:  
					intStatus = Move_Channel_Probe (Channel_1, channel_to_test);
					if (intStatus == PBR_CANCEL) 
						return TEST_ABORTED;
					break;
				case PBR_NO:
					measurement_no_good  = true;
					measurement_not_done = false;
					break;
				case PBR_CANCEL:
					ddp->ForceIdle();
					return TEST_ABORTED;
					break;
				default:
					ddp->ForceIdle();
					return TEST_ABORTED;
					break;
			} // switch intStatus
	  
		default:
			measurement_not_done = false;
			break;
		} // switch intStatus
	} // while measurement_no_good

	if (measurement_no_good)
		return TEST_FAILED;
	else
		return TEST_PASSED;
} // Scope_WaveShape_Measurements