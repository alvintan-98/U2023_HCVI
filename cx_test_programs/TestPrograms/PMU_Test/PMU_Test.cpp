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
#include "PMU_Test.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

// User Defined Constants
#define MCLOCK_FREQ		100.0e6
#define	NUM_AVERAGES	1000

// User Defined Global Variables
int		slot;
int 	DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
double	CM_Gain_Factor_10uA, CM_Gain_Factor_100uA, CM_Gain_Factor_1mA, CM_Gain_Factor_40mA;
double	CM_Offset_Factor_10uA, CM_Offset_Factor_100uA, CM_Offset_Factor_1mA, CM_Offset_Factor_40mA;

// User Defined Functions
void PMU_Noise_Test (int slot);
void dd_init ( void );
void Sample_Data (void);
void Linearity_Test (void);
void PMU_S_OVI_Measure (void);
void C_Mode_Calibrate (void);

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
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

extern "C" TESTAPP_API void Noise_Test() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

	PMU_Noise_Test (slot);
}

extern "C" TESTAPP_API void Linearity_Test_UsingOVI() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

	Linearity_Test ();


}

extern "C" TESTAPP_API void Data_Sample_Test() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

	Sample_Data ();


}

extern "C" TESTAPP_API void PMU_OVI_MeasureV_Test() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

	PMU_S_OVI_Measure ();


}

extern "C" TESTAPP_API void Initialize_PMU_Test() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters
  char		buff[128];
  int		dpcCount = 0,i,j,unit,pin;
  DpcSys	*pDPC[ACTUAL_TESTHEAD_SLOTS];

	slot = tester->GetGParmInt ("DPC_SlotNumber");
	dpcCount = 0;
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS; i++)
		DPCSlotNum[i] = 0;
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		if (dpc->IsDpc(i)) {
			ddp->GetUnitMap(1, i, &unit);
			if ( unit > 0 )
				ddp->UnMapPinCard(1, unit);
			if (ddp->MapPinCard(dpcCount + 1, i )) {
				sprintf (buff, "MapPinCard Error Slot %d, ABORTING",i);
				tester->DLog (AUTONUM, "DSQ Checker", buff);
				return;
			}
			DPCSlotNum[dpcCount] = i;
			pDPC[dpcCount] = dpc_cards[dpcCount];
			dpcCount++;
		}
	}
	for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
		for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
			ddp->DutPin(1, (DPCSlotNum[i]),j, &pin);
			if ( pin > 0 )
				ddp->UnMapDutPin(1, pin);
			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			ddp->MapDUTPin(((i * 16) + j), DPCSlotNum[i], j);
		}
	}
	GetFilePath("PMU_Test_pattern.do", buff);
	ddp->PatternLoad (buff);
	ddp->PatternCurrent (buff);
	dd_init ();
}

extern "C" TESTAPP_API void Finish_PMU_Test() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters
  char		buff[128];

	GetFilePath("PMU_Test_pattern.do", buff);
	ddp->PatternUnLoad (buff);
}

// User Defined Functions

void PMU_Noise_Test (int slot)
{
  char				ChanNumStr[8],buff[128];
  int				chanNum = 1, i, j;
  double			voltage, measured_current_ave, corrected_current1, corrected_current2, PMUmeasI[1], correction;
  FILE				*stream;
  DDP_PMU_I_RANGE	range;

	sprintf (ChanNumStr, "%d",chanNum);
	sprintf (buff,"NoiseDataLog.txt");
	stream  = fopen( buff, "w" );

	C_Mode_Calibrate ();
	ddp->ClearRelays ();
	ddp->PMUSetMeasureI (ChanNumStr, DDP_I_RANGE_10UA, 0.0);
	WaitmSec (1000);
	for (j = 0;j < 4;j++) {
		range = (DDP_PMU_I_RANGE)j;
		fprintf (stream, "Current Range  %d\n", j);
		for (voltage = -2.0; voltage <= 7.0; voltage += 0.5) {
			ddp->PMUSetMeasureI (ChanNumStr, range, voltage);
			WaitmSec (100);
			measured_current_ave = 0.0;
			for (i = 0; i < NUM_AVERAGES; i++) {
				ddp->PMUMeasure (ChanNumStr, PMUmeasI);
				measured_current_ave += PMUmeasI[0];
			}
			measured_current_ave = measured_current_ave/(double)NUM_AVERAGES;
			switch (j) {
			case 0:
				correction = CM_Gain_Factor_10uA*voltage;
				corrected_current1 = measured_current_ave - correction;
				corrected_current2 = corrected_current1 - CM_Offset_Factor_10uA;
				fprintf (stream, "%lf %lf %lf %lf \n",voltage, measured_current_ave*1e9, corrected_current1*1e9, corrected_current2*1e9);
				break;
			case 1:
				correction = CM_Gain_Factor_100uA*voltage;
				corrected_current1 = measured_current_ave - correction;
				corrected_current2 = corrected_current1 - CM_Offset_Factor_100uA;
				fprintf (stream, "%lf %lf %lf %lf \n",voltage, measured_current_ave*1e9, corrected_current1*1e9, corrected_current2*1e9);
				break;
			case 2:
				correction = CM_Gain_Factor_1mA*voltage;
				corrected_current1 = measured_current_ave - correction;
				corrected_current2 = corrected_current1 - CM_Offset_Factor_1mA;
				fprintf (stream, "%lf %lf %lf %lf \n",voltage, measured_current_ave*1e9, corrected_current1*1e9, corrected_current2*1e9);
				break;
			case 3:
				correction = CM_Gain_Factor_40mA*voltage;
				corrected_current1 = measured_current_ave - correction;
				corrected_current2 = corrected_current1 - CM_Offset_Factor_40mA;
				fprintf (stream, "%lf %lf %lf %lf \n",voltage, measured_current_ave*1e9, corrected_current1*1e9, corrected_current2*1e9);
				break;
			default:
				break;
			}
			tester->DLog (0, "PMU Test", measured_current_ave, U_nA);
		}
		fprintf (stream, "\n");
	}
	fclose (stream);
	ddp->ClearRelays ();
}

