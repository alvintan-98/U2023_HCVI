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
// | Software Module Name :		Ddp_Driver_Skew.cpp
// |	Called by:				Ddp_AC_Verify.cpp
// |
// | Software Modules Used:		DPC_C0_pattern_test.ds ??
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau and John Gilday
// |
// | Description:	This module measures and calculate the AC Driver Skew
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_Oct-2001    DL.B  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verify.h"
#include "TDS510A.h"

//int Scope_delay_measurement (int channel_to_test, double dblVil, double dblVih, double *dblMeasDelay, char EdgeDir[], char prompt_box_message[]);

int Ddp_Drive_Edge_Placement(int dlogNumber, short channel_to_test)
{
  BOOL			measurement_no_good;
  char			test_name_buff[128],
				comment_buff[128],
				EdgeDir[10] = "STARTRISE",
				buff[128],
				strChannel[50],
				strCommand[80];
  short 		intSlot,
				intPin;
  int			intStatus = 0,
				intAddrGPIB = INTADDRGPIB,
				i,
				skip_driver_skew_test;
  double		dblVil = 0.0,
				dblVih = 2.4,
				dblMeasDelay,
				mean,
				AC_Drv_Skew;
  StiFlashHeader dutHeader;
  StiFlashHeader eeprom;
  SCOPE_MEASURE Measure = CONFIG_DELAY;


	// Get skip test mode variable
		skip_driver_skew_test = tester->GetModeVarBool ("Skip_Driver_Skew_Test");

	// create test name, comment, and dlog if skipped test.  Also test set up for 1st channel
		if (channel_to_test == 0) {
			if (skip_driver_skew_test) {
				sprintf (test_name_buff, "Ddp Driver Skew Test");
				sprintf (comment_buff," SKIPPED");
				TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
				tester->DLog(dlogNumber, test_name_buff, comment_buff);
				return TEST_SKIPPED;
			} // if GetModeVarBool 
		} // if channel_to_test

	// Skip test if you should for all other channels
		if (skip_driver_skew_test)
			return TEST_SKIPPED;

	if (channel_to_test == 0) {
		// Move channel probe message to user for 1st channel
			intStatus = Move_Channel_Probe (Channel_1_T0, 0);
			if (intStatus == PBR_CANCEL) 
				return TEST_ABORTED;
	}
		// Move channel probe message to user for channel_to_test
		intStatus = Move_Channel_Probe (Channel_2, channel_to_test);
		if (intStatus == PBR_CANCEL) 
			return TEST_ABORTED;

	// Set-up scope measure mode
		intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &dblMeasDelay, EdgeDir);
		if (intStatus != 0) 
			return TEST_ABORTED;
	    Measure = MEAS_DELAY;

	// Set up digital system and burst pattern
		dd_init();							// Set up the levels, delays and formats
		ddp->ClearRelays();
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
		ddp->Format (ALLPINS, DDP_CLKE); 	// set CLKE format
		sprintf(strChannel,"%u",channel_to_test+1);	// 
		ddp->PinRelayState( strChannel, DDP_DRIVE_SENSE );
		WaitmSec(10);
		ddp->BurstEnableAt( "Loop_DriveAll" );

// STARTRISE
	sprintf(EdgeDir, "STARTRISE");
	measurement_no_good = true;
	while ( measurement_no_good ) {
		intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[channel_to_test].DrvStartRise),EdgeDir);
		switch (intStatus) 
		{
			case intAcquireErr:
				ddp->ForceIdle();
				return TEST_ABORTED;
				break;
			case intNoSigDetect:
				strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
				intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
				switch (intStatus)
				{
					case PBR_YES:  
						intStatus = Move_Channel_Probe (Channel_1, 0);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						intStatus = Move_Channel_Probe (Channel_2, channel_to_test);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						break;
					case PBR_NO: 
						gDelays[channel_to_test].DrvStartRise = CAL_ERROR_VAL;				
						tester->PromptBox("The DrvStartRise edge's data will be set to -0.001.", PB_OK);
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
				measurement_no_good = false;
				break;
		} // switch intStatus
	} // while measurement_no_good	  



