/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DspHsIDriver_H
#define DspHsIDriver_H

#include "DspHsBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// DSPHS primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// 4 memory devices * 2^(19 address lines in use)
#define DSPHS_MEM_SIZE		(4*(1<<19))	// 2M
#define DSPHS_NUM_CHANNELS	2

// address map
// StepBus Interface Low:		0x000 - 0x03F
// StepBus Interface Hi:		0x040 - 0x07F
// High Speed Serial Bus:		0x080 - 0x0FF
// Waveform Memory Ctrlr:		0x100 - 0x1FF

// DSPHS board register map.
// StepBus Interface Address Space
#define DSPHS_BD_ID			0x000 // board ID 
#define DSPHS_BD_PROM		0x001 // ID PROM access 
#define DSPHS_BD_IRQEN		0x002 // enable board interrupts
#define DSPHS_BD_IRQ		0x003 // board interrupt readback
#define DSPHS_BD_BCNT_H		0x004 // burst count high
#define DSPHS_BD_BCNT_L		0x005 // burst count low

#define DSPHS_CTRL			0x008 // board level control
#define DSPHS_SYN_DIR		0x009 // Sync bus transceiver control 
#define DSPHS_CLKGEN_CTRL	0x00A // clock generation circuit control
#define DSPHS_DDS_REF_PLL	0x00B // 1GHz DDS reference PLL config
#define DSPHS_DDS_INST		0x00C // AD9857 DDS Instruction
#define DSPHS_DDS_DATA1		0x00D // AD9857 DDS data register 1
#define DSPHS_DDS_DATA2		0x00E // AD9857 DDS data register 2
#define DSPHS_PLL_DIV		0x00F // PLL divider register
#define DSPHS_ADC_CLK_PLL	0x010 // Internal ADC clock PLL config

#define DSPHS_DUT_RLY		0x040 // relay ctl DUT I/O connect
#define DSPHS_ACBUS_RLY		0x041 // relay ctl analog/cal bus connect
#define DSPHS_CH1_RLY1		0x042 // relay ctl 1, analog 1 input
#define DSPHS_CH1_RLY2		0x043 // relay ctl 2, analog 1 input
#define DSPHS_CH2_RLY1		0x044 // relay ctl 1, analog 2 input
#define DSPHS_CH2_RLY2		0x045 // relay ctl 2, analog 2 input

// High Speed Serial Bus Interface Address Space
#define DSPHS_HSS_VER		0x080 // high speed serial interface FPGA version

// Waveform Memory Controller Address Space
#define DSPHS_WFMC_VER		0x100 // Waveform Memory Controller FPGA version
#define DSPHS_SYN_CTRL		0x101 // WFMC syncbus ctrl
#define DSPHS_SYN_DRV_SEL	0x102 // WFMC syncbus line driver source select
#define DSPHS_SYN_CLK_SEL	0x103 // WFMC syncbus clock select
#define DSPHS_WFMC_HSS		0x104 // WFMC High Speed Serial control
#define DSPHS_DMDATA_DIAG	0x105 // WFMC HSS data mover data bus diagnostic
#define DSPHS_DMCTRL_DIAG	0x106 // WFMC HSS data mover bus ctrl line diagnostic
#define DSPHS_WFMC_DCM		0x107 // WFMC Digital Clock Manager control

// two channels' worth of Waveform Memory Controller registers are represented below
#define DSPHS_WFMC_CH2_OFFSET	0x080 // ch 2 is offset from ch 1 by fixed amount

