/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"

#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "AwgHsIDriver.h"
#include "GAwgHs.h"
#include "AwgHsRegisterMap.h"
#include "AwgHsSupport.h"
#include "../Sba/SbaIDriver.h"
#include "../IDriver.h"

#include "TraceMessage.h"
#include "MSVSDefs.h"
#include <stdarg.h>
#include <sys/timeb.h>
#include <math.h>

// --------------------------------------------------
// AwgHs constant data types, look up tables
// --------------------------------------------------
typedef enum
{
	STR_IDX_PIN,
	STR_IDX_FREQ,
	STR_IDX_TIMEOUT,
	STR_IDX_CLKSEL,
	STR_IDX_RANGE,
	STR_IDX_FILTER,
	STR_IDX_OFF_REF,
	STR_IDX_PT_CT,
	STR_IDX_GAIN,
	STR_IDX_OFFSET,
	STR_IDX_TRIG_SRC,
	STR_IDX_TRIG_FUNC,
	STR_IDX_DC_VOLT,
	STR_IDX_SBUS_LINE,
	STR_IDX_SBUS_MSTR,
	STR_IDX_NAME,
	STR_IDX_LIST_RPLY,
	STR_IDX_LAST_ENUM
} STR_IDX;

typedef enum
{
	SYNC_USER_NONE = 0,
	SYNC_USER_CLK,
	SYNC_USER_TRIGGER,
	SYNC_USER_MASTER
} SYNC_USER;

const char *ERROR_STR[STR_IDX_LAST_ENUM] =
{
	"Channel %d Not in Range {%d..%d}",
	"Frequency %.1lf Not in Range {%.1lf..%1.lf}",
	"Timeout %.3lf Not in Range {%.3lf..%.3lf}",
	"Clock Select %d Not in Range {%d..%d}",
	"Range Select %d Not in Range {%d..%d}",
	"Filter Select %d Not in Range {%d..%d}",
	"Offset Reference %d Not in Range {%d..%d}",
	"Waveform Point Count %d Not in Range {%d..%d}",
	"Gain Factor %.3f Not in Range {%.3f..%.3f}",
	"Offset Voltage %.3f Not in Range {%.3f..%.3f}",
	"Trigger Source %d Not in Range {%d..%d}",
	"Trigger Function %d Not in Range {%d..%d}",
	"DC Voltage %.3f Not in Range {%.3f..%.3f}",
	"SyncBus Line %d Not in Range {%d..%d}",
	"SyncBus Master Mode %d Not in Range {%d..%d}",
	"Waveform Name Length %d Not in Range {%d..%d}",
	"Waveform List Loop Count %d Not in Range {%d..%d}",
};



const SYNCBUS_LINE	CLKSEL_SBUS_MAP[AWGHS_CLKSEL_LAST_ENUM] = 
					{
						SYNCBUS_LINE_DISABLED,	// External System Clock (coax)
						SYNCBUS_LINE_DISABLED,	// External DUT Clock (direct to DAC sample clock)
						SYNCBUS_LINE_DISABLED,	// DUT clock reference 
						SYNCBUS_LINE_DISABLED,	// DDS clock reference
						SYNCBUS_LINE_1,			// SyncBus Line 1, reference
						SYNCBUS_LINE_2,			// ... Line 2
						SYNCBUS_LINE_3,			// ... Line 3
						SYNCBUS_LINE_4,			// ... Line 4
						SYNCBUS_LINE_5,			// ... Line 5
						SYNCBUS_LINE_6,			// ... Line 6
						SYNCBUS_LINE_7,			// ... Line 7
						SYNCBUS_LINE_8,			// ... Line 8
						SYNCBUS_LINE_DISABLED,	// Fixed 100MHz High Purity, direct to DAC sample clock)
						SYNCBUS_LINE_DISABLED,	// Fixed 80MHz High Purity, direct to DAC sample clock)
						SYNCBUS_LINE_DISABLED,	// Fixed 66.6MHz High Purity, direct to DAC sample clock)
						SYNCBUS_LINE_DISABLED	
					};

//
const UINT		FDAC_BITS = 14;
const UINT		MSB_ALIGNMENT = 16-FDAC_BITS;
const USHORT	FDAC_WORD = (1<<FDAC_BITS);
const float		FDAC_FLOAT = (float) FDAC_WORD;

// unipolar binary operation
const UINT		GDAC_BITS = 12;
const USHORT	GDAC_WORD = (1<<GDAC_BITS);
const float		GDAC_FLOAT = (float) GDAC_WORD;

// bipolar operation, offset binary coding
const UINT		ODAC_BITS = 12;
const USHORT	ODAC_WORD = (1<<(ODAC_BITS));
const float		ODAC_FLOAT = (float) ODAC_WORD;
const float		ODAC_MAX_VOLT = -1.66f;				// This is the reference voltage input to DAC


#define AWGHS_SYNCBUS_TRIGGER_SHIFT 1

const size_t NAMELEN_MIN = 1;
const size_t NAMELEN_MAX = 63;

const UINT CONN_POLE_MAP[AWGHS_CONN_NONE] = 
{
	0,	//	AWGHS_CONN_DUT_SE_P_A = 0,
	1,	//	AWGHS_CONN_DUT_SE_N_A,
	2,	//	AWGHS_CONN_DUT_DIFF_A,
	0,	//	AWGHS_CONN_DUT_SE_P_B,
	1,	//	AWGHS_CONN_DUT_SE_N_B,
	2,	//	AWGHS_CONN_DUT_DIFF_B,
	0,	//	AWGHS_CONN_ABUS_SE_P,
	1,	//	AWGHS_CONN_ABUS_SE_N,
	2,	//	AWGHS_CONN_ABUS_DIFF,
	0,	//	AWGHS_CONN_CF_SE_P,
	1,	//	AWGHS_CONN_CF_SE_N,
	2,	//	AWGHS_CONN_CF_DIFF,
	0,	//	AWGHS_CONN_COAX_SYS,
	0	//	AWGHS_CONN_COAX_USR,
};
//-----------------------------------------------------------------------------
// AwgHs primitive level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// ERROR HANDLING CALLS
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// AwgHsError
//-----------------------------------------------------------------------------
STISTATUS AwgHsError (const char *function_name, const char *format, ...)
{
  // local variables
  va_list args;
  char    str[256];
  char    msg[512];

  // prepare string
  va_start(args, format);
  vsprintf(str, format, args);
  va_end(args);
  sprintf(msg, "%s [ %s() ]", str, function_name);

  // show message
#ifdef WIN32
    TraceIDriver(msg, TH_SLOT_AWGHS);
#else
    StiTraceForEnvision (msg, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR);
#endif

  return STISTATUS_ERROR;
}

//---------------------------------------------------------------------------------------------------------------------
// ValidAwgHsPin
//---------------------------------------------------------------------------------------------------------------------
bool ValidAwgHsPin (UINT pin, bool dual)
{
  // debug information
  LTX_DEBUG("AWGHS:     ValidAwgHsPin(pin=%d)", pin);

  // check dual channel
  if (!dual && (pin == AWGHS_CHAN_DUAL))
  {
    AwgHsError ("ValidAwgHsPin", "Invalid Dual Channel", pin);
    return false;
  }

  // check pin
  if ((pin < AWGHS_CHAN_1) || (pin > AWGHS_CHAN_DUAL))
  {
    AwgHsError ("ValidAwgHsPin", "Invalid Pin Number (%d)", pin);
    return false;
  }

  return true;
}

//---------------------------------------------------------------------------------------------------------------------
// ValidAwgHsSlot
//---------------------------------------------------------------------------------------------------------------------
bool ValidAwgHsSlot (UINT slot)
{
  // local variables
  UINT cageAddress;
  UINT slotAddress;

  // debug information
  LTX_DEBUG("AWGHS:     ValidAwgHsSlot(slot=%d)", slot);

  // check cage
  cageAddress = (slot & 0x00FF0000) >> 16;
  if (OEM_CAGES < cageAddress)
  {
    AwgHsError ("ValidAwgHsSlot", "Invalid Slot Number %d", slot);
    return false;
  }

  // check slot
  slotAddress = slot & 0x0000FFFF;
  if (OEM_TOTAL_SLOTS < slotAddress)
  {
    AwgHsError ("ValidAwgHsSlot", "Invalid Slot Number %d", slot);
    return false;
  }

  // check board
  if ( ! AwgHsGetTestHeadBoard(slot))
  {
    AwgHsError ("ValidAwgHsSlot", "Invalid Board Handle (slot=%d)", slot);
    return false;
  }

  return true;
}

/*
STISTATUS AwgHsWarning (const char *function_name, const char *format, ...)
{
  // local variables
  va_list args;
  char    str[256];
  char    msg[512];

  // prepare string
  va_start(args, format);
  vsprintf(str, format, args);
  va_end(args);
  sprintf(msg, "%s [%s()]", str, function_name);

  // show message
#ifdef WIN32
    TraceIDriver(msg, TH_SLOT_AWGHS);
#else
    StiTraceForEnvision (msg, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR);
#endif

  return STISTATUS_ERROR;
}
*/

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_AWGHS);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

static int AwgHsPinValid (int slot, int pin)
{
    if ( !ValidAwgHsSlot(slot))
        return INVALIDPIN;
    
    if (pin <= 0 || pin > AWGHS_CHAN_2)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin; //  - 1;
}

StiAwgHsBoard* AwgHsGetTestHeadBoard (UINT slot)
{
    return (StiAwgHsBoard*) GetTestHeadBoard (slot, TH_SLOT_AWGHS);
}

// Template (Generic) function to test value in requested range for any type
template <class T>
BOOL ValueInRange(T value, T min, T max, const char *funcName, STR_IDX index)
{
	if (value >= min && value <= max)
		return TRUE;
	else
	{
		AwgHsError(funcName,ERROR_STR[index],value,min,max);
		return FALSE;
	}
}


// Function to return board pointer with confirmed presence indication	
static BOOL ValidSlot(UINT slot, const char *funcName, StiAwgHsBoard **board)
{
	*board = AwgHsGetTestHeadBoard (slot);
	if (*board)
		return TRUE;
	else
	{
		AwgHsError(funcName,LoadIDriverString(IDS_DRIVER_TRACE21),slot,"AwgHs");
		return FALSE;
	}

}


static BOOL ValidSlot (UINT slot, const char *funcName)
{
    if (AwgHsGetTestHeadBoard (slot))
		return TRUE;
	else
	{
		AwgHsError(funcName,LoadIDriverString(IDS_DRIVER_TRACE21),slot,"AwgHs");
		return FALSE;
	}
}


static BOOL ValidSourceArrays(void *src1, void *src2, const char *funcName)
{
	// if either source is valid return true
	if (src1 != NULL || src2 != NULL)
	{
		return TRUE;
	}
	else
	{	
		AwgHsError(funcName,"Source Arrays Use Invalid Addresses");
		return FALSE;
	}
}


static BOOL ValidAddressParameters (ULONG address, ULONG size, const char *funcName)
{

	if ((address+size) < AWGHS_MEM_SIZE)
		return TRUE;
	else
	{	
		AwgHsError(funcName,"Invalid Start Address, Length Combination %u, %u",address, size);
		return FALSE;
	}
}


// Waveform Control Register Bit setting function
// MASK defines the register bit field(s) to be affected
// BITS contains the desired end result for the bit fields defined in MASK
static void AwgHsWfCtrlSet(UINT slot, UINT pin, USHORT bits, USHORT mask)
{
	STEPREG		regVal;

	regVal = GetShadowedRegister(slot,AWGHS_WF_CTRL(pin));
	regVal &= ~mask;
	regVal |= bits;
	WriteRegister(slot,AWGHS_WF_CTRL(pin),regVal);
}


AwgHsHardwareStatus* AwgHsGetHs (UINT slot)
{
    AwgHsHardwareStatus		*hs = NULL;
	StiAwgHsBoard			*board = NULL;

    if (ValidSlot (slot, "AwgHsGetHs", &board))
    	hs = board->GetHs();

    return hs;
}


enum STACK_ACTION_TYPE {PUSH, POP};

// assumes valid slot 
static void ManageClockQueue(UINT slot, STACK_ACTION_TYPE action)
{
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow = NULL;
	STEPREG			regVal;
	double			userClkFreq;
	AWGHS_CLKSEL	userClkSelect;

	// get board and shadow pointer
	board = AwgHsGetTestHeadBoard(slot);
	shadow = board->GetShadowPtr();

	// if reading memory, push user settings onto stack
	if (action == PUSH)
	{
		regVal = GetShadowedRegister(slot,AWGHS_PLL_DIV);
		shadow->SetUsrDivReg(regVal);
		shadow->SetUsrClkFreq(shadow->GetClockFreq());
		shadow->SetUsrClkSel(shadow->GetSelectedClock());
		AwgHsSetClock(slot,AWGHS_CLKSEL_REF_DDS,AWGHS_DEFAULT_CLOCK_FREQ);
	}
	// else restore user clock settings
	else
	{
		regVal = shadow->GetUsrDivReg();
		WriteRegister(slot,AWGHS_PLL_DIV,regVal);
		userClkFreq = shadow->GetUsrClkFreq();
		userClkSelect = shadow->GetUsrClkSel();
		AwgHsSetClock(slot,userClkSelect,userClkFreq);
	}
}


