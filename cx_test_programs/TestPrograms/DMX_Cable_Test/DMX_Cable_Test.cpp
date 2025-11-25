/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "DMX_Cable_Test.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
// User defined stuff
#define MCLOCK_FREQ		100.0e6

int 				DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
UINT				slotNum;
StiDpcBoard			dpcBoard;

void Single_Channel_Test ( void );
void dd_init ( void );

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
  char	buff[128];
  int		dpcCount = 0,i,j,unit,pin;
  DpcSys	*pDPC[ACTUAL_TESTHEAD_SLOTS];

	ddp->Init ();
	dpcCount = 0;
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		if (dpc->IsDpc(i)) {
			ddp->GetUnitMap(1, i, &unit);
			if ( unit > 0 )
				ddp->UnMapPinCard(1, unit);
			if (ddp->MapPinCard(dpcCount + 1, i )) {
				sprintf (buff, "MapPinCard Error Slot %d, ABORTING",i);
				tester->DLog (AUTONUM, "DSQ Checker", buff);
				return;
			}
			DPCSlotNum[dpcCount] = i;
			dpcBoard = (StiDpcBoard&) *dpc->GetBoard(DPCSlotNum[dpcCount]);
			pDPC[dpcCount] = dpc_cards[dpcCount];
			dpcCount++;
		}
	}
	for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
		for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
			ddp->DutPin(1, (DPCSlotNum[i]),j, &pin);
			if ( pin > 0 )
				ddp->UnMapDutPin(1, pin);
			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j );
		}
	}
	GetFilePath("DMX_pattern.do", buff);
	ddp->PatternLoad (buff);
	ddp->PatternCurrent (buff);
    DMX_Test_Init ();
	// test Starts HERE
	Single_Channel_Test ();
	ddp->PatternUnLoad (buff);
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

// TESTS
void Single_Channel_Test ( void )
{
  char	ChanNum[8];
  int	i;

	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	i = 1;
//	for (i=1;i<16;i++) {
		sprintf (ChanNum,"%d",i);
		ddp->SetPatternPinControl( ChanNum, DDP_DATA_LOW );
		ddp->SetPatternPinControl( ChanNum, DDP_DRIVER_ON );
		ddp->Format ("Allpins", DDP_CLKE);
		WaitmSec( 10 );
		ddp->BurstEnableAt ("Test_Loop");
		ddp->ForceIdle ();
		ddp->SetUserPinControl( ChanNum, DDP_DATA_LOW );
//	}
}

// Utilities
void DMX_Test_Init ( void )
{
	slotNum = tester->GetGParmInt ("Slot");
	if (slotNum == 0)
		slotNum = DPCSlotNum[0];
	dd_init ();
	ddp->ClearRelays ();
}


void delay_func_setup ( void )
{
  int		div_T0,div_C0;
  double	EnableEnd,T0_period;

	// The period and edge delays are programmed as shown below:
	//
	//				   T0					T0					T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  | 
	//
	// "Tset1" Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|_________
	// Drive_Data  _______|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window _______|~~|_________________________________
	//
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );
	// Set up the clocks
	div_T0 = 10;
	div_C0 = 10;
	ddp->C0Clock ("Tset1", div_C0);				// Set C0 = 10 mclk periods
	ddp->T0Clock ("Tset1", div_T0);				// Set T0 = 2 c0clk periods
	ddp->ClockSelect ("Allpins", DDP_T0);	// Set "Allpins" at T0 rate
	T0_period = ((double)div_T0 * (double)div_C0)/MCLOCK_FREQ;
	EnableEnd = T0_period;

	// Set up Drive period with TSET 1
	// Drive Enable Window: Enable Always
	ddp->Delays ("Allpins", "Tset1", DDP_HIZ, 0.0, T0_period);
	// Drive Data Window:
	ddp->Delays ("Allpins", "Tset1", DDP_DRIVE,   0.0, T0_period/2.0);
	// Compare Window:
	ddp->Delays ("Allpins", "Tset1", DDP_COMPARE, 70.0*1e-9, 90.0*1e-9);

} // delay_func_setup

void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef ("Allpins",  DDP_VIL, 0.0);	// driver low level
		ddp->SetRef ("Allpins",  DDP_VIH, 2.4);	// driver high level
		ddp->SetRef ("Allpins", DDP_VOL, 1.2);	// comparator low level
		ddp->SetRef ("Allpins", DDP_VOH, 1.2);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef ("Allpins", DDP_IOL, 4e-3, true);	// 4mA sink current
		ddp->SetRef ("Allpins", DDP_IOH, 4e-3, true);	// 4mA source current
		ddp->SetRef ("Allpins", DDP_VC,  2.0,  true);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef ("Allpins", DDP_VS, 4, true);		// was 4, fixed receive test 20 bit lsbf
} // level_func_setup

void dd_init ( void )
{
	// Set up the levels, delays and formats
	delay_func_setup(); 				// set the clocks and delays
	level_func_setup(); 				// set the drive, compare, load levels
	ddp->Format ("Allpins", DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
	ddp->KeepAliveTset ("Tset1"); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable("Allpins"); 	// Disable keep alive
	ddp->KeepAlive ("Allpins", DDP_P);	// Set keepalive/idle data to previous
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearUserPinControl ("Allpins");
} // dd_init
