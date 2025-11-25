/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"
#include "../IDriversRes.h"
#include "DspHsIDriver.h"
#include "GDspHs.h"
#include "../StepBusIo.h"
#include "DigHsIDriver.h"
#include "MathLib.h"
#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "CComplex.h"
#include <sys/timeb.h>
#include "TraceMessage.h"
#include "MSVSDefs.h"
#include "../Sba/SbaIDriver.h"
#include "DigHs.h"
#include "../InitTester.h"

//////////////////////////////////////////////
// constants global to scope of DigHsIDriver
//////////////////////////////////////////////
const UINT			CHECKED = (1<<30);
const STEPREG		FILTER_CONN_MAP[DIGHS_FILTER_NO_CHANGE] = {0x00DC, 0x00E3, 0x011B};
const float			RANGE_SCALE_MAP[3] = {1.0f,(1.0f/4.0f),(1.0f/16.0f)};
const SYNCBUS_LINE	CLKSEL_SBUS_MAP[DIGHS_CLKSEL_NONE+1] = 
					{
						SYNCBUS_LINE_DISABLED,	// External System Clock (coax)
						SYNCBUS_LINE_DISABLED,	// External DUT Clock (direct to ADC sample clock)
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
						SYNCBUS_LINE_DISABLED,	// Fixed 100MHz High Purity, direct to ADC sample clock)
						SYNCBUS_LINE_DISABLED,	// Fixed 80MHz High Purity, direct to ADC sample clock)
						SYNCBUS_LINE_DISABLED,	// Fixed 66.6MHz High Purity, direct to ADC sample clock)
						SYNCBUS_LINE_DISABLED	
					};

///////////////////////////////////////
// local functions
///////////////////////////////////////

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_DIGHS);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

static void FuncErrorMessage (const char *funcName)
{
	char message[512];
    sprintf ( message, LoadIDriverString (IDS_DSPDRIVER_TRACE6), funcName);
    TraceDriver (message);
}

static StiDigHsCalibration *GetCalibration (UINT slot)
{
    StiDigHsCalibration* calibration = NULL;
    StiDigHsBoard* testHeadBoard = (StiDigHsBoard*) DigHsGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

static BOOL ValidDigHsRange (DIGHS_RANGE range)
{
	char *message;

	if (range <= DIGHS_RANGE_MIN_V)
	{
		return TRUE;
	}
	else
	{
		message = new char[128];
		sprintf(message,"Invalid Range Descriptor (%d), in driver DIGHS",range);
		TraceDriver(message);
		delete [] message;
		return FALSE;
	}
}


static BOOL ValidDigHsConnection (DIGHS_CONN_TYPE connection)
{
	char *message;

	if (connection < DIGHS_CONN_MAX)
	{
		return TRUE;
	}
	else
	{
		message = new char[128];
		sprintf(message,"Invalid Connection Descriptor (%d), in driver DIGHS",connection);
		TraceDriver(message);
		delete [] message;
		return FALSE;
	}
}

static BOOL ValidDigHsFilter (DIGHS_FILTER filter)
{
	char *message;
	if (filter <= DIGHS_FILTER_NO_CHANGE)
	{
		return TRUE;
	}
	else
	{
		message = new char[128];
		sprintf(message,"Invalid Filter Descriptor (%d), in driver DIGHS",filter);
		TraceDriver(message);
		delete [] message;
		return FALSE;
	}
}


static BOOL ValidPointCount(UINT numPoints)
{
	char *message;
	if (numPoints > 0 && numPoints <= DIGHS_MEM_SIZE)
	{
		return TRUE;
	}
	else
	{
		message = new char[128];
		sprintf(message,"Invalid Point Count (%u), in driver DIGHS",numPoints);
		TraceDriver(message);
		delete [] message;
		return FALSE;
	}
}

static BOOL ValidDestinations(void *dest1, void *dest2)
{
	// if either destination is valid return true
	if (dest1 != NULL || dest2 != NULL)
	{
		return TRUE;
	}
	else
	{	
		TraceDriver("Invalid destination array references in DigHsReadWaveform()");
		return FALSE;
	}
}

static BOOL ValidClockFrequency(double freq)
{
	char *message;
	// if either destination is valid return true
	if (freq >= DIGHS_MIN_CLOCK_FREQUENCY && freq <= DIGHS_MAX_CLOCK_FREQUENCY)
	{
		return TRUE;
	}
	else
	{	
		message = new char[128];
		sprintf(message,"Invalid Sample Clock Frequency %.1lf in DigHsSetClock()", freq); //SPR 161389
		TraceDriver(message);
		delete [] message;
		return FALSE;
	}
}

//
// Update Digitizer control register
// pin is zero based
//
static ULONG DigHsCtrlSet (
						   UINT   slot,
						   UINT   pin,
						   USHORT bits,
						   USHORT mask
						  )
{
	STEPREG	regValue;
	ULONG	ioStatus;
	ULONG	regAddr;

	
	regAddr = DIGHS_1_WF_CTRL + (DIGHS_WFMC_CH2_OFFSET * pin);

	// read the current state of the relay reg first
	regValue = GetShadowedRegister (slot, regAddr);

	regValue = regValue & (~mask);
	regValue = regValue | bits;

	ioStatus = WriteRegister (slot, regAddr, regValue);
	return ioStatus;

}


enum STACK_ACTION_TYPE {PUSH, POP};

static int ManageClockQueue(UINT slot, STACK_ACTION_TYPE action)
{
	StiDigHsBoard	*board;
	STEPREG			regVal;
	double			userClkFreq;
	DIGHS_CLKSEL	userClkSelect;
   
	if (board = DigHsGetTestHeadBoard(slot))
	{
		// if reading memory, push user settings onto stack
		if (action == PUSH)
		{
         if (FALSE==DspHsGoodForBurst(slot))
         {
			   regVal = GetShadowedRegister(slot,DIGHS_PLL_DIV);
			   board->ShadowUsrDivReg(regVal);
			   board->ShadowUsrClkFreq(board->GetClockFreqShadow());
			   board->ShadowUsrClkSel(board->GetSelectedClockShadow());
			   DigHsSetClock(slot,DIGHS_CLKSEL_REF_DDS,DIGHS_DEFAULT_CLOCK_FREQ);
         }
		}
		// else restore user clock settings
		else
		{
         if (FALSE==DspHsGoodForBurst(slot))
         {
            regVal = board->GetUsrDivRegShadow();
            WriteRegister(slot,DIGHS_PLL_DIV,regVal);
            userClkFreq = board->GetUsrClkFreqShadow();
            userClkSelect = board->GetUsrClkSelShadow();
            DigHsSetClock(slot,userClkSelect,userClkFreq);
         }
		}
		return 0;
	}
	else
		return -1;
	
}


static int GetPinNumber (UINT slot, UINT pin)
{
    StiDspHsBoard* testHeadBoard = DspHsGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetPinNumber(pin);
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
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIGHS;
    sprintf (text, "DIGHS%d, %s", pinNumber, syncSlaveMode[mode]);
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



static STISTATUS SetProtoHwClock (
									UINT slot,
									DIGHS_CLKSEL clockSelect,
									double frequency
								   )
{
	STISTATUS			status = STISTATUS_ERROR;
	ULONG				ioStatus=1,
						freqValClipped;
	UINT				busLineTranslated;
	SYNCBUS_LINE		busSel;
	STEPREG				regVal,
						busEnable;
	StiDigHsBoard		*board;
	DIGHS_CLKSEL		prevClockSel;
	double				ddsFrequency;
	const UINT			DIV_BY_25 = 24,
						DIV_BY_8 = 7;

	if (ValidDigHsSlot(slot) &&
		ValidClockFrequency(frequency) &&
		clockSelect < DIGHS_CLKSEL_NONE)
	{
		// get clock shadow
		board = DigHsGetTestHeadBoard(slot);

		// brc_05-01-02: disable internal wfmc fpga sample clocks
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0002);
		
		// get previous clock selection and test for Syncbus usage
		prevClockSel=board->GetSelectedClockShadow();
		if (prevClockSel > DIGHS_CLKSEL_NONE)
			prevClockSel = DIGHS_CLKSEL_NONE;

		if ((prevClockSel < DIGHS_CLKSEL_FIXED_100M) &&
			(CLKSEL_SBUS_MAP[prevClockSel] != SYNCBUS_LINE_DISABLED))
		{
			// disable the syncbus line as receive
			ioStatus = DspHsSyncBusDirectionControl(slot,CLKSEL_SBUS_MAP[prevClockSel],RECEIVE,DISABLE);
            SyncBusConnection (slot, 0, 0, CLKSEL_SBUS_MAP[prevClockSel]);
            SyncBusConnection (slot, 1, 0, CLKSEL_SBUS_MAP[prevClockSel]);
		}

		busSel = CLKSEL_SBUS_MAP[clockSelect];
		if (busSel != SYNCBUS_LINE_DISABLED)
		{
			// enable the syncbus line to receive on the clock selection path
			ioStatus = DspHsSyncBusDirectionControl(slot,busSel,RECEIVE,ENABLE);
			busLineTranslated = (((UINT) busSel)<<1);
			busEnable = 1;
			regVal = busLineTranslated | busEnable;
			ioStatus &= WriteRegister(slot,DIGHS_SYN_CLK_SEL,regVal);
            SyncBusConnection (slot, 0, 3, busSel);
            SyncBusConnection (slot, 1, 3, busSel);
		}
		else
		{
			// disable the syncbus clock 
			ioStatus &= WriteRegister(slot,DIGHS_SYN_CLK_SEL,0x0);
		}
		// save clock selection for future use
		board->ShadowClockSelect(clockSelect);

		freqValClipped = 0;
		ddsFrequency = 0.0;
		// if DDS is selected as reference
		if (clockSelect == DIGHS_CLKSEL_REF_DDS)
		{
			if (frequency >= 62.5e6)
				ddsFrequency = frequency / 6.25;
			else
			{
				ddsFrequency = 10e6;
				freqValClipped=1;
			}
		}
		// set DDS frequency
		DspHsDdsSetFrequency(slot, ddsFrequency);
		// Set clock generation register
		switch (clockSelect)
		{
		case DIGHS_CLKSEL_EXT_SYS:
			regVal = 0x0040;
			break;
		case DIGHS_CLKSEL_EXT_DUT:
			regVal = 0x0028;
			break;
		case DIGHS_CLKSEL_REF_DDS:
			regVal = 0x0012;
			// set clock dividers to default
			WriteRegister(slot,DIGHS_PLL_DIV,(DIV_BY_25<<0)|(DIV_BY_8<<5));
			break;
		case DIGHS_CLKSEL_REF_SYNC_1:
		case DIGHS_CLKSEL_REF_SYNC_2:
		case DIGHS_CLKSEL_REF_SYNC_3:
		case DIGHS_CLKSEL_REF_SYNC_4:
		case DIGHS_CLKSEL_REF_SYNC_5:
		case DIGHS_CLKSEL_REF_SYNC_6:
		case DIGHS_CLKSEL_REF_SYNC_7:
		case DIGHS_CLKSEL_REF_SYNC_8:
			regVal = 0x0010;
			break;
		case DIGHS_CLKSEL_FIXED_100M:
			regVal = 0x0015;
			break;
		}
		// just poke them out
		ioStatus &= WriteRegister(slot,DIGHS_CLKGEN_CTRL,regVal);
		board->ShadowClockFreq(frequency);
		if (freqValClipped==1)
			status = STISTATUS_WARNING;
		else
			status = STISTATUS_OK;

		// brc_05-01-02: reset internal wfmc fpga digital clock manager (dll)
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0003);
	
		// brc_05-01-02: enable internal wfmc fpga sample clock
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0001);

		// brc_05-01-02: remove internal wfmc fpga digital clock manager reset
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0000);

		// brc_05-03-02: a delay is necessary to allow dcm dll to lock
		// Returned to 1800 usec, Brian's original value
		WaituSec(1800);
		
	}
	return status;

}

