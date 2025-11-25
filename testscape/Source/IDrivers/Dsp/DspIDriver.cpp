/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "DspIDriver.h"

#include "TraceMessage.h"

static char nameDsp[] = "Dsp";

// Func prototypes for file-global functions.
// SPR 120219:  Moved here from DspIDriver.h, since these functions are not
// used anywhere else.
static void DspDutRelayControl (	UINT   slot,
									STEPREG	relayBits,
									STEPREG	relayMask);

static void DspSyncBusBaseControl (UINT slot, 
								   SYNCBUS_LINE line, 
								   int valSet);

static void DspSyncBusChanControl (UINT slot, 
								   UINT pin, 
								   SYNCBUS_LINE line, 
								   int valSet);


static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_DSP);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_DSP, STITRACE_STATUS_ERROR );
#endif
}

StiDspBoard* DspGetTestHeadBoard (UINT slot)
{
    StiDspBoard* testHeadBoard = NULL;
        testHeadBoard = (StiDspBoard*) GetTestHeadBoard (slot, TH_SLOT_DIG);
    if (testHeadBoard == NULL)
        testHeadBoard = (StiDspBoard*) GetTestHeadBoard (slot, TH_SLOT_AWG);
    return testHeadBoard;
}
	
static void FuncErrorMessage (const char *funcName)
{
	char message[512];
    sprintf (message, LoadIDriverString (IDS_DSPDRIVER_TRACE6), funcName);
    TraceDriver (message);
}

static void FuncParamErrorMessage (const char *funcName, const char *errMsg)
{
	char message[512];
    sprintf (message, LoadIDriverString (IDS_DSPDRIVER_TRACE7), funcName, errMsg);
    TraceDriver (message);
}

static void ShadowClockFreq (UINT slot, DSP_DDSTYPE	dds, double	freq)
{
    StiDspBoard* testHeadBoard = DspGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowClockFreq (dds, freq);
}

static void ShadowPClockMode (UINT slot, DSP_PCLOCKMODE mode)
{
    StiDspBoard* testHeadBoard = DspGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowPClockMode (mode);
}

static void ShadowSelectedClock (UINT slot, UINT pin, DSP_CLOCKSELECT clock)
{
    StiDspBoard* testHeadBoard = DspGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSelectedClock (pin, clock);
}

void ShadowMarker (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, DSP_MARKERTYPE markerType)
{
    StiDspBoard* testHeadBoard = DspGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMarker (pin, startAddress, numPoints, markerType);
}


static void ConfigPLL (unsigned short slot)
{
    unsigned int mp;
    unsigned int pp;
    unsigned int r;
    unsigned int f;
    unsigned int k;
    unsigned int m;
    unsigned int n;
//    unsigned short DSP_PLL_CNFG;
//    unsigned short dsp_pll_cnfg_data;


    mp = 0;
    pp = 0;
    r  = 1;
    f  = 1;
    k  = 0;
    m  = 0;
    n  = 20;  // 0x0014
//    DSP_PLL_CNFG = 0x000D;

    // Initialize DSP_PLL_CNFG register to 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);

    // Brute force method
    
    // Configuration Stream
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // MP bit 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // PP bit 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // R bit 4
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // R bit 3
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // R bit 2
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // R bit 1
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0001);  // R bit 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0003);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // F bit 5
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // F bit 4
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // F bit 3
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // F bit 2
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // F bit 1
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0001);  // F bit 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0003);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0001);  // Control Bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0003);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // Clear Register
    WriteRegister( slot, DSP_PLL_CNFG, 0x0004);  // Pulse latch enable bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // Clear Register

    // Frequency Control Stream
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // K bit 5
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // K bit 4
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // K bit 3
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // K bit 2
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // K bit 1
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // K bit 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // M bit 4
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // M bit 3
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // M bit 2
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // M bit 1
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // M bit 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // N bit 7
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // N bit 6
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // N bit 5
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0001);  // N bit 4
    WriteRegister( slot, DSP_PLL_CNFG, 0x0003);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // N bit 3
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0001);  // N bit 2
    WriteRegister( slot, DSP_PLL_CNFG, 0x0003);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // N bit 1
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // N bit 0
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // Control Bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0002);  // Pulse clock bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // Clear Register
    WriteRegister( slot, DSP_PLL_CNFG, 0x0004);  // Pulse latch enable bit
    WriteRegister( slot, DSP_PLL_CNFG, 0x0000);  // Clear Register

	// wait for PLL to lock 
	// SPR 444:  increase wait to 3000 microseconds
	WaituSec (3000);
}


int ValidDspSlot (int slot)
{
    int slotAddress = (short) (slot & 0x0000001F);
    if (slotAddress < 0 || slotAddress > OEM_TOTAL_SLOTS)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE3), slotAddress, nameDsp);
        TraceDriver (message);
        slot = INVALIDSLOT;
    }
    else if (! DspGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slotAddress, nameDsp);
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}


UINT ValidDspPin (UINT pin)
{
    if (pin == 0 || pin > DSP_PINS)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DSPDRIVER_TRACE5), pin, nameDsp);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}

