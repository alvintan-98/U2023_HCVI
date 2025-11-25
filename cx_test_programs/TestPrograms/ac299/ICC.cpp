// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "ac299.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void ICC() 
{   //Test Program Start 
    // Start writing your test program here.
	STISTATUS	status;
	double			result;
	bool				running = true;
	float VccVoltage;

	VccVoltage = tester->GetParmFloat("Vcc Voltage");
  
	status = ddp->PatternLoad( AC299_PATTERN_NAME );	//default = use LVM
	ddpSetup( SLOW ); 

	ovi->Connect("Vcc",VI_REMOTE);
	ovi->SetVoltage("Vcc",VccVoltage,1 mA,-1 mA);
	ovi->GateOn("Vcc");
	
	tester->WaitmSec(50);
//	tester->WaitmSec(100);

	status = ddp->BurstEnableAt( "KEEPALIVE" );		// used to establish keepalive states
//	while (ddp->BurstInProgress( NULL ) != TRUE)
//	{
//		Sleep(1);
//	}

	//Sleep(5);
	result = ovi->MeasureAverageCurrent("Vcc",10);

	tester->DLog("ICC Current",result);
}
 
