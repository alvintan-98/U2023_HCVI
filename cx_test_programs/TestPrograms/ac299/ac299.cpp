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
#include "ac299.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
	STISTATUS status;	
	char filePath[256];
  int	j, rc ;		
  int	unit,pin,slot;

	slot = 0;
	for (j=2;j<=19;j++) {
		if (dpc->IsDpc (j))
			slot = j;
	}
	if (slot == 0)
		return;
	rc = ddp->GetUnitMap(1, slot, &unit);
	ddp->UnMap(FALSE);

	rc = ddp->MapPinCard(1, slot);
	for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
		ddp->DutPin(1, slot, j, &pin);
		if ( pin > 0 )
			ddp->UnMapDutPin(1, pin);
		ddp->MapDUTPin(j, slot, j);
	}	





/*

	ddp->UnMap(FALSE);
	//ddp->UnMapPinCard(1, 10);
//	ddp->UnMapPinCard(2, 12);
//	ddp->UnMapPinCard(4, 13);

	
	ddp->MapPinCard(1, 12);


	int pin, i ;
	for (i = 1; i <= 16;i++)
	{
		ddp->DutPin(1,12,i, &pin);
		if ( pin > 0 ) 
		{
			ddp->UnMapDutPin(1, pin);
		}
		ddp->MapDUTPin (i, 12, i);
	} // for i	
*/


	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLK_FREQ );		//*** master clock frequency ***
	tester->GetFilePath(AC299_PATTERN_NAME,filePath);
	status = ddp->PatternUnLoad( filePath );		//default = use LVM
	status = ddp->PatternLoad( filePath );		//default = use LVM
	ddpSetup( SLOW );

}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	//ddp->Reset();
	//ovi->GateOff("Vcc");

	return TRUE;

}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.


	ddp->Init();
	ovi->AllBoardInit;

    delete tester;
}


void ddpSetup(ddpParam mode)		 
{
 int	rc;			// return code

	ddp->ForceIdle();

	delaySetup(mode);			// set the clocks and delays
	levelSetup(mode);			// set the drive, compare, load levels

	ddp->Format("Allpins", DDP_NRZ); 	// non-return to zero format,
	ddp->Format("OE", DDP_NRZ);			//  then individual return-to-one
	ddp->Format("MR", DDP_NRZ);			//  Master Reset
	ddp->Format("CLK", DDP_RZ);			//  Return to Zero, or clock won't clock

	// keepalive last vector executed
	rc = ddp->KeepAliveTset("Par_Drive");		// default tset
	rc = ddp->KeepAliveEnable("Allpins");		// enable keep alive
	rc = ddp->KeepAlive("Allpins", DDP_P);		// pin states to last vector
   
	ddp->ClearRelays(); 				// Open all relays
	ddp->ClearFails();					// Clear all failures

	rc = ddp->ClearAFR("Allpins");			// Clear all fails
	rc = ddp->PinRelayState("Allpins", DDP_DRIVE_SENSE);

	ddp->ClearUserPinControl("Allpins");
	tester->WaitmSec(2); 				// msec

	ddp->PatternCurrent(AC299_PATTERN_NAME);

} // dd_setup

