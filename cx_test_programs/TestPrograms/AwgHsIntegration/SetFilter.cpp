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

extern "C" TESTAPP_API void SetFilter() 
{   //Test Program Start 
    // Start writing your test program here.

	UINT	slot,
			pin;

	AWGHS_FILTER	eFilter=AWGHS_FILTER_WIDEBAND;
	double			dFilter=0.0;

	slot = GetSlot();

	if (tester->GParmExists("Channel"))
		pin = tester->GetGParmInt("Channel");

	if (tester->ParmExists("EnumFilter"))
		eFilter = (AWGHS_FILTER) tester->GetParmInt("EnumFilter");

	if (tester->ParmExists("FloatFilter"))
		dFilter = tester->GetParmInt("FloatFilter");

	if (dFilter == 0.0)
		awghs->SetFilter(slot,pin,eFilter);
	else
		awghs->SetFilter(slot,pin,dFilter);


/*
	awghs->SetFilter(GetSlot(),AWGHS_CHAN_1,5E6);
	awghs->SetFilter(GetSlot(),AWGHS_CHAN_2,10E6);
	awghs->SetFilter(GetSlot(),AWGHS_CHAN_1,10.1E6);
	awghs->SetFilter(GetSlot(),AWGHS_CHAN_2,22E6);
	awghs->SetFilter(GetSlot(),AWGHS_CHAN_1,25E6);
	awghs->SetFilter(GetSlot(),AWGHS_CHAN_2,AWGHS_FILTER_WIDEBAND);
*/
}

