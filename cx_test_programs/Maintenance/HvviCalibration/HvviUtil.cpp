/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "LbSupport.h"
#include "HvviCalibration.h"
#include "dmm/diag/DMMDiag.h"
#include "Hvvi/HvviIDriver.h"

#include "Sba/SbaIDriver.h"
#include "PhxXAdapterUtils.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include <diagCriteria.hxx>

using namespace LTXC;
using namespace UTL;
using namespace DCV;

extern bool g_sysPhx;

static UTL::PinM Dmm_Pin;
static bool is_Dmm_HP3458A = false;
static bool is_Dmm_HP34401A = false;

//	#define COMPARE_DCV_METER_MAN // uncomment to compare the original HP meter api values to the generic meter

static int g_meterInitialized = 0;

static const char * g_rangeStrings[] =
{
"VRange 100",
"VRange X50 Pos Modulation",
"VRange X50 Neg Modulation",
"VRange X5  Pos Modulation",
"VRange X5  Neg Modulation",
"VRange 50",
"VRange 25",
"VRange 10",
"VRange 5",
"VRange 2.5",
"IRange 0.5",
"IRange 0.05",
"IRange 0.005",
"IRange 0.0005",
"IRange 0.00005",
"IRange 0.000005"
};

static const char * g_railsStrings[] =
{
"Power rails: +120V,-60V",
"Power rails: +60V,-120V",
"Power rails: +60V,-60V",
"Power rails: +120V,-120V"
};

const char* GetRailsString (HVVI_POWER_RAIL rail)
{
    if (rail < HVVI_RAIL_MAX)
        return g_railsStrings[rail];
    return NULL;
}

double CalculateGain (double range, double averageDiff)
{
    double gain = 1.0;
		// TODO:  this is a bug:  it should not set gain to 1.0 (a passing value)
		// if max-min = 0!
    if (averageDiff != 0)
	gain = range / averageDiff;
    return gain;
}

static int InitializeMeter (void)
{
	int	retVal = 0;
    DiagCriteriaFlt dlogF;

	// Initialize DMM HP34401A
	Dmm_Pin = PinML("ALL_DMM34401A")[0];
	if ( (Dmm_Pin.Valid()) && ((Dmm_Pin.GetSlotNumber() == 208) || (Dmm_Pin.GetSlotNumber() == 210)) )
	{
	    DMM.Initialize(Dmm_Pin);
	    dlogF.printf("System meter (HP34401A) initialized successfully.\n");
	    is_Dmm_HP34401A = true;
            if (DMMDIAG.UsingRearTerminals(Dmm_Pin, false)) // check the rear terminal input mode
            {
            	retVal = 1;
            }
            else
            	retVal = -1;
	}
	// Initialize DMM HP3458A
	else
	{
	Dmm_Pin = PinML("ALL_DMM3458A")[0];
	if ( (Dmm_Pin.Valid()) && ((Dmm_Pin.GetSlotNumber() == 208) || (Dmm_Pin.GetSlotNumber() == 210)) )
	{
		DMM.Initialize(Dmm_Pin);
        dlogF.printf("System meter (HP3458A) initialized successfully.\n");
		is_Dmm_HP3458A = true;
        if (DMMDIAG.UsingRearTerminals(Dmm_Pin, false)) // check the rear terminal input mode
        {
		// Set DMM config
    		// PRESET NORM is optimized for remote operation
    		DMMDIAG.WriteString(Dmm_Pin, "PRESET NORM\n");
            // INBUF ON is optimized for remote operation
            DMMDIAG.WriteString(Dmm_Pin, "INBUF ON\n"); // enable input buffer
    		// enable EOI (End Or Identify) function
    		// required - the HP3458A is not responsive to read commands without this
    		DMMDIAG.WriteString(Dmm_Pin, "END ALWAYS\n");
    		// not required, but insures that minimal numeric information is sent
    		// the alternative is ALPHA which sends longer messages which must be parsed
    		DMMDIAG.WriteString(Dmm_Pin, "QFORMAT NORM\n");
    		// set up single trgger with no read buffer
    		// note: SYN refers to synchronized - this will trigger on a read
			DMMDIAG.WriteString(Dmm_Pin, "TARM AUTO; TRIG SYN; NRDGS 1, AUTO\n"); // auto synchronous
    		// set voltage measure mode
    		DMM.SetMeasureMode(Dmm_Pin, DMM_MODE_MEASURE_V);
    		// set voltage range
    		DMMDIAG.SetMeasureRange(Dmm_Pin, 10.0);
    		// set NPLC
    		DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, 1.0);
    		// set number of digits
    		DMMDIAG.WriteString(Dmm_Pin, "NDIG 8\n");
            // Display Off
    		DMMDIAG.DisplayOff(Dmm_Pin, true,"Display Off");
	        WaitmSec(2000); // wait 2 sec
        	retVal = 1;
        }
        else
        	retVal = -1;
	}

		// Initialize other DMM
		else
		{
			Dmm_Pin = PinML("ALL_dmm")[0];
			if ( (Dmm_Pin.Valid()) && ((Dmm_Pin.GetSlotNumber() == 208) || (Dmm_Pin.GetSlotNumber() == 210)) )
			{
				DMM.Initialize(Dmm_Pin);
		        dlogF.printf("System meter initialized successfully.\n");
	            if (DMMDIAG.UsingRearTerminals(Dmm_Pin, false)) // check the rear terminal input mode
	            {
	            	retVal = 1;
	            }
	            else
	            	retVal = -1;
			}
		}
	}

	g_meterInitialized = retVal;
	return retVal;
}

