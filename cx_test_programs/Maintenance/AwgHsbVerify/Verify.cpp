
// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

//*****************************************************
//   12 May 2011 Armen Kharachtryan
//   Restored resolution parameter to all DVM setups.
//   Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
//   Fixed "missing delay before DVM measurement" bug using 10mS as default 
//*
//*  DT - 4/24/07                                      
//*                                                   
//*  Modified to work with an RF generator attached   
//*  to the SYS and USER coaxial connections.         
//*                                                   
//*****************************************************

#include "TestExecApi.h"
#include "DcvPmu.h"
#include "DcvMeter.h"
#include "AwgHsbVerify.h"
#include <UTLDriverManager.h>
#include <Unison.h>

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TEST_DEVELOPMENT_MODE  "TestDevelopmentMode"
#define LOG_RELAY_STATES  "LogRelayStates"
#define WRITE_CAL_FACTOR_TEXT_FILE  "WriteCalFactorTxtFile"

static void ConnectCoaxToCalBus (UINT slot, UINT pin, AWGHSB_CONN_TYPE connect);
static void ConnectSoftCoaxToCalBus (UINT slot, UINT pin, AWGHSB_CONN_TYPE connect); // SPR 169084 - need to remove residual charge on abus if Xseries tester
static bool IsDMDx;

const double SingleEndedRangeSettings[12] =
{
	2.5,
	2.0,
	1.4,
	1.2,
	1.0,
	0.8,
	0.625,
	0.5,
	0.4,
	0.3,
	0.24,
	0.15625
};
int numRangeSettings = 12;

const double DifferentialRangeSettings[12] =
{
	5.0,
	4.0,
	2.8,
	2.4,
	2.0,
	1.6,
	1.3,
	1.0,
	0.8,
	0.6,
	0.48,
	0.3125
};

const double OffsetSettings[7] =
{
	2.5,
	2.0,
	// SPR 139160, 11/14/11, Chuck Brooks, 
	// Testing at 1.4 open (0.7 Terminated) marginally fails the offset test of an SGS source as its modulation input clamps the SWG output.
	// This change tests at  1.2 instead of 1.4 Volts
	// 1.4,
	// SPR 169084, lowered to +/-0.625 V in order to keep voltage low so we don't trip generator protection circuit in SGU 100A
//	1.2,
	0.625,
	0.0,
	-0.625,
//	-1.4,
	-2.0,
	-2.5
};
int numOffsetSettings = 7;

// Need to control the test ID because there are tests that gets skipped depending on the HW.
int GlobalCounter_ID = 100;

