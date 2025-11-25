/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

/*
 * Notes:
 *
 * DIG_VERSION_1 Hardware Description.
 * Two new ranges (2V and 0.5V)
 * One new filter, 2.5MHz lowpass, all filters are now passive.
 * One additional relay control register.
 * All relay control registers are ACTIVE LOW.
 * Rider Card status register readback indicates DIG/AWG hardware type.
 *
 */

// Date     Revision Label    Engineers Name    Description of Change
// ======   ================  =================  =====================================================================
// 050608   R12.3.0            McFarland          Added rev -02 Digitizer, SPR# 100775, 100777, 100778.

#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "DigIDriver.h"
#include <string.h> 
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include "CComplex.h"
#include <sys/timeb.h>
#include "../Sba/SbaIDriver.h"
#include "TraceMessage.h"

//
// Constants, Macro Defines
//

#define DSP_DIG_DEFAULT_TIMEOUT		3
#define NUM_CONNECTS				5
#define NUM_RANGES					3
#define NUM_FILTERS					4
#define NUM_REGISTERS				2


// RLY and RLY2 register bits

const STEPREG RANGE_BITS[NUM_CONNECTS][NUM_RANGES][NUM_REGISTERS] = 
{
	{ {0,0}, {0,DIG_RLY2_POS_12DB_BYPASS},{0,DIG_RLY2_POS_X4_GAIN | DIG_RLY2_POS_12DB_BYPASS}}, // SE+ (4V, 1V, 250mV)
	{ {0,0}, {0,DIG_RLY2_NEG_12DB_BYPASS},{0,DIG_RLY2_NEG_X4_GAIN | DIG_RLY2_NEG_12DB_BYPASS}}, // SE- (4V, 1V, 250mV)
	{ {0,0}, {0,DIG_RLY2_POS_12DB_BYPASS | DIG_RLY2_NEG_12DB_BYPASS},{0,DIG_RLY2_POS_X4_GAIN | DIG_RLY2_NEG_X4_GAIN | DIG_RLY2_POS_12DB_BYPASS | DIG_RLY2_NEG_12DB_BYPASS}}, // DIFF
	{ {0,0}, {0,0}, {0,0} }, // COAX J1 1V range only
	{ {0,0}, {0,0}, {0,0} } // COAX J2 1V range only
};


const STEPREG RANGE_MASK[NUM_REGISTERS] = 
{
	DIG_RLY1_X4_GAIN_COAX, (DIG_RLY2_POS_12DB_BYPASS | DIG_RLY2_NEG_12DB_BYPASS | DIG_RLY2_POS_X4_GAIN | DIG_RLY2_NEG_X4_GAIN)
};

const STEPREG RLY1_REG_MASK = 0x03ff;
const STEPREG RLY2_REG_MASK = 0x01ff;

// exclusively RLY1 register bits
const STEPREG FILTER_BITS[NUM_FILTERS] = 
{
	DIG_RLY1_BYPASS_FILTER,DIG_RLY1_7MHZ_FILTER,DIG_RLY1_2_5MHZ_FILTER
};

const STEPREG FILTER_MASK = (DIG_RLY1_7MHZ_FILTER | DIG_RLY1_2_5MHZ_FILTER | DIG_RLY1_BYPASS_FILTER);

// Single ended connections require their opposite pole to be fully selected in order 
//  to provide a 50 Ohm termination to ground.  OP-AMP offset current is in order of 50 uAmps.
const STEPREG CONN_BITS[NUM_CONNECTS][NUM_REGISTERS] = 
{
	 // SE+ (DUT or ABUS)
	{0,DIG_RLY2_POS_X1 | DIG_RLY2_NEG_X1 | DIG_RLY2_DIFF_TO_FILTER | DIG_RLY2_NEG_50OHM | DIG_RLY2_NEG_12DB_BYPASS},
	 // SE- (DUT or ABUS)
	{0,DIG_RLY2_POS_X1 | DIG_RLY2_NEG_X1 | DIG_RLY2_DIFF_TO_FILTER | DIG_RLY2_POS_50OHM | DIG_RLY2_POS_12DB_BYPASS},
	// DIFF (DUT or ABUS)
	{0,DIG_RLY2_POS_X1 | DIG_RLY2_NEG_X1 | DIG_RLY2_DIFF_TO_FILTER}, 
	{DIG_RLY1_J1_COAX | DIG_RLY1_COAX_TO_FILTER,0},  // COAX J1
	{DIG_RLY1_J2_COAX | DIG_RLY1_COAX_TO_FILTER,0}  // COAX J2
};

const STEPREG CONN_MASK[NUM_REGISTERS] = 
{
	(DIG_RLY1_COAX_TO_FILTER | DIG_RLY1_J1_COAX | DIG_RLY1_J2_COAX),
	(DIG_RLY2_POS_X1 | DIG_RLY2_NEG_X1 | DIG_RLY2_POS_50OHM | DIG_RLY2_NEG_50OHM | DIG_RLY2_DIFF_TO_FILTER)
};

const STEPREG CONN_MAP[DIG_DISCONNECTED] = 
{
	0,1,2,3,4,0,1,2
};

const STEPREG IMPED_BITS[NUM_CONNECTS] = 
{
	DIG_RLY2_POS_50OHM, DIG_RLY2_NEG_50OHM, (DIG_RLY2_POS_50OHM | DIG_RLY2_NEG_50OHM), 0, 0
};

// 12-bit, 14-bit                        -00 board       -01 board       -02 board     SPR# 100775, 100777, 100778
const float DIG_1_LSB[DIG_VARIANTS] = {(2.0f/4096.0f),(2.0f/16384.0f),(2.0f/16384.0f)};
const static char nameDig[] = "Dig";

//
// Support and Exported Functions
//
static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_DIG);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_DIG, STITRACE_STATUS_ERROR );
#endif
}

DSP_CONNECTIONTYPE operator%(DSP_CONNECTIONTYPE c, DSP_CONNECTIONTYPE mod)
{
	DSP_CONNECTIONTYPE result;
	result = DSP_CONNECTIONTYPE(static_cast<int>(c) % mod);
	return result;
}

float DigVer0BinToFloat (USHORT word)
{
	float	volt;
	volt = 1.0f - ((float)(word&0x0FFF) / 2048.0f);
	return volt;
}

float DigVer1BinToFloat (USHORT word)
{
	float	volt;
	short	temp = ((short)word>>2);
	volt = ((float)(temp)/8192.0f);				
	return volt;
}

float (*Convert[DIG_VARIANTS])(USHORT w) = {DigVer0BinToFloat, DigVer1BinToFloat, DigVer1BinToFloat};  // McFarland SPR# 100775, 100777, 100778.

StiDigBoard* DigGetTestHeadBoard (UINT slot)
{
    return (StiDigBoard*) GetTestHeadBoard (slot, TH_SLOT_DIG);
}
	
UINT DigGetHardwareVersion(UINT slot)
{
	StiDigBoard		*board;
	UINT			retVal = 0;
	
	board = NULL;
	board = DigGetTestHeadBoard(slot);
	if (board != NULL)
	{
		retVal = board->GetVersionShadow();
		if (retVal >= (UINT) DIG_VERSION_LAST)
			retVal = 0;
	}
	return retVal;
}

// function to set relay bits active high or active low
// bitField assumes active high values
static USHORT DigRelayBits (USHORT bitField, UINT version)
{
	if (version == (UINT)DIG_VERSION_0)
		return bitField;

	return ~bitField;
}

static void FuncErrorMessage (const char *funcName)
{
	char message[512];
    sprintf ( message, LoadIDriverString (IDS_DSPDRIVER_TRACE6), funcName);
    TraceDriver (message);
}

static void FuncParamErrorMessage (const char *funcName, const char *errMsg)
{
	char message[512];
    sprintf ( message, LoadIDriverString (IDS_DSPDRIVER_TRACE7), funcName, errMsg);
    TraceDriver (message);
}

