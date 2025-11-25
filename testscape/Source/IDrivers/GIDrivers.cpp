/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
// Instrument drivers DLL globals
//

#include "IDriversRes.h"
#include "Sba/SbaIDriver.h"

DWORD procId;

#define MAX_STRINGTABLE_LENGTH ( 4098 * sizeof( TCHAR ) )

static LoadStringDataType g_LoadStringTable[] =
{
/*
 *		IDrivers
 */

	{ IDS_SDRAYDRIVER_TRACES,	"Addressing error to stingray driver.  Invalid box number %d." },
	{ IDS_SDRAYDRIVER_TRACE2,	"StingRay %d is not initialized." },
	{ IDS_SDRAYDRIVER_TRACE3,	"StingRay %d reported error:  (%s)" },
	{ IDS_SDRAYDRIVER_TRACE4,	"StingRay %d reported a VHF Lo error." },
	{ IDS_SDRAYDRIVER_TRACE5,	"StingRay %d reported a Attenuator error. (%s)" },
	{ IDS_SDRAYDRIVER_TRACE6,	"StingRay %d reported a reference generator error." },
	{ IDS_MHZ_1K_PLL,			"MHZ_1K_PLL" },
	{ IDS_PLL_LOCK_HIGH,		"PLL_LOCK_HIGH" },
	{ IDS_PLL_LOCK_LOW,			"PLL_LOCK_LOW" },
	{ IDS_INVALID_FREQ,			"INVALID_FREQ" },
	{ IDS_R_N_CONV_ERR,			"R_N_CONV_ERR" },
	{ IDS_OUT_SEL_ERR,			"OUT_SEL_ERR" },
	{ IDS_FLASH_RD_ERR,			"FLASH_RD_ERR" },
	{ IDS_FLASH_WR_ERR,			"FLASH_WR_ERR" },
	{ IDS_FLASH_EMPTY,			"FLASH_EMPTY" },
	{ IDS_VCO_TABLE_ERR,		"VCO_TABLE_ERR" },
	{ IDS_CHECKSUM_ERR,			"CHECKSUM_ERR" },
	{ IDS_ATTEN_FLASH_READ_ERR,	"ATTEN_FLASH_READ_ERR" },
	{ IDS_ATTEN_FLASH_CSUM_ERR,	"ATTEN_FLASH_CSUM_ERR" },
	{ IDS_ATTEN_FLASH_EMPTY,	"ATTEN_FLASH_EMPTY" },
	{ IDS_ATTEN_RF_FLASH_EMPTY,	"ATTEN_RF_FLASH_EMPTY" },
	{ IDS_ATTEN_MAX_LEVEL_ERR,	"ATTEN_MAX_LEVEL_ERR" },
	{ IDS_STEP_MESSAGE_TYPE,	"StepBus I/O %s, at address 0x%04X, with data 0x%04X." },
	{ IDS_STEP_MESSAGE_TYPE2,	"StepBus I/O %s, at address 0x%04X." },
	{ IDS_STEP_TRACES,			"Register Write" },
	{ IDS_STEP_TRACE2,			"Register Read" },
	{ IDS_STEP_TRACE3,			"Register Write Error" },
	{ IDS_STEP_TRACE4,			"Register Read Error" },
	{ IDS_POWERPERFORMANCE,		"Power Supply %s is at %lf, %d%%." },
	{ IDS_SUPPLIES,				"+3.3 Volts" },
	{ IDS_SUPPLIE2,				"+5 Volts" },
	{ IDS_SUPPLIE3,				"-5 Volts" },
	{ IDS_SUPPLIE4,				"-20 Volts" },
	{ IDS_SUPPLIE5,				"+20 Volts" },
	{ IDS_SUPPLIE6,				"-15 Volts" },
	{ IDS_SUPPLIE7,				"+15 Volts" },
	{ IDS_SUPPLIE8,				"+12 Volts" },
	{ IDS_SUPPLIE9,				"SV" },
	{ IDS_SUPPLIE10,			"ABI" },
	{ IDS_SUPPLIE11,			"Spare" },
	{ IDS_SBADRIVER_TRACES,		"SBA driver register shadow error.  Slot (%d), Offset (0x%04X), Shadow (0x%04X), Actual (0x%04X).  Detected in diagnostic mode." },
	{ IDS_OVIDRIVER_TRACES,		"The sample count register (%d) did not match the number of samples requested (%d)." },
	{ IDS_OVIDRIVER_TRACE2,		"The FIFO did not report empty after %d samples read." },
	{ IDS_DRIVER_TRACE3,		"Invalid slot specifed (%d) on %s driver call." },
	{ IDS_DRIVER_TRACE4,		"Invalid cage specifed (%d) on %s driver call." },
	{ IDS_OVIDRIVER_TRACE5,		"Invalid channel/pin number specifed (%d) on VI driver call." },
	{ IDS_OVIDRIVER_TRACE6,		"Parameter error on SetVoltageRange() function call." },
	{ IDS_OVIDRIVER_TRACE7,		"Parameter error on SetCurrentRange() function call." },
	{ IDS_OVIDRIVER_TRACE8,		"Parameter error on SetVoltage() function call." },
	{ IDS_OVIDRIVER_TRACE9,		"Parameter error on SetCurrent() function call." },
	{ IDS_OVIDRIVER_TRACE10,	"Parameter error on ConnectModulation() function call." },
	{ IDS_OVIDRIVER_TRACE11,	"Parameter error on MeasureVoltage() function call." },
	{ IDS_OVIDRIVER_TRACE12,	"Parameter error on MeasureCurrent() function call." },
	{ IDS_OVIDRIVER_TRACE13,	"Parameter error on MeasureDifferential() function call." },
	{ IDS_OVIDRIVER_TRACE14,	"Parameter error on SetRelays() function call." },
	{ IDS_OVIDRIVER_TRACE15,	"Parameter error on ReadAlarms() function call." },
	{ IDS_OVIDRIVER_TRACE16,	"Parameter error on SetForceGain() function call." },
	{ IDS_OVIDRIVER_TRACE17,	"Parameter error on SetForceOffset() function call." },
	{ IDS_OVIDRIVER_TRACE18,	"Parameter error on SetMeasureGain() function call." },
	{ IDS_OVIDRIVER_TRACE19,	"Parameter error on SetMeasureOffset() function call." },
	{ IDS_OVIDRIVER_TRACE20,	"Clamp values are invalid.  Low clamp (%lf) must be 4 percent below high clamp (%lf) on range (%lf)." },
	{ IDS_DRIVER_TRACE21,	    "The slot specifed (%d) is not an %s board." },
	{ IDS_DRIVER_TRACE22,	    "Instrument driver register shadow error.  Slot (%d), Offset (0x%04X), Shadow (0x%04X), Actual (0x%04X)." },
	{ IDS_OVIDRIVER_TRACE23,	"VI driver range lookup error." },
	{ IDS_OVIDRIVER_TRACE24,	"Clamp values are invalid.  Low clamp (%lf) and hi clamp (%lf) must be less than clamp range maximum (%lf)." },
	{ IDS_OVIDRIVER_TRACE25,	"Force value is invalid.  Force value (%lf) must be less than range maximum (%lf)." },
	{ IDS_OVIDRIVER_TRACE26,	"Parameter error on ConnectAnalogBus()." },
	{ IDS_OVIDRIVER_TRACE27,	"Attempting to GateOff slot %d, channel %d, which is already gated off." },
	{ IDS_OVIDRIVER_TRACE28,	"Attempting to GateOn slot %d, channel %d, which had not been gated off." },
    { IDS_OVIDRIVER_TRACE29,    "Shadow not properly configured for GateOff function" },
    { IDS_OVIDRIVER_TRACE30,    "Shadow not properly configured for GateOn function" },
	{ IDS_OVIDRIVER_TRACE31,	"Parameter error on GateOff() function call." },
	{ IDS_OVIDRIVER_TRACE32,	"Parameter error on GateOn() function call." },
	{ IDS_DSPDRIVER_TRACE5,		"Invalid channel/pin number specifed (%d) on %s driver call" },
	{ IDS_DSPDRIVER_TRACE6,		"Parameter error on %s function call." },
	{ IDS_DSPDRIVER_TRACE7,		"Parameter error on %s() function call, wrong %s." },
	{ IDS_DIGDRIVER_TRACE6,		"Digitizer timed out: Slot (%d), Channel (%d)" },
	{ IDS_DIGDRIVER_TRACE7,		"Digitizer overrange detected: Slot (%d), Channel (%d)" },
	{ IDS_DSPDRIVER_TRACE16,	"Parameter error on AwgSetForceGain() function call." },
	{ IDS_DSPDRIVER_TRACE17,	"Parameter error on AwgSetForceOffset() function call." },
	{ IDS_DSPDRIVER_TRACE18,	"Parameter error on AwgSetMeasureGain() function call." },
	{ IDS_DSPDRIVER_TRACE19,	"Parameter error on AwgSetMeasureOffset() function call." },
	{ IDS_AWGDRIVER_TRACE6,		"Timed Out: Slot (%d), Channel (%d)." },
	{ IDS_AWGDRIVER_TRACE7,		"4V Range cannot be used with 50 Ohm Impedance Mode: AWG Slot (%d), Channel (%d)." },
	{ IDS_AWGDRIVER_TRACE8,		"4V Range cannot be used with Single Ended Output Mode: AWG Slot (%d), Channel (%d)." },
	{ IDS_AWGDRIVER_TRACE9,		"2V Range can only be used with Diff/50 Ohm or SE / HiZ Mode: AWG Slot (%d), Channel (%d)." },
	{ IDS_AWGDRIVER_TRACE10,	"1V Range can only be used with Diff/HiZ or SE / 50 Ohm Mode: AWG Slot (%d), Channel (%d)." },
	{ IDS_AWGDRIVER_TRACE11,	"1/2V Range can only be used with Diff/50 Ohm or SE / HiZ Mode: AWG Slot (%d), Channel (%d)." },
	{ IDS_AWGDRIVER_TRACE12,	"1/4V Range cannot be used with High Z Mode: AWG Slot (%d), Channel (%d)." },
	{ IDS_AWGDRIVER_TRACE13,	"1/4V Range cannot be used with Differential Output Mode: AWG Slot (%d), Channel (%d)." },
	{ IDS_DPCDRIVER_TRACE5,		"Invalid channel/pin number specifed (%d) on DPC driver call." },
	{ IDS_DPCDRIVER_TRACE17,	"Parameter error on Calibration Set() function call." },
	{ IDS_DSQDRIVER_TRACE5,		"Invalid channel/pin number specifed (%d) on DSQ driver call." },
	{ IDS_DSQDRIVER_TRACE17,	"Parameter error on Calibration Set() function call." },
	{ IDS_DPCDRIVER_TRACE23,    "Instrument driver register shadow error.  Slot (%d), Page (%02X), Offset (0x%04X), Shadow (0x%04X), Actual (0x%04X)." },
	{ IDS_DPCDRIVER_TRACE24,    "Instrument driver register access error.  Slot (%d), Page (%02X), Offset (0x%04X)." },
	{ IDS_DRIVER_TRACE25,       "Instrument driver register access error.  Slot (%d), Offset (0x%04X)." },
};


const char * LoadIDriverString (const LOAD_STRING_TYPE string)
{
	if ( g_LoadStringTable[string].stringID != string )
	{
		ASSERT ( 0 );

		for ( int i = 0; i < IDS_MAX_STRING_IN_STRING_TABLE; i++ )
			if ( g_LoadStringTable[i].stringID == string )
				return g_LoadStringTable[i].text;

		ASSERT(0);
		return "Error: string not found";
		//throw StiException ("Unable locate string in the table.");
	}
	else
		return g_LoadStringTable[string].text;
}

const char * LoadIDriverString (const UINT string)
{
	return LoadIDriverString ( (LOAD_STRING_TYPE) string);
}

