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

extern "C" TESTAPP_API void TestSmeQuery() 
{   //Test Program Start 
    // Start writing your test program here.
	BOOL		gate,
				modulation;
	double		frequency,
				level;
	char		modelStr[128];
	UINT		box;
	short		isThere;
	
	gpib->SetEmulating(FALSE);
	// sme->SetEmulating(FALSE);


	gpib->BoxInit(0);
	gpib->SendDeviceClear(TRUE,0);
	gpib->RemoteEnable(TRUE);

	isThere = 0;
	for (box=1; box < 31; box++)
	{
		gpib->DeviceListening(box,&isThere);
		if (isThere)
			break;
	}
	if (isThere && box < 31)
	{
		gpib->Talk(box,":SYST:COMM:GPIB:ADDR 12");
		box = 12;
	}

	gpib->Talk(box,"*IDN?");
	gpib->Listen(box,modelStr,127);


	box = 5;
	sme->FindSme(box);
	sme->BoxInit(box);
	StiSmeBox *thisBox = sme->GetSmeBox(box);
	frequency=thisBox->GetFreqShadow();
	sme->QueryModel(box,modelStr);
	sme->QueryFrequency(box,&frequency);
	frequency=thisBox->GetFreqShadow();

	sme->QueryLevel(box,&level);
	sme->QueryRfGateState(box,&gate);
	sme->QueryModulation(box,&modulation);


	sme->SetOutput(box,123456789.0,1.11f);
	frequency=thisBox->GetFreqShadow();

	sme->GateOff(box);
	sme->GateOn(box);
	sme->QueryFrequency(box,&frequency);
	sme->QueryLevel(box,&level);
	sme->QueryRfGateState(box,&gate);

	gpib->Talk(12,":SOUR:DM:DLIST:FREE?");
	gpib->Listen(12,modelStr,127);

	
}

