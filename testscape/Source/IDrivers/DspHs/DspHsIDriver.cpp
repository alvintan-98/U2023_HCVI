/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

/* 
  This instrument driver provides the interface to components
  common to both the high speed digitizer (DIGHS) and the
  high speed synthesizer (AWGHS).

  Included Common Subsystems:

	StepTech SyncBus Interface
	StepTech waveform memory controller
	StepTech High Speed Serial Bus
	Analog Channel Interface (relay matrix)
	Sample Clock Generation Device Interface: 
		Agilent DDS
		Sciteq 1618 PLL chip

  IMPORTANT NOTES ~~ IMPORTANT NOTES ~~ IMPORTANT NOTES ~~ IMPORTANT NOTES
  
	1.  The functions declared at this level are non-API level calls
	    because there is no range checking performed on the input
		arguments.

*/

#include "StdAfx.h"
#include <stdarg.h>

#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "DspHsIDriver.h"
#include "GDspHs.h"
#include "../Sba/SbaIDriver.h"

#include "TraceMessage.h"
#include "MSVSDefs.h"

//-----------------------------------------------------------------------------
// WxS2A primative level function.
// Each function maps to one instrument action, such as setting a voltage.
//-----------------------------------------------------------------------------

///////////////////////////////////////
// local functions
///////////////////////////////////////



typedef struct 
{
    STEPREG addr;
    STEPREG cmd;
} DDS_CTL_WORDS;

const DDS_CTL_WORDS DDS_CMDS[4] = 
    {
     /* Address=0; SDIO=1,MSB First(0),PLL Lock Ctl=1, Ref Clk Mult=1*/
     {0x0000,(((0x0001<<7)|(0x0001<<5)|(0x0001))<<8)&0xFF00},
     /* Start Address=1; CIC Clear=1, Inv SINC=1, Full Sleep=0, Auto Pwr Down=0, Op Mode=1 */
     {0x0001,(((0x0001<<7)|(0x0001<<6)|(0x0001))<<8)&0xFF00},
     /* Start Address=6;  Inverse CIC bypassed=1, CIC filters bypassed=1 */
     {0x0006,(((0x0001<<2)|(0x0001))<<8)&0xFF00},
     /* Start Address=7;  8-bit number with LSB weight of 2**-7, our case is ~1.0*/
     {0x0007,((0x0001<<7)<<8)&0xFF00}
    };

const unsigned short	DDS_INST_WORD = (((0x03<<5)|0x05))&0x00FF;
const double			DDS_STEP = 65536.0*65536.0/200e6; /* 2^32/200MHz */

static void DdsConfig(UINT slot)
{
	UINT			index;
    
    /* write out all four configuration commands */
    for (index=0;index<4;index++)
    {
	    WriteRegister(slot,DSPHS_DDS_DATA2,DDS_CMDS[index].cmd);
	    WriteRegister(slot,DSPHS_DDS_INST,DDS_CMDS[index].addr);
	    /* observations indicate a delay is necessary after address write */
	    WaituSec(50);
    }
}


void DspHsDdsSetFrequency(UINT slot, double frequency)
{

 	double          ddsN;
    ULONG			ddsNI, 
					ddsReg1, 
					ddsReg2;

    /* set the DDS frequency */
	ddsN = frequency * DDS_STEP;
    ddsNI = (unsigned int) (ddsN+0.5);
    
    ddsReg1 = (ddsNI & 0x0000ffff);
    ddsReg2 = ((ddsNI & 0xffff0000)>>16);
    
    /* write words to DDS through SMAD */
    /*   instruction word says 4 bytes starting at DDS address 5 */
    /*   this kicks off the serial state machine in the SMAD */
    WriteRegister(slot,DSPHS_DDS_DATA1,(STEPREG) ddsReg1);
    WriteRegister(slot,DSPHS_DDS_DATA2,(STEPREG) ddsReg2);    		
	WaituSec(10);
    WriteRegister(slot,DSPHS_DDS_INST,DDS_INST_WORD);
}

// set up backplane and WFMC and syncbus connection
ULONG DspHsSyncBusDirectionControl (  
							   UINT slot, 
							   SYNCBUS_LINE line,
							   UINT direction,
							   UINT control
							  )
{
	STEPREG		regValue,
				mask,
				shift,
				busLineBit;
	ULONG		ioStatus;


	// bits in this register are ACTIVE HIGH
	shift = direction + (STEPREG) line;
	mask = ~(1<<shift);
	busLineBit = (control<<shift);

	// First program the backplane transceiver direction control register

	// read the current state of the syncbus xcvr direction 
	regValue = GetShadowedRegister (slot, DSPHS_SYN_DIR);

	// clear bit in register using mask
	regValue &= mask;
	// set the bit corresponding to syncbus line
	regValue |= busLineBit;
	ioStatus = WriteRegister (slot, DSPHS_SYN_DIR, regValue);

	// Program the WFMC syncbus control register
	// read the current state of the SyncBus Control reg first
	regValue = GetShadowedRegister(slot, DSPHS_SYN_CTRL);

	// clear bit in register using mask
	regValue &= mask;
	// set the bit corresponding to syncbus line
	regValue |= busLineBit;
	ioStatus &= WriteRegister (slot, DSPHS_SYN_CTRL, regValue);

	return ioStatus;

}



