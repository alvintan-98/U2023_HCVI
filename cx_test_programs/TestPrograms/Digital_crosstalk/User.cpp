#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Digital_crosstalk.h"

#ifndef WIN32
#include "TraceMessage.h"
#include "DLog.h"
#endif


void delay_func_setup (void)
{

	/////////////////////////////////////////////////////////////////////////////
	//
	// The period and edge delays are programmed as shown below:
	//
	//				   T0		   	  T0
	//				   |  |  |	|  |  |	
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~|______
	// Drive_Data  ____|~~~~~~~|_____________________
	// Compare_Window ____________________________________________
	//

	// Set up the clocks 
		ddp->C0Clock (TSET1, 5);			  // Set C0 = 5 mclk periods
		ddp->T0Clock (TSET1, 1);			  // Set T0 = 5 mclk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 5mclk's; stop = 5mclk's
			ddp->Delays (EVEN, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
		// Drive Data Window:	start = 0mclk, width = 2.5mclk's; stop = 2.5mclk's
			ddp->Delays (EVEN, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*2.5,CAL_AC_FLAG);
		// Compare Window: start = 102mclk's, width = 1mclk's; stop = 103mclk's
			ddp->Delays (EVEN, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*102, (1/MCLK_FREQ)*103,CAL_AC_FLAG);	// remove the strobe

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 5mclk's; stop = 5mclk's
			ddp->Delays (ODD, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, width = 2.5mclk's; stop = 3.5mclk's
			ddp->Delays (ODD, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*3.5,CAL_AC_FLAG);
		// Compare Window: start = 102mclk's, width = 1mclk's; stop = 103mclk's
			ddp->Delays (ODD, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*102, (1/MCLK_FREQ)*103,CAL_AC_FLAG);	// remove the strobe

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 5mclk's; stop = 5mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*5,CAL_AC_FLAG);
		// Drive Data Window:	start = 0mclk, width = 2.5mclk's; stop = 2.5mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*2.5,CAL_AC_FLAG);
		// Compare Window: start = 102mclk's, width = 1mclk's; stop = 103mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*102, (1/MCLK_FREQ)*103,CAL_AC_FLAG);	// remove the strobe

	// Delay channel 8 by 90 degrees
//			ddp->Delays ("8", TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1.25, (1/MCLK_FREQ)*3.75,CAL_AC_FLAG);
			
} // delay_func_setup

void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef (INPUTS,  DDP_VIL, 0.0, CAL_DC_FLAG);	// driver low level
		ddp->SetRef (INPUTS,  DDP_VIH, 3.0, CAL_DC_FLAG);	// was 3.0v driver high level
		ddp->SetRef (OUTPUTS, DDP_VOL, 1.0, CAL_DC_FLAG);	// comparator low level
		ddp->SetRef (OUTPUTS, DDP_VOH, 2.0, CAL_DC_FLAG);	// comparator high level
	// Set sink, source, and commutate reference levels
		ddp->SetRef (OUTPUTS, DDP_IOL, 4e-3, CAL_DC_FLAG);	// 4mA sink current
		ddp->SetRef (OUTPUTS, DDP_IOH, 4e-3, CAL_DC_FLAG);	// 4mA source current
		ddp->SetRef (OUTPUTS, DDP_VC,  2.0,  CAL_DC_FLAG);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (OUTPUTS, DDP_VS,1, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,2, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,3, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,4, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,5, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,6, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,7, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,8, CAL_DC_FLAG);
		ddp->SetRef (OUTPUTS, DDP_VS,4, CAL_DC_FLAG);

} // level_func_setup


void safe_burst( char *label, double maxtime )
{
 bool	bursting = true;
 long	startTime, stopTime;

	ddp->BurstEnableAt( label );
	time(&startTime);			// mark
	while ((bursting) && (difftime( stopTime, startTime) < maxtime) )
	{
		time( &stopTime );	 
		bursting = ddp->BurstInProgress(0);
	} // while bursting
	ddp->ForceIdle();
} // safe_burst

void dd_init (void)
{

	// Set up the levels, delays and formats
		delay_func_setup(); 				// set the clocks and delays
		level_func_setup(); 				// set the drive, compare, load levels
		ddp->Format (OUTPUTS, DDP_RZ); 		// set return to zero format
	
	// Disable keepalive
		ddp->KeepAliveTset (TSET1); 		// Assign keep alive tset = 1
		ddp->KeepAliveDisable(ALLPINS); 	// Disable keep alive
		ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous
   
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearAFR (ALLPINS);

	ddp->PinRelayState("chan1", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan2", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan3", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan4", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan5", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan6", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan7", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan8", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan9", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan10", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan11", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan12", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan13", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan14", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan15", DDP_DRIVE_SENSE);
	ddp->PinRelayState("chan16", DDP_DRIVE_SENSE);

	ddp->PinRelayState("chan1", DDP_IDLE);
	ddp->PinRelayState("chan2", DDP_IDLE);
	ddp->PinRelayState("chan3", DDP_IDLE);
	ddp->PinRelayState("chan4", DDP_IDLE);
	ddp->PinRelayState("chan5", DDP_IDLE);
	ddp->PinRelayState("chan6", DDP_IDLE);
	ddp->PinRelayState("chan7", DDP_IDLE);
	ddp->PinRelayState("chan8", DDP_IDLE);
	ddp->PinRelayState("chan9", DDP_IDLE);
	ddp->PinRelayState("chan10", DDP_IDLE);
	ddp->PinRelayState("chan11", DDP_IDLE);
	ddp->PinRelayState("chan12", DDP_IDLE);
	ddp->PinRelayState("chan13", DDP_IDLE);
	ddp->PinRelayState("chan14", DDP_IDLE);
	ddp->PinRelayState("chan15", DDP_IDLE);
	ddp->PinRelayState("chan16", DDP_IDLE);

	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE);

	ddp->ClearUserPinControl (OUTPUTS);
} // dd_init
