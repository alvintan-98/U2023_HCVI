/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing

// =========================================================================
// DPCChecker program file.
// 
// ========================================================================= 

#include "StdAfx.h"         // DPCChecker #includes

#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "LbSupport.h"

#ifdef DEBUG
	#define new DEBUG_NEW
	#undef THIS_FILE
	static char THIS_FILE[] = __FILE__;
#endif

static BOOL             g_initPassed = FALSE;
static CCV_STATE        g_ccvStatus = CCV_ABORTED;
static CCV_STATE        g_ccvResult = CCV_ABORTED;
static CCV_STATE        g_calState  = CCV_NOT_RUN;

int         g_MaxErrors = 0x7fffffff;
UINT		g_firstBoardSlot;
UINT		g_sbaSlot;
UINT		g_oviSlot;
double      MCLK_FREQ;


extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
} // InitializeSystem

extern "C" TESTAPP_API void UnLoadTest() 
{	// Executed when this Program is unloaded.
	delete tester;
} // UnLoadTest


extern "C" TESTAPP_API void InitializeTest() 
{	// Executed before RunTest.
	// Find the first DPC board and store slot number

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

	for (int i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
	{
		if (! g_firstBoardSlot)
			if (dpc->IsDpc(i))
				g_firstBoardSlot = i;
	}
	ddp->Init();
} // InitializeTest

extern "C" TESTAPP_API CCV_STATE EndTest() 
{	// Executed when RunTest ends
    return g_ccvStatus;
} // EndTest


// Test Sequence Wrappers
extern "C" TESTAPP_API CCV_STATE InitializeChecker() 
{
	  char      buff[128];
	  char      test_name_buff[128];
	  int       i,
				driver_status,
				tmu_num_samples;
	  int   unit, pin;
	UINT slot = GetSlotNumber();

    tester->DLogTestMessage(1, "");
    tester->DLogTestTitle("dpc_ck: Initialize");

    g_ccvStatus = CCV_ABORTED;
	g_ccvResult = CCV_PASSED;
	g_initPassed = FALSE;		// Prevents followup tests from running

	// board part serial number, etc is logged in the ID EEprom test

		g_sbaSlot = SbaSlotForCageSlot(slot);
		g_oviSlot = OviSlotForCageSlot (slot);

        // Dummy call to make summary result happy
        tester->DLog(DPCCK_AUTONUM, "DPC Checker Init", 1, 1, 1, U_INT, NULL, slot, 0);

			for (i=1;i<=OEM_CAGES;i++)			// For all 4 Cobra cages
				ddp->DeselectCage(i);
			ddp->SelectCage(slot/OEM_TESTHEAD_SLOTS + 1);

		// Get the slot number to test
			if (!dpc->IsDpc(slot)) {
                tester->DLogFailMessage(slot, 0, AUTONUM, "DPC Checker: Board NOT Found, Test ABORTED", NULL);
				g_ccvResult = CCV_ABORTED;
				return g_ccvResult;
			} // if !dpc
  
		// assign pin card cage slots to pin card unit numbers and then map pins
			ddp->GetUnitMap(1, slot, &unit);
			if ( unit > 0 )
				ddp->UnMapPinCard(1, unit);

			driver_status = ddp->MapPinCard(1, slot);
			if (driver_status) {
				sprintf (test_name_buff, "DPC Checker MapPinCard FAILED in slot %d", slot);
                tester->DLogFailMessage(slot, 0, AUTONUM, test_name_buff, NULL);
				g_ccvResult = CCV_ABORTED;
				return g_ccvResult;
			} // if driver_status

			// map pins
				for (i = 0; i < 16;i++){
					ddp->DutPin(1,slot,i+1, &pin);
					if ( pin > 0 )
						ddp->UnMapDutPin(1, pin);

					driver_status = ddp->MapDUTPin (i+1, slot, i+1);
					if(driver_status) {
						sprintf (test_name_buff, "DPC Checker MapDUTPin FAILED in slot %d", slot);
                        tester->DLogFailMessage(slot, 0, AUTONUM, test_name_buff, NULL);
						g_ccvResult = CCV_FAILED;
						return g_ccvResult;
					} // if driver_status
				} // for i

		// Init DPC
			ddp->Reset();
		
		// Init Sba to clear SYNCBUS and open all relays
			sba->BoardInit (g_sbaSlot);

		// Identify DPC Checker Revision
			sprintf (buff,"DPC Checker Revision: %s", DPCCHECKERREVISION);
            tester->DLogTestMessage(0, buff);
		
		// Add mode variables to dlog how test was executed.
            sprintf (buff, "DPC Checker Mode: %-16s = %s", FACTORY_TEST_MODE,
                            tester->GetModeVarBool (FACTORY_TEST_MODE) ? "ON" : "OFF");
            tester->DLogTestMessage(0, buff);

            sprintf (buff, "DPC Checker Mode: %-16s = %s", VERBOSE_MODE,
                            tester->GetModeVarBool (VERBOSE_MODE) ? "TRUE" : "FALSE");
            tester->DLogTestMessage(0, buff);

            sprintf (buff, "DPC Checker Mode: %-16s = %s", STOP_ON_ERROR,
                            tester->GetModeVarBool (STOP_ON_ERROR) ? "TRUE" : "FALSE");
            tester->DLogTestMessage(0, buff);

            sprintf (buff, "DPC Checker Mode: %-16s = %s", BENCH_MODE,
                            tester->GetModeVarBool (BENCH_MODE) ? "TRUE" : "FALSE");
            tester->DLogTestMessage(0, buff);

			tmu_num_samples = tester->GetModeVarInt (TMU_NUM_SAMPLES);
			sprintf (buff, "DPC Checker Mode: %-16s = %d", TMU_NUM_SAMPLES, tmu_num_samples);
            tester->DLogTestMessage(0, buff);

			g_MaxErrors 	= tester->GetModeVarInt (MAX_ERRORS);
			sprintf (buff, "DPC Checker Mode: %-16s = %d", "Max Number of Errors", g_MaxErrors);
            tester->DLogTestMessage(0, buff);

			MCLK_FREQ = tester->GetModeVarFloat (MASTER_CLOCK_FREQ);
			if ((MCLK_FREQ < MCLCK_FREQ_MIN) || (MCLK_FREQ > MCLCK_FREQ_MAX))
				MCLK_FREQ = DSQ_MCLOCK_FREQ_MAX;
			sprintf (buff, "DPC Checker Mode: %-16s = %.2fHz", MASTER_CLOCK_FREQ, MCLK_FREQ);
            tester->DLogTestMessage(0, buff);

		// Disable calibration factors for Pin Card
			StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot);
			if (&dpcBoard) {
				g_calState = dpcBoard.GetCalibrated();
				dpcBoard.SetCalibrated(CCV_NOT_RUN);
			} // if &dpcBoard

		if (dpc == NULL) {
			sprintf (buff, "DPC Checker Test ABORTED, NO DPC FOUND in slot %d", slot);
            tester->DLogFailMessage(slot, 0, AUTONUM, buff, NULL);
			g_ccvResult = CCV_FAILED;
			return g_ccvResult;
		} // if dpc

	g_initPassed = TRUE;		// Allow followup tests to run
	return CCV_PASSED;

} // InitializeChecker

	extern "C" TESTAPP_API CCV_STATE Test_DPCIDtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCIDtest (slot, 100);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCIDtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCIdeepromtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCIdeepromtest (slot, 200);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCIdeepromtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCRegistertest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCRegistertest (slot, 300);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCRegistertest

	extern "C" TESTAPP_API CCV_STATE Test_DPCThermtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCThermtest (slot, 400);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCThermtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCMemorytest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCMemorytest (slot, 500);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCMemorytest

	extern "C" TESTAPP_API CCV_STATE Test_DPCPMUtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCPMUtest (slot, 600);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCPMUtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCPinDrivetest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCPinDrivetest (slot, 700);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCPinDrivetest

	extern "C" TESTAPP_API CCV_STATE Test_DPCPinComptest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCPinComptest (slot, 800);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCPinComptest

	extern "C" TESTAPP_API CCV_STATE Test_DPCPinLoadtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCPinLoadtest (slot, 900);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCPinLoadtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCDLLVolttest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCDLLVolttest (slot, 1000);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCDLLVolttest

	extern "C" TESTAPP_API CCV_STATE Test_DPCTMUtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCTMUtest (slot, 1100);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCTMUtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCSynctest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCSynctest (slot, 1200);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCSynctest

	extern "C" TESTAPP_API CCV_STATE Test_DPCSvmlvmtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCSvmlvmtest (slot, 1300);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCSvmlvmtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCFormattest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCFormattest (slot, 1400);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCFormattest

	extern "C" TESTAPP_API CCV_STATE Test_DPCBurstcomptest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCBurstcomptest (slot, 1500);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCBurstcomptest

	extern "C" TESTAPP_API CCV_STATE Test_DPCTsettest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCTsettest (slot, 1600);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCTsettest

	extern "C" TESTAPP_API CCV_STATE Test_DPCC0test() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCC0test (slot, 1700);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCC0test

	extern "C" TESTAPP_API CCV_STATE Test_DPCSendtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCSendtest (slot, 1800);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCSendtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCReceivetest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCReceivetest (slot, 1900);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} //Test_DPCReceivetest

	extern "C" TESTAPP_API CCV_STATE Test_DPCEdgeplacetest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCEdgeplacetest (slot, 2000);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCEdgeplacetest

	extern "C" TESTAPP_API CCV_STATE Test_DPCMultiplextest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCMultiplextest (slot, 2100);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCMultiplextest

	extern "C" TESTAPP_API CCV_STATE Test_DPCARECtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCARECtest (slot, 2200);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCARECtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCMatchtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCMatchtest (slot, 2300);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCMatchtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCAtspeedtest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCAtspeedtest (slot, 2400);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCAtspeedtest

	extern "C" TESTAPP_API CCV_STATE Test_DPCHramChannelFailCounterTest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCHramChannelFailCounterTest (slot, 2500);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCHramChannelFailCounterTest


	extern "C" TESTAPP_API CCV_STATE Test_DPCDutconnecttest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCDutconnecttest (slot, 2600);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCDutconnecttest

	extern "C" TESTAPP_API CCV_STATE Test_DPCRelaytest()
	{
		UINT slot = GetSlotNumber();
		if( !slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCRelaytest (slot, 2800);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCRelaytest	

	extern "C" TESTAPP_API CCV_STATE Test_DPCDrivershapetest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCDrivershapetest (slot, 2700);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCDrivershapetest

	extern "C" TESTAPP_API CCV_STATE Test_DPCVernierlinearitytest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCVernierlinearitytest (slot, 2800);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCVernierlinearitytest

	extern "C" TESTAPP_API CCV_STATE Test_DPCHVDPconnectortest() 
	{
		UINT slot = GetSlotNumber();
		if (!slot || !g_initPassed)
			return CCV_ABORTED;
		CCV_STATE testState = DPCHVDPconnectortest (slot, 2900);
		if (testState != CCV_PASSED)
			g_ccvResult = CCV_FAILED;
		return testState;
	} // Test_DPCHVDPconnectortest
	
	extern "C" TESTAPP_API CCV_STATE FinishChecker(int slot) 
	{ 
		StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot);

		// restore calibration status for Pin Card
			if (&dpcBoard)
				dpcBoard.SetCalibrated(g_calState);

		// Check final test status
			g_ccvStatus = g_ccvResult;

		// Reset both the sequencer and pin card (power-up state)
			ddp->Reset();

		return g_ccvStatus;

} // FinishChecker


extern "C" TESTAPP_API CCV_STATE FinishDPCChecker() 
{   //Test Program Start 
	UINT slot = GetSlotNumber();
	if (slot)
		return FinishChecker(slot);
	return CCV_ABORTED;
}

extern "C" TESTAPP_API CCV_STATE InitializeDPCChecker() 
{   //Test Program Start
	// No "if (slot)" here, so at least one title is printed.
	return InitializeChecker();
}

