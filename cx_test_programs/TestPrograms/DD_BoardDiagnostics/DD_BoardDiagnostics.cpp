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
#include "DD_BoardDiagnostics.h"
#include "TDS510A.h"
#include "i_square_c.h"
#include "DigAcCal.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

double gMclk = 100 * 1e6;


DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}


struct statsForNsamples
{	
	float	absoluteMinOfNReadings;
	float	absoluteMaxOfNReadings;
	float	meanOfNReadings;
	float	stanDardDeviationOfNreadings;
	float	jitterOfreadings; // only calculated by Wavecrest
	int		numSamples;
	double	bestfitline;
	double	diff;
	double	sd;
};

struct histoData
{
	double min, max, range, mean, sd, binSpacing; 
};


void initLevels (void);
void initDelays (void);
void initPatternProperties(void);
void Stats(double data[], int samples, statsForNsamples *statResults);
void CalcBestFitLine (double dataInSet[][2], double bestFitLine[][2], double diffLine[][2] , unsigned int numpoints, 
					  double * bout, double * mout);
void HistogramConverter (double dataSetIn[], int numDataItems, int numbins, int binDataout[], double binMarkers[], histoData *AuxDataOut);

extern "C" TESTAPP_API void INITIALIZE() 
{   
	//Test Program Start 

	char fpath[128];
	int i=0;
	int driver_status= 1;
	char buf[128];

	int dpc_SLOT= tester->GetGParmInt("dpc_slot");
	STISTATUS DDP_Status;

	int unit, pin;
	ddp->GetUnitMap(1, dpc_SLOT, &unit);
			if ( unit > 0 )
				ddp->UnMapPinCard(1, unit);
	
	DDP_Status = ddp->MapPinCard(1, dpc_SLOT);

	if (DDP_Status != 0) 
	{	sprintf (buf, "MapPinCard Failed in SLOT %d, code 0x%x", dpc_SLOT,DDP_Status);
		TraceMessage (buf, MESSAGE_TYPE_FATAL);
	}
    
	for (i = 0; i < 16;i++){
	ddp->DutPin(1,dpc_SLOT,i+1, &pin);
	if ( pin > 0 ) 	ddp->UnMapDutPin(1, pin);
	driver_status = ddp->MapDUTPin (i+1, dpc_SLOT, i+1);
	} // for i	

	GetFilePath("DD_BoardDiagnostics_pattern.do", fpath);
	ddp->PatternLoad (fpath);
	ddp->PatternCurrent (fpath);
	
	GetFilePath("TMUCharacter.do", fpath);
	ddp->PatternLoad (fpath);

	initLevels();
	initDelays();    // Start writing your test program here.
}

extern "C" TESTAPP_API void ADJUST_PIN_LEVELS() 
{	

	double voh, vol, vih, vil, ioh, iol, vc;
	bool ac_cal_flag = false;

	voh = tester->GetParmFloat("VOH");
	vol = tester->GetParmFloat("VOL");
	vih = tester->GetParmFloat("VIH");
	vil = tester->GetParmFloat("VIL");
	ioh = tester->GetParmFloat("IOH_IN_mA") * 1e-3;
	iol = tester->GetParmFloat("IOL_IN_mA") * 1e-3;	
	vc = tester->GetParmFloat("VCommutate");

	ddp->SetRef(ALLPINS, DDP_VIL, vil, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VIH, vih, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VOH, voh, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VOL, vol, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_IOH, ioh, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_IOL, iol, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VC, vc, DC_CAL_FLAG);

	tester->WaitmSec(2);
}

extern "C" TESTAPP_API void SET_PIN_STATE() 
{
	int state_driver_data = tester->GetParmBool("STATE_DRIVER_DATA"); 
	int state_driver_on = tester->GetParmBool("STATE_DRIVER_ON"); 
	int state_load_on = tester->GetParmBool("STATE_LOAD_ON"); 
	
	if (state_driver_data)
		ddp->SetPatternPinControl(ALLPINS, DDP_DATA_HIGH); else		ddp->SetPatternPinControl(ALLPINS, DDP_DATA_LOW);
	
	if (state_driver_on)
		ddp->SetPatternPinControl(ALLPINS, DDP_DRIVER_ON); else		ddp->SetPatternPinControl(ALLPINS, DDP_DRIVER_OFF);
	
	if (state_load_on)
		ddp->SetPatternPinControl(ALLPINS, DDP_LOAD_ON); else		ddp->SetPatternPinControl(ALLPINS, DDP_LOAD_OFF);

}

extern "C" TESTAPP_API void OPEN_ALL_PIN_CARD_RELAYS() 
{   	ddp->PinRelayState( ALLPINS, DDP_IDLE);
}

extern "C" TESTAPP_API void OPERATE_PE_RELAYS() 
{  
	int pinToEffect = tester->GetParmInt("PIN_TO_EFFECT_USE_16_FOR_ALL")+1;
	int contactState = tester->GetParmBool("CONTACT_STATE");

	if (pinToEffect >= 16 || pinToEffect <=-1)
	{	ddp->PinRelay(ALLPINS, DDP_DRIVER_CONNECT, (DDP_RELAY_STATE) contactState);
	}
	else
	{	ddp->OnePinRelay(ALLPINS, pinToEffect, DDP_DRIVER_CONNECT, (DDP_RELAY_STATE) contactState);
	}		
}

extern "C" TESTAPP_API void OPERATE_DUT_RELAYS() 
{
	int pinToEffect = tester->GetParmInt("PIN_TO_EFFECT_USE_16_FOR_ALL")+1;
	int contactState = tester->GetParmBool("CONTACT_STATE");

	if (pinToEffect >= 16 || pinToEffect <=-1)
	{	ddp->PinRelay(ALLPINS, DDP_DUT_CONNECT, (DDP_RELAY_STATE) contactState);
	}
	else
	{	ddp->OnePinRelay(ALLPINS, pinToEffect, DDP_DUT_CONNECT, (DDP_RELAY_STATE) contactState);
	}		
}


extern "C" TESTAPP_API void OPERATE_PMU_CHANNEL_RELAYS() 
{   
	int pinToEffectExclusive = tester->GetParmInt("PIN_TO_EFFECT_EXCLUSIVE")+1;
	int contactState = tester->GetParmBool("CONTACT_STATE");
	for (int i=1; i< 16; i++)
		ddp->OnePinRelay(ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_OPEN);

	ddp->OnePinRelay(ALLPINS, pinToEffectExclusive, DDP_BUS_CONNECT, (DDP_RELAY_STATE) contactState);
}

extern "C" TESTAPP_API void OPERATE_PMU_BUS_RELAY() 
{   
	int contactState = tester->GetParmInt("CONTACT_STATE");
	ddp->PinRelay(ALLPINS, DDP_PMU_CONNECT, (DDP_RELAY_STATE) contactState);
}



extern "C" TESTAPP_API void PMU_MEASURE() 
{   
	int meas_type = tester->GetParmBool("MEAS_TYPE_TRUE_FVMI_FALSE_FIMV");
	int pmu_range = tester->GetParmInt("RANGE_0_10uA_1_100uA_2_1mA_3_40mA");
	double force_level = tester->GetParmFloat("FORCE_LEVEL") * 1e6;
	double results [1];
	char s_results[128];
	
	char s_Amps[] = "Amps";
	char s_Volts[] = "Volts";
	char * s_meas_units = 0;

	if (meas_type)
	{
			ddp->PMUSetMeasureV(ALLPINS, (DDP_PMU_I_RANGE) pmu_range, force_level, DC_CAL_FLAG);
			s_meas_units = s_Volts;
	}
	else
	{
			ddp->PMUSetMeasureI(ALLPINS, (DDP_PMU_I_RANGE) pmu_range, force_level, DC_CAL_FLAG);
			s_meas_units = s_Amps;
	}

	while (1)
	{	// USER HAS TO STOP THIS TEST
		tester->WaitmSec(500);
		ddp->PMUMeasure(ALLPINS, results, AC_CAL_FLAG);
		sprintf (s_results, "PMU reads %d %s", results[0], s_meas_units);
		TraceMessage (s_results, MESSAGE_TYPE_INFO, "ddpManufactureDebug");
	}
}

extern "C" TESTAPP_API void BURST_A_FORMAT()
{   
	int formatIs = tester->GetParmInt("BURST_0_NRZ_1_RZ_2_RO_3_CLK_4_HI_5_RC_6_CLKE_7_OFF");
	ddp->Format(ALLPINS, (DDP_FORMAT) formatIs);
	initPatternProperties();


	ddp->BurstEnableAt ("burst_a_format");
}

extern "C" TESTAPP_API void FORCE_IDLE() 
{   
    ddp->ClearUserPinControl(ALLPINS);
	ddp->ForceIdle();	
}

extern "C" TESTAPP_API void BURST_RZ_EXPECT_1() 
{  
	ddp->Format(ALLPINS, DDP_RZ);
	initDelays();
	initPatternProperties();
	ddp->BurstEnableAt ("burst_ones_expect_ones");
}

extern "C" TESTAPP_API void BURST_RZ_EXPECT_0() 
{ 
	ddp->Format(ALLPINS, DDP_RZ);
	initDelays();
	initPatternProperties();
	ddp->BurstEnableAt ("burst_ones_expect_zeros");
}


extern "C" TESTAPP_API void SET_MASTER_CLOCK() 
{
 	double in_mhz = tester->GetParmFloat("IN_MHZ") * 1e6;
	ddp->MasterClock(DDP_INTERNAL_CLOCK, in_mhz );
	gMclk = in_mhz;
}

extern "C" TESTAPP_API void SET_T0_C0_DIVIDERS() 
{   
	int use_T0_true_C0_false = tester->GetParmBool("USE_T0_TRUE_C0_FALSE"); 
	int c0_divider_value = tester->GetParmInt("C0_DIVIDER_VALUE");
	int t0_divider_value = tester->GetParmInt("T0_DIVIDER_VALUE");

	ddp->SetDutSite(TRUE);
	ddp->T0Clock("Tset1",t0_divider_value);
	ddp->C0Clock("Tset1",c0_divider_value);

	ddp->A0Clock(10); // c0_divider_value
	ddp->A1Clock(10);// c0_divider_value
		
	ddp->SyncAllClocks();

	if (use_T0_true_C0_false)  
		ddp-> ClockSelect (ALLPINS , DDP_T0); 
			else ddp-> ClockSelect (ALLPINS , DDP_C0);
}