static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_DIGHS);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}


StiDspHsBoard* DspHsGetTestHeadBoard (UINT slot)
{
    StiDspHsBoard* testHeadBoard = NULL;
    
	testHeadBoard = (StiDspHsBoard*) GetTestHeadBoard (slot, TH_SLOT_DIGHS);
    //if (testHeadBoard == NULL)
    //    testHeadBoard = (StiDspHsBoard*) GetTestHeadBoard (slot, TH_SLOT_WSS2A);

    return testHeadBoard;
}



///////////////////////////////////////
// exported functions
///////////////////////////////////////

void DspHsConfigSciteq1618 (UINT slot, DSPHS_PLLDEV device, UINT ndiv, UINT rdiv)
{
    unsigned int		mp,
						pp,
						r,
						f,
						k,
						m,
						n,
						iWord,
						iBit,
						word[2],
						deviceOffset;
	unsigned short		data;
	const unsigned int	wdSizes[2] = {14,20};

    mp = 0;
    pp = 0;
    r  = rdiv&0x1f; // mask to use only 5 bits
    f  = 0;
    k  = 0;
    m  = 0;
    n  = ndiv&0xff; // mask to use only 8 bits

	deviceOffset = (UINT) device;

	// word1 == mp | pp | r | f | ctlBit==1
	word[0] = (mp<<13) | (pp<<12) | (r<<7) | (f<<1) | (1<<0);
	// word2 == k | m | n | ctlBit==0
	word[1] = (k<<14) | (m<<9) | (n<<1);
	// Initialize config. register to 0
    WriteRegister( slot, deviceOffset, 0x0000);
	for (iWord=0;iWord<2;iWord++)
	{
		for (iBit=wdSizes[iWord];iBit>0;iBit--)
		{
			data = (unsigned short) ((word[iWord]>>(iBit-1)) & 0x1);
			// data bit, clock low
			WriteRegister(slot, deviceOffset, data);
			// data bit, clock high
			WriteRegister(slot, deviceOffset, (data | 0x2));
		}
		// Clear Register
		WriteRegister( slot, deviceOffset, 0x0000);  
		// Pulse latch enable bit
		WriteRegister( slot, deviceOffset, 0x0004);  
		// Clear Register
		WriteRegister( slot, deviceOffset, 0x0000);  
	}
	// wait for PLL to lock
	WaituSec (3000);
}




const STEPREG BOARD_RESET = (1<<8);
const STEPREG RELAY_ENABLE = 0x0001;
const STEPREG ALL_BITS = 0xFFFF;

