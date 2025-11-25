
// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   080305   McFarland   SPR #97804 D. McFarland: Connect check was failing with some DDP boards.
// --------------------------------------------------------------------------------------------------------------------

#include "StdAfx.h"             // DPCChecker precompiled headers
#include "UilbDutSiteChecker.h" // DutSiteCommon includes

#define MCLK_FREQ 100e6
#define IO_BIT_LED        IO_BIT_0  /* Turns on the Chicklet LED   */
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

int DPCDutConnectTest(int slot, int masterViSlot);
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

void shutDownOviDpc (int masterViSlot)
{
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0, FALSE);
	ovi->SetVoltage (masterViSlot, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); ovi->GateOff(masterViSlot,1);
	ovi->SetVoltage (masterViSlot, 2, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); ovi->GateOff(masterViSlot,2);
	tester->WaitmSec(3);
}


///////////////////////////////////////////////////////////////////////////////////////////////////
int DetermineCompanionSlot(int InstSlot)
{
	// Determines where a companion HVDP or DPC
	// should be (if it exsits is another story) in respect to the provided slot.
	// hvdp's are always adjacent on the outside of DPC's mirrored about the DSQ
	// determine where the companion should be, based upon this
	// instruments slot in reference to the DSQ, system type, and board type

	int perspective = 1 ;
	TESTHEAD_SLOT_TYPE InstType = tester->GetBoardType(InstSlot);
	if (InstType == TH_SLOT_HVDP) {
		perspective = -1;
	}
 
	int companionSlot = 1;
	SYS_TYPE thisSystem = tester->GetSysType();
	switch (thisSystem)
	{
		case SYS_COBRA:
		case SYS_MX:
		case SYS_AMX:
			if ( ((InstSlot >=1 ) && (InstSlot < 17 )) ||
			     ((InstSlot >=33) && (InstSlot < 49 )) ||
			     ((InstSlot >=65) && (InstSlot < 81 )) ||
			     ((InstSlot >=97) && (InstSlot < 113)) )
			{
				companionSlot = -1;
			}
			break;
		case SYS_DMX:
			if (InstSlot < 6)
				companionSlot = -1;
			break;
		case SYS_CX:
		case SYS_ANYCX:
			if (InstSlot < 11)
				companionSlot = -1; 
			break;
		case SYS_MX20C:
			{
				int IlbtmSlot = MX20CSlotToCXSlot(InstSlot);
				if (IlbtmSlot < 11)
					companionSlot = -1; 
				IlbtmSlot = IlbtmSlot + (companionSlot * perspective);
				InstSlot = CXSlotToMX20CSlot(IlbtmSlot);
				return InstSlot;
			}
			break;
		case SYS_POKY:
			if (InstSlot < 10)
				companionSlot = -1;
			break;
		case SYS_UNKNOWN:
		default:
			break;
	}
	return (InstSlot + (companionSlot * perspective));
}


///////////////////////////////////////////////////////////////////////////////////////////////////
// UilbHvdpOrDpcTest
//
// This functions checks if the current instrument being tested (either DPC or HVDP) has a companion
// intrument in its adjacent slot (ex. DPC inst. with companion HVDP or HVDP with companion DPC).  If
// the current instrument being tested is a DPC and a HVDP is adjacent to it, the DPC interconnect
// test is done via loopback within the HVDP.  If the current instrument is a HVDP with a DPC adjacent
// to it, the DUT IO test is done via loopback at HVDP output.  With only a DPC being tested with no
// companion, the DUT IO test is done via loopback at DPC output.  The case for a HVDP with no DPC
// companion is not implemented.