extern "C" TESTAPP_API void CLEANUP() 
{
	ddp->PatternUnLoad ("DD_BoardDiagnostics_pattern.do");
}

void initPatternProperties (void)
{
	ddp->ForceIdle();
}


void initDelays (void)
{ 
/* Timing Chart

 // Timing chart not done yet
 BASE C0 = 5 T0 = 5
  
		
		  T0                       T0                       T0
	      C0   C0   C0   C0   C0   C0   C0   C0   C0   C0   C0   
	      :    :    :    :    :    :    :    :    :    :    :
	      0    5    10   15   20   25   30   35   40   45   50
Tset1	  |||||||||||||||||||||||||||||||||||||||||||||||||||
          :    :    :    :    :    :    :    :    :    :    :
HIZ       :|--------------------------------------|::::::::::
DRV       :|------------------------------|::::::::::::::::::
CMP       ::::::::::|----|:::::::::::::::::::::::::::::::::::
          :    :    :    :    :    :    :    :    :    :    :
          0    5    10   15   20   25   30   35   40   45   50
Tset2	  |||||||||||||||||||||||||||||||||||||||||||||||||||
          :    :    :    :    :    :    :    :    :    :    :
HIZ       :::::::::::::::::::::::::::::::::::::::::::::|--|::
DRV       :::::::::::::::::::::::::::::::::::::::::::::|--|::
CMP       :::::::::::::::::::::::::::|--|::::::::::::::::::::
          :    :    :    :    :    :    :    :    :    :    :
          0    5    10   15   20   25   30   35   40   45   50
Tset3	  |||||||||||||||||||||||||||||||||||||||||||||||||||
          :    :    :    :    :    :    :    :    :    :    :
HIZ       :::::::::::::::::::::::::::::::::::::::::::::|--|::
DRV       :::::::::::::::::::::::::::::::::::::::::::::|--|::
CMP       :::::::::::::::::::::::::::::::::::|--|::::::::::::
          :    :    :    :    :    :    :    :    :    :    :
          0    5    10   15   20   25   30   35   40   45   50
*/
	
	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 1 * (1/gMclk), AC_CAL_FLAG);
	ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 0 * (1/gMclk), 1 * (1/gMclk), AC_CAL_FLAG);
	ddp->Delays (ALLPINS, "Tset1", DDP_COMPARE, 0 * (1/gMclk), 1 * (1/gMclk), AC_CAL_FLAG);

	ddp->Delays (ALLPINS, "Tset2", DDP_HIZ, 23 * (1/gMclk), 28 * (1/gMclk), AC_CAL_FLAG);
	ddp->Delays (ALLPINS, "Tset2", DDP_DRIVE, 23 * (1/gMclk), 28 * (1/gMclk), AC_CAL_FLAG);
	ddp->Delays (ALLPINS, "Tset2", DDP_COMPARE, 3 * (1/gMclk), 5 * (1/gMclk), AC_CAL_FLAG);

	ddp->Delays (ALLPINS, "Tset3", DDP_HIZ, 23 * (1/gMclk), 28 * (1/gMclk), AC_CAL_FLAG);
	ddp->Delays (ALLPINS, "Tset3", DDP_DRIVE, 23 * (1/gMclk), 28 * (1/gMclk), AC_CAL_FLAG);
	ddp->Delays (ALLPINS, "Tset3", DDP_COMPARE, 13 * (1/gMclk), 15 * (1/gMclk), AC_CAL_FLAG);
}

void initLevels (void)
{
	ddp->SetRef(ALLPINS, DDP_VIH, 4, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VIL, 2, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VOH, 5, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VOL, 1, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_IOH, 10*1e-3, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_IOL, 10*1e-3, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VC, 3.5, DC_CAL_FLAG);
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void SetVerniersDirect 	(UINT slot,int Tset, int Chan, 
						int drvStartRisingVer, int drvStartFallingVer, int drvEndRisingVer, int drvEndFallingVer, 
						int drvEnableVer, int drvDisableVer, int drvEndCmpver, int drvstartCmpVer)
{
	
	SETPINREG(dpc,slot,Chan,DPC_TIMING_SET_MEM_ADDR,Tset); 
	
	SETPINREG(dpc,slot,Chan, DPC_DRV_START_RISING_VER_DELAY, drvStartRisingVer); 
	SETPINREG(dpc,slot,Chan, DPC_DRV_START_FALLING_VER_DELAY,drvStartFallingVer); 

	SETPINREG(dpc,slot,Chan, DPC_DRV_END_RISING_VER_DELAY, drvEndRisingVer); 
	SETPINREG(dpc,slot,Chan, DPC_DRV_END_FALLING_VER_DELAY, drvEndFallingVer); 
	
	SETPINREG(dpc,slot,Chan, DPC_DRV_ENABLE_VER_DELAY, drvEnableVer); 
	SETPINREG(dpc,slot,Chan, DPC_DRV_DISABLE_VER_DELAY, drvDisableVer); 

	SETPINREG(dpc,slot,Chan, DPC_CMP_START_VER_DELAY, drvstartCmpVer); 
	SETPINREG(dpc,slot,Chan, DPC_CMP_END_VER_DELAY, drvEndCmpver); 		
}


void SetDelayCountersDirect (UINT slot,int Tset, int Chan, 
						int drvStartRisingCNT, int drvStartFallingCNT, int drvEndRisingCNT, int drvEndFallingCNT, 
						int drvEnableCNT, int drvDisableCNT, int drvEndCmpCNT, int drvstartCmpCNT)
{
	// the -1 signifies don't touch this one

	SETPINREG(dpc,slot,Chan,DPC_TIMING_SET_MEM_ADDR,Tset); 
	
	if (drvStartRisingCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_DRV_START_RISING_CNT_DELAY, drvStartRisingCNT); 
	if (drvStartFallingCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_DRV_START_FALLING_CNT_DELAY,drvStartFallingCNT); 

	if (drvEndRisingCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_DRV_END_RISING_CNT_DELAY, drvEndRisingCNT); 
	if (drvEndFallingCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_DRV_END_FALLING_CNT_DELAY, drvEndFallingCNT); 
	
	if (drvEnableCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_DRV_ENABLE_CNT_DELAY, drvEnableCNT); 
	if (drvDisableCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_DRV_DISABLE_CNT_DELAY, drvDisableCNT); 

	if (drvstartCmpCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_CMP_START_CNT_DELAY, drvstartCmpCNT); 
	if (drvEndCmpCNT !=-1) SETPINREG(dpc,slot,Chan, DPC_CMP_END_CNT_DELAY, drvEndCmpCNT); 		
}


extern "C" TESTAPP_API void SETDELAY() 
{
	double hiz_start, hiz_end, drive_start, drive_end, compare_start, compare_end;
	hiz_start = tester->GetParmFloat("hiz_start"); 
	hiz_end = tester->GetParmFloat("hiz_end"); 
	drive_start = tester->GetParmFloat("drive_start"); 
	drive_end = tester->GetParmFloat("drive_end"); 
	compare_start = tester->GetParmFloat("compare_start"); 
	compare_end = tester->GetParmFloat("compare_end"); 

	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, hiz_start, hiz_end);
	ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, drive_start, drive_end); 
	ddp->Delays (ALLPINS, "Tset1", DDP_COMPARE, compare_start, compare_end);

}

extern "C" TESTAPP_API void setVerniersDirect() 
{   
	int hiz_start, hiz_end, 
		drive_start_rise, drive_end_fall,
		drive_end_rise, drive_start_fall,
		compare_start, compare_end;

	int dpcSlot= tester->GetGParmInt("dpc_slot");

	hiz_start = tester->GetParmInt("hiz_start");
	hiz_end = tester->GetParmInt("hiz_end");
	
	drive_start_rise = tester->GetParmInt("drive_start_rise");
	drive_end_fall = tester->GetParmInt("drive_end_fall");
	
	drive_end_rise = tester->GetParmInt("drive_end_rise");
	drive_start_fall = tester->GetParmInt("drive_start_fall");
	
	compare_start = tester->GetParmInt("compare_start");
	compare_end = tester->GetParmInt("compare_end");


	for (int i=0; i< 16; i++)
		SetVerniersDirect 	(dpcSlot, 0, i, 
							 drive_start_rise, drive_start_fall, drive_end_rise, drive_end_fall, 
							  hiz_start, hiz_end, compare_end, compare_start);

}



enum EdgeTargetE {StartRise, StartFall, EndRise, EndFall};
struct EdgeType  {EdgeTargetE TheEdge; 
				  char EdgeTypeMSG[50];};  