STISTATUS DspHsBoardInit (UINT slot, UINT hwRev)
{
  	STISTATUS		status = STISTATUS_OK;
	int				count1 = 24, // divide by 25 (set to N-1)
					count2 = 7;  // divide by 8  (set to N-1)
	STEPREG			regVal,
					sclkDisInit;
	unsigned int	chan,
					ctlReg;

	// issue a board reset, disable relay driver registers
	// and wait 5 milliseconds
	WriteRegister(slot,DSPHS_CTRL,BOARD_RESET);
	WaituSec(5000);

	// write RELAY registers with default conditions
	WriteRegister(slot,DSPHS_DUT_RLY,ALL_BITS);
	WriteRegister(slot,DSPHS_ACBUS_RLY,ALL_BITS);
	WriteRegister(slot,DSPHS_CH1_RLY1,ALL_BITS);
	WriteRegister(slot,DSPHS_CH1_RLY2,ALL_BITS);
	WriteRegister(slot,DSPHS_CH2_RLY1,ALL_BITS);
	WriteRegister(slot,DSPHS_CH2_RLY2,ALL_BITS);

	// now enable all relay driver registers
	WriteRegister(slot,DSPHS_CTRL,RELAY_ENABLE);

	// brc was here 10-17-02 (also moved Scitek config(s) to below)
	if (hwRev > 1) {
        // Get Sample Clock Disable Init Bit
	    ReadRegister(slot, DSPHS_WFMC_DCM, &regVal);
	    sclkDisInit = regVal & 0x0004;

	    // Keep state of Sample Clock Disable Init bit while disabling WFMC 
	    // internal sample clock and resetting DLL 
	    regVal = sclkDisInit | 0x0003;
	    WriteRegister(slot, DSPHS_WFMC_DCM, regVal);

    	// Pulse DDS Reset Before Configuring DDS/ Programming Counters
		ReadRegister(slot, DSPHS_CLKGEN_CTRL, &regVal);
		regVal |= 0x0040;
		WriteRegister(slot, DSPHS_CLKGEN_CTRL, regVal);
		regVal &= 0xFFBF;
		WriteRegister(slot, DSPHS_CLKGEN_CTRL, regVal);

	    // new divider register definition for Rev 2+
		count1 = 3;		// SAW Divider, (bits {4..0}, 100MHz) (Value - 1)
		count2 = 11;	// ADC Divider, (bist {9..5}, 62.5MHz-79MHz) (Value - 1)
	}
	//brc end
	
	// configure the Sciteq 1618 PLLs
	DspHsConfigSciteq1618 (slot,DSPHS_PLLDEV_DDS,(hwRev==1?5:10),0);
	if (hwRev!=1)
		DspHsConfigSciteq1618 (slot,DSPHS_PLLDEV_ADC,4,0);

	// configure AD9857 DDS
	DdsConfig(slot);

	for (chan=0; chan < DSPHS_NUM_CHANNELS; chan++) 
	{
		ctlReg = DSPHS_WF_CTRL + (chan * DSPHS_WFMC_CH2_OFFSET);
		WriteRegister (slot,  ctlReg, 0);
	}
    
    // set clock dividers to default
	WriteRegister(slot,DSPHS_PLL_DIV,(count1<<0)|(count2<<5));
    
    return status;
}


struct _connType
{
	STEPREG dutRlyBits;
	STEPREG acRlyBits;
	STEPREG rangeBits;
	STEPREG cfBits;
};

// DUT connections assume DUT reference connected to internal ground (1<<6)
const struct _connType CONN_2_RELAY_BIT_MAP[DSPHS_CONN_MAX] = 
{	
	{(1<<0)|(1<<6),0,(5<<0),0},				//DSPHS_CONN_DUT_SE_P_A
	{(2<<0)|(1<<6),0,(6<<0),0},				//DSPHS_CONN_DUT_SE_N_A
	{(3<<0)|(1<<6),0,(7<<0),0},				//DSPHS_CONN_DUT_DIFF_A
	{(1<<3)|(1<<6),0,(5<<0),0},				//DSPHS_CONN_DUT_SE_P_B
	{(2<<3)|(1<<6),0,(6<<0),0},				//DSPHS_CONN_DUT_SE_N_B
	{(3<<3)|(1<<6),0,(7<<0),0},				//DSPHS_CONN_DUT_DIFF_B
	{(1<<6),(1<<0)|(1<<4),(5<<0),0},		//DSPHS_CONN_ABUS_SE_P
	{(1<<6),(1<<1)|(1<<5),(6<<0),0},		//DSPHS_CONN_ABUS_SE_N
	{(1<<6),(3<<0)|(3<<4),(7<<0),0},		//DSPHS_CONN_ABUS_DIFF
	{(1<<6),(1<<0)|(1<<8),(5<<0),(1<<14)},	//DSPHS_CONN_CF_SE_P
	{(1<<6),(1<<1)|(1<<9),(6<<0),(1<<14)},	//DSPHS_CONN_CF_SE_N
	{(1<<6),(3<<0)|(1<<8),(7<<0),(1<<12)},	//DSPHS_CONN_CF_DIFF
	{0,0,(1<<9),0},							//DSPHS_CONN_COAX
    {(1<<0),(1<<0)|(1<<4),0,0},				//DSPHS_CONN_DUT_SE_P_A_ABUS_1
	{(1<<1),(1<<1)|(1<<5),0,0},				//DSPHS_CONN_DUT_SE_N_A_ABUS_3
	{(3<<0),(3<<0)|(3<<4),0,0},				//DSPHS_CONN_DUT_DIFF_A_ABUS_1_3
	{(1<<3),(1<<0)|(1<<4),0,0},				//DSPHS_CONN_DUT_SE_N_B_ABUS_3
	{(1<<4),(1<<1)|(1<<5),0,0},				//DSPHS_CONN_DUT_SE_P_B_ABUS_1
	{(3<<3),(3<<0)|(3<<4),0,0},				//DSPHS_CONN_DUT_DIFF_B_ABUS_1_3
	{0,0,0,0}								//DSPHS_CONN_NONE
};

static int GetPinNumber (UINT slot, UINT pin)
{
    StiDspHsBoard* testHeadBoard = DspHsGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetPinNumber(pin);
    return 0;
}

