// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "AwgHsIntegration.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void SetDcOutput() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	slot;
	float	value = 0.0f;

	slot = GetSlot();

	if (tester->ParmExists("VoltageSet"))
		value = tester->GetParmFloat("VoltageSet");

	
	tester->TraceMode(TRACE_MODE_IMMEDIATE,(MESSAGE_FILTER_STEPBUS|MESSAGE_FILTER_ALL));
	awghs->SetDcOutput(slot,AWGHS_CHAN_1,value);
	awghs->SetDcOutput(slot,AWGHS_CHAN_2,value);
	awghs->SetDcOutput(slot,AWGHS_CHAN_DUAL,value);
	tester->TraceMode(TRACE_MODE_IMMEDIATE,MESSAGE_FILTER_ALL);
}

