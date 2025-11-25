/*
 * Copyright (c) 2010 Ltx-Credence
 * All Rights Reserved
 *
 * 12 May 2011 Armen Kharachtryan
 *   Restored resolution parameter to all DVM setups.
 *   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 *   Fixed "missing delay before DVM measurement" bug using 10mS as default
 *
 * 20100708 Lew Mullen
 *    Changed all voltage loops to use an integer number of uV,
 *    and all current loops to use an integer number of nA,
 *    to avoid rounding errors caused by repetitively
 *    adding a small double to a large one.
 *    Using 7 verify points: +-100%, +-90%, +-10%, 0
 */
#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCVerifyExtern.h"

#include "DcvMeter.h"
#include "DcvPmu.h"

// GLOBALs
int				g_meterInitialized;

// Tests
BOOL PMU_Force_Volt_Test ( int slot );
BOOL PMU_Force_Current_Test ( int slot );
BOOL PMU_Measure_V_Test ( int slot );
BOOL PMU_Measure_I_Test ( int slot );
BOOL PMU_Measure_I_CM_Test ( int slot );
BOOL Pin_CMP_Test ( int slot );
BOOL Pin_Force_V_Test ( int slot );
BOOL Pin_Force_I_Test ( int slot );
BOOL Pin_ALComm_Test ( int slot );
BOOL Pin_Leakage_Test ( int slot );

// LOCAL Utilities
// Set Up, Control
// static int HP_Measure_V (double *value); - not used
static void Set_Meter_Config_DDP(DDP_PMU_I_RANGE I_Rng);
void delay_func_setup (void);
void level_func_setup (void);
void dd_init (void);
void dd_DC_init ( void );
void Connect_Comp_Pin ( int pinN );
void Disconnect_Comp_Pin ( int pinN );

extern "C" TESTAPP_API CCV_STATE InitializeDPCVerify();
extern "C" TESTAPP_API CCV_STATE FinishDPCVerify();

void VerifyDPC(int slot)
{
	InitializeDPCVerify();

	if (Test_Aborted) {
		return;
	}

	// All of the remaining tests clear "g_passFlag" to FALSE on fail

	//*************************************************************************
	//**************************** PMU Force V ********************************
	//*************************************************************************
	if (!tester->GetModeVarBool("SkipPMUFVTest"))
		PMU_Force_Volt_Test();

	//****************************************************************
	//*************** PMU Force I ************************************
	//****************************************************************
	if (!tester->GetModeVarBool("SkipPMUFITest"))
		PMU_Force_Current_Test();

	//**********************************************************************
	//************************** PMU Measure Voltage       *****************
	//**********************************************************************
	if (!tester->GetModeVarBool("SkipPMUMVTest"))
		PMU_Measure_V_Test();

	//**********************************************************************
	//************************** PMU Measure Current       *****************
	//**********************************************************************
	if (!tester->GetModeVarBool("SkipPMUMITest"))
		PMU_Measure_I_Test();

	//**********************************************************************
	//************************** PMU Measure Current CM    *****************
	//**********************************************************************
	if (!tester->GetModeVarBool("SkipPMUMITest"))
		PMU_Measure_I_CM_Test();

	//*******************************************************************
	//************************* DDP Comparator Test **************
	//*******************************************************************
	if (!tester->GetModeVarBool("SkipComparatorTest"))
		Pin_CMP_Test();

	//*************************************************************************
	//**************************** PIN Force V DDP ********************************
	//*************************************************************************
	if (!tester->GetModeVarBool("SkipPinFVTest"))
		Pin_Force_V_Test();

	//*******************************************************
	//********  DDP Load Current  **************************
	//*******************************************************
	if (!tester->GetModeVarBool("SkipPinLoadCurrent"))
		Pin_Force_I_Test();

	//**********************************************************************
	//************************** DDP Active Load Commutation Voltage    ****
	//**********************************************************************
	if (!tester->GetModeVarBool("SkipPinVComm"))
		Pin_ALComm_Test();

	//**********************************************************************
	//************************** DDP leakage     ***************************
	//**********************************************************************
	if (!tester->GetModeVarBool ("SkipPinLeakageTest"))
		Pin_Leakage_Test();

	FinishDPCVerify();

} // end VerifyDPC(slot)

// LOCAL Utilities

//*************************************************************************
//**************************** PMU Force V ********************************
//********************Accuracy Spec: ( 0.25% +10mV )**********************

BOOL PMU_Force_Volt_Test ( int slot )
{
  int			pinN;
  BOOL			testPassed  = TRUE;
	int           PMUFVInc;
	int           loopVuV;
	int           testID;
  double		Vpercnt  = 0.0;
  double		vOffset  = 0.0;
  double		loopV, measV, Vdelta;

    tester->DLogTestTitle("dpc_vrf: PMU ForceV");

	if (tester->GetModeVarBool ("FactoryTestMode")) {
		PMUFVInc = PMUV_INC_IN_UV_180_MV;
		Vpercnt = PMUFVPERCNT*FACTORY_MODE_CORRECTION;
		vOffset = PMUFVOFFSET*FACTORY_MODE_CORRECTION;
	}
	else {
		PMUFVInc = static_cast<int>(PMUV_INC_IN_UV_180_MV * 2.5);
		Vpercnt = PMUFVPERCNT;
		vOffset = PMUFVOFFSET;
	}

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.001);
	ddp->WaitmSec(10);
	//***  Connect the DVM to the cal bus **********
	sba->ConnectDVMVoltage(g_sbaSlot);

	//***  Connect the PMU to the cal bus **********
	pinN = 1;
	ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);		
	ddp->WaitmSec(5);

	int loop_V[] = {-2000000, -1800000, -200000, 0, 700000, 6300000, 7000000 }; // in uV
	int numLoop = sizeof(loop_V) / sizeof(loop_V[0]);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopVuV = loop_V[idx];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		ddp->PMUSetMeasureI (ALLPINS, DDP_I_RANGE_100UA, loopV);		// pmu force voltage
		ddp->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(measV);
		Vdelta=(fabs(loopV) * Vpercnt) + vOffset;
		testID = 2000000 + loopVuV;
		testPassed &= tester->DLog(testID, "PMU ForceV", measV, loopV-Vdelta, loopV+Vdelta, U_V, NULL , slot, 0);
	}

	// reset the pmu and relays
	ddp->PMUSetMeasureI (ALLPINS, DDP_I_RANGE_100UA, 0.0);	// set pmu to force zero voltages
	ddp->WaitmSec(5);
	sba->DisconnectDVM();									// open all relays
	ddp->ClearRelays();

	return testPassed;
} // End PMU_Force_Volt_Test

//*************************************************************************
//**************************** PMU Force I ********************************
//********************Accuracy Spec: ( 0.4% +170nA )**********************
//********************Accuracy Spec: ( 0.4% +1.7uA )**********************
//********************Accuracy Spec: ( 0.4% +17uA  )**********************
//********************Accuracy Spec: ( 0.4% +680uA )**********************

BOOL PMU_Force_Current_Test ( int slot )
{
  int		testPassed = TRUE;
  int		pinN;
	double    iOffset;
	double    Ipercnt;
	int       fiPMUinc;
	int       loopI_uA;
	int       testID;
  double	loopI, measI, Idelta;
  double    zeroI = 0.0;

    tester->DLogTestTitle("dpc_vrf: PMU ForceI");

		ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_10UA, 0);		// pmu force current
		sba->DisconnectDVM();
//		sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);	
		ddp->ClearRelays();
		sba->ConnectDVMCurrent(g_sbaSlot);
//		sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_I);
		pinN = 1;
		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);

//		SPR 130233 - Remove "Zero the meter".  See SPR task notes.
//		// First I Range = +/- 40mA
//		// Zero the meter
//		zeroI = 0.0;
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
//		ddp->WaitmSec(5);
//		g_dcv_meter->make_meter_measurement(zeroI);
//		tester->DLog (DPCVRF_AUTONUM,"PMU ForceI", zeroI, -1000.0, 1000.0, U_uA, "Zero Meter I", slot, 0);
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
//		ddp->WaitmSec(5);

		if (tester->GetModeVarBool ("FactoryTestMode")) {
			fiPMUinc = PMUI_INC_IN_UA_400_UA;
			iOffset=PMUFIOFFSET_40MA*FACTORY_MODE_CORRECTION;
			Ipercnt = PMUFIPERC*FACTORY_MODE_CORRECTION;
		}
		else {
			fiPMUinc = PMUI_INC_IN_UA_2_MA;
			Ipercnt = PMUFIPERC;
			iOffset=PMUFIOFFSET_40MA;
		}

		Set_Meter_Config_DDP(DDP_I_RANGE_40MA);
		int loop_40mA[] = {-40000, -36000, -4000, 0, 4000, 36000, 40000 }; // in uA
		int numLoop = sizeof(loop_40mA) / sizeof(loop_40mA[0]);
		for (int idx = 0; idx < numLoop; idx++)
		{
			loopI_uA = loop_40mA[idx];
			loopI = static_cast<double>(loopI_uA) * 1e-6;
			ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_40MA, loopI);
			ddp->WaitmSec (5);
			g_dcv_meter->make_meter_measurement(measI);
			measI -= zeroI;
			Idelta=(fabs(loopI) * Ipercnt) + iOffset;
			testID = 4400000 + 10 * loopI_uA;
			testPassed &= tester->DLog(testID, "PMU ForceI", measI, loopI-Idelta, loopI+Idelta, U_mA, "+/- 40 mA" ,slot, 0);
		}
		// we don't want to be forcing current when we open the PMU relay
		ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_40MA, 0.0);
		ddp->WaitmSec(5);

