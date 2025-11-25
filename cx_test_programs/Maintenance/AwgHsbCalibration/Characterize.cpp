// -------------------------------------------------------------------------
// TestScape test function file.
//
///12 May 2011 Armen Kharachtryan
// Restored resolution parameter to all DVM setups.
// Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
// Fixed "missing delay before DVM measurement" bug using 10mS as default
//
// 3-26-2007 Chuck Brooks Notes on the implementation of SPR 112564:
// The function CharacterizeLoadResistancesOfCoaxOutputs is added to determine if there is a load attached to a coax output termination.
// The function CorrectMeasuredOutputVoltageForLoadResistance is added to double measured values in the even of a terminated output.
// The function CharacterizeCompDacGain is modified to eliminate output Voltages that could damage the modulation input of a generator.
// 4-22-2007 Chuck Brooks More on SPR 112564
// The function CharacterizeSymmetryCompDacCode is modified to eliminate output Voltages that could damage the modulation input of a generator.
//
// 5/4/07 Don Tourigny, SPR 113859
//
// added various fixes throughout in order to eliminate unwanted voltage 
// transients.
//
// ------------------------------------------------------------------------- 

#include "TestExecApi.h"
#include "DcvPmu.h"  
#include "DcvMeter.h"
#include "AwgHsbCalibration.h"

#include "../../../idrivers/include/dev/UTLDriverManager.h"

#include <UTLDriverManager.h>
#include <Unison.h>

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define TEST_DEVELOPMENT_MODE  "TestDevelopmentMode"
#define LOG_RELAY_STATES  "LogRelayStates"

static bool DebugRelayStatesSysCoax = false;

// SPR 171051 - used in the sequence: SYS coax relay opened, pattern gain set to 0 before setting gain and/or DAC codes then SYS coax relay closed and pattern gain restored to remove spike at SGU input
static void ResetPatternGainIn64Steps(UINT slot, UINT pin, double pattGainSave);
static void ConnectCoaxToCalBus (UINT slot, UINT pin, AWGHSB_CONN_TYPE connect);
static void ConnectSoftCoaxToCalBus (UINT slot, UINT pin, AWGHSB_CONN_TYPE connect); // SPR 169084 - need to remove residual charge on abus if Xseries tester
static bool IsDMDx;