static void UpdateDivReg(UINT slot, double frequency)
{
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
	STEPREG			dividerValue,
					regVal;

	regVal = GetShadowedRegister(slot,DIGHS_PLL_DIV);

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
	WriteRegister(slot,DIGHS_PLL_DIV,regVal);
}

static void UpdateDivReg(UINT slot, DIGHS_CLKSEL select)
{
	STEPREG		dividerValue,
				regVal;

	regVal = GetShadowedRegister(slot, DIGHS_PLL_DIV);

	if (select == DIGHS_CLKSEL_FIXED_100M)
		dividerValue = 3; // program VALUE - 1
	else if (select == DIGHS_CLKSEL_FIXED_80M)
		dividerValue = 4; // program VALUE - 1
	else
		dividerValue = 5; // program VALUE - 1

	regVal &= (0x1f<<5);
	regVal |= dividerValue;

	WriteRegister(slot,DIGHS_PLL_DIV,regVal);
}


static STISTATUS SetReleaseHwClock (
									UINT slot,
									DIGHS_CLKSEL clockSelect,
									double frequency
								   )
{
	STISTATUS			status = STISTATUS_ERROR;
	ULONG				ioStatus=1,
						freqValClipped;
	UINT				busLineTranslated;
	SYNCBUS_LINE		busSel;
	STEPREG				regVal,
						busEnable;
	StiDigHsBoard		*board;
	DIGHS_CLKSEL		prevClockSel;
	double				ddsFrequency;

	if (ValidDigHsSlot(slot) &&
		ValidClockFrequency(frequency) &&
		clockSelect < DIGHS_CLKSEL_NONE)
	{
		// get clock shadow
		board = DigHsGetTestHeadBoard(slot);

		// brc_05-01-02: disable internal wfmc fpga sample clocks
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0002);
		
		// get previous clock selection and test for Syncbus usage
		prevClockSel=board->GetSelectedClockShadow();
		if (prevClockSel > DIGHS_CLKSEL_NONE)
			prevClockSel = DIGHS_CLKSEL_NONE;

		if ((prevClockSel < DIGHS_CLKSEL_FIXED_100M) &&
			(CLKSEL_SBUS_MAP[prevClockSel] != SYNCBUS_LINE_DISABLED))
		{
			// disable the syncbus line as receive
			ioStatus = DspHsSyncBusDirectionControl(slot,CLKSEL_SBUS_MAP[prevClockSel],RECEIVE,DISABLE);
            SyncBusConnection (slot, 0, 0, CLKSEL_SBUS_MAP[prevClockSel]);
            SyncBusConnection (slot, 1, 0, CLKSEL_SBUS_MAP[prevClockSel]);
		}

		busSel = CLKSEL_SBUS_MAP[clockSelect];
		if (busSel != SYNCBUS_LINE_DISABLED)
		{
			// enable the syncbus line to receive on the clock selection path
			ioStatus = DspHsSyncBusDirectionControl(slot,busSel,RECEIVE,ENABLE);
			busLineTranslated = (((UINT) busSel)<<1);
			busEnable = 1;
			regVal = busLineTranslated | busEnable;
			ioStatus &= WriteRegister(slot,DIGHS_SYN_CLK_SEL,regVal);
            SyncBusConnection (slot, 0, 3, busSel);
            SyncBusConnection (slot, 1, 3, busSel);
		}
		else
		{
			// disable the syncbus clock 
			ioStatus &= WriteRegister(slot,DIGHS_SYN_CLK_SEL,0x0);
		}
		// save clock selection for future use
		board->ShadowClockSelect(clockSelect);
		freqValClipped = 0;
		ddsFrequency = 0.0;

		switch (clockSelect)
		{
		case DIGHS_CLKSEL_EXT_SYS:
			regVal = 0x0000;
			break;
		case DIGHS_CLKSEL_EXT_DUT:
			regVal = 0x0028;
			break;
		case DIGHS_CLKSEL_REF_DUT:
			regVal = 0x0015;
			UpdateDivReg(slot, frequency);
			break;
		case DIGHS_CLKSEL_REF_DDS:
			regVal = 0x0012;
			UpdateDivReg(slot, frequency);
			ddsFrequency = frequency / 8.0;
			break;
		case DIGHS_CLKSEL_REF_SYNC_1:
		case DIGHS_CLKSEL_REF_SYNC_2:
		case DIGHS_CLKSEL_REF_SYNC_3:
		case DIGHS_CLKSEL_REF_SYNC_4:
		case DIGHS_CLKSEL_REF_SYNC_5:
		case DIGHS_CLKSEL_REF_SYNC_6:
		case DIGHS_CLKSEL_REF_SYNC_7:
		case DIGHS_CLKSEL_REF_SYNC_8:
			regVal = 0x0010;
			UpdateDivReg(slot, frequency);
			break;
		case DIGHS_CLKSEL_FIXED_100M:
		case DIGHS_CLKSEL_FIXED_80M:
		case DIGHS_CLKSEL_FIXED_66M:
			UpdateDivReg(slot, clockSelect);
			regVal = 0x0018;
			break;
		}

		DspHsDdsSetFrequency(slot, ddsFrequency);
		// just poke them out
		WriteRegister(slot,DIGHS_CLKGEN_CTRL,regVal);
		board->ShadowClockFreq(frequency);
		if (freqValClipped==1)
			status = STISTATUS_WARNING;
		else
			status = STISTATUS_OK;

		// brc_05-01-02: reset internal wfmc fpga digital clock manager (dll)
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0003);
	
		// brc_05-01-02: enable internal wfmc fpga sample clock
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0001);

		// brc_05-01-02: remove internal wfmc fpga digital clock manager reset
		WriteRegister(slot, DIGHS_WFMC_DCM, 0x0000);

		// brc_05-03-02: a delay is necessary to allow dcm dll to lock
		// Returned to 1800 usec, Brian's original value
		//WaituSec(1800);
		WaituSec(3600);
		
	}
	return status;
}


///////////////////////////////////////
// exported functions
///////////////////////////////////////

BOOL ValidDigHsSlot (UINT slot)
{
	char *message;
    if (DigHsGetTestHeadBoard(slot))
    {
        return true;
    }
	else
	{
        message = new char[128];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "DIGHS");
        TraceDriver (message);
		delete [] message;
		return false;
	}
}

BOOL ValidDigHsPin (UINT pin)
{
	char *message;
	if (pin >= DIGHS_CHAN_1 && pin <= DIGHS_CHAN_DUAL)
	{
		return true;
	}
	else
	{
		message = new char[128];
		sprintf(message,"Invalid Pin/Channel Descriptor (%d), in driver DIGHS",pin);
		TraceDriver(message);
		delete [] message;
		return false;
	}
}


StiDigHsBoard* DigHsGetTestHeadBoard (UINT slot)
{
    StiDigHsBoard* testHeadBoard = NULL;
    
	testHeadBoard = (StiDigHsBoard*) GetTestHeadBoard (slot, TH_SLOT_DIGHS);

    return testHeadBoard;
}


DspHsHardwareStatus* DigHsGetHs (UINT slot)
{
    DspHsHardwareStatus* hs = NULL;

    if (ValidDigHsSlot (slot))
    {
        StiDigHsBoard* board = (StiDigHsBoard*) DigHsGetTestHeadBoard (slot);
        if (board)
            hs = board->GetHs();
    }
    return hs;
}

