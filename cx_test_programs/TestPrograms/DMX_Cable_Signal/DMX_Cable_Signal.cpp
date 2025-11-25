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
#include "DMX_Cable_Signal.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

// User defined stuff
#define MCLOCK_FREQ		100.0e6
#define	SINGLE_CABLE	int 16
#define	DUAL_CABLE		int 32
#define nS *1e-9

int 				DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
UINT				slotNum;

void Single_Channel_Test ( void );
void Dual_Channel_Test ( void );
void DMX_Test_Init ( void );
void dd_init ( int cable );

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

}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

// TESTS
void Single_Channel_Test ( void )
{
  char	ChanNum[8],buff[128];
  short	pin1 = 1, pin2 = 6;
  int	chNum,div_T0,div_C0;

	GetFilePath("DMX_pattern.do", buff);
	ddp->PatternLoad (buff);
	ddp->PatternCurrent (buff);
	dd_init (16);
	ddp->SetRef( "Pins1_16", DDP_VIH, 5.0);
	WaitmSec (5);
	ddp->Delays ("Pins1_16", "Tset1", DDP_DRIVE,   0.0, 100.0*1e-9);
	ddp->PinRelayState( "Pins1_16", DDP_DRIVE_SENSE );
	ddp->Format ("Pins1_16", DDP_CLK);
	div_T0 = 1;
	div_C0 = 20;					// 5 MHZ
	ddp->C0Clock ("Tset1", div_C0);	// T0 Period of (20/100)*1e-6 = 200 nSec
	ddp->T0Clock ("Tset1", div_T0);
	for (chNum = 1; chNum <= 16;chNum++) {
		sprintf (ChanNum,"%d",chNum);
		// Prepare to Drive PATTERN Data
		ddp->SetPatternPinControl( ChanNum, DDP_DATA_LOW );
		ddp->SetPatternPinControl( ChanNum, DDP_DRIVER_ON );
		// BURST
		ddp->BurstEnableAt ("Test_Loop");
		sprintf (buff,"Single Channel %s/nPress A Key When Ready",ChanNum);
		tester->PromptBox(buff,MB_OK);
		ddp->SetUserPinControl(ChanNum, DDP_DATA_LOW);
		ddp->SetUserPinControl(ChanNum, DDP_DRIVER_ON);
	}
	ddp->ForceIdle ();
	ddp->ClearRelays ();
	GetFilePath("DMX_pattern.do", buff);
	ddp->PatternUnLoad (buff);
}

void Dual_Channel_Test ( void )
{
  char	ChanNum[8],buff[128];
  short	pin1 = 1, pin2 = 6;
  int	chNum,div_T0,div_C0;

	GetFilePath("DMX_pattern32.do", buff);
	ddp->PatternLoad (buff);
	ddp->PatternCurrent (buff);
	dd_init (32);
	ddp->SetRef( "Pins1_32", DDP_VIH, 5.0);
	WaitmSec (5);
	ddp->Delays ("Pins1_32", "Tset1", DDP_DRIVE,   0.0, 100.0*1e-9);
	ddp->PinRelayState( "Pins1_32", DDP_DRIVE_SENSE );
	ddp->Format ("Pins1_32", DDP_CLK);
	div_T0 = 1;
	div_C0 = 20;					// 5 MHZ
	ddp->C0Clock ("Tset1", div_C0);	// T0 Period of (20/100)*1e-6 = 200 nSec
	ddp->T0Clock ("Tset1", div_T0);
	for (chNum = 1; chNum <= 32;chNum++) {
		sprintf (ChanNum,"%d",chNum);
		// Prepare to Drive PATTERN Data
		ddp->SetPatternPinControl( ChanNum, DDP_DATA_LOW );
		ddp->SetPatternPinControl( ChanNum, DDP_DRIVER_ON );
		// BURST
		ddp->BurstEnableAt ("Test_Loop");
		sprintf (buff,"Single Channel %s/nPress A Key When Ready",ChanNum);
		tester->PromptBox(buff,MB_OK);
		ddp->SetUserPinControl(ChanNum, DDP_DATA_LOW);
		ddp->SetUserPinControl(ChanNum, DDP_DRIVER_ON);
	}
	ddp->ForceIdle ();
	ddp->ClearRelays ();
	GetFilePath("DMX_pattern32.do", buff);
	ddp->PatternUnLoad (buff);
}

