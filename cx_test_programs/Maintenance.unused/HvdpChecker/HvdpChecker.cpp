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
#include "HvdpChecker.h"
#include "CheckHvdp.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

//#include "HvdpIDriver.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

unsigned long * abortFlag = NULL;

UINT		Slot_Under_Test;
UINT		oviBoardSlot = 0;
bool     	g_passFlag;
CCV_STATE	g_ccvStatus = CCV_ABORTED;
UINT		g_firstBoardSlot;
int			Mode_Verbose_ON;
BOOL		g_abortTest = FALSE;
BOOL		dpc_NotCalled = FALSE;
UINT		g_slot = 0;
BOOL		poky = FALSE;

UINT        g_DpcSlot;
BOOL        isCCV;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
        if (!g_firstBoardSlot)
			if (hvdp->IsHvdp(i))
				g_firstBoardSlot = i;
	}
	if (tester->GetGParmInt(HVDPSLOT) == 0)
		Slot_Under_Test = g_firstBoardSlot;
	else
		Slot_Under_Test = tester->GetGParmInt(HVDPSLOT);
	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
        if (!oviBoardSlot)
			if (ovi->IsOvi(i))
				oviBoardSlot = i;
	}
	ddp->Init ();
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.

    g_slot = slot;
	isCCV = slot != 0;
	Slot_Under_Test = slot;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 				
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return g_ccvStatus;
}


// Utility Functions

// Test Sequence

