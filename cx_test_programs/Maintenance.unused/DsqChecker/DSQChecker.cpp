/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"             // DSQ Checker #includes

#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "UilbDutSiteChecker.h" // for UilbDsqTest

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// Program GLOBALs
int				MaxErrors;
UINT			first_Slot = 0;
static	CCV_STATE g_ccvStatus = CCV_ABORTED;
static	UINT     g_slot = 0;
static	UINT     g_firstBoardSlot = 0;
		ULONG	*abortFlag = NULL;
		BOOL	test_Aborted = TRUE;
extern	BOOL	isCCV;

// Utilities
void DSQ_Display_Setup ( void );
static UINT GetSlotNumber ( void );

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

	ddp->Init();
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
    {
        if (! g_firstBoardSlot)
        {
            if (dsq->IsDsq(i))
            {
                g_firstBoardSlot = i;				// In case no Slot # passed in
            }
	    else
            {
		g_firstBoardSlot = 0;
            }
        }
    }
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.

    g_slot = slot;				// Here when run from Tester Configuration Slot # passed in
	g_firstBoardSlot = slot;
	isCCV = slot != 0;
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.

	if (slot > 2) {
		g_ccvStatus = CheckDSQ(slot);
	}
	else {
        tester->DLogFailMessage(slot,0,0, "DSQ Board not Found", "Aborting");
		g_ccvStatus = CCV_ABORTED;
	}
    return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start executed ONLY when Test Sequence is NOT Present
    return CheckCalVerify(0, CCV_CHECKER);
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return g_ccvStatus;
}