extern "C" TESTAPP_API CCV_STATE Verify() 
{   
	//Test Program Start 
    // Start writing your test program here.

	// Note that there is no method for clearing any pre-existing connections to ABUS 1 and 3.
	// Should the cal be run with some other instrument corrupting these lines, coax connection cal failures may result. cjb 2/6/06

	int calChannelIndex;
	int calFilterIndex;
	int calOutputConnectionIndex;
	bool testPassed = true;
	StiAwgHsbBoard *board;
	StiAwgHsbCalibration *cal;
	UINT pin;
	AWGHSB_FILTER filter;
	AWGHSB_CONN_TYPE connectLast = AWGHSB_CONN_NONE;
	AWGHSB_CONN_TYPE connect = AWGHSB_CONN_NONE;
	char DlogText[256];
	CStdioFile file;

	UINT slot = GetSlotNumber();
	if ( !g_initialized) {
		return CCV_NOT_RUN;
	}

	//-----------------------------------------------------------------------------------------------
	// Turn Modulation ON for SGU generators only to get 50 Ohm load
	//-----------------------------------------------------------------------------------------------
	UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON);

	IsDMDx = (SYS.GetTestHeadType() == "DMDx");

	board = awghsb->GetBoard(slot);

	cal = board->GetCalibration();

	cal->SetCalFilterArraysForBoardType(AwgHsbIsSwgHsb(slot) ? true : false); //2/18/08 Chuck Brooks SPR 118851 add support for SWG.

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 1.0E-004);
	WaitWithSlotWrite(10000, slot);

	//sba->ConnectDVMVoltage(slot);
	g_dcv_meter->ConnectDVMVoltage(slot); // using relay Connect of force Hi and Low


	// Perform verification
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		GlobalCounter_ID = 100; // reset the global test ID counter
		AwgHsbBoardInit(slot, FALSE, FALSE);
		WaitWithSlotWrite(100000, slot);
		pin = cal->GetCalChannelEnum(calChannelIndex);
		tester->DLogTestTitle("AWGHSB Verify External Load Resistance");  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/1/07
		sprintf(DlogText, "ExternalLoadResistance");
		testPassed &= CharacterizeLoadResistancesOfCoaxOutputs(slot, pin, cal, DlogText);

		tester->DLogTestTitle("AWGHSB Verify Waveform");  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/1/07
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			GlobalCounter_ID+=100;
			filter = (AWGHSB_FILTER)cal->GetCalFilterEnum(calFilterIndex);
			for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
			{
				GlobalCounter_ID+=100;
				connectLast = connect;
				connect = (AWGHSB_CONN_TYPE)cal->GetCalConnectionModeEnum(calOutputConnectionIndex);
				if(connectLast != connect) 
				{
					if((connectLast == AWGHSB_CONN_COAX_SYS) || (connectLast == AWGHSB_CONN_COAX_USER))
					{
						// Disconnect SYS coax or USER coax from DVM
						AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
					}
				}
				// Conditionally call the verify functions
				// Waveform Output Accuracy at 0.0 Volts DC Operating Point
				sprintf(DlogText, "WfmAccuracyAt0Offset, %s, Filter: %s ", 
						cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex], 
						cal->m_calFilterEnumDescriptors[calFilterIndex]);
				testPassed &= VerifyWaveformAt0Offset(slot, pin, cal, DlogText, filter, connect, connectLast);

				if((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_COAX_SYS) && (connect != AWGHSB_CONN_COAX_USER))
				{
					// Non-Waveform (DC Mode) Output Accuracy
					sprintf(DlogText, "DcModeAccuracy      , %s,               ,", 
							cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex]);
					testPassed &= VerifyDcMode(slot, pin, DlogText, filter, connect, connectLast);
				}
				else { // increment the test ID sinse the VerifyDcMode was not executed.
				  for(int rgIdx = 0;  rgIdx< numRangeSettings; rgIdx++) {
				    // there is 2 datalog in VerifyDcMode
				    GlobalCounter_ID+=100 ;
				    GlobalCounter_ID+=100 ;
				  }

				}

				if((connect != AWGHSB_CONN_CAL_DIFF) && (filter == AWGHSB_FILTER_50MHZ))
				{
					// Operating Point Accuracy with 0.0 Volt Waveform
					sprintf(DlogText, "OffsetAccuracyAt0Wfm, %s, Filter: %s ", 
							cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex], 
							cal->m_calFilterEnumDescriptors[calFilterIndex]);
					testPassed &= VerifyOffsetAt0Wfm(slot, pin, cal, DlogText, filter, connect, connectLast);
  				    // Combined Waveform and Operating Point Accuracy
					sprintf(DlogText, "OffsetAndWfmAccuracy, %s, Filter: %s ", 
							cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex], 
							cal->m_calFilterEnumDescriptors[calFilterIndex]);
					testPassed &= VerifyOffsetAndWfm(slot, pin, cal, DlogText, filter, connect, connectLast);
				} 
				else{ // increment test id to accomodate for the skipped tests.
				  for(int rngIdx = 0;  rngIdx< numRangeSettings; rngIdx++) {
				    GlobalCounter_ID+=(100*numOffsetSettings) ;
				    for(int offIdx = 0; offIdx < numOffsetSettings; offIdx++)
				      GlobalCounter_ID+=100 ;
				  }
				}
			}
		}
	}
	g_passFlag &= testPassed;
	awghsb->Disconnect(slot,AWGHSB_CHAN_DUAL);
	//sba->DisconnectDVM();
	g_dcv_meter->DisconnectDVM(slot);

	//-----------------------------------------------------------------------------------------------
	// Turn Modulation OFF for SGU generators only
	//-----------------------------------------------------------------------------------------------
	UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_SWG_DCV_MODULATION_OFF);

	AwgHsbBoardInit(slot, FALSE, FALSE);
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

