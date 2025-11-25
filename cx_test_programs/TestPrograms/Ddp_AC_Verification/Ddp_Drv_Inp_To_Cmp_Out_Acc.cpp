// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2003 StepTech Inc.
// |
// | Test Program Name:			Ddp AC Verification Program for Dynamic Digital Subsystem
// |							Pin Card and Sequencer Card
// |
// | Software Module Name :		Ddp_Drive_Inp_To_Cmp_Out_Acc.cpp
// |	Called by:				OTA_Tests.cpp
// |							Level_1_Tests.cpp
// |
// | Software Modules Used:		Level_Tests_User.cpp
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (974-0217-00)
// |							Dynamic Digital Pin Card (974-0218-00)
// |							Dynamic Digital Chan Jmp Load Board (974-0272-00)
// |
// | Author:		John Gilday
// |
// | Description:	This module performs SEMI Test 10.3.1 : Timing Linearity
// |				Test. This test follows the algorithm specified in section
// |				10.3.3 of SEMI G80-0200.
// |				Exceptions: use cycle resolution = 10nS
// |							skip 3 * min_cycle, 10 * min_cycle
// |							substitute compare window for compare edge
// |							substitute MANC format for SBC format
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_May-2003    JG  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"

int Ddp_Drive_Input_To_Compare_Output_Accuracy(int dlogNumber, CHANNEL* edge_Measure_drvtocmp)
{
	char			test_name_buff[128],
					comment_buff[128];
	int				skip_drive_to_compare_edge_placement = 0,
					intStatus = 0;
	unsigned short	voltage_swing,
					direction,
					format;
	unsigned int	test_cycle;

	// Get skip test mode variable
	skip_drive_to_compare_edge_placement = tester->GetModeVarBool (SKIP_DRIVE_TO_COMPARE_EDGE_PLACEMENT);
	// create test name, comment, and dlog for 1st channel
	sprintf (test_name_buff, "Ddp Drive To Compare Edge Placement Test");
	sprintf (comment_buff, "Error +/- 2 nS");
	TraceMessage (strcat(test_name_buff,"..."), MESSAGE_TYPE_INFO);
	tester->DLog(0, test_name_buff, comment_buff);
	if (skip_drive_to_compare_edge_placement) {
		sprintf (comment_buff," TEST SKIPPED");
		TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
		tester->DLog(0, test_name_buff, comment_buff);
		return TEST_SKIPPED;
	} // if skip_drv_inp_to_cmp_out_acc 
	tester->DLog(0, test_name_buff, comment_buff);

	// Install DUT Site Load Board
	if (load_board_present(CHAN_JMP) == TEST_ABORTED)
		return TEST_ABORTED;

	ddp->ClearRelays();
	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	WaitmSec( 10 );

	// Data Collection
	for (voltage_swing = _3V;voltage_swing <= _3V;voltage_swing++) {
//	for (voltage_swing = _1V;voltage_swing <= _5V;voltage_swing++) {

		// Within each slot, the Chan Jmp Load Board connects every 3rd channel : 1-3,2-4,5-7,6-8,9-11,10-12,13-15,14-16
		// Pin pairs can be viewed in the 'Verification.ds' file
		for (direction = B_Group_drv_and_A_Group_cmp;direction <= A_Group_drv_and_B_Group_cmp;direction++) {

//			for (test_cycle = 0;test_cycle < 503;test_cycle++) {
			for (test_cycle = 0;test_cycle < 30;test_cycle++) {

				for (format = rtz_format;format <= nr_format;format++) {
					//	rtz_format  = 0
					//	rto_format  = 1
					//	manc_format = 2
					//	nr_format   = 3

					if (find_edge_transitions(voltage_swing, direction, test_cycle, format, edge_Measure_drvtocmp)== TEST_ABORTED)
						return TEST_ABORTED;

				} // for format
			} // for test_cycle
		} // for direction
	} // for voltage_swing

	// Data Processing
	intStatus = Ddp_DrvToCmp_Edge_Placement_Statisics(edge_Measure_drvtocmp);
	if (test_status == TEST_ABORTED)
	return TEST_ABORTED;

	// Restore the initial conditions
	dd_init();
	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_OFF );
    ddp->ClearRelays();

	return TEST_PASSED;

} // Ddp_Drive_Input_To_Compare_Output_Accuracy