const STEPREG DUT_CHAN_MASK		= 0x007F;
const STEPREG DUT_REG_MASK		= 0x3FFF;
const STEPREG DUT_CHAN_SHIFT	= 0x0007;
const STEPREG ACBUS_MASK		= 0x7F33;
const STEPREG ACBUS_REG_MASK	= 0x7FFF;
const STEPREG AC_CHAN_SHIFT		= 0x0002;
const STEPREG CH_RLY_MASK		= 0x03FF;
const STEPREG REF_RLY_MASK		= 0x0064;

static char* connectMode[3] = 
{
    "Single Pos",
    "Single Neg",
    "Differential"
};

static void AnalogBusConnection (UINT slot, UINT pin, DSPHS_CONN_TYPE mode)
{
    char text[64];
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_DIGHS;
    text[0] = '\0';
    if (mode >= DIGHS_CONN_ABUS_SE_P && mode <= DIGHS_CONN_ABUS_DIFF)
        sprintf (text, "DIGHS%d, %s", pinNumber, connectMode[mode - DSPHS_CONN_ABUS_SE_P]);
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_1, connection);
    SbaRemoveAnalogBusConnection (slot, ABUS_LINE_3, connection);
    if (mode == DSPHS_CONN_ABUS_SE_P || mode == DSPHS_CONN_ABUS_DIFF)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_1, connection);
    if (mode == DSPHS_CONN_ABUS_SE_N || mode == DSPHS_CONN_ABUS_DIFF)
        SbaAddAnalogBusConnection (slot, ABUS_LINE_3, connection);
}

STISTATUS DspHsConnect	(
							UINT slot, 
							UINT pin, 
							DSPHS_CONN_TYPE connect,
							DSPHS_RANGE range
					    )
{
	STISTATUS		status=STISTATUS_ERROR;
	STEPREG			bits,
					affectedBits,
					unAffectedBits,
					save,
					change,
					shift,
					regVal;
	UINT			boardRegister,
					ioStatus;
	StiDspHsBoard*	testHeadBoard;


	// recursively connect both channels if requested
	if (pin == DSPHS_CHAN_DUAL)
	{
		status = DspHsConnect (slot, DSPHS_CHAN_1, connect, range);

		if (status == STISTATUS_OK)
		
			status = DspHsConnect (slot, DSPHS_CHAN_2, connect, range);

		return status;
	}

	// translate pin to 0 base index
	pin--;

	// write out DUT relay bits
	// DUT connection requires mutual exclusion for this channel's A/B selection
	// and memory of opposite channel's settings
	bits = CONN_2_RELAY_BIT_MAP[connect].dutRlyBits;
	shift = pin * DUT_CHAN_SHIFT;
	regVal = GetShadowedRegister(slot,DSPHS_DUT_RLY);

    affectedBits = DUT_REG_MASK & (DUT_CHAN_MASK << shift);
    unAffectedBits = (~affectedBits) & DUT_REG_MASK;
    save = unAffectedBits & regVal;
    change = affectedBits & ~(bits << shift);
    regVal = save | change;
	ioStatus = WriteRegister(slot,DSPHS_DUT_RLY,regVal);

	// write out Analog/Cal bus relay bits
	bits = CONN_2_RELAY_BIT_MAP[connect].acRlyBits;
	shift = pin * AC_CHAN_SHIFT;
	regVal = GetShadowedRegister(slot,DSPHS_ACBUS_RLY);
	regVal |= (ACBUS_MASK<<shift)&ACBUS_REG_MASK;
	regVal &= (~(bits << shift));
	shift = (connect==DSPHS_CONN_CF_DIFF)?(pin*1):0;
	regVal &= (~(CONN_2_RELAY_BIT_MAP[connect].cfBits<<shift));
	ioStatus &= WriteRegister(slot,DSPHS_ACBUS_RLY,regVal);

	// write out Range Relay connection(s)
	boardRegister = DSPHS_CH1_RLY1 + (pin*2);
	regVal = GetShadowedRegister (slot, boardRegister);
	regVal |= CH_RLY_MASK;
	regVal &= ~(CONN_2_RELAY_BIT_MAP[connect].rangeBits<<(3*range));
	ioStatus &= WriteRegister (slot, boardRegister, regVal);

	testHeadBoard = DspHsGetTestHeadBoard (slot);
	testHeadBoard->ShadowConnection(pin,connect);
	testHeadBoard->ShadowRange(pin,range);
	testHeadBoard->ShadowReference(pin,DSPHS_OFFSET_REF_GND);
    AnalogBusConnection (slot, pin, connect);
	status = STISTATUS_OK;

	return status;
}


const STEPREG REF_MAP[DSPHS_OFFSET_REF_MAX] = {0x0004,0x0020,0x0040,0x0000};

