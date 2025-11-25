/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//   12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default
// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 
#include "StdAfx.h"
#include "MSVSDefs.h"
#include "TestExecApi.h"
#include "DPCCalibration.h"
#include "DpcCalExtern.h"
#include "LbSupport.h"          // For LbLogHeader()
#include <Multipliers.h>        // For mA, uA, etc.  Should be last #include

#include "DcvMeter.h"
#include "DcvPmu.h"

#define DPCDC_OVI_PIN_1	1
#define DPCDC_OVI_PIN_2	2

#define NUM_AVERAGE			100

// New defines used for limits in order to have good Cpk value
#define PMU_FV_NEG_LO       -2.15
#define PMU_FV_NEG_HI       -1.85
#define PMU_FV_OFFSET_LO    -0.15
#define PMU_FV_OFFSET_HI     0.15
#define PMU_FV_OFFSET_HI     0.15
#define PMU_I_100UA_LO       70e-6
#define PMU_I_100UA_HI       130e-6
#define PMU_I_1MA_LO         700e-6
#define PMU_I_1MA_HI         1.3e-3
#define PMU_I_40MA_LO        28e-3
#define PMU_I_40MA_HI        52e-3
#define PMU_I_GAIN_LO        0.7
#define PMU_I_GAIN_HI        1.3
#define PMU_MV_OFFSET_LO    -0.065
#define PMU_MV_OFFSET_HI     0.050
#define CMP_THRESHOLD_PFS_HI   6.5
#define CMP_THRESHOLD_NFS_HI  -2.0
#define CMP_THRESHOLD_PFS_LO   6.75
#define CMP_THRESHOLD_NFS_LO  -0.5




#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// GLOBALs

static BOOL isCCV = FALSE;
static int  g_meterInitialized = 0;

// Tests return TRUE on pass, FALSE on fail:
BOOL PMUForceVoltage (int slot);
BOOL PMUForceCurrent ( int slot);
BOOL PMUReadVoltage ( int slot);
BOOL PMUReadCurrent ( int slot);
BOOL PMUReadCurrentCM ( int slot);

BOOL PinVoltage ( int slot);
BOOL PinCompareVoltage ( int slot);
BOOL PinVCommutator ( int slot);
BOOL PinILoad ( int slot);
BOOL PinSpeed ( int slot);

// Local Utilities - Set Up, Measure and Display/DLog
void delay_func_DC_setup (void);
void level_func_DC_setup (void);
void dd_DC_init (void);
void fedex_DC_init( int slot );
void Cal_Pin_Drive_init (void);
bool InitializeDCMeter (void);
static void    Set_Meter_Config_DDP(DDP_PMU_I_RANGE I_Rng);
void Set_P_Compare_Connect ( int pinNum );
void Set_P_Driver_Connect(short Pin_Num);
void Set_PinVIn( char Mode );
void Set_CVOut( char Mode );
void Set_CVComm( char Mode );
bool PMU_Relay_Update ( int slot );
void ResetPmu( int slot );
void DPC_PMU_Relays_Close ( int slot );
void DPC_PMU_Relays_Close_I ( int slot );

// Main Program
CCV_STATE	DPCDCCalibrate (int slot, VERIFY_TYPE type)
{
 char           buf[256];
 short          i;
 StiFlashHeader eeProm;
 int            unit, pin;

    // Test Body
    // Initialize the DPC board:
	// Software reset of sequencer and all DPC boards
	tester->DLogTestMessage(1, "");

	isCCV = TRUE;
    StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot);
    if (&dpcBoard)
	{
		dpcBoard.SetCalibrated(CCV_NOT_RUN);
		if (dpcBoard.GetCalibration())
		{
			if (dpc->ReadEEPromHeader(0,eeProm)==STISTATUS_OK)
			{
				dpcBoard.GetCalibration()->SetSbbSerialNumber(eeProm.GetSerialNumber());
				LbLogHeader(0, "SBB", eeProm);
			}
			else
            {
				tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM,
					"DPC DC Calibration ERROR", "Can't read SBB Serial Number.");
				return CCV_FAILED;
            }

			if (dpc->ReadEEPromHeader(dpcBoard.GetDsqSlot(),eeProm)==STISTATUS_OK)
			{
				dpcBoard.GetCalibration()->SetDsqSerialNumber(eeProm.GetSerialNumber());
				LbLogHeader(dpcBoard.GetDsqSlot(), "DSQ", eeProm);
			}
			else
            {
				sprintf ( buf, "Can't read DSQ Serial Number.");
				tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM,
					"DPC DC Calibration ERROR", "Can't read DSQ Serial Number.");
				return CCV_FAILED;
            }
		}
		else {
			tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM,
				"DPC DC Calibration ERROR", "Calibration pointer is NULL");
			return CCV_FAILED;
		}
	}
	ddp->Reset ();
	ddp->ClearRelays();
	sba->BoardInit(g_sbaSlot);
	ddp->WaitmSec( 10 );
    ddp->MasterClock (DDP_INTERNAL_CLOCK, MCLK_FREQ);
    // Unit needs to be unmapped before remapping
    ddp->GetUnitMap(1, slot, &unit);
	if ( unit > 0 )
		ddp->UnMapPinCard(1, unit);

    ddp->MapPinCard(1, slot);			// Only One Board at a time
    for (i = 0; i < NUM_PINS_PER_BOARD;i ++) {
	ddp->DutPin(1,slot,i+1, &pin);
	if ( pin > 0 )
          ddp->UnMapDutPin(1, pin);

        ddp->MapDUTPin (i+1,  slot, i+1);
	}
    // Init the fedex gate arrays
    fedex_DC_init(slot);
    Cal_Pin_Drive_init ();
	// Disconnect all signal paths
    ddp->ClearRelays();
	// Read EEPROM
	if (ddp->ReadEEPromHeader(slot,eeProm) != STISTATUS_OK) {
		tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM, "DPC EEPROM", "Read FAILED");
	}
	else {
		LbLogHeader(slot, "DPC", eeProm);
	}

	sprintf (buf,"  DPC Calibration Program Version %s",DPC_DC_CALIBRATION_VER);
    tester->DLogTestMessage(0, buf);

	if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
        tester->DLogTestMessage(1, "  DPC Calibration FACTORY MODE ON");
		tester->DLogMode (DLOG_MODE_IMMEDIATE);
	}
	else
        tester->DLogTestMessage(0, "  DPC Calibration FACTORY MODE OFF");

    sprintf (buf, "  DPC Calibration VERBOSE MODE %s",tester->GetModeVarBool (VERBOSE_MODE) ? "ON" : "OFF");
    tester->DLogTestMessage(0, buf);
    sprintf (buf, "  DPC Calibration SKIP_THERMO_TEST %s",tester->GetModeVarBool (SKIP_THERMO_TEST) ? "ON" : "OFF");
    tester->DLogTestMessage(0, buf);
    sprintf (buf, "  DPC Calibration LOOP MODE %s",tester->GetModeVarBool (LOOP_MODE_ON) ? "ON" : "OFF");
    tester->DLogTestMessage(0, buf);
    sprintf (buf, "  DPC Calibration STOP_ON_ERROR %s",tester->GetModeVarBool (STOP_ON_ERROR) ? "ON" : "OFF");
    tester->DLogTestMessage(0, buf);

	sprintf (buf, "  DPC Temperature %f",ddp->ReadTemperature(slot));
    tester->DLogTestMessage(0, buf);
	sprintf (buf, "  SBA Temperature %f",sba->ReadTemperature(g_sbaSlot));
    tester->DLogTestMessage(0, buf);

	// Perform Calibration
	if (!InitializeDCMeter () && !tester->IsEmulating()) {
		if (g_meterInitialized == -1) {
			sprintf (buf, "Please switch DMM to Rear Terminals");
		} else {
			sprintf (buf, "DMM is required at GPIB address %d", METER_BOX);
		}
		tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM, "Meter Error", buf);
		return CCV_FAILED;
	}

 //   if (g_firstOviBoard == 0)
 //   {
	//	tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM, "ERROR, No OVI board", "ABORT");
	//	return CCV_FAILED;
	//}
 //   StiViBoard& viBoard = (StiViBoard&) *ovi->GetBoard(g_firstOviBoard);
	//if (viBoard.GetCalibrated() != CCV_PASSED) {
	//	sprintf (buf, "OVI in slot %d must be calibrated first", g_firstOviBoard);
	//	tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM, "ERROR", buf);
	//	return CCV_FAILED;
	//}
	
	UINT g_PMU_CHAN1, g_PMU_CHAN2;
	if (g_pmu != NULL)
	{
		if (g_pmu->init(slot) == true)
		{
			const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
			g_PMU_CHAN1 = pmu_info->first_channel_num;
			g_PMU_CHAN2 = g_PMU_CHAN1 + 1;
		}
		else
			tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM, "ERROR", "Failure to Initalize PMU.");
	}
	else
		tester->DLogFailMessage(slot,0,DPCCAL_AUTONUM, "ERROR", "PMU not Detected.");

	dd_DC_init();
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	g_pmu->close_local_ground_sense(slot);
    // Initialized, start calibrating.
	
	BOOL passFlag = TRUE;
	bool stopOnError = (tester->GetModeVarBool(STOP_ON_ERROR) == TRUE ? true : false);

    if (passFlag || !stopOnError)
		passFlag &= PMUForceVoltage   (slot);

    if (passFlag || !stopOnError)
		passFlag &= PMUForceCurrent   (slot);

    if (passFlag || !stopOnError)
		passFlag &= PMUReadVoltage    (slot);

    if (passFlag || !stopOnError)
		passFlag &= PMUReadCurrent    (slot);

    if (passFlag || !stopOnError)
		passFlag &= PMUReadCurrentCM  (slot);

    if (passFlag || !stopOnError)
		passFlag &= PinVoltage        (slot);

    if (passFlag || !stopOnError)
		passFlag &= PinCompareVoltage (slot); // TBD has issue in simulation

    if (passFlag || !stopOnError)
		passFlag &= PinVCommutator    (slot);

    if (passFlag || !stopOnError)
		passFlag &= PinILoad          (slot);

    if (passFlag || !stopOnError)
		passFlag &= PinSpeed          (slot);

	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_OPEN);
	g_pmu->open_local_ground_sense(slot);
	ddp->Reset ();
	const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
    ddp->PatternUnLoad (patPath);
	isCCV = FALSE;

	return passFlag ? CCV_PASSED : CCV_FAILED;
}

