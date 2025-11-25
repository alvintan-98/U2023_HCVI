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

extern "C" TESTAPP_API void SetRange() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	slot,
			pin;

	AWGHS_RANGE eRange=AWGHS_RANGE_1V;
	double		dRange=0.0;

	slot = GetSlot();

	if (tester->GParmExists("Channel"))
		pin = tester->GetGParmInt("Channel");


	if (tester->ParmExists("EnumRange"))
		eRange = (AWGHS_RANGE) tester->GetParmInt("EnumRange");

	if (tester->ParmExists("FloatRange"))
		dRange = tester->GetParmInt("FloatRange");


	if (dRange == 0.0)
		awghs->SetRange(slot,pin,eRange);
	else
		awghs->SetRange(slot,pin,dRange);

	/*
	awghs->SetRange(GetSlot(),AWGHS_CHAN_1,0.2);
	awghs->SetRange(GetSlot(),AWGHS_CHAN_2,0.2);
	awghs->SetRange(GetSlot(),AWGHS_CHAN_1,AWGHS_RANGE_1V);
	awghs->SetRange(GetSlot(),AWGHS_CHAN_2,AWGHS_RANGE_1V);
	awghs->SetRange(GetSlot(),AWGHS_CHAN_1,AWGHS_RANGE_NONE);
	awghs->SetRange(GetSlot(),AWGHS_CHAN_2,AWGHS_RANGE_NONE);

	awghs->SetRange(slot,pin,1.0);
	*/

}