// boundary frequencies for divider register content determination
const double	DIV_1_CUTOFF = 27.0e+006,
				DIV_2_CUTOFF = 31.0e+006,
				DIV_3_CUTOFF = 36.0e+006,
				DIV_4_CUTOFF = 42.0e+006,
				DIV_5_CUTOFF = 47.0e+006,
				DIV_6_CUTOFF = 53.0e+006,
				DIV_7_CUTOFF = 62.5e+006,
				DIV_8_CUTOFF = 74.0e+006,
				DIV_9_CUTOFF = 88.0e+006,
				DIV_10_CUTOFF = 98.0e+006,
				DIV_11_CUTOFF = 110.0e+006;

static void UpdateDivReg(UINT slot, double frequency)
{
	STEPREG			dividerValue,
					regVal;

	regVal = GetShadowedRegister(slot,AWGHS_PLL_DIV);

	if (frequency < DIV_1_CUTOFF)
		dividerValue = 31; // program (VALUE - 1)
	else if (frequency < DIV_2_CUTOFF)
		dividerValue = 27; // program (VALUE - 1)
	else if (frequency < DIV_3_CUTOFF)
		dividerValue = 23; // program (VALUE - 1)
	else if (frequency < DIV_4_CUTOFF)
		dividerValue = 20; // program (VALUE - 1)
	else if (frequency < DIV_5_CUTOFF)
		dividerValue = 17; // program (VALUE - 1)
	else if (frequency < DIV_6_CUTOFF)
		dividerValue = 15; // program (VALUE - 1)
	else if (frequency < DIV_7_CUTOFF)
		dividerValue = 13; // program (VALUE - 1)
	else if (frequency < DIV_8_CUTOFF)
		dividerValue = 11; // program (VALUE - 1)
	else if (frequency < DIV_9_CUTOFF)
		dividerValue = 9; // program (VALUE - 1)
	else if (frequency < DIV_10_CUTOFF)
		dividerValue = 8; // program (VALUE - 1)
	else if (frequency < DIV_11_CUTOFF)
		dividerValue = 7; // program (VALUE - 1)
	else
		dividerValue = 6; // program (VALUE - 1)

	regVal &= 0x1f;
	regVal |= (dividerValue<<5);
	WriteRegister(slot,AWGHS_PLL_DIV,regVal);
}

static void UpdateDivReg(UINT slot, AWGHS_CLKSEL select)
{
	STEPREG		dividerValue,
				regVal;

	regVal = GetShadowedRegister(slot, AWGHS_PLL_DIV);

	if (select == AWGHS_CLKSEL_FIXED_100M)
		dividerValue = 3; // program VALUE - 1
	else if (select == AWGHS_CLKSEL_FIXED_80M)
		dividerValue = 4; // program VALUE - 1
	else
		dividerValue = 5; // program VALUE - 1

	regVal &= (0x1f<<5);
	regVal |= dividerValue;

	WriteRegister(slot,AWGHS_PLL_DIV,regVal);
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiAwgHsBoard* testHeadBoard = AwgHsGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetShadowPtr()->GetPinNumber(pin);
    return 0;
}

static char* syncSlaveMode[4] = 
{
    "Remove",
    "Arm",
    "Start",
    "Clock"
};

static void SyncBusConnection (UINT slot, UINT pin, int mode, SYNCBUS_LINE line)
{
    char text[64];
	memset( text, 0, sizeof( text ) );
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_AWGHS;
    sprintf (text, "AWGHS%d, %s", pinNumber, syncSlaveMode[mode]);
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    if (mode == 0)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

static STISTATUS ProgramClockHardware (
									UINT slot,
									AWGHS_CLKSEL clockSelect,
									double frequency
								   )
{
	STISTATUS			status = STISTATUS_OK;
	UINT				busLineTranslated;
	SYNCBUS_LINE		busSel;
	STEPREG				regVal,
						sclkDisInit,
						busEnable;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;
	AWGHS_CLKSEL		prevClockSel;
	double				ddsFrequency;

	// get clock shadow
	board = AwgHsGetTestHeadBoard(slot);
	shadow = board->GetShadowPtr();

    // Get Sample Clock Disable Init Bit
	ReadRegister(slot, AWGHS_WFMC_DCM, &regVal);
	sclkDisInit = regVal & 0x0004;

	// Keep state of Sample Clock Disable Init bit while disabling WFMC 
	// internal sample clock and resetting DLL 
	regVal = sclkDisInit | 0x0003;
	WriteRegister(slot, AWGHS_WFMC_DCM, regVal);
	
	// get previous clock selection and test for Syncbus usage
	prevClockSel=shadow->GetSelectedClock();
	if (prevClockSel > AWGHS_CLKSEL_NONE)
		prevClockSel = AWGHS_CLKSEL_NONE;

	busSel = CLKSEL_SBUS_MAP[prevClockSel];
	if ((prevClockSel < AWGHS_CLKSEL_FIXED_100M) && (busSel != SYNCBUS_LINE_DISABLED))
	{
		// disable the syncbus line as receive
		AhsSyncBusDirectionControl(slot,busSel,RECEIVE,DISABLE);
		shadow->SetSyncLineInUse(busSel,SYNC_USER_NONE);//FALSE);
        SyncBusConnection (slot, 1, 3, busSel);
        SyncBusConnection (slot, 2, 0, busSel);
	}

	busSel = CLKSEL_SBUS_MAP[clockSelect];
	if (busSel != SYNCBUS_LINE_DISABLED)
	{
		if (SYNC_USER_NONE == shadow->IsSyncBusLineInUse(busSel))
		{
			// enable the syncbus line to receive on the clock selection path
			AhsSyncBusDirectionControl(slot,busSel,RECEIVE,ENABLE);
			busLineTranslated = (((UINT) busSel)<<1);
			busEnable = 1;
			regVal = busLineTranslated | busEnable;
			WriteRegister(slot,AWGHS_SYN_CLK_SEL,regVal);
			shadow->SetSyncLineInUse(busSel,SYNC_USER_CLK);//TRUE);
            SyncBusConnection (slot, 1, 3, busSel);
            SyncBusConnection (slot, 2, 3, busSel);
		}
		else 
		{
			status = AwgHsError("ProgramClockHardware","SyncBus Line %d in Use",(UINT)busSel+1);
		}
	}
	else
	{
		// disable the syncbus clock 
		WriteRegister(slot,AWGHS_SYN_CLK_SEL,0x0);
	}
	// save clock selection for future use
	shadow->SetSelectedClock(clockSelect);
	ddsFrequency = 0.0;

	switch (clockSelect)
	{
	case AWGHS_CLKSEL_EXT_SYS:
		regVal = 0x0000;
		break;
	case AWGHS_CLKSEL_EXT_DUT:
		regVal = 0x0028;
		break;
	case AWGHS_CLKSEL_REF_DUT:
		regVal = 0x0015;
		UpdateDivReg(slot, frequency);
		break;
	case AWGHS_CLKSEL_REF_DDS:
		regVal = 0x0012;
		UpdateDivReg(slot, frequency);
		ddsFrequency = frequency / 8.0;
		break;
	case AWGHS_CLKSEL_REF_SYNC_1:
	case AWGHS_CLKSEL_REF_SYNC_2:
	case AWGHS_CLKSEL_REF_SYNC_3:
	case AWGHS_CLKSEL_REF_SYNC_4:
	case AWGHS_CLKSEL_REF_SYNC_5:
	case AWGHS_CLKSEL_REF_SYNC_6:
	case AWGHS_CLKSEL_REF_SYNC_7:
	case AWGHS_CLKSEL_REF_SYNC_8:
		regVal = 0x0010;
		UpdateDivReg(slot, frequency);
		break;
	case AWGHS_CLKSEL_FIXED_100M:
	case AWGHS_CLKSEL_FIXED_80M:
	case AWGHS_CLKSEL_FIXED_66M:
		UpdateDivReg(slot, clockSelect);
		regVal = 0x0018;
		break;
	}

	AhsDdsSetFrequency(slot, ddsFrequency);
	// just poke them out
	WriteRegister(slot,AWGHS_CLKGEN_CTRL,regVal);
	shadow->SetClockFreq(frequency);
	
	// enable internal wfmc fpga sample clock
	WriteRegister(slot, AWGHS_WFMC_DCM, 0x0001);

	// remove internal wfmc fpga digital clock manager reset
	WriteRegister(slot, AWGHS_WFMC_DCM, 0x0000);

	// a delay is necessary to allow dcm dll to lock
	StiIDriver::WaituSec(3600);
		

	return status;
}







// ---------------------------------------------------
// API Functions, exported
// ---------------------------------------------------


STISTATUS AwgHsBoardInit (UINT slot, BOOL initHardware, BOOL initMemory)
{
  	STISTATUS			status,
						retVal = STISTATUS_OK;
	StiAwgHsBoard		*thisBoard;
	StiAwgHsShadow		*shadow;
	UINT				bdVer(0);
	UINT				bdRev(0);
	USHORT				initVal=0;
	USHORT				fpgaRev=0;
	USHORT				readdata;

	thisBoard = NULL;
	if (ValidSlot(slot,"AwgHsBoardInit",&thisBoard))
	{
		shadow = thisBoard->GetShadowPtr();

		if (1==sscanf(thisBoard->GetEEProm().GetBoardVersion(),"%02u",&bdVer))
			shadow->SetBoardVersion(bdVer);
		else
			shadow->SetBoardRev(0);

		if (1==sscanf(thisBoard->GetEEProm().GetBoardRevision(),"%02u",&bdRev))
			shadow->SetBoardRev(bdRev);
		else
			shadow->SetBoardRev(0);

		if (bdRev >= AWGHS_LIST_REPLAY_REV)
		{
			ReadRegister (slot, AWGHS_WFMC_VER, &readdata);
			fpgaRev = readdata & 0x00FF;
			if ( fpgaRev < AWGHS_LIST_REPLAY_FPGA_REV)
			{
				TraceDriver("AwgHsBoardInit() FPGA Rev 6 or higher required for Board Revision 11 or higher");
			}
		}

		// intialize registers, relays, etc.
		AhsBoardInit(slot);

		// force hardware to set clock again
		shadow->SetSelectedClock(AWGHS_CLKSEL_NONE);
		status = AwgHsSetClock(slot, AWGHS_CLKSEL_REF_DDS, AWGHS_DEFAULT_CLOCK_FREQ);
		retVal = (status==STISTATUS_ERROR)?status:retVal;
		
		status = AwgHsSetTimeout(slot,AWGHS_CHAN_DUAL,1.0);
		retVal = (status==STISTATUS_ERROR)?status:retVal;

		// set range and filter to default of NONE
		AwgHsSetFilter(slot,AWGHS_CHAN_DUAL,AWGHS_FILTER_NONE,TRUE);
		AwgHsSetRange(slot,AWGHS_CHAN_DUAL,AWGHS_RANGE_NONE,TRUE);
		AwgHsSetOffset(slot,AWGHS_CHAN_DUAL,0.0);
		AwgHsSetGain(slot,AWGHS_CHAN_DUAL,1.0f);
		AwgHsSetForceDacVoltage(slot,AWGHS_CHAN_DUAL,0.0f);
		AwgHsSetOffsetReference(slot,AWGHS_CHAN_DUAL,AWGHS_OFFSET_REF_LOCAL,TRUE);
		AwgHsDisconnect(slot,AWGHS_CHAN_DUAL);
		AwgHsSetDcOutput(slot,AWGHS_CHAN_DUAL,0.0,FALSE);

		// if user wants to initialize memory to "0"
		if (initMemory)
		{
			// clear out wave-name list
			thisBoard->DeleteAllWaveforms(AWGHS_CHAN_1);
			thisBoard->DeleteAllWaveforms(AWGHS_CHAN_2);

			AhsLoadData(slot,AWGHS_CHAN_1,0,AWGHS_MEM_SIZE,&initVal,0);
			AhsLoadData(slot,AWGHS_CHAN_2,0,AWGHS_MEM_SIZE,&initVal,0);
		}
		shadow->SetStartPatternNum(AWGHS_CHAN_1, -1 );
		shadow->SetStartPatternNum(AWGHS_CHAN_2, -1 );
		shadow->SetMarkerPatternNum(AWGHS_CHAN_1, -1 );
		shadow->SetMarkerPatternNum(AWGHS_CHAN_2, -1 );
		shadow->SetStartPatOffset(AWGHS_CHAN_1, 0 );
		shadow->SetStartPatOffset(AWGHS_CHAN_2, 0 );

		AwgHsDisableMarker (slot, AWGHS_CHAN_DUAL, true );

        shadow->SetPatternListEmpty(AWGHS_CHAN_1);
	    shadow->SetPatternListEmpty(AWGHS_CHAN_2);
	    AwgHsResetListStack(slot,AWGHS_CHAN_DUAL);
		
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_1,SYNC_USER_NONE);
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_2,SYNC_USER_NONE);
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_3,SYNC_USER_NONE);
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_4,SYNC_USER_NONE);
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_5,SYNC_USER_NONE);
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_6,SYNC_USER_NONE);
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_7,SYNC_USER_NONE);
	    shadow->SetSyncLineInUse(SYNCBUS_LINE_8,SYNC_USER_NONE);
		
		AwgHsStop(slot,AWGHS_CHAN_DUAL,FALSE);

	}
	else
		status = STISTATUS_ERROR;

	return status;
}