void Sample_Data (void)
{
  char				ChanNumStr[8];
  int				ChanNum = 1,i;
  double			PMUmeasI[1], voltage, measured_current_ave = 0.0;

  FILE				*streamSamples;

	sprintf (ChanNumStr, "%d", ChanNum);
	voltage = 0;
	measured_current_ave = 0.0;
	ddp->ClearRelays ();
	streamSamples = fopen ("sampleData.txt","w");
	ddp->PMUSetMeasureI (ChanNumStr, DDP_I_RANGE_10UA, voltage);
	WaitmSec (1000);
	for (voltage = -2.0; voltage <= 7.0; voltage += 1.0) {
		ddp->PMUSetMeasureI (ChanNumStr, DDP_I_RANGE_10UA, voltage);
		WaitmSec (100);
		fprintf (streamSamples, "VOLTAGE RANGE %lf\n\n", voltage);
		for (i=0;i<300;i++) {
			ddp->PMUMeasure (ChanNumStr, &PMUmeasI[0]);
			measured_current_ave += PMUmeasI[0];
		}
		measured_current_ave /= 300.0;
		fprintf (streamSamples, "%lf\n",measured_current_ave*1e9);
		fprintf (streamSamples, "\n");
	}
	fclose (streamSamples);
}

void Linearity_Test (void)
{
  char				ChanNumStr[8],buff[128];;
  int				chanNum = 1, i, j;
  UINT				g_firstOviBoard = 0;
  double			voltage, measured_current_ave, PMUmeasI[NUM_AVERAGES];

  FILE				*streamData;
  DDP_PMU_I_RANGE	range;

	sprintf (ChanNumStr, "%d",chanNum);
	sprintf (buff,"LinearLog.txt");
	streamData  = fopen( buff, "w" );

	ddp->ClearRelays ();

	for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
		if (! g_firstOviBoard)
			if (ovi->IsOvi(i))
				g_firstOviBoard = i;

	ovi->BoardInit (g_firstOviBoard);
	ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	ovi->SetRelays (g_firstOviBoard, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetCurrent (g_firstOviBoard, 1, 0.0, 7.0, -7.0, OVI_RANGE_5UA);
	ddp->PinRelay (ChanNumStr, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay (ChanNumStr, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	WaitmSec (100);
	ovi->GateOn(g_firstOviBoard, 1);
	WaitmSec (100);

	ddp->PMUSetMeasureI (ChanNumStr, DDP_I_RANGE_10UA, 0.0);
	WaitmSec (1000);
	for (j = 0;j < 4;j++) {
		range = (DDP_PMU_I_RANGE)j;
		fprintf (streamData, "Current Range  %d\n", j);
		for (voltage = -2.0; voltage <= 7.0; voltage += 0.5) {
			ddp->PMUSetMeasureI (ChanNumStr, range, voltage);
			WaitmSec (500);
			measured_current_ave = 0.0;
			for (i = 0; i < NUM_AVERAGES; i++) {
				ddp->PMUMeasure (ChanNumStr, &PMUmeasI[i]);
				measured_current_ave += PMUmeasI[i];
			}
			measured_current_ave = measured_current_ave/(double)NUM_AVERAGES;
			fprintf (streamData, "Average per %d = %lf\n",NUM_AVERAGES, measured_current_ave*1e9);
			tester->DLog (0, "PMU Test", measured_current_ave, U_nA);
		}
		fprintf (streamData, "\n");
	}
	fclose (streamData);
	ddp->ClearRelays ();
}

void PMU_S_OVI_Measure (void)
{
  char				ChanNumStr[8];
  int				chanNum = 1, i, j;
  UINT				g_firstOviBoard = NULL;
  double			voltage, measured_current_ave, PMUmeasI[NUM_AVERAGES];
  double			valueIOVI = 1.0*1e-6, valueV_OVI;
  FILE				*stream;
  DDP_PMU_I_RANGE	range;
  VI_RANGES			iRange = VI_RANGE_AUTO;
  VI_RANGES			measureRange = VI_RANGE_16V;

	sprintf (ChanNumStr, "%d",chanNum);
	stream  = fopen("PMU_OVIDataLog.txt", "w");

	ddp->ClearRelays ();
	// Set Up OVI to Measure Voltage on CAL. bus
	for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
		if (! g_firstOviBoard)
			if (ovi->IsOvi(i)) {
				g_firstOviBoard = i;
				break;
			}
	ovi->BoardInit (g_firstOviBoard);
	ovi->ConnectLocalGroundSense (g_firstOviBoard, VI_RELAY_CLOSE);
	// Connect CAL Bus to OVI Input
	ovi->SetRelays (g_firstOviBoard, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->SetMeasure (g_firstOviBoard, 1, VI_MODE_VOLTAGE, VI_RANGE_AUTO);
	ovi->SetCurrent (g_firstOviBoard, 1, 1.0*1e-6, 7.0, -7.0, OVI_RANGE_5UA);
	//iRange = VI_RANGE_AUTO;
	// Connect PMU to CAL bus
	ddp->PinRelay (ChanNumStr, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay (ChanNumStr, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	WaitmSec (100);
	ovi->GateOn(g_firstOviBoard, 1);
	WaitmSec (100);
	valueV_OVI = ovi->MeasureVoltage (g_firstOviBoard, 1);

	ddp->PMUSetMeasureI (ChanNumStr, DDP_I_RANGE_10UA, 0.0);
	WaitmSec (1000);
	for (j = 0;j < 4;j++) {
		switch (j) {
		case 0:
			valueIOVI = 1.0*1e-6;
			iRange = VI_RANGE_5UA;
			break;
		case 1:
			valueIOVI = 10.0*1e-6;
			iRange = VI_RANGE_50UA;
			break;
		case 2:
			valueIOVI = 100.0*1e-6;
			iRange = VI_RANGE_5MA;
			break;
		case 3:
			valueIOVI = 4.0*1e-3;
			iRange = VI_RANGE_50MA;
			break;
		default:
			break;
		}
		ovi->SetCurrent (g_firstOviBoard, 1, valueIOVI, 7.0, -7.0, iRange, measureRange);
		WaitmSec (10);
		range = (DDP_PMU_I_RANGE)j;
		fprintf (stream, "Current Range  %d\n", j);
		for (voltage = -2.0; voltage <= 7.0; voltage += 0.1) {
			ddp->PMUSetMeasureI (ChanNumStr, range, voltage);
			WaitmSec (100);
			measured_current_ave = 0.0;
			for (i = 0; i < NUM_AVERAGES; i++) {
				ddp->PMUMeasure (ChanNumStr, &PMUmeasI[i]);
				measured_current_ave += PMUmeasI[i];
			}
			valueV_OVI = ovi->MeasureVoltage (g_firstOviBoard, 1);
			measured_current_ave = measured_current_ave/(double)NUM_AVERAGES;
			fprintf (stream, "PMU I, PMU V, OVI V %lf %lf\n",measured_current_ave*1e9, valueV_OVI);
			tester->DLog (0, "PMU Test", measured_current_ave, U_nA);
		}
		fprintf (stream, "\n");
	}
	fclose (stream);
	ddp->ClearRelays ();
}

void delay_func_setup ( void )
{
  int		div_T0,div_C0;
  double	EnableEnd,T0_period;

	// The period and edge delays are programmed as shown below:
	//
	//				   T0					T0					T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  | 
	//
	// "Tset1" Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|_________
	// Drive_Data  _______|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window _______|~~|_________________________________
	//
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );
	// Set up the clocks
	div_T0 = 10;
	div_C0 = 10;
	ddp->C0Clock ("Tset1", div_C0);				// Set C0 = 10 mclk periods
	ddp->T0Clock ("Tset1", div_T0);				// Set T0 = 2 c0clk periods
	ddp->ClockSelect ("Pins1_16", DDP_T0);	// Set "Pins1_16" at T0 rate
	T0_period = ((double)div_T0 * (double)div_C0)/MCLOCK_FREQ;
	EnableEnd = T0_period;

	// Set up Drive period with TSET 1
	// Drive Enable Window: Enable Always
	ddp->Delays ("Pins1_16", "Tset1", DDP_HIZ, 0.0, T0_period);
	// Drive Data Window:
	ddp->Delays ("Pins1_16", "Tset1", DDP_DRIVE,   0.0, 75.0*1e-9);
	// Compare Window:
	ddp->Delays ("Pins1_16", "Tset1", DDP_COMPARE, 70.0*1e-9, 90.0*1e-9);

} // delay_func_setup

void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef ("Pins1_16",  DDP_VIL, 0.0);	// driver low level
		ddp->SetRef ("Pins1_16",  DDP_VIH, 2.4);	// driver high level
		ddp->SetRef ("Pins1_16", DDP_VOL, 1.2);	// comparator low level
		ddp->SetRef ("Pins1_16", DDP_VOH, 1.2);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef ("Pins1_16", DDP_IOL, 4e-3, true);	// 4mA sink current
		ddp->SetRef ("Pins1_16", DDP_IOH, 4e-3, true);	// 4mA source current
		ddp->SetRef ("Pins1_16", DDP_VC,  2.0,  true);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef ("Pins1_16", DDP_VS, 4, true);		// was 4, fixed receive test 20 bit lsbf
} // level_func_setup

void dd_init ( void )
{
	// Set up the levels, delays and formats
	delay_func_setup(); 				// set the clocks and delays
	level_func_setup(); 				// set the drive, compare, load levels
	ddp->Format ("Pins1_16", DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
	ddp->KeepAliveTset ("Tset1"); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable("Pins1_16"); 	// Disable keep alive
	ddp->KeepAlive ("Pins1_16", DDP_P);	// Set keepalive/idle data to previous
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearUserPinControl ("Pins1_16");
	// All Channels Drive LOW
	ddp->SetUserPinControl( "Pins1_16", DDP_DATA_LOW );
	ddp->SetUserPinControl( "Pins1_16", DDP_DRIVER_ON );
	ddp->SetUserPinControl( "Pins1_16", DDP_LOAD_OFF );
} // dd_init

// CM_Gain_Factor_10uA, CM_Gain_Factor_100uA, CM_Gain_Factor_1mA, CM_Gain_Factor_40mA
void C_Mode_Calibrate (void)
{
  char				ChanNumStr[8];
  int				chanNum = 1, i, j;
  double			voltage, measured_current_ave, calPointHigh, calPointLow, PMUmeasI[1];
  DDP_PMU_I_RANGE	range;

	sprintf (ChanNumStr, "%d",chanNum);
	ddp->ClearRelays ();
	WaitmSec (10);
	for (j = 0;j < 4;j++) {
		range = (DDP_PMU_I_RANGE)j;
		voltage = -1.0;
		ddp->PMUSetMeasureI (ChanNumStr, range, voltage);
		WaitmSec (100);
		measured_current_ave = 0.0;
		for (i = 0; i < NUM_AVERAGES; i++) {
			ddp->PMUMeasure (ChanNumStr, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		measured_current_ave = measured_current_ave/(double)NUM_AVERAGES;
		calPointLow = measured_current_ave;

		voltage = 0.0;
		ddp->PMUSetMeasureI (ChanNumStr, range, voltage);
		WaitmSec (100);
		measured_current_ave = 0.0;
		for (i = 0; i < NUM_AVERAGES; i++) {
			ddp->PMUMeasure (ChanNumStr, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		measured_current_ave = measured_current_ave/(double)NUM_AVERAGES;
		switch (j) {
		case 0:
			CM_Offset_Factor_10uA = measured_current_ave;
			break;
		case 1:
			CM_Offset_Factor_100uA = measured_current_ave;
			break;
		case 2:
			CM_Offset_Factor_1mA = measured_current_ave;
			break;
		case 3:
			CM_Offset_Factor_40mA = measured_current_ave;
			break;
		default:
			break;
		}
		
		voltage = 6.0;
		ddp->PMUSetMeasureI (ChanNumStr, range, voltage);
		WaitmSec (100);
		measured_current_ave = 0.0;
		for (i = 0; i < NUM_AVERAGES; i++) {
			ddp->PMUMeasure (ChanNumStr, PMUmeasI);
			measured_current_ave += PMUmeasI[0];
		}
		measured_current_ave = measured_current_ave/(double)NUM_AVERAGES;
		calPointHigh = measured_current_ave;
		switch (j) {
		case 0:
			CM_Gain_Factor_10uA = (calPointHigh - calPointLow)/7.0;
			break;
		case 1:
			CM_Gain_Factor_100uA = (calPointHigh - calPointLow)/7.0;
			break;
		case 2:
			CM_Gain_Factor_1mA = (calPointHigh - calPointLow)/7.0;
			break;
		case 3:
			CM_Gain_Factor_40mA = (calPointHigh - calPointLow)/7.0;
			break;
		default:
			break;
		}
	}
}