double MeterMeasureVoltage (HVVI_RANGES range, double nplc)
{
    double value = INVALID_FLOAT;
    double m_range, resolution, m_nplc;
    bool valid = false;

    switch (range)
    {
    case HVVI_RANGE_100V:
    case HVVI_RANGE_X50_MOD_POS:
    case HVVI_RANGE_X50_MOD_NEG:
    case HVVI_RANGE_50V:
    case HVVI_RANGE_25V:
    	m_range = 100;
    	resolution = 0.001;
    	m_nplc = 0.3;
    	valid = true;
	    break;
    case HVVI_RANGE_X5_MOD_POS:
    case HVVI_RANGE_X5_MOD_NEG:
    case HVVI_RANGE_10V:
    case HVVI_RANGE_5V:
    case HVVI_RANGE_2P5V:
    	m_range = 10;
    	resolution = 0.0001;
    	m_nplc = 0.5;
    	valid = true;
	    break;
    case HVVI_RANGE_500MA:
    case HVVI_RANGE_50MA:
    case HVVI_RANGE_5MA:
    case HVVI_RANGE_500UA:
    case HVVI_RANGE_50UA:
	case HVVI_RANGE_5UA:
	case HVVI_RANGE_AUTO:
	case HVVI_RANGE_NO_CHANGE:
	    break;
    }

	if (valid)
	{
		// configure DMM
		DMMDIAG.SetVoltageConfig(Dmm_Pin, m_range, resolution);
		if (is_Dmm_HP3458A)
		{
			if (nplc == 0.0)
				nplc = m_nplc;
	    	DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, nplc);
		}
		value = DMMDIAG.Measure(Dmm_Pin, value);

#ifdef COMPARE_DCV_METER_MAN
		if (is_Dmm_HP34401A)
		{
			double value1 = INVALID_FLOAT;
            value1 = meterMan->MeasureVoltageDC34401A(METER_BOX, m_range, resolution);
			double percent = (value1 - value)/value1;
			cout << (fabs(percent) > 0.1 ? "****** " : "       ");
			cout <<"Meter Man: "<< value1<<" \tGeneric Meter: "<< value <<"\t error %: "<< percent <<endl;
		}
#endif
	}
	return value;
}

