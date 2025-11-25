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
// | Software Module Name :		Ddp_Comparator_Skew.cpp
// |	Called by:				Ddp_AC_Verify.cpp
// |
// | Software Modules Used:		DPC_C0_pattern_test.ds ??
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau and John Gilday
// |
// | Description:	?? This module verifies that each channel can be clocked by the pattern rate
// |				clock (T0) and the clock rate clock (C0).  
// |				The test closes the Dut connect relays on two channels one set to drive and 
// |				the other set to compare.  The signals are routed to the pmu bus, but the 
// |				pmu is not connected. The line is terminated at the receiver by turning on 
// |				the driver and setting it's output to zero volts.  For each clock type 
// |				(T0 and C0) and 2 channel pair, a pattern is executed that repeats forever.
// |				The test "looks" for one high window and one low window within a T0 vector.  
// |				This is accomplished by changing the tset in the program and bursting two vectors, 
// |				one that compares for a 1 and one compares for a 0.  Then the test "looks" for C0 
// |				in a similar manner, except the compare in the middle of the vector expects a high.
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


int Ddp_Compare_Edge_Placement(int dlogNumber, short channel_to_test)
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
				skip_comparator_skew_test;
  double		dblVil = 0.0,
				dblVih = 2.4,
				offset = 0,
				mean,
				AC_Cmp_Skew;


  // See if test should be skipped
		skip_comparator_skew_test = tester->GetModeVarBool ("Skip_Comparator_Skew_Test");

	// create test name, comment, and dlog for 1st channel
		if (channel_to_test == 0) {
			sprintf (test_name_buff, "Ddp Comparator Skew Test");
			sprintf (comment_buff, "Error +/- 2 nS");
			TraceMessage (strcat(test_name_buff,"..."), MESSAGE_TYPE_INFO);
			if (skip_comparator_skew_test) {
				sprintf (comment_buff," SKIPPED");
				TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
				tester->DLog(dlogNumber, test_name_buff, comment_buff);
				return TEST_SKIPPED;
			} // if GetModeVarBool 
			tester->DLog(dlogNumber, test_name_buff, comment_buff);
			intStatus = Move_Channel_Probe (Jumper_1, channel_to_test);
			if (intStatus == PBR_CANCEL) 
				return TEST_ABORTED;
			intStatus = Move_Channel_Probe (Jumper_2, (channel_to_test + 1));
			if (intStatus == PBR_CANCEL) 
				return TEST_ABORTED;
		} // if channel_to_test

	// Skip test if you should
		if (skip_comparator_skew_test)
			return TEST_SKIPPED;

	// Move channel probe messages to user
		if (channel_to_test > 1) {
		  intStatus = Move_Channel_Probe (Jumper_2, channel_to_test);
			if (intStatus == PBR_CANCEL) 
				return TEST_ABORTED;
		} // if channel_to_test

	// Set up digital system and burst pattern
		dd_init();							// Set up the levels, delays and formats
		ddp->ClearRelays();
		sprintf(strChannel,"%u",channel_to_test+1);		// Channel Under Test 
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
		ddp->SetUserPinControl( strChannel, DDP_DATA_LOW );	
		ddp->SetUserPinControl( strChannel, DDP_DRIVER_ON );
		ddp->Format ("Allpins", DDP_CLKE); 				// set CLKE format

		ddp->PinRelayState( "1", DDP_DRIVE_SENSE );
		ddp->PinRelayState( strChannel, DDP_DRIVE_SENSE );
		if (channel_to_test == 0)
			ddp->PinRelayState( "2", DDP_DRIVE_SENSE );	// Measure Ch1 relative to Ch2's driver
		WaitmSec(10);


