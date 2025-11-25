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

extern "C" TESTAPP_API void ParallelInSerialOut() 
{   //Test Program Start 
    // Start writing your test program here.
	  STISTATUS		status;					// return code
  BOOL		running = true;
 
  	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLK_FREQ );		//*** master clock frequency ***

//	rc = ddp->PatternLoad( AC299_PATTERN_NAME /*DDPatternLoadSVM*/ );	//default = use LVM
	ddpSetup( SLOW );

	ddp->HRAMSetup( DDP_HRAM_FIRST,		//start saving from pattern start
					DDP_HRAM_STORE_CYCLES,	//pattern has 1 vector per cycle
					DDP_HRAM_STORE_ALL );	//hey, it's a demo!

	ddp->HRAMTriggerCycle( 0 );			//start at start of burst

	ddp->ClearFails();
	status = ddp->BurstEnableAt( "PI_SO_PAT" );		//start pattern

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
	unsigned long count;
	BOOL failure = ddp->ReadAFL();
	ddp->ReadAFR("Q7",&fails);
	ddp->ReadFailCounter("Q7",&count);
	tester->DLog(AUTONUM,"Parallel In Serial Out",count,0,0,U_INT);
}