//		SPR 130233 - Remove "Zero the meter".  See SPR task notes.
//		// Second I Range = +/- 1 mA
//		// Zero the meter
//		zeroI = 0.0;
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
//		ddp->WaitmSec(5);
//		g_dcv_meter->make_meter_measurement(zeroI);
//		tester->DLog (DPCVRF_AUTONUM,"PMU ForceI", zeroI, -1000.0, 1000.0, U_uA, "Zero Meter I", slot, 0);
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
//		ddp->WaitmSec(5);

		if (tester->GetModeVarBool ("FactoryTestMode")) {
			fiPMUinc = PMUI_INC_IN_UA_40_UA;
			iOffset=PMUFIOFFSET_1MA*FACTORY_MODE_CORRECTION;
			Ipercnt = PMUFIPERC*FACTORY_MODE_CORRECTION;
		}
		else {
			fiPMUinc = PMUI_INC_IN_UA_200_UA;
			iOffset=PMUFIOFFSET_1MA;
			Ipercnt = PMUFIPERC;
		}

		Set_Meter_Config_DDP(DDP_I_RANGE_1MA);
		int loop_1mA[] = {-1000, -900, -100, 0, 100, 900, 1000 }; // in uA
		numLoop = sizeof(loop_1mA) / sizeof(loop_1mA[0]);
		for (int idx = 0; idx < numLoop; idx++)
		{
			loopI_uA = loop_1mA[idx];
			loopI = static_cast<double>(loopI_uA) * 1e-6;
			ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_1MA, loopI);
			ddp->WaitmSec (5);
			g_dcv_meter->make_meter_measurement(measI);
			measI -= zeroI;
			Idelta=(fabs (loopI) * Ipercnt) + iOffset;
			testID = 3010000 + 10 * loopI_uA;
			testPassed &= tester->DLog(testID, "PMU ForceI", measI, loopI-Idelta, loopI+Idelta, U_uA, "+/- 1 mA", slot, 0);
		}
		// we don't want to be forcing current when we open the PMU relay
		ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_1MA, 0.0);
		ddp->WaitmSec(5);

//		SPR 130233 - Remove "Zero the meter".  See SPR task notes.
//		// For low current ranges - 100 and 10 uA autozero is done using averaging
//		// Third I Range = +/- 100 uA
//		// Zero the meter
//		zeroI = 0.0;
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
//		ddp->WaitmSec(5);
//		//SPR 128457 Averaging moved to HP_Measure_I
//		g_dcv_meter->make_meter_measurement(zeroI);
//		tester->DLog (DPCVRF_AUTONUM,"PMU ForceI", zeroI, -1000.0, 1000.0, U_uA, "Zero Meter I", slot, 0);
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
//		ddp->WaitmSec(5);

		if (tester->GetModeVarBool ("FactoryTestMode")) {
			fiPMUinc = PMUI_INC_IN_UA_4_UA;
			iOffset=PMUFIOFFSET_100UA*FACTORY_MODE_CORRECTION;
			Ipercnt = PMUFIPERC*FACTORY_MODE_CORRECTION;
		}
		else {
			fiPMUinc = PMUI_INC_IN_UA_8_UA;
			iOffset=PMUFIOFFSET_100UA;
			Ipercnt = PMUFIPERC;
		}

		Set_Meter_Config_DDP(DDP_I_RANGE_100UA);
		int loop_100uA[] = {-100, -90, -10, 0, 10, 90, 100 }; // in uA
		numLoop = sizeof(loop_100uA) / sizeof(loop_100uA[0]);
		for (int idx = 0; idx < numLoop; idx++)
		{
			loopI_uA = loop_100uA[idx];
			loopI = static_cast<double>(loopI_uA) * 1e-6;
			ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_100UA, loopI);
			ddp->WaitmSec (5);
			g_dcv_meter->make_meter_measurement(measI);
			measI -= zeroI;
			Idelta=(fabs(loopI) * Ipercnt) + iOffset;
			testID = 2001000 + 10 * loopI_uA;
			testPassed &= tester->DLog(testID, "PMU ForceI", measI, loopI-Idelta, loopI+Idelta, U_uA, "+/- 100 uA", slot, 0);
		}
		// we don't want to be forcing current when we open the PMU relay
		ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_100UA, 0.0);
		ddp->WaitmSec(5);

//		SPR 130233 - Remove "Zero the meter".  See SPR task notes.
//		// Fourth I Range = +/- 10 uA
//		// Zero the meter
//		zeroI = 0.0;
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
//		ddp->WaitmSec(5);
//		//SPR 128457 Averaging moved to HP_Measure_I
//		g_dcv_meter->make_meter_measurement(zeroI);
//		tester->DLog (DPCVRF_AUTONUM,"PMU ForceI", zeroI, -1000.0, 1000.0, U_uA, "Zero Meter I", slot, 0);
//		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
//		ddp->WaitmSec(5);

		if (tester->GetModeVarBool ("FactoryTestMode")) {
			fiPMUinc = PMUI_INC_IN_UA_1_UA;
			iOffset=PMUFIOFFSET_10UA*FACTORY_MODE_CORRECTION;
			Ipercnt = PMUFIPERC*FACTORY_MODE_CORRECTION;
		}
		else {
			fiPMUinc = PMUI_INC_IN_UA_1_UA;
			iOffset=PMUFIOFFSET_10UA;
			Ipercnt = PMUFIPERC;
		}

		Set_Meter_Config_DDP(DDP_I_RANGE_10UA);
		int loop_10uA[] = {-10, -9, -1, 0, 1, 9, 10 }; // in uA
		numLoop = sizeof(loop_10uA) / sizeof(loop_10uA[0]);
		for (int idx = 0; idx < numLoop; idx++)
		{
			loopI_uA = loop_10uA[idx];
			loopI = static_cast<double>(loopI_uA) * 1e-6;
			ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_10UA, loopI);
			ddp->WaitmSec (5);

			//SPR 128457 Averaging moved to HP_Measure_I
			g_dcv_meter->make_meter_measurement(measI);

			measI -= zeroI;
			Idelta=(fabs(loopI) * Ipercnt) + iOffset;
			testID = 1000100 + 10 * loopI_uA;
			testPassed &= tester->DLog(testID, "PMU ForceI", measI, loopI-Idelta, loopI+Idelta, U_uA, "+/- 10 uA", slot, 0);
		}

		ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_10UA, 0);		// pmu force current
		ddp->WaitmSec(5);
		// Clean Up
		ddp->ClearRelays(); 
		ddp->ClearUserPinControl(ALLPINS);
		sba->DisconnectDVM();

		return testPassed;
} // End PMU_Force_Current_Test

BOOL PMU_Measure_V_Test ( int slot )
{
	BOOL    testPassed = TRUE;
	double  PMUmeasV[1];
	double  Vpercnt, vOffset, loopV;
	double  Vlimit;
	double  dvmVal;
	double  pmuVal;
	int     loopVuV;
	int     testID;

    tester->DLogTestTitle("dpc_vrf: PMU MeasureV");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN1 = pmu_info->first_channel_num;

	// Init some stuff
	ddp->ClearRelays(); 
	ddp->ClearUserPinControl(ALLPINS);
	//ovi->BoardInit(g_firstOviBoard);
	g_pmu->init(slot);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	g_pmu->close_local_ground_sense(slot);

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.001);
	ddp->WaitmSec(10);
    sba->ConnectDVMVoltage(g_sbaSlot);
