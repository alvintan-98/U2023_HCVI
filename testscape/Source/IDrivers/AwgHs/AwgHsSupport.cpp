/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

/* 
  This instrument driver provides the interface to components
  common to both the high speed digitizer (DIGHS) and the
  high speed synthesizer (AWGHS).

  Included Common Subsystems:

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
#include "AwgHsSupport.h"
#include "AwgHsRegisterMap.h"
#include "GAwgHs.h"

#include "TraceMessage.h"
#include "MSVSDefs.h"

//-----------------------------------------------------------------------------
// Primative level functions.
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


struct _conn
{
	STEPREG dutRelayBits[AWGHS_PINS];
	STEPREG acRelayBits[AWGHS_PINS];
	STEPREG offRefBits[AWGHS_PINS];
};

static const struct _conn CONN_2_RELAY_BIT_MAP[AWGHS_CONN_LAST_ENUM]= 
{	
	{{DUT_A_P(1),DUT_A_P(2)},{0,0},{DUT_A_REF(1),DUT_A_REF(2)}},		//AWGHS_CONN_DUT_SE_P_A
	{{DUT_A_N(1),DUT_A_N(2)},{0,0},{DUT_A_REF(1),DUT_A_REF(2)}},		//AWGHS_CONN_DUT_SE_N_A
	{{DUT_A_DIFF(1),DUT_A_DIFF(2)},{0,0},{DUT_A_REF(1),DUT_A_REF(2)}},	//AWGHS_CONN_DUT_DIFF_A
	{{DUT_B_P(1),DUT_B_P(2)},{0,0},{DUT_B_REF(1),DUT_B_REF(2)}},		//AWGHS_CONN_DUT_SE_P_B
	{{DUT_B_N(1),DUT_B_N(2)},{0,0},{DUT_B_REF(1),DUT_B_REF(2)}},		//AWGHS_CONN_DUT_SE_N_B
	{{DUT_B_DIFF(1),DUT_B_DIFF(2)},{0,0},{DUT_B_REF(1),DUT_B_REF(2)}},	//AWGHS_CONN_DUT_DIFF_B
	{{0,0},{AC_ABUS_CH_P(1),AC_ABUS_CH_P(2)},{0,0}},					//AWGHS_CONN_ABUS_SE_P
	{{0,0},{AC_ABUS_CH_N(1),AC_ABUS_CH_N(2)},{0,0}},					//AWGHS_CONN_ABUS_SE_N
	{{0,0},{AC_ABUS_CH_DIFF(1),AC_ABUS_CH_DIFF(2)},{0,0}},				//AWGHS_CONN_ABUS_DIFF
	{{0,0},{AC_CFHI_CH_P(1),AC_CFHI_CH_P(2)},{0,0}},					//AWGHS_CONN_CF_SE_P
	{{0,0},{AC_CFHI_CH_N(1),AC_CFHI_CH_N(2)},{0,0}},					//AWGHS_CONN_CF_SE_N
	{{0,0},{AC_CBUS_DIFF(1),AC_CBUS_DIFF(2)},{0,0}},					//AWGHS_CONN_CF_DIFF
	{{CH_SYS_COAX,CH_SYS_COAX},{0,0},{0,0}},							//AWGHS_CONN_COAX_SYS
	{{CH_USR_COAX,CH_USR_COAX},{0,0},{0,0}},							//AWGHS_CONN_COAX_USR
	{{0,0},{0,0},{0,0}},												//AWGHS_CONN_NONE
};

const UINT OPPOSITE_PIN[2] = {AWGHS_CHAN_2,AWGHS_CHAN_1};
const ULONG AWGHS_CHANNEL_RELAY[2] = {AWGHS_CH1_RLY,AWGHS_CH2_RLY};
const STEPREG DUT_CHAN_MASK		= 0x007F;
const STEPREG DUT_REG_MASK		= 0x3FFF;
const STEPREG DUT_CHAN_SHIFT	= 0x0007;
const STEPREG ACBUS_REG_MASK	= 0x7FFF;
const STEPREG AC_CHAN_SHIFT		= 0x0002;
const STEPREG CH_FLT_RNG_MASK	= 0x03FF;
const STEPREG CH_COAX_MASK		= (CH_SYS_COAX | CH_USR_COAX);
const STEPREG CH_OFFSET_MASK	= (CH_INT_OFF_REF | CH_EXT_OFF_REF);
const STEPREG COAX_MAP[2]		= {CH_SYS_COAX, (CH_SYS_COAX|CH_USR_COAX)};


#define DUT_CHAN_MASK(p)		(0x007F << ((p-1)*7))
#define ACBUS_MASK(p)			(0x0003 << ((p-1)*2))
#define ABUS_MASK(p)			(0x0030 << ((p-1)*2))
#define CBUS_MASK(p)			(0x0300 << ((p-1)*2))
#define CBUS_CH_MASK			0x7F00

static void DdsConfig(UINT slot)
{
	UINT			index;
    
    /* write out all four configuration commands */
    for (index=0;index<4;index++)
    {
	    WriteRegister(slot,AWGHS_DDS_DATA2,DDS_CMDS[index].cmd);
	    WriteRegister(slot,AWGHS_DDS_INST,DDS_CMDS[index].addr);
	    /* observations indicate a delay is necessary after address write */
	    WaituSec(50);
    }
}