extern "C" TESTAPP_API CCV_STATE Characterize() 
{   
	//Test Program Start 
    // Start writing your test program here.

	// Note that there is no method for clearing any pre-existing connections to ABUS 1 and 3.
	// Should the cal be run with some other instrument corrupting these lines, coax connection cal failures may result. cjb 2/6/06

	int calChannelIndex;
	int calFilterIndex;
	int calInputAttenuatorIndex;
	int calOutputAttenuatorIndex;
	int calOutputConnectionIndex;
	BOOL testPassed = TRUE;
	StiAwgHsbBoard *board;
	StiAwgHsbCalibration *cal;
	UINT slot;
	UINT pin;
	AWGHSB_FILTER filter;
	AWGHSB_ATTENUATION_TYPE inputAttenuation;
	AWGHSB_ATTENUATION_TYPE outputAttenuation;
	AWGHSB_CONN_TYPE connectLast = AWGHSB_CONN_NONE;
	AWGHSB_CONN_TYPE connect = AWGHSB_CONN_NONE;
	AWGHSB_CAL_POINT_TYPE point;
	char DlogText[256];

	slot = GetSlotNumber();

#if 0
	//
	//	added for SPR118631 & SPR118568	: increase SMIQ RF Gen impedance
	//
	//	following is to turn on IQ Modulation for the SMIQ RF Generator only
	//	this sets impedance to ~50 ohms s.t. coax cable detect can be done
	//
	//	these routines are set here to show usage
	//	they should be moved to wherever they are actually to be used
	//
	//	NOTE: turning IQ Mod back off may or may not be needed
	//
	CRfGenSMIQ	*pGenSMIQ = new CRfGenSMIQ( (unsigned int)8 );
	if ( pGenSMIQ )
	{
		if ( pGenSMIQ->IsSmiqPresent() )	//	is SMIQ really there?
		{
			pGenSMIQ->IQModState( true );		//	IQ Mod on
		}

		WaitWithSlotWrite(2000000, slot);

		if ( pGenSMIQ->IsSmiqPresent() )	//	is SMIQ really there?
		{
			pGenSMIQ->IQModState( false );		//	IQ Mod off
		}

		delete pGenSMIQ;
		pGenSMIQ = NULL; 
	}
#endif

	if (!g_initialized)
	{
		tester->DLogTestMessage(1,"  AWGHSB External Load Resistance and Instrument Calibration not run due to initialization error."); // Datalog update for OSI, SPR 117197, Chuck Brooks, 11/13/07
		return CCV_ABORTED;
	}

	//-----------------------------------------------------------------------------------------------
	// Turn Modulation ON for SGU generators only to get 50 Ohm load
	//-----------------------------------------------------------------------------------------------
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_SWG_DCV_MODULATION_ON);

	IsDMDx = (SYS.GetTestHeadType() == "DMDx");

	board = awghsb->GetBoard(slot);
    bool isRFGenIQLimit1V = board->IsRFGenIQLimit1V();
    bool isRFGenIQOutputAtten = board->IsRFGenIQOutputAtten();
	cal = board->GetCalibration();

    /*
    if(isRFGenIQLimit1V)
        printf("*********LIMIT 1V\n");
    if(isRFGenIQOutputAtten)
        printf("*********Output Atten\n");
    */
 
	cal->SetCalFilterArraysForBoardType(AwgHsbIsSwgHsb(slot)? true : false); //2/18/08 Chuck Brooks SPR 118851 add support for SWG.

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V, DcvMeter::DCVM_FAST_RATE, 1.0E-004);
	WaitWithSlotWrite(10000, slot);
	//sba->ConnectDVMVoltage(slot);
	g_dcv_meter->ConnectDVMVoltage(slot); // using relay Connect of force Hi and Low

	// Perform measurements, determine cal factors and send cal factors to the temporary cal factor arrays.
	for (calChannelIndex = 0; calChannelIndex < AWGHSB_CAL_CHANNEL_COUNT; calChannelIndex++)
	{
		pin = cal->GetCalChannelEnum(calChannelIndex);
		AwgHsbBoardInit(slot, FALSE, FALSE);
		WaitWithSlotWrite(100000, slot);
		tester->DLogTestTitle("AWGHSB Calibrate External Load Resistance");
		testPassed &= CharacterizeLoadResistancesOfCoaxOutputs(slot, pin, cal);
		WaitWithSlotWrite(10000, slot);

		tester->DLogTestTitle("AWGHSB Calibrate Instrument");
		for (calFilterIndex = 0; calFilterIndex < AWGHSB_CAL_FILTER_FREQUENCY_COUNT; calFilterIndex++)
		{
			filter = (AWGHSB_FILTER)cal->GetCalFilterEnum(calFilterIndex);
		    for (calInputAttenuatorIndex = 0; calInputAttenuatorIndex < AWGHSB_CAL_INPUT_ATTENUATION_VALUE_COUNT; calInputAttenuatorIndex++)
		    {
				inputAttenuation = (AWGHSB_ATTENUATION_TYPE)cal->GetCalAttenuatorEnum(calInputAttenuatorIndex);
			for(calOutputAttenuatorIndex = 0; calOutputAttenuatorIndex < AWGHSB_CAL_OUTPUT_ATTENUATION_VALUE_COUNT; calOutputAttenuatorIndex++)
			{
					outputAttenuation = (AWGHSB_ATTENUATION_TYPE)cal->GetCalAttenuatorEnum(calOutputAttenuatorIndex);
					// The following conditional restricts calibration to the valid combinations of input and output attenuator settings
					if(
					   !isRFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))
					   || isRFGenIQOutputAtten && ((inputAttenuation != AWGHSB_ATTEN_0DB) && (outputAttenuation != AWGHSB_ATTEN_9DB))
					   ) 
					{
						continue;
					}
				    for (calOutputConnectionIndex = 0; calOutputConnectionIndex < AWGHSB_CAL_CONNECTION_MODE_COUNT; calOutputConnectionIndex++)
				    {
						connectLast = connect;
						connect = (AWGHSB_CONN_TYPE)cal->GetCalConnectionModeEnum(calOutputConnectionIndex);
						//bool isOkToCalCoax = ((connect == AWGHSB_CONN_COAX_SYS) && ((outputAttenuation != AWGHSB_ATTEN_0DB) )) || (connect != AWGHSB_CONN_COAX_SYS) || !isRFGenIQLimit1V; // SPR 169084 - if IsSGU do not calibrate with 0 dB outputAttenuation 
						bool isOkToCalCoax = ((connect == AWGHSB_CONN_COAX_SYS) && (outputAttenuation != AWGHSB_ATTEN_0DB && outputAttenuation != AWGHSB_ATTEN_3DB && outputAttenuation != AWGHSB_ATTEN_6DB)) || (connect != AWGHSB_CONN_COAX_SYS) || !isRFGenIQOutputAtten; // SPR 169084 - if IsSGU do not calibrate with 0 dB outputAttenuation 
						if (isOkToCalCoax)
						{
//							printf("\ninputAttenuation = %i, outputAttenuation = %i\n\n", inputAttenuation, outputAttenuation );
							// Set output connection
							switch (connect) 
							{
							case AWGHSB_CONN_COAX_USER:
								if(connectLast != connect)
								{
									// 4-22-2007 Chuck Brooks SPR 112564 Add next 4 lines of code to set the channel to a safe, 0 Volts output 
									// before connecting the coax output
									// next statement needed to remove
									// voltage transient, DT - 5/4/07

									AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
									AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
									AwgHsbSetRange (slot, pin, 0.5, false);
									AwgHsbSetForceDacBits(slot, pin, 0x0000);
									WaitWithSlotWrite(20000, slot);
									// Connect USER coax to DVM
									AwgHsbDisconnect(slot, pin);

									if (!IsDMDx && isRFGenIQLimit1V)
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
									// 4-22-2007 Chuck Brooks SPR 112564 Add next 4 lines of code to set the channel to a safe, 0 Volts output 
									// before connecting the coax output
									AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
									AwgHsbSetRange (slot, pin, 0.5, false);
									AwgHsbSetForceDacBits(slot, pin, 0x0000);
									WaitWithSlotWrite(20000, slot);
									// Connect SYS coax to DVM
									AwgHsbDisconnect(slot, pin);

									if (!IsDMDx && isRFGenIQLimit1V)
									{
										ConnectSoftCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS); // SPR 169084 - need to remove residual charge on abus if Xseries tester
									}
									else
									{
										if (isRFGenIQLimit1V)
										{
											ConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS); // SPR 170822 - Connect only Sys Coax Out to the Sys ABus relay keeping Sys Out relay disconnected. 
										}
										else
										{
											AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS);
										}
									}
								}
								break;
							default:
								if((connectLast == AWGHSB_CONN_COAX_SYS) || (connectLast == AWGHSB_CONN_COAX_USER))
								{
									// Disconnect SYS coax or USER coax from DVM
									// AwgHsbDisconnect(slot, pin);
									AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
								}
								AwgHsbSetOutputConnect(slot, pin, connect, FALSE,FALSE,FALSE,FALSE);
								break;
							}

							// Set filter
							// but open SYS and USER coax attenuators first
							// to get rid of negative transient, DT - 5/4/07
							AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
							AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
							AwgHsbSetFilter(slot, pin, filter, FALSE);

							// Set input attenuator
							AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);

							// Set all output attenuators
							// first 2 statements don't appear to be needed yet, DT - 5/4/07

							//AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, outputAttenuation);
							//AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation);
							if (connect != AWGHSB_CONN_COAX_SYS || !isRFGenIQOutputAtten) // SPR 169084 - SGU not installed set outputAttenuation
							{
								AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_OUT, outputAttenuation);
							}

							// Conditionally call the characterize functions
							// Comp DAC gain is independant of filter so it's only characterized with 50 MHz filter.
							// There is no differential comp DAC.
							// Comp DAC gain is independant of input attenuation so it's only characterized at a single input attenuation.
							// Comp DAC gain is a single value.  It is not performed at 2 points.
							if( 
							   !isRFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
										  (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
							   || isRFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
							   )
							{
								sprintf(DlogText, "Comp DAC Gain uV/LSB, %s, Out: %s ", 
										cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex],
										cal->m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex]);
								testPassed &= CharacterizeCompDacGain(slot, pin, cal, DlogText, inputAttenuation, outputAttenuation, connect);
							}
							for (int calPointIndex = 0; calPointIndex < AWGHSB_CAL_POINT_LAST; calPointIndex++)
							{
								point = (AWGHSB_CAL_POINT_TYPE)calPointIndex;
								// Symmetry comp DAC code is characterized for all single-ended configurations at 2 points
								if(connect != AWGHSB_CONN_CAL_DIFF)
								{
									sprintf(DlogText, "Symm. Comp DAC Code , %s, Point: %d, Filter: %s, In: %s, Out: %s ", 
											cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex], 
											calPointIndex,
											cal->m_calFilterEnumDescriptors[calFilterIndex], 
											cal->m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex],
											cal->m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex]);
									testPassed &= CharacterizeSymmetryCompDacCode(slot, pin, cal, DlogText, filter, inputAttenuation, outputAttenuation, connect, point);

								}
								// Full scale Voltage is characterized for all configurations at 2 points
								sprintf(DlogText, "FS Voltage          , %s, Point: %d, Filter: %s, In: %s, Out: %s ", 
										cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex], 
										calPointIndex,
										cal->m_calFilterEnumDescriptors[calFilterIndex], 
										cal->m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex],
										cal->m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex]);
								testPassed &= CharacterizeFullScaleVoltage(slot, pin, cal, DlogText, filter, inputAttenuation, outputAttenuation, connect, point);
								// Offset & DC Voltage are independant of filter so are only characterized with 50 MHz filter.
								// There is no differential Offset or DC Voltage characterization.
								// Offset & DC Voltage are independant of input attenuation so are only characterized at a single input attenuation.
								if( 
								   !isRFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && 
											  (((inputAttenuation == AWGHSB_ATTEN_0DB) && (outputAttenuation == AWGHSB_ATTEN_0DB)) || ((inputAttenuation == AWGHSB_ATTEN_9DB) && (outputAttenuation != AWGHSB_ATTEN_0DB))))
								   || isRFGenIQOutputAtten && ((filter == AWGHSB_FILTER_50MHZ) && (connect != AWGHSB_CONN_CAL_DIFF) && (inputAttenuation == AWGHSB_ATTEN_0DB))
								   )
								{
									sprintf(DlogText, "Offset Voltage      , %s, Point: %d, Filter: %s, In: %s, Out: %s ", 
											cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex], 
											calPointIndex,
											cal->m_calFilterEnumDescriptors[calFilterIndex], 
											cal->m_calAttenuatorEnumDescriptors[calInputAttenuatorIndex],
											cal->m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex]);
									testPassed &= CharacterizeOffsetVoltage(slot, pin, cal, DlogText, filter, inputAttenuation, outputAttenuation, connect, point);
									sprintf(DlogText, "DC Voltage          , %s, Point: %d, Out: %s ", 
											cal->m_calConnectionModeEnumDescriptors[calOutputConnectionIndex], 
											calPointIndex,
											cal->m_calAttenuatorEnumDescriptors[calOutputAttenuatorIndex]);
									// Note that The input attenuation setting is overridden during DC Voltage characterization, and set to AWGHSB_ATTEN_OPEN
									AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_OPEN);
									testPassed &= CharacterizeDcVoltage(slot, pin, cal, DlogText, outputAttenuation, connect, point);
									AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
								}
							}
						} // if (isOkToCalCoax)
						if((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
						{
							// Disconnect SYS coax or USER coax from DVM
							// AwgHsbDisconnect(slot, pin);
							AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
							AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
							AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
							WaitWithSlotWrite(20000, slot);
						}
				    } // for (calOutputConnectionIndex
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
	return g_passFlag ? CCV_PASSED : CCV_FAILED;
}

