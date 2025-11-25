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

extern "C" TESTAPP_API void TestGPIB() 
{   //Test Program Start 
    // Start writing your test program here.
	BOOL		gate,
				modulation;
	double		frequency,
				level,
				timeOutValue;
	char		modelStr[128];
	short		isThere;
	
	gpib->SetEmulating(FALSE);
	// sme->SetEmulating(FALSE);

	gpib->BoxInit(0);
	gpib->


	// URV5 regression testing
	meterMan->BoxInit(9);
	meterMan->BoxInit(22);

	level = meterMan->MeasureDbmURV5(9);
	level = meterMan->MeasureVoltageDC34401A(22,1.0,0.001);
	level = meterMan->MeasureDbmURV5(9);
	level = meterMan->MeasureDbmURV5(9);
	level = meterMan->MeasureDbmURV5(9);

	timeOutValue = 1.0;
	gpib->BoxInit(0);
	gpib->SendDeviceClear(TRUE,0);
	gpib->RemoteEnable(TRUE);
	BOOL timeOut = gpib->TimeOutFlagState(23);

	gpib->DeviceListening(22,&isThere);
	gpib->SetTimeOut(22,timeOutValue);

	gpib->PollStatusRegister(22,modelStr);
	gpib->SendDeviceClear(FALSE,22);
	
	
	// gpib->SendTrigger(22);
	gpib->Talk(22,"*IDN?");
	gpib->Listen(22,modelStr,127);

	gpib->Talk(23,"*IDN?");
	gpib->Listen(23,modelStr,127);

	timeOut = gpib->TimeOutFlagState(23);
	timeOut = gpib->TimeOutFlagState(23);

	gpib->Talk(23,"*IDN?");
	gpib->Listen(23,modelStr,127);
	timeOut = gpib->TimeOutFlagState(23);

	gpib->TalkNoEoi(22,"*RS",strlen("*RS"));
	gpib->Talk(22,"T;*CLS",strlen("T;*CLS"));
	gpib->Talk(22,"*IDN?",strlen("*IDN?"));
	gpib->Listen(22,modelStr,127);
	timeOut = gpib->TimeOutFlagState(22);

	gpib->TalkNoEoi(22,"*RS");
	gpib->Talk(22,"T;*CLS");
	gpib->Talk(22,"*IDN?");
	gpib->Listen(22,modelStr,127);
	timeOut = gpib->TimeOutFlagState(22);

}