//
// DspBoardInit
//
// slot		slot to use
//
// Init DSP base board
//
STISTATUS DspBoardInit (UINT slot)
{
	int			chan, 
				chanInc,
				samples;
	STISTATUS	status = STISTATUS_OK;
	STEPREG		regVal;

	slot = ValidDspSlot( slot );

	if ( slot == INVALIDSLOT )
		return STISTATUS_ERROR;

	//WriteRegister (slot, (DSP_CLK_SEL_A ),	DSP_CLOCK_SCB);
	//WriteRegister (slot, (DSP_CLK_SEL_B ),	DSP_CLOCK_SCB);

// open all base board relays
	WriteRegister (slot, DSP_DUT_RLY,		DSP_DUT_RLY_INIT );
	WriteRegister (slot, DSP_ABUS_RLY,		DSP_ABUS_RLY_INIT);
	WriteRegister (slot, DSP_CBUS_RLY,		DSP_CBUS_RLY_INIT);

	DspSetClock  (slot,1, DSP_CLOCK_A,4e6);
	DspSetClock  (slot,2, DSP_CLOCK_B,4e6);
	DspSetPClock (slot,1, 4e6, DSP_PCLOCK_OFF);

	// issue the hardware reset first
	WriteRegister (slot, DSP_CONTROL, DSP_RESET);

	// configure PLL (routine waits 3000 microseconds before exiting)
	ConfigPLL (slot);

	// check PLL lock
	// give PLL device up to 3000 additional microseconds to accomplish this task
	if (!IsHWEmulating())
	{
		samples=0;
		while (samples < 300)
		{
			WaituSec(10);
			ReadRegister (slot, DSP_PLL_CNFG, &regVal);
			if (regVal & DSP_PLL_LOCK_DETECT)
				break;
			samples++;
		}
		if (samples >= 300 && !(regVal & DSP_PLL_LOCK_DETECT))
		{
			return STISTATUS_ERROR;
		}
	}

	WriteRegister (slot, DSP_BD_IRQ_EN,		DSP_IRQ_EN_INIT);
	WriteRegister (slot, DSP_SYN_DIR,		DSP_SYN_DIR_INIT);


	WriteRegister (slot, DSP_CONTROL,		DSP_RLY_ENABLE);

	WriteRegister (slot, DSP_WFMC_CNFG,		DSP_WFMC_CNFG_INIT);


// to accomodate rider board relay driver strobe timing
	WriteRegister (slot, DSP_WFMC_WAIT,		DSP_WFMC_WAIT_INIT);	

	for (chan=0; chan < DSP_NUM_CHANNELS; chan++) {
		chanInc = chan*DSP_CHANNEL_REG_INC;
		WriteRegister (slot, (DSP_DMA_CTRL_A   + chanInc),	0);
		WriteRegister (slot, (DSP_DMA_ADDR_L_A + chanInc),	0);
		WriteRegister (slot, (DSP_DMA_ADDR_H_A + chanInc),	0);
		WriteRegister (slot, (DSP_DMA_DATA_L_A + chanInc),	0);
		WriteRegister (slot, (DSP_DMA_DATA_H_A + chanInc),	0);
		WriteRegister (slot, (DSP_SYN_CTRL_A   + chanInc),	0);

	}
	WriteRegister (slot, (DSP_CLK_SEL_A ),	DSP_CLOCK_A);
	WriteRegister (slot, (DSP_CLK_SEL_B ),	DSP_CLOCK_B);
	

	return status;
}

//
// DspDutConnect
//
// Close selected DUT relays
//
STISTATUS DspDutConnect (	UINT   slot,
                            UINT   pin,
			     			DSP_CONNECTIONTYPE	connect)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspDutConnect";
	bool valid = true;

    slot = ValidDspSlot (slot);

	if (pin == DSP_DUAL_CHAN)
	{

		status = DspDutConnect (slot, DSP_CHAN1, connect);

		if (status != STISTATUS_OK)
			return status;

		status = DspDutConnect (slot, DSP_CHAN2, connect);

		return status;
	}

    pin  = ValidDspPin  (pin);

	STEPREG bits = 0, mask, regVal;

	switch (connect) {
		case DSP_SINGLE_ENDED_POS:
			bits = DSP_DUT_CONNECT_CHA_P;
			break;
		case DSP_SINGLE_ENDED_NEG:
			bits = DSP_DUT_CONNECT_CHA_M;
			break;
		case DSP_DIFFERENTIAL:
			bits = DSP_DUT_CONNECT_CHA_P | DSP_DUT_CONNECT_CHA_M;
			break;
		default:
			valid = false;
			break;
	}

	if (!valid) {
		const char *errMsg = "Connection Type";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	};

    if (pin != INVALIDPIN && slot != INVALIDSLOT)
    {
		ULONG ioStatus;
		mask = DSP_DUT_CONNECT_CHA_P | DSP_DUT_CONNECT_CHA_M;
		

		mask = mask << (pin<<1);
		bits = bits << (pin<<1);

		//ioStatus = ReadRegister (slot, DSP_DUT_RLY, &regVal);
		regVal = GetShadowedRegister(slot,DSP_DUT_RLY);
		regVal = regVal | mask;		// open all channel relays
		regVal = regVal ^ bits;
		ioStatus = WriteRegister (slot, DSP_DUT_RLY, regVal);
    }
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }
	return status;
}