bool CharacterizeLoadResistancesOfCoaxOutputs(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText)
{
	double stimulusCurrent = 0.001;
	double measuredVoltage, measuredVoltage2;
	double loadResistance;
	double upperLoadResistanceLimit = 75.0;
	double lowerLoadResistanceLimit = 25.0;
	UINT pmuPin;
	bool localTestPassedSystemCoax = true;
	bool localTestPassedUserCoax = true;
	char errText[256];
	double vClamp = 5.85; // The Thctl clamps at 5.85v. This should work on both Ovi and Thctl.

	pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;
	g_pmu->gate_off(slot, pmuPin);
	g_pmu->disconnect_channel(slot, pmuPin);

	// Measure the load connected to the system coax output
	if (awghsb->GetBoard(slot)->IsRFGenIQLimit1V())
	{
		ConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS); // SPR 169084 - need to remove residual charge on abus if Xseries tester
	}
	else
	{
		AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS);
	}
	awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
	WaitWithSlotWrite(20000, slot);
    ////////////////////////////////
    // Need a dummy g_pmu force and measure 
    // because the ConnectSoftCoaxToCalBus causes ch2 to fail on the first measurement
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, ((-1.0) * stimulusCurrent), 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 

	WaitWithSlotWrite(20000, slot);
	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage2);
	//printf("CharacterizeLoadResistancesOfCoaxOutputs sys coax 1st measuredVoltage2 = %f\n", measuredVoltage2);
	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
    ////////////////////////////////
	g_pmu->force(slot, pmuPin, vClamp, vClamp, stimulusCurrent, 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 

	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage);
	//printf("CharacterizeLoadResistancesOfCoaxOutputs sys coax measuredVoltage = %f\n", measuredVoltage);
	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);

	g_pmu->open_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, ((-1.0) * stimulusCurrent), 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 

	WaitWithSlotWrite(20000, slot);
	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage2);
	//printf("CharacterizeLoadResistancesOfCoaxOutputs sys coax measuredVoltage2 = %f\n", measuredVoltage2);
	measuredVoltage-=measuredVoltage2;

	g_pmu->open_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, 0.0, 5.0e-6, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 

	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
	measuredVoltage = measuredVoltage / 2.0;
	loadResistance = measuredVoltage / stimulusCurrent;  // Calculate resistance here for convenience during debug
	loadResistance = loadResistance - 1.0; // Correct for nominal measurement error
	if (tester->IsEmulating())
	{
//		loadResistance = 10000000.0;
		loadResistance = 50.0;
//		loadResistance = 24.0;
	}
	if(loadResistance > upperLoadResistanceLimit)	// upperLoadResistanceLimit + 1.0 Ohms is returned for any value over upperLoadResistanceLimit Ohms.
	{
		sprintf(errText, "          %s SystemCoax measures %f Ohms which is > %f Ohms and considered to be an open circuit.  This message is informational and does not indicate a problem.", 
				DlogText, loadResistance, upperLoadResistanceLimit);
		tester->DLogTestMessage(0,errText);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/1/07
		cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_SYS, false);
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_SYS, (float)(upperLoadResistanceLimit + 1.0));
	}
	else
	{
		if(loadResistance <= lowerLoadResistanceLimit)
		{
			sprintf(errText, "          %s SystemCoax measures %f Ohms which is <= %f Ohms and considered to be a short-circuit. SystemCoax is untestable.", 
					DlogText, loadResistance, lowerLoadResistanceLimit);
			tester->DLogTestMessage(1,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_SYS, false);
            localTestPassedSystemCoax = false;
		}
		else
		{
			sprintf(errText, "          %s SystemCoax measures %f Ohms which is considered to be a 50 Ohm termination. This message is informational and does not indicate a problem.", 
					DlogText, loadResistance);
			tester->DLogTestMessage(0,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_SYS, true);
		}
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_SYS, (float)(loadResistance));
	}
	sprintf(errText, "%s SystemCoax, short-circuit test", DlogText);
	tester->DLog(GlobalCounter_ID+=100, errText, localTestPassedSystemCoax, TRUE, TRUE, U_INT, "", slot, 0);

	// Measure the load connected to the user coax output
	AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER);
	AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
    WaitWithSlotWrite(20000, slot);

	g_pmu->open_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, stimulusCurrent, 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 

	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage);
	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);

	g_pmu->open_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, ((-1.0) * stimulusCurrent), 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 

	WaitWithSlotWrite(20000, slot);
	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage2);
	measuredVoltage-=measuredVoltage2;

	g_pmu->open_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, 0.0, 5.0e-6, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin,(pin == AWGHSB_CHAN_1) ?  1 : 3); 

	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
	g_pmu->disconnect_channel(slot, pmuPin);
	measuredVoltage = measuredVoltage / 2.0;
	loadResistance = measuredVoltage / stimulusCurrent;  // Calculate resistance here for convenience during debug
	loadResistance = loadResistance - 1.0; // Correct for nominal measurement error
	if (tester->IsEmulating())
	{
//		loadResistance = 10000000.0;
//		loadResistance = 50.0;
		loadResistance = 24.0;
	}
	if(loadResistance > upperLoadResistanceLimit)	// upperLoadResistanceLimit + 1.0 Ohms is returned for any value over upperLoadResistanceLimit Ohms.
	{
		sprintf(errText, "          %s UserCoax measures %f Ohms which is > %f Ohms and considered to be an open circuit.  This message is informational and does not indicate a problem.", 
				DlogText, loadResistance, upperLoadResistanceLimit);
		tester->DLogTestMessage(0,errText);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/2/07
		cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_USER, false);
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_USER, (float)(upperLoadResistanceLimit + 1.0));
	}
	else
	{
		if(loadResistance <= lowerLoadResistanceLimit)
		{
			sprintf(errText, "          %s UserCoax measures %f Ohms which is <= %f Ohms and considered to be a short-circuit. UserCoax is untestable.", 
					DlogText, loadResistance, lowerLoadResistanceLimit);
			tester->DLogTestMessage(1,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_USER, false);
			localTestPassedUserCoax = false;
		}
		else
		{
			sprintf(errText, "          %s UserCoax measures %f Ohms which is considered to be a 50 Ohm termination. This message is informational and does not indicate a problem.", 
					DlogText, loadResistance);
			tester->DLogTestMessage(0,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_USER, true);
		}
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_USER, (float)(loadResistance));
	}
	sprintf(errText, "%s UserCoax, short-circuit test", DlogText);
	//	tester->DLog(AWGHSBVRF_AUTONUM, errText, localTestPassedUserCoax, true, true, U_INT, "", slot, 0);
	tester->DLog(GlobalCounter_ID+=100, errText, localTestPassedUserCoax, true, true, U_INT, "", slot, 0);

	if(localTestPassedSystemCoax && localTestPassedUserCoax)
	{
		return true;  //return success
	}
	return false;  // return failure
}