extern "C" TESTAPP_API void DMX_MultiChannelTest() 
{
  char		PinName[8], buff[128];
  int		div_T0,div_C0;
  int		StartPin, StopPin,PinNum;

	GetFilePath("DMX_pattern.do", buff);
	ddp->PatternLoad (buff);
	ddp->PatternCurrent (buff);
	dd_init (16);
	ddp->ClearRelays ();
	div_T0 = 1;
	div_C0 = 20;					// 5 MHZ
	ddp->C0Clock ("Tset1", div_C0);	// T0 Period of (20/100)*1e-6 = 200 nSec
	ddp->T0Clock ("Tset1", div_T0);
	// Set Parameters for selected pin sequence
	StartPin = tester->GetGParmInt ("FirstChannel");
	StopPin = tester->GetGParmInt ("LastChannel");
	for (PinNum = StartPin; PinNum < StopPin+1;PinNum++) {
		sprintf (PinName,"%d",PinNum);
		ddp->SetRef( PinName, DDP_VIH, 5.0);
		ddp->SetRef( PinName, DDP_VIH, 5.0);
		ddp->Format (PinName, DDP_CLK);
		ddp->PinRelayState(PinName, DDP_DRIVE_SENSE );
		// All Channels Drive LOW
		ddp->SetUserPinControl( PinName, DDP_DATA_LOW );
		ddp->SetUserPinControl( PinName, DDP_DRIVER_ON );
		ddp->SetUserPinControl( PinName, DDP_LOAD_OFF );
		WaitmSec (5);
	}

	for (PinNum = StartPin; PinNum < StopPin+1;PinNum++) {
		sprintf (PinName,"%d",PinNum);
		ddp->SetPatternPinControl( PinName, DDP_DATA_LOW );
		ddp->SetPatternPinControl( PinName, DDP_DRIVER_ON );
	}

	ddp->BurstEnableAt ("Test_Loop");
	tester->PromptBox("Coax/DIN Cable Test 1 MHZ\nPress A Key When Ready",MB_OK);
	ddp->ForceIdle ();
	GetFilePath("DMX_pattern.do", buff);
	ddp->PatternUnLoad (buff);
}

// Utilities
void DMX_Test_Init ( void )
{
  char		buff[128];
  int		dpcCount = 0,i,j,unit,pin;
  DpcSys	*pDPC[ACTUAL_TESTHEAD_SLOTS];

	slotNum = tester->GetGParmInt ("Slot");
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
	if (slotNum == 0)
		slotNum = DPCSlotNum[0];
	ddp->ClearRelays ();
}

void delay_func_setup (int cable)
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
	if (cable == 16)
		ddp->ClockSelect ("Pins1_16", DDP_T0);	// Set "Pins1_16" at T0 rate
	else
		ddp->ClockSelect ("Pins1_32", DDP_T0);	// Set "Pins1_16" at T0 rate
	T0_period = ((double)div_T0 * (double)div_C0)/MCLOCK_FREQ;
	EnableEnd = T0_period;

	// Set up Drive period with TSET 1
	// Drive Enable Window: Enable Always
	if (cable == 16) {
		ddp->Delays ("Pins1_16", "Tset1", DDP_HIZ, 0.0, T0_period);
		// Drive Data Window:
		ddp->Delays ("Pins1_16", "Tset1", DDP_DRIVE,   0.0, 75.0*1e-9);
		// Compare Window:
		ddp->Delays ("Pins1_16", "Tset1", DDP_COMPARE, 70.0*1e-9, 90.0*1e-9);
	}
	else {
		ddp->Delays ("Pins1_32", "Tset1", DDP_HIZ, 0.0, T0_period);
		// Drive Data Window:
		ddp->Delays ("Pins1_32", "Tset1", DDP_DRIVE,   0.0, 75.0*1e-9);
		// Compare Window:
		ddp->Delays ("Pins1_32", "Tset1", DDP_COMPARE, 70.0*1e-9, 90.0*1e-9);
	}
} // delay_func_setup