#define DSPHS_DMA_CTRL			0x108 // Waveform Memory DMA ctrl ch1
#define DSPHS_DMA_ADDR_L		0x109 // WM DMA address, 16 LSb
#define DSPHS_DMA_ADDR_H		0x10A // WM DMA address, 5 MSb
#define DSPHS_DMA_DATA_L		0x10B // WM DMA data port 16 LSb
#define DSPHS_DMA_DATA_H		0x10C // WM DMA data port 5 MSb
#define DSPHS_WF_CTRL			0x10D // WaveForm measure control
#define DSPHS_ADDR_L			0x10E // WF measure start address 16 LSb
#define DSPHS_ADDR_H			0x10F // WF measure start address 5 MSb
#define DSPHS_LEN_L				0x110 // WF measure length 16 LSb
#define DSPHS_LEN_H				0x111 // WF measure length 5 MSb
#define DSPHS_LIST_CTRL			0x112 // WF measure list control
#define DSPHS_LIST_ADDR_L		0x113 // WF list start address 16 LSb
#define DSPHS_LIST_ADDR_H		0x114 // WF list start address 5 MSb
#define DSPHS_LIST_LEN_L		0x115 // WF list length 16 LSb
#define DSPHS_LIST_LEN_H		0x116 // WF list length 5 MSb
#define DSPHS_STATUS			0x117 // Waveform Measure status
#define DSPHS_BCNT_L			0x118 // Burst transfer count low
#define DSPHS_BCNT_H			0x119 // Burst transfer count high

// control constant declarations
#define		ENABLE		1
#define		DISABLE		0
#define		DRIVE		0
#define		RECEIVE		8

// register bit definitions
#define DSPHS_DMA_CPU_ENABLE		0x0001
#define DSPHS_DMA_AUTOINC_LO		0x0002
#define DSPHS_DMA_AUTOINC_HI		0x0004
#define DSPHS_DMA_BURST_READ_ENABLE 0x0008

#define	DSPHS_DMA_CTRL_INIT			0

typedef enum DSPHS_PLLDEV {DSPHS_PLLDEV_DDS = DSPHS_DDS_REF_PLL,DSPHS_PLLDEV_ADC = DSPHS_ADC_CLK_PLL}DSPHS_PLLDEV;

// Sciteq 1618 configure exported for checker purposes
// Remember:  rdiv must be numerically 1 less than its mathematical value
C_DRIVER_API IDRIVERS_API void DspHsConfigSciteq1618 (UINT slot, DSPHS_PLLDEV device, UINT ndiv, UINT rdiv);
STISTATUS DspHsBoardInit (UINT slot, UINT hwRev);
STISTATUS DspHsConnect(UINT slot, UINT pin, DSPHS_CONN_TYPE connect, DSPHS_RANGE range);
STISTATUS DspHsTmuConnect(UINT slot, UINT pin);
STISTATUS DspHsTmuDisconnect(UINT slot);
STISTATUS DspHsSetOffsetReference(UINT slot, UINT pin, DSPHS_OFFSET_REF reference);

// Read Binary Data From Memory:  Slot and Pin arguments are not tested; pin=={1 or 2}
STISTATUS DspHsReadData (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray
						);

// Write Binary Data To Memory:  Slot and Pin arguments are not tested; pin=={1 or 2}
// "UINT inc" argument indicates to WriteBlock() if *waveArray is a single point reference
// inc==0 implies *waveArray is single point; inc!=0 implies *waveArray has multiple points
STISTATUS DspHsLoadData (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray,
						 UINT	inc
						);

// set up backplane and WFMC and syncbus connection
ULONG DspHsSyncBusDirectionControl (UINT slot,SYNCBUS_LINE line,UINT direction,UINT control);
void DspHsDdsSetFrequency(UINT slot, double frequency);

// Load marker data to memory for playback (WSS application)
STISTATUS DspHsLoadMarker (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  );

// Read marker data from channel memory
STISTATUS DspHsReadMarker (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  );
// Open or not open (close) a Relay on the Wxs board.
STISTATUS DspHsRelay (UINT slot, BOOL open, UINT relay);

// Connect or not connect Cal Force Low to GND relay
STISTATUS DspHsCalForceLowToGnd (UINT slot, BOOL connect);

// Function to determine if DIGHS can operate in burst mode
BOOL DspHsGoodForBurst (UINT slot);

#ifdef __cplusplus
extern StiDspHsBoard* DspHsGetTestHeadBoard(UINT slot);
#endif
#endif