bool VerifyWaveformAt0Offset(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast)
{
	int rangeIndex;
	double programmedRange;
	double expectedRange;
	double plusFsMeasuredVoltage;
	double minusFsMeasuredVoltage;
	double midScaleMeasuredVoltage;
	double measuredRangeValue;
	double measuredOffset;
	double upperLimit;
	double lowerLimit;
	bool testPassed = true;
	char errText[256];
	bool terminated;

	BOOL LogRelayStates; // From .var file
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

	// Set the channel's offset source to ground
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);

	for(rangeIndex = 0; rangeIndex < numRangeSettings; rangeIndex++) 
	{
	  GlobalCounter_ID+=500; // we only need 300 because there is 3 datalog which needs 100 each.
		programmedRange = (connect == AWGHSB_CONN_CAL_DIFF) ? DifferentialRangeSettings[rangeIndex] : SingleEndedRangeSettings[rangeIndex];
		expectedRange = (connect == AWGHSB_CONN_CAL_DIFF) ? DifferentialRangeSettings[rangeIndex] : SingleEndedRangeSettings[rangeIndex];

		// if the connection is AWGHSB_CONN_COAX_SYS or AWGHSB_CONN_COAX_USER 
		// and if the connection is terminated and the range is 2.5 or 2.0
		// then skip the test 

		if ( (connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER) )
		{
			terminated = cal -> GetCoaxOutputIsTerminated(pin, connect);

			// SPR 139160, 11/14/11, Chuck Brooks, 
			// Testing at 1.4 open (0.7 Terminated) marginally fails the symmetry test of an SGS source as its modulation input clamps the SWG output.
			// This change tests at Voltages up to 1.2 only, and skips testing at 1.4, 2.0 and 2.5 Volts
			// Changed to >, because == is not dependable when applied to reals
			// if ( (terminated == true) && ((programmedRange == 2.5) || (programmedRange == 2.0)) )
			// SPR 169084, lowered programmedRange for AWGHSB_CONN_COAX_SYS in order to keep voltage low so we don't trip generator protection circuit in SGU 100A
			if ( ((terminated == true || connect == AWGHSB_CONN_COAX_SYS) && (programmedRange > (connect == AWGHSB_CONN_COAX_SYS ? 0.884 : 1.3)) ) )
				continue;
		}

		// set the main DAC to 0 before the connect
		// to eliminate potential voltage transients
		
		AwgHsbSetForceDacBits(slot, pin, 0);

                // Set the range.
		awghsb->Connect (slot, pin, connect, programmedRange, filter, FALSE );
		WaitWithSlotWrite(20000, slot);
		switch (connect) 
		{
		case AWGHSB_CONN_COAX_USER:
			if(connectLast != connect)
			{
				// Connect USER coax to DVM

				if (awghsb->GetBoard(slot)->IsRFGenIQLimit1V())
				{
					ConnectSoftCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER); // SPR 169084 - need to remove residual charge on abus if Xseries tester
				}
				else
				{
					AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER);
				}
			}
			break;
		case AWGHSB_CONN_COAX_SYS:
			if(connectLast != connect)
			{
				// Connect SYS coax to DVM

				if (awghsb->GetBoard(slot)->IsRFGenIQLimit1V()) 
				{
					ConnectSoftCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS); // SPR 169084 - need to remove residual charge on abus 
				}
				else
				{
                    AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS);
				}
			}
			break;
		default:
			break;
		}
		//-----------------------------------------------------------------------------------------------
        // Set the Main DAC to 0x7FFF in increments to prevent transient, i.e. a normalized value of 1.0
		//-----------------------------------------------------------------------------------------------
		AwgHsbSetForceDacBits(slot, pin, 0x7FFF);
		if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
		WaitWithSlotWrite(50000, slot);
        // Measure the output
		g_dcv_meter->make_meter_measurement(plusFsMeasuredVoltage);
		plusFsMeasuredVoltage = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, plusFsMeasuredVoltage);

		//-----------------------------------------------------------------------------------------------
		// Set the Main DAC to 0x0000 in increments, i.e. a normalized value of 0.0
		//-----------------------------------------------------------------------------------------------
		AwgHsbSetForceDacBits(slot, pin, 0x0000);
		WaitWithSlotWrite(50000, slot);

		//-----------------------------------------------------------------------------------------------
		// Set the Main DAC to 0x8001 in increments to prevent transient, i.e. a normalized value of -1.0
		//-----------------------------------------------------------------------------------------------
		AwgHsbSetForceDacBits(slot, pin, 0x8001);
		WaitWithSlotWrite(50000, slot);
        // Measure the output
		g_dcv_meter->make_meter_measurement(minusFsMeasuredVoltage);
		minusFsMeasuredVoltage = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, minusFsMeasuredVoltage);

		//-----------------------------------------------------------------------------------------------
		// Set the Main DAC to 0x0000 in increments, i.e. a normalized value of 0.0
		//-----------------------------------------------------------------------------------------------
		AwgHsbSetForceDacBits(slot, pin, 0x0000);
		WaitWithSlotWrite(50000, slot);
        // Measure the output
		g_dcv_meter->make_meter_measurement(midScaleMeasuredVoltage);
		midScaleMeasuredVoltage = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, midScaleMeasuredVoltage);
		if(connect == AWGHSB_CONN_CAL_SE_N)
		{
			measuredRangeValue = (minusFsMeasuredVoltage - plusFsMeasuredVoltage)/4.0;
		}
		else
		{
			measuredRangeValue = (plusFsMeasuredVoltage - minusFsMeasuredVoltage)/4.0;
		}
		upperLimit = (expectedRange * 1.01) + 0.003;
		lowerLimit = (expectedRange * 0.99) - 0.003;
		sprintf(errText, "%s, Waveform Gain ", DlogText);
		testPassed &= tester->DLog (GlobalCounter_ID-300, errText, measuredRangeValue, lowerLimit, upperLimit, U_V, "", slot, pin);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/2/07     
		measuredOffset = (plusFsMeasuredVoltage + minusFsMeasuredVoltage)/2.0;
		sprintf(errText, "%s, Waveform Symmetry ", DlogText);
		upperLimit = 0.0 + (expectedRange * 0.01) + 0.003;
		lowerLimit = 0.0 - (expectedRange * 0.01) - 0.003;
		testPassed &= tester->DLog (GlobalCounter_ID-200, errText, measuredOffset, lowerLimit, upperLimit, U_mV, "", slot, pin);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/2/07     
		sprintf(errText, "%s, Waveform Mid-scale ", DlogText);
		upperLimit = 0.0 + (expectedRange * 0.01) + 0.003;
		lowerLimit = 0.0 - (expectedRange * 0.01) - 0.003;
		testPassed &= tester->DLog (GlobalCounter_ID-100, errText, midScaleMeasuredVoltage, lowerLimit, upperLimit, U_mV, "", slot, pin);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/2/07     
		awghsb->Disconnect (slot, pin);
	}

	return testPassed;
}