trumped_result UilbHvdpOrDpcTest (int InstSlot)
{
	int     masterVISlot = OviSlotForCageSlot(InstSlot);
	int     ILBTMSlot    = instrumentSlotToLbSlot(InstSlot);
	int     passFlag         = TRUE;
	int     companionSlot    = 0;
	bool    companionPresent = FALSE;
	int     test_status      = TRUE;

	const char    pattern_file[] = "UILB_dut_pattern.do";

	TESTHEAD_SLOT_TYPE  Im_a;
    Im_a = tester->GetBoardType(InstSlot);
    if(Im_a == TH_SLOT_DPC)
    {
        tester->DLogTestTitle("Dpc DUT IO Test");
    }
    else
    {
        tester->DLogTestTitle("Hvdp DUT IO Test");
		tester->DLogTestMessage(1, "  Skipping Hvdp DUT IO Test - This test is not yet supported");
        return Skipped_result;
    }
 
    bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(InstSlot);
    if (!lbOK)
    {
        tester->DLogTestMessage(1, "  Skipping Dpc/Hvdp DUT IO Test - Wrong or Missing Loadboard");
        return Skipped_result;
    }
    bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
    if (!chickletOK) {
		tester->DLogFailMessage(InstSlot,0,0, "Chicklet Compatibility", "Failed");
        return Fail_result;
    }

    bool useChicklet = DcvLoadboardInterface::IsChickletStyle();
    Chicklet *Chick = NULL;
    if (useChicklet) {
        Chick = new Chicklet(ILBTMSlot);
        Chick->WritePort(IO_BIT_0, IO_BIT_ENABLE); // enable light
    }

	// SLM 93833 Initialize DDP before using
	ddp->Init();
	ddp->UnMap();
	ddp->EnableSite(1);

	const char *patPath = tester->GetFilePath(pattern_file);
	ddp->PatternLoad(patPath, DDP_PATTERN_LOAD_SVM);
	ddp->PatternCurrent(patPath);

	// determine DPC or HVDP have companion? // set perspective
	companionSlot = DetermineCompanionSlot (InstSlot);
	Im_a = tester->GetBoardType(InstSlot);
	int companionChickletSlot = instrumentSlotToLbSlot(companionSlot);
	Chicklet *CompanionChick = NULL;
	bool skipMapHVDPtoPinCard=true; // temporary until the mapping between the HVDP and DPC is understood and fixed.

	if ((tester->GetBoardType(InstSlot) == TH_SLOT_DPC && tester->GetBoardType(companionSlot) == TH_SLOT_HVDP) ||
		(tester->GetBoardType(companionSlot) == TH_SLOT_DPC && tester->GetBoardType(InstSlot) == TH_SLOT_HVDP))
	{
		if (!skipMapHVDPtoPinCard){
		companionPresent = true;

        bool companionChickletOK = DcvLoadboardInterface::IsChickletCompatible(companionSlot);
        passFlag = tester->DLog(AUTONUM, "Companion Chicklet compatibility", companionChickletOK, TRUE, TRUE, U_BOOL, NULL,companionSlot, 0);
        if(!passFlag) {
            Chick->WritePort(IO_BIT_0, IO_BIT_DISABLE);
            delete Chick;
            return Fail_result;
        }
	if(useChicklet)
        {
            CompanionChick = new Chicklet(companionChickletSlot);
		    CompanionChick->WritePort(IO_BIT_0, IO_BIT_ENABLE); // LED on
        }

		if (Im_a == TH_SLOT_DPC)
		{
			UilbSetupDpc (InstSlot);
			ddp->MapHVDPtoPinCard(InstSlot, companionSlot);
		}
		else // Im_a == TH_SLOT_HVDP
		{
			UilbSetupDpc (companionSlot);
			ddp->MapHVDPtoPinCard(companionSlot, InstSlot);
		}
		ddp->SetHVDP (ALLPINS, true);
		}//if (skipMapHVDPtoPinCard)
	}

	if (companionPresent == false) {
		UilbSetupDpc(InstSlot);
	}
	if(Im_a == TH_SLOT_DPC)
	{
		test_status = DPCDutConnectTest(InstSlot, masterVISlot);
	}
	if(Chick)
	{
		Chick->WritePort(IO_BIT_0, IO_BIT_DISABLE);
		delete Chick;
	}

	passFlag &= test_status;
	return passFlag ? Pass_result: Fail_result;

} // end UilbHvdpOrDpcTest()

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
	Chicklet *Chick = NULL;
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

	Chick = new Chicklet(ILBTMSlot);
	Chick->WritePort(IO_BIT_0, IO_BIT_ENABLE); // enable light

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
	else{
		UilbSetupDpc (dpcSlot);
	}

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

