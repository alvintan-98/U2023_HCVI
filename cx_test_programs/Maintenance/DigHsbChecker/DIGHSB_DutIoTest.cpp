// ----------------------------------------------------------------------------------------------------------- 
// TestScape test function file.
// ----------------------------------------------------------------------------------------------------------- 
//  Revision History
//    Date     Author      Description
//   071905   McFarland    New file.
//   051706   Kasiecki     Comment out marker bits test for now (no firmware support)
//   103006   Kasiecki     Support channel I/O tests (still no firmware support for market bits)
// --------------------------------------------------------------------------------------------------------------------
//
// Tests continuity to the DUT site pins for all applicable signals.  This test requires an 
// interconnect load board and a chicklet.
//
// ----------------------------------------------------------------------------------------------------------- 

#include "UilbDutSiteChecker.h"
#include "DigHsbChecker.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE DIGHSB_DutIoTest ()	 // Check DIGHSB connections to the FUSION DUT site
{
	UINT slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;

	trumped_result rslt = UilbDighsbTest(slot);
	BOOL passed = (rslt != Fail_result);
	g_testPassed &= passed;
	return passed ? CCV_PASSED : CCV_FAILED;
}