static StiDigCalibration* GetCalibration (UINT slot)
{
    StiDigCalibration* calibration = NULL;
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

static void ShadowRange (UINT slot, UINT pin, DIG_RANGETYPE range)
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    DSP_RANGETYPE dRange;
    dRange.d = range;
    if (testHeadBoard)
        testHeadBoard->ShadowRange (pin, dRange);
}

static void ShadowConnection (UINT slot, UINT pin, DIG_CONNECTIONTYPE connection)
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowConnection (pin, connection);
}

static void ShadowFilter (UINT slot, UINT pin, DIG_FILTERTYPE filter)
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    DSP_FILTERTYPE dFilter;
    dFilter.d = filter;
    if (testHeadBoard)
        testHeadBoard->ShadowFilter (pin, dFilter);
}

static void ShadowCoupler (UINT slot, UINT pin, DIG_COUPLERTYPE coupler)
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowCoupler (pin, coupler);
}

static void ShadowImped (UINT slot, UINT pin, DIG_IMPEDTYPE imped)
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowImped (pin, imped);
}


static void ShadowStart (UINT   slot,
                    UINT   pin,
					ULONG	startAddress,
					ULONG	numPoints,
					DIG_TRIGGERSRC	trigger,
					BOOL chanBUseChanAStart)
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    DSP_TRIGGERSRC dTrigger;
    dTrigger.d = trigger;
    if (testHeadBoard)
        testHeadBoard->ShadowStart (pin, startAddress, numPoints, dTrigger, 0, chanBUseChanAStart);
}

static void ShadowTrigger ( UINT slot, UINT pin, DIG_TRIGGERSRC trigger )
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
    DSP_TRIGGERSRC dTrigger;
    dTrigger.d = trigger;
    if (testHeadBoard)
        testHeadBoard->ShadowTrigger ( pin, dTrigger );
}


