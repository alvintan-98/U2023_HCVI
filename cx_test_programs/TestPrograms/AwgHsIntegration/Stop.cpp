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

extern "C" TESTAPP_API void Stop() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT slot;

	slot = GetSlot();

	awghs->Stop(slot,AWGHS_CHAN_1);
	awghs->Stop(slot,AWGHS_CHAN_2);

}