extern "C" TESTAPP_API void jitterEdges() 
{  
	// moves a single delay vernier to some number of places
	// The drivers are shut off on channels of non interest
	// The Edges on channel of interest that are not pertinent to the measuremnt are shut off.
	// All other edges on the board are shut off. Shutting edges off is accomplished by 
	// Setting the Edge counter value higher then four T0 periods.

	char bakes[128], meChan[128];
	int i, u, vindex,edgeTarget,  decodeEdge=0;
	int ldpcSlot= tester->GetGParmInt("dpc_slot");
	unsigned int vsettings [] = {0, 20, 40, 60, 79};
	const DONT_TOUCH = -1;

	double MclkPeriod = 1/gMclk, T0Period, C0Period;
	int DivC0= 100, DivT0= 1;
	C0Period = MclkPeriod * DivC0;
	T0Period = C0Period * DivT0;

	int silentEdge = 0xFFFF; // This put's the edge out beyond four T0 Periods, whereas the counters never
							// Count Fully down before they are reloaded
	EdgeType et[4];
	et[0].TheEdge = StartRise; sprintf (et[0].EdgeTypeMSG, "%s", "StartRise"); 
	et[1].TheEdge = StartFall; sprintf (et[1].EdgeTypeMSG, "%s", "StartFall");
	et[2].TheEdge = EndRise; sprintf (et[2].EdgeTypeMSG, "%s", "EndRise");
	et[3].TheEdge = EndFall; sprintf (et[3].EdgeTypeMSG, "%s", "EndFall");

	ddp->MasterClock(DDP_INTERNAL_CLOCK, gMclk);
	ddp->A0Clock(DivC0); ddp->A1Clock(DivC0);	ddp->C0Clock("Tset1", DivC0); ddp->T0Clock("Tset1",DivT0); ddp->SyncAllClocks();
	ddp->SetDutSite(TRUE); // t0 to DUT site
	ddp->Format(ALLPINS, DDP_CLK);
	ddp->SetClock(ALLPINS, DDP_T0);
	ddp->SetRef(ALLPINS, DDP_VIH, 1.8,0);	ddp->SetRef(ALLPINS, DDP_VIL, 0);
	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE);
	
	for (i=0; i< 16; i++)
	{	ddp->ClearUserPinControl(ALLPINS);
		ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_ON); // Keeps Driver on so that enable edges can be silenced without effecting pindrive output
		//ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 9 * (1/gMclk), FALSE);
		//ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 1 * (1/gMclk), 4 * (1/gMclk), FALSE);
		for (edgeTarget = StartRise; edgeTarget <= EndFall; edgeTarget++)	
		{	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 50 * (1/gMclk), FALSE);
			ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 1 * (1/gMclk), 25 * (1/gMclk), FALSE);
			for (vindex = 0; vindex <5; vindex++)
			{	for (u=0; u <16; u++) 
				{	sprintf (meChan, "%i", u);
					if (u==i) // This channel is being measured Silent all edges accept the necessary start/end pair
					{	switch (edgeTarget)
						{	case StartRise: 
								SetVerniersDirect(ldpcSlot,0,u,vsettings[vindex],0,0,0,0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,DONT_TOUCH,silentEdge,silentEdge,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_CLK);
								break;
							case StartFall: 
								SetVerniersDirect(ldpcSlot,0,u,0,vsettings[vindex],0,0,0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,silentEdge,DONT_TOUCH,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_CLKC);
								break;
							case EndRise: 
								SetVerniersDirect(ldpcSlot,0,u,0,0,vsettings[vindex],0,0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,silentEdge,DONT_TOUCH,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_CLKC);
								break;
							case EndFall: 
								SetVerniersDirect(ldpcSlot,0,u,0,0,0,vsettings[vindex],0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,DONT_TOUCH,silentEdge,silentEdge,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_CLK);
								break;
						} // switch
					} 
					else // silent all other edges on all other channels
					{	SetDelayCountersDirect (ldpcSlot,0,u,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge);
					}
				} // u	
				ddp->BurstEnableAt("burst_a_format");
				sprintf (bakes, "Target %s  Edge channel %i Vernier set to %i", et[edgeTarget].EdgeTypeMSG, i, vsettings[vindex]); 
				tester->PromptBox (bakes);
				ddp->ForceIdle();
			} // vindex
		} // edgeTarget
	} // channels
}

extern "C" TESTAPP_API void dieTemperature() 
{   
	int ldpcSlot= tester->GetGParmInt("dpc_slot");
	unsigned short pmucontrolword, 	savecontext_pmucontrolword;
	FILE *tempData=NULL;
	FILE *realTimeDie=NULL;
	
	StiFlashHeader	bi_eeprom;
	time_t ltime; 
	float durationSeconds,IntervalSeconds;
	double boardTemp;
	double zeroVReads, vref8p2Reads;
	
	char serialStr[128];
	char timeStr[128];
	char charbuf[128];
	char notechar[256];

 
	int acq_channel_0 = tester->GetParmInt("acq_channel_0");
	int acq_channel_1 = tester->GetParmInt("acq_channel_1");
	int acq_channel_2 = tester->GetParmInt("acq_channel_2");
	int acq_channel_3 = tester->GetParmInt("acq_channel_3");

	double timeMeasure, result[128];	
	double junctionTemp[16];
	int mux_chan;

	const int IIC_INSTRUMENT_SLOT= 0, 
			  SDA_PORT_ADDR=0x9,
			  SCL_PORT_ADDR=0x9,
			  SDA_BIT= 0x1,
			  SDA_IN_BIT=0x80,
			  SCL_BIT=0x02;

	iic IIC(IIC_INSTRUMENT_SLOT, SDA_PORT_ADDR, SCL_PORT_ADDR, SDA_BIT, SDA_IN_BIT, SCL_BIT, .001);
	qack q;
	char schar[1024];
	


	time( &ltime );
	durationSeconds = tester->GetParmFloat("durationSeconds");
	IntervalSeconds = tester->GetParmFloat("IntervalSeconds");
	sprintf (notechar, "%s", tester->GetParmString("Note")); 

	// test conditions
	ddp->SetRef(ALLPINS, DDP_VIL, 0.0, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VIH, 3.0, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VOH, 2.5, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VOL, 0.5, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_IOH, 4e-3, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_IOL, 4e-3, DC_CAL_FLAG);
	ddp->SetRef(ALLPINS, DDP_VC, 1.5, DC_CAL_FLAG);
	
	ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_ON);  
	ddp->SetUserPinControl(ALLPINS, DDP_DATA_HIGH);  	
	ddp->SetUserPinControl(ALLPINS, DDP_LOAD_ON);  

	ddp->ReadEEPromHeader(ldpcSlot, bi_eeprom); 
	
	sprintf(serialStr,"%s",  bi_eeprom.GetSerialNumber());
	sprintf (timeStr, "%d", ltime);
	sprintf (charbuf, "C:\\ DPC_SN%s_Slot%i_DieTempCHN_%s.txt", serialStr, ldpcSlot, timeStr); 

	tempData = fopen (charbuf, "w+");
	realTimeDie =fopen ("c:\\ realTimeDieTemp.txt", "w+");
	
	fprintf (tempData, "%s Slot %i\n", notechar, ldpcSlot);
	fprintf (tempData, "Seconds\t");
	fprintf (tempData, "BoardTemp\t");
	fprintf (tempData, "0V\t");
	fprintf (tempData, "8.5Vref\t");
	fprintf (tempData, "pin %i\tpin %i\tpin %i\tpin %i\n", acq_channel_0, acq_channel_1, acq_channel_2, acq_channel_3);

	fprintf (realTimeDie, "%s Slot %i\n", notechar, ldpcSlot);
	fprintf (realTimeDie, "Seconds\t");
	fprintf (realTimeDie, "BoardTemp\t");
	fprintf (realTimeDie, "0V\t");
	fprintf (realTimeDie, "8.5Vref\t");
	fprintf (realTimeDie, "pin %i\tpin %i\tpin %i\tpin %i\n",acq_channel_0,acq_channel_1,acq_channel_2,acq_channel_3);

	savecontext_pmucontrolword = GETREG(dpc, ldpcSlot, DPC_PMU_CONTROL);   // Save PMU_CONTROL_REG content
	pmucontrolword = savecontext_pmucontrolword;

	for (timeMeasure = 0; timeMeasure <= durationSeconds; timeMeasure+=IntervalSeconds)
	{	tester->Wait(IntervalSeconds);
	
	for (mux_chan=0; mux_chan <=15; mux_chan++)
		{
			IIC.PCA9501_PortOut(0x00, mux_chan);
			pmucontrolword &= 0xFE3F;								// mask mux controls to zero 
			pmucontrolword = pmucontrolword | ((0+1) << 6);			// Set them to what we want
			SETREG (dpc, ldpcSlot, DPC_PMU_CONTROL, pmucontrolword);
			ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0);		// puts us in necessary mode
			WaitmSec(10);											// Wait for PMU to settle
			ddp->PMUMeasure("1", result);
			junctionTemp[mux_chan] = ( (result[0]) / 5.0 - 0.7752) / (-0.0018);	 // straight off the data sheet for calculating die temperature from diode string
		} // for mux_chan
		
		pmucontrolword &= 0xFE3F;								// mask mux controls to zero 
		pmucontrolword = ( pmucontrolword | (0x7 << 6));	// Set them to what we want
		SETREG (dpc, ldpcSlot, DPC_PMU_CONTROL, pmucontrolword);
		
		ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0);		// puts us in necessary mode
		WaitmSec(10);											// Wait for PMU to settle
		ddp->PMUMeasure("1", result); 	
		zeroVReads = result[0];

		pmucontrolword &= 0xFE3F;								// mask mux controls to zero 
		pmucontrolword = ( pmucontrolword | (0x6 << 6));	// Set them to what we want
		ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0);		// puts us in necessary mode
		SETREG (dpc, ldpcSlot, DPC_PMU_CONTROL, pmucontrolword);
		WaitmSec(10);											// Wait for PMU to settle
		ddp->PMUMeasure("1", result); 	
		vref8p2Reads = result[0];

		boardTemp =	ddp->ReadTemperature(ldpcSlot);
	
		fprintf (tempData, "%e\t", timeMeasure);
		fprintf (tempData, "%e\t", boardTemp);
		fprintf (tempData, "%e\t", zeroVReads);
		fprintf (tempData, "%e\t", vref8p2Reads);

		fprintf (realTimeDie, "%e\t", timeMeasure);	
		fprintf (realTimeDie, "%e\t", boardTemp);
		fprintf (realTimeDie, "%e\t", zeroVReads);
		fprintf (realTimeDie, "%e\t", vref8p2Reads);
		
		for (mux_chan=0; mux_chan <=15; mux_chan++) 
		{
			fprintf (tempData, "%e\t", junctionTemp[mux_chan]);
			fprintf (realTimeDie, "%e\t", junctionTemp[mux_chan]);
		}

		fprintf (tempData, "\n");
		fprintf (realTimeDie, "\n");
				
		fflush (tempData);
		fflush (realTimeDie);
	}
	// Clean up
	SETREG ( dpc, ldpcSlot, DPC_PMU_CONTROL, savecontext_pmucontrolword);
	fclose(tempData);
	fclose(realTimeDie);


}
extern "C" TESTAPP_API void worstChannelJitter() 
{   
	// Test Program Start 
	// moves a single delay vernier to some number of places
	// The drivers are shut off on channels of non interest
	// The Edges on channel of interest that are not pertinent to the measuremnt are shut off.
	// All other edges on the board are shut off. Shutting edges off is accomplished by 
	// Setting the Edge counter value higher then four T0 periods.
	char bakes[128], meChan[128];
	int i, u, vindex,edgeTarget,  decodeEdge=0;
	int ldpcSlot= tester->GetGParmInt("dpc_slot");
	unsigned int vsettings [] = {0, 20, 40, 60, 79};
	const DONT_TOUCH = -1;

	double MclkPeriod = 1/gMclk, T0Period, C0Period;
	int DivC0= 3000, DivT0= 1;
	C0Period = MclkPeriod * DivC0;
	T0Period = C0Period * DivT0;

	int silentEdge = 0xFFFF; // This put's the edge out beyond four T0 Periods, whereas the counters never
							// Count Fully down before they are reloaded
	EdgeType et[4];
	et[0].TheEdge = StartRise; sprintf (et[0].EdgeTypeMSG, "%s", "StartRise"); 
	et[1].TheEdge = StartFall; sprintf (et[1].EdgeTypeMSG, "%s", "StartFall");
	et[2].TheEdge = EndRise; sprintf (et[2].EdgeTypeMSG, "%s", "EndRise");
	et[3].TheEdge = EndFall; sprintf (et[3].EdgeTypeMSG, "%s", "EndFall");

	ddp->MasterClock(DDP_INTERNAL_CLOCK, gMclk);
	ddp->A0Clock(DivC0); ddp->A1Clock(DivC0);	ddp->C0Clock("Tset1", DivC0); ddp->T0Clock("Tset1",DivT0); ddp->SyncAllClocks();
	ddp->SetDutSite(TRUE); // t0 to DUT site
	ddp->Format(ALLPINS, DDP_RZ);
	ddp->SetClock(ALLPINS, DDP_T0);
	ddp->SetRef(ALLPINS, DDP_VIH, 1.0,0);	ddp->SetRef(ALLPINS, DDP_VIL, 0);
	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE);
	
	for (i=0; i< 16; i++)
	{	ddp->ClearUserPinControl(ALLPINS);
		ddp->SetUserPinControl(ALLPINS, DDP_DRIVER_ON); // Keeps Driver on so that enable edges can be silenced without effecting pindrive output
		//ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 9 * (1/gMclk), FALSE);
		//ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 1 * (1/gMclk), 4 * (1/gMclk), FALSE);
		for (edgeTarget = StartRise; edgeTarget <= EndFall; edgeTarget++)	
		{	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 50 * (1/gMclk), FALSE);
			ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 1 * (1/gMclk), 25 * (1/gMclk), FALSE);
			for (vindex = 0; vindex <5; vindex++)
			{	for (u=0; u <16; u++) 
				{	sprintf (meChan, "%i", u);
					if (u==i) // This channel is being measured Silent all edges accept the necessary start/end pair
					{	switch (edgeTarget)
						{	case StartRise: 
								SetVerniersDirect(ldpcSlot,0,u,vsettings[vindex],0,0,0,0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,DONT_TOUCH,silentEdge,silentEdge,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_RZ); //ddp->Format(ALLPINS, DDP_CLK);
								break;
							case StartFall: 
								SetVerniersDirect(ldpcSlot,0,u,0,vsettings[vindex],0,0,0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,silentEdge,DONT_TOUCH,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_RZ); //ddp->Format(ALLPINS, DDP_CLKC);
								break;
							case EndRise: 
								SetVerniersDirect(ldpcSlot,0,u,0,0,vsettings[vindex],0,0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,silentEdge,DONT_TOUCH,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_RZ); //ddp->Format(ALLPINS, DDP_CLKC);
								break;
							case EndFall: 
								SetVerniersDirect(ldpcSlot,0,u,0,0,0,vsettings[vindex],0,0,0,0); 
								SetDelayCountersDirect (ldpcSlot,0,u,DONT_TOUCH,silentEdge,silentEdge,DONT_TOUCH,silentEdge,silentEdge,silentEdge,silentEdge);
								ddp->Format(ALLPINS, DDP_RZ); //ddp->Format(ALLPINS, DDP_CLK);
								break;
						} // switch
					} 
					else // silent all other edges on all other channels
					{	SetDelayCountersDirect (ldpcSlot,0,u,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge,silentEdge);
					}
				} // u	

				int rcode;
				ddp->BurstEnableAt("singleVernierJitter");
				//	ddp->BurstEnableAt("burst_a_format");
				for (int vselect = 0; vselect <=5; vselect++)
				{	//rcode =	ddp->BurstReadCode();
					sprintf (bakes, "Target independant rcode%i %s Vernier Edge channel %i Vernier set to %i", 
									rcode, et[edgeTarget].EdgeTypeMSG, i, vsettings[vindex]); 
					tester->PromptBox (bakes);
					ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
					tester->WaitmSec(1);
				}
				//	sprintf (bakes, "Target %s  Edge channel %i Vernier set to %i", et[edgeTarget].EdgeTypeMSG, i, vsettings[vindex]); 
				//	tester->PromptBox (bakes);
				ddp->ForceIdle();
			} // vindex
		} // edgeTarget
	} // channels
}

 

