// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void FAC_ClockTest() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters
// Start writing your test function here.
	bool pass=true;
	int32 val;
	char buff[512];
	const EXPECTED_DCM_LOCK_VALUE = 0x08;
	const EXPECTED_TMMUXSEL_VALUE = 0x00; // For internal clock
//	const EXPECTED_TMMUXSEL_VALUE = 0x1444; // For external clock

    sprintf(buff,"FAC_ClockTest START");
    TraceMessage(buff, MESSAGE_TYPE_TRACE_IN);

	val = fx1->ReadInt32Register(_FCDCM);
    if (val != EXPECTED_DCM_LOCK_VALUE) {
		pass = false;
        sprintf(buff, "FAC DCL lock ERROR, _FCDCM = %x, expected %x", val, EXPECTED_DCM_LOCK_VALUE);
        TraceMessage(buff, MESSAGE_TYPE_ERROR);
    }

	val = fx1->ReadInt32Register(TMMUXSEL, 0)[1];
    if (val != EXPECTED_TMMUXSEL_VALUE) {
		pass = false;
        sprintf(buff, "Pin 0 TMMUXSEL ERROR, TMMUXSEL = %x, expected %x", val, EXPECTED_TMMUXSEL_VALUE);
        TraceMessage(buff, MESSAGE_TYPE_ERROR);
    }

	//WRITE OUT DLOG
    if (pass==false)
    {
        tester->SetFailed();
	    sprintf (buff, "FAC_ClockTest FAILED");
        tester->DLog(AUTONUM, buff, 0, U_INT);
    }
    else
    {
        sprintf (buff, "FAC_ClockTest PASSED");
        tester->DLog(AUTONUM, buff, 1, U_INT);
    }
	
    sprintf(buff,"FAC_ClockTest DONE");
    TraceMessage(buff, MESSAGE_TYPE_TRACE_OUT);
    pass=true;
}