bool VerifyOffsetAt0Wfm(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast)
{
	int rangeIndex;
	int offsetIndex;
	double programmedRange;
	double programmedOffset;
	double measuredOffset;
	double upperLimit;
	double lowerLimit;
	bool testPassed = true;
	char errText[256];
	bool terminated;

	BOOL LogRelayStates; // From .var file
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

	// Set the Main DAC to 0x0000, i.e. a normalized value of 0.0
	
	AwgHsbSetForceDacBits(slot, pin, 0x0000);

	// Set the channel's offset source reference to DAC

	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0);

	// The set of tested range values is designed to exercise all valid attenuator configurations.
	for(rangeIndex = 0; rangeIndex < numRangeSettings; rangeIndex++) 
	{
	  GlobalCounter_ID+=(100*(numOffsetSettings+1));
		programmedRange = SingleEndedRangeSettings[rangeIndex];
		
		// if the connection is AWGHSB_CONN_COAX_SYS or AWGHSB_CONN_COAX_USER 
		// and if the connection is terminated and the range is 2.5 or 2.0
		// then skip the test 

		if ( (connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER) )
		{
			terminated = cal -> GetCoaxOutputIsTerminated(pin, connect);
	
			//if ( (terminated == true) &&  ((programmedRange == 2.5) || (programmedRange == 2.0)) )
			// SPR 169084, lowered programmedRange for AWGHSB_CONN_COAX_SYS in order to keep voltage low so we don't trip generator protection circuit in SGU 100A
			if ( ((terminated == true || connect == AWGHSB_CONN_COAX_SYS) && (programmedRange > (connect == AWGHSB_CONN_COAX_SYS ? 0.884 : 1.3)) ) )
			{
				continue;
			}	
		}

		awghsb->Connect (slot, pin, connect, programmedRange, filter, FALSE );
		WaitWithSlotWrite(20000, slot);
		switch (connect) 
		{
		case AWGHSB_CONN_COAX_USER:
			if(connectLast != connect)
			{
				// Connect USER coax to DVM
				if (awghsb->GetBoard(slot)->IsRFGenIQLimit1V())
				{
					ConnectSoftCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER); // SPR 169084 - need to remove residual charge on abus if Xseries tester
				}
				else
				{
					AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER);
				}
			}
			break;
		case AWGHSB_CONN_COAX_SYS:
			if(connectLast != connect)
			{
				// Connect SYS coax to DVM
				if (awghsb->GetBoard(slot)->IsRFGenIQLimit1V())
				{
					ConnectSoftCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS); // SPR 169084 - need to remove residual charge on abus if Xseries tester
				}
				else
				{
					AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS);
				}
			}
			break;
		default:
			break;
		}

		if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
		int localCounter_ID = GlobalCounter_ID - (numOffsetSettings*100);
		for(offsetIndex = 0; offsetIndex < numOffsetSettings; offsetIndex++) 
		{
			localCounter_ID += 100;
			programmedOffset = OffsetSettings[offsetIndex];

			// if the connection is AWGHSB_CONN_COAX_SYS or AWGHSB_CONN_COAX_USER 
			// and if the connection is terminated and the offset is >= 2.0 or <= -2.0
			// then skip the test 

			if ( (connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER) )
			{
				terminated = cal -> GetCoaxOutputIsTerminated(pin, connect);
		
				//if ( (terminated == true) && ((programmedOffset >= 2.0) || (programmedOffset <= -2.0)) )
				// SPR 169084, lowered programmedOffset for AWGHSB_CONN_COAX_SYS in order to keep voltage low so we don't trip generator protection circuit in SGU 100A
				if ( (terminated == true) && ((programmedOffset > 0.625) || (programmedOffset < -0.625)) )
				{	
					continue;
                }
			}

			// Set the channel's offset Voltage
			AwgHsbSetOffsetDac(slot, pin, (float)(programmedOffset));
			WaitWithSlotWrite(50000, slot);

			// Measure the output
			g_dcv_meter->make_meter_measurement(measuredOffset);
			measuredOffset = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, measuredOffset);

			// Correct for measurement into open circuit instead of 50 Ohms
			measuredOffset = measuredOffset / 2.0;

			// An offset-specific tolerance is added to the tolerances of the VerifyOffsetAt0Wfm (AWGHSB_OFFSET_GND) tests.
			// The offset specific tolerance is 1% of the maximum single-ended offset (2.5 Volts terminated) + 3 mV.
			// 2/15/08 Chuck Brooks  The above 2 comment lines have been obsoleted some time prior to this date as the tolerance is +/- 25 mV.
			// 2/15/08 Chuck Brooks  The tolerance is being tightened to +/- 8 mV based upon Dick McCarthy's memo of 2/12/08.
			upperLimit = programmedOffset + 0.008;
			lowerLimit = programmedOffset - 0.008;
			sprintf(errText, "%s, range: %f ", DlogText, programmedRange);
			testPassed &= tester->DLog ( localCounter_ID, errText, measuredOffset, lowerLimit, upperLimit, U_V, "", slot, pin);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/2/07     
		
		}
		AwgHsbSetOffsetDac(slot, pin, 0);
		WaitWithSlotWrite(50000, slot);
		awghsb->Disconnect (slot, pin);
	}
	return testPassed;
}
bool VerifyOffsetAndWfm(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast)
{

	return true;  //return success

}