extern "C" TESTAPP_API void riseFallTime()
{
	char schar[128], jchar[128];
	int i,j = 0; 

	double MclkPeriod = 1/gMclk, T0Period, C0Period;
	int DivC0= 100, DivT0= 1;
	C0Period = MclkPeriod * DivC0;
	T0Period = C0Period * DivT0;

	ddp->MasterClock(DDP_INTERNAL_CLOCK, gMclk);
	ddp->A0Clock(DivC0); ddp->A1Clock(DivC0);	ddp->C0Clock("Tset1", DivC0); ddp->T0Clock("Tset1",DivT0); ddp->SyncAllClocks();
	ddp->SetDutSite(TRUE); // t0 to DUT site
	ddp->Format(ALLPINS, DDP_CLK);

	ddp->SetClock(ALLPINS, DDP_T0);
	ddp->SetRef(ALLPINS, DDP_VIH, 3.0, TRUE);	ddp->SetRef(ALLPINS, DDP_VIL, 0.0, TRUE);
	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE);

	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 50 * (1/gMclk), FALSE);
	ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 1 * (1/gMclk), 25 * (1/gMclk), FALSE);
	ddp->ClearUserPinControl(ALLPINS);
	
	for (i=0; i<16; i++)
	{	for (j=0; j< 16; j++)
		{	sprintf (jchar, "%i", j+1); 
			  if (i!=j) 
				ddp->SetUserPinControl(jchar, DDP_DATA_LOW);
			  else
				ddp->SetPatternPinControl(jchar, DDP_DATA_LOW);
		}	
	
		SetMuxRelay(i); 
		ddp->BurstEnableAt("burst_a_format");
		sprintf (schar, "Channel %i", i); tester->PromptBox (schar);
		
		ddp->ForceIdle();
	}
}



void SetMuxRelay(int viewChannel)
{									
	int translateCodeToChan[16] = {15,10,14,13,6,11,12,9,2,5,1,8,4,7,3,0}; // necessary because not one to one selection
	ddp->SetDutSite(true);
	for (int i=0; i<16; i++)
	{   if (viewChannel == translateCodeToChan[i])
		{	sba->WriteDutBusRegister(2,i);	
			break;
		}
	}
}


extern "C" TESTAPP_API void relayTree() 
{   
	int silent;
	char bakes[128];
	int viewChannel = tester->GetParmInt("viewChannel");
	int translateCodeToChan[16] = {15,10,14,13,6,11,12,9,2,5,1,8,4,7,3,0}; // necessary because not one to one selection

	ddp->SetDutSite(true);
	
	silent = viewChannel;
	ddp->ClearUserPinControl(ALLPINS);
	for (int i=0; i< 16; i++)
	{		sprintf (bakes, "%i", i+1); 
			if (silent !=i) ddp->SetUserPinControl(bakes, DDP_DATA_LOW);
	}	

	for (i=0; i<16; i++)
	{   //sba->WriteDutBusRegister(2,i);	
		if (viewChannel == translateCodeToChan[i])
		{	sba->WriteDutBusRegister(2,i);	
			break;
		}
	}
}



/*
	DDP_TMU_PATTERN_ARM,
	DDP_TMU_PROG_ARM,
	DDP_TMU_CHANNEL_ARM
} DDP_TMU_ARM_SRC;

typedef enum {
	DDP_TMU_RISING,
	DDP_TMU_FALLING
} DDP_TMU_SLOPE;

typedef enum {
	DDP_TMU_COMP_LOW,
	DDP_TMU_COMP_HIGH
} DDP_TMU_COMP;

  */

extern "C" TESTAPP_API void measureCapacitance() 
{  	//Test Program Start 
    // Start writing your test program here.

	double result, avresult=0, Farad;
	char dragon[128], chowChan[128];
	double ISource_mA = tester->GetParmFloat("ISource_mA"); 
	double VcompH = tester->GetParmFloat("VcompH");
	double VcompL = tester->GetParmFloat("VcompL");
	USHORT ec;	

	FILE *RiseData=NULL;
	RiseData =fopen ("c:\\ realTimeRise.txt", "a+");

	ddp->ClearUserPinControl(ALLPINS);
	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE);
	ddp->SetRef(ALLPINS, DDP_IOH, ISource_mA * 1e-3);	
	ddp->SetRef(ALLPINS, DDP_IOL, ISource_mA * 1e-3);	
	ddp->SetRef(ALLPINS, DDP_VOH, VcompH);
	ddp->SetRef(ALLPINS, DDP_VOL, VcompL);

	ddp->SetRef(ALLPINS, DDP_VC, 7);
	ddp->SetRef(ALLPINS, DDP_VIL, 0);

	ddp->SetUserPinControl (ALLPINS, DDP_LOAD_ON);
	ddp->SetUserPinControl (ALLPINS, DDP_DATA_LOW);