void UilbSetupDpc (int InstSlot)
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
void Fvmipmu (DDP_PMU_I_RANGE irange, double ForceVolts, double * IMeasured)
{
	double result[16];
	double sumedReadings=0;
	int i;
	ddp->PMUSetMeasureI(ALLPINS, irange, ForceVolts, FALSE);
	WaitmSec(50);
	for (i=0; i<30; i++)
	{	ddp->PMUMeasure (PMUPIN, result, FALSE);
		sumedReadings+= result[0];
		WaitmSec(10);
	}
	sumedReadings /=30;
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0.0, FALSE);
	*IMeasured = sumedReadings;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Fimvpmu (DDP_PMU_I_RANGE irange, double ForcemAmps, double * voltageMeasured)
{
	double result[16];
	double sumedReadings=0;
	int i;
	ddp->PMUSetMeasureV(ALLPINS, irange, ForcemAmps, FALSE);
	WaitmSec(50);
	for (i=0; i<30; i++)
	{	ddp->PMUMeasure (PMUPIN, result, FALSE);
		sumedReadings+= result[0];
		WaitmSec(10);
	}
	sumedReadings /=30;
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0.0, FALSE);
	*voltageMeasured = sumedReadings;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// VOH Binary search to the specified resolution
double vohSearch( int Pin_Num, int slot, double HiSearch, double LoSearch, double resolution = 0.001)
{
  int passMv = (int) ceil (HiSearch/resolution);
  int failMv = (int) floor(LoSearch/resolution);
  double CmpVal = passMv * resolution;
  int prevMv = passMv;
  int curMv;
  ///short CompReadH = 0;
  char	compchannel[20];
  unsigned short	ddpCompValueHigh[1];
  int greaterThanVOH =0;

  sprintf(compchannel,"%i",(Pin_Num+1));
  while ( (curMv = (passMv + failMv) / 2) != prevMv )
    {
      CmpVal = curMv * resolution;
      ddp->SetRef (compchannel, DDP_VOH, CmpVal);	// comparator high level
      tester->WaitmSec(6); // settling time for programing the comparator and before reading the value.

      ddp->GetCompHigh(compchannel, ddpCompValueHigh);

      greaterThanVOH =ddpCompValueHigh[0];

	  /// printf("CmpVal=%gV %d\n", CmpVal, greaterThanVOH);
      if (greaterThanVOH)
	failMv = curMv;
      else
	passMv = curMv;
      prevMv = curMv;
    }
  CmpVal = passMv * resolution;
  // printf("CmpVal=%gV result\n\n", CmpVal);
  return CmpVal;
} // end double vohSearch()