int ValidDigSlot (int slot)
{
    int slotAddress = (short) (slot & 0x0000001F);
    if (slotAddress < 0 || slotAddress > OEM_TOTAL_SLOTS)
    {
        char message[512];
        sprintf ( message, LoadIDriverString (IDS_DRIVER_TRACE3), slotAddress, nameDig);
        TraceDriver (message);
        slot = INVALIDSLOT;
    }
    else if (! DigGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf ( message, LoadIDriverString (IDS_DRIVER_TRACE21), slotAddress, nameDig);
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

UINT ValidDigPin (UINT pin)
{
    if (pin == 0 || pin > DIG_PINS)		//  for both channels
    {
        char message[512];
        sprintf ( message, LoadIDriverString (IDS_DSPDRIVER_TRACE5), pin, nameDig);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}


//
// Update Digitizer control register

static void DigCtrlSet (UINT   slot,
                        UINT   pin,		// 0-based channle
                        USHORT	bits,
                        USHORT	mask)
{
	STEPREG	regValue;
	ULONG	ioStatus;
	ULONG	chanInc = DSP_DIG_CHANNEL_REG_INC * pin; 

	// read the current state of the relay reg first

//	ioStatus = ReadRegister (slot, (chanInc + DSP_DIG_CTRL_A), &regValue);
	regValue = GetShadowedRegister(slot, DSP_DIG_CTRL_A + chanInc) & 0xFFFE; //ZERO CPU TRIGGER PULSE BIT
	

	regValue = regValue & (~mask);
	regValue = regValue | bits;

	ioStatus = WriteRegister (slot, (chanInc + DSP_DIG_CTRL_A), regValue);

}




//**************************************************************************
//
// FUNCTION:    DigBoardInit
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Initialize DIG Board
//				Open All output ??? relays
//				reset all clocks
//              
//
//**************************************************************************

void ShadowDisconnection( UINT slot, UINT pin );
void ShadowMarker (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, DSP_MARKERTYPE markerType);


STISTATUS DigBoardInit (UINT slot,BOOL initMemory)
{
		StiDigBoard		*board;
		UINT			boardVersion=0,
						boardRevision=0;
const	char			*funcName = "DigBoardInit";

	if ( ValidDigSlot(slot) == INVALIDSLOT )
		return STISTATUS_ERROR;

	STISTATUS status = DspBoardInit( slot );

	// Get version and revision from EEPROM, set in shadow
	board = DigGetTestHeadBoard (slot);
	if (board == NULL)
	{
		FuncErrorMessage (funcName);
		return STISTATUS_ERROR;
	}
	sscanf(board->GetEEProm().GetBoardVersion(),"%02u",&boardVersion);
	board->ShadowVersion(boardVersion);
	sscanf(board->GetEEProm().GetBoardRevision(),"%02u",&boardRevision);
	board->ShadowRevision(boardRevision);

	if ( status != STISTATUS_OK )
		return status;

	// Init all DIG rider card registers (except STATUS) to ZERO
	unsigned int chan;

	for ( chan = 0;  chan < DIG_NUM_CHANNELS;  chan++ ) {

		unsigned int chanIncr = chan*DSP_DIG_CHANNEL_REG_INC;

		// initialize registers to quiecent state, version dependent SLM
		WriteRegister (slot, DSP_DIG_CTRL_A      + chanIncr, 0);
		ShadowMarker( slot, chan, 0, 0, DIG_MARKER_NONE );

		WriteRegister (slot, DSP_DIG_ADDR_L_A	+ chanIncr, 0);
		WriteRegister (slot, DSP_DIG_ADDR_H_A	+ chanIncr, 0);
		WriteRegister (slot, DSP_DIG_LEN_L_A	+ chanIncr, 0);
		WriteRegister (slot, DSP_DIG_LEN_H_A	+ chanIncr, 0);
		ShadowStart( slot, chan, 0, 0, DIG_TRIGGER_CPU, FALSE );
		ShadowRange( slot, chan, DIG_RANGE_4V );
		ShadowFilter( slot, chan, DIG_NO_FILTER );

		WriteRegister (slot, DSP_DIG_RLY_CTRL_A	+ chanIncr, DigRelayBits(0,boardVersion));
		ShadowDisconnection(slot, chan);

		if (boardVersion > (UINT) DIG_VERSION_0)
		{
			WriteRegister(slot,DSP_DIG_RLY2_CTRL_A + chanIncr, DigRelayBits(0,boardVersion));
			WriteRegister (slot, DSP_DIG_CTRL_A      + chanIncr, 0x1800);
		}

		// Set the default timeout
		DigSetTimeout (slot, (chan+1), DSP_DIG_DEFAULT_TIMEOUT);
		DigSetMeasureType (slot, (chan+1), DIG_TIME);
		DigSetMeasureBin (slot, (chan+1), 0);
		
        DigSetRunningState( slot, chan+1, FALSE );	
    }


	if ( initMemory ) {
		// clear memory
		// mid-scale is version dependent
		unsigned short initVal = 0x07ff;
		// 14 bit ADC is 2s complement
		if (boardVersion > DIG_VERSION_0)
			initVal = 0;

		ULONG inc = 0;
		ULONG startAddr = 0;
		ULONG count = DSP_MEM_SIZE;
		for (chan = 0; chan < DIG_NUM_CHANNELS; chan++)
			DspLoadData (slot, (chan+1),startAddr, count,  &initVal, inc);
	}
    return status;
}


static DIG_FILTERTYPE ValidVer0Filter(DIG_FILTERTYPE thisFilter)
{
	if (thisFilter == DIG_FILTER_2_5MHZ)
	{
		return DIG_FILTER_7MHZ;
	}
	return thisFilter;
}

static DIG_RANGETYPE ValidVer0Range(DIG_RANGETYPE thisRange)
{
	if (thisRange == DIG_RANGE_250MV)
	{
		return DIG_RANGE_1V;
	}
	return thisRange;
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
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
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIG;
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "DIG%d, %s", pinNumber, syncSlaveMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == 0)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

//**************************************************************************
//
// FUNCTION:    DigStart
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Start digitizer
//              
//
//**************************************************************************


STISTATUS DigStart (UINT   slot,
                    UINT   pin,
					ULONG	startAddress,
					ULONG	numPoints,
					DIG_TRIGGERSRC	trigger,
					BOOL chanBUseChanAStart)

{
	STISTATUS status = STISTATUS_OK;
	STEPREG	regValue, bits, mask;
	ULONG	chanInc;
	ULONG	ioStatus;
	const char *funcName = "DigStart";

	if (ValidDigSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

	if (pin == DIG_DUAL_CHAN) {
	//	DIG_TRIGGERSRC	trigger_2;

		// for all trigger values set-up the B channel first for Sync with A Channel
	//	if (trigger != DIG_TRIGGER_SW)
	//		trigger_2 = DIG_TRIGGER_EXT;
	//	else
	///		trigger_2 = trigger;

		status = DigStart (slot, DIG_CHAN2, startAddress, numPoints, DIG_TRIGGER_SW, true);
		ShadowTrigger( slot, (DIG_CHAN2-1), trigger );

		if (status != STISTATUS_OK)
			return status;

			// start both channels 
		status = DigStart (slot, DIG_CHAN1, startAddress, numPoints, trigger, false);

		return status;
	}

    pin  = ValidDigPin  (pin);
    if (pin != INVALIDPIN )
    {

		chanInc = DSP_DIG_CHANNEL_REG_INC * pin;
		// Clear Bits that generate running status flag
		bits = 0;
		mask =  DSP_DIG_CPU_TRIGGER | DSP_DIG_SYNCBUS_TRIGGER_ENABLE | DSP_DIG_EXT_SYNC_ENABLE;

		DigCtrlSet ( slot, pin, bits, mask);

// set address 
		regValue = (STEPREG)(startAddress & 0xffff);
		ioStatus = WriteRegister ( slot, (DSP_DIG_ADDR_L_A + chanInc), regValue );
		regValue = (STEPREG)((startAddress>>16) & 0xffff);
		ioStatus = WriteRegister ( slot, (DSP_DIG_ADDR_H_A + chanInc), regValue );
// set length
		regValue = (STEPREG)((numPoints-1) & 0xffff);
		ioStatus = WriteRegister ( slot, (DSP_DIG_LEN_L_A + chanInc), regValue );
		regValue = (STEPREG)(((numPoints-1)>>16) & 0xffff);
		ioStatus = WriteRegister ( slot, (DSP_DIG_LEN_H_A + chanInc), regValue );
// set-up the trigger
		switch (trigger) {
		case DIG_TRIGGER_SW:
			// don't set any trigger bits
			bits = 0;
			break;
		case DIG_TRIGGER_CPU:
			bits = DSP_DIG_CPU_TRIGGER;
			break;
	//	case DIG_TRIGGER_EXT:
	//		bits = DSP_DIG_EXT_SYNC_ENABLE;
	//		break;
		case DIG_TRIGGER_SYNC_1:
		case DIG_TRIGGER_SYNC_2:
		case DIG_TRIGGER_SYNC_3:
		case DIG_TRIGGER_SYNC_4:
		case DIG_TRIGGER_SYNC_5:
		case DIG_TRIGGER_SYNC_6:
		case DIG_TRIGGER_SYNC_7:
		case DIG_TRIGGER_SYNC_8:
			bits = ((trigger - DIG_TRIGGER_SYNC_1) << DSP_DIG_SYNCBUS_TRIGGER_SHIFT)
						| DSP_DIG_SYNCBUS_TRIGGER_ENABLE;
			break;
		}
		if (chanBUseChanAStart)
		{
			bits = bits | DSP_DIG_EXT_SYNC_ENABLE;
		}

// clear OVERRANGE just in case
		bits = bits | DSP_DIG_CLEAR_FLAGS;
		bits = bits | DSP_DIG_IMMED_TRIGGER_MODE;
		mask = DSP_DIG_SYNCBUS_TRIGGER_MASK | DSP_DIG_CPU_TRIGGER 
				| DSP_DIG_IMMED_TRIGGER_MODE | DSP_DIG_STOP_TRIGGER_MODE
				| DSP_DIG_SYNCBUS_TRIGGER_ENABLE | DSP_DIG_EXT_SYNC_ENABLE
				| DSP_DIG_CLEAR_FLAGS;

		DigCtrlSet ( slot, pin, bits, mask);
        ShadowStart (slot, pin, startAddress, numPoints, trigger, chanBUseChanAStart);
        if (trigger >= DIG_TRIGGER_SYNC_1 && trigger <= DIG_TRIGGER_SYNC_8)
            SyncBusConnection (slot, pin, 2, (SYNCBUS_LINE) (trigger - DIG_TRIGGER_SYNC_1));
        else
            SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);

		if ( DIG_TRIGGER_CPU == trigger )
		{
			DigSetRunningState( slot, pin+1, TRUE );
		}
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}

//**************************************************************************
//
// FUNCTION:    DigWait
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Wait for the specified digitizer to stop
//              
//
//**************************************************************************

STISTATUS DigWait ( UINT   slot,
                    UINT   pin,
					float	timeOut)

{
	STISTATUS		status = STISTATUS_OK;
	STEPREG			regValue;
	ULONG			chanInc;
	ULONG			ioStatus;
	const char		*funcName = "DigWait";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (pin == DIG_DUAL_CHAN) {

		status = DigWait (slot, DIG_CHAN1, timeOut);

		if (status != STISTATUS_OK)
			return status;

		status = DigWait (slot, DIG_CHAN2, timeOut);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	chanInc = DSP_DIG_CHANNEL_REG_INC * pin;
	struct    timeb timebuffer;
	signed int timeS,timeM;
        double timeF1,timeF2,timeE;

        // get time for timeout
	ftime( &timebuffer );
	timeS = timebuffer.time;
	timeM = timebuffer.millitm;
	timeF1 = double(timeS) + double(timeM)/1e3;
        timeE = 0;
        int digDone = 0;

        while (!digDone && (timeE < timeOut)) // sampling
        {
            ioStatus = ReadRegister ( slot, (DSP_DIG_STATUS_A + chanInc), &regValue );
            if (regValue & DSP_DIG_RUNNING) 
            {
		ftime( &timebuffer );
		timeS = timebuffer.time;
		timeM = timebuffer.millitm;
		timeF2 = double(timeS) +  double(timeM)/1e3;
		timeE = timeF2- timeF1;
            }
            else 
            {
                digDone = 1;
                WaituSec(2);		// SPR 99618
            }
        }
        // Error: digitizer timeout
        if (!digDone) 
        {
            char message[512];
            sprintf ( message, LoadIDriverString (IDS_DIGDRIVER_TRACE6), slot, (pin+1));
            TraceDriver (message);
            status = STISTATUS_ERROR;
        }
        // check overrange (status reg already available)
        if (regValue & DSP_DIG_ADC_OVERRANGE) 
        {
            // clear overrange condition
            ioStatus = ReadRegister ( slot, (DSP_DIG_CTRL_A + chanInc), &regValue );
            regValue = regValue | DSP_DIG_CLEAR_FLAGS;
            ioStatus = WriteRegister ( slot, (DSP_DIG_CTRL_A + chanInc), regValue );

            // set the error code, but we still want data
            status = STISTATUS_WARNING;	
        }
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

    return status;
}

//**************************************************************************
//
// FUNCTION:    DigSetTimeout
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		
//              
//
//**************************************************************************

STISTATUS DigSetTimeout ( UINT   slot,
                    UINT   pin,
					float	timeout)

{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigSetTimeout";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (pin == DIG_DUAL_CHAN) {

		status = DigSetTimeout (slot, DIG_CHAN1, timeout);

		if (status != STISTATUS_OK)
			return status;

		status = DigSetTimeout (slot, DIG_CHAN2, timeout);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
	    if (testHeadBoard)
	       testHeadBoard->SetChanTimeout(pin, timeout);

	}
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}


//**************************************************************************
//
// FUNCTION:    DigGetTimeout
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	
//                        
//
// PURPOSE:	
//              
//
//**************************************************************************

float DigGetTimeout ( UINT   slot,
                       UINT   pin)

{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigGetTimeout";
	float timeout;

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (pin == DIG_DUAL_CHAN) {

		timeout = DigGetTimeout (slot, DIG_CHAN1);
		return timeout;

	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
	    if (testHeadBoard)
	       timeout = testHeadBoard->GetChanTimeout(pin);
		return timeout;

	}
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}

STISTATUS DigSetMeasureType ( UINT   slot, UINT   pin, DIG_MEASURE_TYPE	measureType)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigSetMeasureType";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (pin == DIG_DUAL_CHAN) {

		status = DigSetMeasureType (slot, DIG_CHAN1, measureType);

		if (status != STISTATUS_OK)
			return status;

		status = DigSetMeasureType (slot, DIG_CHAN2, measureType);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
	    if (testHeadBoard)
	       testHeadBoard->SetChanMeasureType(pin, measureType);

	}
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}


DIG_MEASURE_TYPE DigGetMeasureType ( UINT   slot,UINT   pin)

{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigGetMeasureType";
	DIG_MEASURE_TYPE measureType;

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return DIG_TIME;
	}

	if (pin == DIG_DUAL_CHAN) {

		measureType = DigGetMeasureType (slot, DIG_CHAN1);
		return measureType;

	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
	    if (testHeadBoard)
	       measureType = testHeadBoard->GetChanMeasureType(pin);
		return measureType;

	}
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return DIG_TIME;
}

STISTATUS DigSetMeasureBin ( UINT   slot, UINT   pin, UINT bin)
{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigSetMeasureBin";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (pin == DIG_DUAL_CHAN) {

		status = DigSetMeasureBin (slot, DIG_CHAN1, bin);

		if (status != STISTATUS_OK)
			return status;

		status = DigSetMeasureBin (slot, DIG_CHAN2, bin);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
	    if (testHeadBoard)
	       testHeadBoard->SetChanMeasureBin(pin, bin);

	}
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}