// DigHsBoardInit initializes both the hardware common to DIGHS, AWGHS
// and then the hardware specific to DIGHS
STISTATUS DigHsBoardInit(UINT slot, BOOL initMemory)
{
	STISTATUS		status = STISTATUS_ERROR;
	unsigned short	initVal = 0;
	StiDigHsBoard	*board;
	UINT			bdRev = 0;


	
	if (ValidDigHsSlot(slot))
	{
		board = DigHsGetTestHeadBoard(slot);
		sscanf(board->GetEEProm().GetBoardRevision(),"%02u",&bdRev);
		board->ShadowBoardRev(bdRev);

		// initialize subsystems common to DIGHS and AWGHS
		status = DspHsBoardInit(slot,bdRev);

		// brc was here 10-17-02 
        if (bdRev > 1) {
			// force hardware to set clock again
			board->ShadowClockSelect(DIGHS_CLKSEL_NONE);
    		DigHsSetClock(slot, DIGHS_CLKSEL_REF_DDS, DIGHS_DEFAULT_CLOCK_FREQ);
        }
		// brc end 
		
		DigHsSetTimeout(slot,DIGHS_CHAN_DUAL,1.0);
		DigHsMeasureSetup(slot,DIGHS_CHAN_DUAL,DIGHS_TIME,0,DIGHS_DEFAULT_CLOCK_FREQ);
		
		// physically disconnect both channels
		DigHsDisconnect(slot,DIGHS_CHAN_DUAL);
		
		// set filter and range to defaults
		DigHsSetFilter(slot,DIGHS_CHAN_DUAL,DIGHS_FILTER_NONE);
		DigHsSetRange(slot,DIGHS_CHAN_DUAL,DIGHS_RANGE_MAX_V);
		if (initMemory)
		{
			status = DspHsLoadData(slot,DIGHS_CHAN_1,0,DIGHS_MEM_SIZE,&initVal,0);
			if (status == STISTATUS_OK)
				status = DspHsLoadData(slot,DIGHS_CHAN_2,0,DIGHS_MEM_SIZE,&initVal,0);
		}
	}
    else
    {
		FuncErrorMessage ("DigHsBoardInit");
    }

	return status;
}


// Combined set measure type and bin
C_DRIVER_API IDRIVERS_API STISTATUS DigHsMeasureSetup (
													   UINT slot,
													   UINT pin,
													   DIGHS_MEASURE_TYPE measureType,
													   UINT bin,
													   double clockFreq
													  )
{
	STISTATUS		status = STISTATUS_ERROR;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin))
	{
		status = DigHsSetMeasureType(slot,pin,measureType);
		if (status == STISTATUS_OK)
			status = DigHsSetMeasureBin(slot,pin,bin);
		if (status == STISTATUS_OK)
			status = DigHsSetClock(slot,DIGHS_CLKSEL_REF_DDS,clockFreq);
	}
	else
	{
		FuncErrorMessage("DigHsMeasureSetup");
	}
	return status;
}



// Set range within context of current connection.
// Function will return an error if no valid connection
// has been previously set, as range setting requires
// apriori knowledge of connection type.
STISTATUS DigHsSetRange(UINT slot, UINT pin, DIGHS_RANGE range)
{
	STISTATUS				status = STISTATUS_ERROR;
	DIGHS_CONN_TYPE			currentConnection;
	StiDspHsBoard			*testHeadBoard;
	char					*message;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin) &&
		ValidDigHsRange(range))
	{
		if (pin == DIGHS_CHAN_DUAL)
		{
			status = DigHsSetRange(slot,DIGHS_CHAN_1,range);
			if (status==STISTATUS_OK)
				status = DigHsSetRange(slot,DIGHS_CHAN_2,range);
			return status;
		}
		
		pin--;
		
		testHeadBoard = (StiDspHsBoard *)DigHsGetTestHeadBoard(slot);
		currentConnection = testHeadBoard->GetConnectionShadow(pin);
		// if there is no valid connection
		if (currentConnection == DIGHS_CONN_NONE)
		{
			// shadow range for later connection statement(s)
			testHeadBoard->ShadowRange(pin,range);
			status = STISTATUS_OK;
		}
		else if (currentConnection < DIGHS_CONN_COAX)
		{
			status = DigHsConnect(slot,pin+1,currentConnection,range,DIGHS_FILTER_NO_CHANGE);
		}
		else if (currentConnection == DIGHS_CONN_COAX)
		{
			if (range == DIGHS_RANGE_MAX_V || range == DIGHS_RANGE_NO_CHANGE)
				status = STISTATUS_OK;
			else
			{
				message = new char[128];
				sprintf(message,"Range for coaxial connections is fixed at 1V... Slot %d, Pin %d",slot,pin+1);
				TraceDriver(message);
				delete [] message;			
			}
		}
	}
    if (status == STISTATUS_ERROR)
    {
		FuncErrorMessage ("DigHsSetRange");
    }

	return status;
}




// Select filter for current or future pin connection
STISTATUS DigHsSetFilter(UINT slot, UINT pin, DIGHS_FILTER filter)
{
	STISTATUS		status = STISTATUS_ERROR;
	STEPREG			regVal,
					tmuConnect;
	UINT			regAddress;
	ULONG			ioStatus;
	StiDspHsBoard*	testHeadBoard;

	// test for valid slot
	if (!(slot&CHECKED) && !ValidDigHsSlot(slot))
		return status;

	// test for valid pin
	if (!(pin&CHECKED) && !ValidDigHsPin(pin))
		return status;

	if (pin==DIGHS_CHAN_DUAL)
	{
		status = DigHsSetFilter(slot,DIGHS_CHAN_1,filter);
		if (status == STISTATUS_OK)
			status = DigHsSetFilter(slot,DIGHS_CHAN_2,filter);
		return status;
	}

	pin = (~CHECKED&pin) - 1;
	slot &= ~CHECKED;

	if (ValidDigHsFilter(filter))
	{
		if (filter < DIGHS_FILTER_NO_CHANGE)
		{
		    // need to preserve the TMU connection state
			regAddress = DIGHS_CH1_RLY2+(pin*2);
			regVal = GetShadowedRegister(slot,regAddress);
			tmuConnect = (regVal >> 9) & 0x1;
			// form, write out TMU and filter setttings
			regVal = FILTER_CONN_MAP[filter] | (tmuConnect<<9);
			ioStatus = WriteRegister(slot,regAddress,regVal);	
			testHeadBoard = (StiDspHsBoard *)DigHsGetTestHeadBoard (slot);
			testHeadBoard->ShadowFilter(pin,filter);
		}
		status = STISTATUS_OK;
	}
    else
    {
		FuncErrorMessage ("DigHsSetFilter");
    }

	return status;
}


// Connect input to channel, set range, filter
STISTATUS DigHsConnect (
						UINT slot, 
						UINT pin, 
						DIGHS_CONN_TYPE connect,
						DIGHS_RANGE range,
						DIGHS_FILTER filter
					   )
{

	STISTATUS		status = STISTATUS_ERROR;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot(slot) && 
		ValidDigHsPin(pin) &&
		ValidDigHsConnection(connect))
	{
		if (pin==DIGHS_CHAN_DUAL)
		{
			status = DigHsConnect (slot, DIGHS_CHAN_1,connect,range,filter);
			if (status == STISTATUS_OK)
				status = DigHsConnect (slot, DIGHS_CHAN_2,connect,range,filter);
			return status;
		}
		if (range == DIGHS_RANGE_NO_CHANGE)
		{
			board = DigHsGetTestHeadBoard (slot);
			range = board->GetRangeShadow(pin-1);
		}
		// if user selects COAX and range is not MAX
		if (connect == DIGHS_CONN_COAX && range != DIGHS_RANGE_MAX_V)
		{
			// force range to 1v, DspHsConnect will do the rest
			range = DIGHS_RANGE_MAX_V;
		}

		status = DspHsConnect (slot,pin,connect,range);
		if (status == STISTATUS_OK)
		{
			if (filter < DIGHS_FILTER_NO_CHANGE)
			{
				status = DigHsSetFilter(slot|CHECKED,pin|CHECKED,filter);
			}
		}
	}
    else
    {
		FuncErrorMessage ("DigHsConnect");
    }

	return status;
}


// Disconnect pin from external connections.
// Disconnect un-energizes all DUT,Analog,Cal and Range relays for the addressed pin
// filter setting(s) are unaffected
STISTATUS DigHsDisconnect (UINT slot, UINT pin)
{
	STISTATUS		status=STISTATUS_ERROR;

	status = DigHsConnect(slot,pin,DIGHS_CONN_NONE,DIGHS_RANGE_NO_CHANGE,DIGHS_FILTER_NO_CHANGE);
	return status;
}


STISTATUS DigHsSetOffsetReference(UINT slot, UINT pin, DIGHS_OFFSET_TYPE offset)
{
	STISTATUS			status = STISTATUS_ERROR;
	StiDigHsBoard		*board;
	DIGHS_CONN_TYPE		connection;
	char				*message;
	DIGHS_OFFSET_REF	reference;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin) &&
		(offset < DIGHS_OFFSET_NONE))
	{
		
		if (pin==DIGHS_CHAN_DUAL)
		{
			status = DigHsSetOffsetReference(slot,DIGHS_CHAN_1,offset);
			if (status == STISTATUS_OK)
				status = DigHsSetOffsetReference(slot,DIGHS_CHAN_2,offset);
			return status;
		}
		board = DigHsGetTestHeadBoard(slot);
		connection = board->GetConnectionShadow(pin-1);

		// if the current connection is DUT
		// or if the user want card ground for non dut connection
		reference = DIGHS_OFFSET_REF_GND;
		if (connection <= DIGHS_CONN_DUT_DIFF_A)
		{
			if (offset==DIGHS_OFFSET_DUT)
				reference = DIGHS_OFFSET_REF_DUT_A;
		}
		else if (connection <= DIGHS_CONN_DUT_DIFF_B)
		{
			if (offset == DIGHS_OFFSET_DUT)
				reference = DIGHS_OFFSET_REF_DUT_B;
		}
		else if (connection >= DIGHS_CONN_ABUS_SE_P && offset != DIGHS_OFFSET_GND)
		{
			message = new char[128];
			sprintf(message,"DIGHS Slot %d, Pin %d Invalid Offset Request, Default to GND.",slot,pin);
			TraceDriver(message);
			delete[] message;
		}
		status = DspHsSetOffsetReference(slot,pin,reference);
	}
    else
    {
		FuncErrorMessage ("DigHsSetDutReference");
    }
	return status;
}


// Connect buffered analog channel (pin) to TMU output
STISTATUS DigHsTmuConnect (UINT slot, UINT pin)
{
	STISTATUS		status=STISTATUS_ERROR;	

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin) &&
		pin < DIGHS_CHAN_DUAL)
	{
		status = DspHsTmuConnect(slot,pin);
	}
    else
    {
		FuncErrorMessage ("DigHsTmuConnect");
    }

	return status;
}