extern "C" TESTAPP_API CCV_STATE TestProgramInit()
{   //Test Program Start 
  UINT	slot = GetSlotNumber ();
  int   unit, pin;
  int	j;
  StiFlashHeader	dutHeader;

	g_passFlag = true;
	g_abortTest = FALSE;
	poky = FALSE;
	// See if POKY tester is used
	sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_BASE);
	if (strcmp("956-0164",dutHeader.GetPartNumber()) != 0) {	// If NOT KATANA
		poky = TRUE;
	}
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
	const char *patPath = tester->GetFilePath("HvdpDCTest.do");
	ddp->PatternLoad(patPath);			// Load Pattern so we can set levels, delays and formats
	ddp->PatternCurrent(patPath);
	ddp->SetHVDP ( "AllPins", TRUE );
	ddp->SetHVDP ( "1", TRUE );
	dd_init ();
	ovi->BoardInit(oviBoardSlot);
	ovi->ConnectLocalGroundSense (oviBoardSlot, VI_RELAY_CLOSE);
	for (j = 0;j < OVI_PINS; j++) {
		ovi->GateOff (oviBoardSlot, j+1);
		ovi->SetRelays (oviBoardSlot, j+1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	}

	// See if DUT/LOAD Board is present
	// See if POKY tester is used
	if (sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_BASE) == STISTATUS_OK)  {
		if (strcmp("956-0164",dutHeader.GetPartNumber()) != 0) // If NOT KATANA we have pokee
			return CCV_PASSED; // Skip loadboard check.
	}

	if(! DcvLoadboardInterface::AskForLoadboard(LB_CX_HVDP)){
		   g_passFlag = false;
		   g_abortTest = TRUE;		// Prevents followup tests from running
	}															

	if (tester->GetModeVarBool ("VerboseMode"))
		tester->DLogTestMessage(1, "HVDP Checker - VERBOSE: ON");
	else
		tester->DLogTestMessage(0, "HVDP Checker - VERBOSE: OFF");

	if (tester->GetGParmBool("FactoryMode"))
		tester->DLogTestMessage(1, "HVDP Checker - FACTORY MODE: ON");
	else
		tester->DLogTestMessage(0, "HVDP Checker - FACTORY MODE: OFF");

	if (tester->GetModeVarBool ("NoStopOnError"))
		tester->DLogTestMessage(0, "HVDP Checker - STOP ON ERROR: OFF");
	else
		tester->DLogTestMessage(1, "HVDP Checker - STOP ON ERROR: ON");

	return g_passFlag ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE EEPromTest()
{   //Test Program Start 
  UINT slot = GetSlotNumber();

	if (slot && (g_abortTest == FALSE)) {
		tester->DLogTestTitle("HVDP_ck EEProm");
		return TestEEProm (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ThermometerTest()
{   //Test Program Start 
  UINT slot = GetSlotNumber();

	if (slot && (g_abortTest == FALSE)) {
        return TestThermometer (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE FPGATest()
{   //Test Program Start 
  UINT slot = GetSlotNumber();

	if (slot && (g_abortTest == FALSE)) {
		return TestFPGA (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_DUT_and_BUS_Relays() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (tester->GetGParmBool("FactoryMode")) {
		tester->DLogTestTitle("HVDP_ck Thermometer");
		tester->DLogTestTitle("HVDP_ck FPGA");
		if (dpc_NotCalled) {
			g_passFlag = false;
			return CCV_FAILED;
		}
		if (slot && (g_abortTest == FALSE)) {
			tester->DLogTestTitle("HVDP_ck HVDP_DUT_and_BUS_Relays");
			return Test_HVDP_DUT_and_BUS_Relays (slot);
		}
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus1() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
        tester->DLogTestTitle("HVDP_ck ABus1");
        return Test_HVDP_ABus1 (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus2() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
        return Test_HVDP_ABus2 (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus3() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
        return Test_HVDP_ABus3 (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_ABus4() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
		g_passFlag = CCV_PASSED;
        return Test_HVDP_ABus4 (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_CalBus() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
        return Test_HVDP_CalBus (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_8_to_1_Attenuator() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
		return Test_HVDP_8_to_1_Attenuator (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_DutLoad() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
		return Test_HVDP_DutLoad (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_ByPass_Mode_Output_Accuracy() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
	if (slot && (g_abortTest == FALSE)) {
        return Test_HVDP_ByPass_Mode_Output_Accuracy (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_HVDP_Drive_Mode_Output_Accuracy() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
		g_passFlag = CCV_PASSED;
        return Test_HVDP_Drive_Mode_Output_Accuracy (slot);
	}
	return CCV_NOT_RUN;
}


extern "C" TESTAPP_API CCV_STATE Test_HVDP_Input_Impedance() 
{   //Test Program Start 
  UINT	slot = GetSlotNumber();

	if (dpc_NotCalled) {
		g_passFlag = false;
		return CCV_FAILED;
	}
    if (slot && (g_abortTest == FALSE)) {
        return Test_HVDP_Input_Impedance (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Test_Finish() 
{
	if (g_abortTest) {
		return CCV_ABORTED;
	}
	// else Everything seems normal
	ddp->ForceIdle ();
	const char *patPath = tester->GetFilePath("HvdpDCTest.do");
	ddp->PatternUnLoad(patPath);
	g_ccvStatus = g_passFlag ? CCV_PASSED : CCV_FAILED;
	return g_ccvStatus;
        tester->DLogTestTitle("HVDP_ck ABus2");
        tester->DLogTestTitle("HVDP_ck ABus3");
        tester->DLogTestTitle("HVDP_ck ABus4");
        tester->DLogTestTitle("HVDP_ck CalBus");
        tester->DLogTestTitle("HVDP_ck 8_to_1_Attenuator");
        tester->DLogTestTitle("HVDP_ck DutLoad");
        tester->DLogTestTitle("HVDP_ck ByPass_Mode_Output_Accuracy");
        tester->DLogTestTitle("HVDP_ck Drive_Mode_Output_Accuracy");
        tester->DLogTestTitle("HVDP_ck Input_Impedance");
}

// End of Test Sequence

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
		slot = tester->GetGParmInt(HVDPSLOT);
	else
		slot = Slot_Under_Test;
    if (slot < 2) {
        tester->DLogTestMessage(1, "Invalid slot (%d) specified, Using Slot %d.", slot, g_firstBoardSlot);
        slot = g_firstBoardSlot;
    }
    if (!hvdp->IsHvdp(slot))   {
        tester->DLogTestMessage(0, "Slot %d is not an Hvdp, Using SLOT %d.", slot, g_firstBoardSlot);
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