UINT DigGetMeasureBin ( UINT   slot,UINT   pin)

{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigGetMeasureBin";
	UINT bin;

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (pin == DIG_DUAL_CHAN) {

		bin = DigGetMeasureBin (slot, DIG_CHAN1);
		return bin;

	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	    StiDigBoard* testHeadBoard = DigGetTestHeadBoard (slot);
	    if (testHeadBoard)
	       bin = testHeadBoard->GetChanMeasureBin(pin);
		return bin;

	}
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}



STISTATUS DigStop (  UINT   slot,
                      UINT   pin)

{
	STISTATUS status = STISTATUS_OK;
	STEPREG	bits, mask;
	ULONG	chanInc;
	const char *funcName = "DigStop";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (pin == DIG_DUAL_CHAN) {

		status = DigStop (slot, DIG_CHAN1);

		if (status != STISTATUS_OK)
			return status;

		status = DigStop (slot, DIG_CHAN2);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
		chanInc = DSP_DIG_CHANNEL_REG_INC * pin;

		bits = DSP_DIG_IMMED_TRIGGER_MODE | DSP_DIG_STOP_TRIGGER_MODE | DSP_DIG_CPU_TRIGGER;
		mask = bits;

		DigCtrlSet ( slot, pin, bits, mask);
        SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);
        DigSetRunningState( slot, pin+1, FALSE );
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}


// DigTrigger is always a DIG_TRIGGER_CPU!
STISTATUS DigTrigger (  UINT   slot,UINT   pin)

{
	
	STISTATUS status = STISTATUS_OK;
	STEPREG	bits, mask;
	ULONG	chanInc;
	const char *funcName = "DigTrigger";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// handle both channels

	if (pin == DIG_DUAL_CHAN) {
		// Channel B Will start with chan A setup in DigStart(DIG_DUAL_CHAN)
	
		// start by setting trigger bit on the Channel A
		status = DigTrigger (slot, DIG_CHAN1);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
		chanInc = DSP_DIG_CHANNEL_REG_INC * pin;

// set-up the trigger
		bits = DSP_DIG_CPU_TRIGGER;

		mask = DSP_DIG_SYNCBUS_TRIGGER_MASK | DSP_DIG_CPU_TRIGGER 
				| DSP_DIG_SYNCBUS_TRIGGER_ENABLE | DSP_DIG_EXT_SYNC_ENABLE;

		DigCtrlSet ( slot, pin, bits, mask);
	    DigSetRunningState( slot, pin+1 , TRUE );
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}

static char* connectMode[3] = 
{
    "Single Pos",
    "Single Neg",
    "Differential"
};

static void AnalogBusConnection (UINT slot, UINT pin, DIG_CONNECTIONTYPE mode)
{
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIG;

    if (mode >= DIG_ABUS_SINGLE_ENDED_POS && mode <= DIG_ABUS_DIFFERENTIAL && pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "DIG%d, %s", pinNumber, connectMode[mode - DIG_ABUS_SINGLE_ENDED_POS]);
    else
        connection.pinName[0] = '\0';

    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_2, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_4, connection);
    if (mode == DIG_ABUS_SINGLE_ENDED_POS || mode == DIG_ABUS_DIFFERENTIAL)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_2, connection);
    if (mode == DIG_ABUS_SINGLE_ENDED_NEG || mode == DIG_ABUS_DIFFERENTIAL)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_4, connection);
}