STISTATUS DspAbusConnect (	UINT   slot,
                            UINT   pin,
			     			DSP_CONNECTIONTYPE	connect)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspAbusConnect";
	bool valid = true;

    slot = ValidDspSlot (slot);

	if (pin == DSP_DUAL_CHAN) {

		status = DspAbusConnect (slot, DSP_CHAN1, connect);

		if (status != STISTATUS_OK)
			return status;

		status = DspAbusConnect (slot, DSP_CHAN2, connect);

		return status;
	}

    pin  = ValidDspPin  (pin);
	
	STEPREG bits = 0, mask, regVal;

	switch (connect) {
		case DSP_ABUS_SINGLE_ENDED_POS:
			bits = DSP_ABUS_CONNECT_CHA_P;
			break;
		case DSP_ABUS_SINGLE_ENDED_NEG:
			bits = DSP_ABUS_CONNECT_CHA_M;
			break;
		case DSP_ABUS_DIFFERENTIAL:
			bits = DSP_ABUS_CONNECT_CHA_P | DSP_ABUS_CONNECT_CHA_M;
			break;
		default:
			valid = false;
			break;
	}

	if (!valid) {
		const char *errMsg = "Connection Type";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	};

    if (pin != INVALIDPIN && slot != INVALIDSLOT)
    {
		ULONG ioStatus;
		mask = DSP_ABUS_CONNECT_CHA_P | DSP_ABUS_CONNECT_CHA_M;
		
		mask = mask << (pin<<1);
		bits = bits << (pin<<1);

		//ioStatus = ReadRegister (slot, DSP_ABUS_RLY, &regVal);
		regVal = GetShadowedRegister(slot,DSP_ABUS_RLY);
		regVal = regVal | mask;		// open all channel relays
		regVal = regVal ^ bits;
		ioStatus = WriteRegister (slot, DSP_ABUS_RLY, regVal);
    }
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }
	return status;
}


void ShadowDisconnection( UINT slot, UINT pin )
{
    StiDspBoard *testHeadBoard = DspGetTestHeadBoard( slot );
    if ( testHeadBoard )
        testHeadBoard->ShadowConnection( pin, AWG_DISCONNECTED );
}


STISTATUS DspDisconnect (	UINT   slot,
							UINT   pin )
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspDisconnect";

    if (ValidDspSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

	if (pin == DSP_DUAL_CHAN) {

		status = DspDisconnect (slot, DSP_CHAN1);

		if (status != STISTATUS_OK)
			return status;

		status = DspDisconnect (slot, DSP_CHAN2);

		return status;
	}

    pin  = ValidDspPin  (pin);

    if (pin != INVALIDPIN )
    {
		ULONG ioStatus;
		STEPREG bits, mask;
// DUT relays
		mask = (DSP_DUT_CONNECT_CHA_P | DSP_DUT_CONNECT_CHA_M);
		mask = mask << (pin<<1);

		//ioStatus = ReadRegister (slot, DSP_DUT_RLY, &bits);
		bits = GetShadowedRegister(slot,DSP_DUT_RLY);
		bits = bits | mask;
		ioStatus = WriteRegister (slot, DSP_DUT_RLY, bits);
// Abus relays
		mask = (DSP_ABUS_CONNECT_CHA_P | DSP_ABUS_CONNECT_CHA_M);
		mask = mask << (pin<<1);

		//ioStatus = ReadRegister (slot, DSP_ABUS_RLY, &bits);
		bits = GetShadowedRegister(slot,DSP_ABUS_RLY);
		bits = bits | mask;
		ioStatus = WriteRegister (slot, DSP_ABUS_RLY, bits);
// CBus relays
		if (pin == 0)
		{
			mask = DSP_CAL_FORCE_HI_CONNECT_CHA_P | DSP_CAL_FORCE_HI_CONNECT_CHA_M |
				DSP_CAL_FORCE_LO_CONNECT_CHA_M | DSP_CAL_FORCE_LO_CONNECT_GND;
		}
		else if (pin == 1)
		{
			mask = DSP_CAL_FORCE_HI_CONNECT_CHB_P | DSP_CAL_FORCE_HI_CONNECT_CHB_M |
				DSP_CAL_FORCE_LO_CONNECT_CHB_M | DSP_CAL_FORCE_LO_CONNECT_GND;
		}
		//ioStatus = ReadRegister (slot, DSP_CBUS_RLY, &bits);
		bits = GetShadowedRegister(slot,DSP_CBUS_RLY);
		bits = bits | mask;
		ioStatus = WriteRegister (slot, DSP_CBUS_RLY, bits);
		
		ShadowDisconnection( slot, pin );
	}
	else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}