//*************************************************************************
//
// Gain and Offset Correction Factor (GCF and OCF) are calculated as
//   GCF = (CAPFS-CANFS) / (MPFS-MNFS) 
//   OCF = -(MNFS * CAPFS - MPFS * CANFS) / (CAPFS - CANFS)
// where CAPFS/CANFS - Applied Positive/Negative Full Scale,
//       MPFS/MNFS - Measured Positive/Negative Full Scale.
//   DAC_CODE = ((PMU_FV + 2.25)*4095)/(9.5) 
// where PMU_FV - desired Voltage.
//
//*************************************************************************
BOOL PMUForceVoltage (int slot)
{
 BOOL			testPassed = TRUE;
	double             dvm_PFS;
	double             dvm_NFS;
 double			gain,offset;
 int            channel = 0;

    tester->DLogTestTitle("dpc_cal: PMU_ForceV");

	ddp->ClearRelays();
    sba->DisconnectDVM();
//	sba->SetBusRelays (g_sbaSlot, BUS_RELAYS_OFF);
	ddp->WaitmSec (5);
    // Set DPC relays
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	ddp->WaitmSec(10);
    sba->ConnectDVMVoltage(g_sbaSlot);
//	sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_V);	// Connect LF to GND, HF to CAL High, Measure V
	ddp->WaitmSec (10);

	// Full Scale Reading Positive
	ddp->PMUSetMeasureI("Allpins", DDP_I_RANGE_10UA, CAPFS, false);	// Set Measure I, Force V
	ddp->WaitmSec(10);

	//SPR 128457 Replaced average of 10 DVM measurements with one, high resolution measurement
	g_dcv_meter->make_meter_measurement(dvm_PFS);

	// Full Scale Reading Negative
	ddp->PMUSetMeasureI("Allpins", DDP_I_RANGE_10UA, CANFS, false);	// Set Measure I, Force V
	ddp->WaitmSec (10);

	g_dcv_meter->make_meter_measurement(dvm_NFS);

	// set PMU to a safe state prior to opening any relays
	ddp->PMUSetMeasureI("Allpins", DDP_I_RANGE_10UA, 0.0, false);	// Set Measure I, Force V
	ddp->WaitmSec (10);

    sba->DisconnectDVM();
//	sba->SetBusRelays (g_sbaSlot, BUS_RELAYS_OFF);
    ddp->ClearRelays();
    // Check the results to be valid
    testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU FV", dvm_PFS, CAPFS - 0.25, CAPFS + 0.25, U_V, "2-7 V range positive", slot, channel);
    testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU FV", dvm_NFS, CANFS - 0.25, CANFS + 0.25, U_V, "2-7 V range negative", slot, channel);

    if (testPassed) {
		// Calculate Gain Correction Factor, GCF = (CAPFS - CANFS)/(MPFS - MNFS)
		// Inverse due to the driver multiplying value by gain cal. factor
		gain = ((CAPFS - CANFS)/(dvm_PFS-dvm_NFS));

		// Calculate Offset Correction Factor, OCF = MPFS - ((MNFS - MPFS)*CAPFS)/(CANFS - CAPFS)
		// Sign change due to the driver routine which adds cal. factor to entered value
		offset = -(dvm_PFS - ((dvm_NFS - dvm_PFS)*CAPFS)/(CANFS - CAPFS));
		if (0.0 == CANFS)			// Check Offset Calculation
			offset = -dvm_NFS;
		dpc->SetPmuForceFactor(slot, DDP_I_RANGE_UNDEF, gain, offset);

        testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU FV Gain", gain, 0.9, 1.1, U_NULL, "2-7 V range", slot, channel);
        testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU FV Offset", offset, PMU_FV_OFFSET_LO, PMU_FV_OFFSET_HI, U_V, "2-7 V range", slot, channel);
	}
    
	return testPassed;
}

BOOL PMUForceCurrent(int slot)
{
	bool    testPassed = TRUE;
	double             dvm_PFS;
	double             dvm_NFS;
	double  gain;
	double  offset;
	DDP_PMU_I_RANGE I_Rng;
	const char *rng;

	tester->DLogTestTitle("dpc_cal: PMU_ForceI");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT g_PMU_CHAN1 = pmu_info->first_channel_num;
	UINT g_PMU_CHAN2 = g_PMU_CHAN1+1;

    ddp->ClearRelays();
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN2);

    // Set DPC and SBA relays
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
    sba->ConnectDVMCurrent(g_sbaSlot);
	ddp->WaitmSec (10);

	//////////////////////////////////////////////////////////////////
	I_Rng = DDP_I_RANGE_10UA;
	rng   = "10uA Range";
	Set_Meter_Config_DDP(I_Rng);
	ddp->PMUSetMeasureV(ALLPINS, I_Rng, 10E-6);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_PFS);
	testPassed &= tester->DLog(10000*I_Rng + 1, "PMU FI Pos", dvm_PFS,  PMU_I_LOW_10UA,   PMU_I_HIGH_10UA, U_A, rng,  slot, 0);

	ddp->PMUSetMeasureV(ALLPINS, I_Rng, -10E-6);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_NFS);
	testPassed &= tester->DLog(10000*I_Rng + 3, "PMU FI Neg", dvm_NFS, -PMU_I_HIGH_10UA, -PMU_I_LOW_10UA,  U_A, rng,  slot, 0);

	if (testPassed) {
		gain = ((APFSI_10 - ANFSI_10)/(dvm_PFS-dvm_NFS));
		offset = -(dvm_PFS - ((dvm_NFS - dvm_PFS)*APFSI_10) / (ANFSI_10 - APFSI_10));
		dpc->SetPmuForceFactor(slot, I_Rng, gain, offset);
		testPassed &= tester->DLog(10000*I_Rng + 5, "PMU FI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
		testPassed &= tester->DLog(10000*I_Rng + 6, "PMU FI Offset", offset, -0.00001, 0.00001, U_uA, rng, slot, 0);
	}

	//////////////////////////////////////////////////////////////////
	I_Rng = DDP_I_RANGE_100UA;
	rng   = "100uA Range";
	Set_Meter_Config_DDP(I_Rng);
	ddp->PMUSetMeasureV(ALLPINS, I_Rng, 100E-6);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_PFS);
	testPassed &= tester->DLog(10000*I_Rng + 1, "PMU FI Pos", dvm_PFS,  PMU_I_100UA_LO,   PMU_I_100UA_HI,  U_A, rng, slot, 0);

	ddp->PMUSetMeasureV(ALLPINS, I_Rng, -100E-6);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_NFS);
	testPassed &= tester->DLog(10000*I_Rng + 3, "PMU FI Neg", dvm_NFS, -PMU_I_100UA_HI,  -PMU_I_100UA_LO,  U_A, rng, slot, 0);

	if (testPassed) {
		gain = ((APFSI_100 - ANFSI_100)/(dvm_PFS-dvm_NFS));
		offset = -(dvm_PFS - ((dvm_NFS - dvm_PFS)*APFSI_100) / (ANFSI_100 - APFSI_100));
		dpc->SetPmuForceFactor(slot, I_Rng, gain, offset);
		testPassed &= tester->DLog(10000*I_Rng + 5, "PMU FI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
		testPassed &= tester->DLog(10000*I_Rng + 6, "PMU FI Offset", offset, -0.0001, 0.0001, U_uA, rng, slot, 0);
	}

	//////////////////////////////////////////////////////////////////
	I_Rng = DDP_I_RANGE_1MA;
	rng   = "1mA Range";
	Set_Meter_Config_DDP(I_Rng);
	ddp->PMUSetMeasureV(ALLPINS, I_Rng, 1.0E-3);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_PFS);
	testPassed &= tester->DLog(10000*I_Rng + 1, "PMU FI Pos", dvm_PFS,  PMU_I_1MA_LO,     PMU_I_1MA_HI,    U_A, rng,   slot, 0);

	ddp->PMUSetMeasureV(ALLPINS, I_Rng, -1.0E-3);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_NFS);
	testPassed &= tester->DLog(10000*I_Rng + 3, "PMU FI Neg", dvm_NFS, -PMU_I_1MA_HI,    -PMU_I_1MA_LO,    U_A, rng,   slot, 0);

	if (testPassed) {
		gain = ((APFSI_1000 - ANFSI_1000)/(dvm_PFS-dvm_NFS));
		offset = -(dvm_PFS - ((dvm_NFS - dvm_PFS)*APFSI_1000) / (ANFSI_1000 - APFSI_1000));
		dpc->SetPmuForceFactor(slot, I_Rng, gain, offset);
		testPassed &= tester->DLog(10000*I_Rng + 5, "PMU FI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
		testPassed &= tester->DLog(10000*I_Rng + 6, "PMU FI Offset", offset, -0.001, 0.001, U_A, rng, slot, 0);
	}

	//////////////////////////////////////////////////////////////////
	I_Rng = DDP_I_RANGE_40MA;
	rng   = "40mA Range";
	Set_Meter_Config_DDP(I_Rng);
	ddp->PMUSetMeasureV(ALLPINS, I_Rng, 40E-3);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_PFS);
	testPassed &= tester->DLog(10000*I_Rng + 1, "PMU FI Pos", dvm_PFS,  PMU_I_40MA_LO,    PMU_I_40MA_HI,   U_A, rng,  slot, 0);

	ddp->PMUSetMeasureV(ALLPINS, I_Rng, -40E-3);
	ddp->WaitmSec (10);
	g_dcv_meter->make_meter_measurement(dvm_NFS);
	testPassed &= tester->DLog(10000*I_Rng + 3, "PMU FI Neg", dvm_NFS, -PMU_I_40MA_HI,   -PMU_I_40MA_LO,   U_A, rng,  slot, 0);

	if (testPassed) {
		gain = ((APFSI_40000 - ANFSI_40000)/(dvm_PFS-dvm_NFS));
		offset = -(dvm_PFS - ((dvm_NFS - dvm_PFS)*APFSI_40000) / (ANFSI_40000 - APFSI_40000));
		dpc->SetPmuForceFactor(slot, I_Rng, gain, offset);
		testPassed &= tester->DLog(10000*I_Rng + 5, "PMU FI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
		testPassed &= tester->DLog(10000*I_Rng + 6, "PMU FI Offset", offset, -0.040, 0.040, U_A, rng, slot, 0);
	}

	ddp->PMUSetMeasureV(ALLPINS, I_Rng, 0.0);
	ddp->WaitmSec(2);
    ddp->ClearRelays();
    sba->DisconnectDVM();
	ddp->WaitmSec(2);

	return testPassed;
} // end PMUForceCurrent()

BOOL PMUReadVoltage ( int slot)
{
 BOOL				testPassed = TRUE;
 double				gain,offset;
 int                channel = 0;
	double             dvm_PFS;
	double             dvm_NFS;
	double             pmu_PFS;
	double             pmu_NFS;

    tester->DLogTestTitle("dpc_cal: PMU_MeasV");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT g_PMU_CHAN1 = pmu_info->first_channel_num;

	ddp->ClearRelays();

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.001);
	ddp->WaitmSec(10);
    sba->ConnectDVMVoltage(g_sbaSlot);
	DPC_PMU_Relays_Close(slot);		// Close PMU, CAL_BUS-HIGH,CAL_BUS_LO

	ddp->PMUSetMeasureV("Allpins", DDP_I_RANGE_10UA, 0.0, false);	// Set Force I = 0.0
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);
	g_pmu->close_local_ground_sense(slot);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(5);

	//////////////////////////////////////////////////////////////////
	g_pmu->force(slot, g_PMU_CHAN1, CAPFS, 10.0, 5e-3, 5e-3, DcvPmu::ForceVoltage);
    ddp->WaitmSec(15);

	g_dcv_meter->make_meter_measurement(dvm_PFS);
    testPassed &= tester->DLog(1, "PMU MV Pos", dvm_PFS, CAPFS - 0.25, CAPFS + 0.25, U_V, "DVM", slot, channel);

	ddp->PMUMeasure ("1", &pmu_PFS, FALSE);		// Use UnCalibrated Measurement
    testPassed &= tester->DLog(2, "PMU MV Pos", pmu_PFS, CAPFS - 0.25, CAPFS + 0.25, U_V, "PMU", slot, channel);
	 
	//////////////////////////////////////////////////////////////////
    // CANFS
	g_pmu->force(slot, g_PMU_CHAN1, CANFS, 10.0, 5e-3, 5e-3, DcvPmu::ForceVoltage);
    ddp->WaitmSec(15);

	g_dcv_meter->make_meter_measurement(dvm_NFS);
    testPassed &= tester->DLog(3, "PMU MV Neg", dvm_NFS, CANFS - 0.25, CANFS + 0.25, U_V, "DVM", slot, channel);

	ddp->PMUMeasure ("1", &pmu_NFS, FALSE);		// Use UnCalibrated Measurement
    testPassed &= tester->DLog(4, "PMU MV Neg", pmu_NFS, CANFS - 0.25, CANFS + 0.25, U_V, "PMU", slot, channel);

	//////////////////////////////////////////////////////////////////

	g_pmu->gate_off(slot, g_PMU_CHAN1);
    sba->DisconnectDVM();
	ddp->ClearRelays();
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
	g_pmu->open_local_ground_sense(slot);
    ddp->WaitmSec(2);

	// Check The Results to be Valid
    if (testPassed) {
	    gain = (dvm_PFS - dvm_NFS) / (pmu_PFS - pmu_NFS);
		offset = -(pmu_NFS - gain * dvm_NFS);
		dpc->SetPmuMeasureFactor(slot, DDP_I_RANGE_UNDEF, gain, offset);
        testPassed &= tester->DLog(5, "PMU MV",   gain,   0.9, 1.1, U_NULL, "gain", slot, channel);
        testPassed &= tester->DLog(6, "PMU MV", offset, PMU_MV_OFFSET_LO, PMU_MV_OFFSET_HI, U_V, "offset", slot, channel);
	}
	return testPassed;

} // end PMUReadVoltage()