// Checker ONLY checks a single DSQ per Cage
// Test Sequence
extern "C" TESTAPP_API CCV_STATE InitializeDSQChecker() 
{
    // This function is called when Test Sequence is executed
  char	buff[128];
  UINT	dpcCount,i,j;

  StiFlashHeader	eeprom;
  int   unit, pin;

	test_Aborted = FALSE;

	tester->DLogTestMessage(1, "");
    tester->DLogTestTitle("dsq_ck: Initialize");

	UINT slot = GetSlotNumber();
	if (!dsq->IsDsq(slot)) {
        tester->DLogTestMessage(1, "DSQ Checker Board NOT Found, ABORT");
		test_Aborted = TRUE;
		return CCV_ABORTED;
	}

    // Dummy call to do summary result not being reported to UNTESTED
    tester->DLog(DSQCK_AUTONUM, "DSQ Init", 1, 1, 1, U_INT, NULL, slot, 0);

	for (i=1;i<=OEM_CAGES;i++)			// For all 4 CXe cages
		ddp->DeselectCage(i);
	ddp->SelectCage(slot/OEM_TESTHEAD_SLOTS + 1);

	if (!tester->IsEmulating())	{
		if (tester->GetGParmInt("MAXMemErrors") != tester->GetModeVarInt("MAXMemErrors"))
			MaxErrors = tester->GetGParmInt("MAXMemErrors");	// Under UNIX GetGParmInt does not work
		else
			MaxErrors = tester->GetModeVarInt("MAXMemErrors");
		if (MaxErrors == 0)
			MaxErrors = 10;
		
		if (dsq->ReadEEPromHeader (slot, eeprom) == STISTATUS_OK) {
			if (strcmp(eeprom.GetSerialNumber(),"00000000") == 0) {	// Blank EEPROM ?
				tester->DLogFailMessage(slot,0,0, "Board ID EEPROM is Blank", "Needs to be Programmed");
			}
			else {
				sprintf(buff,"DSQ Board Serial Number %s", eeprom.GetSerialNumber());
				tester->DLogTestMessage(0, buff);
				sprintf(buff,"DSQ Board Hardware Version %s", eeprom.GetBoardVersion());
				tester->DLogTestMessage(0, buff);
				sprintf(buff,"DSQ Board Hardware Revision %s", eeprom.GetBoardRevision());
				tester->DLogTestMessage(0, buff);
			}
		}
		else {
			sprintf(buff,"DSQ EEPROM Read FAILED in Slot %d",slot);
			tester->DLogFailMessage(slot,0,DSQCK_AUTONUM, buff, "");
			test_Aborted = TRUE;
			return CCV_ABORTED;
		}
	}
	Dsq_SEQ_FPGA_Rev_Number = GETDSQREG(dsq, slot, DSQ_REVISION);
	sprintf (buff,"DSQ SEQ FPGA Rev: %x", Dsq_SEQ_FPGA_Rev_Number);
    tester->DLogTestMessage(0, buff);

	first_Slot = BackPlaneSlotForCageSlot (slot);
	sprintf (buff,"DSQ Checker In Slot Num. %d", slot);
    tester->DLogTestMessage(0, buff);
	DSQ_Display_Setup ();

	// Get pin card slots and map pins
	if (dpc_count == 0) {
        tester->DLogTestMessage(1, "DSQ Checker, NO DPC Detected in the system, ABORTING");
		test_Aborted = TRUE;
		return CCV_ABORTED;
	}

	// Each Cage is 32 slots - OEM_TESTHEAD_SLOTS
	dpcCount = 0;
	for (i = first_Slot;i < (first_Slot+OEM_TESTHEAD_SLOTS);i++) {
		if (dpc->IsDpc(i)) {		// For Every DPC See If It Is Mapped
			ddp->GetUnitMap(1, i, &unit);
			if ( unit > 0 )			// And Un Map If It Is
				ddp->UnMapPinCard(1, unit);
			// New Mapping is One Based starting with Virtual Unit 1
			// Mapped to Physical Device i
			if (ddp->MapPinCard(dpcCount + 1, i )) {
				sprintf (buff, "DSQ Checker, MapPinCard Error Slot %d, ABORTING",i);
                tester->DLogTestMessage(1, buff);
				test_Aborted = TRUE;
				return CCV_ABORTED;
			}
			DPCSlotNum[dpcCount] = i;
			dpcBoard = (StiDpcBoard&) *dpc->GetBoard(DPCSlotNum[dpcCount]);
			sprintf (buff, "DSQ Checker, DPC In Cage %d Slot %d",((first_Slot/OEM_TESTHEAD_SLOTS)+1), i);
            tester->DLogTestMessage(0, buff);
			dpcCount++;
		}
	}

	for (i = 0; i < dpcCount; i++) {	// For every Board in the Card Cage
		for (j = 1; j <= NUM_CHANNELS; j++) { 	// Map All 16/32 Channels
			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			ddp->DutPin(1,(DPCSlotNum[i]),j, &pin);
			if ( pin > 0 )
				ddp->UnMapDutPin(1, pin);

			if (ddp->MapDUTPin( ((i * NUM_CHANNELS) + j) , DPCSlotNum[i], j )) {
				sprintf (buff, "DSQ Checker, MapDUTPin Error Pin %d, ABORTING",(i * NUM_CHANNELS) + j);
                tester->DLogTestMessage(1, buff);
				test_Aborted = TRUE;
				return CCV_ABORTED;
			}
		}
	}

	dsq->BoardInit( slot);
	Dsq_FPGA_Rev_Number = GETDSQREG(dsq, slot, DSQ_SBI_PPROM);
	Dsq_FPGA_Rev_Number &= 0xFF00;
	Dsq_FPGA_Rev_Number = Dsq_FPGA_Rev_Number >> 8;
	g_ccvStatus = CCV_PASSED;
	return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkBoardIDTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: BoardIDT");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkBoardIDTest(slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkEEPROMTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: EEPROM");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkEEPROMTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkThermometerTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: Thermometer");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkThermometerTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkMCLKRegTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: MCLKReg");
	UINT slot = GetSlotNumber ();

	BOOL testPassed = DSQChkMCLKRegTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkRegTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: Reg");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkRegTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkTMUTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: TMU");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkTMUTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkSyncBusTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: SyncBus");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkSyncBusTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkMCLKCounterTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    //tester->DLogTestTitle("dsq_ck: MCLKCounter");
	// moved the "dsq_ck: MCLKCounter" title to DSQChkMCLKCounterTest() func.
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkMCLKCounterTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkFRAMTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: FRAM");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkFRAMTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkMRAMTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: MRAM");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkMRAMTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkLVMTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: LVM");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkLVMTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkHRAMTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: HRAM");
	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkHRAMTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkPatternTest() 
{
	if (test_Aborted)
		return CCV_ABORTED;

    tester->DLogTestTitle("dsq_ck: Pattern");

	UINT slot = GetSlotNumber ();
	BOOL testPassed = DSQChkPatternTest (slot);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE DSQChkDUTIOTest() 
{
	trumped_result rslt;

	if (test_Aborted)
		return CCV_ABORTED;

	UINT slot = GetSlotNumber ();

	rslt = UilbDsqTest(slot);
	BOOL testPassed = (rslt != Fail_result);

    g_passFlag &= testPassed;
	if (!testPassed)
		g_ccvStatus = CCV_FAILED;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE FinishDSQChecker()
{   //Test Program Start 

	if (test_Aborted) {
		g_ccvStatus = CCV_ABORTED;
	}
	return g_ccvStatus;
}

// Utilities
static UINT GetSlotNumber ()
{
    if (g_slot)
        return g_slot;

	UINT slot = tester->GetGParmInt("Slot");
	if (slot < 2) {
		for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
			if (dsq->IsDsq(i)) {
				slot = i;
				break;
			}
    }
	if (dsq->IsDsq(slot))
		return slot;
	else
		return 0;
}

void DSQ_Display_Setup ( void )
{
    tester->DLogTestMessage(0, tester->GetModeVarBool (FACTORY_TEST_MODE) ?
                                         "Factory Test Mode: ON" :
                                         "Factory Test Mode: OFF");
    tester->DLogTestMessage(0, tester->GetModeVarBool (VERBOSE_MODE) ?
                                         "Verbose Mode: ON" :
                                         "Verbose Mode: OFF");
    tester->DLogTestMessage(0, tester->GetModeVarBool (ERROR_HANDLER_ON) ?
                                         "Error on Handler: ON" :
                                         "Error on Handler: OFF");
    tester->DLogTestMessage(0, tester->GetModeVarBool (STOP_ON_ERROR) ?
                                         "Stop on Error: ON" :
                                         "Stop on Error: OFF");
    tester->DLogTestMessage(0, tester->GetModeVarBool (DSQ_STAND_ALONE_MODE) ?
                                         "DSQ Stand Alone Mode: ON" :
                                         "DSQ Stand Alone Mode: OFF");
    tester->DLogTestMessage(0, "Maximum Memory Errors: %d", MaxErrors);
}