STISTATUS DspCalBusConnect (	UINT   slot,
                            UINT   pin,
			     			DSP_CALBUSCONNECTION	connect)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspCalBusConnect";
	bool valid = true;

    if (ValidDspSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

	if (pin == DSP_DUAL_CHAN) {

		status = DspCalBusConnect (slot, DSP_CHAN1, connect);

		if (status != STISTATUS_OK)
			return status;

		status = DspCalBusConnect (slot, DSP_CHAN2, connect);

		return status;
	}

    pin  = ValidDspPin  (pin);

	STEPREG bits, mask, regVal;
	int shift;
	switch (connect)
		{
		case DSP_CBUS_FORCE_HICONNECT_P:
			bits = DSP_CAL_FORCE_HI_CONNECT_CHA_P;
			shift = pin *2;
			break;
		case DSP_CBUS_FORCE_HICONNECT_M:
			bits = DSP_CAL_FORCE_HI_CONNECT_CHA_M;
			shift = pin *2;
			break;
		case DSP_CBUS_FORCE_HICONNECT_DIFF:
			bits = DSP_CAL_FORCE_HI_CONNECT_CHA_P | DSP_CAL_FORCE_HI_CONNECT_CHA_M;
			shift = pin *2;
			break;
		case DSP_CBUS_FORCE_LOCONNECT_M:
			bits = DSP_CAL_FORCE_LO_CONNECT_CHA_M;
			shift = pin;
			break;
		case DSP_CBUS_FORCE_LOCONNECT_GROUND:
			bits = DSP_CAL_FORCE_LO_CONNECT_GND;
			shift = 0;
			break;
		default:
			valid = false;
			break;
		case DSP_CBUS_DISCONNECT:
			bits = 0;
			shift = 0;
			break;
	}

    if (valid && pin != INVALIDPIN )
    {
		ULONG ioStatus;

		
		if (pin == 0)
		{
			mask = DSP_CAL_FORCE_HI_CONNECT_CHA_P | DSP_CAL_FORCE_HI_CONNECT_CHA_M |
				DSP_CAL_FORCE_LO_CONNECT_CHA_M | DSP_CAL_FORCE_LO_CONNECT_GND;
		}
		else if (pin == 1)
		{
			mask = DSP_CAL_FORCE_HI_CONNECT_CHB_P | DSP_CAL_FORCE_HI_CONNECT_CHB_M |
				DSP_CAL_FORCE_LO_CONNECT_CHB_M | DSP_CAL_FORCE_LO_CONNECT_GND;
		}
				
		bits = bits << shift;

		//ioStatus = ReadRegister (slot, DSP_CBUS_RLY, &regVal);
		regVal = GetShadowedRegister(slot,DSP_CBUS_RLY);
//???		regVal = regVal | mask;		// open all channel relays
		regVal = regVal ^ bits;		// close requested relays
		ioStatus = WriteRegister (slot, DSP_CBUS_RLY, regVal);
    }
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }
	return status;
}


STISTATUS  DspSetPClock (	UINT			slot,
							UINT			pin,
							double			freq,
							DSP_PCLOCKMODE	mode)
{
	STISTATUS status = STISTATUS_OK;

	DSP_DDSTYPE			dds = DSP_DDS_P;
	STEPREG	relayBits, relayMask;
	const char *funcName = "DspSetPClock";
	bool valid = true;


// set the dds	
	status = DspSetDDS (slot, dds, freq);
// 
	if (status != STISTATUS_OK)
		return status;

	switch (mode) {
	case DSP_PCLOCK_SINE:
		relayBits = DSP_PCLK_SINE_WAVE;
		break;

	case DSP_PCLOCK_SQUARE:
		relayBits = DSP_PCLK_SQUA_WAVE;
		break;
	case DSP_PCLOCK_OFF:
		relayBits = 0;
		break;
	default:
		valid = false;
		break;
	};

	if (!valid) {
		const char *errMsg = "PClock mode";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	};

	relayMask = DSP_PCLK_SINE_WAVE | DSP_PCLK_SQUA_WAVE;
	DspDutRelayControl (slot, relayBits, relayMask);
    ShadowPClockMode (slot, mode);
	return status;
}

//
// 


STISTATUS DspSetClock  (  UINT   slot,
			              UINT   pin,
						  DSP_CLOCKSELECT clock,
						  double freq)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspSetPClock";
	bool valid = true;

    if (ValidDspSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;
    if(freq > 25.0e6)
    {
        const char *errMsg = "Sample Rate - Valid Sample Rate Must be <= 25MHz";
        FuncParamErrorMessage (funcName, errMsg);
        return STISTATUS_ERROR;
    }
//    pin  = ValidDspPin  (pin);
// ignore pin 

	DSP_DDSTYPE			dds;

	if (clock == DSP_CLOCK_A)
		dds = DSP_DDS_A;
	else if (clock == DSP_CLOCK_B)
		dds = DSP_DDS_B;
	else 
		valid = false;

	if (!valid) {
		const char *errMsg = "Clock Selection";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	};

	status = DspSetDDS (slot, dds, freq);

	return status;

}

STISTATUS DspSetDDS  (  UINT				slot,
						DSP_DDSTYPE			dds,
						double				freq)
{
	STISTATUS status = STISTATUS_OK;
    unsigned short	ddsUpdateReg, ddsDataReg;
    double          ddsStep, ddsN;
    unsigned int   ddsNI, w0, w1, w2, w3, w4;
	const char *funcName = "DspSetDDS";

	if (freq < 0.0)
	{
		const char *errMsg = "DDS frequency error";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}

    slot = ValidDspSlot (slot);

    if (slot != INVALIDSLOT)
    {
		switch (dds)
		{
		case DSP_DDS_A:
			ddsUpdateReg = DSP_DDS_A_FUD;  
			ddsDataReg   = DSP_DDS_A_SND;
			break;
		case DSP_DDS_B:	
			ddsUpdateReg = DSP_DDS_B_FUD;  
			ddsDataReg   = DSP_DDS_B_SND;
			break;
		case DSP_DDS_P:
			ddsUpdateReg = DSP_DDS_P_FUD;  
			ddsDataReg   = DSP_DDS_P_SND;
			break;
		default:
			return STISTATUS_ERROR;
		}
		
		ddsStep = 65536.0*65536.0/100e6; /* 2^32/100MHz */
	///ddsStep = ddsStep/100e6;
		ddsN = freq * ddsStep;
		ddsNI = (unsigned int) ddsN;
	    w0 = 0x0000;
		w4 = ddsNI & 0x000000ff;
		w3 = (ddsNI & 0x0000ff00) >> 8;
		w2 = (ddsNI & 0x00ff0000) >> 16;
		w1 = (ddsNI & 0xff000000) >> 24;
		WriteRegister (slot, ddsUpdateReg, DSP_DDS_FUD_ENABLE);
	
		WriteRegister (slot, ddsDataReg,  (unsigned short)w0 );
		WriteRegister (slot, ddsDataReg,  (unsigned short)w1 );
		WriteRegister (slot, ddsDataReg,  (unsigned short)w2 );
		WriteRegister (slot, ddsDataReg,  (unsigned short)w3 );
		WriteRegister (slot, ddsDataReg,  (unsigned short)w4 );

		WriteRegister (slot, ddsUpdateReg, DSP_DDS_FUD_ENABLE);
        ShadowClockFreq (slot, dds, freq);
	}
	else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }


	return status;
}