STISTATUS AwgHsLoadWaveName(UINT slot, UINT pin, const char *waveName, ULONG numPoints, float *waveData1, float *waveData2)
{
	StiAwgHsBoard			*board = NULL;
    StiAwgHsShadow		    *shadow = NULL;

	STISTATUS				status;
	UINT					address;
	float					*pWave;
	
	// 32_to_64_porting
	if (ValidSlot(slot,"AwgHsLoadWaveName",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsLoadWaveName",STR_IDX_PIN) &&
		ValueInRange(strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsLoadWaveName",STR_IDX_NAME) &&
		ValueInRange(numPoints,(ULONG)1,(ULONG)AWGHS_MEM_SIZE,"AwgHsLoadWaveName",STR_IDX_PT_CT))
	{
        shadow = board->GetShadowPtr();

		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsLoadWaveName(slot,AWGHS_CHAN_1,waveName,numPoints,waveData1,NULL);
			if (status == STISTATUS_OK)
			{
				if (waveData2 == NULL)
				{
					status = AwgHsLoadWaveName(slot,AWGHS_CHAN_2,waveName,numPoints,waveData1, NULL);			
				}
				else
				{
                    status = AwgHsLoadWaveName(slot,AWGHS_CHAN_2,waveName,numPoints,waveData2, NULL);
				}
			}

			return status;
		}
		if (pin==AWGHS_CHAN_1)
		{
			if (waveData1==NULL)
				return AwgHsError("AwgHsLoadWaveName","Waveform Source Address Invalid");

			pWave = waveData1;
		}

		if (pin==AWGHS_CHAN_2)
		{
			if (waveData1!=NULL)
				pWave = waveData1;
			else if (waveData2!=NULL)
				pWave = waveData2;
			else
				return status = AwgHsError("AwgHsLoadWaveName","Waveform Source Address Invalid");
		}
		try
		{
			address=board->AddWaveform(pin, waveName, numPoints);
		}
		catch (char *str)
		{
			address = AWGHS_MEM_SIZE;
			status = AwgHsError("AwgHsLoadWaveName","Exception Thrown from %s",str);
		}
		if (address < AWGHS_MEM_SIZE)
        {
			status = AwgHsLoadWaveform(slot,pin,address,numPoints,pWave,NULL,TRUE);
            shadow->AddToPatternList(pin, waveName,address, numPoints);
        }
		else
			status = AwgHsError("AwgHsLoadWaveName","Cannot load waveform %s for %d points, Allocation Error",waveName, numPoints);

	}
	else
		status = STISTATUS_ERROR;

	return status;
}


STISTATUS AwgHsLoadWaveNameBinary (UINT slot, UINT pin, const char *waveName, ULONG numPoints, USHORT *binaryData)
{
	StiAwgHsBoard			*board = NULL;
	StiAwgHsShadow		    *shadow = NULL;
    STISTATUS				status;
	UINT					address;
	
	// 32_to_64_porting
	if (ValidSlot(slot,"AwgHsLoadWaveNameBinary",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsLoadWaveNameBinary",STR_IDX_PIN) &&
		ValueInRange(strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsLoadWaveNameBinary",STR_IDX_NAME) &&
		ValueInRange(numPoints,(ULONG)1,(ULONG)AWGHS_MEM_SIZE,"AwgHsLoadWaveNameBinary",STR_IDX_PT_CT))
	{
        shadow = board->GetShadowPtr();

		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsLoadWaveNameBinary(slot,AWGHS_CHAN_1,waveName,numPoints,binaryData);
			if (status == STISTATUS_OK)
				status = AwgHsLoadWaveNameBinary(slot,AWGHS_CHAN_2,waveName,numPoints,binaryData);

			return status;
		}

		try
		{
			address=board->AddWaveform(pin, waveName, numPoints);
		}
		catch (char *str)
		{
			address = AWGHS_MEM_SIZE;
			status = AwgHsError("AwgHsLoadWaveNameBinary","Exception Thrown from %s",str);
		}

		if (address < AWGHS_MEM_SIZE)
        {
            status = AwgHsLoadWaveformBinary(slot,pin,address,numPoints,binaryData,NULL,TRUE);
            shadow->AddToPatternList(pin, waveName, address, numPoints);
        }
		else
			status = AwgHsError("AwgHsLoadWaveName","Cannot load waveform %s for %d points, Allocation Error",waveName, numPoints);

	}
	else
		status = STISTATUS_ERROR;

	return status;	
}


STISTATUS AwgHsUnloadWaveName(UINT slot, UINT pin, const char *waveName)
{
	StiAwgHsBoard			*board = NULL;
	StiAwgHsShadow		    *shadow = NULL;

	if (FALSE == ValidSlot(slot,"AwgHsUnloadWaveName",&board) ||
		FALSE == ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsUnloadWaveName",STR_IDX_PIN))
		return STISTATUS_ERROR;
    
    shadow = board->GetShadowPtr();

	if (board->DeleteWaveform(pin,waveName))
    {
	    shadow->RemoveFromPatternList(pin, waveName);
        return STISTATUS_OK;
    }
	else
		return AwgHsError("AwgHsUnloadWaveName","Wave Name \"%s\" Not In List, Slot %d, Ch %d",waveName,slot,pin);

}

STISTATUS AwgHsSetTimeout (UINT slot, UINT pin, double timeout)
{
	STISTATUS				status = STISTATUS_OK;
	StiAwgHsBoard			*board = NULL;
	
	if (ValidSlot(slot,"AwgHsSetTimeout",&board) ||
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsSetTimeout",STR_IDX_PIN) ||
		ValueInRange(timeout,1.0e-6,20.0,"AwgHsSetTimeout",STR_IDX_TIMEOUT))
	{
		if (pin < AWGHS_CHAN_DUAL)
			board->SetChanTimeout(pin,timeout);	
		else
		{
			board->SetChanTimeout(AWGHS_CHAN_1,timeout);	
			board->SetChanTimeout(AWGHS_CHAN_2,timeout);	
		}
	}
	else
		status = STISTATUS_ERROR;

	return status;
}


const AWGHS_OFFSET_REF OFF_REF_MAP[6] =
{
	AWGHS_OFFSET_REF_DUT_A,
	AWGHS_OFFSET_REF_DUT_A,
	AWGHS_OFFSET_REF_DUT_A,
	AWGHS_OFFSET_REF_DUT_B,
	AWGHS_OFFSET_REF_DUT_B,
	AWGHS_OFFSET_REF_DUT_B
};

static char* connectMode[3] = 
{
    "Single Pos",
    "Single Neg",
    "Differential"
};

static void AnalogBusConnection (UINT slot, UINT pin, AWGHS_CONN_TYPE mode)
{
    char text[64];
	memset( text, 0, sizeof( text ) );
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_AWGHS;
    text[0] = '\0';
    if (mode >= AWGHS_CONN_ABUS_SE_P && mode <= AWGHS_CONN_ABUS_DIFF)
        sprintf (text, "AWGHS%d, %s", pinNumber, connectMode[mode - AWGHS_CONN_ABUS_SE_P]);
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_2, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_4, connection);
    if (mode == AWGHS_CONN_ABUS_SE_P || mode == AWGHS_CONN_ABUS_DIFF)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_2, connection);
    if (mode == AWGHS_CONN_ABUS_SE_N || mode == AWGHS_CONN_ABUS_DIFF)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_4, connection);
}

STISTATUS AwgHsConnect (						  
						UINT slot, 
						UINT pin, 
						AWGHS_CONN_TYPE connection, 
						AWGHS_RANGE range, 
						AWGHS_FILTER filter
					   )
{

	STISTATUS			retVal = STISTATUS_ERROR;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;

	if (ValidSlot(slot,"AwgHsConnect",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsConnect",STR_IDX_PIN) &&
		ValueInRange(range,AWGHS_RANGE_1V,AWGHS_RANGE_NO_CHANGE,"AwgHsConnect",STR_IDX_RANGE) &&
		ValueInRange(filter,AWGHS_FILTER_22MHZ,AWGHS_FILTER_NO_CHANGE,"AwgHsConnect",STR_IDX_FILTER))
		
	{
		shadow = board->GetShadowPtr();
		if (pin == AWGHS_CHAN_DUAL)
		{
			shadow->SetConnection(AWGHS_CHAN_1,connection);
			shadow->SetConnection(AWGHS_CHAN_2,connection);
		}
		else
			shadow->SetConnection(pin,connection);
        AnalogBusConnection (slot, pin, connection);
		// all functions accept dual channel argument
		AwgHsSetRange(slot,pin,range,TRUE);
		AwgHsSetFilter(slot,pin,filter,TRUE);

		// perform the connection
		AhsConnect(slot,pin,connection);

		// shadow the connection
		retVal = STISTATUS_OK;
	}
		
	return retVal;
}


// Set DAC sample clock source and frequency
// Notes:	Both channels use same sample clock source.
//			External and fixed clock source selections only store
//			user provided frequency for future reference.
STISTATUS AwgHsSetClock (
						 UINT slot, 
						 AWGHS_CLKSEL clockSelect, 
						 double frequency
						)
{
	STISTATUS		retVal = STISTATUS_OK;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;

	if (
		ValidSlot(slot,"AwgHsSetClock",&board) &&
		ValueInRange(clockSelect,AWGHS_CLKSEL_EXT_SYS,AWGHS_CLKSEL_NONE,"AwgHsSetClock",STR_IDX_CLKSEL) &&
		ValueInRange(frequency,AWGHS_MIN_CLOCK_FREQUENCY,AWGHS_MAX_CLOCK_FREQUENCY,"AwgHsSetClock",STR_IDX_FREQ)
	   )
	{
		shadow = board->GetShadowPtr();

		if ((shadow->GetClockFreq() != frequency) ||
			(shadow->GetSelectedClock() != clockSelect))
		{
			retVal = ProgramClockHardware(slot,clockSelect,frequency);
		}
	}
	else
		retVal = STISTATUS_ERROR;

	return retVal;
}


// Select a clock source/type
// Note:	Both channels use same sample clock source.
STISTATUS AwgHsSelectClock (UINT slot, AWGHS_CLKSEL clockSelect)
{
	STISTATUS			status = STISTATUS_OK;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;
	double				currentFrequency;

	if (ValidSlot(slot,"AwgHsSelectClock",&board) &&
		ValueInRange(clockSelect,AWGHS_CLKSEL_EXT_SYS,AWGHS_CLKSEL_NONE,"AwgHsSelectClock",STR_IDX_CLKSEL))
		
	{
		shadow = board->GetShadowPtr();

		if (shadow->GetSelectedClock() != clockSelect)
		{
			currentFrequency = shadow->GetClockFreq();
			status = ProgramClockHardware(slot,clockSelect,currentFrequency);	
		}
	}
	else
		status = STISTATUS_ERROR;

	return status;
}


STISTATUS AwgHsLoadWaveform (UINT slot, UINT pin, ULONG address, ULONG numPoints, float *waveChan1, float *waveChan2, BOOL argsChecked)
{
	STISTATUS		status = STISTATUS_OK;
	USHORT			*binaryDataArray;
	ULONG			i;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;
	float			*pWaveData,
					thisPoint,
					sign;
	BOOL			clipped;

	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsLoadWaveform") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsLoadWaveform",STR_IDX_PIN) && 
		 ValidAddressParameters(address,numPoints,"AwgHsLoadWaveform") &&
		 ValidSourceArrays(waveChan1,waveChan2,"AwgHsLoadWaveform")))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsLoadWaveform(slot,AWGHS_CHAN_1,address,numPoints,waveChan1,NULL,TRUE);
			if (status == STISTATUS_OK)
			{
				if (waveChan2 == NULL)
				{
					status = AwgHsLoadWaveform(slot,AWGHS_CHAN_2,address,numPoints,waveChan1,NULL,TRUE);
				}
				else
				{
					status = AwgHsLoadWaveform(slot,AWGHS_CHAN_2,address,numPoints,waveChan2,NULL,TRUE);
				}
			}
			
			return status;
		}
		AwgHsStop(slot,pin,TRUE);
		board = AwgHsGetTestHeadBoard(slot);
		shadow = board->GetShadowPtr();
		if (pin==AWGHS_CHAN_1 && waveChan1!=NULL)
			pWaveData = waveChan1;
		else if (pin==AWGHS_CHAN_2 && waveChan2!=NULL)
			pWaveData = waveChan2;
		else
			pWaveData = waveChan1;
		
		binaryDataArray = new USHORT[numPoints];
		if (binaryDataArray != NULL)
		{
			// get calibration factors, if they exist

			// load binary array
			clipped = FALSE;
			for(i=0;i<numPoints;i++)
			{
				thisPoint = pWaveData[i];
				sign = thisPoint < 0.0f ? -1.0f : 1.0f;

				if (thisPoint < -1.0f || thisPoint > +1.0f)
				{
					thisPoint = 1.0f * sign;
					clipped = TRUE;
				}
				binaryDataArray[i] = ((FDAC_WORD-1)&((USHORT)(((FDAC_FLOAT*thisPoint)+(FDAC_FLOAT-1.0f))/2.0f)))<<MSB_ALIGNMENT;
			}

			ManageClockQueue(slot,PUSH);
			AhsLoadData (slot,pin,address,numPoints,binaryDataArray,TRUE);
			delete[] binaryDataArray;
			ManageClockQueue(slot,POP);
			if (clipped==TRUE)
				AwgHsError("AwgHsLoadWaveform","Waveform Data Truncated, Slot %d, Ch %d",slot, pin);

			shadow->SetAddress(pin,address);
			shadow->SetNumPoints(pin,numPoints);
		}
		else
			status = AwgHsError("AwgHsLoadWaveform","Memory Allocation Error Slot %d, Ch %d",slot,pin);
	}
	else
		status = STISTATUS_ERROR;

	return status;
}


