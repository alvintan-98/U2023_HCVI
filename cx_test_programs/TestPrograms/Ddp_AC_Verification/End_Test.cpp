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
// | Software Module Name :		End_Test.cpp
// |	Called by:				Testscape
// |
// | Software Modules Used:		None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (974-0217-00)
// |							Dynamic Digital Pin Card  (974-0218-00)
// |
// | Author:		John Gilday
// |
// | Description:	This module produces a Pass/Fail DLog based on the state of
// |				global variables : g_test_aborted, and g_passFlag
// |				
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

extern "C" TESTAPP_API void End_Test() 
{
	
	if (g_test_aborted == true) {
		tester->SetFailed();
		tester->DLog(0,"Ddp_AC_Verification -> ABORTED","ABORTED");
		return;
	}

	if (g_passFlag == false)
	{
		tester->SetFailed();
		tester->DLog(0,"Ddp_AC_Verification Failed","FAILED");
	}
	else
		tester->DLog(0,"Ddp_AC_Verification Passed","PASSED");
	
}

