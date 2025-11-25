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
#include "LbSupport.h"          // For LbLogHeader
#include "DPCVerifyExtern.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#include "DcvMeter.h"
#include "DcvPmu.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static bool         g_loadboard_and_power_ok = false;
static CCV_STATE   g_ccvStatus = CCV_ABORTED;
static BOOL        g_passFlag = TRUE;
UINT			g_firstBoardSlot = 0;
UINT			g_firstOviBoard  = 0;
bool			Test_Aborted = false;
UINT			g_sbaSlot;
unsigned long * abortFlag = NULL;
static UINT           g_slot           = 0;
static VERIFY_TYPE    g_verifyType     = CCV_VERIFY;

// Utilities
UINT GetSlotNumber ();
static void InitializeMeter (void);

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
	ddp->Init();
    delete tester;
}


extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

	// AskForLoadboard() filters the list for system compatibility
	DcvLoadboardList lbList;
	lbList.push_back(LB_DX_AC_CAL);
	lbList.push_back(LB_DPC_AC_CAL);
	lbList.push_back(LB_EX_AC_CAL);
	lbList.push_back(LB_ASLX_AC_CAL);
	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(lbList);
	Test_Aborted = TRUE;
	g_ccvStatus = CCV_ABORTED;

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (dpc->IsDpc(i))
                g_firstBoardSlot = i;
	g_slot = g_firstBoardSlot;
	ddp->Init();
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
    g_slot       = slot;
	g_verifyType = type;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start

	if ( !g_slot) {
		g_ccvStatus = CCV_NOT_RUN;
		return g_ccvStatus;
	}

	if ( !g_loadboard_and_power_ok) {
		g_ccvStatus = CCV_ABORTED;
		return g_ccvStatus;
	}

	g_sbaSlot = SbaSlotForCageSlot(g_slot);
	g_firstOviBoard = OviSlotForCageSlot(g_slot);
	g_passFlag = false;

	VerifyDPC(g_slot); // Sets g_ccvStatus;

	return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	ddp->Init();
	//meterMan->BoxClear(METER_BOX);
	g_dcv_meter->meter_reset();
	return g_ccvStatus;
}