// Disconnect buffered analog channel (pin) to TMU output
STISTATUS DigHsTmuDisconnect (UINT slot)
{
	STISTATUS		status=STISTATUS_ERROR;	
	
	if (ValidDigHsSlot(slot))
	{
		status = DspHsTmuDisconnect(slot);
	}
    else
    {
		FuncErrorMessage ("DigHsTmuDisconnect");
    }

	return status;
}

static char* syncMasterMode[DSPHS_SBUS_MSTR_MODE_3 + 1] = 
{
    "Done",
    "None",
    "None"
};

static void SyncBusConnection (UINT slot, UINT pin, DSPHS_SBUS_MSTR_MODE mode, SYNCBUS_LINE line)
{
    char text[64];
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIGHS;
    sprintf (text, "DIGHS%d, %s", pinNumber, syncMasterMode[mode]);
    connection.master = TRUE;
    connection.slave  = FALSE;
    connection.usageMode = mode;
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    if (mode == DSPHS_SBUS_MSTR_MODE_3)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}


STISTATUS DigHsSyncBusMasterEnable (UINT   slot,
									UINT   pin,
									SYNCBUS_LINE line,
									DIGHS_SBUS_MSTR_MODE mode)
{
	STISTATUS	status = STISTATUS_ERROR;
	ULONG		ioStatus;
	STEPREG		regVal,
				mask,
				pinBit;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin) &&
		pin < DIGHS_CHAN_DUAL)
	{
		// translate channel number
		pin--;

		// set up transceivers first
		ioStatus = DspHsSyncBusDirectionControl (slot, line, ENABLE, DRIVE);

		// 3/15/2002 only one master mode for DIGHS
		if (mode == DIGHS_MEAS_COMPLETE)
		{
			regVal = GetShadowedRegister(slot,DIGHS_SYN_DRV_SEL);
			mask = ~(1<<line);
			pinBit = (pin<<line);
			regVal &= mask;
			regVal |= pinBit;
			ioStatus &= WriteRegister(slot,DIGHS_SYN_DRV_SEL,regVal);
            SyncBusConnection (slot, pin, DSPHS_SBUS_MSTR_MODE_1, line);
		}
		status = STISTATUS_OK;
	}
    else
    {
		FuncErrorMessage ("DigHsSyncBusMasterEnable");
    }

	return status;
}



STISTATUS DigHsSyncBusMasterDisable (UINT   slot,
									 SYNCBUS_LINE line,
									 DIGHS_SBUS_MSTR_MODE mode)

{
	STISTATUS	status = STISTATUS_ERROR;
	STEPREG		regVal;
	ULONG		ioStatus;

	if (ValidDigHsSlot(slot))
	{
		// tear down transceivers
		ioStatus = DspHsSyncBusDirectionControl (slot, line, DISABLE, DRIVE);
		
		// zero out channel bit for this syncbus line
		if (mode == DIGHS_MEAS_COMPLETE)
		{
			regVal = GetShadowedRegister(slot,DIGHS_SYN_DRV_SEL);
			regVal &= ~(1<<line);
			ioStatus &= WriteRegister(slot,DIGHS_SYN_DRV_SEL,regVal);			
            SyncBusConnection (slot, 0, DSPHS_SBUS_MSTR_MODE_3, line);
            SyncBusConnection (slot, 1, DSPHS_SBUS_MSTR_MODE_3, line);
		}
		status = STISTATUS_OK;
	}
    else
    {
		FuncErrorMessage ("DigHsSyncBusMasterDisable");
    }


	return status;
}


// Select External System Clock Exclusively.
// Note:	Both channels use same sample clock source.
STISTATUS DigHsSetExternalClock (UINT slot)
{
	STISTATUS			status = STISTATUS_ERROR;
	ULONG				ioStatus;

	if (ValidDigHsSlot(slot))
	{
		ioStatus = WriteRegister(slot,DSPHS_CLKGEN_CTRL,(1<<6));
		status = STISTATUS_OK;
	}
    else
    {
		FuncErrorMessage ("DigHsSetExternalClock");
    }

	return status;
}



// Set ADC sample clock source and frequency
// Notes:	Both channels use same sample clock source.
//			External and fixed clock source selections only store
//			user provided frequency for future reference.
STISTATUS DigHsSetClock (
						 UINT slot, 
						 DIGHS_CLKSEL clockSelect, 
						 double frequency
						)
{
	STISTATUS		retVal = STISTATUS_OK;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot(slot))
	{
		board = DigHsGetTestHeadBoard(slot);

		if ((board->GetClockFreqShadow() != frequency) ||
			(board->GetSelectedClockShadow() != clockSelect))
		{
			if (board->GetBoardRevShadow() > 1)
				retVal = SetReleaseHwClock(slot,clockSelect,frequency);
			else
				retVal = SetProtoHwClock(slot,clockSelect,frequency);
		}
	}
	else
		retVal = STISTATUS_ERROR;

	return retVal;
}


// Select a clock source/type
// Note:	Both channels use same sample clock source.
STISTATUS DigHsSelectClock (UINT slot, DIGHS_CLKSEL clockSelect)
{
	STISTATUS			status = STISTATUS_ERROR;
	StiDigHsBoard		*board;
	double				currentFrequency;

	if (ValidDigHsSlot(slot))
	{
		board = DigHsGetTestHeadBoard(slot);
		currentFrequency = board->GetClockFreqShadow();
		status = DigHsSetClock(slot,clockSelect,currentFrequency);		
	}
	return status;
}

STISTATUS DigHsSetTrigger ( UINT slot,UINT pin, DSPHS_TRIGGER trigger )
{
    DigHsGetTestHeadBoard(slot)->ShadowTrigger( pin-1, trigger ); 
    return STISTATUS_OK;
}

// Trigger an acquisition on a pin
STISTATUS DigHsTrigger (UINT slot,UINT pin)

{
	
	STISTATUS		status = STISTATUS_ERROR;
	STEPREG			bits, 
					mask;
	ULONG			chanInc,
					ioStatus;


	if (ValidDigHsSlot(slot)&&
		ValidDigHsPin(pin))

	{
		// handle both channels
		if (pin == DIGHS_CHAN_DUAL) 
		{
			// Channel 1 Will start with chan 1 setup in DigHsStart(DIGHS_CHAN_DUAL)
			// start by setting trigger bit on the Channel 
			status = DigHsTrigger (slot, DIGHS_CHAN_1);

			return status;
		}
		pin--;
		chanInc = DIGHS_WFMC_CH2_OFFSET * pin;

		// set-up the trigger
		bits = DIGHS_CPU_TRIGGER;

		mask = DIGHS_SYNCBUS_TRIGGER_MASK | DIGHS_CPU_TRIGGER 
				| DIGHS_SYNCBUS_TRIGGER_ENABLE | DIGHS_EXT_SYNC_ENABLE;

		ioStatus = DigHsCtrlSet (slot, pin, bits, mask);
        DigHsGetTestHeadBoard(slot)->ShadowRunning(pin, DSP_STATE_RUNNING);		
		status = STISTATUS_OK;
	}
    else
    {
        FuncErrorMessage ("DigHsTrigger");
    }

	return status;
}



const SYNCBUS_LINE SYNC_LINE_TRIGGER_MAP[DIGHS_TRIGGER_SW+1] = 
{
	SYNCBUS_LINE_DISABLED,
	SYNCBUS_LINE_1,
	SYNCBUS_LINE_2,
	SYNCBUS_LINE_3,
	SYNCBUS_LINE_4,
	SYNCBUS_LINE_5,
	SYNCBUS_LINE_6,
	SYNCBUS_LINE_7,
	SYNCBUS_LINE_8,
	SYNCBUS_LINE_DISABLED
};

