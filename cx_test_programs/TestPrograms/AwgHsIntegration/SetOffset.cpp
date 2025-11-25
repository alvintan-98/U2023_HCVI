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

extern "C" TESTAPP_API void SetOffset() 
{   //Test Program Start 
    // Start writing your test program here.
	float volt = 0.0;
	awghs->SetOffset(GetSlot(),AWGHS_CHAN_1,volt);
	awghs->SetOffset(GetSlot(),AWGHS_CHAN_2,volt);
	awghs->SetOffset(GetSlot(),AWGHS_CHAN_DUAL,volt);
	

}