//	sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_V);
	//ovi->SetRelays (g_firstOviBoard, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, PMU_CHAN1);
	//ovi->SetVoltage (g_firstOviBoard, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA );	// ovi force 0V
	g_pmu->force(slot, PMU_CHAN1, 0.0, 16.0, 30*1e-6, 50*1e-6, DcvPmu::ForceVoltage);
	ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_10UA, 0);					// pmu force 0uA
    // Connect the PMU and OVI channel 1 to the cal bus
    ddp->OnePinRelay (ALLPINS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
    ddp->OnePinRelay (ALLPINS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);		
	ddp->WaitmSec(5);
	//ovi->GateOn(g_firstOviBoard, 1);
	g_pmu->gate_on(slot, PMU_CHAN1);
	ddp->WaitmSec(5);

	if (tester->GetModeVarBool ("FactoryTestMode")) {
		// mvPMUinc = PMUV_INC_IN_UV_180_MV;
		Vpercnt = PMU_V_GAIN*FACTORY_MODE_CORRECTION;
		vOffset = PMUFVOFFSET*FACTORY_MODE_CORRECTION;
	}
	else {
		// mvPMUinc = static_cast<int>(PMUV_INC_IN_UV_180_MV * 2.5);
		Vpercnt = PMU_V_GAIN;
		vOffset = PMUFVOFFSET;
	}

	// Selected values are 100%, 90%, 10% of range (values are in uV)
	int loopList[] = { -2000000, -1800000, -200000, -0, 700000, 6300000, 7000000 };
	int    numList = sizeof(loopList) / sizeof(loopList[0]);
	for (int idx = 0; idx < numList; idx++)
	{
		loopVuV = loopList[idx];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		g_pmu->force(slot, PMU_CHAN1, loopV, 8.0, 30e-6, 50e-6, DcvPmu::ForceVoltage);
		ddp->WaitmSec(5);
		ddp->PMUMeasure (DDP_CH_1, PMUmeasV);								// PMU Measure volts
		pmuVal = PMUmeasV[0];
		g_dcv_meter->make_meter_measurement(dvmVal);
		Vlimit = 0.25;
		testID = 20000000 + 10 * loopVuV;
		// Log the raw measurements with loose limits, for debugging
		testPassed &= tester->DLog(testID + 1, "PMU MV", dvmVal, loopV - Vlimit, loopV + Vlimit, U_V, "DVM", slot, 0);
		testPassed &= tester->DLog(testID + 2, "PMU MV", pmuVal, loopV - Vlimit, loopV + Vlimit, U_V, "PMU", slot, 0);

		double delta = pmuVal - dvmVal;
		Vlimit = vOffset + fabs(loopV) * Vpercnt;
		testPassed &= tester->DLog(testID + 3, "PMU MV", delta,    0.0 - Vlimit,   0.0 + Vlimit, U_V, "delta", slot, 0);
	}

	//ovi->GateOff(g_firstOviBoard, 1);
	g_pmu->gate_off(slot, PMU_CHAN1);
	ddp->WaitmSec(5);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_OPEN);
	g_pmu->open_local_ground_sense(slot);
	ddp->ClearRelays();
    sba->DisconnectDVM();

	return testPassed;

} // end PMU_Measure_V_Test()


