// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DcvMeter.h"
#include "AwgHsbVerify.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API CCV_STATE CleanUpVerify() 
{
	//UINT slot = GetSlotNumber();

	if ( !g_initialized) {
		g_ccvStatus = CCV_ABORTED;
	} else if ( !g_passFlag) {
		g_ccvStatus = CCV_FAILED;
	} else if (! tester->IsSequenceEnabled("Verify")) {
		g_ccvStatus = CCV_INCOMPLETE;
	} else {
		g_ccvStatus = CCV_PASSED;
    }
	
	// reset meter
    g_dcv_meter->meter_reset();

	return g_ccvStatus;
}

