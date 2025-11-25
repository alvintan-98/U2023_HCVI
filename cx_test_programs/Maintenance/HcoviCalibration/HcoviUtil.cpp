/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 *
 * 12 May 2011 Armen Kharachtryan
 * Restored resolution parameter to all DVM setups.
 * Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 * Fixed "missing delay before DVM measurement" bug using 10mS as default
 */

#include "LbSupport.h"
#include "HcoviCalibration.h"
#include "DcvMeter.h"
#include "Sba/SbaIDriver.h"

#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"

using namespace LTXC;

static int g_meterInitialized = 0;

static const char * g_rangeStrings[] =
{
"Voltage Range 8",
"Voltage Range 4",
"Voltage Range 2",
"Voltage Range 1",
"Voltage Range Spare",
"Current Range Spare",
"Current Range 1.0",
"Current Range 0.05",
"Current Range 0.005",
"Current Range 0.0005",
"Current Range 0.00005",
"Current Range 0.000005"
};

double CalculateGain (double range, double averageDiff)
{
    double gain = 1.0;
    if (averageDiff != 0)
		gain = range / averageDiff;
    return gain;
}

static int InitializeMeter (void)
{
    if (g_dcv_meter->meter_reset() == true)
    {
        //  1: OK, initialized and rear terminals connected
        // -1; Error, rear terminals not connected
        g_meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
    }
    else
    {
        g_meterInitialized = 0;
    }

    return g_meterInitialized;
}

//////////////////////////////////////////////////////////////////////
// Set_Meter_Config_HCOVI()
// This function computes the DVM settings based on the HCOVI range,
// passes the information to the generic DVM (g_dcv_meter).
// It also waits 10mS for the DVM internal relays to change.
//
// Since the V_RANGE enum includes all ranges,
// a single function handles both Voltage and Current.
//
// Notes:
// * Assumes all measurements use the same Measure_Rate and resolution.