UINT g_PMU_CHAN1 = 0;
UINT g_PMU_CHAN2 = 1;

//////////////////////////////////////////////////////////////////////
// Connect the g_pmu to the DVM, and measure the current.
// Used by PMUReadCurrent() to establish the expected value

static bool Measure_G_PMU_with_DVM(
	const char      *rng,
	int              slot,
	DDP_PMU_I_RANGE  I_Rng,
	int              testNum,
	double          *dvmVal,     // output
	double           Pmu_Range,
	double           current,
	double           voltage,
	double           tolerance,
	bool             useChan2)
{
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	Set_Meter_Config_DDP(I_Rng);
	sba->ConnectDVMCurrent(g_sbaSlot);             // Close K3, K4, K17, K20
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);         // Close K10
	if (useChan2) {
		g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN2);     // Close K12
	}

	if (useChan2) {
		g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, current/2.0, Pmu_Range, DcvPmu::ForceCurrent);
		g_pmu->force(slot, g_PMU_CHAN2, voltage, 16.0, current/2.0, Pmu_Range, DcvPmu::ForceCurrent);
		g_pmu->gate_on(slot, g_PMU_CHAN2);
	}
	else {
		g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, current, Pmu_Range, DcvPmu::ForceCurrent);
	}
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);                        // Wait to settle

	g_dcv_meter->make_meter_measurement(*dvmVal);
	double  loLim = current - tolerance;
	double  hiLim = current + tolerance;
	bool testPassed = tester->DLog(10000*I_Rng + testNum, "DVM MI", *dvmVal, loLim, hiLim, U_A, rng, slot, 0);

	g_pmu->gate_off(slot, g_PMU_CHAN1);
	if (useChan2) {
		g_pmu->gate_off(slot, g_PMU_CHAN2);
	}
	ddp->WaitmSec(2);
	sba->DisconnectDVM();                      // Open K3, K4, K17, K20
	return testPassed;

} // end Measure_G_PMU_with_DVM()


//////////////////////////////////////////////////////////////////////
// Connect the g_pmu to the DPC, and measure current with the DPC PMU.
// Used by PMUReadCurrent() to get the uncalibrated DPC value.

static bool Measure_G_PMU_with_DPC(
	const char      *rng,
	int              slot,
	DDP_PMU_I_RANGE  I_Rng,
	int              testNum,
	double          *pmuVal,     // output
	double           Pmu_Range,
	double           current,
	double           voltage,
	double           tolerance,
	bool             useChan2)
{
	double           measured_current[1];

	//////////////////////////////////////////////////////////////////
	// Force from the g_pmu to the DPC PMU
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);         // Close K3, K4, K10
	if (useChan2) {
		g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN2);     // Close K12
	}

	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(2);
	ddp->PMUSetMeasureI(OUTPUTS, I_Rng, 0.0);			// Set Appropriate Current Range, 0 Volt
	ddp->WaitmSec(2);
	if (useChan2) {
		g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, current/2.0, Pmu_Range, DcvPmu::ForceCurrent);
		g_pmu->force(slot, g_PMU_CHAN2, voltage, 16.0, current/2.0, Pmu_Range, DcvPmu::ForceCurrent);
		g_pmu->gate_on(slot, g_PMU_CHAN2);
	}
	else {
		g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, current, Pmu_Range, DcvPmu::ForceCurrent);
	}
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	double measured_current_ave = 0.0;
	for (int j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);		// Use UnCalibrated Measurement
		ddp->WaituSec(10);
		measured_current_ave += measured_current[0];
	}
	measured_current_ave = -measured_current_ave/(double)NUM_AVERAGE;
	*pmuVal = measured_current_ave;
	double  loLim = current - tolerance;
	double  hiLim = current + tolerance;
	bool testPassed = tester->DLog(10000*I_Rng + testNum, "PMU MI", *pmuVal, loLim, hiLim, U_A, rng, slot, 0);

	g_pmu->gate_off(slot, g_PMU_CHAN1);
	if (useChan2) {
		g_pmu->gate_off(slot, g_PMU_CHAN2);
	}
	ddp->WaitmSec(2);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->WaitmSec(2);

	return testPassed;

} // end Measure_G_PMU_with_DPC()

//////////////////////////////////////////////////////////////////
// Open the DPC PMU relay, and measure current.
// Used by PMUReadCurrent() to get the uncalibrated PMU offset.

static double Measure_DPC_PMU_offset(
	const char      *rng,
	int              slot,
	DDP_PMU_I_RANGE  I_Rng)
{
	double           measured_current[1];

	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// Disconnect PMU
	ddp->WaitmSec(10);										// Wait to settle
	double measured_current_ave = 0.0;
	for (int j=0; j<NUM_AVERAGE; j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);
		ddp->WaituSec (10);
		measured_current_ave += measured_current[0];
	}
	double measured_offset = measured_current_ave/(double)NUM_AVERAGE;
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);	// Reconnect PMU
	ddp->WaitmSec (10);

	return -measured_offset;

} // end Measure_DPC_PMU_offset()

//////////////////////////////////////////////////////////////////