// ENDFALL
	strcpy(EdgeDir, "ENDFALL");
	measurement_no_good = true;
	while ( measurement_no_good ) {
	  intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[channel_to_test].DrvEndFall),EdgeDir);
		switch (intStatus) 
		{
			case intAcquireErr:
				ddp->ForceIdle();
				return TEST_ABORTED;
				break;
			case intNoSigDetect:
				strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
				intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
				switch (intStatus)
				{
					case PBR_YES:  
						intStatus = Move_Channel_Probe (Channel_1, 0);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						intStatus = Move_Channel_Probe (Channel_2, channel_to_test);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						break;
					case PBR_NO: 
						gDelays[channel_to_test].DrvEndFall = CAL_ERROR_VAL;				
						tester->PromptBox("The DrvEndFall edge's data will be set to -0.001.", PB_OK);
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
				measurement_no_good = false;
				break;
		} // switch intStatus
	} // while measurement_no_good	  
	  

// ENDRISE:
	ddp->ForceIdle();
	ddp->Format (ALLPINS, DDP_CLKEC); 	// set CLKEC format
	ddp->BurstEnableAt( "Loop_DriveAll" );
	strcpy(EdgeDir, "ENDRISE");
	measurement_no_good = true;
	while ( measurement_no_good ) {
		intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[channel_to_test].DrvEndRise),EdgeDir);
		switch (intStatus) 
		{
			case intAcquireErr:
				ddp->ForceIdle();
				return TEST_ABORTED;
				break;
			case intNoSigDetect:
				strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
				intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
				switch (intStatus)
				{
					case PBR_YES:  
						intStatus = Move_Channel_Probe (Channel_1, 0);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						intStatus = Move_Channel_Probe (Channel_2, channel_to_test);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						break;
					case PBR_NO: 
						gDelays[channel_to_test].DrvEndRise = CAL_ERROR_VAL;				
						tester->PromptBox("The DrvEndRise edge's data will be set to -0.001.", PB_OK);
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
				measurement_no_good = false;
				break;
		} // switch intStatus
	} // while measurement_no_good	  


