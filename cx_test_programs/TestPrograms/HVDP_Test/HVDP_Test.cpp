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
#include "HVDP_Test.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

UINT	GetSlotNumber ();
void	dd_init (void);
UINT	Slot_Under_Test = 0;
UINT	oviBoardSlot = 0;
UINT	g_DpcSlot;

#define MCLK_FREQ				100e6

extern Hvdp*	hvdp;
extern Ddp*		ddp;
extern Ovi*		ovi;

void dd_init (void);
void init_delays (void);
void init_levels (void);
void TestRelay_Control_Reg( UINT slot, int dlogNumber);
void TestHvdpABusConnection(UINT slot, int dLogNumber);

int Init_HVDP_Test ( void );
BOOL HVDP_Drive_Test ( int slot );
BOOL HVDP_Channel_Deviation_Test ( int slot );
BOOL HVDP_Measure_Channel_Delay_Test ( int slot );
double HVDP_Measure_Start_Delay (char *patt_label, char *pin_compare, double cmp_start, int slot);

char	dlog_buff1[128], dlog_buff2[128];
double	drv_start, drv_end, cmp_start, cmp_end, Period_T0_Clck;

#define SETDSQREG(board,slot,address,reg_data) (board)->GetDsqBoard(slot)->BaseBoard()->SetReg ((address),(reg_data));

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
  int	i;

    testExec = testExecutive;			// Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API

	for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++) {
		if (ovi->IsOvi(i))
			oviBoardSlot = i;
	}
	ddp->Init ();
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start
  int				slot;

	slot = Init_HVDP_Test ();
//	HVDP_Drive_Test (slot);
//	HVDP_Channel_Deviation_Test (slot);
	HVDP_Measure_Channel_Delay_Test (slot);

//	ovi->BoardInit(oviBoardSlot);
//	ovi->ConnectLocalGroundSense (oviBoardSlot, VI_RELAY_OPEN);

//	TestRelay_Control_Reg(slot, 100);	/////////////////////////////////////////////////
//	TestHvdpABusConnection(slot, 200);	/////////////////////////////////////////////////
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

// Utilities

void dd_init (void)
{
	// Set up the initial levels, delays and formats
	ddp->MasterClock( DDP_INTERNAL_CLOCK, 100.0e6 );// Set Master clock Rate
	init_delays(); 									// set the clocks and delays
	init_levels(); 									// set the drive, compare, load levels
	ddp->Format ("AllPins", DDP_NRZ); 				// set non-return to zero format
	// Disable keepalive
	ddp->KeepAliveTset ("Tset1"); 					// Assign keep alive tset = 1
	ddp->KeepAliveDisable("AllPins"); 				// Disable keep alive
	ddp->KeepAlive ("AllPins", DDP_P);				// Set keepalive/idle data to previous
	ddp->ClearRelays(); 							// Open all relays
	ddp->ClearFails();								// Clear all failures
	ddp->ClearUserPinControl ("AllPins");
} 

void init_delays (void)
{
	// Set up the clocks 
		ddp->C0Clock ("Tset1", 7);			  // Set C0 = 7 mclk periods
		ddp->T0Clock ("Tset1", 1);			  // Set T0 = 7 mclk periods
		ddp->ClockSelect ("AllPins", DDP_T0);   // Set allpins at T0 rate

	// Set up Drive period with TSET 1
	// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
	ddp->Delays ("AllPins", "Tset1", DDP_HIZ, 0.0, (1/MCLK_FREQ)*11);
	// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
	ddp->Delays ("AllPins", "Tset1", DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*7);
	// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
	ddp->Delays ("AllPins", "Tset1", DDP_COMPARE, (1/MCLK_FREQ)*2, (1/MCLK_FREQ)*3);
} 

void init_levels (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef ("AllPins", DDP_VIL, 0.0);	// driver low level
		ddp->SetRef ("AllPins", DDP_VIH, 2.0);	// driver high level
		ddp->SetRef ("AllPins", DDP_VOL, 0.75);	// comparator low level
		ddp->SetRef ("AllPins", DDP_VOH, 1.25);	// comparator high level
} 

//	ddp->Delays ("DpcPin1", "Tset1", DDP_HIZ, 0.0, Period_T0_Clck);
//	ddp->Delays ("DpcPin1", "Tset1", DDP_DRIVE, 0.1*Period_T0_Clck, 0.9*Period_T0_Clck);
//	ddp->PinRelayState ("DpcPin1", DDP_DUT_DRV_CLOSE);

