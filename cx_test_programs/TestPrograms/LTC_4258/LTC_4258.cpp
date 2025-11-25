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
#include "LTC_4258.h"
#include "StandAlone.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

// User defined Functions
void dd_init ( void );
void level_func_setup (void);
void delay_func_setup ( void );
BOOL waitForS1Flag(int Timeout);
BOOL waitForS2Flag(int Timeout);

// User defined constants
#define MCLK_100MHZ 100.0e6
#define	C0_DIV_250	250
#define	C0_DIV_100	100
#define	C0_DIV_50	50
#define	C0_DIV_25	25
#define	T0_DIV_8	8
#define	T0_DIV_4	4

// Globals
char	filePath[256];
double	PERIOD, PERIOD1MHZ;				// timing set period


extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest
	ddp->Init ();
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    TestLTC4258();
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	// Clean Up2
	ddp->KeepAliveDisable("all_pins");
	ddp->ForceIdle();
	ddp->PinRelayState("all_pins", DDP_IDLE);	// stop sequencer, turn off diver and load
	vi->GateOff("iin_apins");
	vi->GateOff("IREF");
	vi->GateOff("det_apins");
	vi->GateOff("tobip_apins");
	ovi->SetVoltage("VSS", 0.0 V, 10 mA, -10 mA);
	ovi->SetVoltage("VDD", 0.0 V, 10 mA, -10 mA);
	ovi->SetVoltage("V5",  0.0 V, 10 mA, -10 mA);
	WaitmSec (10);
	ovi->GateOff("supply_apins");
	ovi->GateOff("V5");
	
	// Make initialization call (C:\TESTSCAPE\Source\IDrivers\StandAlone.h)
	// SaveMessageListText("tracer.txt");
	
	sba->SetTIP(true);
	sba->SetTIP(false);
	
	// This stuff goes in UnLoadTest()
	ddp->AcquireWaveformUnmap("read_reg_data");
	ddp->PatternUnLoad( filePath );
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API void TestLTC4258() 
{   //Test Program Start 

	//double	result;
	BOOL	run_status = true;
	int		unit;	// ,i, pin, Num_Failures,;
//	ULONG	Failures[8];
	BOOL	S1Flag = false;
    StiFlashHeader	eeprom;
    
	sba->ReadEEPromHeader  (0,eeprom,INV_EEPROM_BASE);
	if (strcmp("956-0260",eeprom.GetPartNumber()) == 0) // 0192 is Poky
	{
		tester->DLog (0, "DMX Tester",     " ");
		tester->DLog (0, "  Company",       eeprom.GetCompany());
		tester->DLog (0, "  PartNumber",    eeprom.GetPartNumber());
		tester->DLog (0, "  SerialNumber",  eeprom.GetSerialNumber());
		tester->DLog (0, "  BoardVersion",  eeprom.GetBoardVersion());
		tester->DLog (0, "  BoardRevision", eeprom.GetBoardRevision());
		tester->DLog (0, "  TimeStamp",     eeprom.GetTimeStamp());
		//intStatus = tester->PromptBox("DMX (974-0260)  NOT FOUND, CONTINUE-YES, ABORT-NO",PB_YESNO);
	}

	if (false)
	{
		awghr->BoardInit(8);
		awghr->Connect(8, 1, AWGHR_DIFFERENTIAL);
	}


	sba->SetTIP(true);
	sba->SetTIP(false);
	
	
	
// Setup Supplies and References	
	ovi->SetVoltage("VDD",3.3 V, 49.0 mA, -49.0 mA);	// Vdd 3.3V
	ovi->Connect   ("VDD", VI_REMOTE);
	ovi->GateOn    ("VDD");
	
	ovi->SetVoltage("VSS",0.0 V, 10 mA, -10 mA);
	ovi->Connect   ("VSS", VI_REMOTE);
	ovi->GateOn    ("VSS");

	ovi->SetVoltage("VSS", -2.0 V, 10 mA, -10 mA);	// turn -20V on

	ovi->SetVoltage("V5",  5.0 V, 149.0 mA, -149.0 mA);	// A2 buffer supply
	ovi->Connect   ("V5" , VI_REMOTE);
	ovi->GateOn    ("V5");
	
	vi->SetCurrent("IREF", -10.0 uA, 3.3 V, -5.0 V);
	vi->Connect   ("IREF", VI_REMOTE);
	vi->GateOn    ("IREF");

	vi->SetCurrent("iin_apins", -20.0 uA, 3.3 V, -5.0 V);
	vi->Connect   ("iin_apins", VI_REMOTE);
	vi->GateOn    ("iin_apins");

	vi->SetVoltage("det_apins", -5.0 V, 499.0 uA, -499.0 uA);
	vi->Connect   ("det_apins", VI_REMOTE);
	vi->GateOn    ("det_apins");

	vi->SetVoltage("tobip_apins", 0.5 V, 499.0 uA, -499.0 uA);
	vi->Connect   ("tobip_apins", VI_REMOTE);
	vi->GateOff   ("tobip_apins");

	//result = ovi->MeasureCurrent("VDD");
	//result = ovi->MeasureCurrent("VSS");


// Now setup DDP pins
	ddp->Init ();
if (false) 
{
	int	rc, unit;
	rc = ddp->GetUnitMap(1, 5, &unit);
	rc = ddp->GetUnitMap(1, 7, &unit);
}

// Setup Digital Acquire Memory
	// ***** Use this call until the Maintenance window gets this feature *****
	// Make DPC in slot 5 unit 1 so we can use 
	//   Digital Send Memory: W1
	//   Digital Acquire Memory: A1
	//   Asynchronous Recieve Memory: R1
	ddp->GetUnitMap(1, 5, &unit);
	//ddp->MapPinCard(1, 5);	// Slot 5 is now Unit 1

// Set Master Clock and load pattern(s)
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLK_100MHZ );	//Master CLK frequency
	tester->GetFilePath("I2C_pattern.do", filePath);
//  ddp->PatternUnLoad( filePath ); //default = use LVM
	ddp->PatternLoad( filePath, DDP_PATTERN_LOAD_SVM );	//default = use LVM
	ddp->PatternCurrent(filePath);

	ddp->C0Clock ("Tset1", C0_DIV_100);		// Set C0 = 100 mclk periods = MCLK / C0
	ddp->T0Clock ("Tset1", T0_DIV_4);		// Set T0 = 4 c0clk periods = (MCLK / C0) / T0
	ddp->C0Clock ("Tset2", C0_DIV_25);		// Set C0 = 25 mclk periods = MCLK / C0
	ddp->T0Clock ("Tset2", T0_DIV_4);		// Set T0 = 4 c0clk periods = (MCLK / C0) / T0
	ddp->ClockSelect ("all_pins", DDP_T0);	// Set allpins at T0 rate = MCLK / (C0*T0)
	PERIOD     = (C0_DIV_100 * T0_DIV_4) / MCLK_100MHZ;	// 250KHz data rate
	PERIOD1MHZ = (C0_DIV_25 * T0_DIV_4) / MCLK_100MHZ;	// 1MHz data rate