BOOL PMU_Measure_I_Test ( int slot )
{
  BOOL		testPassed = TRUE;
  short		i;
	double    Ipercnt, iOffset, loopI;
	double    loose;
	double    limit;
	int       miPMUinc;
	int       loopI_uA;
	double    measured_current_ave, PMUmeasI[1];
	double    dvmVal;
	double    pmuVal;
	double    pmuErr;
  double	voltage;

    tester->DLogTestTitle("dpc_vrf: PMU MeasureI");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN1 = pmu_info->first_channel_num;
	UINT PMU_CHAN2 = PMU_CHAN1+1;

	ddp->Reset();
	ddp->ClearRelays();
    sba->DisconnectDVM();
	g_pmu->init(slot);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	g_pmu->close_local_ground_sense(slot);
//	sba->SetBusRelays (g_sbaSlot, BUS_RELAYS_OFF);
	dd_DC_init();
	//ovi->SetVoltage (g_firstOviBoard, 1, 0.0, 5e-3, -5e-3, OVI_RANGE_5MA ); // force 0 volts	
	g_pmu->force(slot, PMU_CHAN1, 0.0, 16.0, 5e-3, 5e-3, DcvPmu::ForceVoltage);
	//ovi->SetVoltage (g_firstOviBoard, 2, 0.0, 5e-3, -5e-3, OVI_RANGE_5MA ); // force 0 volts		
	g_pmu->force(slot, PMU_CHAN2, 0.0, 16.0, 5e-3, 5e-3, DcvPmu::ForceVoltage);
	//ovi->SetRelays (g_firstOviBoard, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, PMU_CHAN1);
	ddp->PinRelay (DDP_CH_1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0);		// force 0uA
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_10UA, 0.0);
	ddp->WaitmSec(5);
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, 0.0);
	//ovi->SetCurrent (g_firstOviBoard, 1, 0.0, 7.0, -7.0, OVI_RANGE_50MA);
	g_pmu->force(slot, PMU_CHAN1, 7.0, 16.0, 0.0, 50e-3, DcvPmu::ForceCurrent);
	//ovi->SetCurrent (g_firstOviBoard, 2, 0.0, 7.0, -7.0, OVI_RANGE_50MA);
	g_pmu->force(slot, PMU_CHAN2, 7.0, 16.0, 0.0, 50e-3, DcvPmu::ForceCurrent);
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_10UA, 0.0);
	//ovi->SetRelays (g_firstOviBoard, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, PMU_CHAN1);
	//ovi->SetRelays (g_firstOviBoard, 2, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, PMU_CHAN2);
	ddp->WaitmSec (5);
	//ovi->SetCurrent (g_firstOviBoard, 1, 5*1e-6, 3.2, -3.2, OVI_RANGE_5UA);
	g_pmu->force(slot, PMU_CHAN1, 3.2, 16.0, 5*1e-6, 5*1e-6, DcvPmu::ForceCurrent);
	//ovi->SetCurrent (g_firstOviBoard, 2, 5*1e-6, 3.2, -3.2, OVI_RANGE_5UA);
	g_pmu->force(slot, PMU_CHAN2, 3.2, 16.0, 5*1e-6, 5*1e-6, DcvPmu::ForceCurrent);
	ddp->WaitmSec(5);
	ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);	// Connect PMU
	ddp->WaitmSec (5);
	//ovi->GateOn(g_firstOviBoard, 1);
	g_pmu->gate_on(slot, PMU_CHAN1);
	//ovi->GateOn(g_firstOviBoard, 2);
	g_pmu->gate_on(slot, PMU_CHAN2);
	ddp->WaitmSec(5);

	////////////////////////////////////////////////////////
	// +/- 10 uA
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Ipercnt = PMUMIPERC*FACTORY_MODE_CORRECTION;
		iOffset = PMU_MIOFFSET_10UA*FACTORY_MODE_CORRECTION;
	}
	else {
		Ipercnt = PMUMIPERC;
		iOffset = PMU_MIOFFSET_10UA;
	}
	miPMUinc = PMUI_INC_IN_UA_1_UA;
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_10UA, 0.0);
	ddp->WaitmSec (5);
	const char *rng = "10uA Range";
	int testID      = 1000100;
	int ID;

	int loop_10uA[] = { -10, -9, -1, 0, 1, 9, 10 }; // in uA
	int numLoop = sizeof(loop_10uA) / sizeof(loop_10uA[0]);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopI_uA = loop_10uA[idx];
		loopI = static_cast<double>(loopI_uA) * 1e-6;
		voltage = (loopI <= 0.0) ? -3.2 : 3.2;
		g_pmu->force(slot, PMU_CHAN1, voltage, 16.0, loopI/2.0, 5e-6, DcvPmu::ForceCurrent);
		g_pmu->force(slot, PMU_CHAN2, voltage, 16.0, loopI/2.0, 5e-6, DcvPmu::ForceCurrent);
		ddp->WaitmSec(2);

		ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
		if (loopI_uA == 0) // if we're testing for zero...
		{
			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// open the relay
			ddp->WaitmSec (2);
		}
		else // Non-zero
		{

			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
			ddp->WaitmSec (8);

		} // end Non-zero

		ddp->WaitmSec(5);

		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE_10UA;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		pmuVal = -measured_current_ave/(double)NUM_AVERAGE_10UA;

		limit = iOffset + fabs(Ipercnt * loopI);
		ID = testID + 10 * loopI_uA;
		testPassed &= tester->DLog(ID, rng, pmuVal, loopI-limit, loopI+limit, U_uA, "PMU MI", slot, 0);

	} // end for(loopI_uA)

	////////////////////////////////////////////////////////
	// +/- 100 uA
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Ipercnt = PMUMIPERC*FACTORY_MODE_CORRECTION;
		iOffset = PMU_MIOFFSET_100UA*FACTORY_MODE_CORRECTION;
		miPMUinc = PMUI_INC_IN_UA_4_UA;
	}
	else {
		Ipercnt = PMUMIPERC;
		iOffset = PMU_MIOFFSET_100UA;
		miPMUinc = PMUI_INC_IN_UA_10_UA;
	}
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_100UA, 0.0);
	ddp->WaitmSec (10);
	rng             = "100uA Range";
	testID          = 2001000;

	int loop_100uA[] = { -100, -90, -10, 0, 10, 90, 100 }; // in uA
	numLoop = sizeof(loop_100uA) / sizeof(loop_100uA[0]);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopI_uA = loop_100uA[idx];
		loopI = static_cast<double>(loopI_uA) * 1e-6;
		voltage = (loopI <= 0.0) ? -3.2 : 3.2;
		g_pmu->force(slot, PMU_CHAN1, voltage, 16.0, loopI/2.0, 50e-6, DcvPmu::ForceCurrent);
		g_pmu->force(slot, PMU_CHAN2, voltage, 16.0, loopI/2.0, 50e-6, DcvPmu::ForceCurrent);
		ddp->WaitmSec(2);

		ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
		if (loopI_uA == 0) // if we're testing for zero...
		{
			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// open the relay
			ddp->WaitmSec (2);
		}
		else // Non-zero
		{

			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
			ddp->WaitmSec (8);

		} // end Non-zero

		ddp->WaitmSec(5);

		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		pmuVal = -measured_current_ave/(double)NUM_AVERAGE;

		limit = iOffset + fabs(Ipercnt * loopI);
		ID = testID + 10 * loopI_uA;
		testPassed &= tester->DLog(ID, rng, pmuVal, loopI-limit, loopI+limit, U_uA, "PMU MI", slot, 0);

	} // end for(loopI_uA)

	// Done with PMU_CHAN2, the rest of the measurements use PMU_CHAN1 only
	g_pmu->gate_off(slot, PMU_CHAN2);
	g_pmu->open_relay_cal_bus(slot, PMU_CHAN2);

	////////////////////////////////////////////////////////
	// +/- 1 mA
	//ovi->SetCurrent (g_firstOviBoard, 1, 0.0, 3.2, -3.2, OVI_RANGE_5MA);
	g_pmu->force(slot, PMU_CHAN1, 3.2, 16.0, 0.0, 5e-3, DcvPmu::ForceCurrent);
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Ipercnt = PMUMIPERC*FACTORY_MODE_CORRECTION;
		iOffset = PMU_MIOFFSET_1MA*FACTORY_MODE_CORRECTION;
		miPMUinc = PMUI_INC_IN_UA_40_UA;
	}
	else {
		Ipercnt = PMUMIPERC;
		iOffset = PMU_MIOFFSET_1MA;
		miPMUinc = PMUI_INC_IN_UA_100_UA;
	}
	Set_Meter_Config_DDP(DDP_I_RANGE_1MA);
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_1MA, 0.0);
	ddp->WaitmSec (5);
	rng             = "1mA Range";
	testID          = 3010000;

	int loop_1mA[] = { -1000, -900, -100, 0, 100, 900, 1000 }; // in uA
	numLoop = sizeof(loop_1mA) / sizeof(loop_1mA[0]);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopI_uA = loop_1mA[idx];
		loopI = static_cast<double>(loopI_uA) * 1e-6;
		voltage = (loopI <= 0.0) ? -7.0 : 7.0;
		g_pmu->force(slot, PMU_CHAN1, voltage, 16.0, loopI, 2e-3, DcvPmu::ForceCurrent);
		ddp->ClearRelays();
		ddp->WaitmSec(2);

		ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
		if (loopI_uA == 0) // if we're testing for zero...
		{
			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// open the relay
			ddp->WaitmSec (2);
			dvmVal = 0.0;
		}
		else // Non-zero
		{
			// Measure g_pmu current using DVM
			sba->ConnectDVMCurrent(g_sbaSlot); // K4, K20, K17, K3
			if (pmu_info->pmu_type == DcvPmu::ASL_DVI)
			{
				// The DVI is connected to the DVM via Analog 1, K10, K20, K17
				// Isolate it from the CalBus to prevent interference
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  // K3
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  // K4
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); // K14
			}

			g_pmu->gate_on(slot, PMU_CHAN1);
			ddp->WaitmSec(5);

			g_dcv_meter->make_meter_measurement(dvmVal);
			loose = 0.1e-3; // loose limit for DVM
			ID = testID + 10 * loopI_uA + 1;
			testPassed &= tester->DLog(ID, rng, dvmVal, loopI-loose, loopI+loose, U_mA, "DVM MI", slot, 0);

			g_pmu->gate_off(slot, PMU_CHAN1);
			ddp->WaitmSec(5);
			sba->DisconnectDVM(); // Opens K4, K20, K17, K3

			if (pmu_info->pmu_type == DcvPmu::ASL_DVI)
			{	// compensate for DVI not being connected to CalBUS
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); // K3
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); // K4
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  // K14
			}

			ddp->PinRelay (DDP_CH_1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
			ddp->WaitmSec (8);

		} // end Non-zero

		g_pmu->gate_on(slot, PMU_CHAN1);
		ddp->WaitmSec(5);

		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		pmuVal = -measured_current_ave/(double)NUM_AVERAGE;

		limit = iOffset + fabs(Ipercnt*loopI);

		if (loopI_uA == 0) // if we're testing for zero...
		{
			// No DVM measurement
			ID = testID + 10 * loopI_uA;
			testPassed &= tester->DLog(ID, rng, pmuVal, -limit, limit, U_mA, "PMU zero", slot, 0); 
		}
		else // Non-zero
		{
			loose = 0.1e-3; // loose limit for average PMU measurement
			ID = testID + 10 * loopI_uA + 2;
			testPassed &= tester->DLog(ID, rng, pmuVal, loopI-loose, loopI+loose, U_mA, "PMU MI", slot, 0);

			pmuErr = pmuVal - dvmVal;
			ID = testID + 10 * loopI_uA + 3;
			testPassed &= tester->DLog(ID, rng, pmuErr, -limit, limit, U_mA, "delta", slot, 0);
		}

		g_pmu->gate_off(slot, PMU_CHAN1);
		ddp->WaitmSec(5);

	} // end for(loopI_uA)

	////////////////////////////////////////////////////////
	// +/- 40 mA
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Ipercnt = PMUMIPERC*FACTORY_MODE_CORRECTION;
		iOffset = PMU_MIOFFSET_40MA*FACTORY_MODE_CORRECTION;
		miPMUinc = PMUI_INC_IN_UA_2_MA;
	}
	else {
		Ipercnt = PMUMIPERC;
		iOffset = PMU_MIOFFSET_40MA;
		miPMUinc = PMUI_INC_IN_UA_4_MA;
	}
	Set_Meter_Config_DDP(DDP_I_RANGE_40MA);
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, 0.0);
	ddp->WaitmSec (5);
	rng             = "40mA Range";
	testID          = 4400000;

	int loop_40mA[] = { -40000, -36000, -4000, 0, 4000, 36000, 40000 }; // in uA
	numLoop = sizeof(loop_40mA) / sizeof(loop_40mA[0]);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopI_uA = loop_40mA[idx];
		loopI = static_cast<double>(loopI_uA) * 1e-6;
		voltage = (loopI <= 0.0) ? -7.0 : 7.0;
		g_pmu->force(slot, PMU_CHAN1, voltage, 16.0, loopI, 50e-3, DcvPmu::ForceCurrent);
		ddp->ClearRelays();
		ddp->WaitmSec(2);

		ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
		if (loopI_uA == 0) // if we're testing for zero...
		{
			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);	// open the relay
			ddp->WaitmSec (2);
			dvmVal = 0.0;
		}
		else // Non-zero
		{
			// Measure g_pmu current using DVM
			sba->ConnectDVMCurrent(g_sbaSlot); // K4, K20, K17, K3
			if (pmu_info->pmu_type == DcvPmu::ASL_DVI)
			{
				// The DVI is connected to the DVM via Analog 1, K10, K20, K17
				// Isolate it from the CalBus to prevent interference
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN);  // K3
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN);  // K4
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_CLOSE); // K14
			}

			g_pmu->gate_on(slot, PMU_CHAN1);
			ddp->WaitmSec(5);

			g_dcv_meter->make_meter_measurement(dvmVal);
			loose = 4.0e-3; // loose limit for DVM
			ID = testID + 10 * loopI_uA + 1;
			testPassed &= tester->DLog(ID, rng, dvmVal, loopI-loose, loopI+loose, U_mA, "DVM MI", slot, 0);

			g_pmu->gate_off(slot, PMU_CHAN1);
			ddp->WaitmSec(5);
			sba->DisconnectDVM(); // Opens K4, K20, K17, K3

			if (pmu_info->pmu_type == DcvPmu::ASL_DVI)
			{	// compensate for DVI not being connected to CalBUS
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_CLOSE); // K3
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); // K4
				sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN);  // K14
			}

			ddp->PinRelay (DDP_CH_1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
			ddp->PinRelay (DDP_CH_1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
			ddp->WaitmSec (8);

		} // end Non-zero

		g_pmu->gate_on(slot, PMU_CHAN1);
		ddp->WaitmSec(5);

		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		pmuVal = -measured_current_ave/(double)NUM_AVERAGE;

		limit = iOffset + fabs(Ipercnt*loopI);

		if (loopI_uA == 0) // if we're testing for zero...
		{
			// No DVM measurement
			ID = testID + 10 * loopI_uA;
			testPassed &= tester->DLog(ID, rng, pmuVal, -limit, limit, U_mA, "PMU zero", slot, 0); 
		}
		else // Non-zero
		{
			loose = 4.0e-3; // loose limit for average PMU measurement
			ID = testID + 10 * loopI_uA + 2;
			testPassed &= tester->DLog(ID, rng, pmuVal, loopI-loose, loopI+loose, U_mA, "PMU MI", slot, 0);

			pmuErr = pmuVal - dvmVal;
			ID = testID + 10 * loopI_uA + 3;
			testPassed &= tester->DLog(ID, rng, pmuErr, -limit, limit, U_mA, "delta", slot, 0);
		}

		g_pmu->gate_off(slot, PMU_CHAN1);
		ddp->WaitmSec(5);

	} // end for(loopI_uA)

	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_OPEN);
	g_pmu->open_local_ground_sense(slot);

	//ovi->GateOff(g_firstOviBoard, 1);
	g_pmu->gate_off(slot, PMU_CHAN1);
	//ovi->SetRelays (g_firstOviBoard, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, PMU_CHAN1);
	ddp->ClearRelays();
	ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_10UA, 0);					// pmu force 0uA

	return testPassed;

} // end PMU_Measure_I_Test()


