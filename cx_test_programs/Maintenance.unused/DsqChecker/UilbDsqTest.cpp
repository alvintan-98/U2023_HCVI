// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   20120210  LMullen     Split Dsq test from UilbDpcHvdpDsqTest.cpp
// --------------------------------------------------------------------------------------------------------------------

#include "StdAfx.h"             // DsqChecker precompiled headers
#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#define MCLK_FREQ 100e6
#define IO_BIT_ENABLE     OFF       /* Signals are inverted */
#define IO_BIT_DISABLE    ON

// From ../DPCChecker/CheckDPC.h:
#define TSET1                   "TSET1"
#define TSET2                   "TSET2"
#define ALLPINS                 "Allpins"
#define INPUTS                  "Inputs"
#define OUTPUTS                 "Outputs"
#define PMUPIN                  "PMUpin"
#define CAL_DC_FLAG             false
#define CAL_AC_FLAG             false
#define DUT_PATTERN_NAME        "DPC_dut_pattern_test.do"

static void UilbDsqSetupDpc(int InstSlot);

static 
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
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|______
	// Drive_Data  _______|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window ____________________________________________
	//
	// Tset2 Compare Period
	// Driver_En   ________________________________________|~~|___
	// Drive_Data  ________________________________________|~~|___
	// Compare_Window _______________________________|~~|_________

	// Set up the clocks 
		ddp->C0Clock (TSET1, 7);			  // Set C0 = 7 mclk periods
		ddp->C0Clock (TSET2, 7);			 
		ddp->T0Clock (TSET1, 1);			  // Set T0 = 7 mclk periods
		ddp->T0Clock (TSET2, 1);			  
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, (1/MCLK_FREQ)*0, (1/MCLK_FREQ)*12,CAL_AC_FLAG);
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   (1/MCLK_FREQ)*1, (1/MCLK_FREQ)*7,CAL_AC_FLAG);
		// Compare Window: start = 102mclk's, width = 1mclk's; stop = 103mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, (1/MCLK_FREQ)*102, (1/MCLK_FREQ)*103,CAL_AC_FLAG);	// remove the strobe

	// Set up Compare period with TSET 2
		// Drive Enable Window: start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_HIZ, (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,CAL_AC_FLAG);
		// Drive Data Window:	start = 5mclk's, width = 1mclk's; stop = 6mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,   (1/MCLK_FREQ)*5, (1/MCLK_FREQ)*6,CAL_AC_FLAG);
		// Compare Window: start = 3mclk's, width = 1mclk's; stop = 4mclk's
			ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, (1/MCLK_FREQ)*3, (1/MCLK_FREQ)*4,CAL_AC_FLAG);
																									 
} // delay_func_setup

static
void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef (INPUTS,  DDP_VIL, 0.0, CAL_DC_FLAG);	// driver low level
		ddp->SetRef (INPUTS,  DDP_VIH, 4.0, CAL_DC_FLAG);	// driver high level
		ddp->SetRef (OUTPUTS, DDP_VOL, 1.0, CAL_DC_FLAG);	// comparator low level was 1.5
		ddp->SetRef (OUTPUTS, DDP_VOH, 3.0, CAL_DC_FLAG);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef (OUTPUTS, DDP_IOL, 4e-3, CAL_DC_FLAG);	// 4mA sink current
		ddp->SetRef (OUTPUTS, DDP_IOH, 4e-3, CAL_DC_FLAG);	// 4mA source current
		ddp->SetRef (OUTPUTS, DDP_VC,  2.0,  CAL_DC_FLAG);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (OUTPUTS, DDP_VS,4, CAL_DC_FLAG);
		tester->WaitmSec(2);
} // level_func_setup




static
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
	ddp->ClearAFR (ALLPINS);

	ddp->ClearUserPinControl (OUTPUTS);
} // dd_init

static void SetupDdp()
{
	// Set up the clocks
	   ddp->MasterClock(DDP_INTERNAL_CLOCK, 100.0e6); // Master clock 100MHz
		ddp->C0Clock (TSET1, 10);
		ddp->T0Clock (TSET1, 2);

		ddp->C0Clock (TSET2, 10);
		ddp->T0Clock (TSET2, 4);

		ddp->ClockSelect (ALLPINS, DDP_T0); // Set allpins at T0 rate

		ddp->Format (ALLPINS, DDP_RZ);
	// Drive Enable Window
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 5.0e-9, 195.0e-9);
	// Drive Data Window
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,  10.0e-9, 190e-9);
	// Compare Window
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 80.0e-9, 120.0e-9);

	// Drive Enable Window
		ddp->Delays (ALLPINS, TSET2, DDP_HIZ, 20.0e-9, 380.0e-9);
	// Drive Data Window
		ddp->Delays (ALLPINS, TSET2, DDP_DRIVE,  40.0e-9, 360e-9);
	// Compare Window
		ddp->Delays (ALLPINS, TSET2, DDP_COMPARE, 100.0e-9, 300.0e-9);

    // Set voltage levels
		ddp->SetRef (ALLPINS, DDP_VIH, 	3.0);
		ddp->SetRef (ALLPINS, DDP_VIL, 	0.0);
		ddp->SetRef (ALLPINS, DDP_VOH, 	2.0);
		ddp->SetRef (ALLPINS, DDP_VOL, 	0.0);
		ddp->SetRef (ALLPINS, DDP_IOH, 	10e-3);
		ddp->SetRef (ALLPINS, DDP_IOL, 	10e-3);
		ddp->SetRef (ALLPINS, DDP_VC, 	1.0);

}