/*

#define STIDDP_TMU_NO_RESULTS	0x0000
#define STIDDP_TMU_NOT_ARMED	0x0001
#define STIDDP_TMU_NOT_STARTED	0x0002
#define STIDDP_TMU_NOT_STOPPED	0x0003
#define STIDDP_TMU_OVERFLOW		0x0004
#define STIDDP_TMU_UNDERFLOW	0x0005
*/

	SetMuxRelay(0);
	tester->WaitmSec(100);
	for (int u=0; u<16; u++)
	{	avresult =0;
		for (int j=0; j<100; j++)
		{	sprintf (dragon, "%i", u+1); 
			do
			{	ddp->SetUserPinControl (dragon, DDP_DRIVER_ON);
				tester->WaitmSec(10);
				ddp->TMUResetTMU();
				ddp->TMUDelay(DDP_TMU_PROG_ARM,
							dragon, DDP_TMU_RISING,
							dragon, DDP_TMU_RISING,
							DDP_TMU_COMP_LOW,
							DDP_TMU_COMP_HIGH,
							0, 1* 1e-6, TRUE);
				tester->WaitmSec(10);
				ddp->TMUArm();
				tester->WaitmSec(40);
				ddp->SetUserPinControl (dragon, DDP_DRIVER_OFF);
				tester->WaitmSec(10);
				ddp->TMUMeasure(&result,1);
			
				ddp->TMULastError(&ec);
				int yo = ec;
				if (yo>0)
					fprintf(RiseData,"TMU ERROR %i \n" , yo);				


			} while (ec > 0); // I keep getting No arms on the TMU and don't know why so we do it again until it's good
			//tester->DLog (0, "LAST", yo, 0, 100, U_NULL);
			avresult += result;
		}
	
		avresult/=100;
		Farad = ISource_mA * 1e-3/ ((VcompH - VcompL)/avresult);		
		tester->DLog (0, dragon, Farad, 0, 100, U_NULL);
		
		sprintf (chowChan, "%i\t%e\t%e\n",u , Farad, avresult);
		fprintf(RiseData, chowChan);
		fflush(RiseData);
	}
		fclose(RiseData);
		ddp->ClearUserPinControl(ALLPINS);
		ddp->PinRelayState(ALLPINS, DDP_IDLE);

  
}

extern "C" TESTAPP_API void JitterTMU() 
{   //Test Program Start 
    // Start writing your test program here.
	statsForNsamples sR;
	statsForNsamples *statResults = &sR;

	const double SAMPLES_NUM = 1000;
	const double MclkJitter = 100e6;

	ddp->MasterClock(DDP_INTERNAL_CLOCK, MclkJitter);

	ddp->Format(ALLPINS, DDP_CLK);
	ddp->SetClock(ALLPINS, DDP_T0);
	ddp->ClearUserPinControl(ALLPINS);

	ddp->A0Clock(100); 
	ddp->A1Clock(100);	
	ddp->C0Clock("Tset1", 100); 
	ddp->T0Clock("Tset1",1); 
	ddp->SyncAllClocks();

	ddp->SetRef(ALLPINS, DDP_VIH, 5);
	ddp->SetRef(ALLPINS, DDP_VIL, 0);	
	ddp->SetRef(ALLPINS, DDP_VOH, 2.5);	
	ddp->SetRef(ALLPINS, DDP_VOL, 2.5);	
	
	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/MclkJitter), 90 * (1/MclkJitter), FALSE);
	ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 0 * (1/MclkJitter), 90 * (1/MclkJitter), FALSE);
	ddp->Delays (ALLPINS, "Tset1", DDP_COMPARE, 0 * (1/MclkJitter), 5 * (1/MclkJitter), FALSE);

	ddp->Delays (ALLPINS, "Tset2", DDP_HIZ, 23 * (1/MclkJitter), 28 * (1/MclkJitter), FALSE);
	ddp->Delays (ALLPINS, "Tset2", DDP_DRIVE, 23 * (1/MclkJitter), 28 * (1/MclkJitter), FALSE);
	ddp->Delays (ALLPINS, "Tset2", DDP_COMPARE, 3 * (1/MclkJitter), 5 * (1/MclkJitter), FALSE);

	ddp->Delays (ALLPINS, "Tset3", DDP_HIZ, 23 * (1/MclkJitter), 28 * (1/MclkJitter), FALSE);
	ddp->Delays (ALLPINS, "Tset3", DDP_DRIVE, 23 * (1/MclkJitter), 28 * (1/MclkJitter), FALSE);
	ddp->Delays (ALLPINS, "Tset3", DDP_COMPARE, 13 * (1/MclkJitter), 15 * (1/MclkJitter), FALSE);

	ddp->BurstEnableAt("burst_a_format");
	
	double TMUreads[1000];
	for (int i=0; i< SAMPLES_NUM; i++)
	{
		
		ddp->TMUDelay(DDP_TMU_PROG_ARM,
					  "1",DDP_TMU_RISING,
					  "1",DDP_TMU_FALLING,
					  DDP_TMU_COMP_LOW,
					  DDP_TMU_COMP_HIGH,
					  0, 1000e-9, FALSE);
				
		/*
		ddp->TMUPulse( DDP_TMU_PROG_ARM,
					  "1",DDP_TMU_RISING,
						DDP_TMU_FALLING,
					  DDP_TMU_COMP_LOW,
					  DDP_TMU_COMP_HIGH,
					  0, 500e-9, FALSE);
		*/		


		ddp->TMUArm();
		ddp->TMUMeasure(&TMUreads[i], 1.0, FALSE);
	}
	
	ddp->ForceIdle();
	Stats( TMUreads, 1000, statResults);
	tester->DLog (0, "mean", statResults->meanOfNReadings, U_NULL);
	tester->DLog (0, "StandardDeviation", statResults->stanDardDeviationOfNreadings, U_NULL);
}