BOOL PMU_Measure_I_CM_Test ( int slot )
{
  BOOL		testPassed = TRUE;
  short		i;
  double	loopV, Idelta;
	int     loopVuV;
	int     testID;
  double	measured_current_ave, PMUmeasI[1];

    tester->DLogTestTitle("dpc_vrf: PMU MeasureI CM");

	ddp->Reset();
	ddp->ClearRelays();
	sba->DisconnectDVM();
	dd_DC_init();

	ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0);		// force 0uA in 10uA range, Just In Case
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_10UA, 0.0);	// Prepare Measurement
	ddp->WaitmSec(5);
	// Four Ranges
	// +/- 10 uA
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Idelta = PMU_MI_CM_LIMIT_10UA*0.95;
	}
	else {
		Idelta = PMU_MI_CM_LIMIT_10UA;
	}
	ddp->WaitmSec (5);
	int loopList[] = { -1000000, -900000, -100000, 0, 100000, 600000, 5400000, 6000000 };
	int numLoop = sizeof(loopList) / sizeof(loopList[0]);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopVuV = loopList[idx];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_10UA, loopV);
		ddp->WaitmSec (100);
		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE_10UA;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		PMUmeasI[0] = measured_current_ave/(double)NUM_AVERAGE_10UA;
		testID = 12000000 + loopVuV;
		testPassed &= tester->DLog(testID, "PMU MeasureI CM", PMUmeasI[0], -Idelta, Idelta, U_nA,"+/- 10 uA", slot, 0);
	}

	// +/- 100 uA
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Idelta = PMU_MI_CM_LIMIT_100UA*0.95;
	}
	else {
		Idelta = PMU_MI_CM_LIMIT_100UA;
	}
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_100UA, 0.0);
	ddp->WaitmSec (10);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopVuV = loopList[idx];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		ddp->WaitmSec(100);
		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		PMUmeasI[0] = -measured_current_ave/(double)NUM_AVERAGE;
		testID = 22000000 + loopVuV;
		testPassed &= tester->DLog(testID, "PMU MeasureI CM", PMUmeasI[0], -Idelta, Idelta, U_nA,"+/- 100 uA",slot, 0);
	}

	// +/- 1 mA
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Idelta = PMU_MI_CM_LIMIT_1MA*0.95;
	}
	else {
		Idelta = PMU_MI_CM_LIMIT_1MA;
	}
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_1MA, 0.0);		// was force 5V
	ddp->WaitmSec (5);
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopVuV = loopList[idx];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		ddp->WaitmSec(5);
		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		PMUmeasI[0] = -measured_current_ave/(double)NUM_AVERAGE;
		testID = 32000000 + loopVuV;
		testPassed &= tester->DLog(testID, "PMU MeasureI CM", PMUmeasI[0], -Idelta, Idelta, U_mA,"+/- 1 mA",slot, 0);
	}

	// +/- 40 mA
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		Idelta = PMU_MI_CM_LIMIT_40MA*0.95;
	}
	else {
		Idelta = PMU_MI_CM_LIMIT_40MA;
	}
	ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, 0.0);		// force 5V
	for (int idx = 0; idx < numLoop; idx++)
	{
		loopVuV = loopList[idx];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		ddp->WaitmSec( 5 );
		measured_current_ave = 0.0;
		for (i=0;i<NUM_AVERAGE;i++) {
			ddp->PMUMeasure (DDP_CH_1, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		PMUmeasI[0] = -measured_current_ave/(double)NUM_AVERAGE;
		testID = 42000000 + loopVuV;
		testPassed &= tester->DLog(testID, "PMU Measure I CM", PMUmeasI[0], -Idelta, Idelta, U_mA,"+/- 40 mA",slot, 0);
	}

	ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_10UA, 0);					// pmu force 0uA
	ddp->WaitmSec(5);
	// Clean Up
	ddp->ClearRelays(); 
	sba->DisconnectDVM();

	return testPassed;

} // end PMU_Measure_I_CM_Test()