void AhsDdsSetFrequency(UINT slot, double frequency)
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
    WriteRegister(slot,AWGHS_DDS_DATA1,(STEPREG) ddsReg1);
    WriteRegister(slot,AWGHS_DDS_DATA2,(STEPREG) ddsReg2);    		
	WaituSec(10);
    WriteRegister(slot,AWGHS_DDS_INST,DDS_INST_WORD);
}

// set up backplane and WFMC and syncbus connection
void AhsSyncBusDirectionControl (  
							   UINT slot, 
							   UINT line,
							   UINT direction,
							   UINT control
							  )
{
	STEPREG		regValue,
				mask,
				shift,
				busLineBit;


	// bits in this register are ACTIVE HIGH
	shift = direction + (STEPREG) line;
	mask = ~(1<<shift);
	busLineBit = (control<<shift);

	// First program the backplane transceiver direction control register

	// read the current state of the syncbus xcvr direction 
	regValue = GetShadowedRegister (slot, AWGHS_SYN_DIR);

	// clear bit in register using mask
	regValue &= mask;
	// set the bit corresponding to syncbus line
	regValue |= busLineBit;
	WriteRegister (slot, AWGHS_SYN_DIR, regValue);

	// Program the WFMC syncbus control register
	// read the current state of the SyncBus Control reg first
	regValue = GetShadowedRegister(slot, AWGHS_SYN_CTRL);

	// clear bit in register using mask
	regValue &= mask;
	// set the bit corresponding to syncbus line
	regValue |= busLineBit;
	WriteRegister (slot, AWGHS_SYN_CTRL, regValue);

}



static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_AWGHS);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}


StiAwgHsBoard* AhsGetTestHeadBoard (UINT slot)
{
    StiAwgHsBoard* testHeadBoard = NULL;
    
	testHeadBoard = (StiAwgHsBoard*) GetTestHeadBoard (slot, TH_SLOT_AWGHS);
    //if (testHeadBoard == NULL)
    //    testHeadBoard = (StiAwgHsBoard*) GetTestHeadBoard (slot, TH_SLOT_WSS2A);

    return testHeadBoard;
}



///////////////////////////////////////
// exported functions
///////////////////////////////////////

void AhsConfigSciteq1618 (UINT slot, AWGHS_PLLDEV device, UINT ndiv, UINT rdiv)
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