//////////////////////////////////////////////////// Support ///////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Stats(double data[], int samples, statsForNsamples *statResults)
{
	// returns max, min, mean, and standard deviation of the sample set
	float variance=0;
	
	statResults->absoluteMinOfNReadings = 100000;
	statResults->absoluteMaxOfNReadings = -100000;
	statResults->meanOfNReadings = 0;
	statResults->stanDardDeviationOfNreadings = 0;

	int i;
	for (i=0; i< samples; i++)
	{
		statResults->absoluteMinOfNReadings = (data[i] < statResults->absoluteMinOfNReadings) ? data[i] : statResults->absoluteMinOfNReadings;
		statResults->absoluteMaxOfNReadings = (data[i] > statResults->absoluteMaxOfNReadings) ? data[i] : statResults->absoluteMaxOfNReadings;
		statResults->meanOfNReadings += data[i];
	}
	statResults->meanOfNReadings /= samples;
	
	for (i=0; i< samples; i++)
			variance += ( pow (data[i] - statResults->meanOfNReadings, 2) );
			
	statResults->stanDardDeviationOfNreadings = sqrt ( (double) (variance/ (samples - 1)) );
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void CalcBestFitLine (double dataInSet[][2], double bestFitLine[][2], double diffLine[][2] , unsigned int numpoints, 
					  double * bout, double * mout)
{ // arrays are [x][y]
// Calculates best fit line using least squares
// outputs to the supplied arrays:
// The best fit line as a function of the supplied line (corrleated to X's supplied)
// The relative difference between the calculated best fit line and the supplied line (correlated to X's supplied)
// m and b are slope and intercept of the best fit line

double SumXy, SumXSqr, SumX, SumY, m, b;
int i;

	for ( i= 0; i< numpoints; i++ )
	{	SumX += dataInSet[i][0];
		SumY += dataInSet[i][1];
		SumXy += ( dataInSet[i][0] * dataInSet[i][1] );
		SumXSqr += ( dataInSet[i][0] * dataInSet[i][0] );
	}

	m = ( (numpoints * SumXy) - (SumX * SumY) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );
	b = ( (SumXSqr * SumY) - ( SumXy * SumX ) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );
	
	for ( i= 0; i< numpoints; i++)
	{	bestFitLine[i][0] = dataInSet[i][0];		  // x of best fit = x of dataset	
		bestFitLine[i][1] = m * dataInSet[i][0] + b; // y = mx+ b
		diffLine[i][0] = dataInSet[i][0];
		diffLine[i][1] = dataInSet[i][1] - bestFitLine[i][1]; // measured - theoretical
	}

	*mout = m;
	*bout = b;
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void HistogramConverter (double dataSetIn[], int numDataItems, int numbins, int binDataout[], double binMarkers[], histoData *AuxDataOut)
{
	int i;
	// Not debugged yet
	// dataSetIn is supplied by data collection process... contains raw measuremnt data
	// numDataItems  number of items within dataSetIn to process
	// numbins, is supplied and is the number of bins to split the dataSetIN into. 
	// This is done by dividing out intervals between the min and max values of the data collected 
	// binDataOut will be modified during call and must contain as many elements as numbins. Data within each element is actual #of times
	// a value fell within the bin (events).
	// binMarkers will be the boundries of each bin
	// histoData is a structure variable containing the min, max, mean, and standard deviation of the population dataSetIn
	// binspacing is also modified and contains the spacing of a bin. 
	statsForNsamples sr;
	Stats(dataSetIn, numDataItems, &sr);
	AuxDataOut->max= sr.absoluteMaxOfNReadings;
	AuxDataOut->min = sr.absoluteMinOfNReadings;
	AuxDataOut->sd = sr.stanDardDeviationOfNreadings;
	AuxDataOut->mean = sr.meanOfNReadings;

	
	
	
	AuxDataOut->binSpacing = fabs(AuxDataOut->max - AuxDataOut->min) / numbins;
	for (i = 0; i < numbins; i++)
		binMarkers[i]= AuxDataOut->min + AuxDataOut->binSpacing * i; // drop off binMarker data
	for (i = 0; i < numDataItems; i++)
	{	int j = ceil((dataSetIn[i] - AuxDataOut->min) / AuxDataOut->binSpacing);
		binDataout[j]++;  
	}
}

extern "C" TESTAPP_API void minimumPulseWidth() 
{   //Test Program Start 
    int i,j = 0; 
	char localString2[128];
	double MclkPeriod = 1/gMclk, T0Period, C0Period;
	int DivC0= 100, DivT0= 1;
	
	C0Period = MclkPeriod * DivC0;
	T0Period = C0Period * DivT0;

	ddp->MasterClock(DDP_INTERNAL_CLOCK, gMclk);

	ddp->A0Clock(DivC0); 
	ddp->A1Clock(DivC0);	
	ddp->C0Clock("Tset1", DivC0); 
	ddp->T0Clock("Tset1",DivT0);	// Low jitter due to low crosstalk at Dut site T0 clock
	ddp->SyncAllClocks();

	ddp->SetDutSite(TRUE); // t0 to DUT site
	 
	double StartingPulseWidth = tester->GetParmFloat("StartingPulseWidth");
	
	ddp->SetClock(ALLPINS, DDP_T0);
	ddp->SetRef(ALLPINS, DDP_VIL, 0.0, TRUE);
	ddp->PinRelayState(ALLPINS, DDP_DRIVE_SENSE);

	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 50 * (1/gMclk), FALSE);
	ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 1 * (1/gMclk), 25 * (1/gMclk), FALSE);
	
	ddp->ClearUserPinControl(ALLPINS);


	bool MeasureAtTypical = tester->GetParmBool("MeasureAtTypical");
	int mresult=0;
	int intAddrGPIB=27;
	float Amplitude, PulseWidth,T0EdgeToFirstEdge;
	float InitialAmplitude, InitialPulseWidth, InitialT0EdgeToFirstEdge;
	int ReadingsToAverage=12;
	double min_pulse;

//// tests	

	MinPulseTestParams testp[6];
	MinPulseTestParams *ptestp;

	testp[0].ch1Position= -2.0;
	testp[0].ch1VeritcalAtten= 0.5;
	testp[0].TriggerPosition= 10;
	testp[0].sensepulse = Inverted;
	testp[0].stimVolts = 5.0;
	testp[0].scope_observation_width = 6e-9;

	testp[1].ch1Position= -4.0;
	testp[1].ch1VeritcalAtten= 0.2;
	testp[1].TriggerPosition= 10;
	testp[1].sensepulse = Inverted;
	testp[1].stimVolts = 3.0;
	testp[1].scope_observation_width = 4e-9;

	testp[2].ch1Position= -3.0;
	testp[2].ch1VeritcalAtten= 0.1;
	testp[2].TriggerPosition= 10;
	testp[2].sensepulse= Inverted;
	testp[2].stimVolts= 1.0;
	testp[2].scope_observation_width = 3e-9;

	testp[3].ch1Position= -2.0;
	testp[3].ch1VeritcalAtten= 0.5;
	testp[3].TriggerPosition= 10;
	testp[3].sensepulse= Normal;
	testp[3].stimVolts= 5.0;
	testp[3].scope_observation_width = 6e-9;

	testp[4].ch1Position= -3.75;
	testp[4].ch1VeritcalAtten= 0.2;
	testp[4].TriggerPosition= 10;
	testp[4].sensepulse= Normal;
	testp[4].stimVolts= 3.0;
	testp[4].scope_observation_width = 4e-9;

	testp[5].ch1Position= -3.0;
	testp[5].ch1VeritcalAtten= 0.1;
	testp[5].TriggerPosition= 10;
	testp[5].sensepulse= Normal;
	testp[5].stimVolts= 1.0;
	testp[5].scope_observation_width = 3e-9;

////////////

	FILE *realTime=NULL;
	realTime =fopen ("c:\\ realTime.txt", "w+");	

	InitTds510a(intAddrGPIB);

	for (i=0; i<1; i++) // Channel
	{	
		for (int testCond=0; testCond <6; testCond++)
		{	
			ptestp = &testp[testCond];
			fprintf (realTime, "Channel %d\t", i);
			AllPinsLowExcept (i);

			ddp->SetRef(ALLPINS, DDP_VIH, ptestp->stimVolts, TRUE);	
			ddp->SetRef(ALLPINS, DDP_VIL, 0.0, TRUE);
			fprintf (realTime, "Voltage %e\t", ptestp->stimVolts);

			if (ptestp->sensepulse == Inverted) 
			{
					ddp->Format(ALLPINS, DDP_CLKC);
					fprintf (realTime, "Negative Pulse Width\n");
			}
			else
			{
					ddp->Format(ALLPINS, DDP_CLK);
					fprintf (realTime, "Positive Pulse Width\n");
			}

			min_pulse = StartingPulseWidth;
			for (int jk = 0; min_pulse >=0; min_pulse -= 200e-12, jk++)
			{
				ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 0, min_pulse, TRUE);
				ddp->BurstEnableAt("burst_a_format");
				meterMan->Write(intAddrGPIB, "acquire:state run");
				tester->WaitmSec(700);

				if (jk==0) // initial time only
				{
					SetupTds510aForPulse(intAddrGPIB, realTime,ptestp);
					
					char localyocal[128];
					meterMan->Write(intAddrGPIB, "acquire:mode average");
					sprintf (localyocal, "acquire:numavg %i", ReadingsToAverage);
					meterMan->Write(intAddrGPIB, localyocal);
					ScopeWait(intAddrGPIB);
					
					InitialAmplitude = MeasureAmplitude(intAddrGPIB, ReadingsToAverage);	
					tester->WaitmSec(50);
					InitialPulseWidth = MeasurePulseWidth(intAddrGPIB, ptestp->sensepulse, ReadingsToAverage);
					tester->WaitmSec(50);
					InitialT0EdgeToFirstEdge = MeasureT0RisingEdgeToEdge(intAddrGPIB, ptestp->sensepulse, ReadingsToAverage);

					sprintf (localString2, "MEASU:REFL:ABS:MID %e", InitialAmplitude/2);
  					meterMan->Write(intAddrGPIB, localString2);	
					sprintf (localString2, "MEASU:REFL:ABS:MID2 %e", InitialAmplitude/2);
  					meterMan->Write(intAddrGPIB, localString2);	

					fprintf (realTime, "Reference Levels for pulse and edge timing at 1/2 inital amplitude: %e Volts\n", InitialAmplitude/2);
					
					fprintf (realTime, "min_pulse\t");
					fprintf (realTime, "Amplitude\t");
					fprintf (realTime, "PulseWidth\t");
					fprintf (realTime, "T0EdgeToFirstEdge\t");
					fprintf (realTime, "errorAmplitude\t");
					fprintf (realTime, "errorPulseWidth\t");
					fprintf (realTime, "errorT0RisingEdgeToEdge\t");
					fprintf (realTime, "\n");
				}
				
				
				if (MeasureAtTypical)
				{
					ddp->ForceIdle();
					ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 0, ptestp->scope_observation_width, TRUE);
					ddp->BurstEnableAt("burst_a_format");
				}	
				
				Amplitude = MeasureAmplitude(intAddrGPIB, ReadingsToAverage);	
				tester->WaitmSec(50);
				PulseWidth = MeasurePulseWidth(intAddrGPIB, ptestp->sensepulse, ReadingsToAverage);
				tester->WaitmSec(50);
				T0EdgeToFirstEdge = MeasureT0RisingEdgeToEdge(intAddrGPIB, ptestp->sensepulse, ReadingsToAverage);
				
				double errorAmplitude = InitialAmplitude - Amplitude;
				double errorPulseWidth = errorPulseWidth = min_pulse - PulseWidth;
				double errorT0RisingEdgeToEdge = InitialT0EdgeToFirstEdge - T0EdgeToFirstEdge;
				
				fprintf (realTime, "%e\t", min_pulse);
				fprintf (realTime, "%e\t", Amplitude);
				fprintf (realTime, "%e\t", PulseWidth);
				fprintf (realTime, "%e\t", T0EdgeToFirstEdge);
				fprintf (realTime, "%e\t", errorAmplitude);
				fprintf (realTime, "%e\t", errorPulseWidth);
				fprintf (realTime, "%e\t", errorT0RisingEdgeToEdge);
				fprintf (realTime, "\n");
				fflush (realTime);
				
				if (MeasureAtTypical) 
						tester->PromptBox("Use the scope to record measurement", PB_OK);

				meterMan->Write(intAddrGPIB, "acquire:state stop");
				tester->WaitmSec(500);
				ddp->ForceIdle();
				if (MeasureAtTypical) break;
			}
		}
	}
}


double MeasureAmplitude (int intAddrGPIB, int numberOfreadingsToAvg)
{
	char localString1[128];
	double RunAvg =0;
	float Amplitude;
	meterMan->Write(intAddrGPIB, "MEASU:IMMED:SOURCE1 CH1");
	meterMan->Write(intAddrGPIB, "MEASU:IMMED:TYPE AMP");
	ScopeWait(intAddrGPIB);

/*	
	meterMan->Write(intAddrGPIB, "acquire:mode average");
	sprintf (localString1, "acquire:numavg %i", numberOfreadingsToAvg);
	meterMan->Write(intAddrGPIB, localString1);
*/

//	RunningAverage (0, true);
//	for (int i=0; i <numberOfreadingsToAvg; i++) 
//	{	
		meterMan->Write(intAddrGPIB, "MEASU:IMMED:VALUE?");
		meterMan->Read(intAddrGPIB, localString1, 20);
		sscanf (localString1, "%e", &Amplitude);
		RunAvg =RunningAverage (Amplitude);
//	}
//	return RunAvg;
	return Amplitude;
}


double MeasureT0RisingEdgeToEdge(int intAddrGPIB, pulsetype Sense, int numberOfreadingsToAvg)
{
	char localString1[128];
	double RunAvg =0;
	float EdgeTEdge=0;
	meterMan->Write(intAddrGPIB, "measurement:immed:type delay");
	meterMan->Write(intAddrGPIB, "measurement:immed:source1 ch2");
	meterMan->Write(intAddrGPIB, "measurement:immed:source2 ch1");
	meterMan->Write(intAddrGPIB, "measurement:immed:delay:direction forwards");
	meterMan->Write(intAddrGPIB, "measurement:immed:delay:edge1 fall");

	if (Sense == Inverted) 
			meterMan->Write(intAddrGPIB, "measurement:immed:delay:edge2 fall");
		else
			meterMan->Write(intAddrGPIB, "measurement:immed:delay:edge2 rise");
/*
	meterMan->Write(intAddrGPIB, "acquire:mode average");
	sprintf (localString1, "acquire:numavg %i", numberOfreadingsToAvg);
	meterMan->Write(intAddrGPIB, localString1);
*/

//	RunningAverage (0, true);
//	for (int i=0; i <numberOfreadingsToAvg; i++) 
//	{	
		meterMan->Write(intAddrGPIB, "MEASU:IMMED:VALUE?");
		meterMan->Read  (intAddrGPIB, localString1, 20);
		sscanf (localString1, "%f", &EdgeTEdge);
//		RunAvg =RunningAverage (EdgeTEdge);
//	}
//	
//		return RunAvg;
		return EdgeTEdge;
}