STISTATUS DspSelectClock (  UINT   slot,
							UINT   pin,
							DSP_CLOCKSELECT clock)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspSelectClock";

    if( ValidDspSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;


    if (pin == DSP_DUAL_CHAN) {

		status = DspSelectClock (slot, DSP_CHAN1, clock);

		if (status != STISTATUS_OK)
			return status;

		status = DspSelectClock (slot, DSP_CHAN2, clock);

		return status;
	}

    pin  = ValidDspPin  (pin);

	if (pin != INVALIDPIN )
    {
		ULONG	ioStatus;
		UINT	chanInc;

		chanInc = DSP_CHANNEL_REG_INC * pin;

        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), clock);
        ShadowSelectedClock (slot, pin, clock);
    }
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }
	return status;
}


//
//	DspLoadData
//
//	Write raw data to the DSP channel waveform memory
//

STISTATUS DspLoadData (  UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 USHORT	*waveArray,
								 ULONG	inc)
{
	STISTATUS status = STISTATUS_OK;
	STEPREG	regValue;
	ULONG	chanInc;
	ULONG	ioStatus;
	STEPREG	saveClk;
	const char *funcName = "DspLoadData";

    if(( ValidDspSlot (slot) == INVALIDSLOT) || (waveArray == NULL))
		return STISTATUS_ERROR;

// check number of points
	if ((numPoints == 0) || (numPoints > DSP_MEM_SIZE))
	{	
		const char *errMsg = "Number of Points";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}
   	// handle both channels

	if (pin == DSP_DUAL_CHAN) {
		// read 1st channle
		status = DspLoadData (slot, DSP_CHAN1, startAddress, numPoints, waveArray, inc);

		if (status != STISTATUS_OK)
			return status;
		// read 2nd channle
		status = DspLoadData (slot, DSP_CHAN2, startAddress, numPoints, &waveArray[numPoints], inc);
		return status;
	}

    pin  = ValidDspPin  (pin);
	if (pin != INVALIDPIN )
    {
// prepare to write only the low word
		chanInc = DSP_CHANNEL_REG_INC * pin;
//	make sure that the sample clock is set to SCB_CLK (save the current clock)

        //ioStatus = ReadRegister (slot, (chanInc + DSP_CLK_SEL_A), &saveClk);
		saveClk = GetShadowedRegister(slot,(chanInc + DSP_CLK_SEL_A));
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), DSP_SEL_SCB_CLK);
		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_LO;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);
// set-up data address
		regValue = (STEPREG)(startAddress & 0xffff);
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
		regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);

// clear holding register with hi data: marker bits

		ioStatus = WriteRegister ( slot, (chanInc + DSP_DMA_DATA_H_A), 0);

		ioStatus = WriteBlock (slot, (chanInc + DSP_DMA_DATA_L_A), numPoints, waveArray, inc);
//??        ShadowData(slot, pin, startAddress, numPoints, waveArray);

		// disable CPU access to the channel memory
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), DSP_DMA_CTRL_INIT);
// restore the original clock
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), saveClk);

    }
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	WaituSec ( 20 );

    return status;

}

BOOL DspGoodForBurst (UINT slot)
{
    BOOL burst = FALSE;
    if (GetBusType() == STEPBUS_2)
    {
        burst = TRUE;
        StiTestHeadBoard* testHeadBoard = GetTestHeadBoard(slot);
        if (testHeadBoard)
            if (testHeadBoard->GetInterfaceFPGARev() < 0x03)
                burst = FALSE;
        STEPREG wfcFpgaRev;
        ReadRegister (slot, 0x100 /*DSP_DIG_VER_A */ , &wfcFpgaRev);

        if (wfcFpgaRev < 0x02)
            burst = FALSE;
    }
    return burst;
}

static void DspReadBurst (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray)
{   
    // Uses SB2 burst transfer
    // program address
    UINT chanInc = DSP_CHANNEL_REG_INC * pin;
    WriteRegister(slot, chanInc + DSP_DMA_ADDR_L_A, (STEPREG)(startAddress & 0x0000FFFF));
    WriteRegister(slot, chanInc + DSP_DMA_ADDR_H_A, (STEPREG)(startAddress >> 16) & 0x00000007);
    STEPREG regValue = (STEPREG) ((numPoints - 1) >> 16);
    WriteRegister(slot, DSP_BD_BCNT_H, regValue);
    regValue = (STEPREG) ((numPoints - 1) & 0xffff);
    WriteRegister(slot, DSP_BD_BCNT_L, regValue);
    ReadBurst (slot, chanInc + DSP_DMA_DATA_L_A, numPoints, waveArray);
}

