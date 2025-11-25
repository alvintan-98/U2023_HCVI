// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"
#include "TDS510A.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Level_2_Tests() 
{

	char			test_name_buff[128],
					comment_buff[128];
	short			i,
					channel_to_test;
	CHANNEL*		edge_Measure_drv = new CHANNEL;

	struct TESTCONTROL {
		char		   *f_name;										// Test name
		int 			dlogNumber; 								// DataLog test number
		int (*test)(int dlogNumber, short channel_to_test, CHANNEL* edge_Measure_drv);	// Test (pointer) to invoke
	};

	static const TESTCONTROL SEMI_level2_tests[] =		 // Test Name, dlogNumber, Test Pointer
	{
		{"Ddp Drive Edge Placement",		1000, Ddp_Drive_Edge_Placement},
		0
	}; // End of function array

	if (g_test_aborted) {
		sprintf (test_name_buff, "Level 2 Tests SKIPPED. ABORTING");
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

	// Semi Spec Level 2 Test Control Loop
	// Enable T0 clock at DUT site
	ddp ->SetDutSite(true);
	for (channel_to_test = 0; channel_to_test < g_max_channel; channel_to_test++) {
		i = 0;
		while ( true ) {
			if (SEMI_level2_tests[i].f_name == 0x00000000)
				break;
			data_log_number = SEMI_level2_tests[i].dlogNumber;
			data_log_number = data_log_number + channel_to_test * 120;
			test_status = (*SEMI_level2_tests[i].test)(data_log_number, channel_to_test, edge_Measure_drv);
			if (test_status == TEST_ABORTED){
				tester->SetFailed();
				sprintf (test_name_buff, "Level2 Tests ABORTING");
				sprintf (comment_buff,"ABORTING");
				tester->DLog(0, test_name_buff, comment_buff);
				g_test_aborted = true;
				return;
			} // if test_status
			i++;
		} // while true
	} // for i
	data_log_number = SEMI_level2_tests[0].dlogNumber;
	Ddp_Drive_Edge_Placement_Statistics(data_log_number, edge_Measure_drv);
	// Disable T0 clock at DUT site
	ddp ->SetDutSite(false);

	delete (edge_Measure_drv);

}