// Test Sequence Start 
// InitializeDPCVerify()
//   On abort, sets g_passFlag = false and Test_Aborted = TRUE
//   On pass, sets g_passFlag = true  and Test_Aborted = FALSE
//   On fail, sets g_passFlag = false and Test_Aborted = FALSE
//
extern "C" TESTAPP_API CCV_STATE InitializeDPCVerify() 
{
  char			buff[128];
  int			i, unit, pin;

	Test_Aborted = TRUE;
	g_passFlag = false;
	if (!g_loadboard_and_power_ok) {
		return CCV_NOT_RUN;
	}

	tester->DLogTestMessage(1, "");
    tester->DLogTestTitle("dpc_vrf: Initialize");

	UINT slot = GetSlotNumber();

	ddp->Init();

	// Read EEPROM
	StiFlashHeader eeprom;
	if (ddp->ReadEEPromHeader(slot,eeprom) != STISTATUS_OK) {
        tester->DLogFailMessage(slot,0, 20000,
			"DPC EEPROM", "Read FAILED");
	}
	else {
		LbLogHeader(slot, "DPC", eeprom);
	}

	sprintf (buff,"DPC Verify Version = %s", DPCVERIFYVERSION);
    tester->DLogTestMessage(0, buff);

	BOOL mode = tester->GetModeVarBool ("FactoryTestMode");
	if (mode) {
		tester->DLogMode (DLOG_MODE_IMMEDIATE);
	}
	sprintf (buff,"DPC Verify FactoryTest mode = %s", mode ? "ON" : "OFF" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("VerboseMode");
	sprintf (buff,"DPC Verify Verbose mode = %s", mode ? "ON" : "OFF" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPMUFVTest");
	sprintf (buff,"DPC Verify SkipPMUFVTest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPMUFITest");
	sprintf (buff,"DPC Verify SkipPMUFITest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPMUMVTest");
	sprintf (buff,"DPC Verify SkipPMUMVTest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPMUMITest");
	sprintf (buff,"DPC Verify SkipPMUMITest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipComparatorTest");
	sprintf (buff,"DPC Verify SkipComparatorTest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPinFVTest");
	sprintf (buff,"DPC Verify SkipPinFVTest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPinFITest");
	sprintf (buff,"DPC Verify SkipPinFITest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPinLoadCurrent");
	sprintf (buff,"DPC Verify SkipPinLoadCurrent mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPinVComm");
	sprintf (buff,"DPC Verify SkipPinVComm mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	mode = tester->GetModeVarBool ("SkipPinLeakageTest");
	sprintf (buff,"DPC Verify SkipPinLeakageTest mode = %s", mode ? "TRUE" : "FALSE" );
    tester->DLogTestMessage(0, buff);

	sba->BoardInit(g_sbaSlot);	//init step bus adapter

	InitializeMeter();		//init gpib dmm
	if (g_meterInitialized != 1) {
		if (g_meterInitialized == -1) {
			sprintf (buff, "Please switch DMM to Rear Terminals");
		} else {
			sprintf (buff, "DMM is required at GPIB address %d", METER_BOX);
		}
		tester->DLogFailMessage(slot,0, 30000, "Meter Error", buff);
		return CCV_FAILED;
	}

	StiDpcBoard *board = (StiDpcBoard*) dpc->GetBoard(slot);
	if ( !board || (board->GetCalibrated() != CCV_PASSED)) {
		tester->DLogFailMessage(slot,0, 40000,
			"DPC NOT CALIBRATED", "ABORTING");
		return CCV_FAILED;
	}

   		double Cal_temperature = board->GetLastCalTemperature();
   		double Vrf_temperature = sba->ReadTemperature(slot);
   		double delta           = Vrf_temperature - Cal_temperature;
        char msg[128];
		snprintf(msg, sizeof(msg), "Cal temperature = %g C, Temperature now = %g C",
			Cal_temperature, Vrf_temperature);
	BOOL testPassed = tester->DLog(10000, "Temperature change since Calibration",
			delta, -5.0, 5.0, U_deg_C, msg, slot, 0);

	if (tester->GetModeVarBool ("FactoryTestMode"))
		tester->DLogMode(DLOG_MODE_IMMEDIATE);
	ddp->MasterClock (DDP_INTERNAL_CLOCK, MCLK_FREQ); //need to set master clock
	//**********************************************************************
	// assign pin card cage slots to pin card unit numbers and then map pins
	//**********************************************************************
	ddp->GetUnitMap(1, slot, &unit);
	if ( unit > 0 )
		ddp->UnMapPinCard(1, unit);

 	if (ddp->MapPinCard(1, slot)) {
        tester->DLogFailMessage(slot,0, 50000,
        	"DPC Verify", "MapPinCard() FAILED");
		return CCV_FAILED;
	}
	//*****************************************************
	//*****************  map pins *************************
	//*****************************************************
	for (i = 1; i <= 16; i++){
		ddp->DutPin(1, slot, i, &pin);
		if ( pin > 0 )
			ddp->UnMapDutPin(1, pin);

		if(ddp->MapDUTPin (i, slot, i)) {
			tester->DLogFailMessage(slot, i, 60000,
				"DPC Verify", "MapDUTPin() FAILED");
			return CCV_FAILED;
		}
	}
 	WaitmSec( 10 );
	//*** Load pattern  ****************************
	const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
    ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
    ddp->PatternCurrent(patPath);
	dd_init();	//initialize, set Formats, Delays and Levels


	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN1 = pmu_info->first_channel_num;
	UINT PMU_PINS = pmu_info->num_channels;
	UINT pmu_chan;

	//ovi->BoardInit( g_firstOviBoard );
	g_pmu->init(slot);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	g_pmu->close_local_ground_sense(slot);
	//for (i = 0;i < OVI_PINS; i++) {
	//	ovi->GateOff (g_firstOviBoard, i+1);
	//	ovi->SetRelays (g_firstOviBoard, i+1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	//}
	for (i = 0, pmu_chan = PMU_CHAN1; i < int(PMU_PINS); i++, pmu_chan++) {
		g_pmu->gate_off(slot, pmu_chan);
		g_pmu->open_relay_cal_bus(slot, pmu_chan);
	}
	ddp->ClearRelays();
	WaitmSec(10);
	Test_Aborted = FALSE;
	g_passFlag = testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE PMU_Force_Volt_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = PMU_Force_Volt_Test(slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE PMU_Force_Current_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = PMU_Force_Current_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE PMU_Measure_V_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = PMU_Measure_V_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE PMU_Measure_I_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = PMU_Measure_I_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE PMU_Measure_I_CM_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = PMU_Measure_I_CM_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Pin_CMP_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = Pin_CMP_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Pin_Force_V_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = Pin_Force_V_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Pin_Force_I_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = Pin_Force_I_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Pin_ALComm_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = Pin_ALComm_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Pin_Leakage_Test() 
{
	UINT slot = GetSlotNumber();
	if (slot && !Test_Aborted) {
		BOOL testPassed = Pin_Leakage_Test (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE FinishDPCVerify() 
{
	if (Test_Aborted) {
		g_passFlag = FALSE;
		g_ccvStatus = CCV_FAILED;
		return CCV_FAILED;
	}

	UINT slot = GetSlotNumber();
	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN1 = pmu_info->first_channel_num;
	UINT PMU_PINS = pmu_info->num_channels;
	UINT i, pmu_pin;

	//**********************************************************************
	//************************** Clear all relays and init *****************
	//**********************************************************************
	const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
	ddp->PatternUnLoad (patPath);
	sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);	
	ddp->ClearRelays();
	ddp->Reset();
	//ovi->GateOff  (g_firstOviBoard);
	for (i = 0, pmu_pin=PMU_CHAN1; i < PMU_PINS; i++, pmu_pin++)
		g_pmu->gate_off(slot, pmu_pin);
	//ovi->BoardInit(g_firstOviBoard);
	g_pmu->init(slot);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_OPEN);
	g_pmu->open_local_ground_sense(slot);
	g_ccvStatus = (g_passFlag) ? CCV_PASSED : CCV_FAILED;
	return g_ccvStatus;
}
//Test Sequence Stop

// Utilities
UINT GetSlotNumber ( void )
{
  char message[128];
  UINT slot = 0;

	if (g_slot == 0)
		slot = tester->GetGParmInt(DPCSLOT);
	else
		slot = g_slot;
    if (slot < 2) {
        sprintf (message, "DPC Verify: Wrong slot (%d) programmed, Using slot %d.", slot, g_firstBoardSlot);
        tester->DLogTestMessage(0, message);
        slot = g_firstBoardSlot;
    }
    if (!dpc->IsDpc(slot))   {
		sprintf (message, "DPC Verify: Slot %d is not a DPC, Using slot %d.", slot, g_firstBoardSlot);
        tester->DLogTestMessage(1, message);
		slot = g_firstBoardSlot;
	}

    return slot;
}

static void InitializeMeter (void)
{
	char str[16];
	if (g_dcv_meter->meter_reset() == true)
	{
		g_dcv_meter->send_meter_command("ROUT:TERM?");
		g_dcv_meter->read_meter_command(str, sizeof(str));
		if (str[0] == 'R')
			g_meterInitialized = 1;
		else
			g_meterInitialized = -1;
	}
	else
		g_meterInitialized = 0;
}