int Init_HVDP_Test ( void )
{
  char		buff[128];
  int		slot, i, j, dpcCount, DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];

	for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++) {
		if (hvdp->IsHvdp(i))
			Slot_Under_Test = i;
	}
	if (Slot_Under_Test < 11)
		g_DpcSlot = Slot_Under_Test + 1;
	else
		g_DpcSlot = Slot_Under_Test - 1;
	slot = Slot_Under_Test;
	for (i = 0;i < OVI_PINS; i++) {
		ovi->GateOff (oviBoardSlot, i+1);
		ovi->SetRelays (oviBoardSlot, i+1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	}
	sprintf (buff, "In SLOT %d", slot);
	tester->DLog (0,"HVDP Test INITIALIZED", buff);
	dpcCount = 0;
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		if (dpc->IsDpc(i)) {
			ddp->MapPinCard(dpcCount + 1, i );
			DPCSlotNum[dpcCount] = i;
			dpcCount++;
		}
	}
	for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
		for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
		// Mapped (Virtual) Pin, Slot Number, Physical Pin
			ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j );
		}
	}
	ddp->MapHVDPtoPinCard(g_DpcSlot, slot);
	GetFilePath("HvdpDCTest.do",buff);
	ddp->PatternLoad( buff );			// Load Pattern so we can set levels, delays and formats
	ddp->PatternCurrent( buff );
	hvdp->BoardInit( slot);
	dd_init ();
	return slot;
}

BOOL HVDP_Drive_Test ( int slot )
{
  char				pin_Name[32];
  int				channel,mode_id,T0_divisor, C0_divisor;
  double			period_T0, amplitude;

	channel = 16;
	mode_id = 2;
	amplitude = 3.0;
	sprintf (pin_Name, "Pin%d", channel);
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);
	HvdpSetDelay (HVDP_DEFAULT_DELAYS, 0.0);
	// Set Clocks, Master Clock is preset at 100 MHZ
	ddp->MasterClock( DDP_INTERNAL_CLOCK, 100.0e6 );
	C0_divisor = 10;
	T0_divisor = 10;
	ddp->C0Clock( "tset1", C0_divisor );
	ddp->T0Clock( "tset1", T0_divisor );
	period_T0 = (double) (C0_divisor*T0_divisor)/(100.0e6);
	// At this point we are running at Clock T0 = 100 KHZ
	
	ddp->ClockSelect ("AllPins", DDP_T0);   // Set allpins at T0 rate
	switch (mode_id) {
	case 0:
		ddp->SetHVDPMode (pin_Name, HVDP_BYPASS);
		break;
	case 1:
		ddp->SetHVDPMode (pin_Name, HVDP_DRIVE);
		break;
	case 2:
		ddp->SetHVDPMode (pin_Name, HVDP_COMPARE);
		break;
	case 3:
		ddp->SetHVDPMode (pin_Name, HVDP_IO);
		break;
	default:
		ddp->SetHVDPMode (pin_Name, HVDP_BYPASS);
		break;
	}

	// Set pin parameters
	//  Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
	ddp->Delays (pin_Name, "Tset1", DDP_HIZ, 0.0, period_T0);
	ddp->Delays ("DpcPin1", "Tset1", DDP_HIZ, 0.0, period_T0);
	// Drive Data Window:	start = 0mclk, width = 1/2 T0; stop = 1/2 T0
	ddp->Delays (pin_Name, "Tset1", DDP_DRIVE,   0.0, period_T0*0.5);
	ddp->Delays ("DpcPin1", "Tset1", DDP_DRIVE,   0.0, period_T0*0.5);
	// Compare Window: anything goes
	ddp->Delays (pin_Name, "Tset1", DDP_COMPARE, 0.0, period_T0*0.5);
	ddp->Delays ("DpcPin1", "Tset1", DDP_COMPARE, 0.0, period_T0*0.5);
	// Set Pin Format
	ddp->Format (pin_Name, DDP_RZ);			// set return to zero format
	ddp->Format ("DpcPin1", DDP_RZ);			// set return to zero format

	// Connect
	ddp->PinRelayState (pin_Name, DDP_DUT_DRV_CLOSE);
	ddp->PinRelayState ("DpcPin1", DDP_DUT_DRV_CLOSE);
	// Set for 3 V amplitude
	switch (mode_id) {
	case 0:											// BYPASS
		ddp->SetRef (pin_Name,  DDP_VIH, amplitude*5);
		break;
	case 1:											// DRIVE
	case 2:											// COMPARE
	case 3:											// IO
		ddp->SetRef (pin_Name,  DDP_VIH, amplitude);
		break;
	default:
		break;
	}
	ddp->SetRef ("DpcPin1",  DDP_VIH, amplitude);
	ddp->SetRef (pin_Name,  DDP_VIL, 0.0);
	ddp->SetRef ("DpcPin1",  DDP_VIL, 0.0);
	WaitmSec(10);
	ddp->PrintChannelMap ("AllPins",DDP_DUMP_ALL);
	ddp->BurstEnableAt ("free_run1");

	ddp->ForceIdle ();
	ddp->ClearRelays ();
	hvdp->BoardInit ( slot );

	return TRUE;
}

