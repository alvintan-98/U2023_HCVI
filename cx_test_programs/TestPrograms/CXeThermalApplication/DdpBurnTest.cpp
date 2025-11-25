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
#include "CXeThermalApplication.h"
//#include "DdpToolsTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter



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
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 80.0e-9, 120.0e-9);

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


extern "C" TESTAPP_API void InitializeDdp() 
{   // Main Test Program Start 
    // Start writing your test program here.
	    // Start writing your test program here.
	ddp->Init();

	const short dpcSlots [8] = {16, 18, 15, 19, 14, 20, 13, 21};
	const short dpc_card2 = 48;
	
	ddp->MapPinCard(1, dpc_card1);
//	ddp->MapPinCard(2, dpc_card2);

	short site;
	short pin = 1;
	short chan;
	short slot;

	for (site = 1; site <= 4; site++) {
		for (int dpcNum = 0; dpcNum < 8; dpcNum++){
			slot = dpcSlots[dpcNum];
			for (chan = 1; chan <=16; chan++) { 
				ddp->MapMultiDUTPin(site, pin, slot + (site - 1) * 32, chan );
				pin++;
			}
		}
	}

	char pattern[128];

	GetFilePath("burn_pattern.do", pattern); // for all cages
	ddp->PatternLoad(pattern);
	ddp->PatternCurrent(pattern);  

	SetupDdp();


	ddp->BurstEnableAt("clkpattern");
	
	ddp->BurstInProgress();

	ddp->ForceIdle();

}