BOOL PMUReadCurrent ( int slot)
{
	BOOL             testPassed = TRUE;
	double           current = 0.0;
	double           voltage = 0.0;
	double           gain, offset;
	double           pmu_PFS;
	double           pmu_NFS;
	double           dvm_PFS;
	double           dvm_NFS;
	DDP_PMU_I_RANGE  I_Rng;
	const char      *rng;
	VI_RANGES        Ovi_Range;
	double           Pmu_Range;
	double           tolerance;
	double           zeroLim;
	bool             useChan2;

    tester->DLogTestTitle("dpc_cal: PMU_MeasI");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	g_PMU_CHAN1 = pmu_info->first_channel_num;
	g_PMU_CHAN2 = g_PMU_CHAN1+1;

	ddp->Reset();
	ddp->ClearRelays();
	g_pmu->init(slot);
	g_pmu->close_local_ground_sense(slot);
    sba->DisconnectDVM();
	ddp->WaitmSec(2);
	dd_DC_init();
	g_pmu->force(slot, g_PMU_CHAN1, 0.0, 16.0, 5e-3, 5e-3, DcvPmu::ForceVoltage);
	g_pmu->force(slot, g_PMU_CHAN2, 0.0, 16.0, 5e-3, 5e-3, DcvPmu::ForceVoltage);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN2);

	ddp->PMUSetMeasureV(OUTPUTS, DDP_I_RANGE_10UA, 0.0);		// Make sure we force 0uA
	ddp->PMUSetMeasureI(OUTPUTS, DDP_I_RANGE_10UA, 0.0);		// Make sure we force 0 Volts
	ddp->WaitmSec(10);

	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, 0.0);		// Switch to High Current Range
	g_pmu->force(slot, g_PMU_CHAN1, 2.0, 16.0, 0.0, 50e-3, DcvPmu::ForceCurrent);
	g_pmu->force(slot, g_PMU_CHAN2, 2.0, 16.0, 0.0, 50e-3, DcvPmu::ForceCurrent);
	ddp->WaitmSec(10);

	// The DPC provides the ground path for both DPC and DVM measurements
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);

	DDP_PMU_I_RANGE rangeList[] = { DDP_I_RANGE_10UA, DDP_I_RANGE_100UA, DDP_I_RANGE_1MA, DDP_I_RANGE_40MA };
	int numRanges = sizeof(rangeList) / sizeof(rangeList[0]);
	for (int idx = 0; idx < numRanges; idx++)
	{
		I_Rng = rangeList[idx];
		switch (I_Rng)
		{
		case DDP_I_RANGE_10UA:
			rng = "10uA Range";
			Ovi_Range = OVI_RANGE_5UA;
			Pmu_Range =  5.0e-6;
			current   =  9.5e-6; // Calibrate at 95% points
			tolerance =  5.0e-6;
			zeroLim   = 25.0e-6;
			voltage   =  3.2;
			useChan2 = true;
			break;
		case DDP_I_RANGE_100UA:
			rng = "100uA Range";
			Ovi_Range = OVI_RANGE_50UA;
			Pmu_Range =  50.0e-6;
			current   =  95.0e-6;
			tolerance =  10.0e-6;
			zeroLim   = 250.0e-6;
			voltage   =  3.2;
			useChan2 = true;
			break;
		case DDP_I_RANGE_1MA:
			rng = "1mA Range";
			Ovi_Range = OVI_RANGE_5MA;
			Pmu_Range = 2.00e-3;
			current   = 0.95e-3;
			tolerance = 0.10e-3;
			zeroLim   = 2.50e-3;
			voltage   =  3.2;
			useChan2 = false;
			break;
		case DDP_I_RANGE_40MA:
			rng = "40mA Range";
			Ovi_Range = OVI_RANGE_50MA;
			Pmu_Range = 50.0e-3;
			current   = 38.0e-3;
			tolerance =  4.0e-3;
			zeroLim   = 75.0e-3;
			voltage = 3.2;
			useChan2 = false;
			break;
		case DDP_I_RANGE_UNDEF:
			break;
		}

		//////////////////////////////////////////////////////////////////
		// Force from the g_pmu to the DVM

		testPassed &= Measure_G_PMU_with_DVM(rng, slot, I_Rng, 1, &dvm_PFS, Pmu_Range,  current,  voltage, tolerance, useChan2);
		testPassed &= Measure_G_PMU_with_DPC(rng, slot, I_Rng, 2, &pmu_PFS, Pmu_Range,  current,  voltage, tolerance, useChan2);
		testPassed &= Measure_G_PMU_with_DVM(rng, slot, I_Rng, 3, &dvm_NFS, Pmu_Range, -current, -voltage, tolerance, useChan2);
		testPassed &= Measure_G_PMU_with_DPC(rng, slot, I_Rng, 4, &pmu_NFS, Pmu_Range, -current, -voltage, tolerance, useChan2);

		offset      = Measure_DPC_PMU_offset  (rng, slot, I_Rng);

		//////////////////////////////////////////////////////////////////
		// Datalog gain + offset

		if (testPassed) {
			// Calculate the cal. constants
			gain = (dvm_PFS - dvm_NFS)/(pmu_PFS - pmu_NFS);
			dpc->SetPmuMeasureFactor(slot, I_Rng, gain, offset);
			testPassed &= tester->DLog(10000*I_Rng + 5, "PMU MI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
			testPassed &= tester->DLog(10000*I_Rng + 6, "PMU MI Offset", offset, -zeroLim, zeroLim, U_uA, rng, slot, 0);
		}

	} // end for (i < numRanges)

#if 0
	//////////////////////////////////////////////////////////////////
	I_Rng = DDP_I_RANGE_100UA;
	rng   = "100uA Range";
	Set_Meter_Config_DDP(I_Rng);
	Ovi_Range = OVI_RANGE_50UA;
	Pmu_Range = 50e-6;
	current = 50e-6;
	voltage = 3.2;

	//////////////////////////////////////////////////////////////////
	// 100uA Force PFS from the g_pmu to the DVM
    sba->ConnectDVMCurrent(g_sbaSlot);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN2);

	g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->force(slot, g_PMU_CHAN2, voltage, 16.0, current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	g_pmu->gate_on(slot, g_PMU_CHAN2);
	ddp->WaitmSec(100);									// Wait to settle

	g_dcv_meter->make_meter_measurement(dvm_PFS);
    testPassed &= tester->DLog(10000*I_Rng + 1, "DVM MI Pos", dvm_PFS,  PMU_I_100UA_LO,   PMU_I_100UA_HI,  U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	g_pmu->gate_off(slot, g_PMU_CHAN2);
	ddp->WaitmSec(2);
    sba->DisconnectDVM();

	//////////////////////////////////////////////////////////////////
	// 100uA Force PFS from the g_pmu to the DPC PMU

	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);	// Connect PMU only
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(10);
	ddp->PMUSetMeasureI(OUTPUTS, I_Rng, 0.0);			// Set Appropriate Current Range, 0 Volt
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	g_pmu->gate_on(slot, g_PMU_CHAN2);
	ddp->WaitmSec(100);									// Wait to settle

	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);		// Use UnCalibrated Measurement
		ddp->WaituSec(10);
		measured_current_ave += measured_current[0];
	}
	pmu_PFS = -measured_current_ave/(double)NUM_AVERAGE;
    testPassed &= tester->DLog(10000*I_Rng + 2, "PMU MI Pos", pmu_PFS,  PMU_I_100UA_LO,   PMU_I_100UA_HI,  U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	g_pmu->gate_off(slot, g_PMU_CHAN2);
	ddp->WaitmSec(2);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->WaitmSec(10);

	//////////////////////////////////////////////////////////////////
	// -100uA Force NFS from the g_pmu to the DVM
    sba->ConnectDVMCurrent(g_sbaSlot);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN2);

	g_pmu->force(slot, g_PMU_CHAN1, -voltage, 16.0, -current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->force(slot, g_PMU_CHAN2, -voltage, 16.0, -current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	g_pmu->gate_on(slot, g_PMU_CHAN2);
	ddp->WaitmSec(100);									// Wait to settle

	g_dcv_meter->make_meter_measurement(dvm_NFS);
    testPassed &= tester->DLog(10000*I_Rng + 3, "DVM MI Neg", dvm_NFS, -PMU_I_100UA_HI,  -PMU_I_100UA_LO,  U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	g_pmu->gate_off(slot, g_PMU_CHAN2);
	ddp->WaitmSec(2);
    sba->DisconnectDVM();

	//////////////////////////////////////////////////////////////////
	// -100uA Force NFS from the g_pmu to the DPC PMU
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(10);
	ddp->PMUSetMeasureI(OUTPUTS, I_Rng, 0.0);			// Set Appropriate Current Range, 0 Volt
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	g_pmu->gate_on(slot, g_PMU_CHAN2);
	ddp->WaitmSec(100);									// Wait to settle

	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);		// Use UnCalibrated Measurement
		ddp->WaituSec(10);
		measured_current_ave += measured_current[0];
	}
	pmu_NFS = -measured_current_ave/(double)NUM_AVERAGE;
    testPassed &= tester->DLog(10000*I_Rng + 4, "PMU MI Neg", pmu_NFS, -PMU_I_100UA_HI,  -PMU_I_100UA_LO,  U_A, rng, slot, 0);

	g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, 0.0, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->force(slot, g_PMU_CHAN2, voltage, 16.0, 0.0, Pmu_Range, DcvPmu::ForceCurrent);
	ddp->WaitmSec(2);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	g_pmu->gate_off(slot, g_PMU_CHAN2);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->WaitmSec(10);

	//////////////////////////////////////////////////////////////////
	// 100uA Offset

	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// Disconnect PMU
	ddp->WaitmSec(10);											// Wait to settle
	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);
		ddp->WaituSec (10);
		measured_current_ave += measured_current[0];
	}
	double measured_offset = measured_current_ave/(double)NUM_AVERAGE;

	//////////////////////////////////////////////////////////////////
	// 100uA gain + offset

    if (testPassed) {
		// Calculate the cal. constants
		gain   = (dvm_PFS - dvm_NFS)/(pmu_PFS - pmu_NFS);
		offset = -measured_offset;
		dpc->SetPmuMeasureFactor(slot, I_Rng, gain, offset);
        testPassed &= tester->DLog(10000*I_Rng + 5, "PMU MI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
        testPassed &= tester->DLog(10000*I_Rng + 6, "PMU MI Offset", offset, -0.00025,  0.00025, U_uA, rng, slot, 0);
	}

	// Channel 2 is not used on the other ranges
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN2);

	//////////////////////////////////////////////////////////////////
	I_Rng = DDP_I_RANGE_1MA;
	rng   = "1mA Range";
	Set_Meter_Config_DDP(I_Rng);
	Ovi_Range = OVI_RANGE_5MA;
	Pmu_Range = 2e-3;
	current = 1.0e-3;
	voltage = 3.2;

	//////////////////////////////////////////////////////////////////
	// 1mA Force PFS from the g_pmu to the DVM
    sba->ConnectDVMCurrent(g_sbaSlot);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);

	g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	g_dcv_meter->make_meter_measurement(dvm_PFS);
    testPassed &= tester->DLog(10000*I_Rng + 1, "DVM MI Pos", dvm_PFS,  PMU_I_1MA_LO,     PMU_I_1MA_HI,    U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->WaitmSec(2);
    sba->DisconnectDVM();

	//////////////////////////////////////////////////////////////////
	// 1mA Force PFS from the g_pmu to the DPC PMU

	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);	// Connect PMU only
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(10);
	ddp->PMUSetMeasureI(OUTPUTS, I_Rng, 0.0);			// Set Appropriate Current Range, 0 Volt
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);		// Use UnCalibrated Measurement
		ddp->WaituSec(10);
		measured_current_ave += measured_current[0];
	}
	pmu_PFS = -measured_current_ave/(double)NUM_AVERAGE;
    testPassed &= tester->DLog(10000*I_Rng + 2, "PMU MI Pos", pmu_PFS,  PMU_I_1MA_LO,     PMU_I_1MA_HI,    U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->WaitmSec(2);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->WaitmSec(10);

	//////////////////////////////////////////////////////////////////
	// -1mA Force NFS from the g_pmu to the DVM
    sba->ConnectDVMCurrent(g_sbaSlot);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);

	g_pmu->force(slot, g_PMU_CHAN1, -voltage, 16.0, -current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	g_dcv_meter->make_meter_measurement(dvm_NFS);
    testPassed &= tester->DLog(10000*I_Rng + 3, "DVM MI Neg", dvm_NFS, -PMU_I_1MA_HI,    -PMU_I_1MA_LO,    U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->WaitmSec(2);
    sba->DisconnectDVM();

	//////////////////////////////////////////////////////////////////
	// -1mA Force NFS from the g_pmu to the DPC PMU
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(10);
	ddp->PMUSetMeasureI(OUTPUTS, I_Rng, 0.0);			// Set Appropriate Current Range, 0 Volt
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);		// Use UnCalibrated Measurement
		ddp->WaituSec(10);
		measured_current_ave += measured_current[0];
	}
	pmu_NFS = -measured_current_ave/(double)NUM_AVERAGE;
    testPassed &= tester->DLog(10000*I_Rng + 4, "PMU MI Neg", pmu_NFS, -PMU_I_1MA_HI,    -PMU_I_1MA_LO,    U_A, rng, slot, 0);

	g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, 0.0, Pmu_Range, DcvPmu::ForceCurrent);
	ddp->WaitmSec(2);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->WaitmSec(10);

	//////////////////////////////////////////////////////////////////
	// 1mA Offset

	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// Disconnect PMU
	ddp->WaitmSec(10);											// Wait to settle
	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);
		ddp->WaituSec (10);
		measured_current_ave += measured_current[0];
	}
	measured_offset = measured_current_ave/(double)NUM_AVERAGE;
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);	// Reconnect PMU
	ddp->WaitmSec (10);

	//////////////////////////////////////////////////////////////////
	// 1mA gain + offset

    if (testPassed) {
		// Calculate the cal. constants
		gain   = (dvm_PFS - dvm_NFS)/(pmu_PFS - pmu_NFS);
		offset = -measured_offset;
		dpc->SetPmuMeasureFactor(slot, I_Rng, gain, offset);
        testPassed &= tester->DLog(10000*I_Rng + 5, "PMU MI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
        testPassed &= tester->DLog(10000*I_Rng + 6, "PMU MI Offset", offset, -0.0025,  0.0025, U_uA, rng, slot, 0);
	}

	//////////////////////////////////////////////////////////////////
	I_Rng = DDP_I_RANGE_40MA;
	rng   = "40mA Range";
	Set_Meter_Config_DDP(I_Rng);
	Ovi_Range = OVI_RANGE_50MA;
	Pmu_Range = 50e-3;
	current = 40.0e-3;
	voltage = 3.2;

	//////////////////////////////////////////////////////////////////
	// 40mA Force PFS from the g_pmu to the DVM
    sba->ConnectDVMCurrent(g_sbaSlot);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);

	g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	g_dcv_meter->make_meter_measurement(dvm_PFS);
    testPassed &= tester->DLog(10000*I_Rng + 1, "DVM MI Pos", dvm_PFS,  PMU_I_40MA_LO,    PMU_I_40MA_HI,   U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->WaitmSec(2);
    sba->DisconnectDVM();

	//////////////////////////////////////////////////////////////////
	// 40mA Force PFS from the g_pmu to the DPC PMU

	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);	// Connect PMU only
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(10);
	ddp->PMUSetMeasureI(OUTPUTS, I_Rng, 0.0);			// Set Appropriate Current Range, 0 Volt
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);		// Use UnCalibrated Measurement
		ddp->WaituSec(10);
		measured_current_ave += measured_current[0];
	}
	pmu_PFS = -measured_current_ave/(double)NUM_AVERAGE;
    testPassed &= tester->DLog(10000*I_Rng + 2, "PMU MI Pos", pmu_PFS,  PMU_I_40MA_LO,    PMU_I_40MA_HI,   U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->WaitmSec(2);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->WaitmSec(10);

	//////////////////////////////////////////////////////////////////
	// -40mA Force NFS from the g_pmu to the DVM
    sba->ConnectDVMCurrent(g_sbaSlot);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);

	g_pmu->force(slot, g_PMU_CHAN1, -voltage, 16.0, -current, Pmu_Range, DcvPmu::ForceCurrent);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	g_dcv_meter->make_meter_measurement(dvm_NFS);
    testPassed &= tester->DLog(10000*I_Rng + 3, "DVM MI Neg", dvm_NFS, -PMU_I_40MA_HI,   -PMU_I_40MA_LO,   U_A, rng, slot, 0);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->WaitmSec(2);
    sba->DisconnectDVM();

	//////////////////////////////////////////////////////////////////
	// -40mA Force NFS from the g_pmu to the DPC PMU
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(10);
	ddp->PMUSetMeasureI(OUTPUTS, I_Rng, 0.0);			// Set Appropriate Current Range, 0 Volt
	g_pmu->gate_on(slot, g_PMU_CHAN1);
	ddp->WaitmSec(100);									// Wait to settle

	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);		// Use UnCalibrated Measurement
		ddp->WaituSec(10);
		measured_current_ave += measured_current[0];
	}
	pmu_NFS = -measured_current_ave/(double)NUM_AVERAGE;
    testPassed &= tester->DLog(10000*I_Rng + 4, "PMU MI Neg", pmu_NFS, -PMU_I_40MA_HI,   -PMU_I_40MA_LO,   U_A, rng, slot, 0);

	g_pmu->force(slot, g_PMU_CHAN1, voltage, 16.0, 0.0, Pmu_Range, DcvPmu::ForceCurrent);
	ddp->WaitmSec(2);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->WaitmSec(10);

	//////////////////////////////////////////////////////////////////
	// 40mA Offset

	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// Disconnect PMU
	ddp->WaitmSec(10);											// Wait to settle
	measured_current_ave = 0.0;
	for (j=0;j<NUM_AVERAGE;j++) {
		ddp->PMUMeasure ("1", measured_current, FALSE);
		ddp->WaituSec (10);
		measured_current_ave += measured_current[0];
	}
	measured_offset = measured_current_ave/(double)NUM_AVERAGE;
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);	// Reconnect PMU
	ddp->WaitmSec (10);

	//////////////////////////////////////////////////////////////////
	// 40mA gain + offset

    if (testPassed) {
		// Calculate the cal. constants
		gain   = (dvm_PFS - dvm_NFS)/(pmu_PFS - pmu_NFS);
		offset = -measured_offset;
		dpc->SetPmuMeasureFactor(slot, I_Rng, gain, offset);
        testPassed &= tester->DLog(10000*I_Rng + 5, "PMU MI Gain",   gain, PMU_I_GAIN_LO, PMU_I_GAIN_HI, U_NULL, rng, slot, 0);
        testPassed &= tester->DLog(10000*I_Rng + 6, "PMU MI Offset", offset, -0.075,  0.075, U_uA, rng, slot, 0);
	}

	//////////////////////////////////////////////////////////////////
