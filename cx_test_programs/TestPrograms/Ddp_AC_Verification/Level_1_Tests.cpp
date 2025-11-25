// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern "C" TESTAPP_API void Level_1_Tests() 
{

	char	test_name_buff[128],
			comment_buff[128];
	short	i,
			channel_to_test;
	CHANNEL* edge_Measure = new CHANNEL;
	CHANNEL* edge_Measure_drvtocmp = new CHANNEL;

	struct TESTCONTROL {
		char		   *f_name;										// Test name
		int 			dlogNumber; 								// DataLog test number
		int (*test)(int dlogNumber, short channel_to_test, CHANNEL* edge_Measure);	// Test (pointer) to invoke
	};


	static const TESTCONTROL SEMI_level1_tests[] =	// Test Name, dlogNumber, Test Pointer
	{
		{"Ddp Compare Edge Placement",	64000, Ddp_Compare_Edge_Placement},
		0
	}; // End of function array

    if (g_test_aborted) {
		sprintf (test_name_buff, "Level 1 Tests SKIPPED. ABORTING");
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

	// Semi Spec Test 10.3.1 -> Timing Linearity Test
	data_log_number = 32000;
	getTesterPathDelay();
	test_status = Ddp_Drive_Input_To_Compare_Output_Accuracy(data_log_number, edge_Measure_drvtocmp);
	if (test_status == TEST_ABORTED){
		tester->SetFailed();
		sprintf (test_name_buff, "Level1 Tests ABORTED");
		sprintf (comment_buff,"ABORTED");
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	} // if test_status

	// Semi Spec Level 1 Test Control Loop
	for (channel_to_test = 0; channel_to_test < g_max_channel; channel_to_test++) {
		i = 0;
		while ( true ) {
			if (SEMI_level1_tests[i].f_name == 0x00000000)
				break;
			data_log_number = SEMI_level1_tests[i].dlogNumber;
			test_status = (*SEMI_level1_tests[i].test)(data_log_number, channel_to_test, edge_Measure);
			if (test_status == TEST_ABORTED){
				tester->SetFailed();
				sprintf (test_name_buff, "Level1 Tests ABORTING");
				sprintf (comment_buff,"ABORTING");
				tester->DLog(0, test_name_buff, comment_buff);
				g_test_aborted = true;
				return;
			} // if test_status
			i++;
		} // while true
	} // for i

	delete (edge_Measure);
	delete (edge_Measure_drvtocmp);

}