static STISTATUS DigConnectVer0 (	UINT   slot,
                        UINT   pin,
						DIG_CONNECTIONTYPE	connect,
						DIG_FILTERTYPE		filter,
                        DIG_RANGETYPE		range,
						DIG_COUPLERTYPE		coupler,
						DIG_IMPEDTYPE		imped)
{
	STISTATUS status = STISTATUS_OK;
	STEPREG	bits = 0;
	STEPREG mask;
	STEPREG regValue;
	ULONG	reg;
	ULONG	ioStatus;
	bool regRead = false;
	const char *funcName = "DigConnect HW Ver 0";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// handle both channels

	if (pin == DIG_DUAL_CHAN) {
		status = DigConnectVer0 (slot, DIG_CHAN1, connect, filter, range, coupler, imped);

		if (status != STISTATUS_OK)
			return status;

		status = DigConnectVer0 (slot, DIG_CHAN2, connect, filter, range, coupler, imped);

		return status;
	}

	// Needs further knowledge of version SLM
	// Determine register contents based on version SLM
    UINT chan  = ValidDigPin  (pin);
	reg = DSP_DIG_RLY_CTRL_A + DSP_DIG_CHANNEL_REG_INC * chan;
    if (chan != INVALIDPIN )
    {
                // fake out the connection shadow for DIG, this resets the coaxial connections
                ShadowConnection(slot,chan,DIG_DISCONNECTED);

		switch (connect) {
		case DIG_SINGLE_ENDED_POS:
                case DIG_ABUS_SINGLE_ENDED_POS:
                case DIG_CALBUS_SINGLE_ENDED_POS:    
			bits = DSP_DIG_SELECT_DUT_CH_P | DSP_DIG_SELECT_DIFF_INP;
			imped = DIG_IMPED_HIGH;   // user cannot select 50 ohms for DUT paths
			coupler = DIG_DC_COUPLED; // user cannot select AC coupling for DUT paths
			break;
		case DIG_SINGLE_ENDED_NEG:
                case DIG_ABUS_SINGLE_ENDED_NEG:
                case DIG_CALBUS_SINGLE_ENDED_NEG:
			bits = DSP_DIG_SELECT_DUT_CH_M | DSP_DIG_SELECT_DIFF_INP;
			imped = DIG_IMPED_HIGH;   // user cannot select 50 ohms for DUT paths
			coupler = DIG_DC_COUPLED; // user cannot select AC coupling for DUT paths
			break;
		case DIG_DIFFERENTIAL:
                case DIG_ABUS_DIFFERENTIAL:
                case DIG_CALBUS_DIFFERENTIAL:    
			bits = DSP_DIG_SELECT_DUT_CH_P | DSP_DIG_SELECT_DUT_CH_M | DSP_DIG_SELECT_DIFF_INP;
			imped = DIG_IMPED_HIGH;   // user cannot select 50 ohms for DUT paths
			coupler = DIG_DC_COUPLED; // user cannot select AC coupling for DUT paths
			break;

		case DIG_AUX_J1:
			bits = (DSP_DIG_SELECT_J1_INPUT | DSP_DIG_SELECT_COAX_INP);
			break;
		case DIG_AUX_J2:
			bits = (DSP_DIG_SELECT_J2_INPUT | DSP_DIG_SELECT_COAX_INP);
			break;
			
		}
		switch (filter) {
			case DIG_FILTER_7MHZ:
				bits = bits | DSP_DIG_SELECT_FILTER;
				break;
			case DIG_NO_FILTER:
				bits = bits | DSP_DIG_SELECT_NO_FILTER;
				break;
			case DIG_FILTER_NO_CHANGE:
				//ioStatus = ReadRegister ( slot, reg, &regValue );
				regValue = GetShadowedRegister(slot,reg);
				mask = DSP_DIG_SELECT_FILTER | DSP_DIG_SELECT_NO_FILTER;
				bits  = bits | ( regValue & mask);
				regRead = true;
				break;
			default:
				break;
		}

		switch (range) {
			case DIG_RANGE_4V:
				break;
			case DIG_RANGE_1V:
				bits = bits | DSP_DIG_SELECT_1V_RANGE;
			case DIG_RANGE_NO_CHANGE:
				if (!regRead)
				{
					//ioStatus = ReadRegister ( slot, reg, &regValue );
					regValue = GetShadowedRegister(slot,reg);
				}
				mask = DSP_DIG_SELECT_1V_RANGE;
				bits  = bits | ( regValue & mask);
				
				break;
		}
		switch (coupler) {
			default:
			case DIG_AC_COUPLED:
				break;
			case DIG_DC_COUPLED:
				bits = bits | DSP_DIG_SELECT_DC_COUPLER;
				break;
		}

		switch (imped) {
			case DIG_50OHM:
				bits = bits | DSP_DIG_SELECT_50_OHM;
				break;
			case DIG_IMPED_HIGH:
			default:
				break;
		}

	
	// do read-modify-write on the DSP RLY control reg
	// read data (need a pre-read)
//TBD		ioStatus = ReadRegister ( slot, reg, &regValue );
//TBD		regValue = (regValue & (!mask)) | bits;

		// write BOTH registers in case of Version 1+ SLM
		ioStatus = WriteRegister ( slot, reg, bits);

		// close relay(s) on the base board

		if ((connect == DIG_SINGLE_ENDED_POS) || (connect == DIG_SINGLE_ENDED_NEG) || (connect == DIG_DIFFERENTIAL))
		{
			DspDutConnect (slot, pin, connect);
		}
		else if ((connect == DIG_ABUS_SINGLE_ENDED_POS) || (connect == DIG_ABUS_SINGLE_ENDED_NEG) || (connect == DIG_ABUS_DIFFERENTIAL))
		{
			DspAbusConnect (slot, pin, connect);
		}
                else if (connect == DIG_CALBUS_SINGLE_ENDED_POS)
		{
                        DspCalBusConnect(slot, pin, DSP_CBUS_FORCE_HICONNECT_P);
                        DspCalBusConnect(slot, pin, DSP_CBUS_FORCE_LOCONNECT_GROUND);
		}
                else if (connect == DIG_CALBUS_SINGLE_ENDED_NEG)
		{
                        DspCalBusConnect(slot, pin, DSP_CBUS_FORCE_HICONNECT_M);
                        DspCalBusConnect(slot, pin, DSP_CBUS_FORCE_LOCONNECT_GROUND);
		}
                else if (connect == DIG_CALBUS_DIFFERENTIAL)
		{
			DspCalBusConnect(slot, pin, DSP_CBUS_FORCE_HICONNECT_P);
                        DspCalBusConnect(slot, pin, DSP_CBUS_FORCE_LOCONNECT_M);
		}        
        ShadowConnection(slot, chan, connect);
        AnalogBusConnection (slot, chan, connect);

		if ( filter != DIG_FILTER_NO_CHANGE )
			ShadowFilter    (slot, chan, filter);

		if ( range != DIG_RANGE_NO_CHANGE )
			ShadowRange     (slot, chan, range);

        ShadowCoupler   (slot, chan, coupler);
        ShadowImped     (slot, chan, imped);
    }
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}


static STISTATUS DigConnectVer1 (	UINT   slot,
									UINT   pin,
									DIG_CONNECTIONTYPE	connect,
									DIG_FILTERTYPE		filter,
									DIG_RANGETYPE		range,
									DIG_IMPEDTYPE		imped)
{
		STISTATUS			status = STISTATUS_OK;
		STEPREG				rly1Bits,
							rly2Bits,
							rly1Mask,
							rly2Mask;
		ULONG				rly1Reg,
							rly2Reg;
		DIG_RANGETYPE		thisRange;
		DIG_FILTERTYPE		thisFilter;
		StiDigBoard			*board;
const	char				*funcName = "DigConnect HW Ver 1";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// handle both channels

	if (pin == DIG_DUAL_CHAN) 
	{
		status = DigConnectVer1 (slot, DIG_CHAN1, connect, filter, range, imped);

		if (status == STISTATUS_OK)
			status = DigConnectVer1 (slot, DIG_CHAN2, connect, filter, range, imped);

		return status;
	}

    pin = ValidDigPin  (pin);
    if (pin != INVALIDPIN && connect < DIG_DISCONNECTED)
    {
		board = DigGetTestHeadBoard(slot);

                // fake out the connection shadow for DIG, this resets the coaxial connections
                ShadowConnection(slot,pin,DIG_DISCONNECTED);

		rly1Reg = DSP_DIG_RLY_CTRL_A + DSP_DIG_CHANNEL_REG_INC * pin;
		rly2Reg = DSP_DIG_RLY2_CTRL_A + DSP_DIG_CHANNEL_REG_INC * pin;
		// Get active low representation of relay settings
		// OR in active high representation of bits to be set (mask)
		// Bitwise complement to gain overall active high representation
		// OR in new, active high relay bits
		// Bitwise complement to attain active low representation
		// Write back to register

		// mask all connection related bits, regardless of no_change
		// range is especially sensitive to connection
		rly1Mask = RANGE_MASK[0] | FILTER_MASK | CONN_MASK[0];
		rly2Mask = RANGE_MASK[1] | CONN_MASK[1];

		thisRange = range;
		// if the user wants to keep the same range
		if (range == DIG_RANGE_NO_CHANGE)
		{
			thisRange = board->GetRangeShadow(pin).d;
		}
		else
		{
			ShadowRange(slot,pin,range);
		}

		thisFilter = filter;
		// if the user wants to keep the same filter
		if (filter == DIG_FILTER_NO_CHANGE)
		{
			rly1Mask ^= FILTER_MASK;
			thisFilter = board->GetFilterShadow(pin).d;
		}
		else
		{
			ShadowFilter(slot,pin,filter);
		}

		if (connect == DIG_AUX_J1 || connect == DIG_AUX_J2)
		  {
		        board->ShadowImped(pin,DIG_50OHM);
			board->ShadowCoupler(pin,DIG_AC_COUPLED);
		  }
		else
		  {
		        board->ShadowImped(pin,imped);
			board->ShadowCoupler(pin,DIG_DC_COUPLED);
		  }

		rly1Bits = ~(GetShadowedRegister(slot,rly1Reg) | rly1Mask);
		rly2Bits = ~(GetShadowedRegister(slot,rly2Reg) | rly2Mask);

		rly1Bits |= (RANGE_BITS[CONN_MAP[connect]][thisRange][0] | FILTER_BITS[thisFilter] | CONN_BITS[CONN_MAP[connect]][0]);
		rly2Bits |= (RANGE_BITS[CONN_MAP[connect]][thisRange][1] | CONN_BITS[CONN_MAP[connect]][1]);

		if (imped == DIG_50OHM)
		{
			rly2Bits |= IMPED_BITS[CONN_MAP[connect]];
		}

		WriteRegister (slot,rly1Reg,(~rly1Bits)&RLY1_REG_MASK);
		WriteRegister (slot,rly2Reg,(~rly2Bits)&RLY2_REG_MASK);

		// close relay(s) on the base board
		if ((connect == DIG_SINGLE_ENDED_POS) || (connect == DIG_SINGLE_ENDED_NEG) || (connect == DIG_DIFFERENTIAL))
		{
			DspDutConnect (slot, pin+1, connect);
		}
		else if ((connect == DIG_ABUS_SINGLE_ENDED_POS) || (connect == DIG_ABUS_SINGLE_ENDED_NEG) || (connect == DIG_ABUS_DIFFERENTIAL))
		{
			DspAbusConnect (slot, pin+1, connect);
		}
		else if (connect == DIG_CALBUS_SINGLE_ENDED_POS)
		{
                        DspCalBusConnect(slot, pin+1, DSP_CBUS_FORCE_HICONNECT_P);
                        DspCalBusConnect(slot, pin+1, DSP_CBUS_FORCE_LOCONNECT_GROUND);
		}    
                else if (connect == DIG_CALBUS_SINGLE_ENDED_NEG)
		{
                        DspCalBusConnect(slot, pin+1, DSP_CBUS_FORCE_HICONNECT_M);
                        DspCalBusConnect(slot, pin+1, DSP_CBUS_FORCE_LOCONNECT_GROUND);
		}
                else if(connect == DIG_CALBUS_DIFFERENTIAL)
                {
                        DspCalBusConnect(slot, pin+1, DSP_CBUS_FORCE_HICONNECT_P);
                        DspCalBusConnect(slot, pin+1, DSP_CBUS_FORCE_LOCONNECT_M);
                }
		ShadowConnection(slot,pin,connect);
        AnalogBusConnection (slot, pin, connect);
    }
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}


