/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "HvdpVerify.h"
#include "VerifyHvdp.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

UINT			g_firstBoardSlot = 0;
UINT			g_firstOviBoard  = 0;
UINT			g_oviBoardSlot = 0;
UINT			Slot_Under_Test;

bool			dpc_NotCalled = false;
bool			poky = false;

static bool         g_loadboard_and_power_ok = false;
bool                g_initialized; // Init passed
bool                g_passFlag = false;    // Combined state of all tests
static CCV_STATE    g_ccvStatus;   // Detects abort condition

// TESTs

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before starting the slot loop
  UINT	i;

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(LB_CX_HVDP);
	g_initialized = false;
	g_ccvStatus = CCV_ABORTED;

	g_firstBoardSlot = 0;
	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)	// FInd first HVDP in a system
	{
        if (!g_firstBoardSlot)
			if (hvdp->IsHvdp(i)) {
				g_firstBoardSlot = i;
				break;
			}
	}
	if (tester->GetGParmInt("HvdpSlot") == 0)			// See if Slot Number is entered via Mode Var.
		Slot_Under_Test = g_firstBoardSlot;
	else
		Slot_Under_Test = tester->GetGParmInt("HvdpSlot");
	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
        if (!g_oviBoardSlot)
			if (ovi->IsOvi(i))
				g_oviBoardSlot = i;
	}

	ddp->Init ();
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    Slot_Under_Test = slot;
    isCCV = slot != 0;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return (g_ccvStatus);
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API CCV_STATE HvdpVerifyInit() 
{   //Test Program Start 
  int   unit, pin;
  int	j;
  StiFlashHeader	dutHeader;
  StiDpcBoard*		dpcBoard;

	UINT slot = GetSlotNumber();
	if ( !slot || !g_loadboard_and_power_ok) {
		return CCV_NOT_RUN;
	}

	//	tester->DLogTestTitle("HVDP_Vrf Initialization");

	// See if POKY tester is used
	sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_BASE);
	if (strcmp("956-0164",dutHeader.GetPartNumber()) != 0)	// If NOT KATANA
		poky = TRUE; else poky = FALSE;						// Poky OR DMX backplanes
	
	dpcBoard = (StiDpcBoard*) dpc->GetBoard(g_DpcSlot);
	hvdp->BoardInit( slot);
	ddp->GetUnitMap(1, g_DpcSlot, &unit);
	if ( unit > 0 )
		ddp->UnMapPinCard(1, unit);
	ddp->MapPinCard(1, g_DpcSlot);
	for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
		// Mapped (Virtual) Pin, Slot Number, Physical Pin
		ddp->DutPin(1,g_DpcSlot,j, &pin);
		if ( pin > 0 )
			ddp->UnMapDutPin(1, pin);
		ddp->MapDUTPin(j, g_DpcSlot, j);
	}
	ddp->MapHVDPtoPinCard(g_DpcSlot, slot);
	const char *patPath = tester->GetFilePath("HvdpVerify.do");
	ddp->PatternLoad(patPath);			// Load Pattern so we can set levels, delays and formats
	ddp->PatternCurrent(patPath);
	ddp->SetHVDP ( "AllPins", TRUE );
	dd_init ();
	ovi->BoardInit(g_oviBoardSlot);
	ovi->ConnectLocalGroundSense (g_oviBoardSlot, VI_RELAY_CLOSE);
	for (j = 0;j < OVI_PINS; j++) {
		ovi->GateOff (g_oviBoardSlot, j+1);
		ovi->SetRelays (g_oviBoardSlot, j+1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	}
	if (dpcBoard->GetCalibrated() != CCV_PASSED) {
		tester->DLogFailMessage(g_DpcSlot, 0, AUTONUM, "DPC NOT CALIBRATED", "ABORT");
		return CCV_FAILED;
	}

	if (tester->GetModeVarBool ("VerboseMode"))
		tester->DLogTestMessage(0, "  HVDP Verify", "VERBOSE: ON");
	else
		tester->DLogTestMessage(0, "  HVDP Verify", "VERBOSE: OFF");

	if (tester->GetGParmBool("FactoryMode"))
		tester->DLogTestMessage(0, "  HVDP Verify", "FACTORY MODE: ON");
	else
		tester->DLogTestMessage(0, "  HVDP Verify", "FACTORY MODE: OFF");

	if (tester->GetModeVarBool ("NoStopOnError"))
		tester->DLogTestMessage(0, "  HVDP Verify", "STOP ON ERROR: OFF");
	else
		tester->DLogTestMessage(0, "  HVDP Verify", "STOP ON ERROR: ON");

	g_initialized = true;
	g_passFlag=true;

	return g_initialized ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE HVDPByPassModeOutputAccuracy() 
{
	UINT slot = GetSlotNumber();
	if ( !slot || !g_initialized) {
		return CCV_NOT_RUN;
	}
	tester->DLogTestTitle("HVDP_Vrf ByPass_Mode_Output_Accuracy");
	return Test_HVDP_ByPass_Mode_Output_Accuracy (slot, 0);
}

extern "C" TESTAPP_API CCV_STATE HVDPDriveModeOutputAccuracy() 
{
	UINT slot = GetSlotNumber();
	if ( !slot || !g_initialized) {
		return CCV_NOT_RUN;
	}

	tester->DLogTestTitle("HVDP_vrf Drive_Mode_Output_Accuracy");
	return Test_HVDP_Drive_Mode_Output_Accuracy (slot, 1);
}

extern "C" TESTAPP_API CCV_STATE HvdpVerifyFinish() 
{
	if (g_initialized) {
		g_ccvStatus = (g_passFlag) ? CCV_PASSED : CCV_FAILED;
	}
	return g_ccvStatus;
}