void MeterSetVoltageRange(HVVI_RANGES range, double nplc)
{
    double m_range, resolution, m_nplc;
    bool valid = false;

    switch (range)
    {
    case HVVI_RANGE_100V:
    case HVVI_RANGE_X50_MOD_POS:
    case HVVI_RANGE_X50_MOD_NEG:
    case HVVI_RANGE_50V:
    case HVVI_RANGE_25V:
    	m_range = 100;
    	resolution = 0.001;
    	m_nplc = 0.3;
    	valid = true;
	    break;
    case HVVI_RANGE_X5_MOD_POS:
    case HVVI_RANGE_X5_MOD_NEG:
    case HVVI_RANGE_10V:
    case HVVI_RANGE_5V:
    case HVVI_RANGE_2P5V:
    	m_range = 10;
    	resolution = 0.0001;
    	m_nplc = 0.5;
    	valid = true;
	    break;
    case HVVI_RANGE_500MA:
    case HVVI_RANGE_50MA:
    case HVVI_RANGE_5MA:
    case HVVI_RANGE_500UA:
    case HVVI_RANGE_50UA:
	case HVVI_RANGE_5UA:
	case HVVI_RANGE_AUTO:
	case HVVI_RANGE_NO_CHANGE:
	    break;
    }

	if (valid)
	{
		// configure DMM
		DMMDIAG.SetVoltageConfig(Dmm_Pin, m_range, resolution);
		if (is_Dmm_HP3458A)
		{
			if (nplc == 0.0)
				nplc = m_nplc;
	    	DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, nplc);
		}

	}
	return ;
}

double MeterMeasureCurrent (HVVI_RANGES range, double nplc)
{
	double value = INVALID_FLOAT;
    double m_range, resolution, m_nplc;
    bool valid = false;

    switch (range)
    {
	case HVVI_RANGE_5UA:
		if (is_Dmm_HP3458A)
		{
			m_range = 1e-5;
			resolution = 0.00000001;
		}
		else
		{
			m_range = 10e-3;
			resolution = 0.00000001;
		}
    	m_nplc = 0.7;
    	valid = true;
	    break;
    case HVVI_RANGE_50UA:
		if (is_Dmm_HP3458A)
		{
			m_range = 1e-4;
			resolution = 0.00000001;
		}
		else
		{
			m_range = 10e-3;
			resolution = 0.00000001;
		}
    	m_nplc = 0.7;
    	valid = true;
	    break;
    case HVVI_RANGE_500UA:
    	/* 10mA Rng High Res 6.5 */
		if (is_Dmm_HP3458A)
		{
			m_range = 1e-3;
			resolution = 0.00000001;
		}
		else
		{
			m_range = 10e-3;
			resolution = 0.00000001;
		}
    	m_nplc = 0.7;
    	valid = true;
	    break;
    case HVVI_RANGE_5MA:
    	/* 10mA Rng Mid Res 6.5 */
    	m_range = 10e-3;
    	resolution = 0.00000001;
    	m_nplc = 0.5;
    	valid = true;
        break;
    case HVVI_RANGE_50MA:
		/* 100mA Rng Mid Res 5.5 */
    	m_range = 100e-3;
    	resolution = 0.000001;
    	m_nplc = 0.5;
    	valid = true;
	    break;
    case HVVI_RANGE_500MA:
    	/* 1A Rng Mid Res 5.5 */
    	m_range = 100e-3 ; // 1.0
    	resolution = 0.00001;
    	m_nplc = 0.5;
    	valid = true;
	    break;
    case HVVI_RANGE_100V:
    case HVVI_RANGE_X50_MOD_POS:
    case HVVI_RANGE_X50_MOD_NEG:
    case HVVI_RANGE_50V:
    case HVVI_RANGE_25V:
    case HVVI_RANGE_X5_MOD_POS:
    case HVVI_RANGE_X5_MOD_NEG:
    case HVVI_RANGE_10V:
    case HVVI_RANGE_5V:
    case HVVI_RANGE_2P5V:
	case HVVI_RANGE_AUTO:
	case HVVI_RANGE_NO_CHANGE:
	    break;
    }

	if (valid)
	{
		// configure DMM for DC current measurements
		DMMDIAG.SetCurrentConfig(Dmm_Pin, m_range, resolution);
		if (is_Dmm_HP3458A)
		{
			if (nplc == 0.0)
				nplc = m_nplc;
			DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_I, nplc);
		}
		value = DMMDIAG.Measure(Dmm_Pin, value);

#ifdef COMPARE_DCV_METER_MAN
		if (is_Dmm_HP34401A)
		{
			double value1 = INVALID_FLOAT;
            value1 = meterMan->MeasureCurrentDC34401A(METER_BOX, m_range, resolution);
			double percent = (value1 - value)/value1;
			cout << (fabs(percent) > 0.1 ? "****** " : "       ");
			cout <<"Meter Man: "<< value1<<" \tGeneric Meter: "<< value <<"\t error %: "<< percent <<endl;
		}
#endif
	}
	return value;
}