#endif /* 0 */

	// Clean Up
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
	g_pmu->open_local_ground_sense(slot);
	ddp->ClearRelays();
	ddp->WaitmSec(10);

	return testPassed;
}

BOOL PMUReadCurrentCM ( int slot)
{
 char				ChanNumStr[2] = "1";
 short				i,j;
 BOOL				testPassed = TRUE;
 double				voltage = 0.0;
 double				PMUmeasI[1], calPointHigh, calPointLow, measured_current_ave;
 double				CM_Gain_Factor_10uA, CM_Gain_Factor_100uA, CM_Gain_Factor_1mA, CM_Gain_Factor_40mA;
 DDP_PMU_I_RANGE	I_Rng;
 int                channel = 0;

    tester->DLogTestTitle("dpc_cal: PMU_MeasI_CM");

    sba->DisconnectDVM();
//	sba->SetBusRelays (g_sbaSlot, BUS_RELAYS_OFF);

	ddp->Reset();
	StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot);
	CCV_STATE cal_state;
	cal_state = dpcBoard.GetCalibrated ();
	dpcBoard.SetCalibrated(CCV_PASSED);						// Apply Measure Cal. Factors

	ddp->ClearRelays();
	for (j = 0;j < 4;j++) {
		I_Rng = (DDP_PMU_I_RANGE)j;
		voltage = -1.0;
		ddp->PMUSetMeasureI (ChanNumStr, I_Rng, voltage);
		ddp->WaitmSec (100);
		measured_current_ave = 0.0;
		for (i = 0; i < NUM_AVERAGE; i++) {
			ddp->PMUMeasure (ChanNumStr, PMUmeasI, TRUE, FALSE);	// Use Precalibrated Measurement, assume zero CM factors
			ddp->WaituSec (10);
			measured_current_ave += PMUmeasI[0];
		}
		measured_current_ave = measured_current_ave/(double)NUM_AVERAGE;
		calPointLow = measured_current_ave;

		voltage = 6.0;
		ddp->PMUSetMeasureI (ChanNumStr, I_Rng, voltage);
		ddp->WaitmSec (100);
		measured_current_ave = 0.0;
		for (i = 0; i < NUM_AVERAGE; i++) {
			ddp->PMUMeasure (ChanNumStr, PMUmeasI, TRUE, FALSE);	// Use Precalibrated Measurement, assume zero CM factors
			ddp->WaituSec (10);
			measured_current_ave += PMUmeasI[0];
		}
		measured_current_ave = measured_current_ave/(double)NUM_AVERAGE;
		calPointHigh = measured_current_ave;
		switch (j) {
		case 0:
			CM_Gain_Factor_10uA = (calPointHigh - calPointLow)/7.0;
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain HIGH", calPointHigh, -PMU_I_HIGH_10UA, PMU_I_HIGH_10UA, U_A, "10 uA range", slot, channel);
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain LOW", calPointLow, -PMU_I_HIGH_10UA, PMU_I_HIGH_10UA, U_A, "10 uA range", slot, channel);
			break;
		case 1:
			CM_Gain_Factor_100uA = (calPointHigh - calPointLow)/7.0;
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain HIGH", calPointHigh, -PMU_I_HIGH_100UA, PMU_I_HIGH_100UA, U_A, "100 uA range", slot, channel);
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain LOW", calPointLow, -PMU_I_HIGH_100UA, PMU_I_HIGH_100UA, U_A, "100 uA range", slot, channel);
			break;
		case 2:
			CM_Gain_Factor_1mA = (calPointHigh - calPointLow)/7.0;
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain HIGH", calPointHigh, -PMU_I_HIGH_1MA, PMU_I_HIGH_1MA, U_A, "1 mA range", slot, channel);
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain LOW", calPointLow, -PMU_I_HIGH_1MA, PMU_I_HIGH_1MA, U_A, "1 mA range", slot, channel);
			break;
		case 3:
			CM_Gain_Factor_40mA = (calPointHigh - calPointLow)/7.0;
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain HIGH", calPointHigh, -PMU_I_HIGH_40MA, PMU_I_HIGH_40MA, U_A, "40 mA range", slot, channel);
            testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain LOW", calPointLow, -PMU_I_HIGH_40MA, PMU_I_HIGH_40MA, U_A, "40 mA range", slot, channel);
			break;
		default:
			break;
		}
	}
	ddp->ClearRelays();
	ddp->WaitmSec(10);
    // Check Results
    testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain", CM_Gain_Factor_10uA, PMU_I_GAIN_CMLOW_10UA, PMU_I_GAIN_CMHIGH_10UA, U_A, "10 uA range", slot, channel);
    testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain", CM_Gain_Factor_100uA, PMU_I_GAIN_CMLOW_100UA, PMU_I_GAIN_CMHIGH_100UA, U_A, "100 uA range", slot, channel);
    testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain", CM_Gain_Factor_1mA, PMU_I_GAIN_CMLOW_1MA, PMU_I_GAIN_CMHIGH_1MA, U_A, "1 mA range", slot, channel);
    testPassed &= tester->DLog(DPCCAL_AUTONUM, "PMU MI CM Gain", CM_Gain_Factor_40mA, PMU_I_GAIN_CMLOW_40MA, PMU_I_GAIN_CMHIGH_40MA, U_A, "40 mA range", slot, channel);
    if (testPassed) {
		// Store the cal. constants
		dpc->SetPmuMeasureCMFactor(slot, DDP_I_RANGE_10UA, CM_Gain_Factor_10uA, 0.0);
		dpc->SetPmuMeasureCMFactor(slot, DDP_I_RANGE_100UA, CM_Gain_Factor_100uA, 0.0);
		dpc->SetPmuMeasureCMFactor(slot, DDP_I_RANGE_1MA, CM_Gain_Factor_1mA, 0.0);
		dpc->SetPmuMeasureCMFactor(slot, DDP_I_RANGE_40MA, CM_Gain_Factor_40mA, 0.0);
		dpc->SetPmuMeasureCMFactor(slot, DDP_I_RANGE_UNDEF, 0.0, 0.0);
	}
	dpcBoard.SetCalibrated(CCV_NOT_RUN);

	return testPassed;
}

BOOL PinVoltage ( int slot)
{
 BOOL		testPassed = TRUE;
 BOOL		pinPassed = TRUE;
 char		Mode = 0;
 int		Pin_Num = 0;
 int        testid_offset = 0, testid_offset1, testid_offset2, testid_offset3, testid_offset4;
 double		gain, offset;
 double		result_hP[16],result_hN[16];
 double		result_lP[16],result_lN[16];

    tester->DLogTestTitle("dpc_cal: Pin_V");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT g_PMU_CHAN1 = pmu_info->first_channel_num;

    sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	//ovi->SetRelays (g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
	ddp->ClearRelays();

	//SPR 128457 Replaced average of 10 DVM measurements with one, high resolution measurement
    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.001);
    ddp->WaitmSec(10);
    sba->ConnectDVMVoltage(g_sbaSlot);
//	sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_V);
	ddp->WaitmSec(10);

    Mode = 0;            // VIH Positive Full Scale
	pinPassed = TRUE;
    Set_PinVIn(Mode);				// Set Driver Parameters
    ++testid_offset;

    for (Pin_Num = 0; Pin_Num < NUM_PINS_PER_BOARD; Pin_Num ++) {
        Set_P_Driver_Connect(Pin_Num);	// Connect one pin at a time
        ddp->WaitmSec(10);

		g_dcv_meter->make_meter_measurement(result_hP[Pin_Num]);

        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin VIH APFS", result_hP[Pin_Num], PIN_VOLT_POS_VER_LOW, PIN_VOLT_POS_VER_HI, U_V, NULL, slot, Pin_Num+1);
    }
	testPassed &= pinPassed;

    Mode = 1;  // VIH Negative Full Scale
	pinPassed = TRUE;
    Set_PinVIn(Mode);
    ++testid_offset;
    for (Pin_Num = 0; Pin_Num < NUM_PINS_PER_BOARD; Pin_Num ++) {
        Set_P_Driver_Connect(Pin_Num);    // Set for APFS LOW
        ddp->WaitmSec(10);

		g_dcv_meter->make_meter_measurement(result_hN[Pin_Num]);

        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin VIH ANFS", result_hN[Pin_Num], PIN_HI_VOLT_NEG_VER_HI, PIN_HI_VOLT_NEG_VER_LOW, U_V, NULL, slot, Pin_Num+1);
    }
	testPassed &= pinPassed;

    Mode = 2;   // VIL Positive Full Scale
	pinPassed = TRUE;
    Set_PinVIn(Mode);
    ++testid_offset;
    for (Pin_Num = 0; Pin_Num < NUM_PINS_PER_BOARD; Pin_Num ++) {
        Set_P_Driver_Connect(Pin_Num);    // Set for ANFS
        ddp->WaitmSec(10);

		g_dcv_meter->make_meter_measurement(result_lP[Pin_Num]);

        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin VIL APFS", result_lP[Pin_Num], PIN_VOLT_POS_VER_LOW, PIN_VOLT_POS_VER_HI, U_V, NULL, slot, Pin_Num+1);
    }
	testPassed &= pinPassed;

    Mode = 3;  // VIL Negative Full Scale
	pinPassed = TRUE;
    Set_PinVIn(Mode);
    ++testid_offset;
    for (Pin_Num = 0; Pin_Num < 16; Pin_Num ++) {
        Set_P_Driver_Connect(Pin_Num);    // Set for ANFS
        ddp->WaitmSec(10);

		g_dcv_meter->make_meter_measurement(result_lN[Pin_Num]);

        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin VIL ANFS", result_lN[Pin_Num], PIN_LO_VOLT_NEG_VER_HI, PIN_LO_VOLT_NEG_VER_LOW, U_V, NULL, slot, Pin_Num+1);
    }
	testPassed &= pinPassed;

    // The result check
    testid_offset1 = ++testid_offset;
    testid_offset2 = ++testid_offset;
    testid_offset3 = ++testid_offset;
    testid_offset4 = ++testid_offset;
    if (testPassed) {
 		for (Pin_Num = 0;Pin_Num < NUM_PINS_PER_BOARD;Pin_Num++) {    // DDP_VIH and DDP_VIL
			gain = ((APFS - PIN_VOLT_ANFS_HI)/(result_hP[Pin_Num]-result_hN[Pin_Num]));
			offset = -(result_hP[Pin_Num] - ((result_hN[Pin_Num] - result_hP[Pin_Num])* APFS)/(PIN_VOLT_ANFS_HI - APFS));
			if (0.0 == ANFS)
				offset = -result_hN[Pin_Num];
			dpc->SetReferenceFactor(slot, Pin_Num, DDP_VIH, gain, offset);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "Pin VIH gain", gain, 0.8, 1.2, U_NULL, NULL, slot, Pin_Num+1);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "Pin VIH offset", offset, -0.3, 0.3, U_V, NULL, slot, Pin_Num+1);

			gain = ((APFS - PIN_VOLT_ANFS_LOW)/(result_lP[Pin_Num]-result_lN[Pin_Num]));
			offset = -(result_lP[Pin_Num] - ((result_lN[Pin_Num] - result_lP[Pin_Num])*APFS)/(PIN_VOLT_ANFS_HI - APFS));
			if (0.0 == ANFS)
				offset = -result_lN[Pin_Num];
			dpc->SetReferenceFactor(slot, Pin_Num, DDP_VIL, gain, offset);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset3, "Pin VIL gain", gain, 0.8, 1.2, U_NULL, NULL, slot, Pin_Num+1);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset4, "Pin VIL offset", offset, -0.3, 0.3, U_V, NULL, slot, Pin_Num+1);
		}
	}
	testPassed &= pinPassed;
    sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);

	return testPassed;
}

