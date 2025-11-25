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

extern "C" TESTAPP_API void SerialInParallelOut() 
{   //Test Program Start 
    // Start writing your test program here.
	STISTATUS status;
  BOOL		running = true;

	ddp->HRAMSetup( DDP_HRAM_FIRST,		//start saving from pattern start
					DDP_HRAM_STORE_CYCLES,	//pattern has 1 vector per cycle
					DDP_HRAM_STORE_ALL );	//hey, it's a demo!

	ddp->HRAMTriggerCycle( 0 );			//start at start of burst

	ddp->ClearFails();

	status = ddp->BurstEnableAt( "SI_PO_PAT" );
	running = ddp->BurstInProgress(NULL);
	
	if (tester->GetParmBool("View Waveform"))
	{
		DDWAVE
	}
	if (tester->GetParmBool("Pattern Debug"))
	{
		DDDEBUG
	}


	unsigned short fails;
	unsigned long count[8],sum = 0,i;
	BOOL failure = ddp->ReadAFL();
	ddp->ReadAFR("IO_Pins",&fails);
	ddp->ReadFailCounter("IO_Pins",count);
	for (i = 0 ; i < 8; i ++)
	{
		sum = sum + count[i];
	}
	tester->DLog(AUTONUM,"Serial In Parallel Out",sum,0,0,U_INT);

}