const char* GetRangeString (HVVI_RANGES range)
{
    if (range < HVVI_RANGE_AUTO)
        return g_rangeStrings[range];
    return NULL;
}

void ConnectVCalRelayToMeter (UINT slot, UINT pin)
{
    BOOL gatedOn = hvvi->IsGatedOn(slot, pin);

    if (gatedOn)
		hvvi->GateOff(slot, pin);
	hvvi->WaitWithSlotWrite(1000 * 3, slot);

	// connect DMM to CalBus for voltage measurements
	if (!g_sysPhx) //x-series
		sba->ConnectDVMVoltage(slot); // using relay Connect of force Hi and Low
	else //phx system
	{
	 	UINT thctlSlot = (slot < 32) ? 30 : 62;
		SYSTEMDIAG.SetRelay(thctlSlot, "R_BHF_DHF", true); // K3
		SYSTEMDIAG.SetRelay(thctlSlot, "R_BLF_DLF", true); // K2
	}

    hvvi->SetRelays(slot, pin, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
	if (g_sysPhx) //phx system
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, true, false, false); // connect CalBus BHF and BLF (CPIxp FPGA)
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
    if (gatedOn)
		hvvi->GateOn(slot, pin);
}

void ConnectICalRelayToMeter (UINT slot, UINT pin)
{
    BOOL gatedOn = hvvi->IsGatedOn(slot, pin);

    if (gatedOn)
		hvvi->GateOff(slot, pin);
	hvvi->WaitWithSlotWrite(1000 * 3, slot);

	// connect DMM to CalBus for current measurements
	if (!g_sysPhx) //x-series
		sba->ConnectDVMCurrent(slot); // using relay Connect of force Hi and Low
	else //phx system
	{
	 	UINT thctlSlot = (slot < 32) ? 30 : 62;
		SYSTEMDIAG.SetRelay(thctlSlot, "R_BHF_DHI", true); // K4
		SYSTEMDIAG.SetRelay(thctlSlot, "R_BLF_DLF", true); // K2
//		SYSTEMDIAG.SetRelay(thctlSlot, "R_BHG_DHG", true); // K1
	}

    hvvi->SetRelays(slot, pin, HVVI_RELAY_CLOSE, HVVI_RELAY_CALIBRATION);
	if (g_sysPhx) //phx system
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, true, false, true, false, false); // connect CalBus BHF and BLF (CPIxp FPGA)
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
    if (gatedOn)
		hvvi->GateOn(slot, pin);
}