STISTATUS AwgHsLoadWaveformBinary(UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *wave1, USHORT *wave2, BOOL argsChecked)
{
	STISTATUS		status = STISTATUS_OK;
	USHORT			*binaryDataArray;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;


	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsLoadWaveformBinary") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsLoadWaveformBinary",STR_IDX_PIN) && 
		 ValidAddressParameters(address,numPoints,"AwgHsLoadWaveformBinary") &&
		 ValidSourceArrays(wave1,wave2,"AwgHsLoadWaveformBinary")))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsLoadWaveformBinary(slot,AWGHS_CHAN_1,address,numPoints,wave1,NULL,TRUE);
			if (status == STISTATUS_OK)
			{
				if ( wave2 == NULL)
				{
				status = AwgHsLoadWaveformBinary(slot,AWGHS_CHAN_2,address,numPoints,wave1,NULL,TRUE);
				}
				else
				{
					status = AwgHsLoadWaveformBinary(slot,AWGHS_CHAN_2,address,numPoints,wave2,NULL,TRUE);
				}
			}
			
			return status;
		}
		AwgHsStop(slot,pin,TRUE);
		board = AwgHsGetTestHeadBoard(slot);
		shadow = board->GetShadowPtr();
		if (pin==AWGHS_CHAN_1 && wave1!=NULL)
			binaryDataArray = wave1;
		else if (pin==AWGHS_CHAN_2 && wave2!=NULL)
			binaryDataArray = wave2;
		else
			binaryDataArray = wave1;
		
		// get calibration factors, if they exist
		ManageClockQueue(slot,PUSH);
		AhsLoadData (slot,pin,address,numPoints,binaryDataArray,TRUE);
		ManageClockQueue(slot,POP);
		shadow->SetAddress(pin,address);
		shadow->SetNumPoints(pin,numPoints);
	}
	else
		status = STISTATUS_ERROR;

	return status;	
}


STISTATUS AwgHsUnloadAllWaveNames (UINT slot, UINT pin)
{
	STISTATUS		status = STISTATUS_OK;
	StiAwgHsBoard	*board;
	
	if (ValidSlot(slot,"AwgHsUnloadAllWaveNames",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsUnloadAllWaveNames",STR_IDX_PIN))
	{
		if (pin==AWGHS_CHAN_DUAL)
		{
			board->DeleteAllWaveforms(AWGHS_CHAN_1);
			board->DeleteAllWaveforms(AWGHS_CHAN_2);
		}
		else
			board->DeleteAllWaveforms(pin);
	}
	else
		status = STISTATUS_ERROR;

	return status;
}


STISTATUS AwgHsLoadMarkerByName (UINT slot, UINT pin, const char *waveName, USHORT *mrkrArray, ULONG numPoints)
{
	STISTATUS				status = STISTATUS_OK;
	StiAwgHsBoard			*board;
	AWGHS_WAVEFORM_TYPE		thisWaveform;
	ULONG					pointCount;
	// 32_to_64_porting
	if (ValidSlot(slot,"AwgHsLoadMarkerName",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsLoadMarkerName",STR_IDX_PIN) &&
		ValueInRange(strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsLoadMarkerByName",STR_IDX_NAME) &&
		ValidSourceArrays(mrkrArray,NULL,"AwgHsLoadMarkerName"))
	{
			
		UINT  idx = 0;
		if (board->GetWaveform(pin,waveName,thisWaveform, idx))
		{		
			StiAwgHsShadow	*shadow = board->GetShadowPtr();
			shadow->SetMarkerPatternNum( pin, idx );

			pointCount = thisWaveform.numPoints;
			if (numPoints!=0)
				pointCount = numPoints;

			status = AwgHsLoadMarker(slot,pin,thisWaveform.address,pointCount,mrkrArray,NULL,TRUE);
		}
		else
			status = AwgHsError("AwgHsLoadMarkerName","Wavename \"%s\" Not in list; Slot %d, Ch %d",waveName,slot,pin);
	}
	return status;
}
	

STISTATUS AwgHsLoadMarker (UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *mrkrArray1, USHORT *mrkrArray2, BOOL argsChecked)
{
	STISTATUS	status = STISTATUS_OK;
	USHORT		*dataPtr=NULL;


	if (ValidSlot(slot,"AwgHsLoadMarker") &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsLoadMarker",STR_IDX_PIN) &&
		ValidAddressParameters(address,numPoints,"AwgHsLoadMarker") &&
		ValidSourceArrays(mrkrArray1,mrkrArray2,"AwgHsLoadMarker"))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsLoadMarker(slot,AWGHS_CHAN_1,address,numPoints,mrkrArray1,NULL,TRUE);
			if (status == STISTATUS_OK)
			{
				if ( mrkrArray2 == NULL)
				{
					status = AwgHsLoadMarker(slot,AWGHS_CHAN_2,address,numPoints,mrkrArray1,NULL,TRUE);
				}
				else
				{
					status = AwgHsLoadMarker(slot,AWGHS_CHAN_2,address,numPoints,mrkrArray2,NULL,TRUE);
				}
			}
			return status;
		}

		AwgHsStop(slot,pin,TRUE);
		// at least one array is valid at this point
		dataPtr = mrkrArray1;
		if (dataPtr == NULL && mrkrArray2 != NULL)
			dataPtr = mrkrArray2;

		ManageClockQueue(slot,PUSH);
		AhsLoadMarker(slot,pin,address,numPoints,dataPtr);
		ManageClockQueue(slot,POP);
	}
	else
		status = STISTATUS_ERROR;
		
	return status;
}

STISTATUS AwgHsSetMarkerByName (UINT slot, UINT pin, const char *waveName, USHORT data)
{
	STISTATUS				status = STISTATUS_OK;
	StiAwgHsBoard			*board;
	AWGHS_WAVEFORM_TYPE		thisWave;
	// 32_to_64_porting
	if (ValidSlot(slot,"AwgHsSetMarkerByName",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsSetMarkerByName",STR_IDX_PIN) &&
		ValueInRange(strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsSetMarkerByName",STR_IDX_NAME))
	{
		UINT  idx = 0;
		if (board->GetWaveform(pin,waveName,thisWave, idx))
		{
			status = AwgHsSetMarker(slot,pin,thisWave.address,thisWave.numPoints,data,TRUE);

			StiAwgHsShadow	*shadow = board->GetShadowPtr();
			if ( data )
			{
				shadow->SetMarkerPatternNum( pin, idx );
			}
			else
			{
				shadow->SetMarkerPatternNum( pin, -1 );
			}
		}
		else
			status = AwgHsError("AwgHsSetMarkerByName","Wave name \"%s\" not in list; Slot %d, Ch %d",waveName,slot,pin);
	}
	else
		status = STISTATUS_ERROR;

	return status;
}

STISTATUS AwgHsSetMarker (UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT data, BOOL argsChecked)
{
	STISTATUS	status = STISTATUS_OK;
	USHORT		*dataPtr=NULL;

	if (ValidSlot(slot,"AwgHsSetMarker") &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsSetMarker",STR_IDX_PIN) &&
		ValidAddressParameters(address,numPoints,"AwgHsSetMarker"))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsSetMarker(slot,AWGHS_CHAN_1,address,numPoints,data,TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsSetMarker(slot,AWGHS_CHAN_2,address,numPoints,data,TRUE);

			return status;
		}

		// at least one array is valid at this point
		dataPtr = new USHORT[numPoints];
		if (dataPtr == NULL)
		{
			return AwgHsError("AwgHsSetMarker","Memory Allocation Error; Slot %d, Ch %d",slot,pin);
		}
		AwgHsStop(slot,pin,TRUE);
		memset(dataPtr,data,numPoints*sizeof(USHORT));

		ManageClockQueue(slot,PUSH);
		AhsLoadMarker(slot,pin,address,numPoints,dataPtr);
		ManageClockQueue(slot,POP);

		delete[] dataPtr;
	}
	else
		status = STISTATUS_ERROR;
		
	return status;

}


const STEPREG RANGE_MASK	= (CH_0DB_SEL | CH_12DB_SEL); 
const STEPREG RANGE_MAP[AWGHS_RANGE_NO_CHANGE] = {CH_0DB_SEL,CH_12DB_SEL,0};

STISTATUS AwgHsSetRange (UINT slot, UINT pin, AWGHS_RANGE range, BOOL argsChecked)
{
	STISTATUS			status = STISTATUS_OK;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;
	STEPREG				reg;
	AWGHS_OFFSET_REF	reference;
	float				shadowedGain,
						shadowedOffset;

	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsSetRange") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsSetRange",STR_IDX_PIN) &&
		 ValueInRange(range,AWGHS_RANGE_1V,AWGHS_RANGE_NO_CHANGE,"AwgHsSetRange",STR_IDX_RANGE)))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsSetRange (slot,AWGHS_CHAN_1,range,TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsSetRange(slot,AWGHS_CHAN_2,range,TRUE);
			return status;
		}

		if (range < AWGHS_RANGE_NO_CHANGE)
		{
			board = AwgHsGetTestHeadBoard(slot);
			shadow = board->GetShadowPtr();
			shadow->SetRange(pin,range);
			shadowedGain = shadow->GetGain(pin);
			AwgHsSetGain(slot,pin,shadowedGain);
			reference = shadow->GetReference(pin);
			if (reference == AWGHS_OFFSET_REF_LOCAL)
			{
				shadowedOffset = shadow->GetOffset(pin);
				AwgHsSetOffset(slot,pin,shadowedOffset);
			}

			// read modify write 
			reg = GetShadowedRegister(slot,AWGHS_CHAN_RLY(pin));
			// remove range setting for this channel, using active LOW logic
			reg |= RANGE_MASK;
			reg &= ~RANGE_MAP[range];
			WriteRegister(slot,AWGHS_CHAN_RLY(pin),reg);
		}
	}
	else
		status = STISTATUS_ERROR;

	return status;
}

const STEPREG FILTER_MASK = (CH_22MHZ_SEL | CH_10MHZ_SEL | CH_NOLPF_SEL);
const STEPREG FILTER_MAP[AWGHS_FILTER_NO_CHANGE] = {CH_22MHZ_SEL,CH_10MHZ_SEL,CH_NOLPF_SEL,0};
STISTATUS AwgHsSetFilter (UINT slot, UINT pin, AWGHS_FILTER filter, BOOL argsChecked)
{
	STISTATUS			status = STISTATUS_OK;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;
	STEPREG				reg;
	AWGHS_OFFSET_REF	reference;
	float				shadowedGain,
						shadowedOffset;

	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsSetFilter") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsSetFilter",STR_IDX_PIN) &&
		 ValueInRange(filter,AWGHS_FILTER_22MHZ,AWGHS_FILTER_NO_CHANGE,"AwgHsSetFilter",STR_IDX_FILTER)))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsSetFilter (slot,AWGHS_CHAN_1,filter,TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsSetFilter(slot,AWGHS_CHAN_2,filter,TRUE);
			return status;
		}

		if (filter < AWGHS_FILTER_NO_CHANGE)
		{
			board = AwgHsGetTestHeadBoard(slot);
			shadow = board->GetShadowPtr();
			shadow->SetFilter(pin,filter);
			shadowedGain = shadow->GetGain(pin);
			AwgHsSetGain(slot,pin,shadowedGain);
			reference = shadow->GetReference(pin);
			if (reference == AWGHS_OFFSET_REF_LOCAL)
			{
				shadowedOffset = shadow->GetOffset(pin);
				AwgHsSetOffset(slot,pin,shadowedOffset);
			}

			// read modify write 
			reg = GetShadowedRegister(slot,AWGHS_CHAN_RLY(pin));
			// remove filter setting for this channel, using active LOW logic
			reg |= FILTER_MASK;
			reg &= ~FILTER_MAP[filter];
			WriteRegister(slot,AWGHS_CHAN_RLY(pin),reg);
		}
	}
	else
		status = STISTATUS_ERROR;

	return status;
}

