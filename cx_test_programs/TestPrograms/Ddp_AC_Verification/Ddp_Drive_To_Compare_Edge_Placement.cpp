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
// | Software Module Name :		Ddp_Drive_To_Compare_Edge_Placement.cpp
// |	Called by:				OTA.cpp
// |
// | Software Modules Used:		DPC_C0_pattern_test.ds ??
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		John Gilday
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
// | xx_Oct-2001    JG  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"

int Ddp_Drive_To_Compare_Edge_Placement(int dlogNumber, short channel_to_test)
{
  char			test_name_buff[128],
				comment_buff[128],
				EdgeDir[10] = "STARTRISE",
				buff[128],
				strDrvChannel[50],
				strCmpChannel[50],
				strCommand[80];
  bool			system = false;
  short 		intSlot,
				intPin;
  int			intStatus = 0,
				skip_drive_to_compare_skew_test = 0,
				mod4channel = 0,
				drv_channel_increment=0;
  double		AC_Cmp_Skew;


  // See if test should be skipped
		skip_drive_to_compare_skew_test = tester->GetModeVarBool (SKIP_DRIVE_TO_COMPARE_EDGE_PLACEMENT_TEST);

	// create test name, comment, and dlog for 1st channel
		if (channel_to_test == 0) {
			sprintf (test_name_buff, "Ddp Drive To Compare Skew Test");
			sprintf (comment_buff, "Error +/- 1 nS");
			TraceMessage (strcat(test_name_buff,"..."), MESSAGE_TYPE_INFO);
			if (skip_drive_to_compare_skew_test) {
				sprintf (comment_buff," SKIPPED");
				TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
				tester->DLog(0, test_name_buff, comment_buff);
				return TEST_SKIPPED;
			} // if GetModeVarBool 
			tester->DLog(0, test_name_buff, comment_buff);
		} // if channel_to_test

	// Skip test if you should
		if (skip_drive_to_compare_skew_test)
			return TEST_SKIPPED;

			// Install DUT Site Load Board
		if (channel_to_test == 0) {
			if (load_board_present(CHAN_JMP) == TEST_ABORTED) {
				return TEST_ABORTED;
			}
		}

	ddp->ClearRelays();
	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
	WaitmSec( 10 );

	// Jumper load board connects every 3rd channel : 1-3,2-4,5-7,6-8,9-11,10-12,13-15,14-16
	mod4channel = channel_to_test % 4;
	if ((mod4channel == 0) || (mod4channel == 1))
		drv_channel_increment = 2;
	else if ((mod4channel == 2) || (mod4channel == 3))
		drv_channel_increment = -2;

	//************** COMPARATOR START & END EDGES **********************
	sprintf(strDrvChannel,"%u",(channel_to_test + 1 + drv_channel_increment));
	sprintf(strCmpChannel,"%u",channel_to_test+1);
	ddp->SetPatternPinControl( strDrvChannel, DDP_DATA_LOW );
	ddp->SetPatternPinControl( strDrvChannel, DDP_DRIVER_ON );
	ddp->SetUserPinControl( strCmpChannel, DDP_DATA_LOW );
	ddp->SetUserPinControl( strCmpChannel, DDP_DRIVER_ON );
//	ddp->SetUserPinControl( strCmpChannel, DDP_DRIVER_OFF );
	WaitmSec( 10 );

	intStatus = cal_find_edges_Cmp( channel_to_test, strCmpChannel, &(gDelays[channel_to_test].CmpStartRise), &(gDelays[channel_to_test].CmpStartFall), &(gDelays[channel_to_test].CmpEndRise), &(gDelays[channel_to_test].CmpEndFall) );
	if (!intStatus) {
		g_passFlag = false;
		return TEST_ABORTED;
	}

	intSlot = channel_to_test / 16;
	intSlot = DPCSlotNum[intSlot];
	sprintf(buff,"%u",intSlot);
	strcpy(strCommand, "Slot ");
	strcat(strCommand, buff);
	strcat(strCommand, ", Cmp Channel ");
	intPin = (channel_to_test % 16) + 1;
	sprintf(buff,"%u",intPin);
	strcat (strCommand, buff);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		if (channel_to_test == 0)
			g_passFlag &= tester->DLog (dlogNumber, "  DrvToCmpStartRise", gDelays[channel_to_test].CmpStartRise, DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		else
			g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpStartRise", gDelays[channel_to_test].CmpStartRise, DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpStartFall", gDelays[channel_to_test].CmpStartFall, DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpEndRise",   gDelays[channel_to_test].CmpEndRise,   DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpEndFall",   gDelays[channel_to_test].CmpEndFall,   DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
	} // if GetModeVarBool
	else {
		if (channel_to_test == 0)
			g_passFlag &= tester->DLog (dlogNumber, "  CmpStartRise", gDelays[channel_to_test].CmpStartRise, DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		else
			g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpStartRise", gDelays[channel_to_test].CmpStartRise, DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpStartFall", gDelays[channel_to_test].CmpStartFall, DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpEndRise",   gDelays[channel_to_test].CmpEndRise,   DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  DrvToCmpEndFall",   gDelays[channel_to_test].CmpEndFall,   DRV_CMP_LO_LIMIT_RAW_CAL, DRV_CMP_HI_LIMIT_RAW_CAL, U_ns, strCommand);
	} // else GetModeVarBool

	intSlot = channel_to_test / 16;
	if (channel_to_test == ((intSlot+1)*16 - 1)) {
		system = false;
		AC_Cmp_Skew = Calculate_AC_Cmp_Skew(channel_to_test,system);

		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
			g_passFlag &= tester->DLog (AUTONUM, "  Per Slot AC DrvToCmp Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW_CAL, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
		else
			g_passFlag &= tester->DLog (AUTONUM, "  Per Slot AC DrvToCmp Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
	} // if channel_to_test

	if (channel_to_test == (g_max_channel-1)) {
		system = true;
		AC_Cmp_Skew = Calculate_AC_Cmp_Skew(channel_to_test,system);
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
			g_passFlag &= tester->DLog (AUTONUM, "  System AC DrvToCompare Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW_CAL, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
		else
			g_passFlag &= tester->DLog (AUTONUM, "  System AC DrvToCompare Skew", AC_Cmp_Skew, CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
	} // if channel_to_test

    ddp->ClearRelays();
	ddp->SetPatternPinControl( strDrvChannel, DDP_DATA_LOW ); 	// cleanup
	ddp->SetPatternPinControl( strDrvChannel, DDP_DRIVER_ON );
	ddp->SetPatternPinControl( "Allpins", DDP_LOAD_ON );

	if (g_passFlag)
		return TEST_PASSED;
	else
		return TEST_FAILED;
} // Ddp_Drive_To_Compare_Edge_Placement