// Calibrate the Comparators
BOOL PinCompareVoltage ( int slot)
{
 char		Mode = 0;
 short		Pin_Num = 0;
 short		CompReadH = 0;
 short		CompReadL = 0;
 short		CompRead = 0;
 short		i,tResult = 0;
 BOOL		pinPassed = TRUE;
 BOOL		testPassed = TRUE;
 double		InValue = 0.0;
 double		gain, offset;
 double 	result_hP[16],result_hN[16];
 double 	result_lP[16],result_lN[16];
 int        channel = 0;
 int        testid_offset = 0, testid_offset1, testid_offset2, testid_offset3, testid_offset4;

    tester->DLogTestTitle("dpc_cal: Pin_V_Compare");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT g_PMU_CHAN1 = pmu_info->first_channel_num;

    sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	ddp->ClearRelays();
    Set_P_Compare_Connect( ALLRELAYS );    // Connect Driver, BUS and CAL BUS High/Low for ALL channels
	ddp->SetRef (INPUTS, DDP_VIL, 0.0);
	ddp->SetRef (INPUTS, DDP_VIH, COMP_VOLT_APFS);
	//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN1);
	//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, CAPFS, 0.001, -0.001, OVI_RANGE_5MA );
	g_pmu->force(slot, g_PMU_CHAN1, CAPFS, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
	//ovi->GateOn(g_firstOviBoard, DPCDC_OVI_PIN_1);
	g_pmu->gate_on(slot, g_PMU_CHAN1);
    ddp->WaitmSec(50);

    Mode = 0;
    Set_CVOut (Mode);			// Set DDP_VOH and DDP_VOL
    ddp->WaitmSec (10);
    CompReadH = GETREG(dpc,slot,DPC_PE_COMPARATOR_HI);
	CompReadL = GETREG(dpc,slot,DPC_PE_COMPARATOR_LO);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
    ddp->WaitmSec(5);
	ddp->ClearRelays();
	// Check for Valid Response - must be all bits low
    testPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * (++testid_offset), "Initial CompReadHIGH", CompReadH, 0x0000, 0x0000, U_HEX16, NULL, slot, channel);
    testPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * (++testid_offset), "Initial CompReadLOW ", CompReadL, 0x0000, 0x0000, U_HEX16, NULL, slot, channel);
    if ( !testPassed) {
		//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
		g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
		ddp->ClearRelays();
        sba->DisconnectDVM();
//		sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
        return FALSE;
	}
	// Now Find the Thresholds, Positive FS High
	pinPassed = TRUE;
    testid_offset1 =  ++testid_offset;
    testid_offset2 =  ++testid_offset;
    for (Pin_Num = 0; Pin_Num < NUM_PINS_PER_BOARD; Pin_Num ++) {
		Set_P_Compare_Connect( Pin_Num+1 );    // Connect Driver, BUS and CAL BUS High/Low for ALL channels
        InValue = CAPFS;
	    while (true) {
			//ovi->SetVoltage (g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue += (double)0.005), 0.001, -0.001, OVI_RANGE_5MA);
			InValue += (double)0.005;
			g_pmu->force(slot, g_PMU_CHAN1, InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
			g_pmu->gate_on(slot, g_PMU_CHAN1);
			ddp->WaitmSec(10);
			CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_HI);
			if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num) {
				tResult = 0;
				//ovi->SetVoltage (g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue += (double)0.005), 0.001, -0.001, OVI_RANGE_5MA);
				InValue += (double)0.005;
				g_pmu->force(slot, g_PMU_CHAN1, InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
				for (i = 0;i < 50;i ++) {
					CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_HI);
					if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num)
						tResult ++;
				}
				if (tResult > 45) {
	                result_hP[Pin_Num] = InValue;
                    pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "CMP Threshold Positive FS High - Found", InValue, 6.75, 7.5, U_V, NULL, slot, Pin_Num+1);
			        break;
				}
            }
			g_pmu->gate_off(slot, g_PMU_CHAN1);
			ddp->WaitmSec(5);
            
            if (InValue > COMP_VOLT_POS_VER_HI) {
                pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "CMP Threshold Positive FS High - Not Found", 0, 1, 1, U_BOOL, NULL, slot, Pin_Num+1);
				//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
				ddp->ClearRelays();
                sba->DisconnectDVM();
//				sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
                break;
            }
        } // while
		if (!pinPassed) {
			break;
		}
	}
	testPassed &= pinPassed;
	//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, CANFS, 0.001, -0.001, OVI_RANGE_5MA );
	g_pmu->force(slot, g_PMU_CHAN1, CANFS, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
	ddp->WaitmSec(10);
    
    Mode = 1;
	pinPassed = TRUE;
    Set_CVOut (Mode);
    ddp->WaitmSec (10);
    testid_offset1 =  ++testid_offset;
    testid_offset2 =  ++testid_offset;
	// Now Find the Thresholds, Negative FS High
    for (Pin_Num = 0; Pin_Num < NUM_PINS_PER_BOARD; Pin_Num ++) {
		Set_P_Compare_Connect( Pin_Num+1 );    // Connect Driver, BUS and CAL BUS High/Low for ALL channels
        InValue = CANFS;
	    while (true) {
			//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue += (double)0.005), 0.001, -0.001, OVI_RANGE_5MA );
			InValue += (double)0.005;
			g_pmu->force(slot, g_PMU_CHAN1, InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
			g_pmu->gate_on(slot, g_PMU_CHAN1);
			ddp->WaitmSec(10);
            CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_HI);
            if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num) {
				tResult = 0;
				//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue += (double)0.005), 0.001, -0.001, OVI_RANGE_5MA );
				InValue += (double)0.005;
				g_pmu->force(slot, g_PMU_CHAN1, InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
				for (i = 0;i < 50;i ++) {
					CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_HI);
					if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num)
						tResult ++;
				}
				if (tResult > 45) {
					result_hN[Pin_Num] = InValue;
                    pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "CMP Threshold Negative FS High - Found", InValue, COMP_VOLT_NEG_VER_HI, COMP_VOLT_NEG_VER_LOW, U_V, NULL, slot, Pin_Num+1);
					break;
				}
            }
			g_pmu->gate_off(slot, g_PMU_CHAN1);
			ddp->WaitmSec(5);
            if (InValue > COMP_VOLT_NEG_VER_LOW) {
                pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "CMP Threshold Negative FS High - Not Found", 0, 1, 1, U_BOOL, NULL, slot, Pin_Num+1);
				//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
				ddp->ClearRelays();
                sba->DisconnectDVM();
//				sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
                break;
            }
        }
		if (!pinPassed) {
			break;
		}
	}
	testPassed &= pinPassed;
	//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, CAPFS+0.5, 0.001, -0.001, OVI_RANGE_5MA );
	g_pmu->force(slot, g_PMU_CHAN1, CAPFS+0.5, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
	ddp->WaitmSec (10);

    Mode = 2;
	pinPassed = TRUE;
    Set_CVOut (Mode);    // Vol at PFS, Voh at 0.0
    ddp->WaitmSec (10);
    testid_offset1 =  ++testid_offset;
    testid_offset2 =  ++testid_offset;
	// Now Find the Thresholds, Positive FS Low, CMP LOW
    for (Pin_Num = 0; Pin_Num < NUM_PINS_PER_BOARD; Pin_Num ++) {
		Set_P_Compare_Connect( Pin_Num+1 );    // Connect Driver, BUS and CAL BUS High/Low for ALL channels
        InValue = CAPFS+0.5;
	    while (true) {
			//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue -= (double)0.005), 0.001, -0.001, OVI_RANGE_5MA );
			InValue -= (double)0.005;
			g_pmu->force(slot, g_PMU_CHAN1,	InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
			g_pmu->gate_on(slot, g_PMU_CHAN1);
			ddp->WaitmSec(10);
            CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_LO);
            if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num) {
				tResult = 0;
				//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue -= (double)0.005), 0.001, -0.001, OVI_RANGE_5MA );
				InValue -= (double)0.005;
				g_pmu->force(slot, g_PMU_CHAN1, InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
				for (i = 0;i < 50;i ++) {
					CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_LO);
					if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num)
						tResult ++;
				}
				if (tResult > 45) {
	                result_lP[Pin_Num] = InValue;
                    pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "CMP Threshold Positive FS Low - Found", InValue, 6.75, 7.25, U_V, NULL, slot, Pin_Num+1);
			        break;
				}
            }
			g_pmu->gate_off(slot, g_PMU_CHAN1);
			ddp->WaitmSec(5);
            if (InValue < CMP_THRESHOLD_PFS_LO) {
                pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "CMP Threshold Positive FS Low - Not Found", 0, 1, 1, U_BOOL, NULL, slot, Pin_Num+1);
				//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
				ddp->ClearRelays();
                sba->DisconnectDVM();