//**************************************************************************
//
// FUNCTION:    DigConnect
//
// PARAMETERS:	None
//              
//
// RETURN VALUE:	0 - success
//					1 - failure
//                        
//
// PURPOSE:		Connect digitizer ... 
//              
//
//**************************************************************************
STISTATUS DigConnect (	UINT   slot,
                        UINT   pin,
						DIG_CONNECTIONTYPE	connect,
						DIG_FILTERTYPE		filter,
                        DIG_RANGETYPE		range,
						DIG_COUPLERTYPE		coupler,
						DIG_IMPEDTYPE		imped)
{

	UINT hardwareVersion;

	hardwareVersion = DigGetHardwareVersion(slot);

	if (hardwareVersion == (UINT) DIG_VERSION_0)
	{
		filter = ValidVer0Filter(filter);
		range = ValidVer0Range(range);
		return DigConnectVer0(slot,pin,connect,filter,range,coupler,imped);
	}
	else
		return DigConnectVer1(slot,pin,connect,filter,range,imped);
}


STISTATUS DigDisconnect (	UINT   slot,
							UINT   pin)

{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigStop";
	UINT		boardVersion;

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// handle both channels

	if (pin == DIG_DUAL_CHAN) {
		status = DigDisconnect (slot, DIG_CHAN1);

		if (status != STISTATUS_OK)
			return status;

		status = DigDisconnect (slot, DIG_CHAN2);

		return status;
	}

	boardVersion = DigGetHardwareVersion(slot);
	// Needs further knowledge of version number SLM
    UINT chan = ValidDigPin  (pin);
 
    if (chan != INVALIDPIN )
    {
		STEPREG	regValue;
		ULONG	ioStatus;
		ULONG	chanInc = DSP_DIG_CHANNEL_REG_INC * chan; 

		regValue = 0;
		ioStatus = WriteRegister (slot, (chanInc + DSP_DIG_RLY_CTRL_A), DigRelayBits(regValue,boardVersion));
		if (boardVersion > DIG_VERSION_0)
			WriteRegister(slot,(chanInc + DSP_DIG_RLY2_CTRL_A), DigRelayBits(regValue,boardVersion));

		// Open all connection relays on the base board, shadow disconnect action happens in DspDisconnect()
		DspDisconnect (slot, pin);
        AnalogBusConnection (slot, chan, DIG_DISCONNECTED);
	}
    else
    {
		FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}

STISTATUS DigSetClock  (UINT   slot,
			            UINT   pin,
						DIG_CLOCKSELECT clock,
						double freq)

{
    STISTATUS status = STISTATUS_OK;
	DSP_DDSTYPE   dds = DSP_DDS_A;

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	if (clock == DSP_CLOCK_A)
		dds = DSP_DDS_A;
	else
		dds = DSP_DDS_B;


	status = DspSetDDS (slot, dds, freq);

	return status;
}


STISTATUS DigSelectClock (  UINT   slot,
							UINT   pin,
							DIG_CLOCKSELECT clock)

{
	STISTATUS status;
	STEPREG	 bits, mask;

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}
	// Disable sample clock before change clock mux selection then enable!
	pin  = ValidDigPin  (pin);
	bits = DSP_DIG_CLOCK_DISABLE;
	mask = DSP_DIG_CLOCK_DISABLE ;
	DigCtrlSet ( slot, pin, bits, mask);

	status = DspSelectClock (slot, pin+1, (DSP_CLOCKSELECT)clock);
	if (clock >= DSP_CLOCK_SYNC_1 && clock <= DSP_CLOCK_SYNC_8)
		SyncBusConnection (slot, pin, 3, (SYNCBUS_LINE) (clock - DSP_CLOCK_SYNC_1));
	else
		SyncBusConnection (slot, pin, 0, SYNCBUS_LINE_1);

	bits = 0;
	mask = DSP_DIG_CLOCK_DISABLE ;
	DigCtrlSet ( slot, pin, bits, mask);

return (status);
}


