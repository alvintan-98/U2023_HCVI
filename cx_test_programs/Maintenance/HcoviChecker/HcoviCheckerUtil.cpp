/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 *
 * 12 May 2011 Armen Kharachtryan
 * Restored resolution parameter to all DVM setups.
 * Moved DVM setups to outside the loops, to avoid hot-switching of ranges.
 * Fixed "missing delay before DVM measurement" bug using 10mS as default
 */

// =========================================================================
// Hcovi Checker Utilities
// ========================================================================= 

#include "HcoviChecker.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "DcvMeter.h"
#include "UDSDiagSupport.h"


static int g_meterInitialized = 0;

static const char * g_rangeStrings[] =
{
"VRange 8V",
"VRange 4V",
"VRange 2V",
"VRange 1V",
"VRange SpareV",
"IRange SpareA",
"IRange 1A",
"IRange 50mA",
"IRange 5mA",
"IRange 500uA",
"IRange 50uA",
"IRange 5uA",
"Range Auto",
"Range No Change",
};

const char* GetRangeString (HCOVI_RANGES range)
{
    if (range < HCOVI_RANGE_AUTO)
        return g_rangeStrings[range];
    return NULL;
}

static const char * g_comp_timeStrings[] =
{
"Comp Time 9400uS",
"Comp Time 940uS",
"Comp Time 98uS",
"Comp Time 14uS",
"Comp Time Infinite",
};

const char* GetCompTimeString (HCOVI_COMP_TIME range)
{
    if (range <= HCOVI_COMP_TIME_INFINITE)
        return g_comp_timeStrings[range];
    return NULL;
}

static const char * g_comp_gainStrings[] =
{
"Comp Gain X0",
"Comp Gain X1/16",
"Comp Gain X1/4",
"Comp Gain X1",
"Comp Gain X4",
};

const char* GetCompGainString (HCOVI_COMP_GAIN1 range)
{
    if (range <= HCOVI_COMP_GAIN1_X4)
        return g_comp_gainStrings[range];
    return NULL;
}

/* FactoryTestMode*/
// function detects whether factory mode is being turned on via the var file (GetGParamBool) or the
// factory option under preferences (GetFactoryMode).
//
bool Get_FactoryTestMode(void)
{
	bool factoryMode = DiagSupportLib::GetFactoryMode();

	if (!factoryMode)
	{
		if(tester->GParmExists("FactoryTestMode")){
			factoryMode = tester->GetGParmBool("FactoryTestMode");
		}
	}

	return factoryMode;
}

/******************************************************/
/*  DVM Meter Routines used only by "FactoryTestMode  */ 
/******************************************************/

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
		resolution = 1e-7;
		break;

	case HCOVI_RANGE_5MA:
		/* 10mA Rng Mid Res 5.5 */
		measType  = DcvMeter::DCVM_CURRENT_DC;
		measRange = DcvMeter::DCVM_10_MILLI_I;
		resolution = 1e-6;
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


CCV_STATE InitializeHcoviChecker (UINT slot)
{
    g_passFlag = TRUE;
	const char *failMsg = NULL;

    if (! tester->IsEmulating() && Get_FactoryTestMode() && !failMsg)
    {
        while (InitializeMeter() != 1)
        {
            if (! tester->IsEmulating() && g_meterInitialized != 1)
            {
                const char* msgDVMNotFound = "Digital Volt Meter not found on GPIB.\nVerification cannot continue until the DVM is attached to GPIB.\nAttach DVM to continue.";
                const char* msgDVMFrontTerminals = "DVM Front Terminals Connected.\nVerification cannot continue until rear terminals are connected.\nConnect rear terminals to continue.";
                int prompt = PBR_OK;

                if (g_meterInitialized == -1) 
                    prompt = tester->PromptBox(msgDVMFrontTerminals,PB_OKCANCEL);
                else
                    prompt = tester->PromptBox(msgDVMNotFound,PB_OKCANCEL);
                if (prompt == PBR_CANCEL)
                {
					failMsg = "DVM is required";
                    return CCV_ABORTED;
                }
            }
        }
    }

	if (failMsg)
	{
		tester->DLogTestTitle("hcovi_ck: Initialize");
		tester->DLogFailMessage(slot, 0, 0, "HcOvi Checker", failMsg);
        return CCV_ABORTED;
	}

    return CCV_PASSED;

}

void CleanupChecker (UINT slot)
{
    UINT sbaSlot = SbaSlotForCageSlot(slot);

    sba->BoardInit(sbaSlot);
    hcovi->BoardInit(slot);
}

bool TestEEProm (UINT slot)
{
    static const char *HCOVI_part_number = "974-1014";
    BOOL passFlag = TRUE;
    
    tester->DLogTestTitle("hcovi_ck: EEPROM");

    hcovi->BoardInit (slot);
    WaitmSec (10);

    StiFlashHeader eeprom;
    STISTATUS status = hcovi->ReadEEPromHeader(slot, eeprom);
	if ((status == STISTATUS_ERROR) ||
        (strcmp(HCOVI_part_number, eeprom.GetPartNumber ())))
    {
        tester->DLogFailMessage(slot, 0, HCOVICHK_AUTONUM, "HcOvi Checker", "HcOvi ID EEPROM NOT PROGRAMMED");
        passFlag = FALSE;
    }
    else 
    {
        tester->DLog(HCOVICHK_AUTONUM, "Hcovi EEPROM read", STISTATUS_OK, STISTATUS_OK, STISTATUS_OK, U_INT, "", slot, 0);
		LbLogHeader(slot, "HcOvi", eeprom);
    }

    g_passFlag &= passFlag;
    return passFlag;
}

bool TestThermometer (UINT slot)
{
    char comment[512];
    BOOL passFlag = TRUE;
    double temp; 

    tester->DLogTestTitle("hcovi_ck: Temperature");
    hcovi->InitDtt (slot);
    temp = hcovi->ReadTemperature (slot); 
    sprintf(comment, "Test Temperature");
    passFlag &= tester->DLog (HCOVICHK_AUTONUM, "HcOvi Temperature", temp, 10.0, 70.0, U_deg_C, comment, slot, 0);

    g_passFlag &= passFlag;
    return passFlag;
}

bool TestFPGA (UINT slot)
{
    char comment[512];
    BOOL passFlag = TRUE;
    int minRev = 21, maxRev = 99;

    tester->DLogTestTitle("hcovi_ck: FPGA");
    STEPREG fpgaRev = hcovi->ReadInterfaceFpgaRev (slot);
    sprintf(comment, "Test FPGA");
    passFlag &= tester->DLog (HCOVICHK_AUTONUM, "HcOvi FPGA", fpgaRev, minRev, maxRev, U_INT, comment, slot, 0);

    g_passFlag &= passFlag;
    return passFlag;
}


