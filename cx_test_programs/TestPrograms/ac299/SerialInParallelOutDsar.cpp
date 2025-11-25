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

extern "C" TESTAPP_API void SerialInParallelOutDsar() 
{   //Test Program Start 
    // Start writing your test program here.
	STISTATUS status;
	unsigned short	dsr_data[2] = {0xB4, 0x8A};
	unsigned short	dar_data[2];
	BOOL				running = true;
 
	ddp->HRAMSetup( DDP_HRAM_FIRST,		//start saving from pattern start
					DDP_HRAM_STORE_CYCLES,	//pattern has 1 vector per cycle
					DDP_HRAM_STORE_ALL );	//hey, it's a demo!

	ddp->HRAMTriggerCycle( 0 );			//start at start of burst


	status = ddp->SendWaveformMap( 1, "SIN_POUT", 2, 8, DDP_SERIAL_MSB );
	status = ddp->SendLoad( "SIN_POUT", dsr_data, "D0" );

	status = ddp->AcquireWaveformMap( 1, "ParallelOut", 2, 8, DDP_PARALLEL );

	status = ddp->SendEnable( "SIN_POUT", DDP_SEND_TRIGGER_START );
	status = ddp->AcquireEnable( "ParallelOut", "IO_Pins" );

	ddp->ClearFails();
	status = ddp->BurstEnableAt( "SI_PO_DSAR" );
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
		status = ddp->AcquireInProgress( "ParallelOut", &running );	// wait for Acquire to finish
		Sleep(1);
	}
	while (running);

	status = ddp->AcquireRead( "ParallelOut", dar_data, "IO_Pins" );

	tester->DLog(AUTONUM,"Serial In Parallel Out DSAR",dar_data[0],dsr_data[0],dsr_data[0],U_HEX16);
	tester->DLog(AUTONUM,"Serial In Parallel Out DSAR",dar_data[1],dsr_data[1],dsr_data[1],U_HEX16);


}