bool VerifyDcMode(UINT slot, UINT pin, char *DlogText, AWGHSB_FILTER filter, AWGHSB_CONN_TYPE connect, AWGHSB_CONN_TYPE connectLast)
{

	int rangeIndex;
	double programmedDcOutput;
	double measuredDcOutput;
	double upperLimit;
	double lowerLimit;
	bool testPassed = true;
	char errText[256];
	double atten;
	double pseudoRange;

	BOOL LogRelayStates; // From .var file
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

	awghsb->Connect (slot, pin, connect, (connect == AWGHSB_CONN_CAL_DIFF) ? 5.0 : 2.5, filter, FALSE );
	// Set the channel's offset source reference to ground
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
	if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);

	for(rangeIndex = 0; rangeIndex < numRangeSettings; rangeIndex++) 
	{
		//Calculate pseudoRange
		atten = 20.0 * log10(SingleEndedRangeSettings[rangeIndex]/AWGHSB_RANGE_MAX);

		if(atten <= -9.0)
		{      
			pseudoRange = AWGHSB_RANGE_MAX * pow(10.0, -9.0/20.0);
		}
		else if(atten <= -6.0)
		{
			pseudoRange = AWGHSB_RANGE_MAX * pow(10.0, -6.0/20.0);
		}
		else if(atten <= -3.0)
		{
			pseudoRange = AWGHSB_RANGE_MAX * pow(10.0, -3.0/20.0);
		}
		else
		{
			pseudoRange = AWGHSB_RANGE_MAX;
		}
		pseudoRange = (connect == AWGHSB_CONN_CAL_DIFF) ? pseudoRange * 2.0 : pseudoRange;

		// Test positive values
		programmedDcOutput = (connect == AWGHSB_CONN_CAL_DIFF) ? DifferentialRangeSettings[rangeIndex] : SingleEndedRangeSettings[rangeIndex];
		// Set the channel's DC output Voltage
		AwgHsbSetDcOutput (slot, pin, (float)(programmedDcOutput));
		WaitWithSlotWrite(50000, slot);
		// Measure the output
		g_dcv_meter->make_meter_measurement(measuredDcOutput);
		// Correct for measurement into open circuit instead of 50 Ohms
		measuredDcOutput = measuredDcOutput / 2.0;
		upperLimit = programmedDcOutput + (pseudoRange * 0.01) + 0.01; // SPR 123238 Chuck Brooks 11/19/08
		lowerLimit = programmedDcOutput - (pseudoRange * 0.01) - 0.01; // SPR 123238 Chuck Brooks 11/19/08
		sprintf(errText, "%s Expect: %f ", DlogText, programmedDcOutput);
		testPassed &= tester->DLog (GlobalCounter_ID+=100, errText, measuredDcOutput, lowerLimit, upperLimit, U_V, "", slot, pin);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/2/07     

		// Test negative values
		programmedDcOutput = (-1.0) * (programmedDcOutput);
		// Set the channel's DC output Voltage
		AwgHsbSetDcOutput (slot, pin, (float)(programmedDcOutput));
		WaitWithSlotWrite(50000, slot);
		// Measure the output
		g_dcv_meter->make_meter_measurement(measuredDcOutput);
		// Correct for measurement into open circuit instead of 50 Ohms
		measuredDcOutput = measuredDcOutput / 2.0;
		upperLimit = programmedDcOutput + (pseudoRange * 0.01) + 0.003;
		lowerLimit = programmedDcOutput - (pseudoRange * 0.01) - 0.003;
		sprintf(errText, "%s Expect: %f ", DlogText, programmedDcOutput);
		testPassed &= tester->DLog (GlobalCounter_ID+=100, errText, measuredDcOutput, lowerLimit, upperLimit, U_V, "", slot, pin);  // Datalog update for OSI, SPR 117030, Chuck Brooks, 11/2/07     
	}
	return testPassed;
}

