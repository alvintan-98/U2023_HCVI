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

extern "C" TESTAPP_API void ParallelInSerialOutDsar() 
{   //Test Program Start 
    // Start writing your test program here.

  unsigned short	dsr_data[2] = {0xC3, 0x7E};
  unsigned short	dar_data[2];

  STISTATUS status;					// return code
  BOOL		running = true;

  	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLK_FREQ );		//*** master clock frequency ***

	status = ddp->PatternLoad( AC299_PATTERN_NAME /*DDPatternLoadSVM*/ );	//default = use LVM
	ddpSetup( SLOW );

	ddp->HRAMSetup( DDP_HRAM_FIRST,		//start saving from pattern start
					DDP_HRAM_STORE_CYCLES,	//pattern has 1 vector per cycle
					DDP_HRAM_STORE_ALL );	//hey, it's a demo!

	ddp->HRAMTriggerCycle( 0 );			//start at start of burst

	ddp->ClearFails();
	status = ddp->SendWaveformMap( 1, "PIN_SOUT", 2, 8, DDP_PARALLEL );
	status = ddp->SendLoad( "PIN_SOUT", dsr_data, "IO_Pins" );

	status = ddp->AcquireWaveformMap( 1, "SerialOut", 2, 8, DDP_SERIAL_MSB );
	status = ddp->SendEnable( "PIN_SOUT", DDP_SEND_TRIGGER_START );
	status = ddp->AcquireEnable( "SerialOut", "Q7" );

	ddp->ClearFails();

	status = ddp->BurstEnableAt( "PI_SO_DSAR" );		//start pattern
	running = ddp->BurstInProgress(NULL);
	if (tester->GetParmBool("View Waveform"))
	{
		DDWAVE
	}
	if (tester->GetParmBool("Pattern Debug"))
	{
		DDDEBUG
	}



	do
	{
		status = ddp->AcquireInProgress( "SerialOut", &running );	// wait for Acquire to finish
		Sleep(1);
	}
	while (running);

	status = ddp->AcquireRead( "SerialOut", dar_data, "Q7" );

	tester->DLog(AUTONUM,"Parallel In Serial Out DSAR",dar_data[0],dsr_data[0],dsr_data[0],U_HEX16);
	tester->DLog(AUTONUM,"Parallel In Serial Out DSAR",dar_data[1],dsr_data[1],dsr_data[1],U_HEX16);

}