BOOL HVDP_Channel_Deviation_Test ( int slot )
{
  char				pin_drive[16], pin_compare[16], patt_label[32], dlog_buff1[128], dlog_buff2[128];
  int				ch_drive,ch_compare;
  double			rResult;
  double			Divide_T0,Divide_C0,Period_T0_Clck;

  FILE				*stream;

	//	DELAY / DEVIATION TEST
	// NO Delays in the driver software
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);
	stream = fopen ("data.txt","w+");
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);
	HvdpSetDelay (HVDP_DEFAULT_DELAYS, 0.0);
	Divide_T0 = 10.0;
	Divide_C0 = 10.0;
	Period_T0_Clck = (1/MCLK_FREQ)*Divide_T0*Divide_C0;
	// Set up the clocks 
	ddp->C0Clock ("Tset1", (int) Divide_C0);
	ddp->T0Clock ("Tset1", (int) Divide_T0);
	ddp->ClockSelect ("AllPins", DDP_T0);
	// Set Up the DPC pin 1 in slot 9
	ddp->Delays ("DpcPin1", "Tset1", DDP_HIZ, 0.0, Period_T0_Clck);
	ddp->Delays ("DpcPin1", "Tset1", DDP_DRIVE, 0.1*Period_T0_Clck, 0.9*Period_T0_Clck);
	ddp->SetRef ("DpcPin1", DDP_VIL, 0.0);		// driver low level
	ddp->SetRef ("DpcPin1", DDP_VIH, 7.0);		// driver high level
	ddp->SetRef ("DpcPin1", DDP_VOL, 0.0);		// comparator low level
	ddp->SetRef ("DpcPin1", DDP_VOH, 3.5);		// comparator high level
	ddp->Format ("DpcPin1", DDP_RZ);			// set return to zero format
	WaitmSec (5);
	ddp->PinRelayState ("DpcPin1", DDP_DUT_DRV_CLOSE);
	for (ch_drive = 16; ch_drive > 0; ch_drive --) {
		sprintf (pin_drive,"Pin%d",ch_drive);
		sprintf (patt_label, "drive_H_%d", ch_drive);
		ddp->SetHVDPMode (pin_drive, HVDP_DRIVE);
		ddp->SetRef (pin_drive,  DDP_VIL, 0.0);				// driver low level
		ddp->SetRef (pin_drive,  DDP_VIH, 24.0);			// driver high level
		ddp->Delays (pin_drive, "Tset1", DDP_HIZ, 0.0, Period_T0_Clck);
		ddp->Delays (pin_drive, "Tset1", DDP_DRIVE, 0.1*Period_T0_Clck, 0.9*Period_T0_Clck);
		ddp->Format (pin_drive, DDP_RZ);					// set return to zero format
		ddp->PinRelayState (pin_drive, DDP_DUT_DRV_CLOSE);
		WaitmSec (5);
		// Set UpPin to measure deviation - START edge only
		for (ch_compare = 1; ch_compare < 17; ch_compare++) {
			if (ch_compare == ch_drive)
				continue;
			sprintf (pin_compare,"Pin%d", ch_compare);
			ddp->SetHVDPMode (pin_compare, HVDP_COMPARE);
			ddp->SetRef (pin_compare, DDP_VOL, 0.0);		// comparator low level
			ddp->SetRef (pin_compare, DDP_VOH, 12.0);		// comparator high level
			WaitmSec (5);
			ddp->Delays (pin_compare, "Tset1", DDP_COMPARE, 0.1*Period_T0_Clck, 0.75*Period_T0_Clck);
			ddp->PinRelayState (pin_compare, DDP_DUT_DRV_CLOSE);
			WaitmSec (5);
			ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				pin_drive,				// selected channel to be the input
				DDP_TMU_FALLING, 		// edge start event
				pin_compare,
				DDP_TMU_FALLING,		// edge stop event
				DDP_TMU_COMP_HIGH,		// comparator to start measure
				DDP_TMU_COMP_HIGH,		// comparator to stop measure
				0.0,					// hold off time value
				1.0*1e-6 				// expected time
			);
			ddp->BurstEnableAt (patt_label);
			WaitmSec (50);
			ddp->ForceIdle ();
			ddp->TMUMeasure (&rResult, 1.0);
			sprintf (dlog_buff1,"Pin%d Compare", ch_compare);
			sprintf (dlog_buff2,"Pin%d Drive", ch_drive);
			tester->DLog (AUTONUM,dlog_buff1,rResult,U_ns,dlog_buff2);
			fprintf (stream,"%s %s %f\n",dlog_buff2, dlog_buff1, rResult*1e9);
			ddp->PrintChannelMap ("AllPins",DDP_DUMP_ALL);
			ddp->PinRelayState (pin_compare, DDP_DUT_DRV_OPEN);
		}
		ddp->PinRelayState (pin_drive, DDP_DUT_DRV_OPEN);
		ddp->SetHVDPMode (pin_drive, HVDP_COMPARE);
	}
	fclose (stream);
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);
	return TRUE;
}

