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
// | Software Module Name :		Ddp_Compare_Edge_Placement.cpp
// |	Called by:				Level_1_Tests.cpp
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
// | xx_May-2003    JG  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"

int Ddp_Compare_Edge_Placement(int dlogNumber, short channel_to_test, CHANNEL* edge_Measure)
{
	char	test_name_buff[128],
			comment_buff[128],
			EdgeDir[10] = "STARTRISE",
			strCmpChannel[50];
	bool	system = false;
	int		intStatus = 0,
			skip_comparator_skew_test = 0;

	// See if test should be skipped
//	skip_comparator_skew_test = tester->GetModeVarBool (SKIP_COMPARE_EDGE_PLACEMENT_TEST);
	if (channel_to_test == 0) {
		// create test name, comment, and dlog for 1st channel
		sprintf (test_name_buff, "Ddp Compare Edge Placement Test");
		sprintf (comment_buff, "Error +/- 1 nS");
		TraceMessage (strcat(test_name_buff,"..."), MESSAGE_TYPE_INFO);
		tester->DLog(0, test_name_buff, comment_buff);
		if (skip_comparator_skew_test) {
			sprintf (comment_buff,"TEST SKIPPED");
			TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
			tester->DLog(0, test_name_buff, comment_buff);
			return TEST_SKIPPED;
		} // if GetModeVarBool 
		// Install DUT Site Load Board
		if (load_board_present(AC_CAL_LOAD) == TEST_ABORTED)
			return TEST_ABORTED;
	} // if channel_to_test
	// Skip test if you should for all other channels
	if (skip_comparator_skew_test)
		return TEST_SKIPPED;

	ddp->ClearRelays();
	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );	 // to the Super Node
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
	ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
	sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
	WaitmSec( 10 );

	//************** COMPARATOR START & END EDGES **********************
	sprintf(strCmpChannel,"%u",channel_to_test+1);		// Channel Under Test 
	ddp->SetUserPinControl( strCmpChannel, DDP_DATA_LOW );		// Channel Under Test
	ddp->SetUserPinControl( strCmpChannel, DDP_DRIVER_ON );
	WaitmSec( 10 );

	intStatus = cal_find_edges_Cmp( channel_to_test, strCmpChannel, &(gDelays[channel_to_test].CmpStartRise), &(gDelays[channel_to_test].CmpStartFall), &(gDelays[channel_to_test].CmpEndRise), &(gDelays[channel_to_test].CmpEndFall) );
	if (!intStatus)
		return TEST_ABORTED;

    ddp->ClearRelays();
	ddp->SetPatternPinControl( strCmpChannel, DDP_DATA_LOW ); 	// cleanup
	ddp->SetPatternPinControl( strCmpChannel, DDP_DRIVER_ON );
	ddp->SetPatternPinControl( "Allpins", DDP_LOAD_ON );

	return TEST_PASSED;

} // Ddp_Compare_Edge_Placement