void AhsBoardInit (UINT slot)
{
	int				count1 = 24, // divide by 25 (set to N-1)
					count2 = 7;  // divide by 8  (set to N-1)
	STEPREG			regVal,
					sclkDisInit;

	// issue a board reset, disable relay driver registers
	// and wait 5 milliseconds
	WriteRegister(slot,AWGHS_CTRL,BOARD_RESET);
	WaituSec(5000);

	// write RELAY registers with default conditions
	WriteRegister(slot,AWGHS_DUT_RLY,ALL_BITS);
	WriteRegister(slot,AWGHS_ACBUS_RLY,(ALL_BITS& ACBUS_REG_MASK));
	WriteRegister(slot,AWGHS_CH1_RLY,ALL_BITS);
	WriteRegister(slot,AWGHS_CH2_RLY,ALL_BITS);

	// now enable all relay driver registers
	WriteRegister(slot,AWGHS_CTRL,RELAY_ENABLE);

    // Get Sample Clock Disable Init Bit
	ReadRegister(slot, AWGHS_WFMC_DCM, &regVal);
	sclkDisInit = regVal & 0x0004;

	// Keep state of Sample Clock Disable Init bit while disabling WFMC 
	// internal sample clock and resetting DLL 
	regVal = sclkDisInit | 0x0003;
	WriteRegister(slot, AWGHS_WFMC_DCM, regVal);

    // Pulse DDS Reset Before Configuring DDS/ Programming Counters
	ReadRegister(slot, AWGHS_CLKGEN_CTRL, &regVal);
	regVal |= 0x0040;
	WriteRegister(slot, AWGHS_CLKGEN_CTRL, regVal);
	regVal &= 0xFFBF;
	WriteRegister(slot, AWGHS_CLKGEN_CTRL, regVal);

	// new divider register definition for Rev 2+
	count1 = 3;		// SAW Divider, (bits {4..0}, 100MHz) (Value - 1)
	count2 = 11;	// ADC Divider, (bits {9..5}, 62.5MHz-79MHz) (Value - 1)
	
	// configure the Sciteq 1618 PLLs
	AhsConfigSciteq1618 (slot,AWGHS_PLLDEV_DDS,10,0);
	AhsConfigSciteq1618 (slot,AWGHS_PLLDEV_ADC,4,0);

	// configure AD9857 DDS
	DdsConfig(slot);

	// Reset Waveform Memory Controller for each channel
	WriteRegister (slot,  AWGHS_WF_CTRL(AWGHS_CHAN_1), 0);
	WriteRegister (slot,  AWGHS_WF_CTRL(AWGHS_CHAN_2), 0);
    
    // set clock dividers to default
	WriteRegister(slot,AWGHS_PLL_DIV,(count1<<0)|(count2<<5));
}


void AhsConnect (UINT slot, UINT pin, UINT connect)
{
	STEPREG			bits,
					offsetRefMask,
					unaffectedBits,
					mask,
					regVal;
	UINT			index;


	// recursively connect both channels if requested
	if (pin == AWGHS_CHAN_DUAL)
	{
		AhsConnect (slot, AWGHS_CHAN_1, connect);
		AhsConnect (slot, AWGHS_CHAN_2, connect);
		return;
	}

	offsetRefMask = (DUT_A_REF(pin) | DUT_B_REF(pin) | DUT_REF_GND(pin));
	// if DUT or Analog Bus
	if (connect < AWGHS_CONN_CF_SE_P || connect == AWGHS_CONN_NONE)
	{
		// work out DUT register
		// bits are active low on read, make active high
		regVal = ~GetShadowedRegister(slot,AWGHS_DUT_RLY);
		mask = DUT_CHAN_MASK<<((OPPOSITE_PIN[pin-1]-1)*DUT_CHAN_SHIFT);
		unaffectedBits = regVal & (mask | offsetRefMask);

		bits = ~(unaffectedBits | CONN_2_RELAY_BIT_MAP[connect].dutRelayBits[pin-1]);
		regVal = bits & DUT_REG_MASK;
		WriteRegister(slot,AWGHS_DUT_RLY,regVal);

		// work out ACBUS register
		regVal = ~GetShadowedRegister(slot,AWGHS_ACBUS_RLY);
		mask = CBUS_CH_MASK | ACBUS_MASK(OPPOSITE_PIN[pin-1]) | ABUS_MASK(OPPOSITE_PIN[pin-1]);
		
		unaffectedBits = regVal & mask;
		bits = ~(unaffectedBits | CONN_2_RELAY_BIT_MAP[connect].acRelayBits[pin-1]); 
		regVal = bits & ACBUS_REG_MASK;
		WriteRegister(slot,AWGHS_ACBUS_RLY,regVal);

		// keep range, filter, offset settings; disconnect all COAX relays
		if (connect == AWGHS_CONN_NONE)
		{
			regVal = ~GetShadowedRegister(slot,AWGHS_CHANNEL_RELAY[pin-1]);
			mask = ~(CH_SYS_COAX | CH_USR_COAX);
			regVal &= mask;
			WriteRegister(slot,AWGHS_CHANNEL_RELAY[pin-1],~regVal);
		}

	}
	// else CAL bus, only allow one channel on CAL bus.
	else if (connect < AWGHS_CONN_COAX_SYS)
	{
		// write out Cal bus relay bits
		regVal = ~GetShadowedRegister(slot,AWGHS_ACBUS_RLY);
		mask = ACBUS_MASK(OPPOSITE_PIN[pin-1]) | ABUS_MASK(OPPOSITE_PIN[pin-1]); 
		unaffectedBits = regVal & mask;
		bits = ~(unaffectedBits | CONN_2_RELAY_BIT_MAP[connect].acRelayBits[pin-1]);
		regVal = bits & ACBUS_REG_MASK;
		WriteRegister(slot,AWGHS_ACBUS_RLY,regVal);
	}
	// if COAX
	if (connect == AWGHS_CONN_COAX_SYS || connect == AWGHS_CONN_COAX_USR)
	{
		index = connect - AWGHS_CONN_COAX_SYS;
		regVal = GetShadowedRegister(slot,AWGHS_CHANNEL_RELAY[pin-1]);
		regVal &= ~COAX_MAP[index];
		WriteRegister(slot,AWGHS_CHANNEL_RELAY[pin-1],regVal);
	}
}