double MeasurePulseWidth (int intAddrGPIB, pulsetype Sense, int numberOfreadingsToAvg)
{
	char localString1[128];
	double RunAvg =0;
	float PulseWidth=0;
	meterMan->Write(intAddrGPIB, "MEASU:IMMED:SOURCE1 ch1");

	if (Sense == Inverted) 
				meterMan->Write(intAddrGPIB, "MEASU:IMMED:TYPE NWIDTH");
			else
				meterMan->Write(intAddrGPIB, "MEASU:IMMED:TYPE PWIDTH");
	
/*
	meterMan->Write(intAddrGPIB, "acquire:mode average");
	sprintf (localString1, "acquire:numavg %i", numberOfreadingsToAvg);
	meterMan->Write(intAddrGPIB, localString1);
*/
  

//	RunningAverage (0, true);
//	for (int i=0; i <numberOfreadingsToAvg; i++) 
//	{	
		meterMan->Write(intAddrGPIB, "MEASU:IMMED:VALUE?");
		meterMan->Read  (intAddrGPIB, localString1, 20);
		sscanf (localString1, "%f", &PulseWidth);
//		RunAvg =RunningAverage (PulseWidth);
//	}	
//	return RunAvg;
	return PulseWidth;
}


void SetupTds510aForPulse(int intAddrGPIB, FILE * realTime, MinPulseTestParams * mptp)
{
	char localString1[128], localString2[128];
	float td;

	meterMan->Write(intAddrGPIB, "CH2:SCALE 1.0");
	ScopeWait(intAddrGPIB);
	
	sprintf (localString1, "CH1:SCALE %e", mptp->ch1VeritcalAtten);
	meterMan->Write(intAddrGPIB, localString1);
	ScopeWait(intAddrGPIB);
	
	ScopeWait(intAddrGPIB);
	meterMan->Write(intAddrGPIB, "SELECT:CH2 ON");
	
	ScopeWait(intAddrGPIB);
	sprintf (localString1, "CH1:POSITION %e", mptp->ch1Position);
	meterMan->Write(intAddrGPIB, localString1);

	meterMan->Write(intAddrGPIB, "CH2:POSITION -2.0");

	ScopeWait(intAddrGPIB);
	meterMan->Write(intAddrGPIB, "HORIZONTAL:MAIN:SCALE 5.0E-9");
    ScopeWait(intAddrGPIB);
	meterMan->Write(intAddrGPIB, "TRIGGER:MAIN:EDGE:SOURCE CH2");
	ScopeWait(intAddrGPIB);
	meterMan->Write(intAddrGPIB, "TRIGGER:MAIN:EDGE:SLOPE FALL");
	meterMan->Write(intAddrGPIB, "CH1:IMP FIF");

	ScopeWait(intAddrGPIB);

	sprintf (localString2, "HORIZONTAL:TRIGGER:POSITION %i", mptp->TriggerPosition);
	meterMan->Write(intAddrGPIB, localString2);
	
	ScopeWait(intAddrGPIB);
	meterMan->Write(intAddrGPIB, "TRIGGER:MAIN SETLEVEL");
	
	ScopeWait(intAddrGPIB);
	
	meterMan->Write(intAddrGPIB,  "TRIGGER:MAIN:LEVEL?");
	meterMan->Read  (intAddrGPIB, localString1, 20);

	sscanf (localString1, "%f", &td);
	fprintf (realTime, "Trigger level at %e\n", td);
	ScopeWait(intAddrGPIB);
}



double RunningAverage (double reading, bool resetStatistic)
{
	static double SumSoFar = 0;
	static int called =0;
	if (resetStatistic==true) {SumSoFar = called =0; return 0;}
	called ++; 
	SumSoFar +=reading;
	return (SumSoFar/called);
}

void AllPinsLowExcept (int ZeroBasedChannel )
{
	char channel[128];
	ZeroBasedChannel++;
	ddp->ClearUserPinControl(ALLPINS);
	ddp->SetUserPinControl(ALLPINS, DDP_DATA_LOW);
	sprintf (channel, "%i", ZeroBasedChannel);
	ddp->SetPatternPinControl(channel, DDP_DATA_LOW);
}

void ScopeWait (int intAddrGPIB)
{	char localString1[128];
	// Time out needed
	do
	{	meterMan->Write(intAddrGPIB, "BUSY?");
		meterMan->Read  (intAddrGPIB, localString1, 20);
	} while (localString1[0] != '0');
}

void CheckForBadMeasure (int intAddrGPIB)
{
	char localString1[128];
	meterMan->Write(intAddrGPIB, "EVM?");
	meterMan->Read  (intAddrGPIB, localString1, 127);
	
	if (localString1[0] != '0')
		int x=0;
}
extern "C" TESTAPP_API void DDMCT0C0RecoverTest() 
{   
	//Test Program Start 
    // Start writing your test program here.
	// Shuffles MCLK around so that we may test the C0 and T0 divisors never 
	// reset to 4 and 1 or something different then what we set them to originaly

	double TMUresults[24], mclockNow, mclockLast;
	char comment1[128];
	char comment2[128];
	const int DIVISOR = 6;
	const double GUARDBAND_Hz= 10e3;

	ddp->Format(ALLPINS, DDP_RZ);
	ddp->ClockSelect(ALLPINS, DDP_T0); 
	ddp->C0Clock("Tset1", DIVISOR);
	ddp->T0Clock("Tset1", 1);
	
	ddp->SetRef(ALLPINS, DDP_VIH, 5); ddp->SetRef(ALLPINS, DDP_VIL, 0);
	ddp->SetRef(ALLPINS, DDP_VOH, 2.5);	ddp->SetRef(ALLPINS, DDP_VOL, 2.5);

	ddp->Delays(ALLPINS, TSET1, DDP_DRIVE, 0, 50e-9); 
	ddp->Delays(ALLPINS, TSET1, DDP_HIZ, 0, 50e-6); 
	
	double mclock[3] = {100e6, 75e6, 87.5e6};
	int order[6] = {0,1,2,1,0,2};
	long iterate;
	int pick;

	for (iterate = 0,  pick=0; iterate < 10e6; iterate++, pick++)
	{
		if (pick >5) pick=0;
		mclockLast = mclockNow;
		mclockNow = mclock[order[pick]];
		ddp->MasterClock(DDP_INTERNAL_CLOCK, mclockNow);		
		ddp->Delays(ALLPINS, TSET1, DDP_DRIVE, 0, 50e-9); 
		ddp->Delays(ALLPINS, TSET1, DDP_HIZ, 0, 50e-6); 

		ddp->TMUResetTMU ();
		ddp->TMUFrequency
		(	DDP_TMU_PROG_ARM,
			"1", 
			DDP_TMU_RISING,
			1e-3,
			DDP_TMU_COMP_LOW,
			mclockNow/DIVISOR
		);

		ddp->BurstEnableAt ("burst_self");
		tester->WaitmSec(2);
		ddp->TMUArm();
		ddp->TMUMeasure(TMUresults, 1);
		ddp->ForceIdle();
		
		if (! (bool) (iterate % 10000)) 
		{
			sprintf(comment2, "%i", iterate);
			tester->DLog(AUTONUM, comment2);
		}

		if (TMUresults[0] < mclockNow/DIVISOR-GUARDBAND_Hz || TMUresults[0] > mclockNow/DIVISOR+GUARDBAND_Hz)
		{
			sprintf (comment1, "ITERATION:%i Mclk Last:%e to Mclk Now:%e ", iterate, mclockLast, mclockNow);
			tester->DLog(AUTONUM, comment1, TMUresults[0], (mclockNow)/DIVISOR-GUARDBAND_Hz, (mclockNow)/DIVISOR+GUARDBAND_Hz, U_Hz);
		}
	}
}

typedef enum
{ MeasureRise,
  MeasureFall
} TMUMEASURETYPE;



struct TMUconditions
{
	DDP_FORMAT ArmChannelPatternFormat;
	DDP_FORMAT StartStopChannelPatternFormat;
	TMUMEASURETYPE TMUMeasureType;
	DDP_TMU_SLOPE ARMPolarity;
	DDP_TMU_COMP ArmComparator;
	char permutation[128];
};