BOOL CharacterizeLoadResistancesOfCoaxOutputs(UINT slot, UINT pin, StiAwgHsbCalibration *cal)
{
	double stimulusCurrent = 0.001; // stimulus current lowered to keep voltage low so we don't trip generator protection circuit in SGU - SPR169084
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
    bool isRFGenIQLimit1V = awghsb->GetBoard(slot)->IsRFGenIQLimit1V();

	if (isRFGenIQLimit1V)
	{
		ConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS); // SPR 170822 - Connect only Sys Coax Out to the Sys ABus relay keeping Sys Out relay disconnected. 
	}
	else
	{
		// Measure the load connected to the system coax output
		AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_SYS);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		WaitWithSlotWrite(20000, slot);
	}
	g_pmu->force(slot, pmuPin, vClamp, vClamp, stimulusCurrent, 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage);

	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, ((-1.0) * stimulusCurrent), 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	WaitWithSlotWrite(20000, slot);
	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage2);
	measuredVoltage-=measuredVoltage2;

	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, 0.0, 5.0e-6, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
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
		sprintf(errText, "          SystemCoax measures %f Ohms which is > %f Ohms and considered to be an open circuit.  This message is informational and does not indicate a problem.", 
				loadResistance, upperLoadResistanceLimit);
		tester->DLogTestMessage(0,errText); 
		cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_SYS, false);
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_SYS, (float)(upperLoadResistanceLimit + 1.0));
	}
	else
	{
		if(loadResistance <= lowerLoadResistanceLimit)
		{
			sprintf(errText, "          SystemCoax measures %f Ohms which is <= %f Ohms and considered to be a short-circuit. SystemCoax cannot be calibrated.", 
					loadResistance, lowerLoadResistanceLimit);
			tester->DLogTestMessage(1,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_SYS, false);
			localTestPassedSystemCoax = false;
		}
		else
		{
			sprintf(errText, "          SystemCoax measures %f Ohms which is considered to be a 50 Ohm termination. This message is informational and does not indicate a problem.", 
					loadResistance);
			tester->DLogTestMessage(0,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_SYS, true);
		}
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_SYS, (float)(loadResistance));
	}
	sprintf(errText, "SystemCoax, externally applied short circuit");
	tester->DLog(AWGHSBCAL_AUTONUM, errText, localTestPassedSystemCoax, TRUE, TRUE, U_INT, "", slot, pin);

	// Measure the load connected to the user coax output

	if (!IsDMDx && isRFGenIQLimit1V)
	{
		ConnectSoftCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER); // SPR 169084 - need to remove residual charge on abus if Xseries tester
	}
	else
	{
		AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_COAX_USER);
	}
	AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
    WaitWithSlotWrite(20000, slot);

	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, stimulusCurrent, 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 

	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage);
	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, ((-1.0) * stimulusCurrent), 50.0e-3, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	WaitWithSlotWrite(20000, slot);
	g_pmu->gate_on(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	g_dcv_meter->make_meter_measurement(measuredVoltage2);
	measuredVoltage-=measuredVoltage2;
	g_pmu->open_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->force(slot, pmuPin, vClamp, vClamp, 0.0, 5.0e-6, DcvPmu::ForceCurrent);
	g_pmu->close_relay_analog_bus_hi(slot, pmuPin, (pin == AWGHSB_CHAN_1) ? 1 : 3 ); 
	g_pmu->gate_off(slot, pmuPin);
	WaitWithSlotWrite(20000, slot);
	AwgHsbConnectCoaxToCalBus(slot, pin, AWGHSB_CONN_NONE);
	g_pmu->disconnect_channel(slot, pmuPin);
	measuredVoltage = measuredVoltage / 2.0;
	loadResistance = measuredVoltage / stimulusCurrent;  // Calculate resistance here for convenience during debug
	loadResistance = loadResistance - 1.0; // Correct for nominal measurement error

	if (tester->IsEmulating())
	{
		loadResistance = 10000000.0;
//		loadResistance = 50.0;
//		loadResistance = 24.0;
	}
	if(loadResistance > upperLoadResistanceLimit)	// upperLoadResistanceLimit + 1.0 Ohms is returned for any value over upperLoadResistanceLimit Ohms.
	{
		sprintf(errText, "          UserCoax measures %f Ohms which is > %f Ohms and considered to be an open circuit.  This message is informational and does not indicate a problem.", 
				loadResistance, upperLoadResistanceLimit);
		tester->DLogTestMessage(0,errText);
		cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_USER, false);
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_USER, (float)(upperLoadResistanceLimit + 1.0));
	}
	else
	{
		if(loadResistance <= lowerLoadResistanceLimit)
		{
			sprintf(errText, "          UserCoax measures %f Ohms which is <= %f Ohms and considered to be a short-circuit. UserCoax cannot be calibrated.", 
					loadResistance, lowerLoadResistanceLimit);
			tester->DLogTestMessage(1,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_USER, false);
			localTestPassedUserCoax = false;
		}
		else
		{
			sprintf(errText, "          UserCoax measures %f Ohms which is considered to be a 50 Ohm termination. This message is informational and does not indicate a problem.", 
					loadResistance);
			tester->DLogTestMessage(0,errText);
			cal->SetCoaxOutputIsTerminated(pin, AWGHSB_CONN_COAX_USER, true);
		}
		cal->SetCoaxOutputLoadResistance(pin, AWGHSB_CONN_COAX_USER, (float)(loadResistance));
	}
	sprintf(errText, "UserCoax, externally applied short circuit");
	tester->DLog(AWGHSBCAL_AUTONUM, errText, localTestPassedUserCoax, TRUE, TRUE, U_INT, "", slot, pin);

	return (localTestPassedSystemCoax && localTestPassedUserCoax);
}

// Note, comp DAC gain is in units of Volts/LSB unterminated
// Note that Comp DAC gain characterization only runs when the filter is set to 50 MHz. and the input attenuator is set to 0 dB.
// The main DAC is set to 0 Volts and the gain DAC is set to minimum so the Comp DAC can produce a full bipolar swing at the output without saturating.
BOOL CharacterizeCompDacGain (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_ATTENUATION_TYPE inputAttenuation, AWGHSB_ATTENUATION_TYPE outputAttenuation, 
							  AWGHSB_CONN_TYPE connect)
{
	double nominal0dbCalFactor = -10.5 / 65535;  // Volts/LSB unterminated
// 4/11/08 Chuck Brooks SPR 118631: Further relaxing calFactor0dbTolerance from 1.45 / 65535 to 2.45 / 65535 to insure passing cal when the modulation input of 
// an Agilent E8267D generator is connected to a coax terminal of the AwgHsb.  The input resistance of these generators is spec'ed only as typical 
// and they have been observed as high as 63 Ohms.
	//double calFactor0dbTolerance = 1.45 / 65535; // Volts/LSB unterminated
	double calFactor0dbTolerance = 2.45 / 65535; // Volts/LSB unterminated
	double measuredVoltage;
	double tempCalFactor;
	double nominalCalFactor;
	double minimumCalFactor;
	double maximumCalFactor;
	BOOL TestDevelopmentMode; // From .var file
	BOOL LogRelayStates; // From .var file
	char msgText[256];
    TestDevelopmentMode = tester->GetModeVarBool(TEST_DEVELOPMENT_MODE);
	BOOL localTestPassed = TRUE;
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

	// Retrieve current pattern gain
    StiAwgHsbBoard   *board = NULL;
	board = AwgHsbGetTestHeadBoard(slot);
	StiAwgHsbShadow	 *shadow = board->GetShadowPtr();
	double pattGainSave = shadow->GetPatternGain(pin);
    bool isRFGenIQLimit1V = board->IsRFGenIQLimit1V();
    
	
// Open the output attenuators of the coax outputs.
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
	WaitWithSlotWrite(20000, slot);
// Calculate the nominal cal factor value
	nominalCalFactor = AttenuateValue(nominal0dbCalFactor, outputAttenuation);
// Calculate the minimum cal factor value
	minimumCalFactor = nominalCalFactor - AttenuateValue(calFactor0dbTolerance, outputAttenuation);
// Calculate the maximum cal factor value
	maximumCalFactor = nominalCalFactor + AttenuateValue(calFactor0dbTolerance, outputAttenuation);
// Set the channel's offset source to ground
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
// Set the Main DAC to 0 Volts (at the relevant output): for all P connections: 2's complement code 0x8000, for AWGHSB_CONN_CAL_SE_N: 0x7FFF 
	AwgHsbSetForceDacBits(slot, pin, ((connect == AWGHSB_CONN_CAL_SE_N) ? 0x7FFF : 0x8000));
// Set the Gain DAC to minimum, 0x000
	AwgHsbSetGain(slot, pin, 0x000);
// 4-22-2007 Chuck Brooks SPR 112564 If characterizing a coax output, set the comp DACs to 0 Volts and close the output attenuator
	if((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
	{
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, 0x8000); //mid-scale to produce a nominal 0 Volts output
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, 0x7FFF); //0x8000); //mid-scale to produce a nominal 0 Volts output
		WaitWithSlotWrite(20000, slot);
		if (!isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
		{
			AwgHsbSetAttenuation (slot, pin, (connect == AWGHSB_CONN_COAX_SYS) ? AWGHSB_ATTEN_SYS : AWGHSB_ATTEN_USER, outputAttenuation);
		}
		else if (connect == AWGHSB_CONN_COAX_USER)
		{
			AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_USER, outputAttenuation);
		}
	}
// 3-26-2007 Chuck Brooks SPR 112564 Changed comp DAC codes to use +/- 2.55 Volts 
// instead of 5.1 Volts to avoid damaging any generator modulation input that may be attached to a coax output.
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		if (DebugRelayStatesSysCoax)
		{
			WaitWithSlotWrite(20000, slot);
			tester->DLogTestMessage(1,"Before Set CompDac Open Relays");  
			WaitWithSlotWrite(20000, slot);
			AwgHsbDumpAllRelaysInfo(slot, pin);
		}
		// Set pattern gain to 0
		AwgHsbSetPatternGain(slot, pin, 0.0);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB); // assert maximum 18dB attenuation on - SPR170822
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);//AWGHSB_ATTEN_OPEN); 
		if (DebugRelayStatesSysCoax)
		{
			WaitWithSlotWrite(20000, slot);
			tester->DLogTestMessage(1,"Before CompDac Set ");  
			WaitWithSlotWrite(20000, slot);
			AwgHsbDumpAllRelaysInfo(slot, pin);
		}
	}
	WaitWithSlotWrite(20000, slot);
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, isRFGenIQLimit1V ? 0x8800 : 0xBFFF ); // SPR 169084 - lower DAC codes for Vpp < 0.8V at SGU input
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, isRFGenIQLimit1V ? 0x8800 : 0xBFFF );
	WaitWithSlotWrite(20000, slot);
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"Before CompDac connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
			WaitWithSlotWrite(10000, slot);
		}
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation); 
		WaitWithSlotWrite(20000, slot);
		awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		ResetPatternGainIn64Steps(slot, pin, pattGainSave);
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"After CompDac connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
			WaitWithSlotWrite(10000, slot);
		}
	}
		// Set the Comp DACs to Full Scale (nominal -5.1 Volt) code: 0xFFFF.
		//AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, 0xFFFF);
		//AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, 0xFFFF);
	WaitWithSlotWrite(50000, slot);