BOOL HVDP_Measure_Channel_Delay_Test ( int slot )
{
  char				buff[128], patt_label[32];
  char				pin_compare[16];
  int				CH_DRIVE = 1,ch_compare=1,i;
  double			Divide_T0,Divide_C0,delay_THV;
  double			delay_DPC=0.0;
  double			delay_THVD, delay_THVBD, delay_THVBA, delay_THVA;
  HVDP_MODE			mode_HVDP_compare;


	// Change mapping so HVDP channels are always 1 - 16
	for (i = 1; i <= 16; i++) { 	// Map All 16 Channels
	// Mapped (Virtual) Pin, Slot Number, Physical Pin
		ddp->MapDUTPin(i ,g_DpcSlot, i);
	}
	ddp->MapHVDPtoPinCard(g_DpcSlot, slot);
	//	MEASUREMENT TEST
	
	GetFilePath("HvdpACTest.do",buff);
	ddp->PatternLoad( buff );			// Load Pattern so we can set levels, delays and formats
	ddp->PatternCurrent( buff );
	mode_HVDP_compare = HVDP_BYPASS;
	for (i=0;i<=1;i++) {
//		if (i == 1)
//			mode_HVDP_compare = HVDP_DRIVE;
		ddp->ClearRelays ();
		hvdp->BoardInit (slot);
		Divide_T0 = 10.0;
		Divide_C0 = 10.0;
		Period_T0_Clck = (1/MCLK_FREQ)*Divide_T0*Divide_C0;
		// Set up the clocks 
		ddp->C0Clock ("Tset1", (int) Divide_C0);
		ddp->T0Clock ("Tset1", (int) Divide_T0);
		ddp->ClockSelect ("AllPins", DDP_T0);
		hvdp->BoardInit (slot);									// Open ALL relays
		ddp->SetHVDPMode ("AllPins", mode_HVDP_compare);
		delay_THVD = 25.0e-9;
		delay_THVBD = 8.0e-9;
		delay_THVBA = 6.5e-9;
		delay_THVA = 9.0e-9;
		HvdpSetDelay (HVDP_THVD_DELAY, delay_THVD);
		HvdpSetDelay (HVDP_THVBD_DELAY, delay_THVBD);
		HvdpSetDelay (HVDP_THVBA_DELAY, delay_THVBA);
		HvdpSetDelay (HVDP_THVA_DELAY, delay_THVA);
		tester->DLog (0, "THVD", delay_THVD, U_ns);
		tester->DLog (0, "THVBD", delay_THVBD, U_ns);
		tester->DLog (0, "THVBA", delay_THVBA, U_ns);
		tester->DLog (0, "THVA", delay_THVA, U_ns);
		if (mode_HVDP_compare == HVDP_DRIVE)
			tester->DLog (0, "MODE", "IO");
		else
			tester->DLog (0, "MODE", "BYPASS");
		drv_start = 100.0e-9;
		drv_end = 600.0e-9;
		ddp->Delays ("AllPins", "Tset1", DDP_HIZ, 0.0, Period_T0_Clck);
		ddp->Delays ("AllPins", "Tset1", DDP_DRIVE, drv_start, drv_end);
		ddp->Delays ("AllPins", "Tset1", DDP_COMPARE, drv_start, drv_end);
		ddp->Format ("AllPins", DDP_RZ);			// set return to zero format
		if (mode_HVDP_compare == HVDP_BYPASS)
			ddp->SetRef ("AllPins",  DDP_VIH, 15.0);		// Set for 3 V Amplitude
		else
			ddp->SetRef ("AllPins",  DDP_VIH, 3.0);		// Set for 3 V Amplitude
		ddp->SetRef ("AllPins", DDP_VIL, 0.0);		// driver low level
		ddp->SetRef ("AllPins", DDP_VOL, 0.0);		// driver low level
		ddp->PinRelayState ("AllPins", DDP_DUT_DRV_CLOSE);
		ddp->SetUserPinControl( "AllPins", DDP_LOAD_OFF );
		WaitmSec (5);
		for (ch_compare = 1; ch_compare <= 16;ch_compare ++) {
			ddp->PinRelayState ("AllPins", DDP_DUT_DRV_CLOSE);
			sprintf (pin_compare, "Pin%d", ch_compare);
			// Start at close to 100 nSec
			cmp_start = 90.0e-9;
			cmp_end = 500.0e-9;
			ddp->Delays (pin_compare, "Tset1", DDP_HIZ, 0.0, Period_T0_Clck);
			ddp->Delays (pin_compare, "Tset1", DDP_DRIVE, drv_start, drv_end);
			ddp->Delays (pin_compare, "Tset1", DDP_COMPARE, cmp_start, cmp_end);
			// Voltages
			WaitmSec (5);
			sprintf (patt_label, "cmp_H_%d", ch_compare);
			if (mode_HVDP_compare == HVDP_BYPASS)
				ddp->SetRef (pin_compare, DDP_VOH, 12.0);
			else
				ddp->SetRef (pin_compare, DDP_VOH, 1.5);
			if (mode_HVDP_compare == HVDP_DRIVE) {
				ddp->PinRelay (pin_compare, HVDP_CONNECT_DRIVER, DDP_RELAY_OPEN);
				ddp->PinRelay (pin_compare, HVDP_CONNECT_CMP, DDP_RELAY_CLOSE);
				WaitmSec (5);
			}
			delay_THV = HVDP_Measure_Start_Delay (patt_label, pin_compare, cmp_start, slot);
			if (mode_HVDP_compare == HVDP_DRIVE) {
				ddp->PinRelay (pin_compare, HVDP_CONNECT_DRIVER, DDP_RELAY_CLOSE);
				ddp->PinRelay (pin_compare, HVDP_CONNECT_CMP, DDP_RELAY_OPEN);
				WaitmSec (5);
			}
			sprintf (dlog_buff2,"%s Compare", pin_compare);
			tester->DLog (0,dlog_buff2,(delay_THV-drv_start),U_ns,dlog_buff2);
		}
	}
	ddp->ClearRelays ();
	hvdp->BoardInit (slot);
	GetFilePath("HvdpACTest.do",buff);
	ddp->PatternUnLoad( buff );			// Load Pattern so we can set levels, delays and formats

	return TRUE;
}