static void DspReadBurstLoop (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray)
{
    ULONG point = startAddress;
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = waveArray;
    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int) MAX_BURST_SAMPLES);
        pointsLeft -= blockSize;
        DspReadBurst (slot, pin, point, blockSize, block);
        point += MAX_BURST_SAMPLES;
        block += blockSize;
    }
}

//	DspReadData
//
//	Read Data from the DSP channel memory
//

static STISTATUS DspReadBlock (UINT slot, UINT pin,
							   ULONG	startAddress,
							   ULONG	numPoints,
                               USHORT	*waveArray)
{
	STISTATUS status = STISTATUS_OK;
	STEPREG	regValue;
	ULONG	chanInc;
	ULONG	ioStatus;
	STEPREG	saveClk;
	const char *funcName = "DspReadData";

    if((ValidDspSlot (slot) == INVALIDSLOT) || (waveArray == NULL))
		return STISTATUS_ERROR;

// check number of points
	if ((numPoints == 0) || (numPoints > DSP_MEM_SIZE))
	{	
		const char *errMsg = "Number of Points";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}
	// handle both channels

	if (pin == DSP_DUAL_CHAN)
	{
		// read 1st channle
		status = DspReadData (slot, DSP_CHAN1, startAddress, numPoints, waveArray);

		if (status == STISTATUS_ERROR) //timeout
			return status;
		// read 2nd channle
		status = DspReadData (slot, DSP_CHAN2, startAddress, numPoints, &waveArray[numPoints]);
		return status;
	}

    pin  = ValidDspPin  (pin);
    if (pin != INVALIDPIN )
    {
// prepare to read only the low word
		chanInc = DSP_CHANNEL_REG_INC * pin;
		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_LO;
//	make sure that the sample clock is set to SCB_CLK (save the current clock)

        //ioStatus = ReadRegister (slot, (chanInc + DSP_CLK_SEL_A), &saveClk);
		saveClk = GetShadowedRegister(slot,(chanInc + DSP_CLK_SEL_A));
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), DSP_SEL_SCB_CLK);

        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);
// set-up data address
		regValue = (STEPREG)(startAddress & 0xffff);
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
		regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);
// read data (need a pre-read)
        ClearPipeLine(slot, (chanInc + DSP_DMA_DATA_L_A));
        if (DspGoodForBurst(slot))
            DspReadBurstLoop(slot, pin, startAddress, numPoints, waveArray);
        else
		    ioStatus = ReadBlock (slot, (chanInc + DSP_DMA_DATA_L_A), numPoints, waveArray);

// disable CPU access to the channel memory
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), DSP_DMA_CTRL_INIT);
// restore the original clock
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), saveClk);
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }
    return status;

}

STISTATUS DspReadData (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray
						)
{
	STISTATUS	status = STISTATUS_ERROR;
    status = DspReadBlock (slot, pin, startAddress, numPoints, waveArray);
    return status;
}
									 
//
// Set-up the marker bits in the specified area of the dsp channel memory
//
STISTATUS DspSetMarker (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
								 DSP_MARKERTYPE markerType,
								 USHORT			markerData)
{
	STISTATUS status = STISTATUS_OK;
	STEPREG	regValue;
	ULONG	chanInc;
	ULONG	ioStatus;
	ULONG	i;
	STEPREG	saveClk;
	const char *funcName = "DspSetMarker";
	bool valid = true;

    if( ValidDspSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

// check number of points
	if ((numPoints == 0) || (numPoints > DSP_MEM_SIZE))
	{	
		const char *errMsg = "Number of Points";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}

	// handle both channels
	if (pin == DSP_DUAL_CHAN) {
		// set 1st channel
		status = DspSetMarker (slot, DSP_CHAN1, startAddress, numPoints, markerType, markerData);

		if (status != STISTATUS_OK)
			return status;
		// set 2nd channel
		status = DspSetMarker (slot, DSP_CHAN2, startAddress, numPoints, markerType, markerData);
		return status;
	}

    pin  = ValidDspPin  (pin);
	USHORT markerBits, bits, mask;
	switch (markerType) {
	case DSP_MARKER_1:
		bits = markerData & 0x1;
		mask = 1;
		break;
	case DSP_MARKER_2:
		bits = (markerData & 0x1) << 1;
		mask = 2;
		break;
	case DSP_MARKER_BOTH:
		markerBits = markerData & 0x3;
		break;
	default:
		valid  = false;
		break;
	}


    if (valid && pin != INVALIDPIN )
    {
	// allocate temp storage to read the raw waveform data

		USHORT *waveData;
		waveData = (unsigned short*)malloc (numPoints * sizeof(unsigned short));
		if (!waveData)
			return STISTATUS_ERROR;

		// allocate temp storage to read the raw marker data

		USHORT *markerData;
		markerData = (unsigned short*)malloc (numPoints * sizeof(unsigned short));
		if (!markerData)
			return STISTATUS_ERROR;

		chanInc = DSP_CHANNEL_REG_INC * pin;
//	make sure that the sample clock is set to SCB_CLK (save the current clock)

        //ioStatus = ReadRegister (slot, (chanInc + DSP_CLK_SEL_A), &saveClk);
		saveClk = GetShadowedRegister(slot,(chanInc + DSP_CLK_SEL_A));
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), DSP_SEL_SCB_CLK);

		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_HI;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);


		// set-up data address for read
		regValue = (STEPREG)(startAddress & 0xffff);
		ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
		regValue = (STEPREG)(startAddress >> 16) & 0xffff;
		ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);
// save waveform data		
		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_LO;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);