STISTATUS DspHsSetOffsetReference(UINT slot, UINT pin, DSPHS_OFFSET_REF reference)
{
	STISTATUS		status = STISTATUS_ERROR;
	StiDspHsBoard*	board;
	STEPREG			regVal,
					shift;
	ULONG			ioStatus;
	
	pin--;

	shift = pin*DUT_CHAN_SHIFT;
	regVal = GetShadowedRegister(slot,DSPHS_DUT_RLY);
	regVal |= REF_RLY_MASK<<shift;

	// break previous connection before making next
	// just in case DUT reference has a non-zero DC
	// offset applied to it.
	ioStatus = WriteRegister(slot,DSPHS_DUT_RLY,regVal);
	regVal &= ~(REF_MAP[reference]<<shift);
	ioStatus &= WriteRegister(slot,DSPHS_DUT_RLY,regVal);

	board = DspHsGetTestHeadBoard (slot);
	board->ShadowReference(pin,reference);

	status = STISTATUS_OK;
	
	return status;
}


STISTATUS DspHsTmuConnect(UINT slot, UINT pin)
{
	STISTATUS		status = STISTATUS_ERROR;
	ULONG			ioStatus,
					regAddr;
	STEPREG			regVal;
	StiDspHsBoard	*board;

	// pin value has been verified one layer above
	// and can take only two values (0,1)
	pin--;

	// drive CHn_RLY2 register
	regAddr = DSPHS_CH1_RLY2 + (pin*2);
	regVal = GetShadowedRegister(slot,regAddr);
	regVal &= ~(1<<9);
	ioStatus = WriteRegister(slot,regAddr,regVal);
	
	// drive _CTRL register
	regVal = GetShadowedRegister(slot,DSPHS_CTRL);
	regVal &= (~BOARD_RESET & ~(3<<2));
	regVal |= (1<<2)|(pin<<3);
	ioStatus &= WriteRegister(slot,DSPHS_CTRL,regVal);

	status = STISTATUS_OK;
	board = DspHsGetTestHeadBoard(slot);
	board->ShadowTmuConnection(pin,TRUE);

	return status;
}


STISTATUS DspHsTmuDisconnect(UINT slot)
{
	STISTATUS		status = STISTATUS_ERROR;
	ULONG			ioStatus;
	STEPREG			regVal;
	StiDspHsBoard	*board;

	// pin value has been verified one layer above
	// and can take only two values (0,1)

	// drive CHn_RLY2 registers
	regVal = GetShadowedRegister(slot,DSPHS_CH1_RLY2);
	regVal |= (1<<9);
	ioStatus = WriteRegister(slot,DSPHS_CH1_RLY2,regVal);
	regVal = GetShadowedRegister(slot,DSPHS_CH2_RLY2);

	regVal |= (1<<9);
	ioStatus &= WriteRegister(slot,DSPHS_CH2_RLY2,regVal);
	
	// drive _CTRL register
	regVal = GetShadowedRegister(slot,DSPHS_CTRL);
	regVal &= (~BOARD_RESET & ~(3<<2));
	ioStatus &= WriteRegister(slot,DSPHS_CTRL,regVal);

	status = STISTATUS_OK;
	// both channels are disconnected
	board = DspHsGetTestHeadBoard(slot);
	board->ShadowTmuConnection(0,FALSE);
	board->ShadowTmuConnection(1,FALSE);

	return status;
}


const STEPREG DCM_MEMCLK_DISABLE = (1<<3);
const STEPREG DCM_MEMCLK_SEL     = (1<<4);  // 0 selects user clock, 1 selects 33MHz system clock
const STEPREG DCM_RESET          = (1<<0);

// this routine expects burst mode capability on DIGHS
static void BurstMemoryClockSelect(UINT slot, BOOL select)
{
   STEPREG     memClkBit;

   memClkBit = (select == TRUE) ? DCM_MEMCLK_SEL : 0x0;

   // memory clock disable
	WriteRegister(slot, DSPHS_WFMC_DCM, memClkBit | DCM_MEMCLK_DISABLE);

   // assert reset line of wfmc fpga digital clock manager
   WriteRegister(slot, DSPHS_WFMC_DCM, memClkBit | DCM_MEMCLK_DISABLE | DCM_RESET);
	
   // deassert reset line
   WriteRegister(slot, DSPHS_WFMC_DCM, memClkBit | DCM_MEMCLK_DISABLE);

   WaituSec(90);

   // remove internal wfmc fpga digital clock manager reset
   WriteRegister(slot, DSPHS_WFMC_DCM, memClkBit);

}




//	DspHsReadData
//
//	Read Data from the channel memory
//  Notes:  
//	1.	Internal DDS reference clock will have been set by calling routine.
//	2.	slot argument will have been tested by calling routine.
//	3.  pin argument will have been tested and normalized to 1 or 2 by calling routine.
//
//

