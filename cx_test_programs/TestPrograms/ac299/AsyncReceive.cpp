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

extern "C" TESTAPP_API void AsyncReceive() 
{   //Test Program Start 
    // Start writing your test program here.
	STISTATUS status;

	unsigned short	dsr_data[16] = {0x03, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00 };
				// IO1, IO0 data =   11          01          10          11          01           01         01           01     
			// expected async data	  1			  0           *	          1           0            0          0            0
			// * = no async clock
			//	Data expected back from async mem = 1010


	unsigned short	async_data[4];
	BOOL	running = true;

	status = ddp->SetRef("IO1", DDP_VOL, 3.0);			// comparator low level
	status = ddp->SetRef("IO1", DDP_VOH, 3.0);			// comparator high level

	ddp->HRAMSetup( DDP_HRAM_FIRST,		//start saving from pattern start
					DDP_HRAM_STORE_CYCLES,	//pattern has 1 vector per cycle
					DDP_HRAM_STORE_ALL );	

	ddp->HRAMTriggerCycle( 0 );			//start at start of burst

	status = ddp->SendWaveformMap( 1, "PIN_SOUT_ASYNC", 16, 8, DDP_SERIAL_MSB );
	status = ddp->SendLoad( "PIN_SOUT_ASYNC", dsr_data, "D0" );

	status = ddp->SendEnable( "PIN_SOUT_ASYNC", DDP_SEND_TRIGGER_START );

	ddp->ClearFails();

	status = ddp->AsyncReceiveWaveformMap( 1, "ASYNCOUT", 4);
	status = ddp->AsyncReceiveStrobe( "ASYNCOUT", "IO0", DDP_ASYNC_CLOCK_DEF ); // IO0 is chan 1

	status = ddp->AsyncReceiveEnable( "ASYNCOUT", "IO1", DDP_ASYNC_TRIG_PATTERN ); // IO0 is chan 2
	status = ddp->BurstEnableAt( "SI_PO_ASYNC" );
	if (tester->GetParmBool("View Waveform"))
	{
		DDWAVE
	}
	if (tester->GetParmBool("Pattern Debug"))
	{
		DDDEBUG
	}

	// commented out for version on asl1000
//	do
//	{
//		status = ddp->AsyncReceiveInProgress( "ASYNCOUT", &running );	// wait for Acquire to finish
//		Sleep(1);
//	}
//	while (running);

	status = ddp->AsyncReceiveRead( "ASYNCOUT", async_data, "IO1" );

	//dlog
	tester->DLog(AUTONUM,"Async Receive",async_data[0],U_HEX16);
	tester->DLog(AUTONUM,"Async Receive",async_data[1],U_HEX16);
	tester->DLog(AUTONUM,"Async Receive",async_data[2],U_HEX16);
	tester->DLog(AUTONUM,"Async Receive",async_data[3],U_HEX16);


}