void AhsSetOffsetReference (UINT slot, UINT pin, UINT reference)
{
	STEPREG			regVal,
					mask,
					unaffectedBits,
					chanBitsMask,
					dutRegBits,
					chRegBits;
	BOOL			affectChange=TRUE;
	
	// work with DUT Relay bits active high
	regVal = ~GetShadowedRegister(slot,AWGHS_DUT_RLY);
	// get opposite channel mask
	mask = DUT_CHAN_MASK<<((OPPOSITE_PIN[pin-1]-1)*DUT_CHAN_SHIFT);
	// get this channel's bit mask
	chanBitsMask = (DUT_A_DIFF(pin) | DUT_B_DIFF(pin));
	unaffectedBits = regVal & (mask | chanBitsMask);

	// work with Channel relay bits, active high
	regVal = ~GetShadowedRegister(slot,AWGHS_CHAN_RLY(pin));
	mask = regVal & (CH_FLT_RNG_MASK | CH_COAX_MASK);
	 
	switch (reference)
	{
	case AWGHS_OFFSET_REF_LOCAL:
		dutRegBits = ~unaffectedBits;
		chRegBits = ~(mask | CH_INT_OFF_REF);
		break;
	case AWGHS_OFFSET_REF_DUT_A:
		dutRegBits = ~(unaffectedBits | DUT_A_REF(pin));
		chRegBits = ~(mask | CH_EXT_OFF_REF);
		break;
	case AWGHS_OFFSET_REF_DUT_B:
		dutRegBits = ~(unaffectedBits | DUT_B_REF(pin));
		chRegBits = ~(mask | CH_EXT_OFF_REF);
		break;
	case AWGHS_OFFSET_REF_GND:
		dutRegBits = ~(unaffectedBits | DUT_REF_GND(pin));
		chRegBits = ~(mask); // Ground connection is no longer found through external ref. connection
		break;
	case AWGHS_OFFSET_REF_NONE:
		dutRegBits = ~unaffectedBits;
		chRegBits = ~(mask);
		break;
	default:
		affectChange = FALSE;
		break;
	}

	if (affectChange)
	{
		WriteRegister(slot,AWGHS_DUT_RLY,dutRegBits);
		WriteRegister(slot,AWGHS_CHAN_RLY(pin),chRegBits);
	}
}





//	AhsReadData
//
//	Read Data from the channel memory
//  Notes:  
//	1.	Internal DDS reference clock will have been set by calling routine.
//	2.	slot argument will have been tested by calling routine.
//	3.  pin argument will have been tested and normalized to 1 or 2 by calling routine.
//
//

void AhsReadData (
				  UINT    slot,
				  UINT    pin,
				  ULONG	  startAddress,
				  ULONG	  numPoints,
				  USHORT  *waveArray
				 )
{
	STEPREG		regValue;

	// prepare to read only the low word
	regValue = AWGHS_DMA_CPU_ENABLE | AWGHS_DMA_AUTOINC_LO;
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, AWGHS_DMA_ADDR_L(pin), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    WriteRegister (slot, AWGHS_DMA_ADDR_H(pin), regValue);
	
	// read data (need a pre-read)
	ClearPipeLine( slot, AWGHS_DMA_DATA_L(pin));
	ReadBlock (slot, AWGHS_DMA_DATA_L(pin), numPoints, waveArray);

	// disable CPU access to the channel memory
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), AWGHS_DMA_CTRL_INIT);

}
									 