BOOL Pin_CMP_Test ( int slot )
{
  BOOL				testPassed = TRUE;
  char				buff[128], ChanNum[128];
  unsigned short	ddpCompValueHigh[1], ddpCompValueLow[1];
	int             pinN, i, j, tResult;
	int             loopVuV;
	int             testID;
	double          loopV;
	double          COMPinc;
	double          compOffset;
	double          compV;

    tester->DLogTestTitle("dpc_vrf: Pin CMP");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN1 = pmu_info->first_channel_num;

	if (tester->GetModeVarBool ("FactoryTestMode")) {
		COMPinc = COMP_VOLT_INC;
		compOffset = COMP_DELTA_V*FACTORY_MODE_CORRECTION;
	}
	else {
		COMPinc = COMP_VOLT_INC;
		compOffset = COMP_DELTA_V;
	}
	sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	ddp->ClearRelays();
	// Connect Driver, BUS and CAL BUS High/Low for ALL channels
	ddp->PinRelay (ALLPINS, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay (ALLPINS, DDP_DUT_CONNECT, DDP_RELAY_OPEN);
	ddp->PinRelay (ALLPINS, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay (ALLPINS, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay (ALLPINS, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	g_pmu->close_local_ground_sense(slot);
	//ovi->SetRelays(g_firstOviBoard, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, PMU_CHAN1);
	//ovi->SetVoltage  ( g_firstOviBoard, 1, 5.0, 0.001, -0.001, OVI_RANGE_5MA );
	g_pmu->force(slot, PMU_CHAN1, 5.0, 16.0, 0.001, 5e-3, DcvPmu::ForceVoltage);
	ddp->SetRef (OUTPUTS, DDP_VOL, 0.0);
	ddp->SetRef (OUTPUTS, DDP_VOH, 7.0);
	ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
	ddp->SetUserPinControl (OUTPUTS, DDP_DATA_HIGH);
	ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_OFF);
    sba->ConnectDVMVoltage(g_sbaSlot);
//	sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_V);
	ddp->WaitmSec (5);
	//ovi->GateOn(g_firstOviBoard, 1);
	g_pmu->gate_on(slot, PMU_CHAN1);
	ddp->WaitmSec (5);
	ddp->GetCompLow( OUTPUTS, ddpCompValueLow);
	ddp->GetCompHigh(OUTPUTS, ddpCompValueHigh);
	sprintf (buff, "All Pins");
	testPassed &= tester->DLog(0, "CMP VOL initial state", ddpCompValueLow[0],  0, 0, U_HEX16, buff, slot, 0);
	testPassed &= tester->DLog(1, "CMP VOH initial state", ddpCompValueHigh[0], 0, 0, U_HEX16, buff, slot, 0);

	// Find the Thresholds, Positive, per pin
	// for (point = 1, loopV =-1.4;loopV<7.0;loopV+=1.7, point++)
	int loopList[] = { -1400000, -1260000, -140000, 0, 700000, 6300000, 7000000 };
	int numLoop = sizeof(loopList) / sizeof(loopList[0]);
	for (int point = 0; point < numLoop; point++)
	{
		loopVuV = loopList[point];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		// Set Vin
		//ovi->SetVoltage (g_firstOviBoard, 1, loopV, 0.001, -0.001, OVI_RANGE_5MA);
		g_pmu->force(slot, PMU_CHAN1, loopV, 10.0, 0.001, 5e-3, DcvPmu::ForceVoltage);
		// Set Voh
		ddp->SetRef (OUTPUTS, DDP_VOH, loopV+COMPinc);	// Set initial Voh above Vin
		ddp->WaitmSec (5);
		ddp->GetCompHigh(OUTPUTS, ddpCompValueHigh);
		sprintf (buff, "Point %d", point + 1);
		testID = 12000000 + loopVuV;
		testPassed &= tester->DLog(testID, "CMP VOH Trigger", ddpCompValueHigh[0], 0, 0, U_HEX16, buff, slot, 0);
		for(pinN=1;pinN<=16;pinN++) {
			sprintf (ChanNum,"%d",pinN);
			ddp->SetRef (ChanNum, DDP_VOH, loopV);	// Voh
			ddp->WaitmSec (5);
			ddp->GetCompHigh(ChanNum, ddpCompValueHigh);
			compV = loopV-COMPinc;
			for (i=0;i<=21;i++) {
				compV += 0.01;
				//ovi->SetVoltage (g_firstOviBoard, 1, compV, 0.001, -0.001, OVI_RANGE_5MA);
				g_pmu->force(slot, PMU_CHAN1, compV, 16.0, 0.001, 5e-3, DcvPmu::ForceVoltage);
				ddp->WaitmSec (5);
				ddp->GetCompHigh(ChanNum, ddpCompValueHigh);
				tResult = 0;
				for (j = 0;j < 50;j ++) {
					ddp->GetCompHigh(ChanNum, ddpCompValueHigh);
					if (ddpCompValueHigh[0])
						tResult ++;
				}
				if (tResult > 45)
					break;
			}
			testID = 22000000 + loopVuV;
			testPassed &= tester->DLog(testID, "CMP VOH", compV, loopV-(COMP_DELTA_V+PIN_V_OFFSET), loopV+(COMP_DELTA_V+PIN_V_OFFSET), U_V, buff, slot, pinN);
		}	// Test Next Pin
	}

	// Test Vol
	ddp->SetRef (OUTPUTS, DDP_VOH, 7.0);
	ddp->SetRef (OUTPUTS, DDP_VOL, -1.4);
	//ovi->SetVoltage  ( g_firstOviBoard, 1, -1.4, 0.001, -0.001, OVI_RANGE_5MA );
	g_pmu->force(slot, PMU_CHAN1, -1.4, 16.0, 0.001, 5e-3, DcvPmu::ForceVoltage);
	// Find the Thresholds, Positive, 10 points per pin
	// for (point = 1, loopV =-1.4;loopV<7.0;loopV+=1.7, point++)
	for (int point = 0; point < numLoop; point++)
	{
		loopVuV = loopList[point];
		loopV = static_cast<double>(loopVuV) * 1e-6;
		// Set Vin
		//ovi->SetVoltage (g_firstOviBoard, 1, loopV, 0.001, -0.001, OVI_RANGE_5MA);
		g_pmu->force(slot, PMU_CHAN1, loopV, 10.0, 0.001, 5e-3, DcvPmu::ForceVoltage);
		// Set Vol
		ddp->SetRef (OUTPUTS, DDP_VOL, loopV+COMPinc);	// Set initial Voh above Vin
		sprintf (buff, "Point %d", point + 1);
		for(pinN=1;pinN<=16;pinN++) {
			sprintf (ChanNum,"%d",pinN);
			ddp->SetRef (ChanNum, DDP_VOL, loopV);	// Vol
			ddp->WaitmSec (5);
			//g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, 0.0001);
			//ddp->WaitmSec(10);
			//g_dcv_meter->make_meter_measurement(measV);
			ddp->GetCompLow(ChanNum, ddpCompValueLow);
			compV = loopV+COMPinc;
			for (i=0;i<=21;i++) {
				compV -= 0.01;
				//ovi->SetVoltage (g_firstOviBoard, 1, compV, 0.001, -0.001, OVI_RANGE_5MA);
				g_pmu->force(slot, PMU_CHAN1, compV, 16.0, 0.001, 5e-3, DcvPmu::ForceVoltage);
				ddp->WaitmSec (5);
				//g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, 0.0001);
				//ddp->WaitmSec (10);
				//g_dcv_meter->make_meter_measurement(measV);
				ddp->GetCompHigh(ChanNum, ddpCompValueLow);
				tResult = 0;
				for (j = 0;j < 50;j ++) {
					ddp->GetCompLow(ChanNum, ddpCompValueLow);
					if (ddpCompValueLow[0])
						tResult ++;
				}
				if (tResult > 45)
					break;
			}
			testID = 42000000 + loopVuV;
			testPassed &= tester->DLog(testID, "CMP VOL", compV, loopV-(COMP_DELTA_V+PIN_V_OFFSET), loopV+(COMP_DELTA_V+PIN_V_OFFSET), U_V, buff,slot, pinN);
		}
	}

	// clean up
	//ovi->GateOff(g_firstOviBoard, 1);
	g_pmu->gate_off(slot, PMU_CHAN1);
	ddp->WaitmSec(5);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_OPEN);
	g_pmu->open_local_ground_sense(slot);
	//ovi->SetRelays(g_firstOviBoard, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, PMU_CHAN1);
	ddp->ClearRelays();

	return testPassed;

} // end Pin_CMP_Test()

BOOL Pin_Force_V_Test ( int slot )
{
  BOOL		testPassed = TRUE;
  char		ChanNum[128];
	double    ddpOffset;
	double    maxDriveCurrP;
	double    loopV;
	double    measV;
	int       fvDDPinc;
  double	PMUmeasI[1];
	int       pinN;
	int       loopVuV;
	int       testID;

    tester->DLogTestTitle("dpc_vrf: Pin ForceV");

	ddp->ClearRelays();
	if (tester->GetModeVarBool ("FactoryTestMode")) {
		fvDDPinc = PIN_FORCE_VOLT_INC_IN_UV;
		ddpOffset = PIN_V_OFFSET*FACTORY_MODE_CORRECTION;
		maxDriveCurrP = PIN_DRIVE_I_MAX_P*FACTORY_MODE_CORRECTION;
	}
	else {
		fvDDPinc = static_cast<int>(PIN_FORCE_VOLT_INC_IN_UV * 2.5);
		ddpOffset = PIN_V_OFFSET;
		maxDriveCurrP = PIN_DRIVE_I_MAX_P*FACTORY_MODE_CORRECTION;
	}
	ddp->SetRef (ALLPINS, DDP_VIH, 7.0);
	ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_ON);
	ddp->SetUserPinControl(ALLPINS, DDP_LOAD_OFF);
	ddp->SetUserPinControl(ALLPINS, DDP_DATA_LOW);

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	tester->WaitmSec(10);
    sba->ConnectDVMVoltage(g_sbaSlot);

	for(pinN=1;pinN<=16;pinN++) {
		ddp->ClearRelays();
		ddp->ClearUserPinControl(ALLPINS);
		sprintf (ChanNum,"%d",17-pinN);
		//*** Connect ddp to the cal bus ***************
		ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);		
		ddp->WaitmSec(5);
		//*******************************************************************
		//************************* DDP Drive Current Negative **************
		//*******************************************************************
		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		ddp->PMUSetMeasureI (ChanNum, DDP_I_RANGE_40MA, 0.0);			
		ddp->WaitmSec( 10 );
		ddp->PMUSetMeasureV (ChanNum, DDP_I_RANGE_10UA, 0);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
		testID = 10000000;
		//********************************************************************
		// for(loopV=-2.0;loopV<=7.0;loopV+=fvDDPinc)
		int loopList[] = { -2000000, -1800000, -200000, 0, 700000, 6300000, 7000000 };
		int numLoop = sizeof(loopList) / sizeof(loopList[0]);
		for (int idx = 0; idx < numLoop; idx++)
		{
			loopVuV = loopList[idx];
			loopV = static_cast<double>(loopVuV) * 1e-6;
			ddp->SetRef (ChanNum,  DDP_VIL, loopV);	// driver low level
			ddp->WaitmSec(5);
			g_dcv_meter->make_meter_measurement(measV);
			testID = 22000000 + loopVuV;
			testPassed &= tester->DLog(testID, "VIL ", measV, loopV-ddpOffset, loopV+ddpOffset, U_V, NULL, slot, 17-pinN);
		}
	}
	ddp->SetUserPinControl(ALLPINS, DDP_DATA_HIGH);
	for(pinN=1;pinN<=16;pinN++) {
		sprintf (ChanNum,"%d",17-pinN);
		ddp->SetRef (INPUTS,  DDP_VIH, 4.0);	// driver high level
		//*******************************************************************
		//************************* DDP Drive Current Positive **************
		//*******************************************************************
		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		ddp->PMUSetMeasureI (ALLPINS, DDP_I_RANGE_40MA, 2.0);			
		ddp->WaitmSec(5);
		ddp->PMUMeasure (DDP_CH_1, PMUmeasI);								// PMU Measure current
		ddp->PMUSetMeasureV (ALLPINS, DDP_I_RANGE_10UA, 0);				// pmu force current
		ddp->OnePinRelay (ALLPINS, pinN, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
		testID = 30000000;
		testPassed &= tester->DLog(testID, "DDP Max Drive I", PMUmeasI[0], maxDriveCurrP*2, maxDriveCurrP, U_A, NULL, slot, 17-pinN);
		//********************************************************************
		ddp->SetRef (OUTPUTS, DDP_VIL, -2.0);
		// for(loopV=-1.0;loopV<=7.0;loopV+=fvDDPinc)
		int loopList[] = { -1000000, -900000, -100000, 0, 700000, 6300000, 7000000 };
		int numLoop = sizeof(loopList) / sizeof(loopList[0]);
		for (int idx = 0; idx < numLoop; idx++)
		{
			loopVuV = loopList[idx];
			loopV = static_cast<double>(loopVuV) * 1e-6;
			ddp->SetRef (INPUTS,  DDP_VIH, loopV);	// driver high level
			ddp->WaitmSec( 10 );
			g_dcv_meter->make_meter_measurement(measV);
			testID = 42000000 + loopVuV;
			testPassed &= tester->DLog(testID, "DDP VIH", measV, loopV-ddpOffset, loopV+ddpOffset, U_V, NULL, slot, 17-pinN);
		}
	}
	ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_OFF);
	// Clean Up
	ddp->ClearRelays(); 
	sba->DisconnectDVM();
	return testPassed;

} // end Pin_Force_V_Test()