extern "C" TESTAPP_API void TMUCharacter() 
{   
// Performs various tests to isolate TMU behavior 
// RiseTimeFall Time all permutations of arm and measure (start/stop) sense 4


	char fpath[128];
	int MeasureConditions;
	double rResult;
	unsigned short tmu_status;
	char msg[128];
	FILE *tmuDataF=NULL;
	TMUconditions TMURiseFall[4];
	const double ARMTimeFromT0 = 10e-9;
	

	tmuDataF =fopen ("c:\\ TMURiseFall.txt", "w+");
	GetFilePath("TMUCharacter.do", fpath);
	ddp->PatternCurrent (fpath);

	// Setup Permutations
	TMURiseFall[0].ArmChannelPatternFormat  =  DDP_NRZ;
	TMURiseFall[0].StartStopChannelPatternFormat  = DDP_NRZ;
	TMURiseFall[0].TMUMeasureType = MeasureRise;
	TMURiseFall[0].ARMPolarity = 	DDP_TMU_RISING,
	TMURiseFall[0].ArmComparator = 	DDP_TMU_COMP_HIGH,
	sprintf (TMURiseFall[0].permutation, "Arm:NRZ start/stop:NRZ measure:Rise Arm on:Rise ArmComp:HIGH");

	TMURiseFall[1].ArmChannelPatternFormat = DDP_NRZC;
	TMURiseFall[1].StartStopChannelPatternFormat = DDP_NRZ;
	TMURiseFall[1].TMUMeasureType = MeasureRise;
	TMURiseFall[1].ARMPolarity = DDP_TMU_FALLING;
	TMURiseFall[1].ArmComparator = 	DDP_TMU_COMP_LOW,
	sprintf (TMURiseFall[1].permutation, "Arm:NRZC start/stop:NRZ measure:Rise Arm on:Fall ArmComp:Low");

	TMURiseFall[2].ArmChannelPatternFormat = DDP_NRZ;
	TMURiseFall[2].StartStopChannelPatternFormat = DDP_NRZC;
	TMURiseFall[2].TMUMeasureType = MeasureFall;
	TMURiseFall[2].ARMPolarity = DDP_TMU_RISING;
	TMURiseFall[2].ArmComparator = 	DDP_TMU_COMP_HIGH,
	sprintf (TMURiseFall[2].permutation, "Arm:NRZ start/stop:NRZC measure:Fall Arm on:Rise ArmComp:High");

	TMURiseFall[3].ArmChannelPatternFormat = DDP_NRZC;
	TMURiseFall[3].StartStopChannelPatternFormat = DDP_NRZC;
	TMURiseFall[3].TMUMeasureType = MeasureFall;
	TMURiseFall[3].ARMPolarity = DDP_TMU_FALLING;
	TMURiseFall[3].ArmComparator = 	DDP_TMU_COMP_LOW,
	sprintf (TMURiseFall[3].permutation, "Arm:NRZC start/stop:NRZC measure:Fall Arm on:Fall ArmComp:Low");

	// Setup 
	ddp->C0Clock ("Tset1", 25000);
	ddp->T0Clock ("Tset1", 1);
	
	ddp->SetRef ("AllPins", DDP_VOL, 1.5);	
	ddp->SetRef ("AllPins", DDP_VOH, 1.5);	
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);	
	ddp->SetRef ("AllPins", DDP_VIH, 4.0);	

	ddp->SetPatternPinControl("AllPins" ,DDP_DRIVER_ON);
	ddp->SetPatternPinControl("AllPins" ,DDP_LOAD_OFF);

	ddp->Delays ("AllPins", "Tset1", DDP_HIZ, 0, 110e-9);
	ddp->Delays ("AllPins", "Tset1", DDP_DRIVE,  ARMTimeFromT0, 70e-9);	
	WaitmSec (5);

	// Permutations
	for (MeasureConditions =0; MeasureConditions <=3; MeasureConditions++)
	{
			ddp->TMUResetTMU ();
			ddp->Format("ARM", TMURiseFall[MeasureConditions].ArmChannelPatternFormat);
			ddp->Format("MEAS", TMURiseFall[MeasureConditions].StartStopChannelPatternFormat);	
			
			fprintf (tmuDataF, "%s\n", TMURiseFall[MeasureConditions].permutation);
			
			fprintf (tmuDataF, "MEAS EDGE IS RESPECTIVE to ARM EDGE\n");
			fprintf (tmuDataF, "MEAS EDGE \tTMU RESULT\tERROR CODE\n");

			for (double measChanTime =0; measChanTime < 30e-9; measChanTime +=200e-12)
			{
				ddp->Delays ("MEAS", "Tset1",  DDP_DRIVE, measChanTime, (1/(100*1e+6))*7);
			
				ddp->TMUArmChannel("ARM", TMURiseFall[MeasureConditions].ARMPolarity, TMURiseFall[MeasureConditions].ArmComparator);
				switch (TMURiseFall[MeasureConditions].TMUMeasureType)
				{
					case MeasureRise:
						ddp->TMURising (DDP_TMU_CHANNEL_ARM, "MEAS", 1e-6,	false);
					break;
					case MeasureFall:
						ddp->TMUFalling (DDP_TMU_CHANNEL_ARM, "MEAS", 1e-6, false);
					break;
				}
				ddp->BurstEnableAt( "TMURisingFalling" );
				ddp->TMUMeasure (&rResult, 0.1, false);	// Expect 10us
				ddp->TMULastError (&tmu_status);

				if (tmu_status ==0)
					
				{
					int h=0;	
					//ddp->BurstEnableAt( "TMURisingFalling" );
				}	
				


				fprintf (tmuDataF, "%e\t%e\t%i\n",  measChanTime-ARMTimeFromT0, rResult,  tmu_status);
				tester->WaitmSec(10);
				fflush(tmuDataF);
			}
	}
	fclose (tmuDataF);
}


extern "C" TESTAPP_API void funwithIIC() 
{    
	const int IIC_INSTRUMENT_SLOT= 0, 
			  SDA_PORT_ADDR=0x9,
			  SCL_PORT_ADDR=0x9,
			  SDA_BIT= 0x1,
			  SDA_IN_BIT=0x80,
			  SCL_BIT=0x02;

	const int PCA9501_A = 0x0;
	const int PCA9501_B = 0x0+1;
	int ackBack=1;
	bool chxsum;
	int porta, portb;

	iic IIC(IIC_INSTRUMENT_SLOT, SDA_PORT_ADDR, SCL_PORT_ADDR, SDA_BIT, SDA_IN_BIT, SCL_BIT, .000001);

	sprintf(IIC.m_iicEEPROM.company,  "LTX");
	sprintf(IIC.m_iicEEPROM.partnumber,  "956-1111");
	sprintf(IIC.m_iicEEPROM.version,  "01");
	sprintf(IIC.m_iicEEPROM.serialNumber,  "11111111");
	sprintf(IIC.m_iicEEPROM.timeStamp, "111DEFGHIJKLMNOPQRSTUVWXYZ");
	sprintf(IIC.m_iicEEPROM.revision,  "11");
	
	ackBack &= IIC.PCA9501_Write_BoardInfo(PCA9501_A);

	sprintf(IIC.m_iicEEPROM.company,  "LTX");
	sprintf(IIC.m_iicEEPROM.partnumber,  "956-2222");
	sprintf(IIC.m_iicEEPROM.version,  "02");
	sprintf(IIC.m_iicEEPROM.serialNumber,  "22222222");
	sprintf(IIC.m_iicEEPROM.timeStamp, "222DEFGHIJKLMNOPQRSTUVWXYZ");
	sprintf(IIC.m_iicEEPROM.revision,  "22");

	ackBack &= IIC.PCA9501_Write_BoardInfo(PCA9501_B);

while(1)
{	// beat the heck out the reading EEPROM and ports transactions 
	for (int i=0; i <2; i++)
	{
		if (i==0)
		{	ackBack &= IIC.PCA9501_Read_BoardInfo(PCA9501_A, &chxsum);
			tester->DLog(AUTONUM, "EEPROM A"); 
			tester->DLog(AUTONUM, "Chxsum Valid", chxsum, true, true, U_BOOL);
			if (ackBack!= ACK)
			{
				tester->SetFailed();
				tester->DLog(AUTONUM, "ACK error after reading EEPROMA");
			}
		}
		if (i==1)
		{	ackBack &= IIC.PCA9501_Read_BoardInfo(PCA9501_B, &chxsum);
			tester->DLog(AUTONUM, "EEPROM B"); 
			tester->DLog(AUTONUM, "Chxsum Valid", chxsum, true, true, U_BOOL);
			if (ackBack!= ACK)
			{
				tester->SetFailed();
				tester->DLog(AUTONUM, "ACK error after reading EEPROMA");
			}
		}
		
		tester->DLog(AUTONUM, "Company", IIC.m_iicEEPROM.company);
		tester->DLog(AUTONUM, "Partnumber", IIC.m_iicEEPROM.partnumber);
		tester->DLog(AUTONUM, "version", IIC.m_iicEEPROM.version);
		tester->DLog(AUTONUM, "serialNumber", IIC.m_iicEEPROM.serialNumber);
		tester->DLog(AUTONUM, "timeStamp", IIC.m_iicEEPROM.timeStamp);
		tester->DLog(AUTONUM, "revision", IIC.m_iicEEPROM.revision);
	}

	for (i=0; i<256; i++) // port banging
	{
		ackBack &= IIC.PCA9501_PortOut(PCA9501_A, i);
		ackBack &= IIC.PCA9501_PortOut(PCA9501_B, (255-i));

		ackBack &= IIC.PCA9501_PortIn(PCA9501_A, &porta);
		ackBack &= IIC.PCA9501_PortIn(PCA9501_B, &portb);
		
		if (ackBack!= ACK)
		{
			tester->SetFailed();
			tester->DLog(AUTONUM, "ACK error after wrinting/reading ports");
		}

		if (porta != i)
		{
			tester->SetFailed();
			tester->DLog(AUTONUM, "porta failed readback");
		}

		if (portb != (255-i))
		{
			tester->SetFailed();
			tester->DLog(AUTONUM, "portb failed readback");
		}
	}
}

}
extern "C" TESTAPP_API void schmoo() 
{   
	 DigAcCal dac;
	 
	 schmooParams schmoo;
	 
	 ddp->MasterClock(DDP_INTERNAL_CLOCK, gMclk);
	 ddp->C0Clock("Tset1", 10); 
	 ddp->T0Clock("Tset1",1);	
	
	ddp->SetClock(ALLPINS, DDP_T0);
	ddp->SetRef(ALLPINS, DDP_VIH, 2.0, TRUE);
	ddp->SetRef(ALLPINS, DDP_VIL, 1.0, TRUE);
	ddp->SetUserPinControl(ALLPINS, DDP_LOAD_OFF);
	ddp->ClearRelays();

	ddp->Format(ALLPINS, DDP_CLKE);
	
	ddp->Delays (ALLPINS, "Tset1", DDP_HIZ, 0 * (1/gMclk), 500 * (1/gMclk), FALSE);
	ddp->Delays (ALLPINS, "Tset1", DDP_DRIVE, 11 * (1/gMclk), 15 * (1/gMclk), FALSE);
	 
	ddp->BurstEnableAt("burst_self");
	ddp->ForceIdle();

	schmoo.VInterval.LoV =0;
	schmoo.VInterval.HiV = 4;
	schmoo.TInterval.startTime =0;
	schmoo.TInterval.endTime = 500e-9;
	schmoo.TstepsOverInterval = 50;
	schmoo.VstepsOverInterval = 50;
	
	dac.AcquireEdgesoverInterval("1", schmoo);
 	 
}