double HVDP_Measure_Start_Delay (char *patt_label, char *pin_compare, double cmp_start, int slot)
{
  unsigned short	failed_channels[1];
  BOOL				accumulated_fail_latch;
  int				num_fails;
  double			Cmp_Front_edge, Cmp_End_edge;

		Cmp_Front_edge = cmp_start;
		Cmp_End_edge = cmp_end;
		ddp->MaskChannels( "AllPins");
		ddp->UnMaskChannels( pin_compare );
		while (1) {
			ddp->Delays (pin_compare, "Tset1", DDP_COMPARE, Cmp_Front_edge, Cmp_End_edge);
			ddp->ClearAFR ("AllPins");
			WaitmSec (5);
			ddp->BurstEnableAt (patt_label);
			WaitmSec (50);
			ddp->ForceIdle ();
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR ("AllPins", failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if (num_fails <= 500)
				break;
			Cmp_Front_edge += 0.5e-9;
		}
		Cmp_Front_edge += 1.0e-9;
		while (1) {
			ddp->Delays (pin_compare, "Tset1", DDP_COMPARE, Cmp_Front_edge, Cmp_End_edge);
			ddp->ClearAFR ("AllPins");
			WaitmSec (5);
			ddp->BurstEnableAt (patt_label);
			WaitmSec (50);
			ddp->ForceIdle ();
			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR ("AllPins", failed_channels);
			num_fails = ddp->HRAMNumberFailures();
			if (num_fails >= 500)
				break;
			Cmp_Front_edge -= 0.1e-9;
		}
		WaitmSec (5);
		return Cmp_Front_edge;
}