BOOL Pin_Force_I_Test ( int slot )
{
  BOOL		testPassed = TRUE;
  char		ChanNum[128];
	int     pinN;
	double  maxDriveCurrN;
	double  loopI;
	double  measI;
	int     loopI_uA;
	int     testID;
	int     Idelta_uA;

    tester->DLogTestTitle("dpc_vrf: Pin ForceI");

	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN2 = pmu_info->first_channel_num+1;

		if (tester->GetModeVarBool ("FactoryTestMode")) {
			Idelta_uA = LOADCURDDP_INC_IN_UA_FACTORY;
			maxDriveCurrN = PIN_DRIVE_I_MAX_N*FACTORY_MODE_CORRECTION;
		}
		else {
			Idelta_uA = LOADCURDDP_INC_IN_UA;
			maxDriveCurrN = PIN_DRIVE_I_MAX_N;
		}
		sba->DisconnectDVM();
//		sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
		ddp->ClearRelays();
		Set_Meter_Config_DDP(DDP_I_RANGE_40MA);	
		//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	g_pmu->close_local_ground_sense(slot);
		//ovi->SetRelays(g_firstOviBoard, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(slot, PMU_CHAN2);
        sba->ConnectDVMCurrent(g_sbaSlot);
        sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_CAL,  SBA_RELAY_OPEN);
        sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE);
//		sba->SetBusRelays(g_sbaSlot, 0xFEED);

		// Test IOH @ Vc < Vo (0 < 7), OVI keeps Vo = 7.0
		//ovi->SetVoltage  (g_firstOviBoard, 1, 7.0, 1.0, -1.0, OVI_RANGE_1A );
	g_pmu->force(slot, PMU_CHAN2, 7.0, 16.0, 1.0, 1.0, DcvPmu::ForceVoltage);
		ddp->SetRef (OUTPUTS, DDP_VC, 0.0);
		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_HIGH);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
		ddp->WaitmSec(5);
		ddp->SetRef (OUTPUTS, DDP_IOL, 1e-3);
		for(pinN=1;pinN<=16;pinN++) {
			sprintf (ChanNum,"%d",17-pinN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
			//ovi->GateOn(g_firstOviBoard, 1);
		g_pmu->gate_on(slot, PMU_CHAN2);	// prevent hot-switching of relays
			ddp->WaitmSec(5);
			//IOH loop 
			// for(loopI=25e-3;loopI>=1e-3;loopI-=Idelta)
			int loopList[] = { 25000, 22600, 2500, 1000 };
			int numLoop = sizeof(loopList) / sizeof(loopList[0]);
			for (int idx = 0; idx < numLoop; idx++)
			{
				loopI_uA = loopList[idx];
				loopI = static_cast<double>(loopI_uA) * 1e-6;
				ddp->SetRef (ChanNum, DDP_IOH, loopI);
				ddp->WaitmSec(5);
				g_dcv_meter->make_meter_measurement(measI);
				testID = 100000 + loopI_uA;
				testPassed &= tester->DLog(testID, "Pin IOH", measI, loopI-(maxDriveCurrN+loopI*0.005), loopI+(maxDriveCurrN+loopI*0.005), U_A, NULL, slot, 17-pinN);
			}
			//ovi->GateOn(g_firstOviBoard, 1);
		g_pmu->gate_off(slot, PMU_CHAN2);	// prevent hot-switching of relays
			ddp->WaitmSec(5);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_ABUS1_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);
			ddp->WaitmSec(5);
		}

		// Test IOL @ Vc > Vo (7 > 0), OVI keeps Vo = 0.0
		ddp->ClearRelays();
		//ovi->SetVoltage  (g_firstOviBoard, 1, 0.0, 1.0, -1.0, OVI_RANGE_1A );
	g_pmu->force(slot, PMU_CHAN2, 0.0, 16.0, 1.0, 1.0, DcvPmu::ForceVoltage);
		ddp->SetRef (OUTPUTS, DDP_VC,  7.0);
		ddp->SetRef (OUTPUTS, DDP_IOH, 1e-3);
		ddp->WaitmSec(5);
		for(pinN=1;pinN<=16;pinN++) {
			sprintf (ChanNum,"%d",17-pinN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_ABUS1_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
			ddp->WaitmSec(5);
			//ovi->GateOn(g_firstOviBoard, 1);
		g_pmu->gate_on(slot, PMU_CHAN2);	// prevent hot-switching of relays
			ddp->WaitmSec(5);
			//IOL loop
			// for(loopI=25e-3;loopI>=1e-3;loopI-=Idelta)
			int loopList[] = { 25000, 22600, 2500, 1000 };
			int numLoop = sizeof(loopList) / sizeof(loopList[0]);
			for (int idx = 0; idx < numLoop; idx++)
			{
				loopI_uA = loopList[idx];
				loopI = static_cast<double>(loopI_uA) * 1e-6;
				ddp->SetRef (ChanNum, DDP_IOL, loopI); 
				ddp->WaitmSec(5);
				g_dcv_meter->make_meter_measurement(measI);
				testID = 200000 + loopI_uA;
				testPassed &= tester->DLog(testID, "Pin IOL", measI, -loopI-(maxDriveCurrN+loopI*0.005), -loopI+(maxDriveCurrN+loopI*0.005), U_A, NULL, slot, 17-pinN);
			}
			//ovi->GateOn(g_firstOviBoard, 1);
		g_pmu->gate_off(slot, PMU_CHAN2);	// prevent hot-switching of relays
			ddp->WaitmSec(5);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_ABUS1_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);
			ddp->WaitmSec(5);
	}

	// clean-up
	//ovi->GateOff(g_firstOviBoard, 1);
	g_pmu->gate_off(slot, PMU_CHAN2);
	ddp->WaitmSec(5);
	//ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_OPEN);
	g_pmu->open_local_ground_sense(slot);
	ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_OFF);
	ddp->ClearRelays();
	//ovi->SetRelays(g_firstOviBoard, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(slot, PMU_CHAN2);
    sba->DisconnectDVM();
    sba->SetCalBusRelay(g_sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN);

	return testPassed;

} // end Pin_Force_I_Test()

