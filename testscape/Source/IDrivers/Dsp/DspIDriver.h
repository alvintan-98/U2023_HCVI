/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DspIDriver_H
#define DspIDriver_H

#include "../GIDrivers.h"
#include "DspBoard.h"



//-----------------------------------------------------------------------------
// Dsp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// DSP base board register map.

#define DSP_BD_ID				    0x0000
#define DSP_BD_PPROM				0x0001
#define DSP_BD_IRQ_EN				0x0002
#define DSP_BD_IRQ					0x0003
#define DSP_BD_BCNT_H		        0x004 // burst count high
#define DSP_BD_BCNT_L		        0x005 // burst count low

#define DSP_CONTROL					0x0008
#define DSP_SYN_DIR					0x0009
#define DSP_WFMC_CNFG				0x000A
#define DSP_WFMC_CNFG_DATA			0x000B
#define DSP_WFMC_WAIT				0x000C
#define DSP_PLL_CNFG				0x000D
//DSP BIF Address Space
#define DSP_DDS_A_FUD				0x0040
#define DSP_DDS_A_SND				0x0041
#define DSP_DDS_B_FUD				0x0042
#define DSP_DDS_B_SND				0x0043
#define DSP_DDS_P_FUD				0x0044
#define DSP_DDS_P_SND				0x0045
#define DSP_DUT_RLY					0x0046
#define DSP_ABUS_RLY				0x0047
#define DSP_CBUS_RLY				0x0048

#define DSP_NUM_CHANNELS	2

#define	DSP_CHANNEL_REG_BASE		0x0080
#define	DSP_CHANNEL_REG_INC			0x0040

// DSP CH_A Address Space
#define DSP_CLK_SEL_A				0x0080
#define	DSP_DMA_CTRL_A				0x0081
#define DSP_DMA_ADDR_L_A			0x0082
#define DSP_DMA_ADDR_H_A			0x0083
#define DSP_DMA_DATA_L_A			0x0084
#define DSP_DMA_DATA_H_A			0x0085
#define DSP_SYN_CTRL_A				0x0086
// DSP CH_B Address Space
#define DSP_CLK_SEL_B				0x00C0
#define	DSP_DMA_CTRL_B				0x00C1
#define DSP_DMA_ADDR_L_B			0x00C2
#define DSP_DMA_ADDR_H_B			0x00C3
#define DSP_DMA_DATA_L_B			0x00C4
#define DSP_DMA_DATA_H_B			0x00C5
#define DSP_SYN_CTRL_B				0x00C6




#define	DSP_CHAN_A	0
#define DSP_CHAN_B	1

#define DSP_MEM_SIZE	(512*1024)		// 512K


C_DRIVER_API IDRIVERS_API STISTATUS DspBoardInit (UINT slot);

////////////////////////////////////////////
// DSP Registers Definition
////////////////////////////////////////////

// Addr: 0x000, DSP_BR_ID	Board ID Register

// Addr: 0x001, DSP_BD_PROM	Board EEPROM Register

// Addr: 0x002, DSP_BD_IRQ_EN	Board Interrupt Enable Register

#define DSP_CHA_INT_DISABLE				0x0000
#define DSP_CHB_INT_DISABLE				0x0000
#define DSP_CHA_INT_ENABLE				0x0002
#define DSP_CHB_INT_ENABLE				0x0004

#define DSP_IRQ_EN_INIT					0x0000

// Addr: 0x003, DSP_BR_IRQ	Board Interrupt Register

#define DSP_BD_INT						0x0001
#define DSP_BD_CHA_INT					0x0002
#define DSP_BD_CHB_INT					0x0004

// Addr: 0x008, DSP_CONTROL	 DSP Control Register

#define DSP_RESET						0x0100
#define DSP_RLY_ENABLE					0x0001

// Addr: 0x009, DSP_SYNCBUS_CONTROL	

#define DSP_SYNCBUS_LINE1				0x0001
#define DSP_SYNCBUS_LINE2				0x0002
#define DSP_SYNCBUS_LINE3				0x0004
#define DSP_SYNCBUS_LINE4				0x0008
#define DSP_SYNCBUS_LINE5				0x0010
#define DSP_SYNCBUS_LINE6				0x0020
#define DSP_SYNCBUS_LINE7				0x0040
#define DSP_SYNCBUS_LINE8				0x0080

