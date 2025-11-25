/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "TDS510A.h"
#include "Ddp_AC_Verify.h"


#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


DWORD procId;			// needed to connect to the plotter

// GLOBAL's
  int				DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
  int				dlogNumber;
  int				g_passFlag = 1;
  int				g_max_channel;
  all_delays		gDelays[MAX_CHAN];
  all_waveshapes	gWaveShapes[MAX_CHAN];
  edge_skew			edges;
  int				DSQSlot = 0;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;			// Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	ddp->Init ();
} // InitializeSystem

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    for (int i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
        if (! DSQSlot)
            if (dsq->IsDsq(i))
                DSQSlot = i;
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.

// Main Test Program Start 
  BOOL			test_aborted = false;
  char			buff[128];
  short			i,
				channel_to_test;
  int			data_log_number,
				test_status;

  static const TESTCONTROL semi_level1_tests[] =		 // Test Name, dlogNumber, Test Pointer
  {
	  {"Ddp Compare Edge Placement",	2000, Ddp_Compare_Edge_Placement},
	  0
  }; // End of function array

  static const TESTCONTROL semi_level2_tests[] =		 // Test Name, dlogNumber, Test Pointer
  {
	  {"Ddp Drive Edge Placement",		1000, Ddp_Drive_Edge_Placement},
	  {"Ddp Driver WaveShape",	3000, Ddp_Driver_WaveShape},
	  0
  }; // End of function array

//desk_debug
//		test_status = Init_AC_Verify();
//		if (test_status == TEST_ABORTED)
//			return;
//desk_debug ^
		Init_AC_Verify_arrays();

		g_max_channel = 16*dpc_count;

//desk_debug
  g_max_channel = 2;
//desk_debug ^
	// Semi Spec Level 1 Test Control Loop
		if (!skip_all_level1_tests()) {
			test_aborted = false;
			for (channel_to_test = 0; channel_to_test < g_max_channel; channel_to_test++) {
				i = 0;
				while ( true ) {
					if (semi_level1_tests[i].f_name == 0x00000000)
						break;
					data_log_number = semi_level1_tests[i].dlogNumber;
					test_status = (*semi_level1_tests[i].test)(data_log_number, channel_to_test);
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
		} // skip_all_level1_tests

	// Semi Spec Level 2 Test Control Loop
		if (!skip_all_level2_tests()) {
			test_status = init_scope_and_find_load_board();
			if (test_status == TEST_PASSED){
				test_aborted = false;
				for (channel_to_test = 0; channel_to_test < g_max_channel; channel_to_test++) {
					i = 0;
					while ( true ) {
						if (semi_level2_tests[i].f_name == 0x00000000)
							break;
						data_log_number = semi_level2_tests[i].dlogNumber;
						test_status = (*semi_level2_tests[i].test)(data_log_number, channel_to_test);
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
			ddp ->SetDutSite(false);	// Disable T0, A0, & A1 clocks at DUT site
		} // skip_all_level2_tests


/*
	Ddp_Driver_Skew(channel_to_test);

	// Ddp_Comparator_Skew init
		ddp->SetPatternPinControl( "Allpins", DDP_LOAD_OFF );
		intStatus = Move_Channel_Probe (Jumper_1, 0);
		if (intStatus == PBR_CANCEL) return;
		dlogNumber = 300;
		sprintf (buff,"Error +/- 1 nS");
		tester->DLog (dlogNumber, "Starting to Measure CMP Edges",buff);
	Ddp_Comparator_Skew(channel_to_test);
*/
/*
	Align_To_Channel1();
	Summary_Math();
	DataLog_The_Results();
*/
	if (g_passFlag == 0) {
	  tester->SetFailed();
	  strcpy(buff,"AC Board Verification Finished but FAILED");
	  TraceMessage (buff, MESSAGE_TYPE_ERROR);
	  tester->DLog (dlogNumber, "DDp_AC_Verify", INVALID_FLOAT, U_NULL, "FINISHED");
	} // if g_test_failed
	else {
	  strcpy(buff,"AC Board Verification Finished and PASSED");
	  TraceMessage (buff, MESSAGE_TYPE_INFO);
	  tester->DLog (dlogNumber, "DDp_AC_Verify", INVALID_FLOAT, U_NULL, "FINISHED");
	} // else g_test_failed

	return;

} // RunTest

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
} // EndTest

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
} // UnLoadTest

