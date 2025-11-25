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
#include "DdpToolsTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter


#define TSET1 "Time1"
#define TSET2 "Time2"
#define ALLPINS "all_pins"

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
}

void SetupDdp()
{
	// Set up the clocks 
	    ddp->MasterClock(DDP_INTERNAL_CLOCK, 100.0e6); // Master clock 100MHz
		ddp->C0Clock (TSET1, 10);
		ddp->T0Clock (TSET1, 2);

		ddp->C0Clock (TSET2, 10);
		ddp->T0Clock (TSET2, 4);

		ddp->ClockSelect (ALLPINS, DDP_T0); // Set allpins at T0 rate

	ddp->Format (ALLPINS, DDP_RZ);
	// Drive Enable Window
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 5.0e-9, 195.0e-9);
	// Drive Data Window
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,  10.0e-9, 190e-9);
	// Compare Window
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 40.0e-9, 160.0e-9);

	// Drive Enable Window
		ddp->Delays (ALLPINS, TSET2, DDP_HIZ, 20.0e-9, 380.0e-9);
	// Drive Data Window
		ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,  40.0e-9, 360e-9);
	// Compare Window
		ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, 100.0e-9, 300.0e-9);

    // Set voltage levels
		ddp->SetRef (ALLPINS, DDP_VIH, 	5.0);
		ddp->SetRef (ALLPINS, DDP_VIL, 	0.0);
		ddp->SetRef (ALLPINS, DDP_VOH, 	3.5);
		ddp->SetRef (ALLPINS, DDP_VOL, 	2.0);
		ddp->SetRef (ALLPINS, DDP_IOH, 	10e-3);
		ddp->SetRef (ALLPINS, DDP_IOL, 	10e-3);
		ddp->SetRef (ALLPINS, DDP_VC, 	3.0);


		ddp->PinRelayState(ALLPINS, DDP_DUT_DRV_CLOSE);
} 


extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	    // Start writing your test program here.
	ddp->Init();

	const short dpc_card1 = 16;
	const short dpc_card2 = 48;
	
	ddp->MapPinCard(1, dpc_card1);
//	ddp->MapPinCard(2, dpc_card2);

	int pin = 1;
	int chan;
	for (chan = 1; chan <= 16; chan++)
		ddp->MapDUTPin(pin++, dpc_card1, chan); 

//	for (chan = 1; chan <= 16; chan++)
//		ddp->MapDUTPin(pin++, dpc_card2, chan); 

	char pattern[128];

	GetFilePath("test_wave.do", pattern); // for both cages
	ddp->PatternLoad(pattern);
	ddp->PatternCurrent(pattern);  // set current on cage 1

	SetupDdp();


	ddp->HRAMSetup(DDP_HRAM_FIRST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL);
	ddp->HRAMTriggerCycle(0);

	ddp->BurstEnableAt("StartLabel");
	
	ddp->BurstInProgress();

	ddp->ForceIdle();

	DDWAVE

    //set ddp hist mem to capture first block store cycles record all
    //set ddp hist mem trigger on cycle 0

    //enable ddp clocks to testhead
    //start ddp pattern at label "StartLabel"
    //wait(50us)
    //abort ddp pattern


//#define DDDEBUG callDDServer();
//#define DDWAVE DdpPrintVCDWaveforms(1024,1,NULL,1,NULL);
//#define DDTOOLS DdpPrintVCDWaveforms(1024,1,NULL,1,NULL); callDDServer();

}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