// STARTFALL:
	strcpy(EdgeDir, "STARTFALL");
	measurement_no_good = true;
	while ( measurement_no_good ) {
		intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[channel_to_test].DrvStartFall),EdgeDir);
		switch (intStatus) 
		{
			case intAcquireErr:
				ddp->ForceIdle();
				return TEST_ABORTED;
				break;
			case intNoSigDetect:
				strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
				intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
				switch (intStatus)
				{
					case PBR_YES:  
						intStatus = Move_Channel_Probe (Channel_1, 0);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						intStatus = Move_Channel_Probe (Channel_2, channel_to_test);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						break;
					case PBR_NO: 
						gDelays[channel_to_test].DrvStartFall = CAL_ERROR_VAL;				
						tester->PromptBox("The DrvStartFall edge's data will be set to -0.001.", PB_OK);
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
				measurement_no_good = false;
				break;
		} // switch intStatus
	} // while measurement_no_good	  

	  
	ddp->ForceIdle();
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
		g_passFlag &= tester->DLog ((dlogNumber+((channel_to_test)*5)), "DrvStartRise", gDelays[channel_to_test].DrvStartRise, DRV_LO_LIMIT_RAW_CAL, DRV_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", gDelays[channel_to_test].DrvStartFall, DRV_LO_LIMIT_RAW_CAL, DRV_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise",   gDelays[channel_to_test].DrvEndRise,   DRV_LO_LIMIT_RAW_CAL, DRV_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall",   gDelays[channel_to_test].DrvEndFall,   DRV_LO_LIMIT_RAW_CAL, DRV_HI_LIMIT_RAW_CAL, U_ns, strCommand);
	} // if GetModeVarBool
	else {
		g_passFlag &= tester->DLog ((dlogNumber+((channel_to_test)*5)), "DrvStartRise", gDelays[channel_to_test].DrvStartRise, DRV_LO_LIMIT_RAW, DRV_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", gDelays[channel_to_test].DrvStartFall, DRV_LO_LIMIT_RAW, DRV_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise",   gDelays[channel_to_test].DrvEndRise,   DRV_LO_LIMIT_RAW, DRV_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall",   gDelays[channel_to_test].DrvEndFall,   DRV_LO_LIMIT_RAW, DRV_HI_LIMIT_RAW, U_ns, strCommand);
	} // else GetModeVarBool
	intSlot = channel_to_test / 16;
	if (channel_to_test == ((intSlot+1)*16 - 1)) {
		mean = 0;
		for (i = intSlot*16; i < (intSlot+1)*16; i++) {
			mean = mean + gDelays[i].DrvStartRise;
			mean = mean + gDelays[i].DrvStartFall;
			mean = mean + gDelays[i].DrvEndRise;
			mean = mean + gDelays[i].DrvEndFall;
		}
		mean = mean / 64;
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot Mean Drive Edge", mean, DRV_LO_LIMIT_RAW_CAL, DRV_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		else
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot Mean Drive Edge", mean, DRV_LO_LIMIT_RAW, DRV_HI_LIMIT_RAW, U_ns, strCommand);
		AC_Drv_Skew = Calculate_AC_Drv_Skew();
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot AC Drive Skew", AC_Drv_Skew, DRV_LO_LIMIT_SKEW_CAL, DRV_HI_LIMIT_SKEW_CAL, U_ns, strCommand);
		else
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot AC Drive Skew", AC_Drv_Skew, DRV_LO_LIMIT_SKEW, DRV_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
	}

    ddp->ClearRelays();

	if (channel_to_test == (g_max_channel-1)) {
		AC_Drv_Skew = Calculate_AC_Drv_Skew();
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
			g_passFlag &= tester->DLog (AUTONUM, "System AC Drive Skew", AC_Drv_Skew, DRV_LO_LIMIT_SKEW_CAL, DRV_HI_LIMIT_SKEW_CAL, U_ns, "+/- 1nS range");
		else
			g_passFlag &= tester->DLog (AUTONUM, "System AC Drive Skew", AC_Drv_Skew, DRV_LO_LIMIT_SKEW, DRV_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
	} // if channel_to_test

	if (g_passFlag)
		return TEST_PASSED;
	else
		return TEST_FAILED;
} // Ddp_Drive_Edge_Placement



/*

//	sprintf (prompt_box_message, "The DrvStartRise edge's data will be set to -0.001.");
//	intStatus = Scope_delay_measurement (channel_to_test, dblVil, dblVih, &(gDelays[channel_to_test].DrvStartRise), EdgeDir, prompt_box_message);
//	if (intStatus == TEST_ABORTED)
//		return TEST_ABORTED;



// ?? how to pass .DrvStartRise into gDelays[] array.
int Scope_delay_measurement (int channel_to_test, double dblVil, double dblVih, double *dblMeasDelay, char EdgeDir[10], char prompt_box_message[80])
{

 BOOL			measurement_no_good;
 char			strCommand[80];
 int			intAddrGPIB = INTADDRGPIB,
				intStatus;
 SCOPE_MEASURE	Measure		= INIT_TDS510A;


	measurement_no_good = true;
	while ( measurement_no_good ) {
		intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, dblMeasDelay, EdgeDir);
		switch (intStatus) 
		{
			case intAcquireErr:
				ddp->ForceIdle();
				return TEST_ABORTED;
				break;
			case intNoSigDetect:
				strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
				intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
				switch (intStatus)
				{
					case PBR_YES:  
						intStatus = Move_Channel_Probe (Channel_1, 0);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						intStatus = Move_Channel_Probe (Channel_2, channel_to_test);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						break;
					case PBR_NO: 
						gDelays[channel_to_test].DrvEndRise = CAL_ERROR_VAL;				
						tester->PromptBox( prompt_box_message, PB_OK);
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
				measurement_no_good = false;
				break;
		} // switch intStatus
	} // while measurement_no_good
	return TEST_PASSED;
} // Scope_delay_measurement
*/