//	AhsLoadData
//
//	Write Data to the channel memory
//  Notes:  
//	1.	Internal DDS reference clock will have been set by calling routine.
//	2.	slot argument will have been tested by calling routine.
//	3.  pin argument will have been tested and normalized to 1 or 2 by calling routine.
//

void AhsLoadData (UINT slot,UINT pin, ULONG startAddress,ULONG numPoints,USHORT *waveArray,UINT inc)
{
	STEPREG		regValue;
	
	// prepare to write only low word
	regValue = AWGHS_DMA_CPU_ENABLE | AWGHS_DMA_AUTOINC_LO;
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, AWGHS_DMA_ADDR_L(pin), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    WriteRegister (slot, AWGHS_DMA_ADDR_H(pin), regValue);
	
	// write the block
	WriteBlock (slot, AWGHS_DMA_DATA_L(pin), numPoints, waveArray, inc);

	// disable CPU access to the channel memory
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), AWGHS_DMA_CTRL_INIT);
}


void AhsLoadMarker (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *markerArray)
{
	ULONG			i;
	USHORT			*waveformData,
					regValue;

	
	// dynamically allocate and test storage pointers
	waveformData = new USHORT[numPoints];
	if (waveformData == NULL)
	{
		TraceDriver("AhsLoadMarker() Memory Allocation Error");
		return;
	}

	// prepare to read only the low word
	regValue = AWGHS_DMA_CPU_ENABLE | AWGHS_DMA_AUTOINC_LO;
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, AWGHS_DMA_ADDR_L(pin), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    WriteRegister (slot, AWGHS_DMA_ADDR_H(pin), regValue);
	
	// read data (need a pre-read)
	ClearPipeLine( slot, AWGHS_DMA_DATA_L(pin));
	ReadBlock (slot, AWGHS_DMA_DATA_L(pin), numPoints, waveformData);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
    WriteRegister (slot, AWGHS_DMA_ADDR_L(pin), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    WriteRegister (slot, AWGHS_DMA_ADDR_H(pin), regValue);
	
	// auto increment DMA address on DATA LOW writes
	regValue = AWGHS_DMA_CPU_ENABLE | AWGHS_DMA_AUTOINC_LO;
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), regValue);

	for (i=0;i<numPoints;i++)
	{
		// write out DMA Data HIGH first, DMA Data LOW write will auto-increment address
		WriteRegister(slot,AWGHS_DMA_DATA_H(pin),(markerArray[i]&0x0001));
		WriteRegister(slot,AWGHS_DMA_DATA_L(pin),waveformData[i]);
	}

	// disable CPU access to the channel memory
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), AWGHS_DMA_CTRL_INIT);

	delete[] waveformData;
}



void AhsReadMarker (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *markerArray)
{
	USHORT	regValue;

	// prepare to read only the high word
	regValue = AWGHS_DMA_CPU_ENABLE | AWGHS_DMA_AUTOINC_HI;
	WriteRegister (slot, AWGHS_DMA_CTRL(pin), regValue);

	// set-up data address
	regValue = (STEPREG)(startAddress & 0xffff);
	WriteRegister (slot, AWGHS_DMA_ADDR_L(pin), regValue);
	regValue = (STEPREG)(startAddress >> 16) & 0xffff;
    WriteRegister (slot, AWGHS_DMA_ADDR_H(pin), regValue);
	
	// read data (need a pre-read)
	ClearPipeLine( slot, AWGHS_DMA_DATA_H(pin));
	ReadBlock (slot, AWGHS_DMA_DATA_H(pin), numPoints, markerArray);

	// disable CPU access to the channel memory
    WriteRegister (slot, AWGHS_DMA_CTRL(pin), AWGHS_DMA_CTRL_INIT);
}



void AhsCalForceLowToGnd (UINT slot, BOOL connect)
{
	STEPREG			regVal;

	regVal = GetShadowedRegister(slot,AWGHS_ACBUS_RLY);
	if (connect)
		regVal &= ~(1<<14);
	else
		regVal |= (1<<14); 
	WriteRegister(slot,AWGHS_ACBUS_RLY,(regVal & ACBUS_REG_MASK));
}

