#include "StdAfx.h"         // DPCChecker #includes

#include "DcvMeter.h"
#include "DcvPmu.h"

///////////////////////////////////////////////////////////////////////////////////////////////////
// DPCRelaytest Test
// This functions tests relays K14A, K28A, K7A, and K21A in sheet 28 of the DPC schecmatic(912-0193).
// This function does not test the Dut relays because to test those it requires a loadBoard. 
// The Dut relays are tested in the DUT IO test.

void shutDownDcvPmuDpc (int InstSlot);

CCV_STATE DPCRelaytest (int InstSlot, int dlogNumber)
{
    BOOL        testPassed  = TRUE;

	int ab=0;
	double OhmsReading;
	double Reading[8];
	char wchar1[128];
	char comment[64];
	int wint1=0;
	const double MAX_RELAY_OHMS_FACTORY = 5,
		MAX_RELAY_OHMS_FIELD = 10;
	double closedMaxOhms = MAX_RELAY_OHMS_FIELD;
	const char pattern_file[] = "UILB_dut_pattern.do"; 

	//int masterViSlot = OviSlotForCageSlot(InstSlot); 	

	tester->DLogTestTitle("dpc_ck: Relay Test");

	// Setup local variables for the DcvPmu
	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	int PMU_CHAN1 = int(pmu_info->first_channel_num);
	int PMU_CHAN2 = int(PMU_CHAN1+1);

	const int ABM[2][2] =
		{	{DDP_ABUS1_CONNECT, PMU_CHAN1},
			{DDP_ABUS3_CONNECT, PMU_CHAN2}
		};

	// SLM 93833 Initialize DDP before using
	ddp->Init();
	ddp->UnMap();
	ddp->EnableSite(1);
	const char *patPath = tester->GetFilePath(pattern_file);
	ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
	UilbSetupDpc (InstSlot); 
	ddp->Reset();

	// Load the format_pattern_test micro-code
	patPath = tester->GetFilePath(DUT_PATTERN_NAME);
	ddp->PatternLoad (patPath);
	ddp->PatternCurrent(patPath);

	// Init the dynamic digital system
	dd_init();

	closedMaxOhms = (tester->GetModeVarBool (FACTORY_TEST_MODE)) ? MAX_RELAY_OHMS_FACTORY:MAX_RELAY_OHMS_FIELD;

	// Test Analog 1 and 3 Relays /////////////////////////////////////////////////////////////////////////////////
	shutDownDcvPmuDpc(InstSlot);// Shut every one down to begin with 
	//tester->DLogTestMessage(0, "Using OVI/PMU with PMU main relay closed:");
	sprintf(comment,"Using OVI/PMU with PMU main relay closed");
	for (ab = 0; ab <=1; ab++)	// analog 1 and 3
	{		
		wint1 = (ab==0) ? 1:3; // analog 1 or 3

		// Test Analog Relay ab ///////////////////////////////////////////////////////////////////////////////
		ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		// Closed	
		ddp->OnePinRelay (OUTPUTS, 1, (DDP_PIN_RELAY) ABM[ab][0], DDP_RELAY_CLOSE); // skip it for expect open
		//ovi->ConnectAnalogBus(masterViSlot, ABM[ab][1], VI_RELAY_CLOSE, VI_RELAY_FORCE); // Connects channel x to analog bus x   
		g_pmu->close_relay_analog_bus_hi(InstSlot, ABM[ab][1], wint1);// force
		g_pmu->close_relay_analog_bus_hi(InstSlot, ABM[ab][1], wint1+1);// sense
		WaitmSec(3); // Bounce
		// Measure
		//ovi->SetVoltage (masterViSlot, ABM[ab][1], 0.0, 50e-3, -50e-3, OVI_RANGE_50MA); 
		g_pmu->force(InstSlot, ABM[ab][1], 0.0, 16.0, 50e-3, 50e-3, DcvPmu::ForceVoltage);
		ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_40MA, 30e-3, FALSE);
		//ovi->GateOn(masterViSlot,ABM[ab][1]);
		g_pmu->gate_on(InstSlot, ABM[ab][1]);
		WaitmSec(100); // Settle
		ddp->PMUMeasure(PMUPIN, Reading, FALSE); 
		g_pmu->gate_off(InstSlot, ABM[ab][1]);
		WaitmSec(5); // Settle	
			
		OhmsReading = Reading[0]/30e-3;		
		sprintf (wchar1, "Analog %i Bus Relay closed", wint1);
		testPassed &= tester->DLog(AUTONUM, wchar1, OhmsReading, 0.0, closedMaxOhms, U_Ohms, comment, InstSlot, 0);

		// Open
		ddp->OnePinRelay (OUTPUTS, 1, (DDP_PIN_RELAY) ABM[ab][0], DDP_RELAY_OPEN); 
		//ovi->ConnectAnalogBus(masterViSlot, ABM[ab][1], VI_RELAY_CLOSE, VI_RELAY_FORCE); 
		g_pmu->close_relay_analog_bus_hi(InstSlot, ABM[ab][1], wint1 );// force
		g_pmu->close_relay_analog_bus_hi(InstSlot, ABM[ab][1], wint1+1);// sense
		WaitmSec(3); // Bounce
		//ovi->SetVoltage (masterViSlot, ABM[ab][1], 0.0, 50e-3, -50e-3, OVI_RANGE_50MA); 
		g_pmu->force(InstSlot, ABM[ab][1], 0.0, 16.0, 50e-3, 50e-3, DcvPmu::ForceVoltage);
		//ovi->GateOn(masterViSlot,ABM[ab][1]); 
		g_pmu->gate_on(InstSlot, ABM[ab][1]);
		ddp->PMUSetMeasureI(ALLPINS, DDP_I_RANGE_10UA, 5.0, FALSE);
		WaitmSec(100); // Settle
		ddp->PMUMeasure(PMUPIN, Reading, FALSE); 
		g_pmu->gate_off(InstSlot, ABM[ab][1]);
		WaitmSec(5); // Settle

		sprintf (wchar1, "Analog %i Bus Relay open", wint1);
		testPassed &= tester->DLog(AUTONUM, wchar1, Reading[0], -5e-6, 5e-6, U_A, NULL, InstSlot, 0);

		// Shutdown
		ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0, FALSE);
		//ovi->SetVoltage (masterViSlot,ABM[ab][1], 0.0, 30e-6,-30e-6, OVI_RANGE_50UA );
		g_pmu->force(InstSlot, ABM[ab][1], 0.0, 16.0, 30e-6, 50e-6, DcvPmu::ForceVoltage);
		//ovi->GateOff(masterViSlot,ABM[ab][1]);
		g_pmu->gate_off(InstSlot, ABM[ab][1]);
		WaitmSec(3); // Settle
		// Disconnect
		ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (OUTPUTS, 1, (DDP_PIN_RELAY) ABM[ab][0], DDP_RELAY_OPEN);
		//ovi->ConnectAnalogBus(masterViSlot, ABM[ab][1], VI_RELAY_OPEN, VI_RELAY_FORCE); // Disconnects channel 1 to analog bus x   
		g_pmu->open_relay_analog_bus_hi(InstSlot, ABM[ab][1], wint1);// force
		g_pmu->open_relay_analog_bus_hi(InstSlot, ABM[ab][1], wint1+1);// sense
		WaitmSec(3); // Bounce
	}
	shutDownDcvPmuDpc(InstSlot); 

	// Testing  Cal force LOW Relay //////////////////////////////////////////////////////////////////////////////////////	
	// Connect OVI Channel 1 to Analog 1; 
	// Connect SBA Analog 1 to Cal force Lo; Connect DDP cal force low to bus which will ground it
	//	sba->SetBusRelays(g_sbaSlot, ~ (SBA_K3| SBA_K8) ); // Connects Cal force Low back to analog 1 on the SBA
	sba->ConnectAnalogToCal(g_sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);
	//ovi->ConnectAnalogBus(masterViSlot, 1, VI_RELAY_CLOSE, VI_RELAY_FORCE); // Connects channel 1 to analog bus 1   
	g_pmu->close_relay_analog_bus_hi(InstSlot, PMU_CHAN1, 1);// force
	g_pmu->close_relay_analog_bus_hi(InstSlot, PMU_CHAN1, 2);// sense
	WaitmSec(5); // Settle
	// Closed
	//ovi->SetCurrent (masterViSlot, 1, 30e-3, 16, -16, VI_RANGE_50MA);	
	g_pmu->force(InstSlot, PMU_CHAN1, 16.0, 16.0, 30e-3, 50e-3, DcvPmu::ForceCurrent);
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_CLOSE);
	WaitmSec(3); // Bounce
	g_pmu->set_measure_mode_voltage(InstSlot, PMU_CHAN1, 16.0);
	//ovi->GateOn(masterViSlot,1);
	g_pmu->gate_on(InstSlot, PMU_CHAN1);
	WaitmSec(100); // Settle		
	//Reading[0] = ovi->MeasureVoltage(masterViSlot,1);
	g_pmu->measure(InstSlot, PMU_CHAN1, &Reading[0]);
	OhmsReading = Reading[0]/ 30e-3;		
	//ovi->GateOff(masterViSlot,1);
	g_pmu->gate_off(InstSlot, PMU_CHAN1);
	WaitmSec(5); // Settle
	sprintf(comment,"Using OVI only");
	sprintf (wchar1, "Cal Force Low Relay closed");
	testPassed &= tester->DLog(AUTONUM, wchar1, OhmsReading, 0.0, closedMaxOhms, U_Ohms, comment, InstSlot, 0);	

	// Open
	//ovi->SetVoltage (masterViSlot, 1, 5.0, 50e-6, -50e-6, OVI_RANGE_50UA, OVI_RANGE_AUTO);
	g_pmu->force(InstSlot, PMU_CHAN1, 5.0, 16.0, 50e-6, 50e-6, DcvPmu::ForceVoltage);
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);
	WaitmSec(3); // Bounce
	g_pmu->set_measure_mode_current(InstSlot, PMU_CHAN1, 50e-6);
	//ovi->GateOn(masterViSlot,1);
	g_pmu->gate_on(InstSlot, PMU_CHAN1);
	WaitmSec(100); // Settle
	//Reading[0] = fabs(ovi->MeasureAverageCurrent(masterViSlot,1,1000));  // fabs is because this particular net seems to be noisy, averaging didn't help 
	g_pmu->measure(InstSlot, PMU_CHAN1, &Reading[0]);
	Reading[0] = fabs(Reading[0]);
	//ovi->GateOff(masterViSlot,1);
	g_pmu->gate_off(InstSlot, PMU_CHAN1);
	WaitmSec(5); // Settle
	sprintf (wchar1, "Cal Force Low Relay open");
	testPassed &= tester->DLog(AUTONUM, wchar1, Reading[0], -5e-6, 5e-6, U_A, comment, InstSlot, 0);

	// Clean up relays		
	shutDownDcvPmuDpc(InstSlot); 
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_LO_CONNECT, DDP_RELAY_OPEN);	
	//ovi->ConnectAnalogBus(masterViSlot, 1, VI_RELAY_OPEN, VI_RELAY_FORCE); 
	g_pmu->open_relay_analog_bus_hi(InstSlot, PMU_CHAN1, 1);// force
	g_pmu->open_relay_analog_bus_hi(InstSlot, PMU_CHAN1, 2);// sense
	sba->DisconnectAnalogToCal(g_sbaSlot, ABUS_LINE_1, CAL_FORCE_LOW);
	//sba->SetBusRelays(g_sbaSlot, 0xFFFF); // Opens all of the relays

	// Testing Cal Force HI Relay //////////////////////////////////////////////////////////////////////////////////////	
	ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	//ovi->SetRelays (masterViSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(InstSlot, PMU_CHAN1);
	//ovi->SetVoltage (masterViSlot, 1, 0.0, 50 * 1e-3, -50 * 1e-3, OVI_RANGE_50MA);
	g_pmu->force(InstSlot, PMU_CHAN1, 0.0, 16.0, 50*1e-3, 50*1e-3, DcvPmu::ForceVoltage);
	tester->DLogTestMessage(0, "Using OVI/PMU with PMU Main Relay closed:");
	// Closed
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_40MA, 30e-3, FALSE);	
	WaitmSec(5); // Bounce & Settle
	//ovi->GateOn(masterViSlot,1); 
	g_pmu->gate_on(InstSlot, PMU_CHAN1);
	WaitmSec(100); // Settle
	ddp->PMUMeasure(PMUPIN, Reading, FALSE); 	
	OhmsReading = Reading[0]/30e-3;		
	//ovi->GateOff(masterViSlot,1);
	g_pmu->gate_off(InstSlot, PMU_CHAN1);
	WaitmSec(5); // Settle
	sprintf (wchar1, "Cal Force Hi Relay closed");
	testPassed &= tester->DLog(AUTONUM, wchar1, OhmsReading, 0.0, closedMaxOhms, U_Ohms, comment, InstSlot, 0);	

	// Open
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);
	ddp->PMUSetMeasureI(ALLPINS, DDP_I_RANGE_10UA, 5.0, FALSE);
	WaitmSec(5); // Bounce & Settle
	//ovi->GateOn(masterViSlot,1); 
	g_pmu->gate_on(InstSlot, PMU_CHAN1);
	WaitmSec(100); // Settle
	ddp->PMUMeasure(PMUPIN, Reading, FALSE); 		
	//ovi->GateOff(masterViSlot,1);
	g_pmu->gate_off(InstSlot, PMU_CHAN1);
	WaitmSec(5); // Settle
	sprintf (wchar1, "Cal Force Hi Relay open");
	testPassed &= tester->DLog(AUTONUM, wchar1, Reading[0], -5e-6, 5e-6, U_A, comment, InstSlot, 0);

	// Clean up Relays	
	shutDownDcvPmuDpc(InstSlot); 
	ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);	
	//ovi->SetRelays (masterViSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(InstSlot, PMU_CHAN1);

	// Testing PMU main relay //////////////////////////////////////////////////////////////////////////////////////	
	// Connect OVI Channel 1 to Analog 1; Connect SBA Analog 1 to Cal force HI; Connect DDP PMU to CAL HI bus  
	
	//tester->DLogTestMessage(0, "Using OVI/PMU with Cal Force Hi relay closed:");
	sprintf (comment, "Using OVI/PMU with Cal Force Hi relay closed");
	ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	//ovi->SetRelays (masterViSlot, 1, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
	g_pmu->close_relay_cal_bus(InstSlot, PMU_CHAN1);
	//ovi->SetVoltage (masterViSlot, 1, 0.0, 50 * 1e-3, -50 * 1e-3, OVI_RANGE_50MA); 
	g_pmu->force(InstSlot, PMU_CHAN1, 0.0, 16.0, 50*1e-3, 50*1e-3, DcvPmu::ForceVoltage);
	// Closed
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_40MA, 30e-3, FALSE);	
	WaitmSec(5); // Bounce & Settle
	//ovi->GateOn(masterViSlot,1); 
	g_pmu->gate_on(InstSlot, PMU_CHAN1);
	WaitmSec(100); // Settle
	ddp->PMUMeasure(PMUPIN, Reading, FALSE); 	
	OhmsReading = Reading[0]/30e-3;		
	//ovi->GateOff(masterViSlot,1);
	g_pmu->gate_off(InstSlot, PMU_CHAN1);
	WaitmSec(5); // Settle
	sprintf (wchar1, "PMU Main Relay closed");
	testPassed &= tester->DLog(AUTONUM, wchar1, OhmsReading, 0.0, closedMaxOhms, U_Ohms, comment, InstSlot, 0);	

	// Open
	ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
	ddp->PMUSetMeasureI(ALLPINS, DDP_I_RANGE_10UA, 5.0, FALSE);
	WaitmSec(5); // Bounce & Settle
	//ovi->GateOn(masterViSlot,1); 
	g_pmu->gate_on(InstSlot, PMU_CHAN1);
	WaitmSec(100); // Settle
	ddp->PMUMeasure(PMUPIN, Reading, FALSE); 		
	//ovi->GateOff(masterViSlot,1);
	g_pmu->gate_off(InstSlot, PMU_CHAN1);
	WaitmSec(5); // Settle
	sprintf (wchar1, "PMU Main Relay open");
	testPassed &= tester->DLog(AUTONUM, wchar1, Reading[0], -5e-6, 5e-6, U_A, comment, InstSlot, 0);

	// Clean up Relays	
	shutDownDcvPmuDpc(InstSlot); 
	ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
	ddp->OnePinRelay (OUTPUTS, 1, DDP_CAL_BUS_HI_CONNECT, DDP_RELAY_OPEN);	
	//ovi->SetRelays (masterViSlot, 1, OVI_RELAY_OPEN, OVI_RELAY_CALIBRATION);
	g_pmu->open_relay_cal_bus(InstSlot, PMU_CHAN1);
	bool allsixteenFailed = false;
	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();

	if (allsixteenFailed)
	{
		SYS_TYPE sysType = tester->GetSysType();
		if (sysType == SYS_POKY)
		{
			tester->DLogTestMessage(1, "  Check if Paddle test card is present behind slot %d and powered.", InstSlot); 	
		}
		else if (lbType == LB_DPC_AC_CAL)
		{
			tester->DLogTestMessage(1, "  Check that switch for slot %d on AC cal load board (974-0219) is on.", InstSlot); 	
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
	
	patPath = tester->GetFilePath(DUT_PATTERN_NAME);
	ddp->PatternUnLoad (patPath);

	return testPassed ? CCV_PASSED : CCV_FAILED;

} // DPCRelaytest

void shutDownDcvPmuDpc (int InstSlot)
{
	// Setup local variables for the DcvPmu
	const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
	UINT PMU_CHAN1 = pmu_info->first_channel_num;
	UINT PMU_CHAN2 = PMU_CHAN1+1;

	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0, FALSE);
	//ovi->SetVoltage (masterViSlot, 1, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); ovi->GateOff(masterViSlot,1);
	g_pmu->force(InstSlot, PMU_CHAN1, 0.0, 16.0, 30*1e-6, 50*1e-6, DcvPmu::ForceVoltage);
	//ovi->SetVoltage (masterViSlot, 2, 0.0, 30*1e-6, -30*1e-6, OVI_RANGE_50UA ); ovi->GateOff(masterViSlot,2);
	g_pmu->force(InstSlot, PMU_CHAN2, 0.0, 16.0, 30*1e-6, 50*1e-6, DcvPmu::ForceVoltage);
	WaitmSec(3);
}