// read data (need a pre-read)
        ClearPipeLine(slot, (chanInc + DSP_DMA_DATA_L_A));
		ioStatus = ReadBlock (slot, (chanInc + DSP_DMA_DATA_L_A), 
								numPoints, waveData);

		if ((markerType == DSP_MARKER_1) || (markerType == DSP_MARKER_2))
		{
// set-up data address for read
			regValue = (STEPREG)(startAddress & 0xffff);
			ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
			regValue = (STEPREG)(startAddress >> 16) & 0xffff;
			ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);
			
			regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_HI;
	        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);

// read data (need a pre-read)
            ClearPipeLine(slot, (chanInc + DSP_DMA_DATA_H_A));
			ioStatus = ReadBlock (slot, (chanInc + DSP_DMA_DATA_H_A), 
								numPoints, markerData);

			for  (i = 0; i < numPoints; i++)
			{
				markerData[i] = (markerData[i] & (~mask)) | bits;
			}
		}
		else		// both markers
		{
			for  (i = 0; i < numPoints; i++) 
			{
				markerData[i] = markerBits;

			}
		}

		// set-up data address for write
		regValue = (STEPREG)(startAddress & 0xffff);
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
		regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);

		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_LO;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);

		for  (i = 0; i < numPoints; i++) 
		{
	       ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_DATA_H_A), markerData[i]);
	       ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_DATA_L_A), waveData[i]);

		}

		free (waveData);
		free (markerData);

// disable CPU access to the channel memory
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), DSP_DMA_CTRL_INIT);
// restore the original clock
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), saveClk);
        ShadowMarker(slot, pin, startAddress, numPoints, markerType);
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }
    return status;
}

//
//	DspLoadMarker
//
//	Read marker data from the specified area of the channel memory
//
STISTATUS DspLoadMarker (	UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
								 DSP_MARKERTYPE markerType,
                                 USHORT	*markerBit1,
                                 USHORT	*markerBit2)
{
	STISTATUS status = STISTATUS_OK;
	STEPREG	regValue;
	ULONG	chanInc;
	ULONG	ioStatus;
	STEPREG	saveClk;
	const char *funcName = "DspLoadMarker";
	bool valid = true;

    if( ValidDspSlot (slot) == INVALIDSLOT)
			return STISTATUS_ERROR;

// check number of points
	if ((numPoints == 0) || (numPoints > DSP_MEM_SIZE))
	{	
		const char *errMsg = "Number of Points";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}
	// handle both channels
	if (pin == DSP_DUAL_CHAN) {
		// load 1st channel
		status = DspLoadMarker (slot, DSP_CHAN1, startAddress, numPoints, 
									markerType, markerBit1, markerBit2);

		if (status != STISTATUS_OK)
			return status;
		// load 2nd channel
		status = DspLoadMarker (slot, DSP_CHAN2, startAddress, numPoints, 
									markerType, markerBit1, markerBit2);

		return status;
	}

	if ((markerType == DSP_MARKER_BOTH) && (markerBit2 == NULL)) 
	{
		valid = false;
	}

    pin  = ValidDspPin  (pin);

    if ( valid && (markerBit1 != NULL)  && pin != INVALIDPIN && slot != INVALIDSLOT)
    {
		USHORT mask;

	// allocate temp storage to read the raw waveform data

		USHORT *waveData;
		waveData = (unsigned short*)malloc (numPoints * sizeof(unsigned short));
		if (!waveData)
			return STISTATUS_ERROR;

		// allocate temp storage to read the raw marker data

		USHORT *markerData;
		markerData = (unsigned short*)malloc (numPoints * sizeof(unsigned short));
		if (!markerData)
			return STISTATUS_ERROR;


// prepare to write only the hi word
		chanInc = DSP_CHANNEL_REG_INC * pin;
//	make sure that the sample clock is set to SCB_CLK (save the current clock)

        //ioStatus = ReadRegister (slot, (chanInc + DSP_CLK_SEL_A), &saveClk);
		saveClk = GetShadowedRegister(slot,(chanInc + DSP_CLK_SEL_A));
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), DSP_SEL_SCB_CLK);

		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_LO;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);
// save waveform data		
		regValue = (STEPREG)(startAddress & 0xffff);
		ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
		regValue = (STEPREG)(startAddress >> 16) & 0xffff;
	    ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);

		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_LO;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);

// read data (need a pre-read)
        ClearPipeLine(slot, (chanInc + DSP_DMA_DATA_L_A));
		ioStatus = ReadBlock (slot, (chanInc + DSP_DMA_DATA_L_A), 
								numPoints, waveData);

// set-up data address for read
		if ((markerType == DSP_MARKER_1) | (markerType == DSP_MARKER_2))
		{
			regValue = (STEPREG)(startAddress & 0xffff);
			ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
			regValue = (STEPREG)(startAddress >> 16) & 0xffff;
		    ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);

			regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_HI;
	        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);

// read marker data (need a pre-read)

            ClearPipeLine(slot, (chanInc + DSP_DMA_DATA_H_A));
			ioStatus = ReadBlock (slot, (chanInc + DSP_DMA_DATA_H_A), 
							numPoints, markerData);
		}
