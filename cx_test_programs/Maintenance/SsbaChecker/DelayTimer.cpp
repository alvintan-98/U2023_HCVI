// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"             // Ssba Checker includes

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE SSBITimerCheck(UINT slot)
{
	BOOL testPassed = TRUE;
#ifdef WIN32
    const char *DelayName = "SSBA Delay Timer Test";
    tester->DLogTestTitle(DelayName);

    GetXTime();
//    WaitHTime (200000);
    double delayTime = GetXTime();
	testPassed &= tester->DLog(AUTONUM, "SBI Timer Test", delayTime, 0.199, 0.210, U_ms, "", slot, TR_NO_INT);
    GetXTime();
//    WaitXTime (200000);
    delayTime = GetXTime();
	testPassed &= tester->DLog(AUTONUM, "Software Timer Test", delayTime, 0.199, 0.210, U_ms, "", slot, TR_NO_INT);
#endif
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DelayTimer() 
{
  UINT slot = GetSlotNumber();
	if (slot) {
		return SSBITimerCheck(slot);
	}
	return CCV_NOT_RUN;
}