// "Trigger" channel is only used for debugging with an oscilloscope
	ddp->Format("Trigger", DDP_RZ); 	// non-return to zero format,
	ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0, PERIOD/2.0);
	ddp->Delays("Trigger", "Tset2", DDP_DRIVE,   0.0, PERIOD1MHZ/2.0);
	ddp->SetRef("Trigger", DDP_VIL, 0.0 V);	// driver low level
	ddp->SetRef("Trigger", DDP_VIH, 3.3 V);	// driver high level
	ddp->SetRef("Trigger", DDP_VC, 3.3 V);
	ddp->SetRef("Trigger", DDP_IOH, 10.0 mA);
	ddp->SetRef("Trigger", DDP_IOL, 10.0 mA);
	ddp->SetPatternPinControl("Trigger", DDP_DRIVER_OFF);
	ddp->SetPatternPinControl("Trigger", DDP_LOAD_ON);	// Pullup current
	ddp->SetPatternPinControl("Trigger", DDP_LOAD_OFF);	// Pullup current
	ddp->PinRelayState("Trigger", DDP_DRIVE_SENSE);


// Setup delays and levels for all pins used
	ddp->Format("all_pins", DDP_NRZ); 	// non-return to zero format,
	ddp->Delays("all_pins", "Tset1", DDP_HIZ,     0.0,     PERIOD);
	ddp->Delays("all_pins", "Tset1", DDP_DRIVE,   0.0,     PERIOD);
	ddp->Delays("all_pins", "Tset1", DDP_COMPARE, 1.0 us,  1.01 us);
	ddp->Delays("all_pins", "Tset2", DDP_HIZ,     0.0,     PERIOD1MHZ);
	ddp->Delays("all_pins", "Tset2", DDP_DRIVE,   0.0,     PERIOD1MHZ);
	ddp->Delays("all_pins", "Tset2", DDP_COMPARE, 1.0 us,  PERIOD1MHZ/2.0);
	ddp->SetRef("all_pins", DDP_VIL, 0.0 V);	// driver low level
	ddp->SetRef("all_pins", DDP_VIH, 3.3 V);	// driver high level
	