// process marker bits
		UINT i;
		for  (i = 0; i < numPoints; i++)
		{
			switch (markerType)
			{
			case DSP_MARKER_1:
				markerData[i] = (markerData[i] & ~0x1) | (markerBit1[i] & 1);
				mask = 1;
				break;
			case DSP_MARKER_2:
				markerData[i] = (markerData[i] & ~0x2) | ((markerBit1[i] & 1)<<1);
				break;
			case DSP_MARKER_BOTH:
				markerData[i] = (markerBit1[i] & 0x1) | ((markerBit2[i] & 0x1) <<1);
				break;
			default:
				break;
			}
		}
		// set-up data address for write
		regValue = (STEPREG)(startAddress & 0xffff);
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_L_A), regValue);
		regValue = (STEPREG)(startAddress >> 16) & 0xffff;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_ADDR_H_A), regValue);

		regValue = DSP_DMA_CPU_ENABLE | DSP_DMA_AUTOINC_LO;
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), regValue);


		for  (i = 0; i < numPoints; i++) 
		{
	       ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_DATA_H_A), markerData[i]);
	       ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_DATA_L_A), waveData[i]);

		}

		free (waveData);
		free (markerData);

// disable CPU access to the channel memory
        ioStatus = WriteRegister (slot, (chanInc + DSP_DMA_CTRL_A), DSP_DMA_CTRL_INIT);
// restore the original clock
        ioStatus = WriteRegister (slot, (chanInc + DSP_CLK_SEL_A), saveClk);

    }
    else
    {
       	FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	WaituSec ( 20 );

    return status;

}


STISTATUS DspSyncBusMasterEnable (  UINT   slot,
									UINT   pin,
									SYNCBUS_LINE line)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspSyncBusMasterEnable";

    if( ValidDspSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

	// handle both channels

	if (pin == DSP_DUAL_CHAN) {
		// read 1st channle
		status = DspSyncBusMasterEnable (slot, DSP_CHAN1, line);

		if (status != STISTATUS_OK)
			return status;
		// read 2nd channle
		status = DspSyncBusMasterEnable (slot, DSP_CHAN2, line);

		return status;
	}

    pin  = ValidDspPin  (pin);

    if (pin != INVALIDPIN && slot != INVALIDSLOT)
    {
		int valSet = 1;					// to enable SyncBus
// set-up the backplane control first
		DspSyncBusBaseControl (slot, line, valSet);

// set-up the channel control second

		DspSyncBusChanControl (slot, pin, line, valSet);

    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}





STISTATUS DspSyncBusMasterDisable (  UINT   slot,
									 UINT   pin,
									 SYNCBUS_LINE line)

{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DspSyncBusMasterDisable";

    if( ValidDspSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

	// handle both channels

	if (pin == DSP_DUAL_CHAN) {
		// read 1st channle
		status = DspSyncBusMasterDisable (slot, DSP_CHAN1, line);

		if (status != STISTATUS_OK)
			return status;
		// read 2nd channle
		status = DspSyncBusMasterDisable (slot, DSP_CHAN2, line);

		return status;
	}

    pin  = ValidDspPin  (pin);

    if (pin != INVALIDPIN && slot != INVALIDSLOT)
    {
		int valSet = 0;					// to disable SyncBus
// set-up the channel control first 

		DspSyncBusChanControl (slot, pin, line, valSet);

// set-up the backplane control second

		DspSyncBusBaseControl (slot, line, valSet);


    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}

									 
static void DspSyncBusChanControl (UINT slot, 
								   UINT pin,	// 0-based pin
								   SYNCBUS_LINE line, 
								   int valSet)
{
	STEPREG	regValue;
	ULONG	ioStatus;
	UINT	chanInc;

	chanInc = DSP_CHANNEL_REG_INC * pin;


	STEPREG mask = 1      << (line - SYNCBUS_LINE_1);

	// read the current state of the SyncBus Control reg  reg first

	//ioStatus = ReadRegister (slot, DSP_SYN_CTRL_A + chanInc, &regValue);
	regValue = GetShadowedRegister(slot,(DSP_SYN_CTRL_A + chanInc));

	if (valSet)
	{
		regValue = regValue |  mask;			//  set to enable  
	}
	else
	{
		regValue = regValue & (~mask);		    //  clear to disable
	}
	ioStatus = WriteRegister (slot, DSP_SYN_CTRL_A + chanInc, regValue);

}

// set-up the backplane control second

static void DspSyncBusBaseControl (UINT slot, 
								   SYNCBUS_LINE line, 
								   int valSet)
{
	STEPREG	regValue;
	ULONG	ioStatus;

	STEPREG mask = 1      << (line - SYNCBUS_LINE_1);

	// read the current state of the SyncBus Control reg  reg first

	//ioStatus = ReadRegister (slot, DSP_SYN_DIR, &regValue);
	regValue = GetShadowedRegister(slot,DSP_SYN_DIR);

	if (valSet)
	{
		regValue = regValue |  mask;			//  set to enable  
	}
	else
	{
		regValue = regValue & (~mask);		    //  clear to disable
	}
	ioStatus = WriteRegister (slot, DSP_SYN_DIR, regValue);

}

//	
//
//	relayBits			relay(s) to close
//	relayMask			relays to open and close

static void DspDutRelayControl (UINT   slot,
                            STEPREG	relayBits,
                            STEPREG	relayMask)
{
	STEPREG	regValue;
	ULONG	ioStatus;

	// read the current state of the relay reg first

	//ioStatus = ReadRegister (slot, DSP_DUT_RLY, &regValue);
	regValue = GetShadowedRegister(slot,DSP_DUT_RLY);

	regValue = regValue | relayMask;			// open all in the mask 
	regValue = regValue ^ relayBits;			// and close

	ioStatus = WriteRegister (slot, DSP_DUT_RLY, regValue);

}