void Set_Meter_Config_HCOVI(HCOVI_RANGES range_enum)
{
	DcvMeter::Measure_Type   measType;
	DcvMeter::Measure_Range  measRange;
	DcvMeter::Measure_Rate   measRate  = DcvMeter::DCVM_FAST_RATE;
	double                   resolution;

	switch (range_enum) 
	{
	case HCOVI_RANGE_8V:
	case HCOVI_RANGE_4V:
	case HCOVI_RANGE_2V:
		measType  = DcvMeter::DCVM_VOLTS_DC;
		measRange = DcvMeter::DCVM_10_V;
		resolution = 0.0001;
		break;

	case HCOVI_RANGE_1V:
		measType  = DcvMeter::DCVM_VOLTS_DC;
		measRange = DcvMeter::DCVM_1_V;
		resolution = 0.00001;
		break;

	case HCOVI_RANGE_500UA:
	case HCOVI_RANGE_50UA:
	case HCOVI_RANGE_5UA:
		/* 10mA Rng High Res 6.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-7; //1e-8
		break;

	case HCOVI_RANGE_5MA:
		/* 10mA Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-6; //1e-7
		break;

	case HCOVI_RANGE_50MA:
		/* 100mA Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_100_MILLI_I;
		resolution = 1e-6;
		break;

	case HCOVI_RANGE_1A:
		/* 1A Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_1_I;
		resolution = 1e-5;
		break;

	// This diagnostic does not use these ranges;
	// they prevent compiler warnings "enum value not covered by switch"
	case HCOVI_RANGE_SPAREV:
	case HCOVI_RANGE_SPAREA:
	case HCOVI_RANGE_AUTO:
	case HCOVI_RANGE_NO_CHANGE:
	default:
		return;
	}
	g_dcv_meter->set_meter_config(measType, measRange, measRate, resolution);
	tester->WaitmSec(10);

}; // end Set_Meter_Config_HCOVI()


const char* GetRangeString (HCOVI_RANGES range)
{
    if (range < HCOVI_RANGE_AUTO)
        return g_rangeStrings[range];
    return NULL;
}

void ConnectVCalRelayToMeter (UINT slot, UINT pin)
{
    BOOL gatedOn = hcovi->IsGatedOn(slot, pin);
    if (gatedOn)
		hcovi->GateOff(slot, pin);
	WaitmSec(3); // ???
    sba->ConnectDVMVoltage(slot);
    hcovi->SetRelays(slot, pin, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
	WaitmSec(1);  // was 10
    if (gatedOn)
		hcovi->GateOn(slot, pin);
}

void ConnectICalRelayToMeter (UINT slot, UINT pin)
{
    BOOL gatedOn = hcovi->IsGatedOn(slot, pin);
    if (gatedOn)
		hcovi->GateOff(slot, pin);
	WaitmSec(3); // ???
    sba->ConnectDVMCurrent(slot);
    hcovi->SetRelays(slot, pin, HCOVI_RELAY_CLOSE, HCOVI_RELAY_CALIBRATION);
	WaitmSec(1); // was 10
    if (gatedOn)
		hcovi->GateOn(slot, pin);
}

void OpenCalRelay (UINT slot, UINT pin)
{
    BOOL gatedOn = hcovi->IsGatedOn(slot, pin);
    if (gatedOn)
		hcovi->GateOff(slot, pin);
	WaitmSec(3); // ???
    hcovi->SetRelays(slot, pin, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
    sba->DisconnectDVM();
	WaitmSec(1);  // was 10
    if (gatedOn)
		hcovi->GateOn(slot, pin);
}

bool InitializeCal (UINT slot)
{
	StiFlashHeader	eeprom; 
    const char* bType;
	g_passFlag = true;

    tester->DLogTestTitle("HCOVI Calibration Configuration Check");

    hcovi->BoardInit( slot);
	while (InitializeMeter() != 1)
	{
        if (! tester->IsEmulating() && g_meterInitialized != 1)
        {
    		const char* msgDVMNotFound ="Digital Volt Meter not found on GPIB.\nCalibration cannot continue until the DVM is attached to GPIB.\nAttach DVM to continue.";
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

    tester->SetBin(1);
    tester->DisqualifyBin(1);
    bType = "HCOVI Calibration Slot Number";
	g_passFlag &= tester->DLog(0, bType, slot, 0, OEM_TOTAL_SLOTS, U_INT, NULL, slot, 0);
	hcovi->ReadEEPromHeader(slot,eeprom);
	LbLogHeader(slot, "HcOvi", eeprom);

    StiHcoviBoard *viBoard = (StiHcoviBoard*) hcovi->GetBoard(slot);
    if (viBoard)
		viBoard->SetCalibrated(CCV_NOT_RUN);

    return g_passFlag;
}

static BOOL RelayStatus(UINT slot) 
{
    BOOL passFlag = TRUE;
	UINT sbaSlot = SbaSlotForCageSlot(slot);
    STEPREG reg;
    sba->ReadRegister (sbaSlot, BUS_RELAY_CONTROL, &reg);
    passFlag &= tester->DLog (HCOVICAL_AUTONUM, "Sba DVM Relays Status",     reg, 0xFFFF, 0xFFFF, U_HEX16, NULL, slot, 0);
    sba->ReadRegister (sbaSlot, MEASURE_RELAY_CONTROL, &reg);
    passFlag &= tester->DLog (HCOVICAL_AUTONUM, "Sba Measure Relays Status", reg, 0x000F, 0xFFFF, U_HEX16, NULL, slot, 0);
    return passFlag;
}

CCV_STATE CleanupCal (UINT slot)
{
    tester->DLogTestTitle("HCOVI Calibration Cleanup Check");

	hcovi->BoardInit( slot);
	g_passFlag &= RelayStatus(slot);
	if (g_passFlag)
	{
		if (! tester->IsSequenceEnabled("ForceVoltage"))
			return CCV_INCOMPLETE;
		if (! tester->IsSequenceEnabled("MeasureVoltage"))
			return CCV_INCOMPLETE;
		if (! tester->IsSequenceEnabled("MeasureCurrent"))
			return CCV_INCOMPLETE;
		if (! tester->IsSequenceEnabled("MeasureSmallCurrent"))
			return CCV_INCOMPLETE;
		if (! tester->IsSequenceEnabled("ForceCurrent"))
			return CCV_INCOMPLETE;
		if (! tester->IsSequenceEnabled("ForceSmallCurrent"))
			return CCV_INCOMPLETE;
		if (! tester->IsSequenceEnabled("MeasureParallelCurrent"))
			return CCV_INCOMPLETE;
		return CCV_PASSED;
	}
	return CCV_FAILED;
}

//#define DCV_DLY_DEBUG 
void microSecDly(int slotNum, int waitMicroSec)
{
#ifdef DCV_DLY_DEBUG 
    printf("DiagSupportAPI::microSecDly slotNum = %d, delay = %fuS\n", slotNum, waitMicroSec);
#endif
	LTXC::Core::TesterBus::InstrumentTable &iTbl(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable());
	LTXC::Core::Instrument *inst(iTbl.getInstrument(slotNum));
	LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext()); 
	if (inst)
	{
	    const Core::Resource rsrc(inst->getInstrInfo().getRsrcId());
	    LTXC::Core::HWContext::ResourcePusher push(hwc, rsrc);

	    //queue delays for all segments
	    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
	    {
#ifdef DCV_DLY_DEBUG 
		printf("DiagSupportAPI::microSecDly Segment = %s\n", segItr->currRegisterBus()->getName(false).c_str());
#endif
		hwc.getRegister().setRegisterBus(*(segItr->currRegisterBus()));
		Core::Register &reg(hwc.getRegister());  //Used for register access
		hwc.usDelay() |= reg.getTag((int)waitMicroSec).get(); 
	    }

	    hwc.usDelay().wait(); 
	}
}

void milliSecDly(int slotNum, double waitMilliSec)
{
	microSecDly(slotNum, (int)(waitMilliSec * 1.0e3));
}