#define	DSP_SYN_DIR_INIT						0

// Addr: 0x000A, DSP_WFMC_CNFG				
#define DSP_WFMC_SELECT_MAP						0x0001
#define DSP_WFMC_READ_ENABLE					0x0002
#define DSP_WFMC_SELECT_CHA						0x0004
#define DSP_WFMC_SELECT_CHB						0x0008

#define DSP_WFMC_CNFG_INIT						0x0000
	
// Addr: 0x000B, DSP_WFMC_CNFG_DATA			
#define DSP_WFMC_CNFG_DATA_MASK					0x00ff
	
// Addr: 0x000C, DSP_WFMC_WAIT	

#define DSP_WFMC_WAIT_MASK						0x001f			
//#define DSP_WFMC_WAIT_INIT						0x000A			
#define DSP_WFMC_WAIT_INIT						0x000C // more delay for AWG			

// Addr: 0x000D, DSP_PLL_CNFG	

#define DSP_PLL_DATA							0x0001		
#define DSP_PLL_CLOCK							0x0002		
#define DSP_PLL_LATCH_ENABLE					0x0004
#define	DSP_PLL_LOCK_DETECT						0x0100		

#define DSP_PLL_INIT							0x0000		

//DSP BIF Address Space

// Addr: 0x040, DSP_DDS_A_FUD				
// Addr: 0x042, DSP_DDS_B_FUD				
// Addr: 0x044, DSP_DDS_P_FUD				
#define DSP_DDS_FUD_ENABLE					0x0001
	
// Addr: 0x041, DSP_DDS_A_SND				
// Addr: 0x043, DSP_DDS_B_SND				
// Addr: 0x045, DSP_PCLK_SND				
#define DSP_DDS_CSND_MASK					0xff00
#define DSP_DDS_SND_SHIFT					8
	
// Addr: 0x0046, DSP_DUT_RLY					
#define DSP_DUT_CONNECT_CHA_P				0x0001
#define DSP_DUT_CONNECT_CHA_M				0x0002
#define DSP_DUT_CONNECT_CHB_P				0x0004
#define DSP_DUT_CONNECT_CHB_M				0x0008
#define DSP_PCLK_SQUA_WAVE						0x0010
#define DSP_PCLK_SINE_WAVE						0x0020

#define DSP_DUT_RLY_INIT						0x003f
	
// Addr: 0x047, DSP_ABUS_RLY			
#define DSP_ABUS_CONNECT_CHA_P				0x0001
#define DSP_ABUS_CONNECT_CHA_M				0x0002
#define DSP_ABUS_CONNECT_CHB_P				0x0004
#define DSP_ABUS_CONNECT_CHB_M				0x0008

#define DSP_ABUS_RLY_INIT						0x000f
	
// Addr: 0x048, DSP_CBUS_RLY				
#define DSP_CAL_FORCE_HI_CONNECT_CHA_P		0x0001
#define DSP_CAL_FORCE_HI_CONNECT_CHA_M		0x0002
#define DSP_CAL_FORCE_HI_CONNECT_CHB_P		0x0004
#define DSP_CAL_FORCE_HI_CONNECT_CHB_M		0x0008
#define DSP_CAL_FORCE_LO_CONNECT_CHA_M		0x0010
#define DSP_CAL_FORCE_LO_CONNECT_CHB_M		0x0020
#define DSP_CAL_FORCE_LO_CONNECT_GND	 	0x0040

#define DSP_CBUS_RLY_INIT						0x007f
	

// DSP CH_A Address Space
// Addr:  0x0080/0x00C0,	DSP_CLK_SEL_A/B	
#define	DSP_SEL_SCB_CLK							0x0
#define	DSP_SEL_DDS_A_CLK						0x1
#define	DSP_SEL_DDS_B_CLK						0x2
#define	DSP_SEL_SYN_CLK1						0x8
#define	DSP_SEL_SYN_CLK2						0x9
#define	DSP_SEL_SYN_CLK3						0xA
#define	DSP_SEL_SYN_CLK4						0xB
#define	DSP_SEL_SYN_CLK5						0xC
#define	DSP_SEL_SYN_CLK6						0xD
#define	DSP_SEL_SYN_CLK7						0xE
#define	DSP_SEL_SYN_CLK8						0xF

#define DSP_CLK_SEL_INIT						0

