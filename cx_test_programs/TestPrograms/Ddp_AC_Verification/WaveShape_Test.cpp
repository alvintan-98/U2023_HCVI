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

extern "C" TESTAPP_API void WaveShape_Test() 
{
	
	char	test_name_buff[128],
			comment_buff[128];
	short	i,
			channel_to_test;

	test_aborted = false;



	static const TESTCONTROL waveshape_test[] =		 // Test Name, dlogNumber, Test Pointer
	{
		{"Ddp Drive WaveShape",	3000, Ddp_Drive_WaveShape},
		0
	}; // End of function array

	if (abort_all_tests) {
		sprintf (test_name_buff, "WaveShape Test SKIPPED");
		sprintf (comment_buff," SKIPPED");
		tester->DLog(data_log_number, test_name_buff, comment_buff);
		return;
	}

//desk_debug
//		test_status = Init_AC_Verification();
//		if (test_status == TEST_ABORTED)
//			return;
//desk_debug ^
		Init_AC_Verification_arrays();

//desk_debug
//  g_max_channel = 2;
//desk_debug ^

		// Enable T0, A0, & A1 clocks at DUT site
		ddp ->SetDutSite(true);

	// Semi Spec Level 2 Test Control Loop
		if (!skip_all_level2_tests()) {
//			test_status = init_scope_and_find_load_board();
			if (test_status == TEST_PASSED){
				test_aborted = false;
				for (channel_to_test = 0; channel_to_test < g_max_channel; channel_to_test++) {
					i = 0;
					while ( true ) {
						if (waveshape_test[i].f_name == 0x00000000)
							break;
						data_log_number = waveshape_test[i].dlogNumber;
						test_status = (*waveshape_test[i].test)(data_log_number, channel_to_test);
						if (test_status == TEST_ABORTED){
							test_aborted = true;
							break;
						} // if test_status
						if (test_status == 0) {
							g_passFlag = false;
						} // if test_status
						i++;
					} // while true
					if (test_aborted)
						break;
				} // for i
			} // test_status
			// Disable T0, A0, & A1 clocks at DUT site
			ddp ->SetDutSite(false);
		} // skip_all_level2_tests

}