STISTATUS DigHsStart (
					  UINT   slot,
					  UINT   pin,
					  ULONG  startAddress,
					  ULONG  numPoints,
					  DIGHS_TRIGGER trigger,
					  BOOL chanBUseChanAStart
					 )
{
	STISTATUS		status = STISTATUS_ERROR;
	STEPREG			regValue, 
					bits,
					mask;
	ULONG			chanInc,
					ioStatus;
	StiDigHsBoard	*board;
	DIGHS_CLKSEL	userSelectedClock;
	DIGHS_TRIGGER	prevTrigger;

	if (ValidDigHsSlot (slot) &&
		ValidDigHsPin(pin))
	{

		if (pin == DIGHS_CHAN_DUAL) {

			status = DigHsStart (slot, DIGHS_CHAN_2, startAddress, numPoints, DIGHS_TRIGGER_SW, true);

			if (status == STISTATUS_OK)
				
				// start both channels 
				status = DigHsStart (slot, DIGHS_CHAN_1, startAddress, numPoints, trigger, false);

			return status;
		}

        pin--;

		board = DigHsGetTestHeadBoard(slot);
		prevTrigger = board->GetTriggerShadow(pin);
		chanInc = DIGHS_WFMC_CH2_OFFSET * pin;
		// Clear Bits that generate running status flag, clear overrange flag
		bits = 0;
		mask = (
				DIGHS_CPU_TRIGGER | 
				DIGHS_SYNCBUS_TRIGGER_ENABLE | 
				DIGHS_EXT_SYNC_ENABLE | 
				DIGHS_CLR_OVERRANGE_FLAG
			   );

		ioStatus = DigHsCtrlSet (slot, pin, bits, mask);

		// set address 
		regValue = (STEPREG)(startAddress & 0xffff);
		ioStatus &= WriteRegister ( slot, (DIGHS_1_ADDR_L + chanInc), regValue );
		regValue = (STEPREG)((startAddress>>16) & 0xffff);
		ioStatus &= WriteRegister ( slot, (DIGHS_1_ADDR_H + chanInc), regValue );
		// set length
		regValue = (STEPREG)((numPoints-1) & 0xffff);
		ioStatus &= WriteRegister ( slot, (DIGHS_1_LEN_L + chanInc), regValue );
		regValue = (STEPREG)(((numPoints-1)>>16) & 0xffff);
		ioStatus &= WriteRegister ( slot, (DIGHS_1_LEN_H + chanInc), regValue );


		switch (trigger) {
			case DIGHS_TRIGGER_SW:
				// don't set any trigger bits
				bits = 0;
				break;
			case DIGHS_TRIGGER_CPU:
				bits = DIGHS_CPU_TRIGGER;
				break;
			case DIGHS_TRIGGER_SYNC_1:
			case DIGHS_TRIGGER_SYNC_2:
			case DIGHS_TRIGGER_SYNC_3:
			case DIGHS_TRIGGER_SYNC_4:
			case DIGHS_TRIGGER_SYNC_5:
			case DIGHS_TRIGGER_SYNC_6:
			case DIGHS_TRIGGER_SYNC_7:
			case DIGHS_TRIGGER_SYNC_8:
				if (SYNC_LINE_TRIGGER_MAP[trigger] != SYNC_LINE_TRIGGER_MAP[prevTrigger] &&
					SYNC_LINE_TRIGGER_MAP[prevTrigger] != SYNCBUS_LINE_DISABLED)
                {
					DspHsSyncBusDirectionControl (slot,SYNC_LINE_TRIGGER_MAP[prevTrigger],RECEIVE,DISABLE);
                    SyncBusConnection (slot, pin, 2, (SYNCBUS_LINE) (trigger - DIGHS_TRIGGER_SYNC_1));
                }
				DspHsSyncBusDirectionControl (slot, SYNC_LINE_TRIGGER_MAP[trigger],RECEIVE,ENABLE);
                SyncBusConnection (slot, pin, 2, (SYNCBUS_LINE) (trigger - DIGHS_TRIGGER_SYNC_1));
				bits = ((trigger - DIGHS_TRIGGER_SYNC_1) << DIGHS_SYNCBUS_TRIGGER_SHIFT);
				bits = bits | DIGHS_SYNCBUS_TRIGGER_ENABLE;
				// syncbus trigger uses associated syncbus clk
				// test selected clock source
				// if source is not a syncbus line, set syncbus clock select mux
				// but do not enable syncbus clock enable (register: DSPHS_SYN_CLK_SEL)
				userSelectedClock=board->GetSelectedClockShadow();
				
				if (userSelectedClock < DIGHS_CLKSEL_REF_SYNC_1 || 
					userSelectedClock > DIGHS_CLKSEL_REF_SYNC_8)
				{
					regValue = GetShadowedRegister(slot,DIGHS_SYN_CLK_SEL);
					regValue &= ~((DIGHS_TRIGGER_SYNC_8 - 1)<<1);
					regValue |= ((trigger - DIGHS_TRIGGER_SYNC_1)<<1);
					WriteRegister(slot,DIGHS_SYN_CLK_SEL, regValue);
				}					
				
				break;
		}
		if (chanBUseChanAStart)
		{
			bits = bits | DIGHS_EXT_SYNC_ENABLE;
		}

		// clear OVERRANGE just in case
		bits = bits | DIGHS_CLR_OVERRANGE_FLAG;
		bits = bits | DIGHS_IMMED_TRIGGER_MODE;
		mask = (DIGHS_SYNCBUS_TRIGGER_MASK << DIGHS_SYNCBUS_TRIGGER_SHIFT)
				| DIGHS_CPU_TRIGGER 
				| DIGHS_IMMED_TRIGGER_MODE | DIGHS_STOP_TRIGGER_MODE
				| DIGHS_SYNCBUS_TRIGGER_ENABLE | DIGHS_EXT_SYNC_ENABLE
				| DIGHS_CLR_OVERRANGE_FLAG;

		ioStatus &= DigHsCtrlSet (slot, pin, bits, mask);
		board->ShadowTrigger(pin,trigger);
        if (trigger == DIGHS_TRIGGER_CPU)
            board->ShadowRunning(pin, DSP_STATE_RUNNING);
		status = STISTATUS_OK;
	}
    else
    {
		FuncErrorMessage ("DigHsStart");
    }

	return status;
}


STISTATUS DigHsStop(UINT slot, UINT pin)
{
	STISTATUS		status = STISTATUS_ERROR;
	STEPREG			bits,
					mask;
	ULONG			ioStatus;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin))
	{
		if (pin == DIGHS_CHAN_DUAL) {

			status = DigHsStop (slot, DIGHS_CHAN_1);

			if (status == STISTATUS_OK)

				status = DigHsStop (slot, DIGHS_CHAN_2);

			return status;
		}
		pin--;

		bits = DIGHS_IMMED_TRIGGER_MODE | DIGHS_STOP_TRIGGER_MODE | DIGHS_CPU_TRIGGER;
		mask = bits;

		ioStatus = DigHsCtrlSet (slot, pin, bits, mask);
		status = STISTATUS_OK;
        DigHsGetTestHeadBoard(slot)->ShadowRunning(pin, DSP_STATE_IDLE);
	}
	else
	{
		FuncErrorMessage("DigHsStop");
	}

	return status;

}


// Wait until DONE bit is set or time out is reached
STISTATUS DigHsWait(UINT slot, UINT pin, float time)
{
	STISTATUS		status = STISTATUS_OK;
	STEPREG			regValue;
	ULONG			chanInc,
					ioStatus=1;
	StiDigHsBoard	*board;
	struct timeb	timebuffer;
	signed int		timeS,timeM;
	double		timeF1,timeF2,timeE;
	int		done = 0;


	if (ValidDigHsSlot (slot) &&
		ValidDigHsPin(pin))
	{

		if (pin == DIGHS_CHAN_DUAL) 
		{
			status = DigHsWait (slot, DIGHS_CHAN_1, time);

			if (status == STISTATUS_OK)
				
				status = DigHsWait (slot, DIGHS_CHAN_2, time);

			return status;
		}
		board = DigHsGetTestHeadBoard (slot);
                pin--;

		chanInc = DIGHS_WFMC_CH2_OFFSET * pin;

		// get time for timeout
		ftime( &timebuffer );
		timeS = timebuffer.time;
		timeM = timebuffer.millitm;
		timeF1 = double(timeS) +  double(timeM)/1e3;
		timeE = 0;

		while (!done && (timeE < time)) // sampling
		{
			ioStatus &= ReadRegister ( slot, (DIGHS_1_STATUS + chanInc), &regValue );
			if (regValue & DIGHS_DIGITIZER_RUNNING) 
			{
				ftime( &timebuffer );
				timeS = timebuffer.time;
				timeM = timebuffer.millitm;
				timeF2 = double(timeS) +  double(timeM)/1e3;
				timeE = timeF2 - timeF1;
			}
			else 
			{
				done = 1;
			}
		}
		// if done flag was set
		if (done) 
		{
		  status = STISTATUS_OK;
		  board->SetTimeOutFlag(pin,FALSE);
		}
		// digitizer timed out
		else
		{
		  status = STISTATUS_WARNING;
		  board->SetTimeOutFlag(pin,TRUE);
		}
		// check overrange (status reg already available)
		board->SetOverRangeFlag(pin,FALSE);
		if (regValue & DIGHS_ADC_OVERRANGE) 
		{
			// clear overrange condition
			ioStatus &= ReadRegister ( slot, (DIGHS_1_WF_CTRL + chanInc), &regValue );
			regValue = regValue | DIGHS_CLR_OVERRANGE_FLAG;
			ioStatus &= WriteRegister ( slot, (DIGHS_1_WF_CTRL + chanInc), regValue );

			// pin at this point has been adjusted (User selected pin - 1)
			if (FALSE==board->OverRangeWarnDisabled(pin))
			{
			  // set the error code, but we still want data
			  board->SetOverRangeFlag(pin,TRUE);
			}
		}
        DigHsGetTestHeadBoard(slot)->ShadowRunning(pin, DSP_STATE_IDLE);		
	}
    else
    {
       status = STISTATUS_ERROR;
       FuncErrorMessage ("DigHsWait");
    }

        return status;
}