void level_func_setup (int cable)
{
	if (cable == 16) {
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
	}
	else {
	// Set drive and compare reference voltages
		ddp->SetRef ("Pins1_32",  DDP_VIL, 0.0);	// driver low level
		ddp->SetRef ("Pins1_32",  DDP_VIH, 2.4);	// driver high level
		ddp->SetRef ("Pins1_32", DDP_VOL, 1.2);	// comparator low level
		ddp->SetRef ("Pins1_32", DDP_VOH, 1.2);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef ("Pins1_32", DDP_IOL, 4e-3, true);	// 4mA sink current
		ddp->SetRef ("Pins1_32", DDP_IOH, 4e-3, true);	// 4mA source current
		ddp->SetRef ("Pins1_32", DDP_VC,  2.0,  true);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef ("Pins1_32", DDP_VS, 4, true);		// was 4, fixed receive test 20 bit lsbf
	}
} // level_func_setup

void dd_init ( int cable )
{
	// Set up the levels, delays and formats
	delay_func_setup(cable); 				// set the clocks and delays
	level_func_setup(cable); 				// set the drive, compare, load levels
	if (cable == 16)
		ddp->Format ("Pins1_16", DDP_NRZ); 	// set non-return to zero format
	else
		ddp->Format ("Pins1_32", DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
	ddp->KeepAliveTset ("Tset1"); 		// Assign keep alive tset = 1
	if (cable == 16) {
		ddp->KeepAliveDisable("Pins1_16"); 	// Disable keep alive
		ddp->KeepAlive ("Pins1_16", DDP_P);	// Set keepalive/idle data to previous
	}
	else {
		ddp->KeepAliveDisable("Pins1_32"); 	// Disable keep alive
		ddp->KeepAlive ("Pins1_32", DDP_P);	// Set keepalive/idle data to previous
	}
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	if (cable == 16) {
		ddp->ClearUserPinControl ("Pins1_16");
		// All Channels Drive LOW
		ddp->SetUserPinControl( "Pins1_16", DDP_DATA_LOW );
		ddp->SetUserPinControl( "Pins1_16", DDP_DRIVER_ON );
		ddp->SetUserPinControl( "Pins1_16", DDP_LOAD_OFF );
	}
	else {
		ddp->ClearUserPinControl ("Pins1_32");
		// All Channels Drive LOW
		ddp->SetUserPinControl( "Pins1_32", DDP_DATA_LOW );
		ddp->SetUserPinControl( "Pins1_32", DDP_DRIVER_ON );
		ddp->SetUserPinControl( "Pins1_32", DDP_LOAD_OFF );
	}
} // dd_init

// Test Sequence

extern "C" TESTAPP_API void DMX_Init_Test() 
{   //Test Program Start 
	ddp->Init ();
	tester->DLog (0,"DMX Cable Test Initialization", "START");
    DMX_Test_Init ();
	tester->DLog (0,"DMX Cable Test Initialization", "DONE");
}

extern "C" TESTAPP_API void DMX_Single_Channel() 
{   //Test Program Start 
	tester->DLog (0,"DMX Cable Test Coax 1 Channel", "START");
    Single_Channel_Test ();
	tester->DLog (0,"DMX Cable Test Coax 1 Channel", "DONE");
}

extern "C" TESTAPP_API void Test_Dual_Cable ()
{
	tester->DLog (0,"DMX Cable Test Coax 1 Channel", "START");
    Dual_Channel_Test ();
	tester->DLog (0,"DMX Cable Test Coax 1 Channel", "DONE");
}

extern "C" TESTAPP_API void DMX_FinishTest() 
{   // 
	ddp->Init ();
}

extern "C" TESTAPP_API void CrossTalkTest() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters
  char		PinName[8],PinUTName[8];
  int		div_T0,div_C0;
  int		StartPin, StopPin,PinUnderTest;

	ddp->ClearRelays ();
	div_T0 = 1;
	div_C0 = 20;					// 5 MHZ
	ddp->C0Clock ("Tset1", div_C0);	// T0 Period of (20/100)*1e-6 = 200 nSec
	ddp->T0Clock ("Tset1", div_T0);
	// Set Parameters for selected pin sequence
	StartPin = tester->GetGParmInt ("FirstChannel");
	StopPin = tester->GetGParmInt ("LastChannel");
	PinUnderTest = tester->GetGParmInt ("ChanUnderTest");
	sprintf (PinUTName,"%d",PinUnderTest);
	ddp->PinRelayState(PinUTName, DDP_DRIVE_SENSE );
	ddp->SetUserPinControl(PinUTName, DDP_DATA_LOW);
	ddp->SetUserPinControl(PinUTName, DDP_DRIVER_ON);

	sprintf (PinName,"%d",StartPin);
	ddp->SetRef( PinName, DDP_VIH, 5.0);
	ddp->SetRef( PinName, DDP_VIH, 5.0);
	ddp->Format (PinName, DDP_CLK);
	ddp->PinRelayState(PinName, DDP_DRIVE_SENSE );
	ddp->SetPatternPinControl( PinName, DDP_DATA_LOW );
	ddp->SetPatternPinControl( PinName, DDP_DRIVER_ON );
	sprintf (PinName,"%d",StopPin);
	ddp->SetRef( PinName, DDP_VIH, 5.0);
	ddp->SetRef( PinName, DDP_VIH, 5.0);
	ddp->Format (PinName, DDP_CLK);
	ddp->PinRelayState(PinName, DDP_DRIVE_SENSE );
	ddp->SetPatternPinControl( PinName, DDP_DATA_LOW );
	ddp->SetPatternPinControl( PinName, DDP_DRIVER_ON );


	ddp->BurstEnableAt ("Test_Loop");
	tester->PromptBox("Coax/DIN Cable Test 1 MHZ\nPress A Key When Ready",MB_OK);
	ddp->ForceIdle ();
}