//				sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
                break;
            }
        }
		if (!pinPassed) {
			break;
		}
	}
	testPassed &= pinPassed;
	//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, (CANFS+0.5), 0.001, -0.001, OVI_RANGE_5MA );
	g_pmu->force(slot, g_PMU_CHAN1, (CANFS+0.5), 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
	ddp->WaitmSec (10);

    Mode = 3;
	pinPassed = TRUE;
    Set_CVOut (Mode);
    ddp->WaitmSec (10);
    testid_offset1 =  ++testid_offset;
    testid_offset2 =  ++testid_offset;
	// Now Find the Thresholds, Negative FS Low, CMP LOW
    for (Pin_Num = 0; Pin_Num < NUM_PINS_PER_BOARD; Pin_Num ++) {
		Set_P_Compare_Connect( Pin_Num+1 );    // Connect Driver, BUS and CAL BUS High/Low for ALL channels
        InValue = CANFS+0.5;
	    while (true) {
			//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue -= (double)0.005), 0.001, -0.001, OVI_RANGE_5MA );
			InValue -= (double)0.005;
			g_pmu->force(slot, g_PMU_CHAN1, InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
			g_pmu->gate_on(slot, g_PMU_CHAN1);
			ddp->WaitmSec(10);
            CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_LO);
            if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num) {
				tResult = 0;
				//ovi->SetVoltage  ( g_firstOviBoard, DPCDC_OVI_PIN_1, (InValue -= (double)0.005), 0.001, -0.001, OVI_RANGE_5MA );
				InValue -= (double)0.005;
				g_pmu->force(slot, g_PMU_CHAN1, InValue, 16.0, 1e-3, 5e-3, DcvPmu::ForceVoltage);
				for (i = 0;i < 50;i ++) {
					CompRead = GETREG(dpc,slot,DPC_PE_COMPARATOR_LO);
					if ((CompRead & (1<<Pin_Num)) == 1<<Pin_Num)
						tResult ++;
				}
				if (tResult > 45) {
	                result_lN[Pin_Num] = InValue;
                    pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "CMP Threshold Negative FS Low - Found", InValue, COMP_VOLT_NEG_VER_HI, COMP_VOLT_NEG_VER_LOW, U_V, NULL, slot, Pin_Num+1);
			        break;
				}
            }
			g_pmu->gate_off(slot, g_PMU_CHAN1);
			ddp->WaitmSec(5);
            if (InValue < -2.25) {
                pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "CMP Threshold Negative FS Low - Not Found", 0, 1, 1, U_BOOL, NULL, slot, Pin_Num+1);
				//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
				g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
				ddp->ClearRelays();
                sba->DisconnectDVM();
//				sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
                break;
            }
        }
		if (!pinPassed) {
			break;
		}
	}
	//ovi->GateOff(g_firstOviBoard, DPCDC_OVI_PIN_1);
	g_pmu->gate_off(slot, g_PMU_CHAN1);
	//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
	ddp->ClearRelays();
    sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
    ddp->WaitmSec(10);
        
    testid_offset1 =  ++testid_offset;
    testid_offset2 =  ++testid_offset;
    testid_offset3 =  ++testid_offset;
    testid_offset4 =  ++testid_offset;
	testPassed &= pinPassed;
	if (testPassed) {
 		for (Pin_Num = 0;Pin_Num < NUM_PINS_PER_BOARD;Pin_Num++) {    // DDP_VOH and DDP_VOL
	        gain = ((COMP_VOLT_APFS - COMP_VOLT_ANFS)/(result_hP[Pin_Num]-result_hN[Pin_Num]));
			offset = -(result_hN[Pin_Num] * COMP_VOLT_APFS - result_hP[Pin_Num] * COMP_VOLT_ANFS) / (COMP_VOLT_APFS - COMP_VOLT_ANFS);
			dpc->SetReferenceFactor(slot, Pin_Num, DDP_VOH, gain, offset);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "Pin VOH gain", gain, 0.9, 1.1, U_NULL, NULL, slot, Pin_Num+1);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "Pin VOH offset", offset, -0.2, 0.2, U_V, NULL, slot, Pin_Num+1);

			gain = ((COMP_VOLT_APFS - COMP_VOLT_ANFS)/(result_lP[Pin_Num]-result_lN[Pin_Num]));
			offset = -(result_lN[Pin_Num] * COMP_VOLT_APFS - result_lP[Pin_Num] * COMP_VOLT_ANFS) / (COMP_VOLT_APFS - COMP_VOLT_ANFS);
			dpc->SetReferenceFactor(slot, Pin_Num, DDP_VOL, gain, offset);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset3, "Pin VOL gain", gain, 0.9, 1.1, U_NULL, NULL, slot, Pin_Num+1);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset4, "Pin VOL offset", offset, -0.2, 0.2, U_V, NULL, slot, Pin_Num+1);
		}
	}
	testPassed &= pinPassed;

	return testPassed;
}

BOOL PinVCommutator ( int slot)
{
 char       Mode = 0;
 int		i;
 BOOL		testPassed = TRUE;
 BOOL		pinPassed = TRUE;
 double		gain;
 double		offset;
 double     result_P[16],result_N[16];
 int        testid_offset = 0, testid_offset1, testid_offset2;

    tester->DLogTestTitle("dpc_cal: Pin_V_Commutator");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT g_PMU_CHAN1 = pmu_info->first_channel_num;

	dd_DC_init();
	ddp->ClearRelays();
    sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);

    g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.001);
    ddp->WaitmSec(10);
    sba->ConnectDVMVoltage(g_sbaSlot);
//	sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_V);	// Connect LF to CAL Low, HF to CAL High
    ddp->WaitmSec(50);

    Mode = 0;
	pinPassed = TRUE;
    Set_CVComm( Mode );
    ++testid_offset;

    for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
        Set_P_Driver_Connect(i);
        ddp->WaitmSec(10);

		g_dcv_meter->make_meter_measurement(result_P[i]);

        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin VComm PFS", result_P[i], COMM_VOLT_POS_VER_LOW, COMM_VOLT_POS_VER_HI, U_V, NULL, slot, i+1);
    }
	testPassed &= pinPassed;

    Mode = 1;                            // Set for ANFS
	pinPassed = TRUE;
	ddp->WaitmSec(50);
    Set_CVComm( Mode );
    ++testid_offset;
    for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
        Set_P_Driver_Connect(i);
        ddp->WaitmSec(10);

		g_dcv_meter->make_meter_measurement(result_N[i]);

        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin VComm NFS", result_N[i], COMM_VOLT_NEG_VER_HI, COMP_VOLT_NEG_VER_LOW, U_V, NULL, slot, i+1);
    }
	testPassed &= pinPassed;
	//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN1);
	ddp->ClearRelays();
    sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
    testid_offset1 = ++testid_offset;
    testid_offset2 = ++testid_offset;
    if (testPassed)
    {
		for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
		    gain = ((APFS - PIN_VCOMM_ANFS_LOW)/(result_P[i]-result_N[i]));
			offset = -(result_P[i] - ((result_N[i] - result_P[i]) * APFS) / (PIN_VCOMM_ANFS_LOW - APFS));
			dpc->SetReferenceFactor(slot, i, DDP_VC, gain, offset);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "Pin VComm gain", gain, 0.9, 1.1, U_NULL, NULL, slot, i+1);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "Pin VComm offset", offset, -0.1, 0.1, U_V, NULL, slot, i+1);
		}
	}
	testPassed &= pinPassed;

	return testPassed;
}

BOOL PinILoad ( int slot)
{
 int		i;
 BOOL		testPassed = TRUE;
 BOOL		pinPassed = TRUE;
 double		gain, offset;
 double		result_PH[16],result_NH[16];
 double		result_PL[16],result_NL[16];
 int        testid_offset = 0, testid_offset1, testid_offset2, testid_offset3, testid_offset4;

    tester->DLogTestTitle("dpc_cal: Pin_ILoad");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT g_PMU_CHAN2 = pmu_info->first_channel_num+1;

	dd_DC_init();
	ddp->ClearRelays();
    sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, g_PMU_CHAN2);
	Set_Meter_Config_DDP(DDP_I_RANGE_40MA);
    sba->ConnectDVMCurrent(g_sbaSlot);
    sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_CAL,  SBA_RELAY_OPEN);
    sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
//	sba->SetBusRelays(g_sbaSlot, 0xFEED);
	// Test IOH @ Vc < Vo (1 < 7)
	//ovi->SetVoltage  (g_firstOviBoard, DPCDC_OVI_PIN_1, 7.0, 1.0, -1.0, OVI_RANGE_1A );
	g_pmu->force(slot, g_PMU_CHAN2, 7.0, 16.0, 50e-3, 50e-3, DcvPmu::ForceVoltage);
	ddp->SetRef (OUTPUTS, DDP_IOL, 1e-3);
	ddp->SetRef (OUTPUTS, DDP_IOH, 25e-3);	// Calibrating Ioh
	ddp->SetRef (OUTPUTS, DDP_VC, 1.0);
	ddp->SetUserPinControl (OUTPUTS, DDP_DATA_HIGH);
	ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
	ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
	ddp->WaitmSec(10);
    ++testid_offset;
    for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
        ddp->WaitmSec(10);										// Single Channel Connected
		g_pmu->gate_on(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);

		//SPR 128457 Replaced average of 10 DVM measurements with one, high resolution measurement
		g_dcv_meter->make_meter_measurement(result_PH[i]);

		g_pmu->gate_off(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);
		ddp->WaitmSec(10);
        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin I Load", result_PH[i], 22e-3, 28e-3, U_mA, "PFS HI", slot, i+1);
    }
	testPassed &= pinPassed;
	ddp->SetRef (OUTPUTS, DDP_IOL, 1e-3);
	ddp->SetRef (OUTPUTS, DDP_IOH, 2.5e-3);
	ddp->WaitmSec(10);

	pinPassed = TRUE;
    ++testid_offset;
    for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
        ddp->WaitmSec(10);
		g_pmu->gate_on(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);

		//SPR 128457 Replaced average of 10 DVM measurements with one, high resolution measurement
		g_dcv_meter->make_meter_measurement(result_NH[i]);

		g_pmu->gate_off(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);
		ddp->WaitmSec(10);
        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin I Load", result_NH[i], 0.0, 5e-3, U_mA, "PFS LO", slot, i+1);
    }
	testPassed &= pinPassed;

	// Test IOL @ Vc > Vo (7 > 1)
	pinPassed = TRUE;
	//ovi->SetVoltage  (g_firstOviBoard, DPCDC_OVI_PIN_1, 1.0, 1.0, -1.0, OVI_RANGE_1A );
	g_pmu->force(slot, g_PMU_CHAN2, 1.0, 16.0, 50e-3, 50e-3, DcvPmu::ForceVoltage);
	ddp->SetRef (OUTPUTS, DDP_IOL, 22.5e-3);
	ddp->SetRef (OUTPUTS, DDP_IOH, 1e-3);
	ddp->SetRef (OUTPUTS, DDP_VC, 7.0);
	ddp->WaitmSec(10);
    ++testid_offset;
    for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
        ddp->WaitmSec(10);
		g_pmu->gate_on(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);

		//SPR 128457 Replaced average of 10 DVM measurements with one, high resolution measurement
		g_dcv_meter->make_meter_measurement(result_PL[i]);

		g_pmu->gate_on(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);
		ddp->WaitmSec(10);
        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin I Load", result_PL[i], -26e-3, -18e-3, U_mA, "NFS HI", slot, i+1);
    }
	testPassed &= pinPassed;

	pinPassed = TRUE;
	ddp->SetRef (OUTPUTS, DDP_IOL, 2.5e-3);
	ddp->SetRef (OUTPUTS, DDP_IOH, 1e-3);
	ddp->WaitmSec(10);
    ++testid_offset;
    for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
        ddp->WaitmSec(10);
		g_pmu->gate_on(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);

		//SPR 128457 Replaced average of 10 DVM measurements with one, high resolution measurement
		g_dcv_meter->make_meter_measurement(result_NL[i]);

		g_pmu->gate_off(slot, g_PMU_CHAN2);
		ddp->WaitmSec(5);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_ABUS1_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, i+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);
		ddp->WaitmSec(10);
        pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset, "Pin I Load", result_NL[i], -6e-3, 0.0, U_mA, "NFS LO", slot, i+1);
    }
	ddp->ClearRelays();
    sba->DisconnectDVM();
    sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	//ovi->GateOff(g_firstOviBoard, DPCDC_OVI_PIN_1);
	g_pmu->gate_off(slot, g_PMU_CHAN2);
	//ovi->SetRelays(g_firstOviBoard, DPCDC_OVI_PIN_1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, g_PMU_CHAN2);
	testPassed &= pinPassed;

    testid_offset1 = ++testid_offset;
    testid_offset2 = ++testid_offset;
    testid_offset3 = ++testid_offset;
    testid_offset4 = ++testid_offset;
	if (testPassed) {
		for (i = 0;i < NUM_PINS_PER_BOARD;i ++) {
			//Gain = Y/X
			gain = ((result_PH[i]-result_NH[i]) / (25e-3 - 2.5e-3));
			offset = (result_NH[i]/gain) - 0.0025;
			offset = -(offset/gain);
			gain = 1.0/gain;
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "Pin IOH gain", gain, 0.9, 1.1, U_NULL, NULL, slot, i+1);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "Pin IOH offset", offset, -0.001, 0.001, U_mA, NULL, slot, i+1);
			if (pinPassed)
				dpc->SetReferenceFactor(slot, i, DDP_IOH, gain, offset);
			gain = (result_PL[i]-result_NL[i]) / -20e-3;
			offset = result_NL[i]/gain + 0.0025;
			offset = offset/gain;
			gain = 1.0/gain;
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset3, "Pin IOL gain", gain, 0.9, 1.1, U_NULL, NULL, slot, i+1);
            pinPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset4, "Pin IOL offset", offset, -0.005, 0.005, U_mA, NULL, slot, i+1);
			if (pinPassed)
				dpc->SetReferenceFactor(slot, i, DDP_IOL, gain, offset);
		}
	}
	testPassed &= pinPassed;

	return testPassed;
}