// Measure the output Voltage and store it as the tempCalFactor
	if(LogRelayStates)AwgHsbDumpAllRelaysInfo(slot, pin);
	g_dcv_meter->make_meter_measurement(tempCalFactor);
	tempCalFactor = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, tempCalFactor);
	sprintf(msgText, "CompDacGain         , 1st meas, Comp DACs 0x%x : %f Volts", isRFGenIQLimit1V ? 0x8800 : 0xBFFF, tempCalFactor); // Datalog update for OSI, SPR 117197, Chuck Brooks, 1/30/07
	if (TestDevelopmentMode)tester->DLogTestMessage(1,msgText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/7/07
// 3-26-2007 Chuck Brooks SPR 112564 Changed comp DAC codes to use +/- 2.55 Volts 
// instead of 5.1 Volts to avoid damaging any generator modulation input that may be attached to a coax output.
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		// Set pattern gain to 0
		AwgHsbSetPatternGain(slot, pin, 0.0);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB); // assert maximum 18dB attenuation on - SPR170822
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);//AWGHSB_ATTEN_OPEN); 
	}
	WaitWithSlotWrite(20000, slot);
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, isRFGenIQLimit1V ? 0x77FF : 0x4000 ); // SPR 169084 - lower DAC codes for Vpp < 0.8V at SGU input
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, isRFGenIQLimit1V ? 0x77FF : 0x4000 );
	WaitWithSlotWrite(20000, slot);
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"Before CompDac connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
			WaitWithSlotWrite(10000, slot);
		}
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation); 
		WaitWithSlotWrite(20000, slot);
		awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		ResetPatternGainIn64Steps(slot, pin, pattGainSave);
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"After CompDac connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
			WaitWithSlotWrite(10000, slot);
		}
	}
	// 3/5/08 Chuck Brooks SPR 118631: Further relaxing calFactorToleranceMultiplier from 0.1 to 0.15 to insure passing cal when the modulation input of 
	 // an Agilent E8267D generator is connected to a coax terminal of the AwgHsb.  The input resistance of these generators is spec'ed only as typical 
	 // and they have been observed as high as 63 Ohms.
	  // Set the Comp DACs to Zero Scale (nominal 5.1 Volt) code: 0x0000.
		//AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, 0x0000);
		//AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, 0x0000);
	WaitWithSlotWrite(50000, slot);
// Measure the output Voltage, subtract it from tempCalFactor, then divide tempCalFactor by the difference between the two comp DAC codes.
// Note that this value is for an unterminated output.
	if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
	g_dcv_meter->make_meter_measurement(measuredVoltage);
	measuredVoltage = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, measuredVoltage);
	sprintf(msgText, "CompDacGain         , 2nd meas, Comp DACs 0x%x : %f Volts", isRFGenIQLimit1V ? 0x77FF : 0x4000, measuredVoltage); // Datalog update for OSI, SPR 117197, Chuck Brooks, 1/30/07
	if (TestDevelopmentMode)tester->DLogTestMessage(1,msgText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/7/07
// 3-26-2007 Chuck Brooks SPR 112564 Changed comp DAC codes to use +/- 2.55 Volts 
// instead of 5.1 Volts to avoid damaging any generator modulation input that may be attached to a coax output.

	tempCalFactor = (tempCalFactor - measuredVoltage) / (double)( isRFGenIQLimit1V ? (0x8800 - 0x77FF) : (0xBFFF - 0x4000) ); // SPR 169084 - lower DAC codes for Vpp < 0.8V at SGU input
	//tempCalFactor = (tempCalFactor - measuredVoltage) / 65535.0;
// Store tempCalFactor
	cal->SetCompDacGain(pin, outputAttenuation, connect, (float)(tempCalFactor));
// If tempCalFactor is valid, return success
	localTestPassed &= tester->DLog(AWGHSBCAL_AUTONUM, DlogText, tempCalFactor, minimumCalFactor, maximumCalFactor, U_uV, "", slot, pin); // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/7/07
// set the comp DACs back to 0 Volts
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, 0x8000); //mid-scale to produce a nominal 0 Volts output
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, 0x7FFF); //0x8000); //mid-scale to produce a nominal 0 Volts output
	WaitWithSlotWrite(20000, slot);
	return localTestPassed;
/*	if(tester->DLog(AUTONUM, DlogText, tempCalFactor, minimumCalFactor, maximumCalFactor, U_uV))
	{
		return TRUE;  //return success
	}
	return FALSE;  // return failure
 */
}

BOOL CharacterizeSymmetryCompDacCode (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_ATTENUATION_TYPE inputAttenuation, 
									  AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect, AWGHSB_CAL_POINT_TYPE point)
{
// 4-22-2007 Chuck Brooks SPR 112564 This function drives the output to 0.0 Volts. It starts with a calculated nominal comp DAC code 
// code that produces an output of approximately 0.0 Volts, well within the safety requirement of a generator modulation input, but
// it may produce dangerous transient results. The modification for SPR 112564 uses the output attenuator to disconnect the coax output 
// until the stimulus has been set to a safe value.
	double calFactorVoltageAccuracy = 0.001;  // Cal factor must drive the output to within calFactorVoltageAccuracy Volts of ground at main DAC mid-scale
	double nominalMidScaleMaxGain0dBOutput = 5.1;  // Gain DAC code 0x3AD, input attenuator at 0dB, output attenuator at 0dB
	double minGainOverMaxGain = 10.0 / 30.0;  // (Output Voltage at Gain DAC code 0x03C) / (Output Voltage at Gain DAC code 0x3AD)
	double nominalMidScaleOutput;
	STEPREG tempCalFactor;
	STEPREG nominalCalFactor;
	STEPREG minimumCalFactor;
	STEPREG maximumCalFactor;
	int calFactorTolerance = 129;
	int residualErrorCodeCount;
	double residualErrorVoltage;
	char commentText[256];
	char errText[256];
	double compDacGain;
	int symmetryGainDacCodePoint0;
	int symmetryGainDacCodePoint1;
	BOOL localTestPassed = TRUE;  // For OSI, SPR 117197, Chuck Brooks, 1/8/08,  For SPR 122329, Chuck Brooks, 9/17/08 changing initial value from false to true

	BOOL TestDevelopmentMode; // From .var file
	BOOL LogRelayStates; // From .var file
    TestDevelopmentMode = tester->GetModeVarBool(TEST_DEVELOPMENT_MODE);
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

	// Retrieve current pattern gain
	StiAwgHsbBoard   *board = NULL;
	board = AwgHsbGetTestHeadBoard(slot);
	StiAwgHsbShadow	 *shadow = board->GetShadowPtr();
	double pattGainSave = shadow->GetPatternGain(pin);
    bool isRFGenIQLimit1V = board->IsRFGenIQLimit1V();
   
// Open the output attenuators of the coax outputs.
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
	WaitWithSlotWrite(20000, slot);
// Calculate the Voltage that the Comp DAC must null out.  
// This is the nominal Voltage that the Comp DAC must put out to offset the main DAC output by -50% of full-scale.  The main DAC must be offset by
//   -50% of full-scale so that the unipolar main DAC can be used to produce bipolar waveforms at the instrument output. Got that?
// The output attenuator does not have to be taken into account as both Main and Comp DAC outputs are attenuated equally by the output attenuator.
	nominalMidScaleOutput = AttenuateValue(nominalMidScaleMaxGain0dBOutput, inputAttenuation) * ((point == AWGHSB_CAL_POINT_0)  ? minGainOverMaxGain : 1.0);

// Calculate the nominal cal factor (Comp DAC code) value
	nominalCalFactor = (UINT)Interpolate(((-1) * nominalMidScaleOutput), 5.33, -5.33, 0.0, 65535.0);

// Get the gain DAC codes at which the symmetry comp DAC code is to be characterized
// The codes come from an array that is initialized in the InitializeCalArrays function of the calibration class in /vobs/testscape/Source/IDrivers/AwgHsg/AwgHsbBoard.cpp
	symmetryGainDacCodePoint0 = cal->GetCalFactorSymmetryGainDacCode(AWGHSB_CAL_POINT_0, slot);
	symmetryGainDacCodePoint1 = cal->GetCalFactorSymmetryGainDacCode(AWGHSB_CAL_POINT_1, slot);

// Seed the search algorithm with the nominalCalFactor and no residual error
	tempCalFactor = nominalCalFactor;
	residualErrorVoltage = 0.0;

// Set the channel's offset source to ground
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);

	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		// Set pattern gain to 0
		AwgHsbSetPatternGain(slot, pin, 0.0);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB); // assert maximum 18dB attenuation on - SPR170822
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);//AWGHSB_ATTEN_OPEN); 
	}
	WaitWithSlotWrite(20000, slot);
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, tempCalFactor);
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, tempCalFactor);