BOOL Pin_ALComm_Test ( int slot )
{
	BOOL    testPassed = TRUE;
	int     pinN;
	double  ddpOffset;
	double  loopV;
	double  measV;
	int     alcDDPinc;
	int     testID;
	int     loopVuV;

    tester->DLogTestTitle("dpc_vrf: Pin ALComm");

	if (tester->GetModeVarBool ("FactoryTestMode")) {
		alcDDPinc = ALCDDP_INC_IN_UV_FACTORY;
		ddpOffset = PIN_V_OFFSET*FACTORY_MODE_CORRECTION;
	}
	else {
		alcDDPinc = ALCDDP_INC_IN_UV;
		ddpOffset = PIN_V_OFFSET;
	}
	sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	ddp->ClearRelays();
	ddp->ClearUserPinControl(ALLPINS);

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 0.0001);
	tester->WaitmSec(10);
	sba->ConnectDVMVoltage(g_sbaSlot);

//	sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_V);
	ddp->SetRef (OUTPUTS, DDP_IOL, 10e-3);	// 10mA sink current
	ddp->SetRef (OUTPUTS, DDP_IOH, 10e-3);	// 10mA source current
	ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_OFF);
	ddp->SetUserPinControl(ALLPINS, DDP_LOAD_ON);
	ddp->OnePinRelay (ALLPINS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
	ddp->WaitmSec(10);
	for(pinN=1;pinN<=16;pinN++) {
		//*** Connect ddp to the cal bus ***************
		ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		// for(loopV=-1.5;loopV<=7.0;loopV+=alcDDPinc)
		int loop_V[] = {-1500000, -1350000, -150000, 0, 700000, 6300000, 7000000 }; // in uV
		int numLoop = sizeof(loop_V) / sizeof(loop_V[0]);
		for (int idx = 0; idx < numLoop; idx++)
		{
			loopVuV = loop_V[idx];
			loopV = static_cast<double>(loopVuV) * 1e-6;
			ddp->SetRef (OUTPUTS, DDP_VC,  loopV);	// commutate voltage
			tester->WaitmSec(10);
			g_dcv_meter->make_meter_measurement(measV);
			testID = 2000000 + loopVuV;
			testPassed &= tester->DLog(testID, "DDP VComm", measV, loopV-ddpOffset, loopV+ddpOffset, U_V, NULL, slot, 17-pinN);
		}
		ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
	}
	sba->DisconnectDVM();
	ddp->ClearRelays();

	return testPassed;

} // end Pin_ALComm_Test()

BOOL Pin_Leakage_Test ( int slot )
{
  BOOL		testPassed=TRUE;
	int     pinN;
	int     testID = 10000;
  double	measI, maxLeakDDP;

    tester->DLogTestTitle("dpc_vrf: Pin Leakage");

	sba->DisconnectDVM();
//	sba->SetBusRelays(g_sbaSlot, BUS_RELAYS_OFF);
	ddp->ClearRelays(); 
	ddp->ClearUserPinControl(ALLPINS);
	Set_Meter_Config_DDP(DDP_I_RANGE_10UA);
	sba->ConnectDVMCurrent(g_sbaSlot);
// 	sba->SetBusRelays(g_sbaSlot, DMM_MEASURE_I);
	ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_OFF);
	ddp->SetUserPinControl(ALLPINS, DDP_LOAD_OFF);
	ddp->OnePinRelay (ALLPINS, 1, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
	maxLeakDDP = MAXLEAKDDP;
	if (tester->GetModeVarBool ("FactoryTestMode"))
		maxLeakDDP *= 1.0;
	for(pinN=1;pinN<=16;pinN++) {
		//*** Connect ddp to the cal bus ***************
		ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->WaitmSec( 10 );
		g_dcv_meter->make_meter_measurement(measI);
		testPassed &= tester->DLog(testID, "DDP Leakage", measI, -MAXLEAKDDP, MAXLEAKDDP, U_A, NULL, slot, 17-pinN);
		ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
	}
	sba->DisconnectDVM();
	ddp->ClearRelays();

	return testPassed;

} // end Pin_Leakage_Test()

void dd_DC_init (void)
{
	// Set up the levels, delays and formats
	delay_func_setup();                 // set the clocks and delays
	level_func_setup();                 // set the drive, compare, load levels
	ddp->Format (OUTPUTS, DDP_NRZ);     // set non-return to zero format
    // Disable keepalive
	ddp->KeepAliveTset (TSET1);         // Assign keep alive tset = 1
	ddp->KeepAliveDisable(ALLPINS);     // Disable keep alive
	ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous
    ddp->ClearRelays();						// Open all relays
    ddp->ClearFails();						// Clear all failures
    ddp->ClearUserPinControl (OUTPUTS);
} // dd_DC_init

void Connect_Comp_Pin ( int pinN )
{
	ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
	ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
}

void Disconnect_Comp_Pin ( int pinN )
{
	ddp->OnePinRelay (ALLPINS, pinN, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
	ddp->OnePinRelay (ALLPINS, pinN, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
	ddp->OnePinRelay (ALLPINS, pinN, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
}


static void Set_Meter_Config_DDP(DDP_PMU_I_RANGE I_Rng)
{
    switch (I_Rng) 
    {
    case DDP_I_RANGE_100UA: //OVI_RANGE_50UA:
	case DDP_I_RANGE_10UA:  //OVI_RANGE_5UA:
    	/* 1mA Rng Mid Res 5.5 */
		g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_1_MILLI_I, DcvMeter::DCVM_FAST_RATE, 1e-8);
		ddp->WaitmSec(10);
		return;

    case 	DDP_I_RANGE_1MA:   //OVI_RANGE_5MA:
    	/* 10mA Rng Mid Res 5.5 */
		g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_10_MILLI_I, DcvMeter::DCVM_FAST_RATE, 1e-7);
		ddp->WaitmSec(10);
		return;

    case 	DDP_I_RANGE_40MA:  //OVI_RANGE_50MA:
		/* 100mA Rng Mid Res 5.5 */
		g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, DcvMeter::DCVM_100_MILLI_I, DcvMeter::DCVM_FAST_RATE, 1e-6);
		ddp->WaitmSec(10);
		return;

    case 	DDP_I_RANGE_UNDEF:
	default:
		return;
    }
} // end Set_Meter_Config_DDP()


void delay_func_setup (void)
{
	/////////////////////////////////////////////////////////////////////////////
	// Since each driver is connected directly to its comparator, We can test a 
	// driver to it's own comparator by setting up the test pattern to drive for 
	// 2 periods while we compare on the second period. 
	//	
	// To do this, we must keep the driver "on" for 2 periods during 
	// period N using 1 tset and compare on period N+1 using another tset.	During 
	// the compare period, we must set the driver enable time after the compare 
	// window because the driver will tri-state at the driver enable time during 
	// the compare period.
	//
	// The period and edge delays are programmed as shown below:
	//
	//				   T0					T0					T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  | 
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|_________
	// Drive_Data  _______|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window _______|~~|_________________________________
	//
	// Tset2 Compare Period
	// Driver_En   ___________________|~~|_________________|~~|___
	// Drive_Data  ___________________|~~|_________________|~~|___
	// Compare_Window __________|~~|_________________|~~|_________

	// Set up the clocks 
		ddp->C0Clock (TSET1, 7);			  // Set C0 = 7 mclk periods
		ddp->C0Clock (TSET2, 7);			 
		ddp->T0Clock (TSET1, 1);			  // Set T0 = 7 mclk periods
		ddp->T0Clock (TSET2, 1);			  
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*11);
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*7);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3);

	// Set up Compare period with TSET 2
		// Drive Enable Window: start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_HIZ, (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6);
		// Drive Data Window:	start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,   (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6);
		// Compare Window: start = 3mclk's, width = 1mclk's; stop = 4mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*3, (1/MCLK_FREQ)*4);

} // end delay_func_setup()

void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef (INPUTS,  DDP_VIL, 0.0);	// driver low level
		ddp->SetRef (INPUTS,  DDP_VIH, 4.0);	// driver high level
		ddp->SetRef (OUTPUTS, DDP_VOL, 1.5);	// comparator low level
		ddp->SetRef (OUTPUTS, DDP_VOH, 3.0);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef (OUTPUTS, DDP_IOL, 4e-3);	// 4mA sink current
		ddp->SetRef (OUTPUTS, DDP_IOH, 4e-3);	// 4mA source current
		ddp->SetRef (OUTPUTS, DDP_VC,  2.0);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (OUTPUTS, DDP_VS,4);		// 

} // end level_func_setup()

void dd_init (void)
{

	// Set up the levels, delays and formats
	delay_func_setup(); 				// set the clocks and delays
	level_func_setup(); 				// set the drive, compare, load levels
	ddp->Format (OUTPUTS, DDP_NRZ); 	// set non-return to zero format
	
	// Disable keepalive
	ddp->KeepAliveTset (TSET1); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable(ALLPINS); 	// Disable keep alive
	ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous
   
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures

	ddp->ClearUserPinControl (OUTPUTS);

} // end dd_init()

