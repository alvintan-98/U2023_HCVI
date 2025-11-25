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
// | Software Module Name :		OTA_Tests.cpp
// |	Called by:				Testscape
// |
// | Software Modules Used:		Ddp_Drive_Edge_Placement.cpp
// |							Ddp_Compare_Edge_Placement.cpp
// |							Ddp_Drive_Inp_To_Cmp_Out_Acc.cpp
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (974-0217-00)
// |							Dynamic Digital Pin Card  (974-0218-00)
// |
// | Author:		John Gilday
// |
// | Description:	This module performs an Overall Timing Accuracy(OTA) calculation per
// |				SEMI G80-0200. The OTA calculation is based on measurement results 
// |				obtained from the following software modules:
// |				Ddp_Drive_Edge_Placement.cpp(SEMI Test 10.4.1)
// |				Ddp_Compare_Edge_Placement.cpp(SEMI Test 10.4.2)
// |				Ddp_Drive_Inp_To_Cmp_Out_Acc.cpp(SEMI Test 10.3.1)
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_May-2003    JG  Released
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"
#include "TDS510A.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void OTA_Tests() 
{

	char	test_name_buff[128],
			comment_buff[128];
	bool	abort_OTA_Tests = false;
	short	channel_to_test;
	CHANNEL* edge_Measure_drv = new CHANNEL;
	CHANNEL* edge_Measure_drvtocmp = new CHANNEL;
	CHANNEL* edge_Measure_cmp = new CHANNEL;

	if (g_test_aborted) {
		sprintf (test_name_buff, "OTA Tests SKIPPED. ABORTING");
		sprintf (comment_buff,"ABORTING");
		tester->SetFailed();
		tester->DLog(0, test_name_buff, comment_buff);
		return;
	}

	if (!(tester->SequenceExists("Init_Test"))) {
		sprintf (test_name_buff, "Init_Test absent from the Sequence list");
		sprintf (comment_buff," ABORTING");
		tester->SetFailed();
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	}
	if (!(tester->IsSequenceEnabled("Init_Test"))) {
		sprintf (test_name_buff, "Init_Test must be enabled in the Sequence list");
		sprintf (comment_buff," ABORTING");
		tester->SetFailed();
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	}

	if (!(tester->SequenceExists("End_Test"))) {
		sprintf (test_name_buff, "End_Test absent from the Sequence list");
		sprintf (comment_buff," ABORTING");
		tester->SetFailed();
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	}
	if (!(tester->IsSequenceEnabled("End_Test"))) {
		sprintf (test_name_buff, "End_Test must be enabled in the Sequence list");
		sprintf (comment_buff," ABORTING");
		tester->SetFailed();
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	}

	// Semi Spec Test 10.4.1 -> Drive Input Timing Error Test
	// Enable T0 clock at DUT site
	ddp ->SetDutSite(true);
	data_log_number = 1000;
	for (channel_to_test = 0; channel_to_test < 4; channel_to_test++) {
//	for (channel_to_test = 0; channel_to_test < g_max_channel; channel_to_test++) {
		test_status = Ddp_Drive_Edge_Placement(data_log_number, channel_to_test, edge_Measure_drv);
		if (test_status == TEST_ABORTED){
			tester->SetFailed();
			sprintf (test_name_buff, "OTA Tests ABORTING");
			sprintf (comment_buff,"ABORTING");
			tester->DLog(0, test_name_buff, comment_buff);
			g_test_aborted = true;
			return;
		} // if test_status
		if (test_status == TEST_SKIPPED)
			break;
	} // for channel_to_test
	if (test_status != TEST_SKIPPED)
		Ddp_Drive_Edge_Placement_Statistics(data_log_number, edge_Measure_drv);
	// Disable T0 clock at DUT site
	ddp ->SetDutSite(false);

	// Semi Spec Test 10.3.1 -> Drive Input To Compare Output Timing Error Test
	data_log_number = 32000;
	getTesterPathDelay();
	test_status = Ddp_Drive_Input_To_Compare_Output_Accuracy(data_log_number, edge_Measure_drvtocmp);
	if (test_status == TEST_ABORTED){
		tester->SetFailed();
		sprintf (test_name_buff, "OTA Tests ABORTED");
		sprintf (comment_buff,"ABORTED");
		tester->DLog(0, test_name_buff, comment_buff);
		return;
		g_test_aborted = true;
	} // if test_status

	// Semi Spec Test 10.4.2 -> Compare Output Timing Error Test
	data_log_number = 64000;
	test_status = Ddp_Compare_Edge_Calculation(data_log_number, edge_Measure_drv, edge_Measure_drvtocmp, edge_Measure_cmp);
	if (test_status == TEST_ABORTED){
		tester->SetFailed();
		sprintf (test_name_buff, "OTA Tests ABORTED");
		sprintf (comment_buff,"ABORTED");
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	} // if test_status

	delete (edge_Measure_drv);
	delete (edge_Measure_drvtocmp);
	delete (edge_Measure_cmp);

}