// Set the Main DAC to 0x0000, i.e. mid-scale
	AwgHsbSetForceDacBits(slot, pin, 0x0000);

// Set the Gain DAC.
	int gainCode = (point == AWGHSB_CAL_POINT_0) ? symmetryGainDacCodePoint0 : symmetryGainDacCodePoint1;
	sprintf(commentText, "symCompDac          , gainCode Main DAC 0x%X ", gainCode);
	if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); 
	AwgHsbSetGain(slot, pin, gainCode);
	WaitWithSlotWrite(20000, slot);
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"Before connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
		}
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation); 
		WaitWithSlotWrite(20000, slot);
		awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		ResetPatternGainIn64Steps(slot, pin, pattGainSave);
	}

// Datalog update for OSI, SPR 117197, Chuck Brooks, 12/7/07
	sprintf(commentText, "symCompDac          , nominalCalFactor: 0x%X ", nominalCalFactor);
	if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); 
	WaitWithSlotWrite(20000, slot);

// If characterizing a coax output, close the output attenuator
	if((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
	{
		AwgHsbSetAttenuation (slot, pin, (connect == AWGHSB_CONN_COAX_SYS) ? AWGHSB_ATTEN_SYS : AWGHSB_ATTEN_USER, outputAttenuation);
		WaitWithSlotWrite(20000, slot);
	}
// Repeat the following loop while fabs(residualErrorVoltage) > calFactorVoltageAccuracy, but fail after 16 iterations.
// Dlog criteria from calFactorVoltageAccuracy to calFactorVoltageAccuracy*2.0
	for(int loopIndex = 0; loopIndex < 17; loopIndex++)// // For SPR 122329, Chuck Brooks, 9/17/08 Upping max number of tries from 8 to 16.  This will add little time.  It almost always finishes in 4 tries.
	{
		// Correct tempCalFactor based upon residual error.
		// Much of the complexity of the below code prevents overflow beyond the range of the DAC and 
		//  supports correction of positive and negative offset errors while writing the cal factor as a STEPREG type (an unsigned short).
		compDacGain = cal->GetCompDacGain (pin, outputAttenuation, connect);
		residualErrorCodeCount = (int)(residualErrorVoltage / compDacGain);

		if ((65535 - (int)tempCalFactor) < ((-1) * residualErrorCodeCount)) {
			tempCalFactor = 65535;
		}
		else if ((int)tempCalFactor < residualErrorCodeCount) {
			tempCalFactor = 0;
		}
		else tempCalFactor = (STEPREG)((int)tempCalFactor - residualErrorCodeCount);

		sprintf(commentText, "symCompDac Off. Err., startloop: %d, compDacGain uV: %f, codeErr %d, newCode 0x%X, errV: %f ", 
				loopIndex, (compDacGain * 1.0E6), residualErrorCodeCount, tempCalFactor, residualErrorVoltage);
		if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 1/8/08
		// Set the Comp DACs to tempCalFactor
		if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
		{
			// Set pattern gain to 0
			AwgHsbSetPatternGain(slot, pin, 0.0);
			awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
			AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822
			AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
			AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB); // assert maximum 18dB attenuation on - SPR170822
			AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);//AWGHSB_ATTEN_OPEN); 
		}
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, tempCalFactor);
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, tempCalFactor);
		WaitWithSlotWrite(20000, slot);
		if(connect == AWGHSB_CONN_COAX_SYS)
		{
			if (DebugRelayStatesSysCoax)
			{
				tester->DLogTestMessage(1,"Before connect of the SWG"); 
				AwgHsbDumpAllRelaysInfo(slot, pin);
			}
			AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
			AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation); 
			WaitWithSlotWrite(20000, slot);
			awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
			ResetPatternGainIn64Steps(slot, pin, pattGainSave);
			WaitWithSlotWrite(50000, slot);
			if (DebugRelayStatesSysCoax)
			{
				tester->DLogTestMessage(1,"After connect of the SWG"); 
				AwgHsbDumpAllRelaysInfo(slot, pin);
			}
		}
		// Measure the output Voltage and store it in residualErrorVoltage
		if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
		g_dcv_meter->make_meter_measurement(residualErrorVoltage);
		residualErrorVoltage = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, residualErrorVoltage);
		sprintf(commentText, "symCompDac Off. Err., endloop  : %d, errV: %f ", loopIndex, residualErrorVoltage);
		if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 1/8/08
		// Start of replacement for code commented out below, that includes conditional data-logging for OSI, SPR 117197, Chuck Brooks, 1/8/08
		// If cal factor has been determined, flag cal factor determination and break
// 2/21/08 Chuck Brooks OSI SPR 117197:  To improve Cpks from a low of about 0.33:
// Tightening exit criteria from calFactorVoltageAccuracy to calFactorVoltageAccuracy/3.333, allowing 8 tries instead of 4 and loosening 
// Dlog criteria from calFactorVoltageAccuracy to calFactorVoltageAccuracy*2.0
		if(fabs(residualErrorVoltage) < (calFactorVoltageAccuracy/3.333))
		{
			// For SPR 122329, Chuck Brooks, 9/17/08 removing: localTestPassed = true;
			break;
		}
	}

	// Unconditionally save the cal factor
	cal->SetTemporaryCalFactorSymmetryCompDacCode(pin, filter, inputAttenuation, outputAttenuation, connect, point, tempCalFactor);

	// Test the cal factor to be more than 100mV away from the ends of the compdac
    minimumCalFactor = calFactorTolerance;
    maximumCalFactor = 65535 - calFactorTolerance;

    sprintf(commentText, "    %s, MainDAC Code: 0x%X, Offset: %f V. ", DlogText, (point == AWGHSB_CAL_POINT_0) ? symmetryGainDacCodePoint0 : symmetryGainDacCodePoint1, residualErrorVoltage);
	localTestPassed &= tester->DLog(AWGHSBCAL_AUTONUM, commentText, tempCalFactor, minimumCalFactor, maximumCalFactor, U_HEX32, "", slot, pin); // OSI, SPR 117197, Chuck Brooks, 1/9/08

    sprintf(errText, "%s, last code tried: 0x%X ", DlogText, tempCalFactor);

// Dlog criteria from calFactorVoltageAccuracy to calFactorVoltageAccuracy*2.0
	localTestPassed &= tester->DLog(AWGHSBCAL_AUTONUM, errText, residualErrorVoltage, calFactorVoltageAccuracy * (-2.0), calFactorVoltageAccuracy * (2.0), U_mV, "", slot, pin); // OSI, SPR 117197, Chuck Brooks, 1/9/08

    return localTestPassed;
}

