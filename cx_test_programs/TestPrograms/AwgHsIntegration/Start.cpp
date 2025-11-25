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

extern "C" TESTAPP_API void Start() 
{   //Test Program Start 
    // Start writing your test program here.

	UINT	slot,
			pin = 1;

	slot = GetSlot();
	if (tester->GParmExists("Channel"))
		pin = tester->GetGParmInt("Channel");


	awghs->StartWaveName(slot,pin,"Sine",0,0,0,AWGHS_TRIGGER_SYNC_1);
	//awghs->Start(slot,pin,0,131072,1);


}

