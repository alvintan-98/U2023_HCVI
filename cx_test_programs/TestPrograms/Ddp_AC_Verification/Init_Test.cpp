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
// | Software Module Name :		Init_Test.cpp
// |	Called by:				Testscape
// |
// | Software Modules Used:		Level_Tests_User.cpp
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (974-0217-00)
// |							Dynamic Digital Pin Card  (974-0218-00)
// |
// | Author:		John Gilday
// |
// | Description:	This module locates and resets the sequencer and the pin
// |				card. It reads their eproms, sets up master clock, maps the
// |				pin cards and their channels, loads the pattern file, checks
// |				the state of the mode variables, It initializes levels and delays.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_May-2003    JG  Released
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool			g_test_aborted = false,
				use_Offset_DLog = true;
short			test_status = TEST_PASSED;
int				data_log_number,
				gpib_address = INTADDRGPIB,
				g_max_channel = 16*dpc_count,
				g_num_errors = 0,
				g_passFlag = true,
				g_DLogNumber,
				DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
double			g_tester_path_delay = 0.0;
all_delays		gDelays[MAX_CHAN];
edge_skew		edges;
pts_on_edge		perChan_num_fails_array[MAX_CHAN/2];


extern "C" TESTAPP_API void Init_Test() 
{
	char	test_name_buff[128],
			comment_buff[128],
			version_buff[128];

	tester->DLog (0, "Ddp_AC_Verification", INVALID_FLOAT, U_NULL, "STARTED");
	sprintf (version_buff,DDP_AC_VERIFICATION_VERSION_NUMBER);
	tester->DLog(0,"Ddp_AC_Verification Revision #",version_buff);

	//Locate and reset the sequencer and all pin cards
	test_status = ddp->Init();

	// Abort if 1 Sequencer and 1-16 Pin Cards are not present
	if (test_status == STISTATUS_ERROR)
	{
		sprintf (test_name_buff, "1 Sequencer & 1-16 DPCs are required. ABORTING");
		sprintf (comment_buff,"ABORTING");
		tester->SetFailed();
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	}

	// Intialize the sequencer and pin cards to a default state
	// Abort if hardware can not be initialized
	if (Init_AC_Verification () == TEST_ABORTED)
	{
		sprintf (test_name_buff, "Error during hardware initialization. ABORTING");
		sprintf (comment_buff,"ABORTING");
		tester->SetFailed();
		tester->DLog(0, test_name_buff, comment_buff);
		g_test_aborted = true;
		return;
	}

	// Initialize the delays, levels, and format
	dd_init();
	// Initializes the gDelays array
	Init_AC_Verification_arrays ();

}