BOOL CharacterizeFullScaleVoltage (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_ATTENUATION_TYPE inputAttenuation, 
								   AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect, AWGHSB_CAL_POINT_TYPE point)
{
// 4-22-2007 Chuck Brooks SPR 112564  The setup sequence for this function, as it existed before this SPR, may produce transients 
// at a coax output that exceed the safe limit for an attached RF generator.  So, for coax outputs, when a load is detected, 
// the output attenuator is used to disconnect the coax output until the stimulus has been set to a safe value.
// Additionally, the main DAC codes at which all characterization is performed are reduced to limit the output 
// to safe levels on the 0dB and -3dB ranges.
	// Center Values and tolerances changed  under SPR 112267 by Chuck Brooks 2007-Jan-26
	// double nominal0dbCalFactorSingleEnded = 2.6;  // Volts FS terminated
	// double nominal0dbCalFactorDiferential = 5.2;  // Volts FS terminated
	// double calFactorTolerance = 0.2/5.2; // fraction of nominal
	double nominal0dbCalFactorSingleEnded = 2.565;  // Volts FS terminated
	double nominal0dbCalFactorDiferential = 5.13;  // Volts FS terminated
// 2/21/08 Chuck Brooks OSI SPR 117197:  To improve Cpks from a low of about 0.65:
// Relaxing calFactorTolerance from nominal * (0.27/5.13) (which evaluates to +/- 5.26%) to +/- ((nominal * 0.1) + 20 mV.)
// 3/5/08 Chuck Brooks SPR 118631: Further relaxing calFactorToleranceMultiplier from 0.1 to 0.15 to insure passing cal when the modulation input of 
// an Agilent E8267D generator is connected to a coax terminal of the AwgHsb.  The input resistance of these generators is spec'ed only as typical 
// and they have been observed as high as 63 Ohms.
	double calFactorToleranceMultiplier = 0.15; // fraction of nominal
	double calFactorToleranceOffset = 0.02; // 20 mV
	double measuredVoltage;
	double tempCalFactor;
	double nominalCalFactor;
	double minimumCalFactor;
	double maximumCalFactor;
	STEPREG compDacCodeP;
	STEPREG compDacCodeN;
	STEPREG Spr112564CodeChange = 0x4100;
	int fullScaleGainDacCodePoint0;
	int fullScaleGainDacCodePoint1;
	char commentText[256];
	BOOL TestDevelopmentMode; // From .var file
	BOOL LogRelayStates; // From .var file
    TestDevelopmentMode = tester->GetModeVarBool(TEST_DEVELOPMENT_MODE);
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

	// Retrieve current pattern gain
	StiAwgHsbBoard   *board = NULL;
	board = AwgHsbGetTestHeadBoard(slot);
	StiAwgHsbShadow	 *shadow = board->GetShadowPtr();
	double pattGainSave = shadow->GetPatternGain(pin);
    bool isRFGenIQLimit1V = board->IsRFGenIQLimit1V();

// Open the output attenuators of the coax outputs.
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
	WaitWithSlotWrite(20000, slot);
// Calculate the nominal cal factor value
	nominalCalFactor = (connect == AWGHSB_CONN_CAL_DIFF) ? nominal0dbCalFactorDiferential : nominal0dbCalFactorSingleEnded;
	// Correct for input attenuator setting
	nominalCalFactor = AttenuateValue(nominalCalFactor, inputAttenuation);
	// Correct for output attenuator setting
	nominalCalFactor = AttenuateValue(nominalCalFactor, outputAttenuation);
	// Correct for Gain DAC setting
	nominalCalFactor = nominalCalFactor * ((point == AWGHSB_CAL_POINT_0) ? (10.0 / 30.0) : 1.0);
	// Correct sign for negative output
	nominalCalFactor = nominalCalFactor * ((connect == AWGHSB_CONN_CAL_SE_N) ? -1.0 : 1.0);
// 2/21/08 Chuck Brooks OSI SPR 117197:  To improve Cpks from a low of about 0.65:
// Relaxing calFactorTolerance from nominal * (0.27/5.13) (which evaluates to +/- 5.26%) to +/- ((nominal * 0.1) + 20 mV.)
// Calculate the minimum cal factor value
	minimumCalFactor = nominalCalFactor * ((connect == AWGHSB_CONN_CAL_SE_N) ? (1 + calFactorToleranceMultiplier) : (1 - calFactorToleranceMultiplier));
	minimumCalFactor = minimumCalFactor - calFactorToleranceOffset;
// Calculate the maximum cal factor value
	maximumCalFactor = nominalCalFactor * ((connect == AWGHSB_CONN_CAL_SE_N) ? (1 - calFactorToleranceMultiplier) : (1 + calFactorToleranceMultiplier));
	maximumCalFactor = maximumCalFactor + calFactorToleranceOffset;
/// Get the gain DAC codes at which the full scale Voltage is to be characterized
// The codes come from an array that is initialized in the InitializeCalArrays function of the calibration class in /vobs/testscape/Source/IDrivers/AwgHsg/AwgHsbBoard.cpp
	fullScaleGainDacCodePoint0 = cal->GetCalFactorFullScaleGainDacCode(AWGHSB_CAL_POINT_0, slot);
	fullScaleGainDacCodePoint1 = cal->GetCalFactorFullScaleGainDacCode(AWGHSB_CAL_POINT_1, slot);
// Get the Comp DAC code(s) that characterization has determined correspond to the current Gain DAC setting and the current configuration.
	compDacCodeP = cal->GetTemporaryCalFactorSymmetryCompDacCode (pin, filter, inputAttenuation, outputAttenuation, AWGHSB_CONN_CAL_SE_P, point);
	compDacCodeN = cal->GetTemporaryCalFactorSymmetryCompDacCode (pin, filter, inputAttenuation, outputAttenuation, AWGHSB_CONN_CAL_SE_N, point);
// Set the Comp DAC(s).
	switch (connect) { 
	case AWGHSB_CONN_COAX_USER:
	case AWGHSB_CONN_COAX_SYS:
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
		break;
	case AWGHSB_CONN_CAL_SE_P:
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
		// The order of characterization is P, N, DIFF so when P is characterized there may not be any N comp DAC code stored.  
		// The P code is is used for both Comp DACs.  It is close enough to balance the "diff." amp output currents.
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeP); 
		break;
	default:
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeN);
		break;
	}
// Set the channel's offset source to ground
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
// Set the Gain DAC.
	int gainCode = (point == AWGHSB_CAL_POINT_0) ? fullScaleGainDacCodePoint0 : fullScaleGainDacCodePoint1;
	sprintf(commentText, "FS                  , gainCode Main DAC 0x%X ", gainCode);
	if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); 
	AwgHsbSetGain (slot, pin, gainCode);
	AwgHsbSetForceDacBits(slot, pin, 0x0000); // 0.0 Volts output
	WaitWithSlotWrite(20000, slot);
// 4-22-2007 Chuck Brooks SPR 112564 If characterizing a coax output, close the output attenuator
	if((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
	{
		AwgHsbSetAttenuation (slot, pin, (connect == AWGHSB_CONN_COAX_SYS) ? AWGHSB_ATTEN_SYS : AWGHSB_ATTEN_USER, outputAttenuation);
	}
	WaitWithSlotWrite(20000, slot);
// Set the Main DAC to + full-scale, 2's complement code 0x7FFF
// 4-22-2007 Chuck Brooks SPR 112564  The main DAC codes at which all characterization is performed are reduced to limit the output 
// to safe levels on the 0dB and -3dB ranges. 
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		// Set pattern gain to 0
		AwgHsbSetPatternGain(slot, pin, 0.0);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB); // assert maximum 18dB attenuation on - SPR170822
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);//AWGHSB_ATTEN_OPEN); 
	}
	AwgHsbSetForceDacBits(slot, pin, 0x7FFF - Spr112564CodeChange);
	WaitWithSlotWrite(20000, slot);
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"Before connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
		}
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation); 
		WaitWithSlotWrite(20000, slot);
		awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		ResetPatternGainIn64Steps(slot, pin, pattGainSave);
		WaitWithSlotWrite(50000, slot);
	}
// Measure the output Voltage and store it as tempCalFactor.
	if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
	g_dcv_meter->make_meter_measurement(tempCalFactor);
	tempCalFactor = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, tempCalFactor);
	sprintf(commentText, "FS                  , 1st meas, Main DAC 0x%X , Output: %f Volts", (0x7FFF - Spr112564CodeChange), tempCalFactor);
	if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/9/07
// Set the Main DAC to - full-scale, 2's complement code 0x8001
// 4-22-2007 Chuck Brooks SPR 112564  The main DAC codes at which all characterization is performed are reduced to limit the output 
// to safe levels on the 0dB and -3dB ranges. 
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		// Set pattern gain to 0
		AwgHsbSetPatternGain(slot, pin, 0.0);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB); // assert maximum 18dB attenuation on - SPR170822
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB);//AWGHSB_ATTEN_OPEN); 
	}
	AwgHsbSetForceDacBits(slot, pin, 0x8001 + Spr112564CodeChange);
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"Before connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
		}
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation); 
		WaitWithSlotWrite(20000, slot);
		awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		ResetPatternGainIn64Steps(slot, pin, pattGainSave);
		WaitWithSlotWrite(50000, slot);
	}
// Measure the output Voltage, subtract it from tempCalFactor, divide the result by 4.0.
// Note: Divide by 2.0 because the measured value is twice full scale, i.e. the difference between + full scale and - full scale.  
// Note: Divide by 2.0 because the value was measured unloaded and the cal factors are for a 50 Ohm load.
	if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
	g_dcv_meter->make_meter_measurement(measuredVoltage);
	measuredVoltage = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, measuredVoltage);
	sprintf(commentText, "FS                  , 2nd meas, Main DAC 0x%X , Output: %f Volts", (0x8001 + Spr112564CodeChange), measuredVoltage);
	if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/9/07
	tempCalFactor = (tempCalFactor - measuredVoltage) / 4.0;