// Read out an acquired waveform
STISTATUS DigHsReadWaveform (
							 UINT   slot,
							 UINT   pin,
							 ULONG  startAddress,
							 ULONG  numPoints,
							 float  *waveChan1,
							 float  *waveChan2,
							 BOOL   calFlag
							)
{
	STISTATUS			status = STISTATUS_ERROR;
	DIGHS_MEASURE_TYPE	measType;
	DIGHS_RANGE			currentRange;
	DIGHS_FILTER		currentFilter;
	DIGHS_CONN_TYPE		currentConnection;
	CCV_STATE			calState;
	StiDigHsBoard		*board;
	StiDigHsCalibration *calibration;
	CComplex			dftResult;
	unsigned short		*digitalDataArray;
	short				temp;
	float				*chanData,
						*freqData,
						*pWaveChan = NULL,
						scale,
						fftScaleFactor,
						connectionScale,
						timeOut,
						gain,
						offset;
	ULONG				i;
	UINT				bin,
						pole;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin) &&
		ValidPointCount(numPoints) &&
		ValidDestinations(waveChan1, waveChan2))
	{
		if (pin == DIGHS_CHAN_DUAL)
		{
			if (waveChan1 != NULL)
				status = DigHsReadWaveform(slot,DIGHS_CHAN_1,startAddress,numPoints,waveChan1,NULL,false);

			if (status == STISTATUS_OK && waveChan2 != NULL)
				status = DigHsReadWaveform(slot,DIGHS_CHAN_2,startAddress,numPoints,NULL,waveChan2,false);

			return status;
		}
		
		// single channel at this point, associate pin with waveChan(n)
		if (pin == DIGHS_CHAN_1) 
		{
			if (waveChan1 != NULL)
				pWaveChan = waveChan1;
			else
			{
				TraceDriver("Invalid Array Reference for Pin in DigHsReadWaveform()");
				return STISTATUS_ERROR;
			}
		}
		else if (pin == DIGHS_CHAN_2) 
		{
			// allow Rfd pass (..., NULL, waveChan2) or (....,waveChan1, waveChan2)
			if (waveChan2 != NULL)
			{
				// allow Rfd pass (..., NULL, waveChan2) 
				pWaveChan = waveChan2;
			}
			else  
			{
				// waveChan1 determined to be valid at this point by ValidDestinations()
				pWaveChan = waveChan1;
			}
		}
		// get all the board state characteristics
		board = DigHsGetTestHeadBoard(slot);
		calState =  board->GetCalibrated();
		calibration = GetCalibration(slot);
		currentRange = board->GetRangeShadow(pin-1);
		currentConnection = board->GetConnectionShadow(pin-1);
		currentFilter = board->GetFilterShadow(pin-1);
		
		// default factors
		connectionScale = 1.0;
		gain = 1.0;
		offset = 0.0;

		if (currentConnection == DIGHS_CONN_COAX) 
		{
			connectionScale = -1.0;
			if (1==board->GetBoardRevShadow())
			{
				// coaxial connections bypass gain stage and are calibrated through RF
				connectionScale *= 0.5;
			}
		}
		else if (calibration && calState == CCV_PASSED && currentConnection < DIGHS_CONN_COAX)
		{
			pole = ((unsigned int) currentConnection) % 3;
			gain = calibration->GetMeasureGain(pin-1,pole,currentRange,currentFilter);
			offset = calibration->GetMeasureOffset(pin-1,pole,currentRange,currentFilter);
		}

		if (currentRange < DIGHS_RANGE_NO_CHANGE)
			scale = RANGE_SCALE_MAP[currentRange] * connectionScale;
		else
			scale = RANGE_SCALE_MAP[DIGHS_RANGE_MAX_V] * connectionScale;

		// determine requested measurement type
		measType = DigHsGetMeasureType(slot,pin);

		// wait for the digitizer channel to finish sampling
		timeOut = DigHsGetTimeout(slot, pin);
		status = DigHsWait (slot, pin, timeOut);
		if (status != STISTATUS_OK)
		{
			for (i=0; i < numPoints; i++) 
			{
				pWaveChan[i] = 0.0;
			}
			if (status == STISTATUS_WARNING)
			  // timeout -- no data, now user's responsibility to check timeout flag
			  // all 0 data should give a clue
			  return STISTATUS_OK;  
		        else
			  return status;
		}

		digitalDataArray = new unsigned short[numPoints];
		chanData = new float[numPoints];

		ManageClockQueue(slot,PUSH);
		// read digital data from memory
		DspHsReadData (slot, pin, startAddress, numPoints, digitalDataArray);

		ManageClockQueue(slot,POP);

		// convert and scale digital data to floating point domain
		for (i=0; i < numPoints; i++) 
		{
			// sign extend the bit
			temp = digitalDataArray[i]<<4;
			chanData[i] = ((((float)(temp>>4)/2047.0f ) * scale) - offset) *  gain;
			// presume TIME domain data acquisition
			pWaveChan[i] = chanData[i];
		}
		switch (measType)
		{
			case DIGHS_TIME:
				break;
			case DIGHS_MAG:
			case DIGHS_MAG_PHASE:
					bin = DigHsGetMeasureBin( slot, pin );
					dftResult = mathLib.DFT( chanData, numPoints, bin );
					pWaveChan[0] = sqrt( 2.0 * dftResult.Square() );	// Vrms

					if ( measType == DIGHS_MAG_PHASE )
						pWaveChan[1] = dftResult.GetPhase();
				break;
			case DIGHS_FREQ:
					freqData = new float[numPoints];
					mathLib.Rfft (chanData, freqData, numPoints);
					fftScaleFactor = 1.0f/(float)numPoints;
					for (i=0;i<numPoints/2;i++) 
					{
						pWaveChan[i] = sqrt(2.0*(freqData[2*i]*freqData[2*i]+freqData[2*i+1]*freqData[2*i+1]));
						pWaveChan[i] *= fftScaleFactor;
					}
					delete []freqData;
				break;
						
		}
		// clean up
		delete [] digitalDataArray;
		delete [] chanData;
	}
    else
    {
		FuncErrorMessage ("DigHsReadWaveform");
    }

	return status;
}


// Read binary data from memory
STISTATUS DigHsReadBinaryData (
							  UINT slot,
							  UINT pin,
							  ULONG startAddress,
							  ULONG numPoints,
							  USHORT *chan1Data,
							  USHORT *chan2Data
							 )
{
	STISTATUS		status = STISTATUS_ERROR;
	USHORT			*pChanData;
	UINT			i;
	float			timeOut;
	char			*message;


	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin) &&
		ValidPointCount(numPoints) &&
		ValidDestinations(chan1Data, chan2Data))
	{

		if (pin == DIGHS_CHAN_DUAL)
		{
			status = DigHsReadBinaryData(slot,DIGHS_CHAN_1,startAddress,numPoints,chan1Data,NULL);

			if (status == STISTATUS_OK)
			
				status = DigHsReadBinaryData(slot,DIGHS_CHAN_2,startAddress,numPoints,NULL,chan2Data);

			return status;
		}
		// single channel at this point, associate pin with waveChan(n)
		if (pin == DIGHS_CHAN_1) 
		{
			if (chan1Data != NULL)
				pChanData = chan1Data;
			else
			{
				TraceDriver("Invalid Array Reference for Pin in DigHsReadFixedData()");
				return STISTATUS_ERROR;
			}
		}
		else if (pin == DIGHS_CHAN_2) 
		{
			// allow Rfd pass (..., NULL, chan2Data) or (....,chan1Data, chan2Data)
			if (chan2Data != NULL)
			{
				// allow Rfd pass (..., NULL, chan2Data) 
				pChanData = chan2Data;
			}
			else  
			{
				// chan1Data determined to be valid at this point by ValidDestinations()
				pChanData = chan1Data;
			}
		}		

		// wait for the digitizer channel to finish sampling
		timeOut = DigHsGetTimeout(slot, pin);
		status = DigHsWait (slot, pin, timeOut);
		if(status == STISTATUS_OK)
		{
			ManageClockQueue(slot,PUSH);
			// read digital data from memory
			status = DspHsReadData (slot, pin, startAddress, numPoints, pChanData);
			ManageClockQueue(slot,POP);
		}
		else
		{
			// zero out the array
			for (i=0; i < numPoints; i++) 
			{
				pChanData[i] = 0;
			}
			message = new char[128];
			sprintf(message,"Time out exceeds %.3esec. on channel %d in DigHsReadFixedData()",timeOut,pin);
			TraceDriver(message);
			delete [] message;
		}
	}
    else
    {
		FuncErrorMessage ("DigHsReadFixedData");
    }

	return status;
}


STISTATUS DigHsSetMeasureType (UINT slot, UINT pin, DIGHS_MEASURE_TYPE measureType)
{
	STISTATUS			status = STISTATUS_ERROR;
	StiDigHsBoard		*board;

	if (ValidDigHsSlot (slot) &&
		ValidDigHsPin(pin))
	{
		if (pin == DIGHS_CHAN_DUAL) {

			status = DigHsSetMeasureType (slot, DIGHS_CHAN_1, measureType);

			if (status == STISTATUS_OK)
				status = DigHsSetMeasureType (slot, DIGHS_CHAN_2, measureType);

			return status;
		}

        pin--;

	    board = DigHsGetTestHeadBoard (slot);
	    if (board)
		{
	       board->SetChanMeasureType(pin, measureType);
		   status = STISTATUS_OK;
		}
    }
    else
    {
		FuncErrorMessage ("DigHsSetMeasureType");
    }
	return status;
}


DIGHS_MEASURE_TYPE DigHsGetMeasureType (UINT slot, UINT pin)

{
	DIGHS_MEASURE_TYPE	measureType = DIGHS_TIME;
	StiDigHsBoard		*board;

	if (ValidDigHsSlot (slot) &&
		ValidDigHsPin(pin))
	{
		if (pin == DIGHS_CHAN_DUAL) 
		{
			measureType = DigHsGetMeasureType (slot, DIGHS_CHAN_1);
			return measureType;
		}

        pin--;

        board = DigHsGetTestHeadBoard (slot);
        if (board)
           measureType = board->GetChanMeasureType(pin);
	}
    else
    {
		FuncErrorMessage ("DigHsGetMeasureType");
    }

	return measureType;
}


STISTATUS DigHsSetMeasureBin (UINT slot, UINT pin, UINT measureBin)
{
	STISTATUS			status = STISTATUS_ERROR;
	StiDigHsBoard		*board;

	if (ValidDigHsSlot (slot) &&
		ValidDigHsPin(pin))
	{
		if (pin == DIGHS_CHAN_DUAL) {

			status = DigHsSetMeasureBin(slot, DIGHS_CHAN_1, measureBin);

			if (status == STISTATUS_OK)
				status = DigHsSetMeasureBin (slot, DIGHS_CHAN_2, measureBin);

			return status;
		}

        pin--;
		// board pointer is validated by ValidDigHsSlot()
		board = DigHsGetTestHeadBoard (slot);
		board->SetChanMeasureBin(pin, measureBin);
		status = STISTATUS_OK;
    }
    else
    {
		FuncErrorMessage ("DigHsSetMeasureBin");
    }
	return status;
}


UINT DigHsGetMeasureBin (UINT slot, UINT pin)

{
	UINT			measureBin = 0;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot (slot) &&
		ValidDigHsPin(pin))
	{
		if (pin == DIGHS_CHAN_DUAL) 
		{
			measureBin = DigHsGetMeasureType (slot, DIGHS_CHAN_1);
			return measureBin;
		}

        pin--;

		// board pointer is validated from ValidDigHsSlot()
        board = DigHsGetTestHeadBoard (slot);
        measureBin = board->GetChanMeasureBin(pin);
	}
    else
    {
		FuncErrorMessage ("DigHsGetMeasureBin");
    }

	return measureBin;
}



STISTATUS DigHsSetTimeout (UINT slot, UINT pin, float timeout)

{
	STISTATUS		status = STISTATUS_ERROR;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot (slot)&&
		ValidDigHsPin (pin))
	{
		if (pin == DIGHS_CHAN_DUAL) 
		{

			status = DigHsSetTimeout (slot, DIGHS_CHAN_1, timeout);

			if (status == STISTATUS_OK)
				
				status = DigHsSetTimeout (slot, DIGHS_CHAN_2, timeout);

			return status;
		}

        pin--;
        board = DigHsGetTestHeadBoard (slot);
        board->SetChanTimeout(pin, timeout);
		status = STISTATUS_OK;

	}
    else
    {
		FuncErrorMessage ("DigHsSetTimeout");
    }

	return status;
}


