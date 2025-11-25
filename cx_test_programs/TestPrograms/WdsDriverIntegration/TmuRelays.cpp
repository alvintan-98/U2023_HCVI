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

// test the OVI toggle through high speed digitizer to TMU bus
extern "C" TESTAPP_API void TmuRelays() 
{   //Test Program Start 
    // Start writing your test program here.

	ovi->BoardInit(2);
	dighs->BoardInit(7);

	// Setup OVI to Force Voltage on CH 1
	ovi->SetVoltage(2, OVI_CHAN1, 0.0, 0.025, -0.025, OVI_RANGE_50MA);

	// Gate On OVI
	ovi->GateOn(2);

	// Connect OVI Channel 1 to Analog Bus Line 1
	ovi->ConnectAnalog(2,OVI_CHAN1,OVI_LOCAL);

	// Connect OVI Local Ground Sense (otherwise ~25mV offset!!)
	ovi->ConnectLocalGroundSense(2, VI_RELAY_CLOSE);	

	dighs->Connect(7,1,DIGHS_CONN_ABUS_SE_P,DIGHS_RANGE_MAX_V,DIGHS_FILTER_NONE);
	dighs->TmuConnect(7,1);

	int done = 0;
	tester->StartSequenceRecording("OVI Burst");
	while (done<100)
	{
		ovi->SetVoltage(2,OVI_CHAN1,0.9,0.025,-0.025,OVI_RANGE_50MA);
		tester->SequenceWait(10.0e-6);
		ovi->SetVoltage(2,OVI_CHAN1,0.0,0.025,-0.025,OVI_RANGE_50MA);
		tester->SequenceWait(10.0e-6);
		done++;
	}
	tester->EndSequenceRecording();

	done = 0;
	while (!done)
	{
		tester->StartSequence("OVI Burst");
		tester->WaitForSequencer();
	}

	ovi->BoardInit(2);
	dighs->BoardInit(7);




}