// 4-22-2007 Chuck Brooks SPR 112564  The main DAC codes at which all characterization is performed are reduced to limit the output 
// to safe levels on the 0dB and -3dB ranges. 
	tempCalFactor = tempCalFactor * ((double)0x7FFF / ((double)0x7FFF - (double)Spr112564CodeChange));
// If tempCalFactor is valid, store tempCalFactor as FullScaleVoltagePoint(0 or 1 as applicable)
	if(tester->DLog(AWGHSBCAL_AUTONUM, DlogText, tempCalFactor, minimumCalFactor, maximumCalFactor, U_V, "", slot, pin)) // OSI, SPR 117197, Chuck Brooks, 1/9/08)
	{
		cal->SetTemporaryCalFactorFullScaleVoltage(pin, filter, inputAttenuation, outputAttenuation, connect, point, (float)(tempCalFactor));
		return TRUE;  //return success
	}
	return FALSE;  // return failure
}

BOOL CharacterizeOffsetVoltage (UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_FILTER filter, AWGHSB_ATTENUATION_TYPE inputAttenuation,
								AWGHSB_ATTENUATION_TYPE outputAttenuation, AWGHSB_CONN_TYPE connect, AWGHSB_CAL_POINT_TYPE point)
{
// 4-22-2007 Chuck Brooks SPR 112564 All Offset characterization changed to +/- 1.25 Volts, DAC codes 0xB74C and 48B4.
	double nominalFullScale0dbCalFactorPoint0 = -2.675;  // Volts into 50 Ohms single-ended
	double nominalFullScale0dbCalFactorPoint1 =  2.675;  // Volts into 50 Ohms single-ended
	double calFactorTolerance = 0.3;  // Volts
	double tempCalFactor;
	double tempOffset;
	double nominalCalFactor;
	double minimumCalFactor;
	double maximumCalFactor;
	char commentText[256];
	STEPREG compDacCodeP;
	STEPREG compDacCodeN;
	int offsetDacCodePoint0;
	int offsetDacCodePoint1;

	BOOL TestDevelopmentMode; // From .var file
	BOOL LogRelayStates; // From .var file
    TestDevelopmentMode = tester->GetModeVarBool(TEST_DEVELOPMENT_MODE);
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

	// Retrieve current pattern gain
	StiAwgHsbBoard   *board = NULL;
	board = AwgHsbGetTestHeadBoard(slot);
	StiAwgHsbShadow	 *shadow = board->GetShadowPtr();
	double pattGainSave = shadow->GetPatternGain(pin);
    bool isRFGenIQLimit1V = board->IsRFGenIQLimit1V();

// Open the output attenuators of the coax outputs.
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_OPEN);
	AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_USER, AWGHSB_ATTEN_OPEN);
	WaitWithSlotWrite(20000, slot);
// Get the offset DAC codes at which the offset Voltage is to be characterized
// The codes come from an array that is initialized in the InitializeCalArrays function of the calibration class in /vobs/testscape/Source/IDrivers/AwgHsg/AwgHsbBoard.cpp
	offsetDacCodePoint0 = cal->GetCalFactorOffsetOffsetDacCode(AWGHSB_CAL_POINT_0) + ((connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) ? 0x3000 : 0); // SPR 169084 - lower DAC codes for Vpp < 0.8V at SGU input
	offsetDacCodePoint1 = cal->GetCalFactorOffsetOffsetDacCode(AWGHSB_CAL_POINT_1) - ((connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) ? 0x3000 : 0);
// Calculate the nominal cal factor value
	nominalCalFactor = (point == AWGHSB_CAL_POINT_0) ? nominalFullScale0dbCalFactorPoint0 : nominalFullScale0dbCalFactorPoint1;
	// Correct the expected cal factor value for the DAC code used for characterization, which is not necessarily the full scale code.
	// The offset DAC is 16 bit offset binary. The nominal full scale offset voltage magnitudes represent approximately 32767 bits.
	// offsetDacCodePoint0 is near 0x0000, offsetDacCodePoint1 is near 65535.
	nominalCalFactor = nominalCalFactor * ((point == AWGHSB_CAL_POINT_0) ? ((32767.0 - ((double)offsetDacCodePoint0)) / 32767.0) : 
										   (((double)offsetDacCodePoint1) - 32767.0) / 32767.0);
// Calculate the minimum cal factor value
	minimumCalFactor = nominalCalFactor - calFactorTolerance;
// Calculate the maximum cal factor value
	maximumCalFactor = nominalCalFactor + calFactorTolerance;
// Set the channel's offset source to ground.
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
// Set the Gain DAC.
	AwgHsbSetGain (slot, pin, 0x03C);
// Set the Main DAC to mid-scale, 0x0000
	AwgHsbSetForceDacBits (slot, pin, 0x0000);
// Get the Comp DAC code(s) that characterization has determined correspond to the current Gain DAC setting and the current configuration.
	compDacCodeP = cal->GetTemporaryCalFactorSymmetryCompDacCode (pin, filter, inputAttenuation, outputAttenuation, AWGHSB_CONN_CAL_SE_P, AWGHSB_CAL_POINT_0);
	compDacCodeN = cal->GetTemporaryCalFactorSymmetryCompDacCode (pin, filter, inputAttenuation, outputAttenuation, AWGHSB_CONN_CAL_SE_N, AWGHSB_CAL_POINT_0);
// Set the Comp DAC(s).
	switch (connect) { 
	case AWGHSB_CONN_COAX_USER:
	case AWGHSB_CONN_COAX_SYS:
		compDacCodeP = cal->GetTemporaryCalFactorSymmetryCompDacCode (pin, filter, inputAttenuation, outputAttenuation, connect, AWGHSB_CAL_POINT_0);
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeN);
		break;
	case AWGHSB_CONN_CAL_SE_P:
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
		// The order of characterization is P, N, DIFF so when P Offset Voltage is characterized there may not be any N comp DAC code stored.  
		// The P code is is used for both Comp DACs.  It is close enough to balance the "diff." amp output currents.
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeP); 
		break;
	default: // connect == AWGHSB_CONN_CAL_SE_N:
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, compDacCodeP);
		AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, compDacCodeN);
		break;
	}
// 4-22-2007 Chuck Brooks SPR 112564 If characterizing a coax output, close the output attenuator
	if((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
	{
		AwgHsbSetAttenuation (slot, pin, (connect == AWGHSB_CONN_COAX_SYS) ? AWGHSB_ATTEN_SYS : AWGHSB_ATTEN_USER, outputAttenuation);
	}
	WaitWithSlotWrite(20000, slot);
// Measure the output Voltage with the system DMM and store the measured value as tempOffset.
	if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
	g_dcv_meter->make_meter_measurement(tempOffset);
	tempOffset = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, tempOffset);
	sprintf(commentText, "Offset              , Offset source = gnd, Output: %f Volts ", tempOffset);
	if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/9/07
// Set the channel's offset source to Offset DAC.
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		// Set pattern gain to 0
		AwgHsbSetPatternGain(slot, pin, 0.0);
		awghsb -> OpenRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822
		AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, AWGHSB_ATTEN_9DB); // assert maximum 18dB attenuation on - SPR170822 // assert maximum 18dB attenuation on - SPR170822
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, AWGHSB_ATTEN_9DB); 
	}
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_DAC, 0.0); // Force the offset DAC to 0V (discharging capacitors) and then connect local ground (physical relay to ground) - SPR170822

	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		if (DebugRelayStatesSysCoax)
		{
			tester->DLogTestMessage(1,"Before connect of the SWG"); 
			AwgHsbDumpAllRelaysInfo(slot, pin);
		}
		AwgHsbSetAttenuation(slot, pin, AWGHSB_ATTEN_IN, inputAttenuation);
		AwgHsbSetAttenuation (slot, pin, AWGHSB_ATTEN_SYS, outputAttenuation); 
	}
// Set the Offset DAC.
	AwgHsbSetOffsetDacBits(slot, pin, (point == AWGHSB_CAL_POINT_0) ? (STEPREG)offsetDacCodePoint0 : (STEPREG)offsetDacCodePoint1);
	WaitWithSlotWrite(20000, slot);
	if(connect == AWGHSB_CONN_COAX_SYS && isRFGenIQLimit1V) // SPR 169084 - SYS coax relay opened before setting DAC code then closed after to remove spike at SGU input
	{
		WaitWithSlotWrite(20000, slot);
		awghsb -> CloseRelay(slot, pin, AWGHSB_COAX_SEL_RLY, AWGHSB_COAX_SEL_RLY_SYS_OUT);
		ResetPatternGainIn64Steps(slot, pin, pattGainSave);
		WaitWithSlotWrite(50000, slot);
	}