// Addr:  0x0081/0x00C1,	DSP_DMA_CTRL_A/B
#define DSP_DMA_CPU_ENABLE						0x0001
#define DSP_DMA_AUTOINC_LO						0x0002
#define DSP_DMA_AUTOINC_HI						0x0004

#define	DSP_DMA_CTRL_INIT						0

// Addr:  0x0082/0x00C2,	DSP_DMA_ADDR_H_A/B

#define DSP_DMA_ADDR_HI_INIT					0
// Addr:  0x0083/0x00C3,	DSP_DMA_ADDR_L_A/B
#define DSP_DMA_ADDR_LO_INIT					0
// Addr:  0x0084/0x00C4,	DSP_DMA_DATA_H_A/B
#define DSP_DMA_DATA_HI_INIT					0
// Addr:  0x0085/0x00C5,	DSP_DMA_DATA_L_A/B
#define DSP_DMA_DATA_HI_INIT					0
// Addr:  0x0086/0x00C6,	DSP_SYN_CTRL_A/B	


////////////////////////////////////////////////////////////
// DSP Driver Functions
////////////////////////////////////////////////////////////


#ifdef __cplusplus
extern StiDspBoard* DspGetTestHeadBoard (UINT slot);
#endif

C_DRIVER_API IDRIVERS_API STISTATUS DspBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS DspDutConnect (	UINT   slot,
                                UINT   pin,
								DSP_CONNECTIONTYPE	connect);

C_DRIVER_API IDRIVERS_API STISTATUS DspAbusConnect (	UINT   slot,
                                UINT   pin,
								DSP_CONNECTIONTYPE	connect);

C_DRIVER_API IDRIVERS_API STISTATUS DspDutConnect (	UINT   slot,
                                UINT   pin,
								DSP_CONNECTIONTYPE	connect);

C_DRIVER_API IDRIVERS_API STISTATUS DspCalBusConnect (	UINT   slot,
                                UINT   pin,
								DSP_CALBUSCONNECTION	connect);

C_DRIVER_API IDRIVERS_API STISTATUS DspDisconnect (UINT   slot,
								UINT   pin);

C_DRIVER_API IDRIVERS_API STISTATUS DspSetPClock (	UINT   slot,
								UINT   pin,
								double			freq,
								DSP_PCLOCKMODE	mode);

C_DRIVER_API IDRIVERS_API STISTATUS DspSetClock  (  UINT   slot,
			                     UINT   pin,
								 DSP_CLOCKSELECT,
								 double freq);

C_DRIVER_API IDRIVERS_API STISTATUS DSPSetPClock (UINT			slot,
								double			freq,
								DSP_PCLOCKMODE	mode);

C_DRIVER_API IDRIVERS_API STISTATUS DspSetDDS  (	UINT			slot,
								DSP_DDSTYPE		dds,
								double freq);


C_DRIVER_API IDRIVERS_API STISTATUS DspSelectClock (	UINT   slot,
									UINT   pin,
									DSP_CLOCKSELECT clock);


C_DRIVER_API IDRIVERS_API STISTATUS DspReadData (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 USHORT	*waveArray);

C_DRIVER_API IDRIVERS_API STISTATUS DspLoadData (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 USHORT	*waveArray,
								 ULONG	inc);

C_DRIVER_API IDRIVERS_API STISTATUS DspSetMarker (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 DSP_MARKERTYPE markerType,
								 USHORT  markerData);

C_DRIVER_API IDRIVERS_API STISTATUS DspLoadMarker (	UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 DSP_MARKERTYPE markerType,
                                 USHORT	*markerBit1,
                                 USHORT	*markerBit2);

C_DRIVER_API IDRIVERS_API STISTATUS DspCalBusConnect (	UINT   slot,
								    UINT   pin,
									DSP_CALBUSCONNECTION connect);

// SPR 120219:  Some function prototypes have been moved to DspIDriver.cpp

C_DRIVER_API IDRIVERS_API STISTATUS DspSyncBusMasterEnable(  UINT   slot,
										  UINT   pin,
										  SYNCBUS_LINE line);

C_DRIVER_API IDRIVERS_API STISTATUS DspSyncBusMasterDisable(  UINT   slot,
										  UINT   pin,
										  SYNCBUS_LINE line);


#endif			// DspIDriver_H