// COMPARE_EDGE: // compare to channel 1
	intStatus = cal_find_edges_Cmp( channel_to_test, &(gDelays[channel_to_test].CmpStartRise), &(gDelays[channel_to_test].CmpStartFall), &(gDelays[channel_to_test].CmpEndRise), &(gDelays[channel_to_test].CmpEndFall) );

	measurement_no_good = true;
	while ( measurement_no_good ) {
		switch (intStatus) 
		{
			case intAcquireErr:
				ddp->ForceIdle();
				return TEST_ABORTED;
				break;
			case intNoSigDetect:
				strcpy(strCommand, "No Signal was detected. Check the jumper's connections, and try again(YES), continue(NO), or exit(CANCEL).");
				intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
				switch (intStatus)
				{
					case PBR_YES:  
						intStatus = Move_Channel_Probe (Jumper_1, 0);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						intStatus = Move_Channel_Probe (Channel_2, channel_to_test);
						if (intStatus == PBR_CANCEL) 
							return TEST_ABORTED;
						break;
					case PBR_NO: 
						gDelays[channel_to_test].CmpStartRise = CAL_ERROR_VAL;				
						gDelays[channel_to_test].CmpStartFall = CAL_ERROR_VAL;				
						gDelays[channel_to_test].CmpEndRise = CAL_ERROR_VAL;				
						gDelays[channel_to_test].CmpEndFall = CAL_ERROR_VAL;				
						tester->PromptBox("The CmpStartRise, CmpStartFall, CmpEndRise, and CmpEndFall edge's data will be set to -0.001.", PB_OK);
						break;
					case PBR_CANCEL:
						ddp->ForceIdle();
						return TEST_ABORTED;
						break;
					default:
						ddp->ForceIdle();
						break;
				} // switch intStatus
		  
			default:
				measurement_no_good = false;
				break;
		} // switch intStatus
	} // while measurement_no_good	  

	if (channel_to_test == 0) {
		if (gDelays[0].DrvStartFall > gDelays[1].DrvStartFall) {
			offset = gDelays[0].DrvStartFall - gDelays[1].DrvStartFall;
			gDelays[0].CmpStartFall = gDelays[0].CmpStartFall - offset;
			gDelays[0].CmpEndFall = gDelays[0].CmpEndFall - offset;
		} // if gDelays[0].DrvStartFall
		if (gDelays[0].DrvStartFall < gDelays[1].DrvStartFall) {
			offset = gDelays[1].DrvStartFall - gDelays[0].DrvStartFall;
			gDelays[0].CmpStartFall = gDelays[0].CmpStartFall + offset;
			gDelays[0].CmpEndFall = gDelays[0].CmpEndFall + offset;
		} // if gDelays[0].DrvStartFall
		if (gDelays[0].DrvStartRise > gDelays[1].DrvStartRise) {
			offset = gDelays[0].DrvStartRise - gDelays[1].DrvStartRise;
			gDelays[0].CmpStartRise = gDelays[0].CmpStartRise - offset;
			gDelays[0].CmpEndRise = gDelays[0].CmpEndRise - offset;
		} // if gDelays[0].DrvStartRise
		if (gDelays[0].DrvStartRise < gDelays[1].DrvStartRise) {
			offset = gDelays[1].DrvStartRise - gDelays[0].DrvStartRise;
			gDelays[0].CmpStartRise = gDelays[0].CmpStartRise + offset;
			gDelays[0].CmpEndRise = gDelays[0].CmpEndRise + offset;
		} // if gDelays[0].DrvStartRise
	} // if channel_to_test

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
		g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[channel_to_test].CmpStartRise, CMP_LO_LIMIT_RAW_CAL, CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[channel_to_test].CmpStartFall, CMP_LO_LIMIT_RAW_CAL, CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise",   gDelays[channel_to_test].CmpEndRise,   CMP_LO_LIMIT_RAW_CAL, CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall",   gDelays[channel_to_test].CmpEndFall,   CMP_LO_LIMIT_RAW_CAL, CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
	} // if GetModeVarBool
	else {
		g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[channel_to_test].CmpStartRise, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[channel_to_test].CmpStartFall, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise",   gDelays[channel_to_test].CmpEndRise,   CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall",   gDelays[channel_to_test].CmpEndFall,   CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
	} // else GetModeVarBool
	intSlot = channel_to_test / 16;
	if (channel_to_test == ((intSlot+1)*16 - 1)) {
		mean = 0;
		for (i = intSlot*16; i < (intSlot+1)*16; i++) {
			mean = mean + gDelays[i].CmpStartRise;
		    mean = mean + gDelays[i].CmpStartFall;
		    mean = mean + gDelays[i].CmpEndRise;
		    mean = mean + gDelays[i].CmpEndFall;
		}
		mean = mean / 64;
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) 
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot Mean Cmp Edge", mean, CMP_LO_LIMIT_RAW_CAL, CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		else
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot Mean Cmp Edge", mean, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		AC_Cmp_Skew = Calculate_AC_Cmp_Skew();
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot AC Cmp Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW_CAL, CMP_HI_LIMIT_SKEW_CAL, U_ns, strCommand);
		else
			g_passFlag &= tester->DLog (AUTONUM, "Per Slot AC Cmp Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, strCommand);
	}

    ddp->ClearRelays();
	ddp->SetPatternPinControl( strChannel, DDP_DATA_LOW ); 	// cleanup
	ddp->SetPatternPinControl( strChannel, DDP_DRIVER_ON );
	ddp->SetPatternPinControl( "Allpins", DDP_LOAD_ON );

	if (channel_to_test == (g_max_channel-1)) {
		AC_Cmp_Skew = Calculate_AC_Cmp_Skew();
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
			g_passFlag &= tester->DLog (AUTONUM, "System AC Compare Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW_CAL, CMP_HI_LIMIT_SKEW_CAL, U_ns, "+/- 1nS range");
		else
			g_passFlag &= tester->DLog (AUTONUM, "System AC Compare Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
	} // if channel_to_test

	if (g_passFlag)
		return TEST_PASSED;
	else
		return TEST_FAILED;
} // Ddp_Compare_Edge_Placement