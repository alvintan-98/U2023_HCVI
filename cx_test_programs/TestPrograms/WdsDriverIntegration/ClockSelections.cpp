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

extern "C" TESTAPP_API void ClockSelections() 
{   //Test Program Start 
    // Start writing your test program here.

	UINT			thisSlot;
	char			*message;
	DIGHS_CLKSEL	thisClock;
	double			thisFreq;

	message = new char[128];

	thisSlot = tester->GetGParmInt("Slot");

	if (dighs->IsDigHs(thisSlot))
	{
		dighs->BoardInit(g_firstBoardSlot,FALSE);
		thisClock = (DIGHS_CLKSEL) tester->GetParmInt("Clock");
		thisFreq = tester->GetParmFloat("SampleFreq");
		dighs->SetClock(g_firstBoardSlot,thisClock,thisFreq);

	}
	else
	{
		sprintf(message,"DIGHS Not Detected at Slot %d",thisSlot);
		tester->DLog(AUTONUM,message);
	}
	delete[] message;
}