extern "C" TESTAPP_API void LS7404() 
{
	char	buff[128];
	short	pin1 = 1, pin2 = 6;
	int	div_T0,div_C0; //chNum
	double  Iol, Ioh;
	BOOL    timeOut[2], failState;
	
	GetFilePath("DMX7404_pattern.do", buff);
	ddp->PatternLoad (buff);
	ddp->PatternCurrent (buff);
	dd_init (16);
	
	ovi->SetVoltage("VCC", 5.0 V, 49.0 mA, -49.0 mA);	// Vdd 3.3V
	ovi->Connect   ("VCC", VI_REMOTE);
	ovi->GateOn    ("VCC");
	
	ddp->SetRef( "LS7404", DDP_VIH, 5.0);
	WaitmSec (5);
	ddp->Format ("LS7404", DDP_RZ);
	ddp->Delays ("LS7404", "Tset1", DDP_DRIVE,     0.0 nS,  25.0 nS);
	ddp->Delays ("LS7404", "Tset1", DDP_COMPARE,  15.0 nS,  20.0 nS);
	ddp->Delays ("LS7404", "Tset1", DDP_HIZ,       0.0 nS,  50.0 nS);
	ddp->PinRelayState( "LS7404", DDP_DRIVE_SENSE );

	div_T0 = 2;
	div_C0 = 2;					// 5 MHZ
	ddp->C0Clock ("Tset1", div_C0);	// T0 Period of (20/100)*1e-6 = 200 nSec
	ddp->T0Clock ("Tset1", div_T0);
	
	// Prepare to Drive PATTERN Data
	ddp->SetPatternPinControl( "LS7404", DDP_DATA_LOW );
	ddp->SetPatternPinControl( "LS7404", DDP_DRIVER_ON );
	ddp->SetPatternPinControl( "LS7404", DDP_LOAD_ON );

	ddp->SetUserPinControl("3", DDP_DATA_LOW);
	ddp->SetUserPinControl("3", DDP_DRIVER_ON );
	ddp->SetUserPinControl("3", DDP_LOAD_OFF );

	if (false)
	{
	ddp->SetUserPinControl("3", DDP_LOAD_ON );
	ddp->SetRef ("3", DDP_VOL, 2.0);	// comparator low level
	ddp->SetRef ("3", DDP_VOH, 2.0);	// comparator high level
	Iol = 1e-3;
	Ioh = 1e-3;
	ddp->SetRef ("3", DDP_IOL, Iol, true);	// 1mA sink current
	ddp->SetRef ("3", DDP_IOH, Ioh, true);	// 1mA source current
	}

	// BURST
	ddp->BurstEnableAt ("Test_Loop");
	sprintf (buff,"Press A Key When Ready");
	tester->PromptBox(buff,MB_OK);

	ddp->SetPatternPinControl( "LS7404", DDP_DRIVER_OFF );

	ddp->SetUserPinControl("LS7404", DDP_DATA_LOW);
	ddp->SetUserPinControl("LS7404", DDP_DRIVER_OFF);
	
	ddp->ForceIdle ();

	
	ddp->Format ("LS7404", DDP_RZ);
	ddp->SetRef( "LS7404", DDP_VIH, 5.0);
	ddp->SetRef( "LS7404", DDP_VIL, 0.0);
	ddp->SetRef ("3", DDP_VOL, 0.30);	// comparator low level
	ddp->SetRef ("3", DDP_VOH, 0.30);	// comparator high level
	ddp->Delays ("LS7404", "Tset1", DDP_DRIVE,     0.0 nS,  25.0 nS);
//	ddp->Delays ("LS7404", "Tset1", DDP_COMPARE,   4.0 nS,  26.5 nS);
	ddp->Delays ("LS7404", "Tset1", DDP_COMPARE,  10.0 nS,  15.0 nS);
	ddp->Delays ("LS7404", "Tset1", DDP_HIZ,       0.0 nS,  50.0 nS);
	ddp->PinRelayState( "LS7404", DDP_DRIVE_SENSE );

	Iol = 1e-3;
	Ioh = 1e-3;
	ddp->SetRef ("3", DDP_IOL, Iol, true);	// 1mA sink current
	ddp->SetRef ("3", DDP_IOH, Ioh, true);	// 1mA source current

	ddp->SetPatternPinControl( "1", DDP_DATA_LOW );
	ddp->SetPatternPinControl( "1", DDP_DRIVER_ON );
	ddp->SetPatternPinControl( "1", DDP_LOAD_ON );

	ddp->SetUserPinControl("3", DDP_DATA_LOW);
	ddp->SetUserPinControl("3", DDP_DRIVER_ON );
	ddp->SetUserPinControl("3", DDP_LOAD_OFF );

	ddp->BurstEnableAt ("test_cmp");
	ddp->BurstWait(0.5, timeOut);
	failState = ddp->ReadAFL();
	
	if (false)
	{
		USHORT cpmHigh;
		USHORT cpmLow;
		ddp->GetCompHigh("3", &cpmHigh);
		ddp->GetCompLow("3", &cpmLow);
	}
	
	
	ddp->ClearRelays ();
	GetFilePath("DMX_pattern.do", buff);
	ddp->PatternUnLoad (buff);

	ovi->GateOff    ("VCC");

}