// basic 
inline static void SetGainDac(UINT slot, UINT pin, float voltage)
{
	USHORT dacWord;
	dacWord = (GDAC_WORD-1) & (USHORT) (voltage * (GDAC_FLOAT-1.0f) / 1.25f);
	WriteRegister(slot,AWGHS_GAIN(pin),dacWord);
}

STISTATUS AwgHsSetGain (UINT slot, UINT pin, float factor)
{
	STISTATUS			status = STISTATUS_OK;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;
	StiAwgHsCalibration	*cal;
	float				correction=1.2f,
						voltage,
						fullScaleVoltage=1.2f;
	AWGHS_RANGE			range;
	AWGHS_FILTER		filter;
	AWGHS_CONN_TYPE		connection;
	UINT				pole;

	if (ValidSlot(slot,"AwgHsSetGain",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsSetGain",STR_IDX_PIN) &&
		ValueInRange(factor,0.0f,1.0f,"AwgHsSetGain",STR_IDX_GAIN))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsSetGain(slot,AWGHS_CHAN_1,factor);
			if (status == STISTATUS_OK)
				status = AwgHsSetGain(slot,AWGHS_CHAN_2,factor);
			return status;
		}
		shadow = board->GetShadowPtr();
		shadow->SetGain(pin,factor);
		if (CCV_PASSED == board->GetCalibrated())
		{
			range = shadow->GetRange(pin);
			filter = shadow->GetFilter(pin);
			connection = shadow->GetConnection(pin);
			if (
				range < AWGHS_RANGE_NONE && 
				filter < AWGHS_FILTER_NONE &&
				connection < AWGHS_CONN_NONE
			   )
			{
				pole = CONN_POLE_MAP[connection];
				cal = board->GetCalibration();
				correction = cal->GetGainDacGain(pin-1,pole,range,filter);
				fullScaleVoltage = cal->GetGainDacFsVolt(pin-1,pole,range,filter);
			}
		}
		voltage = fullScaleVoltage - ((1.0f - factor)*correction);
		if (voltage < 0.0f)
			voltage = 0.0f;
		SetGainDac(slot,pin,voltage);
	}
	else
		status = STISTATUS_ERROR;

	return status;
}


STISTATUS AwgHsSetOffsetReference (UINT slot, UINT pin, AWGHS_OFFSET_REF offset, BOOL argsChecked)
{
	STISTATUS	status = STISTATUS_OK;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;

	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsSetOffsetReference") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsSetOffsetReference",STR_IDX_PIN) &&
		 ValueInRange(offset,AWGHS_OFFSET_REF_LOCAL,AWGHS_OFFSET_REF_NO_CHANGE,"AwgHsSetOffsetReference",STR_IDX_OFF_REF)))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsSetOffsetReference(slot,AWGHS_CHAN_1,offset, TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsSetOffsetReference(slot,AWGHS_CHAN_2,offset, TRUE);
			return status;
		}
		if (offset != AWGHS_OFFSET_REF_NO_CHANGE)
		{
			board = AwgHsGetTestHeadBoard(slot);
			shadow = board->GetShadowPtr();
			shadow->SetReference(pin,offset);
			AhsSetOffsetReference(slot,pin,offset);
		}
	}
	else
		status = STISTATUS_ERROR;
	
	return status;
}
	
inline static void SetOffsetDac (UINT slot, UINT pin, float value)
{
	USHORT dacWord;
	dacWord = (ODAC_WORD-1)&((USHORT)(((ODAC_FLOAT*(value/ODAC_MAX_VOLT))+(ODAC_FLOAT-1.0f))/2.0f));
	WriteRegister(slot,AWGHS_OFFSET(pin),dacWord);
}


STISTATUS AwgHsSetOffset (UINT slot, UINT pin, float voltage)
{
	STISTATUS			status = STISTATUS_OK;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;
	StiAwgHsCalibration	*cal;
	AWGHS_CONN_TYPE		connection;
	AWGHS_RANGE			range;
	AWGHS_FILTER		filter;
	float				offset=0.0f,
						gain=1.0f,
						voltSet;
	UINT				pole;

	if (ValidSlot(slot,"AwgHsSetOffset",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsSetOffset",STR_IDX_PIN) &&
		ValueInRange(voltage,-1.5f,+1.5f,"AwgHsSetOffset",STR_IDX_OFFSET))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsSetOffset(slot,AWGHS_CHAN_1,voltage);
			if (status == STISTATUS_OK)
				status = AwgHsSetOffset(slot,AWGHS_CHAN_2,voltage);
			return status;
		}
		shadow = board->GetShadowPtr();
		shadow->SetOffset(pin,voltage);
		shadow->SetReference(pin,AWGHS_OFFSET_REF_LOCAL);
		AhsSetOffsetReference(slot,pin,AWGHS_OFFSET_REF_LOCAL);
		// use calibration if it exists
		if (CCV_PASSED == board->GetCalibrated())
		{
			cal = board->GetCalibration();
			connection = shadow->GetConnection(pin);
			range = shadow->GetRange(pin);
			filter = shadow->GetFilter(pin);
			
			// if a connection is defined
			if (connection < AWGHS_CONN_NONE)
			{
				pole = CONN_POLE_MAP[connection];
				offset = cal->GetOffsetDacOffset(pin-1,pole);
				gain = cal->GetOffsetDacGain(pin-1,pole);
			}
		}
		voltSet = voltage*gain - offset;
		SetOffsetDac(slot,pin,voltSet);
	}
	else
		status = STISTATUS_ERROR;

	return status;
}

inline static void SetForceDac(UINT slot, UINT pin, float voltage)
{
	USHORT dacWord;
	dacWord = ((FDAC_WORD-1)&((USHORT)(((FDAC_FLOAT*voltage)+(FDAC_FLOAT-1.0f))/2.0f)))<<MSB_ALIGNMENT;
	WriteRegister(slot,AWGHS_FORCE(pin),dacWord);
}

STISTATUS AwgHsSetDcOutput (UINT slot, UINT pin, float voltage, BOOL argsChecked)
{
	STISTATUS			status = STISTATUS_OK;
	float				forceVolt,
						offsetVolt,
						sign,
						forceDacOffset,
						gainFactor;
	StiAwgHsBoard		*board;
	StiAwgHsShadow		*shadow;
	StiAwgHsCalibration	*cal;
	AWGHS_CONN_TYPE		connection;
	AWGHS_RANGE			range;
	AWGHS_FILTER		filter;
	BOOL				errFlag;

	
	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsSetDcOutput") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsSetDcOutput",STR_IDX_PIN) &&
		 ValueInRange(voltage,-2.5f,2.5f,"AwgHsSetDcOutput",STR_IDX_DC_VOLT)))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsSetDcOutput(slot,AWGHS_CHAN_1,voltage,TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsSetDcOutput(slot,AWGHS_CHAN_2,voltage,TRUE);
			return status;
		}
		board = AwgHsGetTestHeadBoard(slot);
		shadow = board->GetShadowPtr();
		cal = board->GetCalibration();
		connection = shadow->GetConnection(pin);
		range = shadow->GetRange(pin);
		filter = shadow->GetFilter(pin);
		gainFactor = shadow->GetGain(pin);
		forceDacOffset = cal->GetForceDacOffset(pin-1,0,range,filter);

		shadow->SetDcOutput( pin, voltage );
		sign = (voltage < 0.0)?-1.0f:1.0f;
		forceVolt = sign * voltage;
		offsetVolt = 0.0;
		if (forceVolt > 1.0f)
		{
			offsetVolt = forceVolt - 1.0f;
			forceVolt = 1.0f;
		}
		forceVolt *= sign;
		// if gain factor is not unity, somebody's doing something strange with DC offset
		if (gainFactor < 1.0f)
			forceVolt = forceVolt - (forceDacOffset/gainFactor);
		else
		{
			forceVolt = forceVolt - forceDacOffset;
			AwgHsSetGain(slot,pin,1.0f);
		}

		errFlag = FALSE;
		if (forceVolt > 1.0f)
		{
			forceVolt = 1.0f;
			errFlag = TRUE;
		}
		else if (forceVolt < -1.0f)
		{
			forceVolt = -1.0f;
			errFlag = TRUE;
		}
		offsetVolt *= sign;
		AwgHsSetOffset(slot,pin,offsetVolt);
		SetForceDac(slot,pin,forceVolt);
		if (errFlag)
		{
			AwgHsError ("AwgHsSetDcOutput","Gain Factor and Force DAC Offset Exceed Maximum Output");
		}
	}
	else
		status = STISTATUS_ERROR;

	return status;
}



STISTATUS AwgHsDisconnect (UINT slot, UINT pin)
{
	STISTATUS	status = STISTATUS_OK;
	status = AwgHsConnect(slot,pin,AWGHS_CONN_NONE,AWGHS_RANGE_NO_CHANGE,AWGHS_FILTER_NO_CHANGE);
	return status;
}

