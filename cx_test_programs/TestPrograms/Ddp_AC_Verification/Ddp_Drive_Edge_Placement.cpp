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
// | Software Module Name :		Ddp_Drive_Edge_Placement.cpp
// |	Called by:				Level_2_Tests.cpp & OTA.cpp
// |
// | Software Modules Used:		Level_Tests_User.cpp
// |							TDS510A.cpp
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (974-0217-00)
// |							Dynamic Digital Pin Card  (974-0218-00)
// |
// | Authors:		John Gilday
// |
// | Description:	This module measures AC drive edge placement and calculates
// |				the AC Drive Skew per SEMI Test 10.4.1
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_May-2003    JG Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"
#include "TDS510A.h"

int Ddp_Drive_Edge_Placement(int dlogNumber, short channel_to_test, CHANNEL* edge_Measure_drv)
{

	char			test_name_buff[128],
					comment_buff[128],
					EdgeDir[10] = "STARTRISE";
//					strChannel[50];
	unsigned short	voltage_swing,
					format;
	unsigned int	test_cycle;
//	short			mod4_channel_to_test;
	int				skip_drive_edge_placement_test,
					per_SEMI_Spec;
	double			dblVil = 0.0,
					dblVih = 2.4,
					dblTimeBase = 5.0*1e-9;

	// Get skip test mode variable
	skip_drive_edge_placement_test = tester->GetModeVarBool (SKIP_DRIVE_EDGE_PLACEMENT_TEST);
	if (channel_to_test == 0) {
		// create test name, comment, and dlog for 1st channel
		sprintf (test_name_buff, "Ddp Drive Edge Placement Test");
		sprintf (comment_buff, "Error +/- 1 nS");
		TraceMessage (strcat(test_name_buff,"..."), MESSAGE_TYPE_INFO);
		tester->DLog(0, test_name_buff, comment_buff);
		if (skip_drive_edge_placement_test) {
			sprintf (comment_buff,"TEST SKIPPED");
			TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
			tester->DLog(0, test_name_buff, comment_buff);
			return TEST_SKIPPED;
		} // if skip_drive_edge_placement_test 
		// Locate and reset the Tektronix TDS510A Oscilloscope
		if (InitTds510a(gpib_address) == TEST_ABORTED) {
			sprintf (test_name_buff, "TDS510A Scope I/O error. ABORTING");
			sprintf (comment_buff,"ABORTING");
			tester->SetFailed();
			tester->DLog(0, test_name_buff, comment_buff);
			return TEST_ABORTED;
		}
		// Configure scope for Chan1 to Chan2 Delay Measurement
		if (ConfigTds510aForDelayMeas(gpib_address,dblVil,dblVih,dblTimeBase)== TEST_ABORTED)
			return TEST_ABORTED;
		// Install DUT Site Load Board
		if (load_board_present(DRIVE_PV) == TEST_ABORTED)
			return TEST_ABORTED;
		// Connect channel 1 scope probe to T0_CLK
		if (Move_Scope_Probe (Channel_1_T0, 0)== PBR_CANCEL)
			return TEST_ABORTED;
	} // if channel_to_test
	// Skip test if you should for all other channels
	if (skip_drive_edge_placement_test)
		return TEST_SKIPPED;

	// SEMI mode variable
	per_SEMI_Spec = tester->GetModeVarBool (PER_SEMI_SPEC);
	// SEMI only requires testing of adjacent signal pairs
	// However, we test every channel
	/*
	if (per_SEMI_Spec) {
		mod4_channel_to_test = channel_to_test % 4;
		// If not following the SEMI spec, process all channels.
		// If following the SEMI spec, process the first two of every four channels.
		if (mod4_channel_to_test > 1)
			return TEST_SKIPPED;
	} // if SEMI_Spec
	*/
	// Connect channel 2 scope probe to DPC digital pin
	if (Move_Scope_Probe (Channel_2, channel_to_test)== PBR_CANCEL)
		return TEST_ABORTED;

	for (voltage_swing = _3V;voltage_swing <= _3V;voltage_swing++) {
//	for (voltage_swing = _1V;voltage_swing <= _5V;voltage_swing++) {
		use_Offset_DLog = true;
		if (per_SEMI_Spec && (voltage_swing != _3V))
			continue;

		for (test_cycle = 0;test_cycle < 4;test_cycle++) {

			for (format = rtz_format;format <= manc_format;format++) {
				//	rtz_format  = 0
				//	rto_format  = 1
				//	manc_format = 2
				//	nr_format   = 3	<- TDS Scope can not measure this format

				if (acquire_edge_transitions(dlogNumber, channel_to_test, voltage_swing, test_cycle, format, edge_Measure_drv) == TEST_ABORTED)
					return TEST_ABORTED;

			} // for format
		} // for test_cycle
	} // for voltage_swing

	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
    ddp->ClearRelays();
	ddp->SetPatternPinControl( "Allpins", DDP_LOAD_OFF );

	return TEST_PASSED;

} // Ddp_Drive_Edge_Placement