BOOL PinSpeed ( int slot)
{
 int	i;
 BOOL	testPassed = TRUE;
 double gain, offset;
 int    testid_offset = 0, testid_offset1, testid_offset2;

    tester->DLogTestTitle("dpc_cal: Pin_Speed");

    testid_offset1 = ++testid_offset;
    testid_offset2 = ++testid_offset;
    for (i=0;i<NUM_PINS_PER_BOARD;i++) {
        gain = 1.0;
        offset = -4.0;
	    dpc->SetReferenceFactor(slot, i, DDP_VS, gain, offset);
        testPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset1, "Pin VS gain", gain, 1.0, 1.0, U_NULL, NULL, slot, i+1);
        testPassed &= tester->DLog(abs(DPCCAL_AUTONUM) * testid_offset2, "Pin VS offset", offset, -4.0, 4.0, U_V, NULL, slot, i+1);
    }

	return testPassed;
}

void Set_PinVIn( char Mode )
{
 DDP_PIN_VALUE	pinValue = DDP_DATA_LOW;

        // Set reference Vih and Vil - Vil < Vih ALWAYS
        switch (Mode) {
		case 0:            // Vih Positive Full Scale = 7.0 VDC
			pinValue = DDP_DATA_HIGH;
			ddp->SetRef (INPUTS, DDP_VIL, 0.0);
			ddp->SetRef (INPUTS, DDP_VIH, PIN_VOLT_APFS);
			break;
		case 1:            // Vih Negative Full Scale = - 1.0 VDC
			pinValue = DDP_DATA_HIGH;
			ddp->SetRef (INPUTS, DDP_VIL, -2.0);
			ddp->SetRef (INPUTS, DDP_VIH, PIN_VOLT_ANFS_HI);
			break;
		case 2:          // Vil Positive Full Scale = 7.0 VDC
			pinValue = DDP_DATA_LOW;
			ddp->SetRef (INPUTS, DDP_VIL, PIN_VOLT_APFS);
			ddp->SetRef (INPUTS, DDP_VIH, 7.5);
			break;
		case 3:          // Vil Negative Full Scale = - 1.0 VDC
			pinValue = DDP_DATA_LOW;
			ddp->SetRef (INPUTS, DDP_VIL, PIN_VOLT_ANFS_LOW);
			ddp->SetRef (INPUTS, DDP_VIH, 0.0);
			break;
		default:
			break;
        }
	    ddp->SetUserPinControl (INPUTS, pinValue);
	    ddp->SetUserPinControl (INPUTS, DDP_DRIVER_ON);
	    ddp->SetUserPinControl (INPUTS, DDP_LOAD_OFF);
}

void Set_CVOut( char Mode )
{
 short			chanNum;

   // Set comparator reference voltages
    for (chanNum = 0;chanNum < NUM_PINS_PER_BOARD;chanNum++) {
        // Set reference Voh and V0l
		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_HIGH);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_OFF);
        switch (Mode) {
		case 0:            // Voh at PFS
			ddp->SetRef (OUTPUTS, DDP_VOL, 0.0);
		    ddp->SetRef (OUTPUTS, DDP_VOH, COMP_VOLT_APFS);
			break;
		case 1:            // Voh at NFS
			ddp->SetRef (OUTPUTS, DDP_VOL, 0.0);
		    ddp->SetRef (OUTPUTS, DDP_VOH, COMP_VOLT_ANFS_LOW);
			break;
		case 2:            // Vol at PFS
			ddp->SetRef (OUTPUTS, DDP_VOL, COMP_VOLT_APFS);
		    ddp->SetRef (OUTPUTS, DDP_VOH, 0.0);
			break;
		case 3:            // Vol at NFS
			ddp->SetRef (OUTPUTS, DDP_VOL, COMP_VOLT_ANFS_LOW);
		    ddp->SetRef (OUTPUTS, DDP_VOH, 0.0);
			break;
		default:
			break;
        }
    }
}

void Set_CVComm( char Mode )
{

   // Set comparator reference voltages
	switch (Mode) {
	case 0:
		ddp->SetRef (OUTPUTS, DDP_IOL, 10e-3);
		ddp->SetRef (OUTPUTS, DDP_IOH, 10e-3);
		ddp->SetRef (OUTPUTS, DDP_VC, 7.0);
		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_HIGH);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
		break;
	case 1:
		ddp->SetRef (OUTPUTS, DDP_IOL, 10e-3);
		ddp->SetRef (OUTPUTS, DDP_IOH, 10e-3);
		ddp->SetRef (OUTPUTS, DDP_VC, -1.5);
		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_LOW);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
		break;
	default:
		break;
	}
}

void Set_P_Driver_Connect(short Pin_Num)
{

	ddp->ClearRelays();
	ddp->OnePinRelay (ALLPINS, Pin_Num+1, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, Pin_Num+1, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, Pin_Num+1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, Pin_Num+1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
}

void Set_P_Compare_Connect ( int pinNum )
{

	ddp->ClearRelays();
	if (pinNum == ALLRELAYS) {
		ddp->PinRelay (ALLPINS, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->PinRelay (ALLPINS, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->PinRelay (ALLPINS, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
		ddp->PinRelay (ALLPINS, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
	}
	else {
		ddp->OnePinRelay (ALLPINS, pinNum, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinNum, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinNum, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinNum, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
    }
}

void ResetPmu( int slot )
{
 short            tmp_short;

    ddp->ClearRelays();
    tmp_short = GETREG(dpc,slot,DPC_PMU_CONTROL);   // Save PMU_CONTROL_REG content
    if ((tmp_short & 0x0001) == 0) {                // Check the PMU to be HI-Z
        tmp_short &= 0xFFEF;                        // Make Disabled
        tmp_short |= 0x0001;                        // Force PMU Disable and HiZ
        SETREG(dpc,slot,DPC_PMU_CONTROL,tmp_short);
    }
}

bool PMU_Relay_Update ( int slot )
{
 short        tmp_short;
 int         i;

    tmp_short = GETREG(dpc,slot,DPC_PMU_CONTROL);              // Read PMU_CONTROL_REG content
    SETREG(dpc,slot,DPC_PMU_CONTROL,(tmp_short |= 0x0020));    // Update Relays
    for (i = 0; i < 500; i++) {
        if ((dpc->GetDpcBoard(slot)->BaseBoard()->GetReg (DPC_PMU_CONTROL)&0x0020) == 0)
            break;
    }
    if (i > 499) {
        TraceMessage ("Timeout Update DPC Relays", MESSAGE_TYPE_DEBUG);
        return false;
    }
    return true;
}

void Cal_Pin_Drive_init (void)
{
    // Load the svm_lvm_pattern_test micro-code
	const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
	ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);   
	
	// Init the dynamic digital system
	dd_DC_init();
}

bool InitializeDCMeter (void)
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

	return (g_meterInitialized == 1);
}

//////////////////////////////////////////////////////////////////////
// Set_Meter_Config_DDP()
// This function computes the DVM settings based on the DDP's PMU range,
// passes the information to the generic DVM (g_dcv_meter).
// It also waits 10mS for the DVM internal relays to change.
//
// Used for current only.
//

void Set_Meter_Config_DDP(DDP_PMU_I_RANGE I_Rng)
{
	DcvMeter::Measure_Type   measType = DcvMeter::DCVM_CURRENT_DC;
	DcvMeter::Measure_Range  measRange;
	DcvMeter::Measure_Rate   measRate  = DcvMeter::DCVM_FAST_RATE;
	double                   resolution;

	switch (I_Rng) 
	{
    case DDP_I_RANGE_100UA:
	case DDP_I_RANGE_10UA:
    	/* 10mA Rng High Res 6.5 */
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-8;
	    break;

    case DDP_I_RANGE_1MA:
    	/* 10mA Rng Mid Res 5.5 */
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-7;
	    break;
    case DDP_I_RANGE_40MA:
		/* 100mA Rng Mid Res 5.5 */
		measRange = DcvMeter::DCVM_100_MILLI_I;
		resolution = 1e-6;
	    break;
	default:
		return;
    }
	g_dcv_meter->set_meter_config(measType, measRange, measRate, resolution);
	ddp->WaitmSec(10);
}

void dd_DC_init (void)
{
	// Set up the levels, delays and formats
	delay_func_DC_setup();                 // set the clocks and delays
	level_func_DC_setup();                 // set the drive, compare, load levels
	ddp->Format (OUTPUTS, DDP_NRZ);     // set non-return to zero format
    // Disable keepalive
	ddp->KeepAliveTset (TSET1);         // Assign keep alive tset = 1
	ddp->KeepAliveDisable(ALLPINS);     // Disable keep alive
	ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous
    ddp->ClearRelays();						// Open all relays
    ddp->ClearFails();						// Clear all failures
    ddp->ClearUserPinControl (OUTPUTS);
} // dd_DC_init

void delay_func_DC_setup (void)
{
	// Set up the clocks 
	ddp->C0Clock (TSET1, 7);			  // Set C0 = 7 mclk periods
	ddp->T0Clock (TSET1, 1);			  // Set T0 = 7 mclk periods
	ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Set up Drive period with TSET 1
	// Drive Enable Window
	ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*11,false);
	// Drive Data Window
	ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*7,false);
	// Compare Window
	ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3,false);
} // delay_func_DC_setup

void level_func_DC_setup (void)
{
   // Set drive and compare reference voltages
	ddp->SetRef (INPUTS, DDP_VIL, 0.0, false);  // driver low level
	ddp->SetRef (INPUTS, DDP_VIH, 4.0, false);  // driver high level
	ddp->SetRef (OUTPUTS, DDP_VOL, 1.5, false); // comparator low level
	ddp->SetRef (OUTPUTS, DDP_VOH, 3.0, false); // comparator high level

	// Set sink, source, and commutate reference levels
	ddp->SetRef (OUTPUTS, DDP_IOL, 4e-3, false); // 4mA sink current
	ddp->SetRef (OUTPUTS, DDP_IOH, 4e-3, false); // 4mA source current
	ddp->SetRef (OUTPUTS, DDP_VC, 2.0, false);  // 2.0 commutate voltage

	// Set slew reference levels
	ddp->SetRef (OUTPUTS, DDP_VS,4, false);	  // 
} // level_func_DC_setup

void fedex_DC_init( int slot )
{
 int    fedex_device;
 int    vernier_min = 0x0, vernier_max = 0x4c;

    // Init FEDEX gate array max vernier
    for (fedex_device = 0; fedex_device <= 3; fedex_device++) {
            SETPINREG ( dpc, slot, fedex_device*4, DPC_DELAY_LOCKED_LOOP_MIN, vernier_min);
            SETPINREG ( dpc, slot, fedex_device*4, DPC_DELAY_LOCKED_LOOP_MAX, vernier_max);
    } //for fedex_device
} // fedex_DC_init

void DPC_PMU_Relays_Close ( int slot )
{
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
}

void DPC_PMU_Relays_Close_I ( int slot )
{
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
}