void delaySetup(ddpParam mode)  // 0,1 = NOMINAL, MIN_LIMIT
{
  STISTATUS	rc;
/*
	rc = ddp->C0Clock("Par_Drive", 2);		// Set C0 = 40.0MHz / period = 25 ns
	rc = ddp->C0Clock("Par_Compare", 2);

	rc = ddp->T0Clock("Par_Drive", 2);		// Set T0 = 20.0Mhz / period = 50 ns
	rc = ddp->T0Clock("Par_Compare", 2);

			//*** first, set all pins to relaxed timing by
			//***    starting all pulses at 0ns, 100ns wide,
			//***       and delaying clock 15ns.

	rc = ddp->Delays("Allpins", "Par_Drive", DDP_HIZ,  0.0e-9, 50.0e-6);	// driver always on
	rc = ddp->Delays("Allpins", "Par_Drive", DDP_DRIVE,  0.0e-9, 50.0e-9);
	rc = ddp->Delays("Allpins", "Par_Drive", DDP_COMPARE,  41.5e-9, 50.0e-9);

	rc = ddp->Delays("Allpins", "Par_Compare",     DDP_HIZ,  0.0e-9, 50.0e-6);	// driver always on
	rc = ddp->Delays("Allpins", "Par_Compare",   DDP_DRIVE,  0.0e-9, 50.0e-9);
	rc = ddp->Delays("Allpins", "Par_Compare", DDP_COMPARE,  41.5e-9, 50.0e-9);

	rc = ddp->Delays("CLK", "Par_Drive",   DDP_DRIVE, 15.0e-9, 30.0e-9);
	rc = ddp->Delays("CLK", "Par_Compare", DDP_DRIVE, 15.0e-9, 30.0e-9);
*/


	rc = ddp->C0Clock("Par_Drive", 4);		// Set C0 = 20.0MHz / period = 50 ns
	rc = ddp->C0Clock("Par_Compare", 4);

	rc = ddp->T0Clock("Par_Drive", 4);		// Set T0 = 5.0Mhz / period = 200 ns
	rc = ddp->T0Clock("Par_Compare", 4);

			//*** first, set all pins to relaxed timing by
			//***    starting all pulses at 0ns, 100ns wide,
			//***       and delaying clock 15ns.

	rc = ddp->Delays("Allpins", "Par_Drive", DDP_HIZ,  0.0e-9, 200.0e-6);	// driver always on
	rc = ddp->Delays("Allpins", "Par_Drive", DDP_DRIVE,  0.0e-9, 100.0e-9);
//	rc = ddp->Delays("Allpins", "Par_Drive", DDP_COMPARE,  41.5e-9, 50.0e-9);
	rc = ddp->Delays("Allpins", "Par_Drive", DDP_COMPARE,  175.0e-9, 195.0e-9);

	rc = ddp->Delays("Allpins", "Par_Compare",     DDP_HIZ,  0.0e-9, 200.0e-6);	// driver always on
	rc = ddp->Delays("Allpins", "Par_Compare",   DDP_DRIVE,  0.0e-9, 100.0e-9);
	rc = ddp->Delays("Allpins", "Par_Compare", DDP_COMPARE,  41.5e-9, 75.0e-9);

	rc = ddp->Delays("CLK", "Par_Drive",   DDP_DRIVE, 35e-9, 100.0e-9);
	rc = ddp->Delays("CLK", "Par_Compare", DDP_DRIVE, 10e-9, 100.0e-9);





	switch (mode)
	{

	  case NOMINAL:			//**** NOMINAL ****
		rc = ddp->Delays("CLK", "Par_Drive",   DDP_DRIVE,
										CLK_DELAY_NOM, (CLK_DELAY_NOM + 50.0e-9));
		rc = ddp->Delays("CLK", "Par_Compare", DDP_DRIVE,
										CLK_DELAY_NOM, (CLK_DELAY_NOM + 50.0e-9));

		rc = ddp->Delays("S1_S0", "Par_Drive",   DDP_DRIVE, S1S0_SETUP_NOM, S1S0_HOLD_NOM);
		rc = ddp->Delays("S1_S0", "Par_Compare", DDP_DRIVE, S1S0_SETUP_NOM, S1S0_HOLD_NOM);

		rc = ddp->Delays("IO_Pins", "Par_Drive",   DDP_DRIVE, IO_SETUP_NOM, IO_HOLD_NOM);
		rc = ddp->Delays("IO_Pins", "Par_Compare", DDP_COMPARE,
										IO_PROPDELAY_NOM, (IO_PROPDELAY_NOM + 10.0e-9));

		rc = ddp->Delays("DS_Pins", "Par_Drive",   DDP_DRIVE, DS_SETUP_NOM, DS_HOLD_NOM);
		rc = ddp->Delays("DS_Pins", "Par_Compare", DDP_DRIVE, DS_SETUP_NOM, DS_HOLD_NOM);
	  break;
		
	  case MIN_LIMIT:		//**** MIN_LIMIT ****
		rc = ddp->Delays("CLK", "Par_Drive",   DDP_DRIVE,
										CLK_DELAY_MIN, (CLK_DELAY_MIN + 50.0e-9));
		rc = ddp->Delays("CLK", "Par_Compare", DDP_DRIVE,
										CLK_DELAY_MIN, (CLK_DELAY_MIN + 50.0e-9));

		rc = ddp->Delays("S1_S0", "Par_Drive",   DDP_DRIVE, S1S0_SETUP_MIN, S1S0_HOLD_MIN);
		rc = ddp->Delays("S1_S0", "Par_Compare", DDP_DRIVE, S1S0_SETUP_MIN, S1S0_HOLD_MIN);

		rc = ddp->Delays("IO_Pins", "Par_Drive",   DDP_DRIVE, IO_SETUP_MIN, IO_HOLD_MIN);
		rc = ddp->Delays("IO_Pins", "Par_Compare", DDP_COMPARE,
										IO_PROPDELAY_MIN, (IO_PROPDELAY_MIN + 10.0e-9));

		rc = ddp->Delays("DS_Pins", "Par_Drive",   DDP_DRIVE, DS_SETUP_MIN, DS_HOLD_MIN);
		rc = ddp->Delays("DS_Pins", "Par_Compare", DDP_DRIVE, DS_SETUP_MIN, DS_HOLD_MIN);
	  break;
		
	}

	rc = ddp->ClockSelect("Allpins", DDP_T0);

} // delay_setup

void levelSetup(ddpParam mode)  // 0,1 = NOMINAL, MIN_LIMIT
{
  int		rc;

	switch (mode)
	{

	  case NOMINAL:			//**** NOMINAL ****
	  case SLOW:			//**** NOMINAL ****
		rc = ddp->SetRef("Allpins", DDP_VIL, 0.0);		// driver low level
		rc = ddp->SetRef("Allpins", DDP_VIH, 5.0);		// driver high level
	  break;

	  case MIN_LIMIT:		//**** MIN_LIMIT ****
		rc = ddp->SetRef("Allpins", DDP_VIL, 1.5);		// driver low level
		rc = ddp->SetRef("Allpins", DDP_VIH, 3.5);		// driver high level
	  break;

	};

	rc = ddp->SetRef("Allpins", DDP_VOL, 2.5);			// comparator low level
	rc = ddp->SetRef("Allpins", DDP_VOH, 2.5);			// comparator high level

	rc = ddp->SetRef("Allpins", DDP_IOL, 0.0e-3);		// 1mA sink current
	rc = ddp->SetRef("Allpins", DDP_IOH, 0.0e-3);		// 1mA source current
	rc = ddp->SetRef("Allpins", DDP_VC, 2.5);			// commutate (tristate) voltage

} // level_setup