static STISTATUS DspHsReadBlock (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray
						)
{   // Uses peek
	STISTATUS	status = STISTATUS_ERROR;
	STEPREG		regValue;
	ULONG		chanInc,
				ioStatus;

	// translate pin
    pin--;
	
	// prepare to read only the low word
	chanInc = DSPHS_WFMC_CH2_OFFSET * pin;
	regValue = DSPHS_DMA_CPU_ENABLE | DSPHS_DMA_AUTOINC_LO;
    ioStatus = WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_L), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_H), regValue);
	
	// read data (need a pre-read)
	ClearPipeLine( slot, (chanInc + DSPHS_DMA_DATA_L));
	ioStatus &= ReadBlock (slot, (chanInc + DSPHS_DMA_DATA_L), numPoints, waveArray);

	// disable CPU access to the channel memory
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), DSPHS_DMA_CTRL_INIT);
	
	status=STISTATUS_OK;

    return status;
}

static STISTATUS DspHsReadBurst (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray
						)
{   // Uses SB2 burst transfer
	STISTATUS	status = STISTATUS_ERROR;
	STEPREG		regValue;
	ULONG		chanInc,
				ioStatus;

	// translate pin
    pin--;
	chanInc = DSPHS_WFMC_CH2_OFFSET * pin;

    // prepare to read only the low word
    regValue = DSPHS_DMA_BURST_READ_ENABLE | DSPHS_DMA_CPU_ENABLE | DSPHS_DMA_AUTOINC_LO;
    ioStatus = WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_L), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_H), regValue);
	
    // DMA controller transfer length
    regValue = (STEPREG) ((numPoints - 1) >> 16);
    ioStatus &= WriteRegister(slot, chanInc + DSPHS_BCNT_H, regValue);
    regValue = (STEPREG) ((numPoints - 1) & 0xffff);
    ioStatus &= WriteRegister(slot, chanInc + DSPHS_BCNT_L, regValue);
    // Burst length
    regValue = (STEPREG) ((numPoints - 1) >> 16);
    ioStatus &= WriteRegister(slot, DSPHS_BD_BCNT_H, regValue);
    regValue = (STEPREG) ((numPoints - 1) & 0xffff);
    ioStatus &= WriteRegister(slot, DSPHS_BD_BCNT_L, regValue);

	ioStatus &= ReadBurst (slot, (chanInc + DSPHS_DMA_DATA_L), numPoints, waveArray);

	// disable CPU access to the channel memory
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), DSPHS_DMA_CTRL_INIT);
	
    status=STISTATUS_OK;

    return status;
}

static STISTATUS DspHsReadBurstLoop (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray)
{
    STISTATUS status = STISTATUS_ERROR;
    ULONG point = startAddress;
    int blockSize;
    int pointsLeft = numPoints;
    USHORT* block = waveArray;
    // switch to local 33MHz clock
    BurstMemoryClockSelect(slot,TRUE);

    while (pointsLeft)
    {
        blockSize = min (pointsLeft, (int) MAX_BURST_SAMPLES);
        pointsLeft -= blockSize;
        status = DspHsReadBurst (slot, pin, point, blockSize, block);
        point += MAX_BURST_SAMPLES;
        block += blockSize;
    }

    // switch back to user's clock
    BurstMemoryClockSelect(slot,FALSE);
    return status;
}

BOOL DspHsGoodForBurst (UINT slot)
{
    BOOL burst = FALSE;
    if (GetBusType() == STEPBUS_2)
    {
        burst = TRUE;
        StiTestHeadBoard* testHeadBoard = GetTestHeadBoard(slot);
        if (testHeadBoard)
            if (testHeadBoard->GetInterfaceFPGARev() < 0x08)
                burst = FALSE;
        STEPREG wfcFpgaRev;
        ReadRegister (slot, DSPHS_WFMC_VER, &wfcFpgaRev);

        if (wfcFpgaRev < 0x08)
            burst = FALSE;
    }
    return burst;
}

STISTATUS DspHsReadData (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray
						)
{
	STISTATUS	status = STISTATUS_ERROR;
    if (DspHsGoodForBurst(slot))
        status = DspHsReadBurstLoop (slot, pin, startAddress, numPoints, waveArray);
    else
        status = DspHsReadBlock (slot, pin, startAddress, numPoints, waveArray);
    return status;
}
									 

//	DspHsLoadData
//
//	Write Data to the channel memory
//  Notes:  
//	1.	Internal DDS reference clock will have been set by calling routine.
//	2.	slot argument will have been tested by calling routine.
//	3.  pin argument will have been tested and normalized to 1 or 2 by calling routine.
//