// Measure the output Voltage with the system DMM and store the measured value as tempCalFactor.
	if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
	g_dcv_meter->make_meter_measurement(tempCalFactor);
	tempCalFactor = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, tempCalFactor);
	sprintf(commentText, "Offset              , Offset source = DAC, Offset DAC Code: 0x%X, Output: %f Volts ", (point == AWGHSB_CAL_POINT_0) ? offsetDacCodePoint0 : offsetDacCodePoint1, tempCalFactor );
	if (TestDevelopmentMode)tester->DLogTestMessage(1,commentText); // Datalog update for OSI, SPR 117197, Chuck Brooks, 12/9/07
// Subtract tempOffset from offsetVoltage
	tempCalFactor = tempCalFactor - tempOffset;
// Correct for measurement into open circuit instead of 50 Ohms
	tempCalFactor = tempCalFactor / 2.0;
// If tempCalFactor is valid, store tempCalFactor and return success
	sprintf(commentText, "%s, P: %d, N: %d ", DlogText, compDacCodeP, compDacCodeN);
	if(tester->DLog(AWGHSBCAL_AUTONUM, commentText, tempCalFactor, minimumCalFactor, maximumCalFactor, U_V, "", slot, pin)) // OSI, SPR 117197, Chuck Brooks, 1/9/08)
	{
		cal->SetTemporaryCalFactorOffsetVoltage(pin, outputAttenuation, connect, point, (float)(tempCalFactor));
		return TRUE;  //return success
	}
	return FALSE;  // return failure
}

BOOL CharacterizeDcVoltage(UINT slot, UINT pin, StiAwgHsbCalibration *cal, char *DlogText, AWGHSB_ATTENUATION_TYPE outputAttenuation, 
							AWGHSB_CONN_TYPE connect, AWGHSB_CAL_POINT_TYPE point)
{
// 4/26/07 Change DC mode cal points to 2.5 Volts nominal to avoid non-linear region.
	double nominal0dbCalFactorPoint0 = 5.00;  // Volts
	double nominal0dbCalFactorPoint1 = -5.00;  // Volts
	double calFactorTolerance0db_Low =(point == AWGHSB_CAL_POINT_0) ?  0.4 : 0.3;  // Volts
	double calFactorTolerance0db_High =(point == AWGHSB_CAL_POINT_0) ?  0.3 : 0.4;  // Volts
	double tempCalFactor;
	double nominalCalFactor;
	double calFactorTolerance_Low, calFactorTolerance_High ;
	double minimumCalFactor;
	double maximumCalFactor;
	int compDacCodePoint0;
	int compDacCodePoint1;

	BOOL LogRelayStates; // From .var file
    LogRelayStates = tester->GetModeVarBool(LOG_RELAY_STATES);

// 4-22-2007 Chuck Brooks SPR 112564 If characterizing a coax output, then copy the SE-P cal factors.  The DC Voltage characterization was
// a placeholder anyway; the AWGHSB does not support DC Voltage mode at the coax outputs.
	if((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
	{
		tempCalFactor = cal->GetTemporaryCalFactorOffsetVoltage (pin, outputAttenuation, connect, point);
		cal->SetTemporaryCalFactorDcVoltage (pin, outputAttenuation, connect, point, (float)(tempCalFactor));
		return TRUE;  //return success
	}
// Note that DC Voltage characterization only runs when the 50 MHz filter and 0 dB input attenuation are programmed.
// Note that The input attenuation setting is overridden during DC Voltage characterization, and set to AWGHSB_ATTEN_OPEN

// Calculate the nominal cal factor value
	nominalCalFactor = AttenuateValue(((point == AWGHSB_CAL_POINT_0) ? nominal0dbCalFactorPoint0 : nominal0dbCalFactorPoint1), outputAttenuation);
// Calculate the cal factor tolerance
	calFactorTolerance_Low =  AttenuateValue(calFactorTolerance0db_Low, outputAttenuation);
	calFactorTolerance_High = AttenuateValue(calFactorTolerance0db_High, outputAttenuation);
// Calculate the minimum cal factor value
	minimumCalFactor = nominalCalFactor - calFactorTolerance_Low;
// Calculate the maximum cal factor value
	maximumCalFactor = nominalCalFactor + calFactorTolerance_High;
// Get the comp DAC codes at which the DC Voltage is to be characterized
// The codes come from an array that is initialized in the InitializeCalArrays function of the calibration class in /vobs/testscape/Source/IDrivers/AwgHsg/AwgHsbBoard.cpp
	compDacCodePoint0 = cal->GetCalFactorDcCompDacCode(AWGHSB_CAL_POINT_0);
	compDacCodePoint1 = cal->GetCalFactorDcCompDacCode(AWGHSB_CAL_POINT_1);
// Set the channel's offset source to ground
	AwgHsbSetOffsetReference(slot, pin, AWGHSB_OFFSET_GND, 0.0);
// Set the Main DAC to 0 Volts at the relevant output: for AWGHSB_CONN_CAL_SE_P: 0x8001, for AWGHSB_CONN_CAL_SE_N: 0x7FFF
	AwgHsbSetForceDacBits(slot, pin, ((connect == AWGHSB_CONN_CAL_SE_P) ? 0x8001 : 0x7FFF)); //This is now irrelevant because the input attenuator is open
// Set the Gain DAC to minimum, 0x000
	AwgHsbSetGain(slot, pin, 0x000);   //This is now irrelevant because the input attenuator is open
// Set the Comp DACs.
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_P, ((point == AWGHSB_CAL_POINT_0) ? (STEPREG)compDacCodePoint0 : (STEPREG)compDacCodePoint1));
	AwgHsbSetCompensationDacBits(slot, pin, AWGHSB_COMPDAC_N, ((point == AWGHSB_CAL_POINT_0) ? (STEPREG)compDacCodePoint0 : (STEPREG)compDacCodePoint1));
	WaitWithSlotWrite(50000, slot);
// Measure the output Voltage with the system DMM and store the measured value as tempCalFactor.
	if(LogRelayStates) AwgHsbDumpAllRelaysInfo(slot, pin);
	g_dcv_meter->make_meter_measurement(tempCalFactor);
	tempCalFactor = CorrectMeasuredOutputVoltageForLoadResistance(pin, cal, connect, tempCalFactor);
// If tempCalFactor is valid, store tempCalFactor and return success
	if(tester->DLog(AWGHSBCAL_AUTONUM, DlogText, tempCalFactor, minimumCalFactor, maximumCalFactor, U_V, "", slot, pin)) // OSI, SPR 117197, Chuck Brooks, 1/9/08)
	{
		cal->SetTemporaryCalFactorDcVoltage(pin, outputAttenuation, connect, point, (float)(tempCalFactor));
		return TRUE;  //return success
	}
	return FALSE;  // return failure
}

double AttenuateValue(double value, AWGHSB_ATTENUATION_TYPE attenuation)
{
	switch (attenuation) {
	case AWGHSB_ATTEN_0DB:
		return value;
		break;
	case AWGHSB_ATTEN_3DB:
		return value * pow(10.0, -3.0/20.0);
		break;
	case AWGHSB_ATTEN_6DB:
		return value * pow(10.0, -6.0/20.0);
		break;
	case AWGHSB_ATTEN_9DB:
		return value * pow(10.0, -9.0/20.0);
		break;
	default:
		return value;
		break;
	}
}

double Interpolate(double inval, double inCoef0, double inCoef1, double outCoef0, double outCoef1)
{
	double inOffset = inCoef0;
	double outOffset = outCoef0;
	double inSpan = inCoef1 - inCoef0;
	double outSpan = outCoef1 - outCoef0;
	return outOffset + ((inval - inOffset) * (outSpan / inSpan));
}

double CorrectMeasuredOutputVoltageForLoadResistance(UINT pin, StiAwgHsbCalibration *cal, AWGHSB_CONN_TYPE connect, double measuredOutputVoltage)
{
	if ((connect == AWGHSB_CONN_COAX_SYS) || (connect == AWGHSB_CONN_COAX_USER))
	{
		if (cal->GetCoaxOutputIsTerminated(pin, connect))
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
// SPR 169084 - need to remove residual charge on abus if Xseries tester
// This routine reduces transients from occuring at the SGU inputs when connecting the Xseries PMU (OVI) to the cal bus. 
// It connects the PMU to the analog bus to drain residual charge before connecting the AWG to the cal bus.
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

// SPR 171051 - used in the sequence: SYS coax relay opened, pattern gain set to 0 before setting gain and/or DAC codes then SYS coax relay closed and pattern gain restored to remove spike at SGU input
void ResetPatternGainIn64Steps(UINT slot, UINT pin, double pattGainSave)
{
	// Reset pattern gain in 64 steps
	double steps = 64;
	double delta = pattGainSave/steps;
	double gainv = 0.0;
	for(int i = 0;i<steps;i++)
	{
		gainv += delta;
		AwgHsbSetPatternGain(slot, pin, gainv);
		WaitWithSlotWrite(1, slot); 
	}
	AwgHsbSetPatternGain(slot, pin, pattGainSave);
	WaitWithSlotWrite(1, slot); 
}

