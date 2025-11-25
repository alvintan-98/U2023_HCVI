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
#include "sample_1.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

// User Defined Functions
void	dd_init (void);
void	SimplePattern (void);
void	LinearPatterControl (void);
// User defined Constants
#define	MCLOCK_FREQ	100e6

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
	// Single DPC in slot 5, pins mapped using Pin Mapping Tool
	dd_init ();		// Initialize DPC hardware
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	tester->DLog (0, "Sample_1 Program","STARTED");	// Data Log the start of the application
	SimplePattern ();								// Call sample routine
	LinearPatterControl ();
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
  char patternPath[128];

	GetFilePath("sample_pattern.do", patternPath);
	ddp->PatternUnLoad (patternPath);
    delete tester;
}

// User Defined Functions

void delay_func_setup ( void )
{
  int		div_T0,div_C0;
  double	EnableEnd,T0_period;

	// The period and edge delays are programmed as shown below:
	//
	//				   T0			  T0
	//				   |  |  |	|  |  |  |  |	|  |  | 
	//
	// "Tset1" Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~|~~~~~~~~~~~~~~~|~~
	// Drive_Data  ____|~~~~~~~~~|____|~~~~~~~~~|___
	// Compare_Window _______|~~~|_________|~~~|_______
	//
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );
	// Set up the clocks
	div_T0 = 10;
	div_C0 = 10;
	ddp->C0Clock ("Tset1", div_C0);				// Set C0 = 10 mclk periods
	ddp->T0Clock ("Tset1", div_T0);				// Set T0 = 10 c0clk periods
	ddp->ClockSelect ("Pins1_16", DDP_T0);		// Set "Pins1_16" at T0 rate
	T0_period = ((double)div_T0 * (double)div_C0)/MCLOCK_FREQ;
	EnableEnd = T0_period;						// 100 nSec

	// Set up Drive period with TSET 1
	// Drive Enable Window: Enable Always
	ddp->Delays ("Pins1_16", "Tset1", DDP_HIZ, 0.0, T0_period);
	// Drive Data Window:
	ddp->Delays ("Pins1_16", "Tset1", DDP_DRIVE,   0.0, T0_period*0.75);
	// Compare Window:
	ddp->Delays ("Pins1_16", "Tset1", DDP_COMPARE, T0_period*0.5, T0_period*0.75);

} // delay_func_setup

void level_func_setup (void)
{
	// Set drive and compare reference voltages
	ddp->SetRef ("Pins1_16", DDP_VIL, 0.0);	// driver low level
	ddp->SetRef ("Pins1_16", DDP_VIH, 2.4);	// driver high level
	ddp->SetRef ("Pins1_16", DDP_VOL, 1.2);	// comparator low level
	ddp->SetRef ("Pins1_16", DDP_VOH, 1.2);	// comparator high level

	// Set sink, source, and commutate reference levels
	ddp->SetRef ("Pins1_16", DDP_IOL, 4e-3, true);	// 4mA sink current
	ddp->SetRef ("Pins1_16", DDP_IOH, 4e-3, true);	// 4mA source current
	ddp->SetRef ("Pins1_16", DDP_VC,  2.0,  true);	// 2.0 commutate voltage
} // level_func_setup

void dd_init ( void )
{
  char	patternPath[128];

	GetFilePath("sample_pattern.do", patternPath);
	ddp->PatternLoad (patternPath);
	// Set up the levels, delays and formats
	delay_func_setup(); 				// set the clocks and delays
	level_func_setup(); 				// set the drive, compare, load levels
	ddp->Format ("Pins1_16", DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
	ddp->KeepAliveTset ("Tset1"); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable("Pins1_16"); 	// Disable keep alive
	ddp->KeepAlive ("Pins1_16", DDP_P);	// Set keepalive/idle data to previous
	ddp->ClearRelays(); 				// Open all relays
	ddp->ClearFails();					// Clear all failures
	ddp->ClearUserPinControl ("Pins1_16");
} // dd_init

void SimplePattern (void)
{
	ddp->PinRelayState ("Pins1_16",DDP_DRIVE_SENSE);
	ddp->Format ("Pins1_16", DDP_CLK);
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_CLKE);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_CLKC);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_RZ);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_NRZ);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_RO);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_RZC);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_NRZC);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
	ddp->Format ("Pins1_16", DDP_ROC);	// Change Signal Format
	ddp->BurstEnableAt ("Test_Loop");	// Start infinite loop at Test_Loop label
	ddp->ForceIdle ();					// Set break point here to see the signal
}

void	LinearPatterControl (void)
{
  BOOL			burstNotRunning;
  double		timeout;
  DDP_CPU_FLAG	flag;

	ddp->Format ("Pins1_16", DDP_RZ);
	ddp->BurstEnableAt ("Test_rep");	// Observe 16 pulses
	ddp->ForceIdle ();
	ddp->BurstEnableAt ("Test_cwait");	// Will produce pulses until next line is
										// Executed
	flag = DDP_CPU_FLAG_C1;
	ddp->SetCPUFlag (flag);
	ddp->ForceIdle ();

	ddp->KeepAliveEnable("Pins1_16"); 	// Enable keep alive
	burstNotRunning = FALSE;	
	timeout = 10.0;
	ddp->BurstEnableAt ("Test_ka");
	while (burstNotRunning == FALSE)
		ddp->BurstWait (timeout, &burstNotRunning);
	ddp->ForceIdle ();


}