STISTATUS AwgHsStartByName (UINT slot, UINT pin, const char *waveName, ULONG numPoints, ULONG offset, USHORT loopCount, AWGHS_TRIGGER trigger)
{
	STISTATUS				status = STISTATUS_OK;
	StiAwgHsBoard			*board;
	AWGHS_WAVEFORM_TYPE		thisWaveform;
	ULONG					startAddress,
							pointCount,
							availablePoints;
	// 32_to_64_porting
	if (ValidSlot(slot,"AwgHsStartByName",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsStartByName",STR_IDX_PIN) &&
		ValueInRange(strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsStartByName",STR_IDX_NAME) &&
		ValueInRange(numPoints,(ULONG)0,(ULONG)AWGHS_MEM_SIZE,"AwgHsStartByName",STR_IDX_PT_CT) &&
		ValueInRange(trigger,AWGHS_TRIGGER_CPU,AWGHS_TRIGGER_CHAN_1,"AwgHsStartByName",STR_IDX_TRIG_SRC))
	{
		UINT idx = 0;
		if (board->GetWaveform(pin,waveName,thisWaveform, idx))
		{
			StiAwgHsShadow	*shadow = board->GetShadowPtr();

			if (offset >= thisWaveform.numPoints)
			{
				AwgHsError("AwgHsStartByName","Offset %d > waveform size %d, Slot %d Ch %d",offset,thisWaveform.numPoints,slot,pin);
				offset = 0;
			}

			startAddress = thisWaveform.address + offset;
			availablePoints = thisWaveform.numPoints - offset; 
			if (numPoints == 0)
				pointCount = availablePoints;
			else
				pointCount = numPoints;

			if (pointCount > availablePoints)
			{
				pointCount = availablePoints;
				AwgHsError("AwgHsStartByName","Requested Point Count %d > Points available %d, Slot %d Ch %d",numPoints,availablePoints,slot,pin);
			}
			shadow->SetStartPatternNum( pin, idx );
			shadow->SetStartPatOffset( pin, offset );
			status = AwgHsStart(slot,pin,startAddress,pointCount,loopCount,trigger,TRUE);
		}
		else
			status = AwgHsError("AwgHsStartByName","Waveform \"%s\" not in list; Slot %d, Ch %d",waveName,slot,pin);
		
	}

	return status;
}

STISTATUS AwgHsStart (
					  UINT slot, 
					  UINT pin, 
					  ULONG startAddress, 
					  ULONG numPoints, 
					  USHORT loopCount, 
					  AWGHS_TRIGGER trigger,
					  BOOL argsChecked
					 )
{
	STISTATUS		status = STISTATUS_OK;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;
	STEPREG			regVal,
					wfCtrlBits,
					wfListCtlBits,
					mask;
	UINT			syncBusLine;
	int				lineInUse;

	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsStart") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsStart",STR_IDX_PIN) &&
		 ValidAddressParameters(startAddress,numPoints,"AwgHsStart") &&
		 ValueInRange(trigger,AWGHS_TRIGGER_CPU,AWGHS_TRIGGER_CHAN_1,"AwgHsStart",STR_IDX_TRIG_SRC)))
	{
		if (pin==AWGHS_CHAN_DUAL)
		{
			// process channel 2 first for dual trigger capability
			status = AwgHsStart (slot,AWGHS_CHAN_2,startAddress,numPoints,loopCount,AWGHS_TRIGGER_CHAN_1,TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsStart (slot,AWGHS_CHAN_1,startAddress,numPoints,loopCount,trigger,TRUE);
			return status;
		}

		board = AwgHsGetTestHeadBoard(slot);
		shadow = board->GetShadowPtr();
		shadow->SetTrigger(pin,trigger);
		shadow->SetLoopCount(pin,loopCount);

		//
		//	for GDT
		//
		shadow->SetAddress(pin, startAddress);
		shadow->SetStartPatNumPts(pin, numPoints);

		// clear CPU trigger flag in control register
		AwgHsWfCtrlSet(slot,pin,0,WF_CTL_CPU_TRIG);
		// set up LIST control register to push waveform onto stack
		WriteRegister(slot,AWGHS_LIST_CTRL(pin),WF_LIST_RESET);
		WriteRegister(slot,AWGHS_LIST_CTRL(pin),(WF_LIST_RESET | WF_LIST_PUSH));
		WriteRegister(slot,AWGHS_LIST_CTRL(pin),0);

		// load address, length, loop count to LIST data registers
		regVal = (STEPREG)(startAddress & 0xffff);
		WriteRegister ( slot, AWGHS_LIST_ADDR_L(pin), regVal);
		regVal = (STEPREG)((startAddress>>16) & 0xffff);
		WriteRegister (slot, AWGHS_LIST_ADDR_H(pin), regVal);

		regVal = (STEPREG)((numPoints-1) & 0xffff);
		WriteRegister ( slot, AWGHS_LIST_LEN_L(pin), regVal);
		regVal = (STEPREG)(((numPoints-1)>>16) & 0xffff);
		WriteRegister ( slot, AWGHS_LIST_LEN_H(pin), regVal);

		// place loop count in register, set List ctrl
		wfListCtlBits = (WF_LIST_PUSH | WF_LIST_START_IMM_OOP); 
		if (loopCount > 0)
		{
			regVal = (STEPREG)((loopCount-1) & 0xffff);
		}
		else
		{
			regVal = (STEPREG)(0);
			wfListCtlBits |= WF_LIST_LOOP_INF;
		}
		WriteRegister (slot, AWGHS_LIST_LOOP(pin), regVal);

		// set-up the trigger
		switch (trigger) 
		{
		case AWGHS_TRIGGER_SW:
			wfCtrlBits = 0;
			wfListCtlBits |= WF_LIST_CPU_TRIG;
			break;
		case AWGHS_TRIGGER_CPU:
			wfCtrlBits = WF_CTL_CPU_TRIG;
			wfListCtlBits |= WF_LIST_CPU_TRIG;
			shadow->SetRunningStatus(pin,TRUE);
			break;
		case AWGHS_TRIGGER_SYNC_1:
		case AWGHS_TRIGGER_SYNC_2:
		case AWGHS_TRIGGER_SYNC_3:
		case AWGHS_TRIGGER_SYNC_4:
		case AWGHS_TRIGGER_SYNC_5:
		case AWGHS_TRIGGER_SYNC_6:
		case AWGHS_TRIGGER_SYNC_7:
		case AWGHS_TRIGGER_SYNC_8:
			syncBusLine = (trigger - AWGHS_TRIGGER_SYNC_1);
			wfCtrlBits = 0;
			lineInUse = shadow->IsSyncBusLineInUse((SYNCBUS_LINE) syncBusLine);
			if (lineInUse == SYNC_USER_NONE || lineInUse == SYNC_USER_TRIGGER)
			{
				shadow->SetSyncLineInUse((SYNCBUS_LINE)syncBusLine,SYNC_USER_TRIGGER);//TRUE);
				AhsSyncBusDirectionControl(slot,syncBusLine,RECEIVE,ENABLE);
                SyncBusConnection (slot, pin, 2, (SYNCBUS_LINE) (trigger - AWGHS_TRIGGER_SYNC_1));
				wfCtrlBits = (syncBusLine << AWGHS_SYNCBUS_TRIGGER_SHIFT);
				wfListCtlBits |= WF_LIST_SBUS_TRIG;
				shadow->SetRunningStatus(pin,TRUE);
			}
			else
				status = AwgHsError("AwgHsStart","SyncBus Line %d in use",syncBusLine+1);
			break;
		case AWGHS_TRIGGER_CHAN_1:
			// this is the set up for dual trigger
			wfCtrlBits = 0;
			wfListCtlBits |= WF_LIST_DUAL_TRIG;
			shadow->SetRunningStatus(pin,TRUE);
			break;
		default:
			// don't set any trigger bits
			wfCtrlBits = 0;
			wfListCtlBits = 0;
			break;
		}
		
		// write list control register, pushing parameters onto stack
		WriteRegister(slot,AWGHS_LIST_CTRL(pin),wfListCtlBits);
		// write control register
		mask = (WF_CTL_SBUS_MASK | WF_CTL_CPU_TRIG);
		AwgHsWfCtrlSet(slot,pin,wfCtrlBits,mask);

	}
	else
		status = STISTATUS_ERROR;

	return status;
}

const STEPREG TRIG_SRC_MAP[AWGHS_TRIGGER_LAST_ENUM] =
{
	WF_LIST_CPU_TRIG,	// trigger on CPU
	WF_LIST_SBUS_TRIG,	// trigger on SYNCBUS x signal
	WF_LIST_SBUS_TRIG,	// ...
	WF_LIST_SBUS_TRIG,
	WF_LIST_SBUS_TRIG,
	WF_LIST_SBUS_TRIG,
	WF_LIST_SBUS_TRIG,
	WF_LIST_SBUS_TRIG,
	WF_LIST_SBUS_TRIG,	// 
	0,					// Software trigger not used as a source
	WF_LIST_DUAL_TRIG,	// channel 1 is the trigger source, valid for channel 2 only
	WF_LIST_PREV_TRIG,	// list mode only, trigger on previous waveform source completion
};

