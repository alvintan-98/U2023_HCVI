/*
 * Copyright (c) 2003 StepTech Inc.
 * All Rights Reserved
 */

// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 
// ADD CHANGE COMMENTS TO AwgHsCommon.h TO UPDATE REVISION DATE AND NUMBER
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "AwgHsbChecker.h"
#include "UilbDutSiteChecker.h" // For trumped_result

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


extern "C" TESTAPP_API CCV_STATE AWGHSB_DutIoTest() 
{   
	UINT slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;

	trumped_result rslt = UilbAwghsbTest(slot);
	bool testPassed = (rslt != Fail_result);
	return testPassed ? CCV_PASSED : CCV_FAILED;

}