static STISTATUS DspHsWriteBlock (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray
						)
{   // Uses poke
	STISTATUS	status = STISTATUS_ERROR;
	STEPREG		regValue;
	ULONG		chanInc,
				ioStatus;

	// translate pin
    pin--;
	
	// prepare to write only low word
	chanInc = DSPHS_WFMC_CH2_OFFSET * pin;
	regValue = DSPHS_DMA_CPU_ENABLE | DSPHS_DMA_AUTOINC_LO;
    ioStatus = WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_L), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_H), regValue);
	
	// clear holding register
	ioStatus &= WriteRegister ( slot, (chanInc + DSPHS_DMA_DATA_L), 0);
	ioStatus &= WriteBlock (slot, (chanInc + DSPHS_DMA_DATA_L), numPoints, waveArray, 0);

	// disable CPU access to the channel memory
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), DSPHS_DMA_CTRL_INIT);
	
	status=STISTATUS_OK;

    return status;
}

STISTATUS DspHsLoadData (
						 UINT slot,
						 UINT pin, 
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray,
						 UINT inc
						)
{
	STISTATUS	status = STISTATUS_ERROR;
    status = DspHsWriteBlock (slot, pin, startAddress, numPoints, waveArray);
    return status;
}


STISTATUS DspHsLoadMarker (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  )
{
	STISTATUS		status = STISTATUS_ERROR;
	ULONG			ioStatus=1,
					chanInc,
					i;
	USHORT			*waveformData,
					regValue;

	// translate pin
	pin--;
	
	// dynamically allocate and test storage pointers
	waveformData = new USHORT[numPoints];
	if (waveformData == NULL)
	{
		TraceDriver("DspHsLoadMarker() Memory Allocation Error");
		return status;
	}

	// prepare to read only the low word
	chanInc = DSPHS_WFMC_CH2_OFFSET * pin;
	regValue = DSPHS_DMA_CPU_ENABLE | DSPHS_DMA_AUTOINC_LO;
    ioStatus = WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_L), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_H), regValue);
	
	// read data (need a pre-read)
	ClearPipeLine( slot, (chanInc + DSPHS_DMA_DATA_L));
	ioStatus &= ReadBlock (slot, (chanInc + DSPHS_DMA_DATA_L), numPoints, waveformData);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_L), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_H), regValue);
	
	// auto increment DMA address on DATA LOW writes
	regValue = DSPHS_DMA_CPU_ENABLE | DSPHS_DMA_AUTOINC_LO;
    ioStatus = WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), regValue);

	for (i=0;i<numPoints;i++)
	{
		// write out DMA Data HIGH first, DMA Data LOW write will auto-increment address
		ioStatus &= WriteRegister(slot,(chanInc + DSPHS_DMA_DATA_H),(markerArray[i]&0x0001));
		ioStatus &= WriteRegister(slot,(chanInc + DSPHS_DMA_DATA_L),waveformData[i]);
	}

	// disable CPU access to the channel memory
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), DSPHS_DMA_CTRL_INIT);

	delete[] waveformData;

	status = STISTATUS_OK;

	return status;
}


// DspHsReadMarkerBlock -- Read Marker Bits using Block Read Mode
STISTATUS DspHsReadMarkerBlock (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  )
{
	STISTATUS		status = STISTATUS_ERROR;
	ULONG			ioStatus=1,
					chanInc;
	USHORT			regValue;

	// translate pin
	pin--;
	
	// prepare to read only the high word
	chanInc = DSPHS_WFMC_CH2_OFFSET * pin;
	regValue = DSPHS_DMA_CPU_ENABLE | DSPHS_DMA_AUTOINC_HI;
    ioStatus = WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_L), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_H), regValue);
	
	// read data (need a pre-read)
	ClearPipeLine( slot, (chanInc + DSPHS_DMA_DATA_H));
	ioStatus &= ReadBlock (slot, (chanInc + DSPHS_DMA_DATA_H), numPoints, markerArray);

	// disable CPU access to the channel memory
    ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), DSPHS_DMA_CTRL_INIT);

	status = STISTATUS_OK;

	return status;
}