void dpc_init (void)
{
	// Set up the levels, delays and formats
      SetupDdp();

	// Disable keepalive
		ddp->KeepAliveTset ("TSET1"); 		// Assign keep alive tset = 1
		ddp->KeepAliveDisable("ALLPINS"); 	// Disable keep alive
		ddp->KeepAlive ("ALLPINS", DDP_H);	// Set keepalive/idle data Compare High

	   ddp->ClearRelays(); 					// Open all relays
	   ddp->ClearFails();						// Clear all failures
	   ddp->ClearAFR ("ALLPINS");

	   ddp->ClearUserPinControl ("OUTPUTS");
} // dpc_init

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// This test the 6 Dut pogo cables that comes out of the DSQ board to the Dut/ loadBoard.(see page2 912-0194-00)
// The signals tested are: DUT_A0_CLK,DUT_C0_CLK,DUT_T0_CLK,DUT_A1_CLK, DUT_SCOPE_SYNC and DUT_PROBE. 
// The chicklet used is 956-1122-00 (912-1122-00F01). The Tmu is used to measure the frequency transmitted 
// by each of the above signals using the following route:
//                                                       |\                                  _______________
//                         _____      |\                 | \                                |               |   
//    ScopeSync Test -----|     |-----| \                |  \                               |  To TMU       |               
//            T0_CLK -----|     |-----|  \    Dut_Probe  |   \     CMUX_ON_TMU HI/Lo        | DSQ(pg3)      |                
//            C0_CLK -----|     |-----| \_|--------------| \__|-----------------------------|               |               
//            A1_CLK -----|     |-----|  /               |   /                              |               |               
//            A0_CLK -----|_____|-----| /                |  /                               |               |
//    DSQ(pg4)             Buffer     |/                 | /                                |               |
//                         DSQ(pg4)  Chicklet            |/                                 |               |
//                                    5-1 Mux           16-1 Mux DSQ(pg13)                  |_______________|
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
trumped_result UilbDsqTest (int InstSlot)
{
	BOOL passFlag = TRUE;
	double rResult;
	int     ILBTMSlot = instrumentSlotToLbSlot(InstSlot);
	double f = 25.0*1e6;
	double	    min = f * (0.70), max = f * (1.30);
	double	    minScopeSync = 2.0*1e6, maxScopeSync =  35.0*1e6; // Limits are loose because we only care if we can measure the signal.Also The system can be uncalled.
	int chickCode[] = {0x0,  // A0 Clk
					   0x4,  // C0 Clk
					   0x8,  // T0 Clk
					   0x10}; // A1 Clk

	static const char * testDesc[] ={"DUT_A0_CLK","DUT_C0_CLK","DUT_T0_CLK","DUT_A1_CLK"};

	tester->DLogTestTitle("Dsq DUT IO Test");
	bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
	if (!lbOK){
		tester->DLogTestMessage(1, "  Skipping Dsq DUT IO Test");
		return Skipped_result;
	}
	
	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
		if (!tester->IsEmulating()){
			tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
			return Fail_result;
		}
	}

	// SLM 93833 Initialize DDP before using
	const char    pattern_file[] = "UILB_dut_pattern.do";

	// SLM 93833 Initialize DDP before using
	ddp->Init();
	ddp->UnMap();
	ddp->EnableSite(1);

  	const char *patPath = tester->GetFilePath(pattern_file);
	ddp->PatternLoad(patPath, DDP_PATTERN_LOAD_SVM);
	ddp->PatternCurrent(patPath);
	
	int first_Slot = BackPlaneSlotForCageSlot (InstSlot);
	int dpcSlot = 0;
	for (int i = first_Slot;i < (first_Slot+OEM_TESTHEAD_SLOTS);i++) {
		if (dpc->IsDpc(i)) {		// Get the first slot number for the DPC
			dpcSlot =i;
			break;
		}
	}
	if( dpcSlot==0){ // no DPC found
		tester->DLogFailMessage(InstSlot,0,0, "No DPC found in this cage", "Failed");
		return Skipped_result;
	}

	Chicklet *Chick = new Chicklet(ILBTMSlot);
	Chick->WritePort(IO_BIT_0, IO_BIT_ENABLE); // enable light

	UilbDsqSetupDpc (dpcSlot);

	// Init the dynamic digital system
	dd_init();

	//	Disable all PinCard	Drivers.
	ddp->Reset();
	ddp->ForceIdle();	// Disable Drivers
	ddp->Format( ALLPINS, DDP_RZ );
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 100*1e+6 );// Set Master Clock to 100 MHz
	WaitmSec (1);

	ddp->Delays( ALLPINS, "Clock1", DDP_DRIVE, 0.0e-9, 12.0e-9 );
	WaitmSec (10);
	ddp->TMUResetTMU ();
	char chanStr[32];
	sprintf(chanStr, "%d", 2);
	ddp->TMUFrequency (DDP_TMU_PROG_ARM,		// TMU arm source
					   chanStr,                 // selected channel
					   DDP_TMU_RISING, 			// edge enabling event
					   250.0*1e-3,				// Gate Time
					   DDP_TMU_COMP_HIGH,		// comparator
					   100*1e6					// expected Frequency
					   );

	for (int i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG (dpc, i, DPC_TMU_ENABLE, 0);
	}

	for (int code=0; code<4; code++){
		Chick->WritePort(chickCode[code]); //select dut signal. This will be routed to DUT_PROBE
		WaitmSec (10);
		SETDSQREG( dsq, InstSlot, DSQ_SBI_CSR, 0x4 );  //Dut IO Enable.(DUT_SITE_ON)
		SETDSQREG( dsq, InstSlot, DSQ_SBI_TMU_CTRL, 0x1C );	// Set DSQ mux control to DUT_PROBE
		WaitmSec (5);
		SETDSQREG( dsq, InstSlot, DSQ_SBI_TMU_CTRL, 0x3C );	// Set DSQ mux control to DUT_PROBE	and Clock Mux enable
		WaitmSec (10);
		ddp->TMUArm ();
		WaitmSec (10);
		ddp->TMUMeasure (&rResult, 1.0, false);
		passFlag &= tester->DLog(abs(AUTONUM), "Dut_Probe Clock Frequency", rResult, min, max, U_MHz,  testDesc[code], InstSlot, 0);
	}

	// Setup the patterns to drive and measure the frequency of the Scope Sync signal.
	ddp->ForceIdle();	// Disable Drivers
	ddp->TMUResetTMU ();
	WaitmSec (5);

	ddp->TMUResetTMU ();
	ddp->TMUFrequency (DDP_TMU_PROG_ARM,		// TMU arm source
					   chanStr,                 // selected channel
					   DDP_TMU_RISING, 			// edge enabling event
					   250.0*1e-3,				// Gate Time
					   DDP_TMU_COMP_HIGH,		// comparator
					   25*1e6					// expected Frequency
					   );

	ddp->BurstEnableAt( "scopeSyncTest" );
	WaitmSec (1);
	Chick->WritePort(0xC); //select ScopeSync dut signal. This will be routed to DUT_PROBE
	WaitmSec (10);
	SETDSQREG( dsq, InstSlot, DSQ_SBI_CSR, 0x4 );  //Dut IO Enable.(DUT_SITE_ON)
	SETDSQREG( dsq, InstSlot, DSQ_SBI_TMU_CTRL, 0x1C );	// Set DSQ mux control to DUT_PROBE
	WaitmSec (1);
	SETDSQREG( dsq, InstSlot, DSQ_SBI_TMU_CTRL, 0x3C );	// Set DSQ mux control to DUT_PROBE	and Clock Mux enable
	WaitmSec (10);

	ddp->TMUMeasure (&rResult, 1.0, false);
	passFlag &= tester->DLog(AUTONUM, "Dut_Probe Clock Frequency", rResult, minScopeSync, maxScopeSync, U_MHz,"DUT_SCOPE_SYNC" , InstSlot, 0);

	// Clean up
	ddp->TMUResetTMU ();
	ddp->ForceIdle();	// Disable Drivers
	ddp->Format( ALLPINS, DDP_RZ );
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();
	Chick->WritePort(0xFF); // All chicklet circuits (and LED) off
	return passFlag ? Pass_result: Fail_result;
}

void UilbDsqSetupDpc (int InstSlot)
{
	int i, unit, pin;
	for (i=1;i<=OEM_CAGES;i++) ddp->DeselectCage(i);
	ddp->SelectCage(InstSlot/OEM_TESTHEAD_SLOTS + 1);
	ddp->GetUnitMap(1, InstSlot, &unit);
	if (unit>0) ddp->UnMapPinCard(1, unit);

	ddp->MapPinCard(1, InstSlot);

	for (i = 0; i < 16;i++)
	{	ddp->DutPin(1,InstSlot,i+1, &pin);
		if ( pin > 0 ) ddp->UnMapDutPin(1, pin);
		ddp->MapDUTPin (i+1, InstSlot, i+1);
	}
	dpc_init();

}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