STISTATUS AwgHsTrigger (UINT slot, UINT pin, AWGHS_TRIGGER trigger, USHORT listLoopCount, AWGHS_TRIGGER replayTrigger,BOOL dualTrigger)
{
	STISTATUS		status = STISTATUS_OK;
	STEPREG			regVal=0,regBits = 0,
					mask=0;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;
	UINT			syncBusLine;
	int				lineInUse, inPin;


	if (ValidSlot(slot,"AwgHsTrigger") &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsTrigger",STR_IDX_PIN) &&
		ValueInRange(trigger,AWGHS_TRIGGER_CPU,AWGHS_TRIGGER_SYNC_8,"AwgHsTrigger",STR_IDX_TRIG_SRC) &&
		ValueInRange(listLoopCount,(USHORT)0,(USHORT)65535,"AwgHsTrigger",STR_IDX_LIST_RPLY))
	{
		// Channel 1 Will start with chan 1 setup in AwgHsStart(DIG_DUAL_CHAN)
		// start by setting trigger bit on the Channel 1
		board = AwgHsGetTestHeadBoard(slot);
		shadow = board->GetShadowPtr();
		inPin = pin;
		if (pin == AWGHS_CHAN_DUAL)
		{
			shadow->SetRunningStatus(AWGHS_CHAN_2,TRUE);
		    shadow->SetListPlayed(AWGHS_CHAN_2,TRUE);
			shadow->SetTrigger(AWGHS_CHAN_2,trigger);
		    pin = AWGHS_CHAN_1;			
		}
		shadow->SetRunningStatus(pin,TRUE);

		shadow->SetTrigger(pin,trigger);
        
        shadow->SetListPlayed(pin,TRUE);
		// set-up the trigger source 
	
		if (trigger == AWGHS_TRIGGER_CPU)
		{
			regVal = WF_CTL_CPU_TRIG;
			mask = WF_CTL_CPU_TRIG;
		}
		else 
		{
			syncBusLine = (trigger - AWGHS_TRIGGER_SYNC_1);
			lineInUse = shadow->IsSyncBusLineInUse((SYNCBUS_LINE) syncBusLine);
			if (lineInUse == SYNC_USER_NONE || lineInUse == SYNC_USER_TRIGGER)
			{
				shadow->SetSyncLineInUse((SYNCBUS_LINE)syncBusLine,SYNC_USER_TRIGGER);//TRUE);
				AhsSyncBusDirectionControl(slot,syncBusLine,RECEIVE,ENABLE);
                SyncBusConnection (slot, pin, 1, (SYNCBUS_LINE) (trigger - AWGHS_TRIGGER_SYNC_1));
				regVal = (syncBusLine << AWGHS_SYNCBUS_TRIGGER_SHIFT);
				mask = (WF_CTL_SBUS_MASK | WF_CTL_CPU_TRIG);
			}
			else
				status = AwgHsError("AwgHsStart","SyncBus Line %d in use",syncBusLine+1);

		}
		// New list replay feature
        // if trigger statement has a loop count then
        // the list will loop 
        // with the replay trigger being the trigger for the 
        // restarting the wave list
        UINT bdRev = shadow->GetBoardRev();
       
        if (listLoopCount > 0 && bdRev >= AWGHS_LIST_REPLAY_REV )
        {
            WriteRegister(slot,AWGHS_LIST_REPLAY(pin),listLoopCount-1);
	        shadow->SetLoopCount(pin,listLoopCount);
            if (inPin == AWGHS_CHAN_DUAL || dualTrigger )
            {  // channel 2 start on channel 1
                WriteRegister(slot,AWGHS_LIST_REPLAY(AWGHS_CHAN_2),listLoopCount-1);
				regBits = TRIG_SRC_MAP[AWGHS_TRIGGER_CHAN_1] >> 7; 
                WriteRegister(slot,AWGHS_LIST_REPLAY_TRIG(AWGHS_CHAN_2),regBits);	   
            }
            regBits = TRIG_SRC_MAP[replayTrigger] >> 7;
            WriteRegister(slot,AWGHS_LIST_REPLAY_TRIG(pin),regBits);
			if (replayTrigger > AWGHS_TRIGGER_CPU &&  replayTrigger < AWGHS_TRIGGER_SW)
			{
				syncBusLine = (replayTrigger - AWGHS_TRIGGER_SYNC_1);
				lineInUse = shadow->IsSyncBusLineInUse((SYNCBUS_LINE) syncBusLine);
				if (lineInUse == SYNC_USER_NONE || lineInUse == SYNC_USER_TRIGGER)
				{
					shadow->SetSyncLineInUse((SYNCBUS_LINE)syncBusLine,SYNC_USER_TRIGGER);//TRUE);
					AhsSyncBusDirectionControl(slot,syncBusLine,RECEIVE,ENABLE);
                    SyncBusConnection (slot, pin, 1, (SYNCBUS_LINE) (trigger - AWGHS_TRIGGER_SYNC_1));
					//regVal = (syncBusLine << AWGHS_SYNCBUS_TRIGGER_SHIFT);
					//mask = (WF_CTL_SBUS_MASK | WF_CTL_CPU_TRIG);
				}
				else
					status = AwgHsError("AwgHsStart","SyncBus Line %d in use",syncBusLine+1);
			}
        }

            
        AwgHsWfCtrlSet(slot,pin,0,mask);
		AwgHsWfCtrlSet(slot,pin,regVal,mask);
		if (trigger == AWGHS_TRIGGER_CPU)
			AwgHsWfCtrlSet(slot,pin,0,mask);
	}
	else
		status = STISTATUS_ERROR;
	return status;
}

	
STISTATUS AwgHsWait (UINT slot, UINT pin, double timeOut)
{
	// function returns STISTATUS_WARNING in the event that 
	// a timeout occurred before waveform playback completed
	STISTATUS		status = STISTATUS_OK;
	STEPREG			regValue;
	double			timeF1,
					timeF2,
					timeE;
	int				done = 0;


	if (ValidSlot(slot,"AwgHsWait") &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsWait",STR_IDX_PIN))
	{

		if (pin == AWGHS_CHAN_DUAL) 
		{
			status = AwgHsWait (slot, AWGHS_CHAN_1, timeOut);
			if (status == STISTATUS_OK)
				status = AwgHsWait (slot, AWGHS_CHAN_2, timeOut);

			return status;
		}

        // get time for timeout
        timeF1=GetSystemTimeInSeconds();
		timeE = 0;
		
		while (!done && (timeE < timeOut)) // sampling
		{
			ReadRegister ( slot, AWGHS_STATUS(pin), &regValue );
			if (regValue & WF_STATUS_RUNNING) 
			{
                timeF2 = GetSystemTimeInSeconds();
				timeE = timeF2- timeF1;
			}
			else 
			{
				done = 1;
			}
		}
		// Error: digitizer timeout
		if (!done) 
		{
			status = STISTATUS_WARNING;
			AwgHsError("AwgHsWait","Time out exceeds %.3lf, Slot %d, Ch %d",timeOut,slot,pin);
		}
	}
	else
		status = STISTATUS_ERROR;

	return status;
}


STISTATUS AwgHsStop (UINT slot, UINT pin, BOOL argsChecked)
{
	STISTATUS	status = STISTATUS_OK;
	STEPREG		regVal;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;
	AWGHS_TRIGGER	thisTrigger;
	UINT			syncBusLine;

	if ((argsChecked) ||
		(ValidSlot(slot,"AwgHsStop") &&
		 ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsStop",STR_IDX_PIN)))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsStop(slot,AWGHS_CHAN_1,TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsStop(slot,AWGHS_CHAN_2,TRUE);
			return status;
		}

		board = AwgHsGetTestHeadBoard(slot);
		shadow = board->GetShadowPtr();
		// stop immediate using CPU trigger
		regVal = (WF_LIST_STOP_IMMEDIATE | WF_LIST_CPU_TRIG);
		// need to load list control register with stop function (0 to 1 transition)
		WriteRegister(slot,AWGHS_LIST_CTRL(pin),regVal);
		WriteRegister(slot,AWGHS_LIST_CTRL(pin),(regVal | WF_LIST_PUSH));
		
		// now clear/set CPU trigger bit (0 to 1 transition)
		AwgHsWfCtrlSet(slot,pin,0,WF_CTL_CPU_TRIG);
		AwgHsWfCtrlSet(slot,pin,WF_CTL_CPU_TRIG,WF_CTL_CPU_TRIG);
		AwgHsWfCtrlSet(slot,pin,0,WF_CTL_CPU_TRIG);
		thisTrigger = shadow->GetTrigger(pin);
		if (thisTrigger > AWGHS_TRIGGER_CPU && thisTrigger < AWGHS_TRIGGER_SW)
		{
			syncBusLine =  thisTrigger - AWGHS_TRIGGER_SYNC_1;
			shadow->SetSyncLineInUse((SYNCBUS_LINE) syncBusLine,SYNC_USER_NONE);//FALSE);
			AhsSyncBusDirectionControl(slot,syncBusLine,RECEIVE,DISABLE);
            SyncBusConnection (slot, pin, 0, (SYNCBUS_LINE) syncBusLine);
		}
		shadow->SetRunningStatus(pin,FALSE);
	
	}
	else
		status = STISTATUS_ERROR;

	return status;
}

static char* syncMasterMode[AWGHS_SBUS_MSTR_LAST_ENUM + 1] = 
{
    "Done",
    "Marker",
    "None"
};

static void SyncBusConnection (UINT slot, UINT pin, AWGHS_SBUS_MSTR mode, SYNCBUS_LINE line)
{
    char text[64];
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_AWGHS;
    sprintf (text, "AWGHS%d, %s", pinNumber, syncMasterMode[mode]);
    connection.master = TRUE;
    connection.slave  = FALSE;
    connection.usageMode = mode;
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    if (mode == AWGHS_SBUS_MSTR_LAST_ENUM)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

STISTATUS AwgHsSyncBusMasterEnable (UINT slot,UINT pin, SYNCBUS_LINE line, AWGHS_SBUS_MSTR mode)
{
	STISTATUS		status = STISTATUS_OK;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;
	STEPREG			regVal,
					mask,
					bits;

	if (ValidSlot(slot,"AwgHsSyncBusMasterEnable",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsSyncBusMasterEnable",STR_IDX_PIN) &&
		ValueInRange(line,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"AwgHsSyncBusMasterEnable",STR_IDX_SBUS_LINE) &&
		ValueInRange(mode,AWGHS_SBUS_MSTR_WF_CMPLT,AWGHS_SBUS_MSTR_MRKR_BIT,"AwgHsSyncBusMasterEnable",STR_IDX_SBUS_MSTR))
	{
		shadow = board->GetShadowPtr();
		// don't let user attempt two uses for a given syncbus line
		if (shadow->IsSyncBusLineInUse(line))
			status = AwgHsError("AwgHsSyncBusMasterEnable","SyncBus Line %d is already in use",(UINT)line + 1);
		else
		{
			switch ( mode )
			{
				case AWGHS_SBUS_MSTR_WF_CMPLT	:
					shadow->SetDoneFlagSyncLine( pin, line );
					break;
				case AWGHS_SBUS_MSTR_MRKR_BIT	:
					shadow->SetMarkerSyncLine( pin, line );
					break;
			}

			// set syncbus direction to drive and enable it
			AhsSyncBusDirectionControl(slot,line,DRIVE,ENABLE);

			// get register contents, mask off this channel's data
			regVal = GetShadowedRegister(slot,AWGHS_SYN_DRV_SEL);
			mask = ~(3<<((UINT)line)*2);
			regVal &= mask;
			// form this mode's bits for selected line
			bits = ((pin-1)<<1) | (UINT) mode;
			bits = bits << ((UINT)line)*2;
			
			// or the bits in and write them out
			regVal |= bits;
			WriteRegister(slot,AWGHS_SYN_DRV_SEL,bits);
			shadow->SetSyncLineInUse(line,SYNC_USER_MASTER);//TRUE);
			shadow->SetSyncbusMasterState(pin,TRUE);
            SyncBusConnection (slot, pin, mode, line);
		}
	}
	else
		status = STISTATUS_ERROR;

	return status;
}
	
STISTATUS AwgHsSyncBusMasterDisable (UINT slot,UINT pin, SYNCBUS_LINE line)
{
	STISTATUS		status = STISTATUS_OK;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;


	if (ValidSlot(slot,"AwgHsSyncBusMasterDisable",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsSyncBusMasterDisable",STR_IDX_PIN) &&
		ValueInRange(line,SYNCBUS_LINE_1,SYNCBUS_LINE_8,"AwgHsSyncBusMasterDisable",STR_IDX_SBUS_LINE))
	{
		shadow = board->GetShadowPtr();
		shadow->ClearMarkerSyncLine(pin, line);
		shadow->ClearDoneFlagSyncLine(pin, line);

		// disable syncbus drive bit and set line in use FALSE
		AhsSyncBusDirectionControl(slot,line,DRIVE,DISABLE);
		shadow->SetSyncLineInUse(line,SYNC_USER_NONE);//FALSE);
		shadow->SetSyncbusMasterState(pin,FALSE);
        SyncBusConnection (slot, pin, AWGHS_SBUS_MSTR_LAST_ENUM, line);
	}
	else
		status = STISTATUS_ERROR;

	return status;
}

STISTATUS AwgHsEnableMarker (UINT slot, UINT pin, BOOL argsChecked)
{
	STISTATUS		status = STISTATUS_OK;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;
	STEPREG			regVal,
					mask,
					bits;

	if (ValidSlot(slot,"AwgHsEnableMarker",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsEnableMarker",STR_IDX_PIN))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsEnableMarker (slot, AWGHS_CHAN_1, TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsEnableMarker (slot, AWGHS_CHAN_2, TRUE);
			
			return status;
		}
		shadow = board->GetShadowPtr();
		shadow->SetMarkerState(pin,TRUE);
		regVal = GetShadowedRegister(slot,AWGHS_WF_CTRL(pin));
		mask = WF_CTL_MRKR_EN;
		bits = mask;
		AwgHsWfCtrlSet(slot,pin,bits,mask);
	}
	else
		status = STISTATUS_ERROR;

	return status;
}

STISTATUS AwgHsDisableMarker (UINT slot, UINT pin, BOOL argsChecked)
{
	STISTATUS		status = STISTATUS_OK;
	StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow;
	STEPREG			regVal,
					mask,
					bits;

	if (ValidSlot(slot,"AwgHsEnableMarker",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsEnableMarker",STR_IDX_PIN))
	{
		if (pin == AWGHS_CHAN_DUAL)
		{
			status = AwgHsDisableMarker (slot, AWGHS_CHAN_1, TRUE);
			if (status == STISTATUS_OK)
				status = AwgHsDisableMarker (slot, AWGHS_CHAN_2, TRUE);
			
			return status;
		}
		shadow = board->GetShadowPtr();
		shadow->SetMarkerState(pin,FALSE);
		regVal = GetShadowedRegister(slot,AWGHS_WF_CTRL(pin));
		mask = WF_CTL_MRKR_EN;
		bits = 0;
		AwgHsWfCtrlSet(slot,pin,bits,mask);
	}
	else
		status = STISTATUS_ERROR;

	return status;}


const STEPREG LIST_FUNC_MAP[AWGHS_LIST_LAST_ENUM] =
{
	WF_LIST_START_AT_END_OOP,	//start NEXT waveform at CURRENT waveform end, out of phase
	WF_LIST_START_IMM_OOP,	    //start NEXT waveform immediately, out of phase
	WF_LIST_START_AT_END_IP,	//start NEXT waveform at CURRENT waveform end, in phase
	WF_LIST_START_IMM_IP,		//start NEXT waveform immediately, in phase
	WF_LIST_STOP_AT_END,		//stop CURRENT waveform at end of memory
	WF_LIST_STOP_IMMEDIATE,		//stop CURRENT waveform immediately
};

STISTATUS AwgHsAddToList (
						  UINT slot, 
						  UINT pin, 
						  const char *waveName, 
						  USHORT loopCount, 
						  AWGHS_TRIGGER trigger, 
						  AWGHS_LIST function
						 )
{
	STISTATUS			status = STISTATUS_OK;
	StiAwgHsBoard		*board;
    StiAwgHsShadow	*shadow = NULL;
	
	
	
	AWGHS_WAVEFORM_TYPE thisWave;		
	STEPREG				regVal,
						wfListCtlBits;
	// 32_to_64_porting
	if (ValidSlot(slot,"AwgHsAddToList",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_DUAL,"AwgHsAddToList",STR_IDX_PIN) &&
		ValueInRange(strlen(waveName),NAMELEN_MIN,NAMELEN_MAX,"AwgHsAddToList",STR_IDX_NAME) &&
		ValueInRange(trigger,AWGHS_TRIGGER_CPU,AWGHS_TRIGGER_LIST,"AwgHsAddToList",STR_IDX_TRIG_SRC) &&
		ValueInRange(function,AWGHS_LIST_START_END_OOP,AWGHS_LIST_STOP_IMMEDIATE,"AwgHsAddToList",STR_IDX_TRIG_FUNC))
	{

        shadow = board->GetShadowPtr();
		if (pin == AWGHS_CHAN_DUAL)
		{ // if dualchan and CPU Trigger then chan 2 triggers on chan 1!
			status = AwgHsAddToList(slot,AWGHS_CHAN_1,waveName,loopCount,trigger,function);
			if (status == STISTATUS_OK)
			{	if (trigger == AWGHS_TRIGGER_CPU)
				{
					trigger = AWGHS_TRIGGER_CHAN_1;
				}
			}	
            status = AwgHsAddToList(slot,AWGHS_CHAN_2,waveName,loopCount,trigger,function);
		
			return status;
		}
		else
		{
            if ( shadow->GetListPlayed(pin)== TRUE)
            {
                AwgHsResetListStack(slot,pin);
            }
           // don't allow CH1 Trigger Source for CH1
			if (trigger == AWGHS_TRIGGER_CHAN_1 && pin == AWGHS_CHAN_1)
				return AwgHsError("AwgHsAddToList","Channel 1 Trigger Source Not Valid for Channel 1 Slot %d, Ch %d",slot,pin);

			// see if wavename is in list
			UINT  idx = 0;
			if (FALSE==board->GetWaveform(pin,waveName,thisWave, idx))
				return AwgHsError("AwgHsAddToList","WaveName \"%s\" not found; Slot %d, Ch %d",waveName,slot,pin);


			ReadRegister(slot,AWGHS_STATUS(pin),&regVal);

			if (regVal & WF_STATUS_STACK_FULL)
				return AwgHsError("AwgHsAddToList","Waveform Stack Full; Slot %d, Ch %d",slot,pin);
			
            shadow->AddToListStack(pin,waveName,loopCount,trigger,function);
			

			// set up LIST control register to push waveform onto stack
			WriteRegister(slot,AWGHS_LIST_CTRL(pin),0);

			// load address, length, loop count to LIST data registers
			regVal = (STEPREG)(thisWave.address & 0xffff);
			WriteRegister ( slot, AWGHS_LIST_ADDR_L(pin), regVal);
			regVal = (STEPREG)((thisWave.address>>16) & 0xffff);
			WriteRegister (slot, AWGHS_LIST_ADDR_H(pin), regVal);

			regVal = (STEPREG)((thisWave.numPoints-1) & 0xffff);
			WriteRegister ( slot, AWGHS_LIST_LEN_L(pin), regVal);
			regVal = (STEPREG)(((thisWave.numPoints-1)>>16) & 0xffff);
			WriteRegister ( slot, AWGHS_LIST_LEN_H(pin), regVal);

			// place loop count in register, set List ctrl
			wfListCtlBits = (WF_LIST_PUSH | LIST_FUNC_MAP[function]); 
			if (loopCount > 0)
			{
				regVal = (STEPREG)((loopCount-1) & 0xffff);
			}
			else
			{
				regVal = (STEPREG)(0);
				wfListCtlBits |= WF_LIST_LOOP_INF;
			}
			WriteRegister (slot, AWGHS_LIST_LOOP(pin), regVal);

			// set-up the trigger source 
			wfListCtlBits |= TRIG_SRC_MAP[trigger];

			// write list control register, pushing parameters onto stack
			WriteRegister(slot,AWGHS_LIST_CTRL(pin),wfListCtlBits);
		}

	}
	else
		status = STISTATUS_ERROR;
	return status;
}

void AwgHsSetGainDacVoltage (UINT slot, UINT pin, float volt)
{
	if (pin>AWGHS_CHAN_2)
	{
		AwgHsSetGainDacVoltage(slot,AWGHS_CHAN_1,volt);	
		AwgHsSetGainDacVoltage(slot,AWGHS_CHAN_2,volt);
		return;
	}
	SetGainDac(slot,pin,volt);
}

void AwgHsSetForceDacVoltage (UINT slot, UINT pin, float volt)
{
	if (pin>AWGHS_CHAN_2)
	{
		AwgHsSetForceDacVoltage (slot, AWGHS_CHAN_1, volt);
		AwgHsSetForceDacVoltage (slot, AWGHS_CHAN_2, volt);
		return;
	}

	SetForceDac(slot,pin,volt);
}

void AwgHsSetOffsetDacVoltage (UINT slot, UINT pin, float volt)
{
	if (pin>AWGHS_CHAN_2)
	{
		AwgHsSetOffsetDacVoltage (slot,  AWGHS_CHAN_1, volt);
		AwgHsSetOffsetDacVoltage (slot,  AWGHS_CHAN_2, volt);
		return;
	}

	SetOffsetDac(slot,pin,volt);
}



STISTATUS AwgHsCalAdjustWaveform (
								  UINT slot,
								  UINT pin,
								  float *src,
								  float *dest,
								  signed int  size,
								  float gain,
								  AWGHS_RANGE range,
								  AWGHS_FILTER filter
								 )
{
	STISTATUS			status = STISTATUS_OK;
	float				max,
						min,
						adjustmentFactor,
						forceDacOffset,
						largestPeak;
	signed int				index,
						adjusted;
	StiAwgHsBoard		*board;
	StiAwgHsCalibration *cal;
	BOOL				clipped=FALSE;


	if (ValidSlot(slot,"AwgHsCalAdjustWaveform",&board) &&
		ValueInRange((AWGHS_CHAN)pin,AWGHS_CHAN_1,AWGHS_CHAN_2,"AwgHsCalAdjustWaveform",STR_IDX_PIN) &&
		ValueInRange(range,AWGHS_RANGE_1V,AWGHS_RANGE_250MV,"AwgHsCalAdjustWaveform",STR_IDX_RANGE) &&
		ValueInRange(filter,AWGHS_FILTER_22MHZ,AWGHS_FILTER_WIDEBAND,"AwgHsCalAdjustWaveform",STR_IDX_FILTER) &&
		ValueInRange(gain,0.1f,1.0f,"AwgHsCalAdjustWaveform",STR_IDX_GAIN))

	{
		cal = board->GetCalibration();

		if (src==NULL)
		{
			return AwgHsError("AwgHsCalAdjustWaveform","Source Array Reference Undefined");
		}
		// if user wants array scaled in place
		if (dest==NULL)
			// use the automatic variable
			dest = src;

		// get maximum excursion of waveform
		// might as well copy source to destination
		max = min = *src;
        *dest = *src;
		for (index=1;index<size;index++)
		{
			if (max < *(src+index))
				max = *(src+index);
			if (min > *(src+index))
				min = *(src+index);
			*(dest+index) = *(src+index);
		}

		largestPeak = (float) fabs(max);
		if (fabs(max) < fabs(min))
		{
			largestPeak = (float) fabs(min);
		}
		// Force DAC offset is 'pole independent'.
		forceDacOffset = cal->GetForceDacOffset(pin-1,0,range,filter);
		forceDacOffset = forceDacOffset / gain;

		// Peak * adjFactor = Peak - |offset|
		// adjFactor = 1.0 - |offset|/Peak;
		adjustmentFactor = 1.0f - (fabs(forceDacOffset) / largestPeak);
		for (index=0;index<size;index++)
		{
			// adjust waveform 
			adjusted = (signed int) (((*(dest+index) * adjustmentFactor) - forceDacOffset) * 1000.0f);
			*(dest+index) = ((float) adjusted) / 1000.0f;
			if (*(dest+index) > 1.0f)
				*(dest+index) = 1.0f,clipped=TRUE;
			else if (*(dest+index) < -1.0f)
				*(dest+index) = -1.0f,clipped=TRUE;
		}
		if (clipped)
			status = AwgHsError("AwgHsCalAdjustWaveform","Waveform Data Clipped");
	}
	else
		status = STISTATUS_ERROR;

	return status;
}
void AwgHsResetListStack (UINT slot, UINT pin)
{
    StiAwgHsBoard	*board;
	StiAwgHsShadow	*shadow = NULL;
	

	// get board and shadow pointer
	board = AwgHsGetTestHeadBoard(slot);
	shadow = board->GetShadowPtr();

    if (pin == AWGHS_CHAN_DUAL)
	{
		AwgHsResetListStack(slot,AWGHS_CHAN_1);
		AwgHsResetListStack(slot,AWGHS_CHAN_2);
		return;
	}
	
    WriteRegister(slot,AWGHS_LIST_CTRL(pin),WF_LIST_RESET);
    WriteRegister(slot,AWGHS_LIST_CTRL(pin),0);
    shadow->SetListPlayed(pin,FALSE);
    shadow->SetStackEmpty(pin);
}


//
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
//
//		GDT Support
//
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
//

static const AwgHsChannelState& GetChannelHsState (UINT slot, UINT pin)
{
    StiAwgHsBoard* board =  AwgHsGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(pin - 1);
}

STISTATUS AwgHsGotoStoredState (UINT slot, UINT pin, const AwgHsChannelState& storedState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = AwgHsPinValid (slot, pin);
    if (pin != INVALIDPIN)
    {
		const AwgHsChannelState &hardwareState = GetChannelHsState( slot, pin );
		StiAwgHsBoard	*board  = AwgHsGetTestHeadBoard(slot);
		StiAwgHsShadow	*shadow = board->GetShadowPtr();

#if 0
	fprintf( stderr, "  =====>>> AwgHsGotoStoredState()\n" );
	fprintf( stderr, "        hardwareState.clockFreq        %.4f\n", hardwareState.clockFreq );
	fprintf( stderr, "        hardwareState.clockSelect      %d\n", hardwareState.clockSelect );
	fprintf( stderr, "        hardwareState.intClockSelect   %d\n", hardwareState.intClockSelect );
	fprintf( stderr, "        hardwareState.refClockSelect   %d\n", hardwareState.refClockSelect );
#endif

		if ( storedState.connection != hardwareState.connection )
		{
			if ( storedState.connection == AWGHS_CONN_NONE )
			{
				AwgHsConnect( slot, pin, AWGHS_CONN_NONE, AWGHS_RANGE_NO_CHANGE, AWGHS_FILTER_NO_CHANGE );
			}
			else
			{
				AwgHsConnect( slot, pin, storedState.connection, AWGHS_RANGE_NO_CHANGE, AWGHS_FILTER_NO_CHANGE );
			}
		}

		if ( storedState.reference != hardwareState.reference )
		{
			AwgHsSetOffsetReference( slot, pin, storedState.reference, TRUE );
		}

		if ( storedState.range != hardwareState.range )
		{
			AwgHsSetRange( slot, pin, storedState.range, TRUE );
		}

		if ( storedState.filter != hardwareState.filter )
		{
			AwgHsSetFilter( slot, pin, storedState.filter, TRUE );
		}

		if ( storedState.offset != hardwareState.offset )
		{
			AwgHsSetOffset( slot, pin, storedState.offset );
		}

		if ( storedState.gain != hardwareState.gain )
		{
			AwgHsSetGain( slot, pin, storedState.gain );
		}

		if ( storedState.dcOutput != hardwareState.dcOutput )
		{
			AwgHsSetDcOutput( slot, pin, storedState.dcOutput, TRUE );
		}

		if ( storedState.clockFreq != hardwareState.clockFreq )
		{
			AwgHsSetClock(slot, AWGHS_CLKSEL_REF_DDS, storedState.clockFreq );
		}
		else if ( storedState.intClockSelect != hardwareState.intClockSelect )
		{
			switch ( storedState.intClockSelect )
			{
				case AWGHS_INT_CLK_EXT_SYS :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_EXT_SYS );
					break;
				case AWGHS_INT_CLK_EXT_DUT :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_EXT_DUT );
					break;
				case AWGHS_INT_CLK_FIXED_100M :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_FIXED_100M );
					break;
				case AWGHS_INT_CLK_FIXED_80M :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_FIXED_80M );
					break;
				case AWGHS_INT_CLK_FIXED_66M :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_FIXED_66M );
					break;
				case AWGHS_INT_CLK_NONE :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_NONE );
					break;
			}
		}
		else if ( storedState.refClockSelect != hardwareState.refClockSelect )
		{
			switch ( storedState.refClockSelect )
			{
				case AWGHS_REF_CLK_REF_DUT :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_DUT );
					break;
				case AWGHS_REF_CLK_REF_DDS :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_DDS );
					break;
				case AWGHS_REF_CLK_REF_SYNC_1 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_1 );
					break;
				case AWGHS_REF_CLK_REF_SYNC_2 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_2 );
					break;
				case AWGHS_REF_CLK_REF_SYNC_3 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_3 );
					break;
				case AWGHS_REF_CLK_REF_SYNC_4 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_4 );
					break;
				case AWGHS_REF_CLK_REF_SYNC_5 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_5 );
					break;
				case AWGHS_REF_CLK_REF_SYNC_6 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_6 );
					break;
				case AWGHS_REF_CLK_REF_SYNC_7 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_7 );
					break;
				case AWGHS_REF_CLK_REF_SYNC_8 :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_REF_SYNC_8 );
					break;
				case AWGHS_REF_CLK_NONE :
					AwgHsSelectClock(slot, AWGHS_CLKSEL_NONE );
					break;
			}
		}

		if ( storedState.trigger != hardwareState.trigger )
		{
			shadow->SetTrigger(pin, storedState.trigger);
		}

		if ( storedState.startPatternNum != hardwareState.startPatternNum )
		{
			shadow->SetStartPatternNum(pin, storedState.startPatternNum);
			shadow->SetStartPatOffset(pin, 0 );
			shadow->SetStartPatNumPts(pin, storedState.patternList[ storedState.startPatternNum ].numPoints);
		}

		if ( storedState.startPatternOffset != hardwareState.startPatternOffset )
		{
			shadow->SetStartPatOffset(pin, storedState.startPatternOffset );
		}

		if ( storedState.startPatternNumPts != hardwareState.startPatternNumPts )
		{
			shadow->SetStartPatNumPts(pin, storedState.startPatternNumPts );
		}

		if ( storedState.markerEnabled != hardwareState.markerEnabled )
		{
			if ( storedState.markerEnabled )
			{
				AwgHsEnableMarker(slot, pin, TRUE );
			}
			else
			{
				AwgHsDisableMarker(slot, pin, TRUE );
			}
		}

		if ( storedState.markerPatternNum != hardwareState.markerPatternNum )
		{
			shadow->SetMarkerPatternNum(pin, storedState.markerPatternNum);
		}

		if ( storedState.loopCount != hardwareState.loopCount )
		{
			shadow->SetLoopCount(pin, storedState.loopCount );
		}

		for ( int syncLine = 0; syncLine < NUM_SYNCBUS_LINES; syncLine++ )
		{
			//
			//	changes to markerSync could possibly affect doneFlagSync hardwareState
			//	so save off a copy before making any changes
			//
			BOOL	hwDoneFlagSync = hardwareState.doneFlagSyncLine[ syncLine ];


			if ( storedState.markerSyncLine[ syncLine ] != hardwareState.markerSyncLine[ syncLine ] )
			{
				if ( storedState.markerSyncLine[ syncLine ] )
				{
					StiIDriver::SyncBusDisconnectAllDrivers( slot, syncLine );
					AwgHsSyncBusMasterEnable( slot, pin, (SYNCBUS_LINE)syncLine, AWGHS_SBUS_MSTR_MRKR_BIT );
				}
				else
				{
					AwgHsSyncBusMasterDisable( slot, pin, (SYNCBUS_LINE)syncLine );
					SbaSyncBusMasterEnable(SbaSlotForCageSlot(slot), (SYNCBUS_LINE)syncLine, SBA_SS_CPU);
				}
			}

			if ( storedState.doneFlagSyncLine[ syncLine ] != hwDoneFlagSync )
			{
				if ( storedState.doneFlagSyncLine[ syncLine ] )
				{
					StiIDriver::SyncBusDisconnectAllDrivers( slot, syncLine );
					AwgHsSyncBusMasterEnable( slot, pin, (SYNCBUS_LINE)syncLine, AWGHS_SBUS_MSTR_WF_CMPLT );
				}
				else
				{
					AwgHsSyncBusMasterDisable( slot, pin, (SYNCBUS_LINE)syncLine );
					SbaSyncBusMasterEnable(SbaSlotForCageSlot(slot), (SYNCBUS_LINE)syncLine, SBA_SS_CPU);
				}
			}
		}
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

static void SetTestState (UINT slot, UINT pin, AwgHsChannelState* testState)
{
    StiAwgHsBoard* board = AwgHsGetTestHeadBoard (slot);
    if (board)
        board->ModShadow().SetTestState (pin, testState);
}

STISTATUS AwgHsTestAndUpdateState (UINT slot, UINT pin, AwgHsChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = AwgHsPinValid  (slot, pin);
    if (pin != INVALIDPIN)
    {
		//	SuppressRegisterIO (TRUE);
		SetTestState (slot, pin, &testState);

		SetTestState (slot, pin, NULL);
		//	SuppressRegisterIO (FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}