// DspHsReadMarkerBurst -- Read Marker Bits using Burst Mode
STISTATUS DspHsReadMarkerBurst (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  )
{
	STISTATUS		status = STISTATUS_ERROR;
	ULONG			ioStatus=1,
					chanInc;
	USHORT			regValue;

	// translate pin
	pin--;
	
   BurstMemoryClockSelect(slot,TRUE);

	// prepare to read only the high word
	chanInc = DSPHS_WFMC_CH2_OFFSET * pin;
	regValue = DSPHS_DMA_BURST_READ_ENABLE | DSPHS_DMA_CPU_ENABLE | DSPHS_DMA_AUTOINC_HI;
   ioStatus = WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
   ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_L), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
   ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_ADDR_H), regValue);

    // DMA controller transfer length
   regValue = (STEPREG) ((numPoints - 1) >> 16);
   ioStatus &= WriteRegister(slot, chanInc + DSPHS_BCNT_H, regValue);
   regValue = (STEPREG) ((numPoints - 1) & 0xffff);
   ioStatus &= WriteRegister(slot, chanInc + DSPHS_BCNT_L, regValue);
   // Burst length
   regValue = (STEPREG) ((numPoints - 1) >> 16);
   ioStatus &= WriteRegister(slot, DSPHS_BD_BCNT_H, regValue);
   regValue = (STEPREG) ((numPoints - 1) & 0xffff);
   ioStatus &= WriteRegister(slot, DSPHS_BD_BCNT_L, regValue);
	
	ioStatus &= ReadBurst (slot, (chanInc + DSPHS_DMA_DATA_H), numPoints, markerArray);

	// disable CPU access to the channel memory
   ioStatus &= WriteRegister (slot, (chanInc + DSPHS_DMA_CTRL), DSPHS_DMA_CTRL_INIT);

   BurstMemoryClockSelect(slot,FALSE);
	status = STISTATUS_OK;

	return status;
}


// DspHsReadMarker -- Now Burst Read Ready
STISTATUS DspHsReadMarker (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  )
{
   STISTATUS	status = STISTATUS_ERROR;
   if (DspHsGoodForBurst(slot) && numPoints <= MAX_BURST_SAMPLES)
      status = DspHsReadMarkerBurst (slot, pin, startAddress, numPoints, markerArray);
   else
      status = DspHsReadMarkerBlock (slot, pin, startAddress, numPoints, markerArray);
   return status;
}



struct relayReg
{
	ULONG adr;
	USHORT const *pRly;
};
// These K numbers are directly correllated to the 912-0226-00
// schematic, Rev 1.0.
USHORT const DUT_RLY[16] =
{17,10,23,18,11,9,16,35,24,42,36,25,40,34,0,0};

USHORT const AC_RLY[16] =
{15,8,33,22,47,58,57,41,43,48,59,60,69,68,67,0};

USHORT const CH1_RLY1[16] =
{20,6,14,19,5,4,21,7,3,13,0,0,0,0,0,0};

USHORT const CH1_RLY2[16] =
{2,50,49,12,51,52,1,62,63,61,0,0,0,0,0,0};

USHORT const CH2_RLY1[16] =
{45,31,39,44,30,29,46,32,28,38,0,0,0,0,0,0};

USHORT const CH2_RLY2[16] =
{27,54,53,37,55,56,26,65,66,64,0,0,0,0,0,0};

const struct relayReg RLY_MAP[6]=
{
	{DSPHS_DUT_RLY,DUT_RLY},
	{DSPHS_ACBUS_RLY,AC_RLY},
	{DSPHS_CH1_RLY1,CH1_RLY1},
	{DSPHS_CH1_RLY2,CH1_RLY2},
	{DSPHS_CH2_RLY1,CH2_RLY1},
	{DSPHS_CH2_RLY2,CH2_RLY2}
};

STISTATUS DspHsRelay (UINT slot, BOOL open, UINT relay)
{
	STISTATUS		status=STISTATUS_ERROR;
	STEPREG			regVal;
	UINT			iMap,
					iRly,
					found;

	if (relay!=0)
	{
		found=0;
		for (iMap=0;(iMap<6)&&(!found);iMap++)
		{
			for (iRly=0;(iRly<16)&&(RLY_MAP[iMap].pRly[iRly]!=0);iRly++)
			{
				if (relay==RLY_MAP[iMap].pRly[iRly])
				{
					found=1;
					break;
				}
			}
		}
		iMap--;
		if (found)
		{
			ReadRegister(slot,RLY_MAP[iMap].adr,&regVal);
			if (open)
				regVal |= (1<<iRly);
			else
				regVal &= ~(1<<iRly);
			WriteRegister(slot,RLY_MAP[iMap].adr,regVal);
			status = STISTATUS_OK;
		}
	}
	return status;
	
}


STISTATUS DspHsCalForceLowToGnd (UINT slot, BOOL connect)
{
	STISTATUS		status=STISTATUS_ERROR;
	STEPREG			regVal;

	regVal = GetShadowedRegister(slot,DSPHS_ACBUS_RLY);
	if (connect)
		regVal &= ~(1<<14);
	else
		regVal |= (1<<14); 
	WriteRegister(slot,DSPHS_ACBUS_RLY,regVal);
	status = STISTATUS_OK;
	
	return status;
	
}

