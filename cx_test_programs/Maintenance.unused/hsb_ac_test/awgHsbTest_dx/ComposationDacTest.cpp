// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "awgHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void ComposationDacTest() 
{   // composation Dac test channel1
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	CString chStr;
	CString str;
	chStr = "Channel 1 ";
	int slot = tester->GetParmInt("SLOT");
	int chan = tester->GetParmInt("CHANNEL");

	if (chan == 2)
	{
		chStr = "Channel 2 ";
	}

	float voltP = -2.1;
	float voltM = -2.1;
	awghsb->SetOffset(slot, chan,voltP);

}