double CorrectMeasuredOutputVoltageForLoadResistance(UINT pin, StiAwgHsbCalibration *cal, AWGHSB_CONN_TYPE connect, double measuredOutputVoltage)
{
	if((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
	{
		if(cal->GetCoaxOutputIsTerminated(pin, connect))
		{
			if (cal->IsRFGenIQLimit1V() && connect == AWGHSB_CONN_COAX_SYS)
			{
				float genResistance = cal->GetCoaxOutputLoadResistance(pin, connect);
				return (measuredOutputVoltage * (50.0 + genResistance) / genResistance);
			}
			else
			{
                return measuredOutputVoltage * 2.0;
            }
	}
	}
	return measuredOutputVoltage;
}

//
// This routine reduces transients from occuring at the SGU inputs when connecting the Xseries PMU (OVI) to the cal bus. 
// It connects the PMU to the analog bus to drain residual voltage before connecting the AWG to the cal bus.
//   
void ConnectSoftCoaxToCalBus (UINT slot, UINT pin, AWGHSB_CONN_TYPE connect)
{
	UINT pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;

	g_pmu->gate_off(slot, pmuPin);
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->disconnect_channel(slot, pmuPin);
	g_pmu->force(slot, pmuPin, 0.0, 0.1, 0.0001, 0.0001, DcvPmu::ForceVoltage);
	WaitWithSlotWrite(20000, slot);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);

	AwgHsbConnectCoaxToCalBus(slot, pin, connect);

	g_pmu->gate_off(slot, pmuPin);
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->disconnect_channel(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
}

//
// Connect only Sys Coax Out to the Sys ABus relay keeping Sys Out relay disconnected
// Note: Using the AwgHsbConnectCoaxToCalBus API that connect coaxs to ABus and X adapter board relays.
// We pass AWGHSB_CONN_COAX_USER to AwgHsbConnectCoaxToCalBus because AWGHSB_CONN_COAX_SYS also closes the Sys Out relay
// which we don't want. -- SPR 170822
//  
void ConnectCoaxToCalBus (UINT slot, UINT pin, AWGHSB_CONN_TYPE connect)
{
	UINT pmuPin = (pin == AWGHSB_CHAN_1) ? g_pmuChan1 : g_pmuChan2;

	if(connect == AWGHSB_CONN_COAX_SYS) 
	{
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		WaitWithSlotWrite(20000, slot);
	}

	if (!IsDMDx)
	{
		g_pmu->gate_off(slot, pmuPin);
		g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
		g_pmu->disconnect_channel(slot, pmuPin);
		g_pmu->force(slot, pmuPin, 0.0, 0.1, 0.0001, 0.0001, DcvPmu::ForceVoltage);
		WaitWithSlotWrite(20000, slot);
		g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
		g_pmu->gate_on(slot, pmuPin);
		WaitWithSlotWrite(20000, slot);
	}

	AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER);

	if(connect == AWGHSB_CONN_COAX_SYS) 
	{
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_USER_ABUS);
		WaitWithSlotWrite(20000, slot);
		awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_ABUS);
	}
	WaitWithSlotWrite(20000, slot);

	if (!IsDMDx)
	{
		g_pmu->gate_off(slot, pmuPin);
		g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
		g_pmu->disconnect_channel(slot, pmuPin);
		WaitWithSlotWrite(20000, slot);
	}
}