// Returns TRUE on pass, FALSE on fail.
BOOL checkDutSenseGround (int InstSlot)
{
	BOOL passFlag = TRUE;
	double  result, resultGS;
	int masterVISlot = OviSlotForCageSlot(InstSlot);
	Chicklet *Chick = NULL;
	int     ILBTMSlot    = instrumentSlotToLbSlot(InstSlot);
	int 	recvChan=1;
	char	recvChanChar[20];
	sprintf(recvChanChar,"%i",(recvChan+1));
	double voltageForce=2.0;
		
		
	Chick = new Chicklet(ILBTMSlot);

	ovi->BoardInit (masterVISlot);
	WaitmSec (4);

	Chick->WritePort(IO_BIT_0, IO_BIT_ENABLE); // Turn on LED light.
	Chick->WritePort(IO_BIT_1, IO_BIT_DISABLE); // Disable DGS_LIFT	 

	// setup the connections for OVI and DDP.
	// Set DPC relays
	ddp->PinRelay ("1", DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	ddp->PinRelay ("1", DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	 
	// Setup the OVI Channel2 to make the measurement that the DPC pmu is forcing.
	ovi->SetRelays (masterVISlot, 2, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	ovi->ConnectLocalGroundSense (masterVISlot, VI_RELAY_CLOSE);
	ovi->GateOn(masterVISlot, 2);
	WaitmSec(5);
	 
	// Setup the DDP(PMU) to force 2.0v. out to the CAL FORCE  
	ddp->PMUSetMeasureI(ALLPINS, DDP_I_RANGE_1MA, voltageForce, FALSE);
	WaitmSec(5);
	// make measurement using the OVI Channel 2
	result = ovi->MeasureVoltage (masterVISlot, 2);
	BOOL passSearch = tester->DLog(AUTONUM, "DGS, DPC PMU Force 2V measured by OVI ch2 before DGS shift", result, (voltageForce-1.0), (voltageForce+1.0), U_V,NULL, InstSlot,0);
	passFlag &= passSearch;

	// Force Current with OVI Channel 1, will cause the force voltage of the DDP PMU to shift.
	ovi->Connect(masterVISlot, 1, VI_LOCAL);
	// Activate DGS_LIFT, this will cause ANLG1F to be conncted to DGS_DUTLOAD on the chicklet.912-0292
	Chick->WritePort(IO_BIT_1, IO_BIT_ENABLE); // Enable DGS_LIFT
	tester->WaitmSec(5); // Bounce	
	ovi->SetVoltage (masterVISlot, 1, 0.50, 50e-3, -50e-3, OVI_RANGE_50MA); 
	ovi->GateOn(masterVISlot, 1);
	tester->WaitmSec(5); // settling time	

	// make measurement using the OVI Channel 2
	resultGS = ovi->MeasureVoltage (masterVISlot, 2);
	resultGS=  resultGS - result;
	passSearch =tester->DLog(AUTONUM, "DGS, Shift measured by OVI Ch2, Force 0.5v from OVI Ch1 to DGS ", resultGS, 0.23 , 0.43, U_V, NULL, InstSlot, 0);
	passFlag &= passSearch;
	
	ovi->GateOff (masterVISlot, 1);
	ovi->GateOff (masterVISlot, 2);
	Chick->WritePort(IO_BIT_1, IO_BIT_DISABLE); // Disable DGS_LIFT
	ovi->Disconnect(masterVISlot,  1);  
	ovi->Disconnect(masterVISlot,  2); 
	ovi->BoardInit (masterVISlot);
	ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
	ddp->ClearRelays();

	return passFlag;
}

// Returns TRUE on pass, FALSE on fail.
BOOL testDutRelaysPassed_BSearch (int InstSlot, bool * allsixteenFailed )
{
	BOOL passFlag = TRUE;
	char msg[256];
  
  // Measurement conditions
  double      DrvVih  = 3.0;
  double      IohIol  = 10e-3;
  double      CmpVref = 0.0;  
  int numFails=0;

  // Search parameters
  double LoSearch = 0.0;
  double HiSearch = 3.5;

  // Open the relay anyways (if any) that connects a super node to ground
  sba->WriteDutBusRegister(1,0x00);	// Open Super Node GND Relay
  ddp->PinRelay(ALLPINS, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
  ddp->ClearRelays();

  // Close the DCL relays on all channels
  ddp->PinRelay (ALLPINS, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
  ddp->PinRelay (ALLPINS, DDP_DUT_CONNECT, DDP_RELAY_CLOSE);

  // Set levels	
  ddp->SetRef (ALLPINS, DDP_VIH, DrvVih);
  ddp->SetRef (ALLPINS, DDP_VIL, 0.0);
  ddp->SetRef (ALLPINS, DDP_VOH, HiSearch);
  ddp->SetRef (ALLPINS, DDP_VOL, -0.2);
  ddp->SetRef (ALLPINS, DDP_IOH, IohIol);
  ddp->SetRef (ALLPINS, DDP_IOL, IohIol);
  ddp->SetRef (ALLPINS, DDP_VC, CmpVref);
    
  // Set the pin drivers to drive 1
  ddp->SetUserPinControl (ALLPINS, DDP_DATA_HIGH);
  ddp->SetUserPinControl (ALLPINS, DDP_DRIVER_ON);
    
  for (int recvChan=0; recvChan < 16; recvChan++)
    {
      ///int test_status = CCV_PASSED;
      char	recvChanChar[20];

      sprintf(recvChanChar,"%i",(recvChan+1));

      ////////////////////////////////////////////////////////
      // SubTitle("Relay Closed Test, other channels driving");
      ////////////////////////////////////////////////////////
	
      // This test looks for relays which are stuck open
      // (bad = stuck open)
      // There must be at least 2 closable relays out of 16.
      // (closable = good or stuck closed) to detect good relays.
      //
      // For PECHD, the loadboard has 2 sets of 16.
      // If there is only one good relay out of (each) 16,
      // it will appear to be stuck open,
      // along with the 15 which are truly stuck open.
	
      // Best case, 16 good relays:
      //   15 pins drive 3V into the recvChan's ILOAD with Vref at 0V
      //   Driver has 50 ohm source impedance
      //   Drop across drivers will be:
      //     (R = 50/15 = 3.33) * (iload = 10ma) = 33.33mV
      //   Good relays will measure (3.0 - 33mV) = 2.97V = pass
	
      // Worst case, 2 good relays:
      //   1 (or 2) pins drive 3V into the recvChan's ILOAD with Vref at 0V
      //   Driver has 50 ohm source impedance
      //   Drop across drivers will be:
      //      (R = 50/1 = 50) * (iload = 10ma) = 500mV
      //   or (R = 50/2 = 25) * (iload = 10ma) = 250mV
      //   Good relays will measure either (3.0 - 500mV) = 2.50V = pass
      //                                or (3.0 - 250mV) = 2.75V = pass
      //   Bad  relays will measure Vref                 = 0.0V  = fail
	
      //double closedExpectV   = 2.97;  // Best case good relay
      double closedLoLim     = 2.00;  // Worse case good relay (2.5) - tolerance (0.5)
      double closedHiLim     = 3.50;  // Best case good relay (2.97) + tolerance (~0.5)
	
      ////////////////////////////////////////////////////
      // Turn on one ILOAD at a time (also turns off the driver)
      ddp->SetRef (recvChanChar, DDP_VOH, HiSearch);	// comparator high level
      ddp->SetUserPinControl(recvChanChar, DDP_DRIVER_OFF);
      ddp->SetUserPinControl(recvChanChar, DDP_LOAD_ON);
      ddp->SetRef (recvChanChar, DDP_VIH, 0);
      tester->WaitmSec(50);
	
      sprintf(msg, "Ch %d VOH search IOH=%gmA Vref=%g DCL Closed 15 chans Driving VIH=%g",
	      (recvChan+1), 1000.0 * IohIol, CmpVref, DrvVih);
	
      double CmpVal = vohSearch(recvChan,InstSlot,  HiSearch, LoSearch);
      BOOL passSearch = tester->DLog(abs(AUTONUM), "", CmpVal, closedLoLim, closedHiLim, U_V, msg, InstSlot,(recvChan + 1) );
      passFlag &= passSearch;

      ////////////////////////////////////////////////////////
      // SubTitle("Open Relay (shorts) Test, DCL Open");
      ////////////////////////////////////////////////////////

      // This test looks for relays which are shorted (stuck closed)
      //
      // There must be at least 1 closable relay on the other 15 channels
      // (closable = good or stuck closed) to detect a shorted relay.
      //
      // If exactly one relay is stuck closed, and all other channels
      // are stuck open, this test will give a false pass.
      // Hovever the Closed relay test (above) will fail.

      // Best case, the other 15 relays are closed.
      //   15 pins drive 3V into the recvChan's ILOAD with Vref at 0V
      //   Driver has 50 ohm source impedance
      //   Drop across drivers will be:
      //     (R = 50/15 = 3.33) * (iload = 10ma) = 33.33mV
      // If this one is stuck closed:
      //   shorted relay will measure (3.0 - 33mV) = 2.97V = fail
      // If this one is not stuck closed:
      //   good    relay will measure Vref         = 0.0V  = pass

      // Worst case, 1 (out of 15) of the other relays is closed,
      //   1 pin drives 3V into the recvChan's ILOAD with Vref at 0V
      //   Driver has 50 ohm source impedance
      //   Drop across drivers will be:
      //     (R = 50/1 = 50) * (iload = 10ma) = 500mV
      // If this one is stuck closed:
      //   shorted relay will measure (3.0 - 500mV) = 2.5V = fail
      // If this one is not stuck closed:
      //   good    relay will measure Vref          = 0.0V = pass

      // False pass, None (out of 15) of the other relays are closed,
      // no matter if this relay is stuck or not stuck
      //   this    relay will measure Vref          = 0.0V = pass

      double openExpectV = 0.0;
      double tolerance = 0.5;     // plus or minus 0.5; more if uncalibrated?
      double openLoLim = openExpectV - tolerance;
      double openHiLim = openExpectV + tolerance;

      ////////////////////////////////////////////////////
      // Open the DCL relay on this channel, ioh=10ma to Vref=0
      ///fx1->SetLevels  (thisPgid, MSD_VOH, HiSearch);
	///fx1->SetPinRelay(thisPgid, FX1_PE, OPEN, -1);
		
	ddp->SetRef (recvChanChar, DDP_VOH, HiSearch);	// comparator high level
	ddp->OnePinRelay (ALLPINS, (16 - recvChan), DDP_DUT_CONNECT, DDP_RELAY_OPEN);
	tester->WaitmSec(5);

	sprintf(msg, "Ch %d VOH search IOH=%gmA Vref=%g DCL Open",
		(recvChan+1), 1000.0 * IohIol, CmpVref);

	CmpVal = vohSearch(recvChan, InstSlot,  HiSearch, LoSearch);
	passSearch = tester->DLog(AUTONUM, "", CmpVal, openLoLim, openHiLim, U_V, msg, InstSlot, (recvChan + 1));
	passFlag &= passSearch;

	////////////////////////////////////////////////////
	// Restore pin and relay state for testing the other channels
		
	  ddp->OnePinRelay (ALLPINS, (16 - recvChan), DDP_DUT_CONNECT, DDP_RELAY_CLOSE);
	  ddp->SetRef (recvChanChar, DDP_VIH, DrvVih);
	  ddp->SetUserPinControl (recvChanChar, DDP_DRIVER_ON);
	  ddp->SetUserPinControl (recvChanChar, DDP_DATA_HIGH);
	  ddp->SetUserPinControl(recvChanChar, DDP_LOAD_OFF);
 
	  if (!passSearch )
	  {
		numFails++;
	  }

	  // delay is in next loop or after loop end
    } // end pin loop

  ////////////////////////////////////////////////////////
  // Re-open the relays which were closed at the start of the test

  ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
  ddp->ClearRelays();
  if (numFails>=15) *allsixteenFailed = true;
  tester->WaitmSec(5);

  return (passFlag);
}

// Returns TRUE on pass, FALSE on fail.
BOOL testDutRelayResistance (int slot, double DutPathOhms_WhenClosed_Max, bool * allsixteenFailed)
{
	char strgCHAN[128];
	double measured_volts,ohms_dut,measured_Amps;
	const double forceIWhenClosed = 30e-3;
	int numFails=0;
    BOOL test_status = TRUE;

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Determine DUT relay to DUT gnd Resistance for each channel on pincard X
	sba->WriteDutBusRegister(1,0x02);	// Close Super Node GND Relay
	ddp->ClearRelays();
	ddp->PinRelay(ALLPINS, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);

    tester->DLogTestMessage(0, "Using PMU with PMU main relay closed and SuperNode relay Grounded to test DUT relays:");
	for (int channel=0; channel< 16; channel++)
	{
        test_status = CCV_PASSED;
		ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DUT_CONNECT, DDP_RELAY_CLOSE);
		ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		tester->WaitmSec(10);

		Fimvpmu (DDP_I_RANGE_40MA, forceIWhenClosed, &measured_volts);
		ohms_dut = measured_volts/forceIWhenClosed;
		sprintf (strgCHAN, "Dut Relay closed");
		test_status &= tester->DLog (abs(AUTONUM) * 27, strgCHAN,
			ohms_dut, 0.0, DutPathOhms_WhenClosed_Max, U_Ohms, NULL, slot, (channel + 1));

		ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DUT_CONNECT, DDP_RELAY_OPEN);
		tester->WaitmSec(10);

		Fvmipmu (DDP_I_RANGE_10UA, 5.0, &measured_Amps);
		sprintf (strgCHAN, "Dut Relay open");
		test_status &= tester->DLog (AUTONUM, strgCHAN,
			measured_Amps, -5e-6, 5e-6, U_A, NULL, slot, (channel + 1));

        if (test_status == FALSE)
        {
			numFails++;
        }
	}

	ddp->ClearRelays();
	sba->WriteDutBusRegister(1,0x00);	// Open Supernode Relay
	if (numFails>=15) *allsixteenFailed = true;

	return (numFails == 0);
} // end test dut relays

//////////////////////////////////////////////////////////////////////////////////////
//DPCDutConnectTest
//
//This function was moved from DPCChecker.  UilbDpcHvdpDsq calls this function
// if the instrument being tested is a DPC with no HVDP companion, to add coverage to
// the DUT IO test.  Unlike the UilbDpcHvdpDsq function above,
// this Dut IO test does not use a companion HVDP.  Instead, it uses its PMU and the
// an OVI to test the DUT connections.
// Returns TRUE on pass, FALSE on fail.
int DPCDutConnectTest(int slot, int masterViSlot)
{

  BOOL			passFlag = TRUE;

	char msgOut[1024];
	// Load the format_pattern_test micro-code
	const char *patPath = tester->GetFilePath(DUT_PATTERN_NAME);
	ddp->PatternLoad(patPath);
	ddp->PatternCurrent(patPath);

	// Init the dynamic digital system
	dd_init();
    const double MAX_RELAY_OHMS_FIELD = 10;
    double closedMaxOhms = MAX_RELAY_OHMS_FIELD;
	bool dutConnectLoadBoardValid = DcvLoadboardInterface::IsInstrumentCompatible(slot);
	if ( !dutConnectLoadBoardValid) {
		tester->DLogTestMessage(1, "  Skipping Dpc DUT IO Test");
	}
	else
	{
	bool allsixteenFailed = false;
		//No need to check for ChickletCompatibility since calling code did this check
		LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
		
		// always perform this test. All this test needs is a loadBoard or chicklet with shorted pins.
		//the binary search of the VOH. (without connecting to ground) 
		passFlag &= testDutRelaysPassed_BSearch(slot, &allsixteenFailed);

		if (lbType== LB_DPC_AC_CAL) //  "974-0219", "DPC AC Cal Loadboard"          );
			{
				passFlag &= testDutRelayResistance(slot,closedMaxOhms, &allsixteenFailed);
			}

		bool isUilb = DcvLoadboardInterface::IsChickletStyle();
		if (isUilb){
			// Test the DGS on the DDP/PECFX/PECFX2 chicklet (956-0292)
			// the jumper chicklet (956-1002) does not have DGS
			passFlag &= checkDutSenseGround(slot);
		}

		if (allsixteenFailed)
		{
			SYS_TYPE sysType = tester->GetSysType();
			if (sysType == SYS_POKY)
			{
				sprintf (msgOut, "  Check if Paddle test card is present behind slot %d and powered.", slot);
				tester->DLogTestMessage(1, msgOut);
			}
			else if (lbType == LB_DPC_AC_CAL)
			{
				sprintf (msgOut, "Check that switch for slot %d on AC cal load board (974-0219) is on.", slot);
				tester->DLogTestMessage(1, msgOut);
			}
		}
	}

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	// clean up
	ddp->PinRelayState(ALLPINS, DDP_IDLE);
	ddp->PinRelay(ALLPINS, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
	sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT Load BOARD

	ddp->ForceIdle();
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();
	ddp->PatternUnLoad(patPath);

	return passFlag ? Pass_result: Fail_result;

} // DPCDutConnectTest