float DigHsGetTimeout (UINT slot, UINT pin)
{
	float			timeOut=0.0;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin))
	{
		if (pin == DIGHS_CHAN_DUAL) 
		{
			timeOut = DigHsGetTimeout (slot, DIGHS_CHAN_1);
			return timeOut;
		}

        pin--;
        board = DigHsGetTestHeadBoard (slot);
        timeOut = board->GetChanTimeout(pin);
	}
    else
    {
		FuncErrorMessage ("DigHsGetTimeout");
    }

	return timeOut;
}


STISTATUS DigHsEnableMarker (UINT slot, UINT pin)
{
	STISTATUS		status = STISTATUS_ERROR;
	STEPREG			bits,
					mask;
	UINT			ioStatus;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin))
	{
		// handle both channels
		if (pin == DIGHS_CHAN_DUAL) 
		{
			// read 1st channel
			status = DigHsEnableMarker (slot, DIGHS_CHAN_1);

			if (status == STISTATUS_OK)
				// read 2nd channel
				status = DigHsEnableMarker (slot, DIGHS_CHAN_2);

			return status;
		}
        pin--;

		mask = DIGHS_MARKER_ENABLE;
		bits = mask;

		ioStatus = DigHsCtrlSet (slot, pin, bits, mask);
		board = DigHsGetTestHeadBoard(slot);
		board->ShadowMarkerState(pin,TRUE);
		status = STISTATUS_OK;
 
	}
    else
    {
        FuncErrorMessage ("DigHsEnableMarker");
    }

	return status;
}

STISTATUS DigHsDisableMarker (UINT slot, UINT pin)

{
	STISTATUS		status = STISTATUS_ERROR;
	STEPREG			bits;
	UINT			ioStatus;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot (slot) &&
		ValidDigHsPin(pin))
	{
		// handle both channels
		if (pin == DIGHS_CHAN_DUAL) 
		{
			// Set 1st channel
			status = DigHsDisableMarker (slot, DIGHS_CHAN_1);

			if (status == STISTATUS_OK)

				// Set 2nd channel
				status = DigHsDisableMarker (slot, DIGHS_CHAN_2);

			return status;
		}

		pin--;
		bits = 0;

		ioStatus = DigHsCtrlSet ( slot, pin, bits, DIGHS_MARKER_ENABLE);
		board = DigHsGetTestHeadBoard(slot);
		board->ShadowMarkerState(pin,FALSE);

		status = STISTATUS_OK;
		
    }
    else
    {
        FuncErrorMessage ("DigHsDisableMarker");
    }

	return status;
}


// Read marker bits on channel(n)
STISTATUS DigHsReadMarker (
						   UINT slot,
						   UINT pin,
						   ULONG startAddress,
						   ULONG numPoints,
						   USHORT *markerData
						  )
{
	STISTATUS		status = STISTATUS_ERROR;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin))
	{
		if (pin < DIGHS_CHAN_DUAL)
		{
			ManageClockQueue(slot,PUSH);
			status = DspHsReadMarker(slot,pin,startAddress,numPoints,markerData);
			ManageClockQueue(slot,POP);
		}
		else
		{
			TraceDriver("DigHsReadMarker():  Dual Channel Not Supported");
		}
	}
	else
	{
		FuncErrorMessage("DigHsReadMarker");
	}

	return status;
}


// Set marker bit(s) to markerValue {0,1} for numPoints starting from startAddress
STISTATUS DigHsClearMarker  (
							 UINT slot,
							 UINT pin,
							 ULONG startAddress,
							 ULONG numPoints
							)
{
	STISTATUS		status = STISTATUS_ERROR; 
	USHORT			*markerArray;
	ULONG			i;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin))
	{
		if (pin == DIGHS_CHAN_DUAL)
		{
			status = DigHsClearMarker(slot,DIGHS_CHAN_1,startAddress,numPoints);
			if (status == STISTATUS_OK)
				status = DigHsClearMarker(slot,DIGHS_CHAN_2,startAddress,numPoints);
			return status;
		}

		markerArray = new USHORT[numPoints];
		if (markerArray != NULL)
		{
			for(i=0;i<numPoints;i++)
				markerArray[i] = 0;

			ManageClockQueue(slot,PUSH);
			status = DspHsLoadMarker(slot,pin,startAddress,numPoints,markerArray);
			delete[] markerArray;
			ManageClockQueue(slot,POP);
		}
		else
			TraceDriver("DigHsSetMarker():  Memory Allocation Error");

	}
	else
	{
		FuncErrorMessage("DigHsSetMarker");
	}
	return status;
}


STISTATUS DigHsRelay(UINT slot, BOOL open, UINT relay)
{
	if (ValidDigHsSlot(slot))
		return DspHsRelay(slot,open,relay);
	else
		FuncErrorMessage("DigHsRelay");

	return STISTATUS_ERROR;
}


STISTATUS DigHsCalForceLowToGnd(UINT slot, BOOL connect)
{
	if (ValidDigHsSlot(slot))
		return DspHsCalForceLowToGnd(slot,connect);
	else
		FuncErrorMessage("DigHsCalForceLowToGnd");

	return STISTATUS_ERROR;
}


void DigHsEnableOverRangeWarning (UINT slot, UINT pin)
{
	StiDigHsBoard* board = (StiDigHsBoard*) DigHsGetTestHeadBoard (slot);

	board->SetOverRangeWarnFlag(pin-1,FALSE);
}
	

void DigHsDisableOverRangeWarning (UINT slot, UINT pin)
{
	StiDigHsBoard* board = (StiDigHsBoard*) DigHsGetTestHeadBoard (slot);

	board->SetOverRangeWarnFlag(pin-1,TRUE);
}


// allow user to manually set Fixed clock (400MHz SAW) divider value
// alters lower 5 bits in divider register (Rev 1 hardware alert)
STISTATUS DigHsSetFixedClkDivider(UINT slot, UINT divisor)
{
	STISTATUS		retVal = STISTATUS_ERROR;
	char			*message;
	STEPREG			regVal;
	StiDigHsBoard	*board;

	if (ValidDigHsSlot(slot))
	{
		if (divisor > 3 && divisor < 33)
		{
			regVal = GetShadowedRegister(slot,DIGHS_PLL_DIV);
			regVal &= (0x1f<<5);
			regVal |= (divisor-1);
			WriteRegister(slot,DIGHS_PLL_DIV,regVal);
			board = DigHsGetTestHeadBoard(slot);
			board->ShadowUsrDdsPllDiv((STEPREG) divisor);
			retVal = STISTATUS_OK;
		}
		else
		{
			message = new char[128];
			sprintf(message,"DigHsSetFixedClkDivider() Divisor Value Invalid:  %u",divisor);
			TraceDriver(message);
			delete [] message;
		}
	}
	else
	{
		FuncErrorMessage("DigHsSetFixedClkDivider");
	}
	return retVal;
}


STISTATUS DigHsLoadWaveform (
							 UINT		slot,
							 UINT		pin,
							 ULONG	startAddress,
							 ULONG	numPoints,
							 float	*waveChan1,
							 float	*waveChan2
							)
{
	STISTATUS		status=STISTATUS_ERROR;
	USHORT			*binaryDataArray;
	ULONG			i;

	if (ValidDigHsSlot(slot) &&
		ValidDigHsPin(pin) &&
		ValidPointCount(numPoints) &&
		ValidDestinations(waveChan1, waveChan2))
	{
		if (pin == DIGHS_CHAN_DUAL)
		{
			status = DigHsLoadWaveform(slot,DIGHS_CHAN_1,startAddress,numPoints,waveChan1,NULL);
			if (status == STISTATUS_OK)
				status = DigHsLoadWaveform(slot,DIGHS_CHAN_2,startAddress,numPoints,waveChan2,NULL);
			return status;
		}
		binaryDataArray = new USHORT[numPoints];
		if (binaryDataArray != NULL)
		{
			for(i=0;i<numPoints;i++)
			{
				binaryDataArray[i] = 0x0FFF & ((short) (waveChan1[i] * 2047.0f));
			}

			ManageClockQueue(slot,PUSH);
			status = DspHsLoadData (slot,pin,startAddress,numPoints,binaryDataArray,TRUE);
			delete[] binaryDataArray;
			ManageClockQueue(slot,POP);
		}
		else
			TraceDriver("DigHsLoadWaveform():  Memory Allocation Error");

	}
	else
	{
		FuncErrorMessage("DigHsLoadWaveform");
	}
	
	return status;
}

//---------------------------------------------------------------------------------------------------------------------
// SetAddress
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHsSetStartAddress (UINT slot, UINT pin, ULONG startAddress )
{ 
  // store information
  DspHsGetTestHeadBoard(slot)->ShadowStartAddress(pin-1, startAddress ); // check this
  return STISTATUS_OK;
}


//---------------------------------------------------------------------------------------------------------------------
// SetPoints
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHsSetPoints (UINT slot, UINT pin, ULONG points)
{ 
  // store information
  DspHsGetTestHeadBoard(slot)->ShadowNumPoints(pin-1, points); // check this
  return STISTATUS_OK;
}

static DSPHS_CLKSEL SelectClock( DSPHS_REF_MUX referenceMux )
{
    DSPHS_CLKSEL clockSelect = DIGHS_CLKSEL_NONE;
                            
    switch ( referenceMux ) // see DspHsHardwareStatus::SetMuxes() to understand this switch
    {
        case DIGHS_REF_MUX_REF_DUT: // selecting DUT clock reference
        clockSelect = DIGHS_CLKSEL_REF_DUT;
        break;
                                    
        case DIGHS_REF_MUX_REF_DDS: // selecting DDS clock reference
        clockSelect = DIGHS_CLKSEL_REF_DDS;
        break;
        
        case DIGHS_REF_MUX_REF_SYNC_1: // selecting SyncBus Line 1, reference
        clockSelect = DIGHS_CLKSEL_REF_SYNC_1;
        break;
                                    
        case DIGHS_REF_MUX_REF_SYNC_2:
        clockSelect = DIGHS_CLKSEL_REF_SYNC_2;
        break;
                                    
        case DIGHS_REF_MUX_REF_SYNC_3:
        clockSelect = DIGHS_CLKSEL_REF_SYNC_3;
        break;
                                    
        case DIGHS_REF_MUX_REF_SYNC_4:
        clockSelect = DIGHS_CLKSEL_REF_SYNC_4;
        break;
                                    
        case DIGHS_REF_MUX_REF_SYNC_5:
        clockSelect = DIGHS_CLKSEL_REF_SYNC_5;
        break;
                                    
        case DIGHS_REF_MUX_REF_SYNC_6:
        clockSelect = DIGHS_CLKSEL_REF_SYNC_6;
        break;
                                    
        case DIGHS_REF_MUX_REF_SYNC_7:
        clockSelect = DIGHS_CLKSEL_REF_SYNC_7;
        break;
                                    
        case DIGHS_REF_MUX_REF_SYNC_8:
        clockSelect = DIGHS_CLKSEL_REF_SYNC_8;
        break;
                                    
        case DIGHS_REF_MUX_REF_NONE:
        clockSelect = DIGHS_CLKSEL_NONE;
        break;
        
        case DIGHS_REF_MUX_REF_MAX:
        clockSelect = DSPHS_CLKSEL_MAX;
        break;
                                    
        default:
        //do nothing
        break;
    }
                            
    return clockSelect;  
}