// I2C bus; "SDA" = DUT Pin 7 mapped to Slot 5 Ch. 1
	ddp->Format("i2c_pins", DDP_RZ);			// return to one format,
	ddp->SetRef("i2c_pins", DDP_VIL, 0.0 V);	// driver low level
	ddp->SetRef("i2c_pins", DDP_VIH, 3.3 V);	// driver high level
	ddp->SetRef("i2c_pins", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
	ddp->SetRef("i2c_pins", DDP_VOL, 0.5 V);	// driver low level
	ddp->SetRef("i2c_pins", DDP_VOH, 2.0 V);	// driver high level
	ddp->SetRef("i2c_pins", DDP_IOH, 4.0 mA);	// to act as a pullup resistor
	ddp->SetRef("i2c_pins", DDP_IOL, 1.0 mA);
	ddp->Delays("SCLK","Tset1", DDP_DRIVE,  1.0 us, 2.0 us);	// 600nS min width
	ddp->Delays("SCLK","Tset1", DDP_HIZ,    1.0 us, 1.2*PERIOD);
	ddp->Delays("SDA", "Tset1", DDP_DRIVE,  0.5 us, 2.5 us);
	ddp->Delays("SDA", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
	ddp->Delays("SDA", "Tset1", DDP_COMPARE,1.5 us, 1.51 us); // Acquire memory uses first edge only

	ddp->Delays("SCLK","Tset2", DDP_DRIVE,  0.2 us, 0.8 us);	// 600nS min width
	ddp->Delays("SCLK","Tset2", DDP_HIZ,    0.2 us, 1.1*PERIOD1MHZ);
	ddp->Delays("SDA", "Tset2", DDP_DRIVE,  0.0 us, 0.95 us);
	ddp->Delays("SDA", "Tset2", DDP_HIZ,    0.0 us, PERIOD1MHZ);
	ddp->Delays("SDA", "Tset2", DDP_COMPARE,0.5 us, 0.51 us);  // Acquire memory uses first edge only

	ddp->SetPatternPinControl("i2c_pins", DDP_DRIVER_OFF);
	ddp->SetPatternPinControl("i2c_pins", DDP_LOAD_ON);
	ddp->KeepAlive("i2c_pins", DDP_P);
	ddp->KeepAliveDisable("i2c_pins");
	ddp->KeepAliveTset("Tset1");
	ddp->PinRelayState("i2c_pins", DDP_DRIVE_SENSE);	// connect


	// Address pins A3..A0  (addr_pins)
	ddp->Format("addr_pins", DDP_NRZ);	// non-return to zero format
	ddp->Format("A3", DDP_RZ);			
	ddp->Delays("addr_pins", "Tset1", DDP_DRIVE,  0.0 us, PERIOD);	// 600nS min width
	ddp->Delays("addr_pins", "Tset1", DDP_HIZ,    0.0 us, PERIOD);

	ddp->Delays("addr_pins", "Tset2", DDP_DRIVE,  0.0 us, PERIOD1MHZ);	// 600nS min width
	ddp->Delays("addr_pins", "Tset2", DDP_HIZ,    0.0 us, PERIOD1MHZ);

	ddp->Delays("A3", "Tset1", DDP_DRIVE,  0.0 us, PERIOD/2.0);	// 50% dutycycle
	ddp->Delays("A3", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
	ddp->Delays("A3", "Tset2", DDP_DRIVE,  0.0 us, PERIOD1MHZ/2.0);	// 50% dutycycle
	ddp->Delays("A3", "Tset2", DDP_HIZ,    0.0 us, PERIOD1MHZ);


	ddp->SetRef("addr_pins", DDP_VIL, 0.0 V);	// driver low level
	ddp->SetRef("A0", DDP_VIH, 5.0 V);	// driver high level
	ddp->SetRef("A1", DDP_VIH, 5.0 V);	// driver high level
	ddp->SetRef("A2", DDP_VIH, 3.3 V);	// driver high level
	ddp->SetRef("A3", DDP_VIH, 3.3 V);	// driver high level
	ddp->SetRef("A0", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
	ddp->SetRef("A1", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
	ddp->SetRef("A0", DDP_IOH, 5.5 mA);	// to act as a pullup resistor
	ddp->SetRef("A1", DDP_IOH, 5.5 mA);	// to act as a pullup resistor
	ddp->SetRef("A0", DDP_IOL, 5.0 mA);
	ddp->SetRef("A1", DDP_IOL, 5.0 mA);
	ddp->SetRef("A3", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
	ddp->SetRef("A3", DDP_IOH, 5.0 mA);
	ddp->SetRef("A3", DDP_IOL, 5.0 mA);
	ddp->SetPatternPinControl("addr_pins", DDP_DRIVER_OFF);
	ddp->SetPatternPinControl("A0", DDP_LOAD_ON);
	ddp->SetPatternPinControl("A1", DDP_LOAD_ON);
	ddp->SetPatternPinControl("A2", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
	ddp->SetPatternPinControl("A3", DDP_LOAD_ON);
	ddp->KeepAlive("addr_pins", DDP_P);
	ddp->KeepAliveDisable("addr_pins");
	ddp->KeepAliveTset("Tset1");
	ddp->KeepAlive("A3", DDP_1);
	ddp->KeepAliveDisable("A3");
	ddp->KeepAliveTset("Tset1");
	ddp->PinRelayState("A0", DDP_DRIVE_SENSE);
	ddp->PinRelayState("A1", DDP_DRIVE_SENSE);
	ddp->PinRelayState("A2", DDP_DRIVE_SENSE);
	ddp->PinRelayState("A3", DDP_DRIVE_SENSE);
	
	// Control pins RESETb, AUXin, AUTO, DCDISCON (ctrl_pins)
	ddp->Format("ctrl_pins", DDP_NRZ);			// non-return to zero format
	ddp->Delays("ctrl_pins", "Tset1", DDP_DRIVE,  0.0 us, PERIOD);	// 600nS min width
	ddp->Delays("ctrl_pins", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
	ddp->Delays("ctrl_pins", "Tset2", DDP_DRIVE,  0.0 us, PERIOD1MHZ);	// 600nS min width
	ddp->Delays("ctrl_pins", "Tset2", DDP_HIZ,    0.0 us, PERIOD1MHZ);
	ddp->SetRef("ctrl_pins", DDP_VIL, 0.0 V);	// driver low level
	ddp->SetRef("ctrl_pins", DDP_VIH, 3.3 V);	// driver high level
	ddp->SetRef("ctrl_pins", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
	ddp->SetRef("ctrl_pins", DDP_IOH, 4.0 mA);	// to act as a pullup resistor
	ddp->SetRef("ctrl_pins", DDP_IOL, 4.0 mA);
	ddp->SetPatternPinControl("ctrl_pins", DDP_DRIVER_OFF);
	ddp->SetPatternPinControl("RESETb", DDP_LOAD_ON);
	ddp->SetPatternPinControl("AUXin",  DDP_LOAD_OFF);
	ddp->SetPatternPinControl("AUTO",   DDP_LOAD_OFF);
	ddp->SetPatternPinControl("DCDISCON", DDP_LOAD_OFF);
	ddp->KeepAlive("ctrl_pins", DDP_P);
	ddp->KeepAliveDisable("ctrl_pins");
	ddp->KeepAliveTset("Tset1");
	ddp->PinRelayState("RESETb", DDP_DRIVE_SENSE);

	
	// Shutdown pins SD1, SD2, SD3, Sd4 (sd_pins)
	ddp->Format("sd_pins", DDP_NRZ);			// non-return to zero format
	ddp->Delays("sd_pins", "Tset1", DDP_DRIVE,  0.0 us, PERIOD);	// 600nS min width
	ddp->Delays("sd_pins", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
	ddp->Delays("sd_pins", "Tset2", DDP_DRIVE,  0.0 us, PERIOD1MHZ);	// 600nS min width
	ddp->Delays("sd_pins", "Tset2", DDP_HIZ,    0.0 us, PERIOD1MHZ);
	ddp->SetRef("sd_pins", DDP_VIL, 0.0 V);	// driver low level
	ddp->SetRef("sd_pins", DDP_VIH, 3.3 V);	// driver high level
	ddp->SetRef("sd_pins", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
	ddp->SetRef("sd_pins", DDP_IOH, 1.0 mA);	// to act as a pullup resistor
	ddp->SetRef("sd_pins", DDP_IOL, 1.0 mA);
	ddp->SetPatternPinControl("sd_pins", DDP_DRIVER_OFF);
	ddp->SetPatternPinControl("sd_pins", DDP_LOAD_ON);
	ddp->KeepAlive("sd_pins", DDP_P);
	ddp->KeepAliveDisable("sd_pins");
	ddp->KeepAliveTset("Tset1");
	ddp->PinRelayState("sd_pins", DDP_DRIVE_SENSE);

	
	// Interrupt
	ddp->Format("INTb", DDP_NRZ);			// non-return to zero format
	ddp->Delays("INTb", "Tset1", DDP_DRIVE,  0.0 us, PERIOD);	// 600nS min width
	ddp->Delays("INTb", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
	ddp->Delays("INTb", "Tset2", DDP_DRIVE,  0.0 us, PERIOD1MHZ);	// 600nS min width
	ddp->Delays("INTb", "Tset2", DDP_HIZ,    0.0 us, PERIOD1MHZ);
	ddp->SetRef("INTb", DDP_VIL, 0.0 V);	// driver low level
	ddp->SetRef("INTb", DDP_VIH, 3.3 V);	// driver high level
	ddp->SetRef("INTb", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
	ddp->SetRef("INTb", DDP_IOH, 1.0 mA);	// to act as a pullup resistor
	ddp->SetRef("INTb", DDP_IOL, 1.0 mA);
	ddp->SetPatternPinControl("INTb", DDP_DRIVER_OFF);
	ddp->SetPatternPinControl("INTb", DDP_LOAD_ON);
	ddp->KeepAlive("INTb", DDP_P);
	ddp->KeepAliveDisable("INTb");
	ddp->KeepAliveTset("Tset1");
	ddp->PinRelayState("INTb", DDP_DRIVE_SENSE);

	
	// Setup HRAM for debugging
	ddp->HRAMSetup( DDP_HRAM_FIRST, DDP_HRAM_STORE_VECTORS, DDP_HRAM_STORE_ALL );
	ddp->HRAMTriggerVector( "rd_dbg_reg", 0);

	// Now allocate memory for Digital Acquire Memory data
	ddp->AcquireWaveformMap(1, "read_reg_data", 20 , 8, DDP_SERIAL_MSB);	// 1 sample of 8 bits, msb first

}


BOOL waitForS1Flag( int Timeout_ms )
{
	int count = 0;
	while (!ddp->ReadSeqFlag(DDP_SEQ_FLAG_S1) & (count<Timeout_ms) )
	{
		WaitmSec (1);
		count ++;
	}

	if (count < Timeout_ms)
		return(true);
		else
		return(false);
}


BOOL waitForS2Flag( int Timeout_ms )
{
	int count = 0;
	while (!ddp->ReadSeqFlag(DDP_SEQ_FLAG_S2) & (count<Timeout_ms) )
	{
		WaitmSec (1);
		count ++;
	}

	if (count < Timeout_ms)
		return(true);
		else
		return(false);
}



void dd_init ( void )
{
	// Set up the levels, delays and formats
	// delay_func_setup(); 				// set the clocks and delays
	// level_func_setup(); 				// set the drive, compare, load levels
	// ddp->Format ("all_pins", DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
	ddp->KeepAliveTset ("Tset1"); 		// Assign keep alive tset = 1
	ddp->KeepAliveDisable("all_pins"); 	// Disable keep alive
	ddp->KeepAlive ("all_pins", DDP_P);	// Set keepalive/idle data to previous
	ddp->ClearRelays(); 				// Open all relays
	ddp->ClearFails();					// Clear all failures
	ddp->ClearUserPinControl ("all_pins");
} // dd_init





// Includes test 370 to 400
extern "C" TESTAPP_API void T370() 
{   // Det Current (Test Mode 3)
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


	double	result=0.0;
	BOOL	run_status = true;
	int		unit=0;
	BOOL	S1Flag = false;
	unsigned short	currentState[20];
    

	ovi->SetVoltage("VDD",3.3 V, 49.0 mA, -49.0 mA);	// Vdd 3.3V
	ovi->SetVoltage("VSS", -2.0 V, 10 mA, -10 mA);	// turn -20V on

	vi->SetCurrent("IREF",		  -10.0 uA,  3.3 V,    -5.0 V);
	vi->SetCurrent("iin_apins",   -16.0 uA,  3.3 V,    -5.0 V);
	vi->SetVoltage("det_apins",     1.0 V, 499.0 uA, -499.0 uA);
	vi->SetVoltage("tobip_apins",   0.0 V, 499.0 uA, -499.0 uA);

	
	if (false) 
	{
		int	rc, unit;
		rc = ddp->GetUnitMap(1, 5, &unit);
		rc = ddp->GetUnitMap(1, 7, &unit);
	}

	int C0_DIV = 100, T0_DIV=4;
	double sclk_drv1= 0.2 us;
	double sclk_drv2= 0.8 us;
	double sclk_hiz1= 0.0 us;
	double sclk_hiz2= 1.0 us;
	double sda_drv1=  0.0 us;
	double sda_drv2=  1.0 us;
	double sda_hiz1=  0.0 us;
	double sda_hiz2=  1.0 us;
	double sda_cmp1=  0.500 us;
	double sda_cmp2=  0.501 us;


	if (false) 	{
		C0_DIV = 100;
		T0_DIV=4;
		ddp->C0Clock ("Tset1", C0_DIV_100);		// Set C0 = 100 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset1", T0_DIV_4);		// Set T0 = 4 c0clk periods = (MCLK / C0) / T0
		PERIOD     = (C0_DIV_100 * T0_DIV_4) / MCLK_100MHZ;	// 250KHz data rate
		ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0, PERIOD/2.0);
		ddp->Delays("SCLK","Tset1", DDP_DRIVE,  1.0 us, 2.0 us);	// 600nS min width
		ddp->Delays("SCLK","Tset1", DDP_HIZ,    1.0 us, 1.2*PERIOD);
		ddp->Delays("SDA", "Tset1", DDP_DRIVE,  0.5 us, 2.5 us);
		ddp->Delays("SDA", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
		ddp->Delays("SDA", "Tset1", DDP_COMPARE,1.5 us, 1.51 us); // Acquire memory uses first edge only
	}
	
	if (false) 	{
		C0_DIV =  50; // 4 uS
		T0_DIV =   8;
		sclk_drv1= 1.000 us;
		sclk_drv2= 2.000 us;
		sclk_hiz1= 1.000 us;
		sclk_hiz2= 4.800 us;
		
		sda_drv1=  0.500 us;
		sda_drv2=  2.500 us;
		sda_hiz1=  0.500 us;
		sda_hiz2=  4.000 us;
		sda_cmp1=  1.500 us;
		sda_cmp2=  1.510 us;


		C0_DIV =  50;
		T0_DIV =   8;
		sclk_drv1= 1.200 us;
		sclk_drv2= 1.700 us;
		sclk_hiz1= 1.200 us;
		sclk_hiz2= 4.800 us;

		sda_drv1=  0.900 us;
		sda_drv2=  1.750 us;
		sda_hiz1=  0.000 us;
		sda_hiz2=  2.000 us;
		sda_cmp1=  1.200 us;
		sda_cmp2=  1.210 us;

		
		if (false)	{
			C0_DIV =  50;	// 2 uS bit cell (this works)
			T0_DIV =   4;
			sclk_drv1= 0.350 us;
			sclk_drv2= 0.850 us;
			sclk_hiz1= 0.350 us;
			sclk_hiz2= 2.400 us;
			
			sda_drv1=  0.000 us;
			sda_drv2=  0.900 us;
			sda_hiz1=  0.000 us;
			sda_hiz2=  1.000 us;
			sda_cmp1=  0.600 us;
			sda_cmp2=  0.610 us;
			ddp->Format("SDA", DDP_NRZ);			// return to one format,
		}
		
		if (false)	{
			C0_DIV =  50;	// 1 uS bit cell
			T0_DIV =   2;
			sclk_drv1= 0.350 us;
			sclk_drv2= 0.850 us;
			sclk_hiz1= 0.350 us;
			sclk_hiz2= 1.200 us;
			
			sda_drv1=  0.000 us;
			sda_drv2=  0.900 us;
			sda_hiz1=  0.000 us;
			sda_hiz2=  1.000 us;
			sda_cmp1=  0.600 us;
			sda_cmp2=  0.610 us;
			ddp->Format("SDA", DDP_NRZ);			// return to one format,
		}

		ddp->C0Clock ("Tset1", C0_DIV);		// Set C0 = 25 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset1", T0_DIV);		// Set T0 = 4 c0clk periods = (MCLK / C0) / T0
		PERIOD1MHZ = (C0_DIV * T0_DIV) / MCLK_100MHZ;	// 250KHz data rate
		
		ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0 us, PERIOD1MHZ/2.0);


		ddp->Delays("SCLK","Tset1", DDP_DRIVE,  sclk_drv1, sclk_drv2);	// 600nS min width
		ddp->Delays("SCLK","Tset1", DDP_HIZ,    sclk_hiz1, sclk_hiz2);
		ddp->Delays("SDA", "Tset1", DDP_DRIVE,  sda_drv1,  sda_drv2 );
		ddp->Delays("SDA", "Tset1", DDP_HIZ,    sda_hiz1,  sda_hiz2 );
		ddp->Delays("SDA", "Tset1", DDP_COMPARE,sda_cmp1,  sda_cmp2 );  // Acquire memory uses first edge only

		ddp->Delays("addr_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_COMPARE,0.0 us,  1.0 us );

		ddp->Delays("ctrl_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("ctrl_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("sd_pins",   "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("sd_pins",   "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("INTb",      "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("INTb",      "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->SetRef("RESETb",   DDP_VC,  3.3 V);
		ddp->SetRef("AUXin",    DDP_VC,  0.0 V);
		ddp->SetRef("AUTO",     DDP_VC,  0.0 V);
		ddp->SetRef("DCDISCON", DDP_VC,  3.3 V);
		ddp->SetPatternPinControl("RESETb",   DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUXin",    DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUTO",     DDP_LOAD_ON);
		ddp->SetPatternPinControl("DCDISCON", DDP_LOAD_ON);
		ddp->PinRelayState("ctrl_pins", DDP_DRIVE_SENSE);
	}

	ddp->HRAMSetup(DDP_HRAM_FIRST, DDP_HRAM_STORE_VECTORS, DDP_HRAM_STORE_ALL);
	ddp->HRAMTrigger(DDP_HRAM_TRIGGER_CYCLE, 0);
	
	ddp->AcquireEnableAt("read_reg_data", 0, 16, "SDA");	// Get ready to read 1 sample, put at offset 0
	ddp->ClearSeqFlag(DDP_SEQ_FLAG_S1);
	ddp->BurstEnableAt( "jim2_setup" );
	waitForS1Flag( 1000 );
	ddp->PrintHRAMDump("3, 7, 49", 0, 25);
	ddp->AcquireReadAt ("read_reg_data", currentState, 0, 16, "SDA");
	
	currentState[0] &= 0x00FF;	// jim_setup  0x10:0x0f
	currentState[1] &= 0x00FF;	// jim_setup  0x10:0x0f

	ddp->ForceIdle();

	ddp->AcquireEnableAt("read_reg_data", 0, 16, "SDA");	// Get ready to read 1 sample, put at offset 0
	ddp->ClearSeqFlag(DDP_SEQ_FLAG_S1);
	ddp->BurstEnableAt( "jimbo_setup" );
	waitForS1Flag( 1000 );
	ddp->PrintHRAMDump("3, 7, 49", 0, 25);
	ddp->AcquireReadAt ("read_reg_data", currentState, 0, 16, "SDA");
	
	currentState[0] &= 0x00FF;	// jim_setup  0x10:0x0f
	currentState[1] &= 0x00FF;	// jim_setup  0x10:0x0f

	if (false)
	{
		ovi->SetVoltage(3, 2,  3.2 V, 50 mA, -50 mA);
		ovi->SetVoltage(3, 4, -3.2 V, 50 mA, -50 mA);
		ovi->SetMeasure(3, 2, VI_MODE_DIFFERENTIAL, VI_RANGE_4V);
		ovi->SetMeasure(3, 4, VI_MODE_DIFFERENTIAL, VI_RANGE_4V);
		vi->MeasureDifferential(3, 2, 4, &result);
	}
}

extern "C" TESTAPP_API void T220() 
{   // Alert Response Address (ARA=0001100)
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.

/* Test 220
  The master initiates the ARA procedure with a START condition 
and the 7-bit ARA bus address (0001100) followed by the Read Bit (1). 
See Figure 8 in the datasheet and page 19 for a written description.
  
  If a LTC4258 is asserting the INTB pin, it acknowledges and sends 
its 7-bit bus address (010 A3 A2 A1 A0) and a 1. 

  If transfer is successfully completed, 
the LTC4258 will stop pulling down the INTB pin.

  The following is the detail descriptions of Test#220:
1. Write 0x80 into register 0x1A (Global PB: clear all interrupts)

2. Write 0x01 into register 0x01 (Int Mask: allow power enable interrupts)

3. Write 0x55 into register 0x12 (Operating Mode: set manual mode operation) 

4. Read ARA register using Receive Byte Protocol (ARA=0001100)
    --> DUT should not set ACK bit because DUT is not asserting INTb

5. Write 0x0F into register 0x19 (Power Enable PB: Power On 1-4)
    --> INTB pin should now be low 

6. Read ARA register using Receive Byte Protocol (ARA=0000100)
    --> DUT should not set ACK bit because wrong ARA address used
   
7. Test (verify) INTB pin VOL with 3mA load. 

8. Read ARA register using Receive Byte Protocol (ARA=0001100)
    --> DUT should set ACK bit and send chip's SMBus address 
	followed by a "1"  (010 A3 A2 A1 A0 1)
    --> INTB pin should go high:

9. Write 0x80 into register 0x01A (Global PB: clear all interrupts)

10. Write 0xF0 into register 0x19 (Power Enable PB: Power Off 1-4)
     --> INTB pin should be low

11. Read register 0x10 (Power Status) --> result should be 00h

12. Write 0x40 into register 0x1A (Global PB: clear INTB pin)
     --> INTB pin should be high
*/


	double	result=0.0;
	BOOL	run_status = true;
	int		unit=0, rcode=0;
	BOOL	S1Flag = false, AccumulatedFailLatch = false;
	unsigned short	currentState[20];

	ovi->SetVoltage("VDD",3.3 V, 49.0 mA, -49.0 mA);	// Vdd 3.3V
	ovi->SetVoltage("VSS", -2.0 V, 10 mA, -10 mA);	// turn -20V on

	vi->SetCurrent("IREF",		  -10.0 uA,  3.3 V,    -5.0 V);
	vi->SetCurrent("iin_apins",     0.0 uA,  3.3 V,    -5.0 V);
	vi->SetCurrent("det_apins",  -200.0 uA,  3.3 V,    -5.0 V);
	vi->SetVoltage("tobip_apins",   0.0 V, 499.0 uA, -499.0 uA);

	
	int C0_DIV = 100, T0_DIV=4;
	double sclk_drv1= 0.2 us;
	double sclk_drv2= 0.8 us;
	double sclk_hiz1= 0.0 us;
	double sclk_hiz2= 1.0 us;
	double sda_drv1=  0.0 us;
	double sda_drv2=  1.0 us;
	double sda_hiz1=  0.0 us;
	double sda_hiz2=  1.0 us;
	double sda_cmp1=  0.500 us;
	double sda_cmp2=  0.501 us;

	if (true) 	{
		C0_DIV =  50; // 4 uS
		T0_DIV =   8;
		sclk_drv1= 1.000 us;
		sclk_drv2= 2.000 us;
		sclk_hiz1= 1.000 us;
		sclk_hiz2= 4.800 us;
		
		sda_drv1=  0.500 us;
		sda_drv2=  2.500 us;
		sda_hiz1=  0.500 us;
		sda_hiz2=  4.000 us;
		sda_cmp1=  1.500 us;
		sda_cmp2=  1.510 us;

		ddp->C0Clock ("Tset1", C0_DIV);		// Set C0 = 25 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset1", T0_DIV);		// Set T0 = 4 c0clk periods = (MCLK / C0) / T0
		PERIOD1MHZ = (C0_DIV * T0_DIV) / MCLK_100MHZ;	// 250KHz data rate
		
		ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0 us, PERIOD1MHZ/2.0);


		ddp->Delays("SCLK","Tset1", DDP_DRIVE,  sclk_drv1, sclk_drv2);	// 600nS min width
		ddp->Delays("SCLK","Tset1", DDP_HIZ,    sclk_hiz1, sclk_hiz2);
		ddp->Delays("SDA", "Tset1", DDP_DRIVE,  sda_drv1,  sda_drv2 );
		ddp->Delays("SDA", "Tset1", DDP_HIZ,    sda_hiz1,  sda_hiz2 );
		ddp->Delays("SDA", "Tset1", DDP_COMPARE,sda_cmp1,  sda_cmp2 );  // Acquire memory uses first edge only

		ddp->Format("addr_pins", DDP_NRZ);			// non-return to zero format
		ddp->Delays("addr_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_COMPARE,0.0 us,  1.0 us );
		ddp->SetRef("addr_pins", DDP_VIL, 0.0 V);	// driver low level
		ddp->SetRef("addr_pins", DDP_VIH, 3.3 V);	// driver high
		ddp->SetRef("addr_pins", DDP_IOH, 5.5 mA);	// to act as a pullup resistor
		ddp->SetRef("addr_pins", DDP_IOL, 5.0 mA);
		ddp->SetRef("addr_pins",  DDP_VC, 3.3 V);
		ddp->SetPatternPinControl("addr_pins", DDP_DRIVER_OFF);
		ddp->SetPatternPinControl("addr_pins", DDP_LOAD_ON);
		ddp->PinRelayState       ("addr_pins", DDP_DRIVE_SENSE);

		ddp->Delays("ctrl_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("ctrl_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("sd_pins",   "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("sd_pins",   "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("INTb",      "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("INTb",      "Tset1", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->SetRef("INTb",      DDP_IOH, 3.0 mA);	// to act as a pullup resistor
		ddp->SetRef("INTb",      DDP_IOL, 3.0 mA);
		ddp->SetRef("INTb",      DDP_VC,  3.3 V);

		ddp->SetRef("RESETb",   DDP_VC,  3.3 V);
		ddp->SetRef("AUXin",    DDP_VC,  0.0 V);
		ddp->SetRef("AUTO",     DDP_VC,  0.0 V);
		ddp->SetRef("DCDISCON", DDP_VC,  3.3 V);
		ddp->SetPatternPinControl("RESETb",   DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUXin",    DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUTO",     DDP_LOAD_ON);
		ddp->SetPatternPinControl("DCDISCON", DDP_LOAD_ON);
		ddp->PinRelayState("ctrl_pins", DDP_DRIVE_SENSE);
	}

	ddp->AcquireEnableAt("read_reg_data", 0, 4, "SDA");	// Get ready to read 1 sample, put at offset 0
	ddp->ClearSeqFlag(DDP_SEQ_FLAG_S1);
	ddp->BurstEnableAt( "t220_setup" );
//1.	Write 0x80 into register 0x1A (Global PB: clear all interrupts)
//2.	Write 0x01 into register 0x01 (Int Mask: allow power enable interrupts)
//3.	Write 0x55 into register 0x12 (Operating Mode: set manual mode operation) 
//4.	Read ARA register using Receive Byte Protocol (ARA 001100)
//       --> DUT should not set ACK bit because DUT is not asserting INTb
/*
	waitForS1Flag( 1000 );				// pause at 588uS
	rcode = ddp->BurstReadCode();
	ddp->SetCPUFlag (DDP_CPU_FLAG_C1);	// continue pattern
*/
//5.	Write 0x0F into register 0x19 (Power Enable PB: Power On 1-4)
//       --> INTB pin should now be low 
/*
	waitForS1Flag( 1000 );				// pause at 712uS-588uS=124uS
	rcode = ddp->BurstReadCode();
	ddp->SetCPUFlag (DDP_CPU_FLAG_C1);	// continue pattern
*/
//6.	Read ARA register using Receive Byte Protocol (ARA 00100)
//       --> DUT should not set ACK bit because wrong ARA address used
   
//7.	Test (verify) INTB pin VOL with 3mA load. 
//8.	Read ARA register using Receive Byte Protocol (ARA 01100)
//       --> DUT should set ACK bit and send chip's SMBus address 
//           followed by a "1" (010 A3 A2 A1 A0 1)
//       --> INTB pin should go high:

//9.	Write 0x80 into register 0x01A (Global PB: clear all interrupts)
//10.	Write 0xF0 into register 0x19 (Power Enable PB: Power Off 1-4)
//       --> INTB pin should be low

//11.	Read register 0x10 (Power Status) --> result should be 00h
//12.	Write 0x40 into register 0x1A (Global PB: clear INTB pin)
//       --> INTB pin should be high

	waitForS1Flag( 1000 ); // 1452uS
//	rcode = ddp->BurstReadCode();

	ddp->AcquireReadAt ("read_reg_data", currentState, 0, 4, "SDA");
	
	currentState[0] &= 0x00FF;	// ARA byte = don't care
	currentState[1] &= 0x00FF;	// ARA byte = don't care
	currentState[3] &= 0x00FF;	// ARA byte = SMBus address
	currentState[4] &= 0x00FF;	// Power Status reg = 0x00

	AccumulatedFailLatch = ddp->ReadAFL();  // ARA ACK bits and INTb tests

	ddp->ForceIdle();


}

extern "C" TESTAPP_API void T790() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.

	double	freq2[3], ratio2[3], fclk[3], gateTime, fExpect[3], divider[3];
	BOOL	run_status = true;
	int		i, unit=0, result2[3];
	BOOL	S1Flag = false;
	unsigned short	tmuErrorCode=0;
    

	ovi->SetVoltage("VDD",3.3 V, 49.0 mA, -49.0 mA);	// Vdd 3.3V
	ovi->SetVoltage("VSS", -2.0 V, 10 mA, -10 mA);	// turn -20V on

	vi->SetCurrent("IREF",		  -10.0 uA,  3.3 V,    -5.0 V);
	vi->SetCurrent("iin_apins",   -20.0 uA,  3.3 V,    -5.0 V);
	vi->SetVoltage("det_apins",     1.0 V, 499.0 uA, -499.0 uA);
	vi->SetVoltage("tobip_apins",   0.0 V, 499.0 uA, -499.0 uA);

	
	int C0_DIV = 100, T0_DIV=4;
	double sclk_drv1= 0.2 us;
	double sclk_drv2= 0.8 us;
	double sclk_hiz1= 0.0 us;
	double sclk_hiz2= 1.0 us;
	double sda_drv1=  0.0 us;
	double sda_drv2=  1.0 us;
	double sda_hiz1=  0.0 us;
	double sda_hiz2=  1.0 us;
	double sda_cmp1=  0.500 us;
	double sda_cmp2=  0.501 us;


	if (false) 	{
		C0_DIV = 100;
		T0_DIV=4;
		ddp->C0Clock ("Tset1", C0_DIV_100);		// Set C0 = 100 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset1", T0_DIV_4);		// Set T0 = 4 c0clk periods = (MCLK / C0) / T0
		PERIOD     = (C0_DIV_100 * T0_DIV_4) / MCLK_100MHZ;	// 250KHz data rate
		ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0, PERIOD/2.0);
		ddp->Delays("SCLK","Tset1", DDP_DRIVE,  1.0 us, 2.0 us);	// 600nS min width
		ddp->Delays("SCLK","Tset1", DDP_HIZ,    1.0 us, 1.2*PERIOD);
		ddp->Delays("SDA", "Tset1", DDP_DRIVE,  0.5 us, 2.5 us);
		ddp->Delays("SDA", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
		ddp->Delays("SDA", "Tset1", DDP_COMPARE,1.5 us, 1.51 us); // Acquire memory uses first edge only
	}
	
	if (true) 	{
		C0_DIV =  25; // 1 uS
		T0_DIV =   4;
		sclk_drv1= 0.4 us;
		sclk_drv2= 0.9 us;
		sclk_hiz1= 0.000 us;
		sclk_hiz2= 1.000 us;
		
		sda_drv1=  0.010 us;
		sda_drv2=  1.000 us;
		sda_hiz1=  0.000 us;
		sda_hiz2=  1.000 us;
		sda_cmp1=  0.830 us;
		sda_cmp2=  0.840 us;


		ddp->C0Clock ("Tset1", C0_DIV);		// Set C0 = 25 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset1", T0_DIV);		// Set T0 = 8 c0clk periods = (MCLK / C0) / T0
		PERIOD1MHZ = (C0_DIV * T0_DIV) / MCLK_100MHZ;	// 250KHz data rate

		ddp->C0Clock ("Tset2", C0_DIV);		// Set C0 = 25 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset2", 2);	    	// Set T0 = 2 c0clk periods = (MCLK / C0) / T0
		
		ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0 us, PERIOD1MHZ/2.0);


		ddp->Delays("SCLK","Tset1", DDP_DRIVE,  sclk_drv1, sclk_drv2);	// 600nS min width
		ddp->Delays("SCLK","Tset1", DDP_HIZ,    sclk_hiz1, sclk_hiz2);
		ddp->Delays("SDA", "Tset1", DDP_DRIVE,  sda_drv1,  sda_drv2 );
		ddp->Delays("SDA", "Tset1", DDP_HIZ,    sda_hiz1,  sda_hiz2 );
		ddp->Delays("SDA", "Tset1", DDP_COMPARE,sda_cmp1,  sda_cmp2 );  // Acquire memory uses first edge only
		ddp->SetRef("i2c_pins", DDP_IOH, 4.0 mA);	// to act as a pullup resistor
		ddp->SetRef("i2c_pins", DDP_IOL, 4.0 mA);

		ddp->Delays("addr_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_COMPARE,0.0 us,  1.0 us );
		ddp->Delays("A3",        "Tset1", DDP_DRIVE,  0.0 us,  0.5 us );
		ddp->Delays("addr_pins", "Tset2", DDP_DRIVE,  0.0 us,  0.5 us );
		ddp->Delays("addr_pins", "Tset2", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset2", DDP_COMPARE,0.0 us,  1.0 us );

		// Test MODE 2
		ddp->SetRef("A0", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A1", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A2", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A3", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetPatternPinControl("A2", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
		ddp->SetPatternPinControl("A3", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
		ddp->PinRelayState("A2", DDP_DUT_DRV_OPEN);

		// Test MODE 3
		ddp->SetRef("A0", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A1", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A2", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A3", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetPatternPinControl("A2", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
		ddp->SetPatternPinControl("A3", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
		ddp->PinRelayState("A0", DDP_DRIVE_SENSE);
		ddp->PinRelayState("A1", DDP_DRIVE_SENSE);
		ddp->PinRelayState("A2", DDP_DRIVE_SENSE);
		ddp->PinRelayState("A3", DDP_DRIVE_SENSE);

		ddp->Delays("ctrl_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("ctrl_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("sd_pins",   "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("sd_pins",   "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("INTb",      "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("INTb",      "Tset1", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("INTb",      "Tset1", DDP_COMPARE,0.83 us,  0.84 us );

		ddp->SetRef("RESETb",   DDP_VC,  3.3 V);
		ddp->SetRef("AUXin",    DDP_VC,  0.0 V);
		ddp->SetRef("AUTO",     DDP_VC,  0.0 V);
		ddp->SetRef("DCDISCON", DDP_VC,  3.3 V);
		ddp->SetPatternPinControl("RESETb",   DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUXin",    DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUTO",     DDP_LOAD_ON);
		ddp->SetPatternPinControl("DCDISCON", DDP_LOAD_ON);
		ddp->PinRelayState("ctrl_pins", DDP_DRIVE_SENSE);

		ddp->Format("TMRA", DDP_RZ);			// return to one format,
		ddp->SetRef("TMRA", DDP_VIL, 0.0 V);	// driver low level
		ddp->SetRef("TMRA", DDP_VIH, 3.3 V);	// driver high level
		ddp->SetRef("TMRA", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetRef("TMRA", DDP_VOL, 0.5 V);	// driver low level
		ddp->SetRef("TMRA", DDP_VOH, 0.5 V);	// driver high level
		ddp->SetRef("TMRA", DDP_IOH, 0.0 mA);	// to act as a pullup resistor
		ddp->SetRef("TMRA", DDP_IOL, 0.0 mA);
		ddp->Delays("TMRA","Tset1", DDP_DRIVE,  0.0 us, 1.0 us);
		ddp->Delays("TMRA","Tset1", DDP_HIZ,    0.0 us, 1.0 us);
		ddp->Delays("TMRA","Tset1", DDP_COMPARE,0.5 us, 0.51 us);
		
		ddp->Delays("TMRA","Tset2", DDP_DRIVE,  0.2 us, 1.0 us);	// 600nS min width
		ddp->Delays("TMRA","Tset2", DDP_HIZ,    0.2 us, 1.0 us);
		ddp->Delays("TMRA","Tset2", DDP_COMPARE,0.5 us, 0.51 us);  // Acquire memory uses first edge only
		
		ddp->SetUserPinControl("TMRA", DDP_DATA_LOW);
		ddp->SetUserPinControl("TMRA", DDP_DRIVER_ON);
		ddp->SetPatternPinControl("TMRA", DDP_LOAD_OFF);
		ddp->PinRelayState("TMRA", DDP_DRIVE_SENSE);
	}

	divider[0] = 224.0;
	divider[1] = 112.0; // 112
	divider[2] = 448.0; // 448

    fclk[0] = 1000e3;
    fclk[1] = 1000e3;
    fclk[2] = 1000e3;

// A2=A3/224
    i=0;
	fExpect[i] = fclk[i]/divider[i];
	gateTime = 8.1/fExpect[i];  // min 8 periods
	ddp->TMUFrequency(DDP_TMU_PATTERN_ARM, "TMRA", DDP_TMU_FALLING, gateTime, DDP_TMU_COMP_HIGH, fExpect[i], true);
	ddp->ClearSeqFlag(DDP_SEQ_FLAG_ALL);
	ddp->BurstEnableAt( "t790_setup1" );
	waitForS2Flag(10);
	ddp->TMUMeasure(&freq2[i], 10.0 ms, true);
	ddp->TMULastError(&tmuErrorCode);
	ratio2[i] = fclk[i]/freq2[i];
	result2[i] = int(ratio2[i]+0.5);
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
	waitForS1Flag(40);

// A2=A3/112
    i=1;
	fExpect[i] = fclk[i]/divider[i];
	gateTime = 8.1/fExpect[i];  // min 8 periods
	ddp->TMUFrequency(DDP_TMU_PATTERN_ARM, "TMRA", DDP_TMU_FALLING, gateTime, DDP_TMU_COMP_HIGH, fExpect[i], true);
	ddp->ClearSeqFlag(DDP_SEQ_FLAG_ALL);
	ddp->BurstEnableAt( "t790_setup2" );
	waitForS2Flag(10);
	ddp->TMUMeasure(&freq2[i], 6.0 ms, true);
	ddp->TMULastError(&tmuErrorCode);
	ratio2[i] = fclk[i]/freq2[i];
	result2[i] = int(ratio2[i]);
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
	waitForS1Flag(40);

// A2=A3/448
    i=2;
	fExpect[i] = fclk[i]/divider[i];
	gateTime = 8.1/fExpect[i];  // min 8 periods
	ddp->TMUFrequency(DDP_TMU_PATTERN_ARM, "TMRA", DDP_TMU_FALLING, gateTime, DDP_TMU_COMP_HIGH, fExpect[i], true);
	ddp->ClearSeqFlag(DDP_SEQ_FLAG_ALL);
	ddp->BurstEnableAt( "t790_setup3" );
	waitForS2Flag(10);
	ddp->TMUMeasure(&freq2[2], 10.0 ms, true);
	ddp->TMULastError(&tmuErrorCode);
	ratio2[i] = fclk[i]/freq2[i];
	result2[i] = int(ratio2[i]+0.5);
	ddp->SetCPUFlag(DDP_CPU_FLAG_C1);
	waitForS1Flag(40);
	

	ddp->ForceIdle();

}

extern "C" TESTAPP_API void T310() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


	double	freq2[3], ratio2[3], fclk[3], gateTime, fExpect[3], divider[3];
	BOOL	run_status = true;
	int		i, unit=0, result2[3];
	BOOL	S1Flag = false;
	unsigned short	tmuErrorCode=0;
    

	ovi->SetVoltage("VDD",3.3 V, 49.0 mA, -49.0 mA);	// Vdd 3.3V
	ovi->SetVoltage("VSS", -2.0 V, 10 mA, -10 mA);	// turn -20V on

	vi->SetCurrent("IREF",		  -10.0 uA,  3.3 V,    -5.0 V);
	vi->SetCurrent("iin_apins",   -20.0 uA,  3.3 V,    -5.0 V);
	vi->SetVoltage("det_apins",     1.0 V, 499.0 uA, -499.0 uA);
	vi->SetVoltage("tobip_apins",   0.0 V, 499.0 uA, -499.0 uA);

	
	int C0_DIV = 100, T0_DIV=4;
	double sclk_drv1= 0.2 us;
	double sclk_drv2= 0.8 us;
	double sclk_hiz1= 0.0 us;
	double sclk_hiz2= 1.0 us;
	double sda_drv1=  0.0 us;
	double sda_drv2=  1.0 us;
	double sda_hiz1=  0.0 us;
	double sda_hiz2=  1.0 us;
	double sda_cmp1=  0.500 us;
	double sda_cmp2=  0.501 us;


	if (false) 	{
		C0_DIV = 100;
		T0_DIV=4;
		ddp->C0Clock ("Tset1", C0_DIV_100);		// Set C0 = 100 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset1", T0_DIV_4);		// Set T0 = 4 c0clk periods = (MCLK / C0) / T0
		PERIOD     = (C0_DIV_100 * T0_DIV_4) / MCLK_100MHZ;	// 250KHz data rate
		ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0, PERIOD/2.0);
		ddp->Delays("SCLK","Tset1", DDP_DRIVE,  1.0 us, 2.0 us);	// 600nS min width
		ddp->Delays("SCLK","Tset1", DDP_HIZ,    1.0 us, 1.2*PERIOD);
		ddp->Delays("SDA", "Tset1", DDP_DRIVE,  0.5 us, 2.5 us);
		ddp->Delays("SDA", "Tset1", DDP_HIZ,    0.0 us, PERIOD);
		ddp->Delays("SDA", "Tset1", DDP_COMPARE,1.5 us, 1.51 us); // Acquire memory uses first edge only
	}
	
	if (true) 	{
		C0_DIV =  25; // 1 uS
		T0_DIV =   4;
		sclk_drv1= 0.4 us;
		sclk_drv2= 0.9 us;
		sclk_hiz1= 0.000 us;
		sclk_hiz2= 1.000 us;
		
		sda_drv1=  0.010 us;
		sda_drv2=  1.000 us;
		sda_hiz1=  0.000 us;
		sda_hiz2=  1.000 us;
		sda_cmp1=  0.830 us;
		sda_cmp2=  0.840 us;


		ddp->C0Clock ("Tset1", C0_DIV);		// Set C0 = 25 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset1", T0_DIV);		// Set T0 = 8 c0clk periods = (MCLK / C0) / T0
		PERIOD1MHZ = (C0_DIV * T0_DIV) / MCLK_100MHZ;	// 250KHz data rate

		ddp->C0Clock ("Tset2", C0_DIV);		// Set C0 = 25 mclk periods = MCLK / C0
		ddp->T0Clock ("Tset2", 2);	    	// Set T0 = 2 c0clk periods = (MCLK / C0) / T0
		
		ddp->Delays("Trigger", "Tset1", DDP_DRIVE,   0.0 us, PERIOD1MHZ/2.0);


		ddp->Delays("SCLK","Tset1", DDP_DRIVE,  sclk_drv1, sclk_drv2);	// 600nS min width
		ddp->Delays("SCLK","Tset1", DDP_HIZ,    sclk_hiz1, sclk_hiz2);
		ddp->Delays("SDA", "Tset1", DDP_DRIVE,  sda_drv1,  sda_drv2 );
		ddp->Delays("SDA", "Tset1", DDP_HIZ,    sda_hiz1,  sda_hiz2 );
		ddp->Delays("SDA", "Tset1", DDP_COMPARE,sda_cmp1,  sda_cmp2 );  // Acquire memory uses first edge only
		ddp->SetRef("i2c_pins", DDP_IOH, 4.0 mA);	// to act as a pullup resistor
		ddp->SetRef("i2c_pins", DDP_IOL, 4.0 mA);

		ddp->Delays("addr_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset1", DDP_COMPARE,0.0 us,  1.0 us );
		ddp->Delays("A3",        "Tset1", DDP_DRIVE,  0.0 us,  0.5 us );
		ddp->Delays("addr_pins", "Tset2", DDP_DRIVE,  0.0 us,  0.5 us );
		ddp->Delays("addr_pins", "Tset2", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("addr_pins", "Tset2", DDP_COMPARE,0.0 us,  1.0 us );

		// Test MODE 2
		ddp->SetRef("A0", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A1", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A2", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetRef("A3", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetPatternPinControl("A2", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
		ddp->SetPatternPinControl("A3", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
		ddp->PinRelayState("A2", DDP_DUT_DRV_OPEN);

		if (false)// Test MODE 3
		{
			ddp->SetRef("A0", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
			ddp->SetRef("A1", DDP_VC,  5.0 V);	// Use commutation voltage and Ioh
			ddp->SetRef("A2", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
			ddp->SetRef("A3", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
			ddp->SetPatternPinControl("A2", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
			ddp->SetPatternPinControl("A3", DDP_LOAD_OFF);	// A2 is an output during TEST MODE 3
			ddp->PinRelayState("A0", DDP_DRIVE_SENSE);
			ddp->PinRelayState("A1", DDP_DRIVE_SENSE);
			ddp->PinRelayState("A2", DDP_DRIVE_SENSE);
			ddp->PinRelayState("A3", DDP_DRIVE_SENSE);
		}

		ddp->Delays("ctrl_pins", "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("ctrl_pins", "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("sd_pins",   "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("sd_pins",   "Tset1", DDP_HIZ,    0.0 us,  1.0 us );

		ddp->Delays("INTb",      "Tset1", DDP_DRIVE,  0.0 us,  1.0 us );
		ddp->Delays("INTb",      "Tset1", DDP_HIZ,    0.0 us,  1.0 us );
		ddp->Delays("INTb",      "Tset1", DDP_COMPARE,0.83 us,  0.84 us );

		ddp->SetRef("RESETb",   DDP_VC,  3.3 V);
		ddp->SetRef("AUXin",    DDP_VC,  0.0 V);
		ddp->SetRef("AUTO",     DDP_VC,  0.0 V);
		ddp->SetRef("DCDISCON", DDP_VC,  3.3 V);
		ddp->SetPatternPinControl("RESETb",   DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUXin",    DDP_LOAD_ON);
		ddp->SetPatternPinControl("AUTO",     DDP_LOAD_ON);
		ddp->SetPatternPinControl("DCDISCON", DDP_LOAD_ON);
		ddp->PinRelayState("ctrl_pins", DDP_DRIVE_SENSE);

		ddp->Format("TMRA", DDP_RZ);			// return to one format,
		ddp->SetRef("TMRA", DDP_VIL, 0.0 V);	// driver low level
		ddp->SetRef("TMRA", DDP_VIH, 3.3 V);	// driver high level
		ddp->SetRef("TMRA", DDP_VC,  3.3 V);	// Use commutation voltage and Ioh
		ddp->SetRef("TMRA", DDP_VOL, 0.5 V);	// driver low level
		ddp->SetRef("TMRA", DDP_VOH, 0.5 V);	// driver high level
		ddp->SetRef("TMRA", DDP_IOH, 0.0 mA);	// to act as a pullup resistor
		ddp->SetRef("TMRA", DDP_IOL, 0.0 mA);
		ddp->Delays("TMRA","Tset1", DDP_DRIVE,  0.0 us, 1.0 us);
		ddp->Delays("TMRA","Tset1", DDP_HIZ,    0.0 us, 1.0 us);
		ddp->Delays("TMRA","Tset1", DDP_COMPARE,0.5 us, 0.51 us);
		
		ddp->Delays("TMRA","Tset2", DDP_DRIVE,  0.2 us, 1.0 us);	// 600nS min width
		ddp->Delays("TMRA","Tset2", DDP_HIZ,    0.2 us, 1.0 us);
		ddp->Delays("TMRA","Tset2", DDP_COMPARE,0.5 us, 0.51 us);  // Acquire memory uses first edge only
		
		ddp->SetUserPinControl("TMRA", DDP_DATA_LOW);
		ddp->SetUserPinControl("TMRA", DDP_DRIVER_ON);
		ddp->SetPatternPinControl("TMRA", DDP_LOAD_OFF);
		ddp->PinRelayState("TMRA", DDP_DRIVE_SENSE);
	}

	divider[0] = 224.0;
	divider[1] = 112.0; // 112
	divider[2] = 448.0; // 448

    fclk[0] = 1000e3;
    fclk[1] = 1000e3;
    fclk[2] = 1000e3;

// A2=A3/224
/* Error Code:
0 No Error
1 Time out: No Arm
2 Time out: No Start
3 Time out: No Stop
4 Overflow. Need larger range
5 Underflow: Need smaller range
*/
	fExpect[0] = 27.0 KHz;
	gateTime = 8.1/fExpect[0];  // min 8 periods
	ddp->TMUFrequency(DDP_TMU_PROG_ARM, "TMRA", DDP_TMU_FALLING, gateTime, DDP_TMU_COMP_HIGH, fExpect[0], true);
	ddp->TMUArm ();
	ddp->TMUMeasure(&freq2[0], 10.0 ms, true);
	ddp->TMULastError(&tmuErrorCode);
	freq2[1] = 1.0/freq2[0];

	ddp->ForceIdle();

}