STISTATUS DigEnableMarker (  UINT   slot,
							 UINT   pin,
							 DIG_MARKERTYPE	marker)
{
	STISTATUS status = STISTATUS_OK;
	STEPREG	 bits, mask;
	const char *funcName = "DigEnableMarker";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// handle both channels

	if (pin == DIG_DUAL_CHAN) {
		// read 1st channle
		status = DigEnableMarker (slot, DIG_CHAN1, marker);

		if (status != STISTATUS_OK)
			return status;
		// read 2nd channle
		status = DigEnableMarker (slot, DIG_CHAN2, marker);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
// set-up the marker
		switch (marker) {
		case DIG_MARKER_1:
			mask = DSP_DIG_MARKER_1_ENABLE;
			break;
		case DIG_MARKER_2:
			mask = DSP_DIG_MARKER_2_ENABLE;
			break;
		case DIG_MARKER_BOTH:
			mask =  DSP_DIG_MARKER_1_ENABLE | DSP_DIG_MARKER_2_ENABLE;
			break;
		default:
			mask = 0;
			break;
		}
		bits = mask;

		DigCtrlSet ( slot, pin, bits, mask);
		ShadowMarker( slot, pin, 0, 0, marker );
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}

STISTATUS DigDisableMarker ( UINT   slot,
							 UINT   pin,
							 DIG_MARKERTYPE	marker)

{
	STISTATUS status = STISTATUS_OK;
	STEPREG	 bits = 0, mask;
	const char *funcName = "DigDisableMarker";

	if (ValidDigSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

	// handle both channels

	if (pin == DIG_DUAL_CHAN) {
		// read 1st channle
		status = DigDisableMarker (slot, DIG_CHAN1, marker);

		if (status != STISTATUS_OK)
			return status;
		// read 2nd channle
		status = DigDisableMarker (slot, DIG_CHAN2, marker);

		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
// set-up the marker
		switch (marker) {
		case DIG_MARKER_1:
			mask = DSP_DIG_MARKER_1_ENABLE;
			break;
		case DIG_MARKER_2:
			mask = DSP_DIG_MARKER_2_ENABLE;
			break;
		case DIG_MARKER_BOTH:
			mask = DSP_DIG_MARKER_1_ENABLE | DSP_DIG_MARKER_2_ENABLE;
			break;
		default:
			mask = 0;
			break;
		}
		bits = 0;

		DigCtrlSet ( slot, pin, bits, mask);
		ShadowMarker( slot, pin, 0, 0, DIG_MARKER_NONE );
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}


STISTATUS DigReadWaveform (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 float	*waveChan1,
								 float  *waveChan2,
  								 BOOL	calFlag
)
{
	STISTATUS status = STISTATUS_OK;

	status = DigReadArray(slot, pin,startAddress,numPoints,waveChan1,waveChan2,calFlag);


	return status;
}

const unsigned int POLE_MAP[DIG_DISCONNECTED] = 
{
	DIG_SINGLE_ENDED_POS,	// DUT SE+
	DIG_SINGLE_ENDED_NEG,	// DUT SE-
	DIG_DIFFERENTIAL,		// DUT DIFF
	DIG_AUX_J1,				// COAX 1 -- no cal factors
	DIG_AUX_J2,				// COAX 2 -- no cal factors
	DIG_SINGLE_ENDED_POS,	// Analog bus uses DUT Cal
	DIG_SINGLE_ENDED_NEG,	// Analog bus uses DUT Cal
	DIG_DIFFERENTIAL		// Analog bus uses DUT Cal
};
const float RANGE_FACTOR[DIG_RANGE_NO_CHANGE] = {4.0f,1.0f,0.25f};
STISTATUS DigReadArray (UINT slot, UINT pin,ULONG startAddress,ULONG  numPoints,
                             float	*waveChan1, float  *waveChan2, BOOL	calFlag)
{
	STISTATUS			status = STISTATUS_OK;
	UINT				dspPin = pin;
	float				*chanData;
	unsigned int		hwVer, 
						input;
	ULONG				i;
	const char			*funcName = "DigReadArray";
	CComplex			dftResult;
	UINT				bin;
	DIG_MEASURE_TYPE	measType;
	float				*freqData,scaleFactor;
	float				calGain = 1.0;
	float				calOffset = 0.0,
						scale;
	StiDigCalibration	*calibration;
	StiDigBoard			*board;
	DIG_RANGETYPE		range;
	DIG_FILTERTYPE		filter;
	DIG_CONNECTIONTYPE	connection;

	
	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// check number of points
	if ((numPoints == 0) || (numPoints > DSP_MEM_SIZE))
	{	
		const char *errMsg = "Number of Points";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}

	// handle both channels
	if (pin == DIG_DUAL_CHAN) {
		// read 1st channel
		status = DigReadArray (slot, DIG_CHAN1, startAddress, numPoints, waveChan1, NULL, calFlag);
		
		// if first channel read fails
		if (status == STISTATUS_ERROR)
		{
			for (i=0; i < numPoints; i++) 
				{
					waveChan2[i] = 0.0;
				}
			return status;
		}
		// read 2nd channel
		status = DigReadArray (slot, DIG_CHAN2, startAddress, numPoints, waveChan2, NULL, calFlag);
		return status;
	}

	// needs further knowledge of version SLM
    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN)
    {
		unsigned short *readData;
		board = DigGetTestHeadBoard(slot);
		hwVer = DigGetHardwareVersion(slot);
		range = board->GetRangeShadow(pin).d;
		filter = board->GetFilterShadow(pin).d;
		connection = board->GetConnectionShadow(pin);
		
		// wait for the digitizer channel to finish sampling
		float timeout = DigGetTimeout(slot, (pin+1));
		status = DigWait (slot, (pin+1), timeout);
		if(status == STISTATUS_ERROR)
		{
			if (waveChan1 != NULL)
			{
				for (i=0; i < numPoints; i++) 
				{
					waveChan1[i] = 0.0;
				}
			}
			if (waveChan2 != NULL)
			{
				for (i=0; i < numPoints; i++) 
				{
					waveChan2[i] = 0.0;
				}
			}
			return status;  // timeout -- no data
		}
		// allocate channel and read data memory
		chanData = new float[(numPoints *sizeof(float))];
		if (!chanData)
			return STISTATUS_ERROR;

		readData = (unsigned short*)malloc (numPoints * sizeof(unsigned short));
	
		if (!readData)
		{
			delete [] chanData;
			return STISTATUS_ERROR;
		}

		// pull the binary data from memory
		DspReadData (slot, dspPin, startAddress, numPoints, readData);

		// set up to convert to floating point numbers
		scale = RANGE_FACTOR[range];
		
		if (calFlag)
		{
			calibration = GetCalibration(slot);
			// if input is dut site (not coax), calibration exists AND if calibration passed
			//    THEN include calibration factors
			// coaxial connection is determined through POLE_MAP
			if (
				(connection < DIG_DISCONNECTED) && 
				(POLE_MAP[connection] < DIG_AUX_J1) &&
				(filter < DIG_FILTER_NO_CHANGE) && 
				(range < DIG_RANGE_NO_CHANGE) &&
				(DigGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
			   )
			{
				input = POLE_MAP[connection];
				calGain = calibration->GetMeasureGain(pin, input, range, filter);
				calOffset = calibration->GetMeasureOffset(pin, input, range, filter);
			}
		}
		// TBD: use of calFlag
		float *waveChan = NULL;

		if ((dspPin == DIG_CHAN1) && (waveChan1 != NULL)) 
		{
			waveChan = waveChan1;
		}
		else if (dspPin == DIG_CHAN2) 
		{
			// allow Rfd pass (..., NULL, waveChan2) or (....,waveChan1, waveChan2)
			if (waveChan2 != NULL)
			{
			// allow Rfd pass (..., NULL, waveChan2) 
				waveChan = waveChan2;
			}
			else if (waveChan1 != NULL) 
			{
				waveChan = waveChan1;
			}
		}

		if(waveChan != NULL) 
		{
			for (i=0; i < numPoints; i++) 
			{
				// version dependent translation function SLM
				chanData[i] = Convert[hwVer](readData[i]) * scale;
				chanData[i] = (chanData[i] - calOffset) * calGain;
				waveChan[i] = chanData[i]; // store time domain data copy
			}
		}
		// do different measure types!
		measType = DigGetMeasureType(slot,pin+1);
		switch (measType){
			case DIG_TIME:
				break;
			case DIG_MAG:
			case DIG_MAG_PHASE:
					bin = DigGetMeasureBin( slot, pin+1 );
					dftResult = mathLib.DFT( chanData, numPoints, bin );
					waveChan[0] = sqrt( 2.0 * dftResult.Square() );	// Vrms

					if ( measType == DIG_MAG_PHASE )
						waveChan[1] = dftResult.GetPhase();
				break;
			case DIG_FREQ:
					freqData = new float[(numPoints *sizeof(float))];
					mathLib.Rfft (chanData, freqData, numPoints);
					scaleFactor = 1.0f/(float)numPoints;
					for (i=0;i<numPoints/2;i++) 
					{
						waveChan[i] = sqrt(2.0*(freqData[2*i]*freqData[2*i]+freqData[2*i+1]*freqData[2*i+1]));
						waveChan[i] *= scaleFactor;
					}
					delete [] freqData;
				break;
						
		}
	
		free (readData);
		delete [] chanData;
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}

STISTATUS DigReadData (UINT slot, UINT pin,ULONG startAddress,ULONG  numPoints,
                             USHORT	*waveChan1, USHORT  *waveChan2)
{
	STISTATUS status = STISTATUS_OK;
	UINT dspPin = pin;
	const char *funcName = "DigReadData";
	ULONG i;
	
	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// check number of points
	if ((numPoints == 0) || (numPoints > DSP_MEM_SIZE))
	{	
		const char *errMsg = "Number of Points";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}

	// handle both channels
	if (pin == DIG_DUAL_CHAN) {
		// read 1st channel
		status = DigReadData (slot, DIG_CHAN1, startAddress, numPoints, waveChan1,NULL );
		
		// if first channel read fails
		if (status != STISTATUS_OK)
		{
			for (i=0; i < numPoints; i++) 
			{
				// set half scale according to DIG rider card version SLM
				waveChan2[i] = 0x7FF; // half scale
			}
			return status;
		}

		// read 2nd channel
		status = DigReadData (slot, DIG_CHAN2, startAddress, numPoints,NULL , waveChan2);
		return status;
	}

    pin  = ValidDigPin  (pin);

    if (pin != INVALIDPIN )
    {
	
		// wait for the digitizer channel to finish sampling
		float timeout = DigGetTimeout(slot, (pin+1));
		status = DigWait (slot, (pin+1), timeout);
		if(status == STISTATUS_ERROR)
		{
			if (waveChan1 != NULL)
			{
				for (i=0; i < numPoints; i++) 
				{
					// set half scale according to DIG rider card version SLM
					waveChan1[i] = 0x7FF; // half scale
			
				}
			}
			if (waveChan2 != NULL)
			{
				for (i=0; i < numPoints; i++) 
				{
					// set half scale according to DIG rider card version SLM
					waveChan2[i] = 0x7FF; // half scale
				}
			}
			return status;  // timeout -- no data

		}
		// TBD: use of calFlag

		if ((dspPin == DIG_CHAN1) && (waveChan1 != NULL)) 
		{
			DspReadData (slot, dspPin, startAddress, numPoints, waveChan1);
			// adjust data according to DIG rider card version SLM
		}
		else if (dspPin == DIG_CHAN2) 
		{
			// allow to pass (..., NULL, waveChan2) or (....,waveChan1, waveChan2)
			if (waveChan2 != NULL)
			{
			// allow to pass (..., NULL, waveChan2) 
				DspReadData (slot, dspPin, startAddress, numPoints, waveChan2);
				// adjust data according to DIG rider card version SLM
			}
			else if (waveChan1 != NULL) 
			{
				DspReadData (slot, dspPin, startAddress, numPoints, waveChan1);
				// adjust data according to DIG rider card version SLM
			}
		}
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }

	return status;
}



STISTATUS DigMeasureSetup (	 UINT   slot,
                             UINT   pin,
							 DIG_MEASURE_TYPE measureType,
							 UINT	bin,
							 double clockFreq)

{
	STISTATUS status = STISTATUS_OK;
	const char *funcName = "DigMeasureSetup";

	if (ValidDigSlot (slot) == INVALIDSLOT)
	{
		return STISTATUS_ERROR;
	}

	// handle both channels

	if (pin == DIG_DUAL_CHAN) {
		// read 1st channel
		status = DigMeasureSetup (slot, DIG_CHAN1, measureType, bin, clockFreq);  

		if (status != STISTATUS_OK)
			return status;
		// read 2nd channel
		status = DigMeasureSetup (slot, DIG_CHAN2, measureType, bin, 0); // Clock Freq = 0 for channel 2
		// If dual chan have channel 2 to select CLOCK A overwriting previous selection
			DigSelectClock(slot, DIG_CHAN2, DIG_CLOCK_A);
		return status;
	}
	else
	{
		DigSetClock  (slot, pin, (DIG_CLOCKSELECT)pin, clockFreq);
		DigSelectClock(slot, pin, (DIG_CLOCKSELECT)pin);
	
	}
	pin  = ValidDigPin  (pin);
    if (pin != INVALIDPIN )
    {
		DigSetMeasureType(slot,pin+1,measureType);;
		DigSetMeasureBin(slot,pin+1,bin);	
	}
	else
	{
		FuncErrorMessage (funcName);
		status = STISTATUS_ERROR;
	}
	
	return status;
}


void DigEnableOverRangeWarning(UINT slot, UINT pin)
{
    StiDspBoard* testHeadBoard = DspGetTestHeadBoard (slot);
    BOOL disabled = FALSE;
    
	pin = ValidDigPin (pin);

    if (testHeadBoard)
        testHeadBoard->ShadowORWarnDisable(pin, disabled);
}


void DigDisableOverRangeWarning(UINT slot, UINT pin)
{
    StiDspBoard* testHeadBoard = DspGetTestHeadBoard (slot);
    BOOL disabled = TRUE;

	pin = ValidDigPin (pin);
    
    if (testHeadBoard)
        testHeadBoard->ShadowORWarnDisable(pin, disabled);
}


STISTATUS DigLoadWaveform (
						   UINT		slot,
                           UINT		pin,
						   ULONG	startAddress,
						   ULONG	numPoints,
                           float	*waveChan1,
						   float	*waveChan2
						  )
{
		STISTATUS	status = STISTATUS_OK;
		UINT		dspPin = pin,
					digVersion;
const	char		*funcName = "DigLoadWaveform";
		float		*waveArray;
		

	if (ValidDigSlot (slot) == INVALIDSLOT)
		return STISTATUS_ERROR;

	// check number of points
	if ((numPoints == 0) || (numPoints > DSP_MEM_SIZE))
	{	
		const char *errMsg = "Number of Points";
		FuncParamErrorMessage (funcName, errMsg);
		return STISTATUS_ERROR;
	}

	// handle both channels

	if (pin == DIG_DUAL_CHAN) {
		// load 1st channel
		DigStop (slot, DIG_DUAL_CHAN);

		if (waveChan1 != NULL) {
			waveArray = waveChan1;
			status = DigLoadWaveform (slot, DIG_CHAN1, startAddress, numPoints, waveChan1, NULL);
		}

		if (status != STISTATUS_OK)
			return status;

		// load  2nd channel
		if (waveChan2 == NULL) 
		{
			waveArray = waveChan1;		// use the same data for the second channel
		}
		else 
		{
			waveArray = waveChan2;
		}
		status = DigLoadWaveform (slot, DIG_CHAN2, startAddress, numPoints, waveArray, NULL);

		return status;
	}

	DigStop (slot, pin);

	digVersion = DigGetHardwareVersion(slot);

	// get temp array to store bit data
    if (pin != INVALIDPIN)
    {
		if (waveChan1 == NULL) 
			return STISTATUS_ERROR;
		else
			waveArray = waveChan1;

		SHORT *waveData = new SHORT [numPoints];
		double value;

		for (ULONG i=0; i<numPoints; i++) 
		{
			value = waveArray[i];

			if (value >= 1.0)
				value = 1.0-DIG_1_LSB[digVersion];
			else if (value <= -1.0)
				value = -1.0+DIG_1_LSB[digVersion];
			// scale and shift data according to DIG rider card version SLM
			waveData[i] = (short)((value+1)*2048);
		}
		status = DspLoadData (slot, dspPin, startAddress, numPoints, (USHORT*)waveData, 1);
		delete [] waveData;
    }
    else
    {
        FuncErrorMessage (funcName);
        status = STISTATUS_ERROR;
    }
	return status;

}

//---------------------------------------------------------------------------------------------------------------------
// DigSetRunningState
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigSetRunningState( UINT slot, UINT pin, BOOL runningState )
{ 
  if ( ValidDigPin(pin) == INVALIDPIN )
     return STISTATUS_ERROR;
    
  DspGetTestHeadBoard(slot)->ShadowRunningState( pin-1, runningState ); 
  return STISTATUS_OK;
}