DSPHS_OFFSET_REF SelectOffsetReference( DSPHS_CONN_TYPE connection )
{          
  DSPHS_OFFSET_REF offsetReference = DSPHS_OFFSET_REF_NONE;
  
  switch ( connection )
  {
    case DSPHS_CONN_DUT_SE_P_A:
    case DSPHS_CONN_DUT_SE_N_A:
    case DSPHS_CONN_DUT_DIFF_A:
      offsetReference = DSPHS_OFFSET_REF_DUT_A; // index into commonReferenceStringsActual[]
    break;
                        
    case DSPHS_CONN_DUT_SE_P_B:
    case DSPHS_CONN_DUT_SE_N_B:
    case DSPHS_CONN_DUT_DIFF_B:
      offsetReference = DSPHS_OFFSET_REF_DUT_B; // index into commonReferenceStringsActual[]
    break;

    case DSPHS_CONN_ABUS_SE_P:
    case DSPHS_CONN_ABUS_SE_N:
    case DSPHS_CONN_ABUS_DIFF:
    case DSPHS_CONN_CF_SE_P:
    case DSPHS_CONN_CF_SE_N:
    case DSPHS_CONN_CF_DIFF:
    case DSPHS_CONN_COAX:
    case DSPHS_CONN_DUT_SE_P_A_ABUS_1:
    case DSPHS_CONN_DUT_SE_N_A_ABUS_3:
    case DSPHS_CONN_DUT_DIFF_A_ABUS_1_3:
    case DSPHS_CONN_DUT_SE_P_B_ABUS_1:
    case DSPHS_CONN_DUT_SE_N_B_ABUS_3:
    case DSPHS_CONN_DUT_DIFF_B_ABUS_1_3:
      offsetReference = DSPHS_OFFSET_REF_GND; // index into commonReferenceStringsActual[]
    break;
                        
    default:
      offsetReference = DSPHS_OFFSET_REF_NONE; // index into commonReferenceStringsActual[]
    break;
  }
  
  return offsetReference;
} 


//---------------------------------------------------------------------------------------------------------------------
// DigHsGotoStoredState
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHsGotoStoredState (UINT slot, UINT pin, DspHsChannelState& storedState)   
{
    static bool setStoredStateReferenceMuxToHardwareState = false;
    static bool setStoredStateDirectMuxToHardwareState = false;
    
    if (!ValidDigHsPin (pin))
        return STISTATUS_ERROR;
        
    if (!ValidDigHsSlot (slot))
        return STISTATUS_ERROR;

    // StiDigHS* pDigHs = (StiDigHS*) GetIDriverPointer(TH_SLOT_DIGHS);   
    StiDspHsBoard* pDspHsBoard = (StiDspHsBoard*)GetTestHeadBoard( slot, TH_SLOT_DIGHS ); // (StiDspHsBoard*)DigHsGetTestHeadBoard( slot ); // pDigHs->GetBoard(slot);
    DspHsHardwareStatus* pDspHsHardwareStatus = pDspHsBoard->GetHs();
    
    DspHsChannelState& hardwareState = pDspHsHardwareStatus->channelStatus[pin-1];
    
    if (setStoredStateReferenceMuxToHardwareState)
    {
        storedState.referenceMux = hardwareState.referenceMux;
        setStoredStateReferenceMuxToHardwareState = false;
    }
          
    if (setStoredStateDirectMuxToHardwareState)
    {
        storedState.directMux = hardwareState.directMux;
        setStoredStateDirectMuxToHardwareState = false;
    }

    if ( storedState.range != hardwareState.range )
    {
        DigHsSetRange( slot, pin, storedState.range );
    }
    
    if ( storedState.filter != hardwareState.filter )
    {
        DigHsSetFilter( slot, pin, storedState.filter );
    }

    if ( storedState.trigger != hardwareState.trigger )
    {
        DigHsSetTrigger( slot, pin, storedState.trigger );
    }

    if ( storedState.connection != hardwareState.connection )
    {
        DigHsConnect( slot, pin, storedState.connection, storedState.range, storedState.filter );
        storedState.reference = SelectOffsetReference( hardwareState.connection );
    }
    
    if ( storedState.reference != hardwareState.reference )
    {    
        DspHsSetOffsetReference( slot, pin, storedState.reference );
    }
    
    if ( storedState.clockFreq != hardwareState.clockFreq )
    {    
        DigHsSetClock( slot, DIGHS_CLKSEL_REF_DDS, storedState.clockFreq );
        storedState.referenceMux = DIGHS_REF_MUX_REF_DDS;
        storedState.directMux = DIGHS_DIRECT_MUX_REF;
/*
        if ( storedState.referenceMux == DIGHS_REF_MUX_REF_DDS && 
             storedState.directMux == DIGHS_DIRECT_MUX_REF && 
             storedState.referenceMux == hardwareState.referenceMux &&             
             storedState.directMux == hardwareState.directMux )
        {
            DigHsSetClock( slot, DIGHS_CLKSEL_REF_DDS, storedState.clockFreq );
        }
        else
        {
            storedState.referenceMux = DIGHS_REF_MUX_REF_DDS;
            storedState.directMux = DIGHS_DIRECT_MUX_REF;
        }
*/
    }

    if ( storedState.directMux != hardwareState.directMux ) // || storedState.clockFreq != hardwareState.clockFreq )
    {    
        DSPHS_CLKSEL clockSelect = DSPHS_CLKSEL_MAX;
        
        switch (storedState.directMux)
        {
        case DIGHS_DIRECT_MUX_EXT_COAX:
        clockSelect = DIGHS_CLKSEL_EXT_SYS;
        break;

        case DIGHS_DIRECT_MUX_EXT_DUT:
        clockSelect = DIGHS_CLKSEL_EXT_DUT;
        break;

        case DIGHS_DIRECT_MUX_FIXED_100M:
        clockSelect = DIGHS_CLKSEL_FIXED_100M;
        break;

        case DIGHS_DIRECT_MUX_FIXED_80M:
        clockSelect = DIGHS_CLKSEL_FIXED_80M;
        break;

        case DIGHS_DIRECT_MUX_FIXED_66M:
        clockSelect = DIGHS_CLKSEL_FIXED_66M;
        break;

        case DIGHS_DIRECT_MUX_REF:
        clockSelect =  SelectClock( storedState.referenceMux );
        break;

        case DIGHS_DIRECT_MUX_REF_NONE:
            if ( storedState.referenceMux == DIGHS_REF_MUX_REF_NONE)
            {
                clockSelect = DIGHS_CLKSEL_NONE;
            }
         break;

        case DIGHS_DIRECT_MUX_REF_MAX:
        //do nothing
        break;
        
        default:
        //do nothing
        break;

        }
        
        if ( clockSelect != DSPHS_CLKSEL_MAX )
        {
            DigHsSelectClock ( slot, clockSelect );
            storedState.referenceMux = hardwareState.referenceMux;
            setStoredStateReferenceMuxToHardwareState = true; // so it's done for the second channel too
        }
    }

    if ( storedState.referenceMux != hardwareState.referenceMux ) // || storedState.clockFreq != hardwareState.clockFreq )
    {    
        DSPHS_CLKSEL clockSelect = DSPHS_CLKSEL_MAX;
        clockSelect = SelectClock( storedState.referenceMux );
        
        if ( clockSelect != DSPHS_CLKSEL_MAX )
        {
            DigHsSelectClock ( slot, clockSelect );
            storedState.directMux = hardwareState.directMux;  
            setStoredStateDirectMuxToHardwareState = true;   // so it's done for the second channel too       
        }
    }
    
    if ( storedState.markerEnabled != hardwareState.markerEnabled )
    {
        if ( storedState.markerEnabled )
            DigHsEnableMarker( slot, pin );
        else
            DigHsDisableMarker( slot, pin );            
    }
    
    if ( storedState.startAddress != hardwareState.startAddress )
    {
        DigHsSetStartAddress( slot, pin, storedState.startAddress );
    }

    if ( storedState.numPoints != hardwareState.numPoints )
    {
        DigHsSetPoints( slot, pin, storedState.numPoints );
    }

    if ( storedState.timeOut != hardwareState.timeOut )
    {
        DigHsSetTimeout( slot, pin, storedState.timeOut );
    }
    
    return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// SetTestState
//---------------------------------------------------------------------------------------------------------------------
static void SetTestState (UINT slot, UINT pin, DspHsChannelState* testState)
{
    StiDigHsBoard* board = DigHsGetTestHeadBoard(slot);
    if (board)
        board->SetTestState (pin, testState);
}

//---------------------------------------------------------------------------------------------------------------------
// DigHsTestAndUpdateState
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHsTestAndUpdateState (UINT slot, UINT pin, DspHsChannelState& testState)
{
  if ((!ValidDigHsSlot (slot)) || (!ValidDigHsPin (pin)))
  {
     //TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
     return STISTATUS_ERROR;
  }
  
  SuppressRegisterIO (TRUE);
  SetTestState (slot, pin, &testState);
    
  SetTestState (slot, pin, NULL);
  SuppressRegisterIO (FALSE);
  
  return STISTATUS_OK;
}





