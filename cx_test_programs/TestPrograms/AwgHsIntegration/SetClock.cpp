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

extern "C" TESTAPP_API void SetClock() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT slot;
	AWGHS_CLKSEL	clkSelect;
	double			frequency;

	slot = GetSlot();
	if (tester->ParmExists("Frequency"))
		frequency = tester->GetParmFloat("Frequency");
	if (tester->ParmExists("ClkSelect"))
		clkSelect = (AWGHS_CLKSEL) tester->GetParmInt("ClkSelect");


	awghs->SetClock(slot,clkSelect,frequency);

}

