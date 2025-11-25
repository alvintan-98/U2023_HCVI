/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "HvdpVerify.h"
#include "VerifyHvdp.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::

// GLOBALs
int				g_meterInitialized;
int				g_testINumber;
bool            isCCV = FALSE;
UINT			g_DpcSlot;

// LOCAL Utilities
// Set Up, Control

void delay_func_setup (void);
void level_func_setup (void);
void dd_init (void);
void dd_DC_init ( void );
BOOL HvdpVDLog (int testINumber, const char* testName, double value, double min, double max,
				STI_UNITS units, const char* comment, BOOL display = TRUE);
extern "C" TESTAPP_API CCV_STATE InitializeDPCVerify();
extern "C" TESTAPP_API CCV_STATE FinishDPCVerify();
extern "C" TESTAPP_API CCV_STATE HvdpVerifyInit();
extern "C" TESTAPP_API CCV_STATE HvdpVerifyFinish();

BOOL VerifyDPC(int slot)
{
 StiFlashHeader eeprom;

	isCCV = TRUE;
	return FALSE;
}

// LOCAL Utilities
void init_delays (void)
{
		// Set up the clocks 
		ddp->C0Clock ("Tset1", 10);			  // Set C0 = 7 mclk periods
		ddp->T0Clock ("Tset1", 1);			  // Set T0 = 7 mclk periods
		ddp->ClockSelect ("AllPins", DDP_T0); // Set allpins at T0 rate

		// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
		ddp->Delays ("AllPins", "Tset1", DDP_HIZ, 0.0, (1/MCLK_FREQ)*10);
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
		ddp->Delays ("AllPins", "Tset1", DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*9);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
		ddp->Delays ("AllPins", "Tset1", DDP_COMPARE, (1/MCLK_FREQ)*4, (1/MCLK_FREQ)*5);
} 

void init_levels (void)
{
		// Set drive and compare reference voltages
		ddp->SetRef ("AllPins",  DDP_VIL, 0.0);	// driver low level
		ddp->SetRef ("AllPins",  DDP_VIH, 2.0);	// driver high level
		ddp->SetRef ("AllPins", DDP_VOL, 0.5);	// comparator low level
		ddp->SetRef ("AllPins", DDP_VOH, 1.5);	// comparator high level
} 

void dd_init (void)
{
	// Set up the initial levels, delays and formats
	ddp->MasterClock (DDP_INTERNAL_CLOCK, MCLK_FREQ);
	init_delays(); 				// set the clocks and delays
	init_levels(); 				// set the drive, compare, load levels
	ddp->Format ("AllPins", DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
	ddp->KeepAliveTset ("Tset1"); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable("AllPins"); 	// Disable keep alive
	ddp->KeepAlive ("AllPins", DDP_P);	// Set keepalive/idle data to previous
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearUserPinControl ("AllPins");
} 

UINT GetSlotNumber ()
{
  int	dpc_Slot;
  UINT	slot = 0, i = 0;
  UINT DSQ_SLOT_NUMBER, cage;

	if (Slot_Under_Test == 0)
		slot = tester->GetGParmInt("HvdpSlot");
	else
		slot = Slot_Under_Test;
    if (slot < 2) {
        tester->DLogTestMessage(0, "  Invalid slot (%d) specified, Using SLOT %d", slot, g_firstBoardSlot);
        slot = g_firstBoardSlot;
    }
    if (!hvdp->IsHvdp(slot))   {
        tester->DLogTestMessage(0, "  Slot %d is not an Hvdp, Using Slot %d", slot, g_firstBoardSlot);
		slot = g_firstBoardSlot;
	}
	dpc_Slot = tester->GetModeVarInt ("DpcSlotNumber");
	if (dpc_Slot == 0) {
		cage = slot / OEM_TESTHEAD_SLOTS; //0 based
		for (i = cage*OEM_TESTHEAD_SLOTS; i < (cage+1)*OEM_TESTHEAD_SLOTS; i++) {
			if (tester->GetBoardType(i) == TH_SLOT_DSQ) {
				DSQ_SLOT_NUMBER = i;
				break;
			}
		}
		if (slot < DSQ_SLOT_NUMBER)
			g_DpcSlot = slot + 1;
		else
			g_DpcSlot = slot - 1;
	}
	else
		g_DpcSlot = dpc_Slot;
    return slot;
}