void OpenCalRelay (UINT slot, UINT pin)
{
    BOOL gatedOn = hvvi->IsGatedOn(slot, pin);

    if (gatedOn)
		hvvi->GateOff(slot, pin);
	hvvi->WaitWithSlotWrite(1000 * 3, slot);

	hvvi->SetRelays(slot, pin, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
	if (g_sysPhx) //phx system
	    PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // disconnect CalBus (CPIxp FPGA)

	// disconnect DMM from CalBus
	if (!g_sysPhx) //x-series
		sba->DisconnectDVM();
	else //phx system
	{
	 	UINT thctlSlot = (slot < 32) ? 30 : 62;
		SYSTEMDIAG.SetRelay(thctlSlot, "R_BHF_DHF", false); // K3
		SYSTEMDIAG.SetRelay(thctlSlot, "R_BHF_DHI", false); // K4
		SYSTEMDIAG.SetRelay(thctlSlot, "R_BLF_DLF", false); // K2
//		SYSTEMDIAG.SetRelay(thctlSlot, "R_BHG_DHG", false); // K1
	}
	hvvi->WaitWithSlotWrite(1000 * 1, slot);
    if (gatedOn)
		hvvi->GateOn(slot, pin);
}

#define SHORT_THRESHOLD 8.0
static BOOL AmplifierShort(UINT slot) 
{
    BOOL passFlag = TRUE;
	hvvi->WaitWithSlotWrite(1000 * 100, slot);
    for (UINT i = 1 ; i <= HVVI_PINS ; i++)
    {
        double volts = hvvi->MeasureVoltage(slot, i, HVVI_RANGE_100V);
        passFlag &= tester->DLog (abs(AUTONUM), "Amplifier Short Detection", volts, -SHORT_THRESHOLD, SHORT_THRESHOLD,  U_V, NULL, slot, i);
		hvvi->WaitWithSlotWrite(1000 * 1, slot);
    }
    return !passFlag;
}

bool InitializeCal (UINT slot)
{
	StiFlashHeader	eeprom; 
	g_passFlag = true;

	tester->DLogTestTitle("Initialize HVVI Calibration");

	hvvi->BoardInit( slot);

	if (tester->IsEmulating())
		return false;

	while (InitializeMeter() != 1)
	{
		if (g_meterInitialized != 1)
		{
			const char* msgDVMNotFound = "Digital Volt Meter not found on GPIB.\nCalibration cannot continue until the DVM is attached to GPIB.\nAttach DVM to continue.";
			const char* msgDVMFrontTerminals = "DVM Front Terminals Connected.\nCalibration cannot continue until rear terminals are connected.\nConnect rear terminals to continue.";
			int prompt = PBR_OK;
			if (g_meterInitialized == -1) 
				prompt = tester->PromptBox(msgDVMFrontTerminals,PB_OKCANCEL);
			else
				prompt = tester->PromptBox(msgDVMNotFound,PB_OKCANCEL);
			if (prompt == PBR_CANCEL)
				return false;
		}
	}

	// Check high voltage
    if (! hvvi->IsHighPowerOn(slot))
    {
		tester->DLogFailMessage(slot, 0, AUTONUM,"HVVI High Voltage Supply is Off",	"Calibration requires High Power");
        return false;
    }

    tester->SetBin(1);
    tester->DisqualifyBin(1);

    if (!g_sysPhx) //x-series
    	hvvi->ReadEEPromHeader(slot,eeprom);
    else //phx system
    {
 		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		const Core::InstrumentId &instrId(instr->getId());

		eeprom.SetPartNumber   (instrId.partNum().c_str());
		eeprom.SetBoardVersion (instrId.variationId().c_str());
		eeprom.SetBoardRevision(instrId.revisionId().c_str());
		eeprom.SetSerialNumber (instrId.serialNum().c_str());
    }
	LbLogHeader(slot, "HVVI", eeprom);

    if (AmplifierShort(slot))
    {
		tester->DLogFailMessage(slot, 0, AUTONUM,"HVVI Amplifier Short detected", "Aborting to avoid system damage");
        return false;
    }

    StiHvviBoard* viBoard = (StiHvviBoard*) hvvi->GetBoard(slot);
    if (viBoard)
    	viBoard->SetCalibrated(CCV_NOT_RUN);

    return true;
}

static bool RelayStatus(UINT slot) 
{
    //cannot be specific to xseries testers
    //Should this be implemented for phx and xseries
    bool passFlag = true;

    if (!g_sysPhx)//x-series
    {
        UINT sbaSlot = SbaSlotForCageSlot(slot);
        STEPREG reg;
        sba->ReadRegister (sbaSlot, BUS_RELAY_CONTROL, &reg);
        passFlag &= tester->DLog (AUTONUM, "Sba DVM Relays Status",     reg, 0xFFFF, 0xFFFF, U_HEX16, NULL, slot, TR_NO_INT);
        sba->ReadRegister (sbaSlot, MEASURE_RELAY_CONTROL, &reg);
        passFlag &= tester->DLog (AUTONUM, "Sba Measure Relays Status", reg, 0x000F, 0xFFFF, U_HEX16, NULL, slot, TR_NO_INT);
    }
    else //phx system
    {
     	UINT thctlSlot = (slot < 32) ? 30 : 62;
     	UINT reg;

        reg = PhxXAdapterUtils::PhxReadReg(0x40c, thctlSlot, 2) & 0x55555; // TH_DC_DMM: K46,K45,K3,K2,K42,K43,K4,K1,K41,K44
        passFlag &= tester->DLog (AUTONUM, "THCTL DVM Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x410, thctlSlot, 2) & 0x15555; // TH_DC_GLBL: K27,K28,K29,K23,K19,K22,K26,K24,K25
        passFlag &= tester->DLog (AUTONUM, "THCTL Cal Bus Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x414, thctlSlot, 2) & 0x55555; // TH_DC_ABUS: K39,K34,K35,K38,K36,K37,K30,K31,K32
        passFlag &= tester->DLog (AUTONUM, "THCTL Analog Bus Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x418, thctlSlot, 2) & 0x1444; // TH_DC_VSRC: K48,K14,K12,K15
        passFlag &= tester->DLog (AUTONUM, "THCTL Voltage Source Relays 1 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x464, thctlSlot, 2) & 0x6000000; // TH_DC_S4CSR: K9,K11
        passFlag &= tester->DLog (AUTONUM, "THCTL Voltage Source Relays 2 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x41C, thctlSlot, 2) & 0x4; // TH_DC_ISRC: K16
        passFlag &= tester->DLog (AUTONUM, "THCTL Current Source Relays 1 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x434, thctlSlot, 2) & 0x1c000000; // TH_DC_S1CSR: K17,VHS_I,VHF_I
        passFlag &= tester->DLog (AUTONUM, "THCTL Current Source Relays 2 Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x420, thctlSlot, 2) & 0x155; // TH_DC_REFR: K18,K51,K20,K21,K50
        passFlag &= tester->DLog (AUTONUM, "THCTL Reference Resistors Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x424, thctlSlot, 2) & 0x155; // TH_DC_VMTR: K5,K47,K6,K8,K7
        passFlag &= tester->DLog (AUTONUM, "THCTL Voltmeter Relays Status", reg, 0, 0, U_HEX16, 0, thctlSlot, 0);
        reg = PhxXAdapterUtils::PhxReadReg(0x104, slot, 1) & 0xf155; // CPIxp: XCAL_CSR: KB3,KB4,KB5,KB2,KB1,KB6,KB7,KB9,KB8
        passFlag &= tester->DLog (AUTONUM, "HVVIx (CPIxp) Cal and Analog Bus Relays Status", reg, 0, 0, U_HEX16, 0, slot, 0);
    }
    return passFlag;
}

CCV_STATE CleanupCal (UINT slot)
{
    BOOL sleazy = FALSE;  // Temporary
    tester->DLogTestTitle("Calibration Cleanup");

//  hvvi->BoardInit( slot);
	HvviConnectLocalGroundSense (slot, HVVI_RELAY_OPEN);
    g_passFlag &= RelayStatus(slot);

    CCV_STATE retVal = g_passFlag ? CCV_PASSED : CCV_FAILED;

    if (g_passFlag)
    {
        if (! tester->IsSequenceEnabled("CMR"))
            retVal = CCV_INCOMPLETE;
        if (! tester->IsSequenceEnabled("ForceVoltage"))
            retVal = CCV_INCOMPLETE;

        if (! tester->IsSequenceEnabled("ForceCurrent"))
            retVal = CCV_INCOMPLETE;

        if ( ! sleazy )  //Temporary, delete this after debug  ???
        {
            if (! tester->IsSequenceEnabled("ForceSmallCurrent"))
                retVal = CCV_INCOMPLETE;
        }
        if (! tester->IsSequenceEnabled("MeasureVoltage"))
            retVal = CCV_INCOMPLETE;
        if (! tester->IsSequenceEnabled("MeasureCurrent"))
            retVal = CCV_INCOMPLETE;

        if ( ! sleazy )  // Temporary
        {
            if (! tester->IsSequenceEnabled("MeasureSmallCurrent"))
                retVal = CCV_INCOMPLETE;
        }
    }
    return retVal;
}

DcvMeter::Measure_Range getDmmRange    (HVVI_RANGES hvviRange)
{
	DcvMeter::Measure_Range dmmRange = DcvMeter::DCVM_NULL_RANGE;
    switch (hvviRange)
    {
    case HVVI_RANGE_100V:
    case HVVI_RANGE_X50_MOD_POS:
    case HVVI_RANGE_X50_MOD_NEG:
    case HVVI_RANGE_50V:
    case HVVI_RANGE_25V:
    	dmmRange = DcvMeter::DCVM_100_V;
	    break;
    case HVVI_RANGE_X5_MOD_POS:
    case HVVI_RANGE_X5_MOD_NEG:
    case HVVI_RANGE_10V:
    case HVVI_RANGE_5V:
    case HVVI_RANGE_2P5V:
    	dmmRange = DcvMeter::DCVM_10_V;
	    break;
    case HVVI_RANGE_500MA:
    	dmmRange = DcvMeter::DCVM_1_I;
    	break;
    case HVVI_RANGE_50MA:
    	dmmRange = DcvMeter::DCVM_100_MILLI_I;
    	break;
    case HVVI_RANGE_5MA:
    	dmmRange = DcvMeter::DCVM_10_MILLI_I;
    	break;
    case HVVI_RANGE_500UA:
    	dmmRange = DcvMeter::DCVM_1_MILLI_I;
    	break;
    case HVVI_RANGE_50UA:
    	dmmRange = DcvMeter::DCVM_100_MICRO_I;
    	break;
	case HVVI_RANGE_5UA:
    	dmmRange = DcvMeter::DCVM_10_MICRO_I;
    	break;
	case HVVI_RANGE_AUTO:
	case HVVI_RANGE_NO_CHANGE:
	    break;
    }
	return dmmRange;
}

void ConfigMeterMeasureVoltage   (HVVI_RANGES range, double nplc)
{
    double m_range, resolution, m_nplc;
    bool valid = false;

    switch (range)
    {
    case HVVI_RANGE_100V:
    case HVVI_RANGE_X50_MOD_POS:
    case HVVI_RANGE_X50_MOD_NEG:
    case HVVI_RANGE_50V:
    case HVVI_RANGE_25V:
    	m_range = 100;
    	resolution = 0.001;
    	m_nplc = 0.3;
    	valid = true;
	    break;
    case HVVI_RANGE_X5_MOD_POS:
    case HVVI_RANGE_X5_MOD_NEG:
    case HVVI_RANGE_10V:
    case HVVI_RANGE_5V:
    case HVVI_RANGE_2P5V:
    	m_range = 10;
    	resolution = 0.0001;
    	m_nplc = 0.5;
    	valid = true;
	    break;
    case HVVI_RANGE_500MA:
    case HVVI_RANGE_50MA:
    case HVVI_RANGE_5MA:
    case HVVI_RANGE_500UA:
    case HVVI_RANGE_50UA:
	case HVVI_RANGE_5UA:
	case HVVI_RANGE_AUTO:
	case HVVI_RANGE_NO_CHANGE:
	    break;
    }

	if (valid)
	{
		// configure DMM
		DMMDIAG.SetVoltageConfig(Dmm_Pin, m_range, resolution);
		if (is_Dmm_HP3458A)
		{
			if (nplc == 0.0)
				nplc = m_nplc;
	    	DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, nplc);
		}
	}

}

void ConfigMeterMeasureCurrent (HVVI_RANGES range, double nplc)
{
    double m_range, resolution, m_nplc;
    bool valid = false;

    switch (range)
    {
	case HVVI_RANGE_5UA:
		if (is_Dmm_HP3458A)
		{
			m_range = 1e-5;
			resolution = 0.00000001;
		}
		else
		{
			m_range = 10e-3;
			resolution = 0.00000001;
		}
    	m_nplc = 0.7;
    	valid = true;
	    break;
    case HVVI_RANGE_50UA:
		if (is_Dmm_HP3458A)
		{
			m_range = 1e-4;
			resolution = 0.00000001;
		}
		else
		{
			m_range = 10e-3;
			resolution = 0.00000001;
		}
    	m_nplc = 0.7;
    	valid = true;
	    break;
    case HVVI_RANGE_500UA:
    	/* 10mA Rng High Res 6.5 */
		if (is_Dmm_HP3458A)
		{
			m_range = 1e-3;
			resolution = 0.00000001;
		}
		else
		{
			m_range = 10e-3;
			resolution = 0.00000001;
		}
    	m_nplc = 0.7;
    	valid = true;
	    break;
    case HVVI_RANGE_5MA:
    	/* 10mA Rng Mid Res 6.5 */
    	m_range = 10e-3;
    	resolution = 0.00000001;
    	m_nplc = 0.5;
    	valid = true;
        break;
    case HVVI_RANGE_50MA:
		/* 100mA Rng Mid Res 5.5 */
    	m_range = 100e-3;
    	resolution = 0.000001;
    	m_nplc = 0.5;
    	valid = true;
	    break;
    case HVVI_RANGE_500MA:
    	/* 1A Rng Mid Res 5.5 */
    	m_range = 100e-3 ; // 1.0
    	resolution = 0.00001;
    	m_nplc = 0.5;
    	valid = true;
	    break;
    case HVVI_RANGE_100V:
    case HVVI_RANGE_X50_MOD_POS:
    case HVVI_RANGE_X50_MOD_NEG:
    case HVVI_RANGE_50V:
    case HVVI_RANGE_25V:
    case HVVI_RANGE_X5_MOD_POS:
    case HVVI_RANGE_X5_MOD_NEG:
    case HVVI_RANGE_10V:
    case HVVI_RANGE_5V:
    case HVVI_RANGE_2P5V:
	case HVVI_RANGE_AUTO:
	case HVVI_RANGE_NO_CHANGE:
	    break;
    }

	if (valid)
	{
		// configure DMM for DC current measurements
		DMMDIAG.SetCurrentConfig(Dmm_Pin, m_range, resolution);
		if (is_Dmm_HP3458A)
		{
			if (nplc == 0.0)
				nplc = m_nplc;
			DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_I, nplc);
		}
	}
}

double MeterMeasure          ()
{
    double value = INVALID_FLOAT;

    value = DMMDIAG.Measure(Dmm_Pin, value);

    return value;
}
