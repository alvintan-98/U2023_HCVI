/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

#ifndef DIGHS_IDriver_H
#define DIGHS_IDriver_H

#include "DspHsIDriver.h"

//-----------------------------------------------------------------------------
// High Speed Digitizer primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------
#define DIGHS_MEM_SIZE		DSPHS_MEM_SIZE


// DIGHS channels register map.

#define DIGHS_BD_ID			DSPHS_BD_ID // board ID 
#define DIGHS_BD_PROM		DSPHS_BD_PROM			// ID PROM access 
#define DIGHS_BD_IRQEN		DSPHS_BD_IRQEN		// enable board interrupts
#define DIGHS_BD_IRQ		DSPHS_BD_IRQ			// board interrupt readback

#define DIGHS_CTRL			DSPHS_CTRL			// board level control
#define DIGHS_SYN_DIR		DSPHS_SYN_DIR			// Sync bus transceiver control 
#define DIGHS_CLKGEN_CTRL	DSPHS_CLKGEN_CTRL		// clock generation circuit control
#define DIGHS_DDS_REF_PLL	DSPHS_DDS_REF_PLL		// 1GHz DDS reference PLL config
#define DIGHS_DDS_INST		DSPHS_DDS_INST		// AD9857 DDS Instruction
#define DIGHS_DDS_DATA1		DSPHS_DDS_DATA1		// AD9857 DDS data register 1
#define DIGHS_DDS_DATA2		DSPHS_DDS_DATA2		// AD9857 DDS data register 2
#define DIGHS_PLL_DIV		DSPHS_PLL_DIV		// PLL dividers registers
#define DIGHS_ADC_CLK_PLL	DSPHS_ADC_CLK_PLL	// 1-2GHz Internal ADC sample clock PLL config

#define DIGHS_DUT_RLY		DSPHS_DUT_RLY			// relay ctl DUT I/O connect
#define DIGHS_ACBUS_RLY		DSPHS_ACBUS_RLY		// relay ctl analog/cal bus connect
#define DIGHS_CH1_RLY1		DSPHS_CH1_RLY1		// relay ctl 1, analog 1 input
#define DIGHS_CH1_RLY2		DSPHS_CH1_RLY2		// relay ctl 2, analog 1 input
#define DIGHS_CH2_RLY1		DSPHS_CH2_RLY1		// relay ctl 1, analog 2 input
#define DIGHS_CH2_RLY2		DSPHS_CH2_RLY2		// relay ctl 2, analog 2 input
#define	DIGHS_DUT_RLY		DSPHS_DUT_RLY			// relay ctl DUT I/O connect
#define DIGHS_ACBUS_RLY		DSPHS_ACBUS_RLY	// relay ctl analog/cal bus connect
#define DIGHS_CH1_RLY1		DSPHS_CH1_RLY1	// relay ctl 1, analog 1 input
#define DIGHS_CH1_RLY2		DSPHS_CH1_RLY2	// relay ctl 2, analog 1 input
#define DIGHS_CH2_RLY1		DSPHS_CH2_RLY1	// relay ctl 1, analog 2 input
#define DIGHS_CH2_RLY2		DSPHS_CH2_RLY2	// relay ctl 2, analog 2 input

// High Speed Serial Bus Interface Address Space
#define DIGHS_HSS_VER			// high speed serial interface FPGA version

// Waveform Memory Controller Address Space
#define DIGHS_WFMC_VER		DSPHS_WFMC_VER		// Waveform Memory Controller FPGA version
#define DIGHS_SYN_CTRL		DSPHS_SYN_CTRL		// WFMC syncbus ctrl
#define DIGHS_SYN_DRV_SEL	DSPHS_SYN_DRV_SEL		// WFMC syncbus line driver source select
#define DIGHS_SYN_CLK_SEL	DSPHS_SYN_CLK_SEL		// WFMC syncbus clock select
#define DIGHS_WFMC_HSS		DSPHS_WFMC_HSS		// WFMC High Speed Serial control
#define DIGHS_DMDATA_DIAG	DSPHS_DMDATA_DIAG		// WFMC HSS data mover data bus diagnostic
#define DIGHS_DMCTRL_DIAG	DSPHS_DMCTRL_DIAG		// WFMC HSS data mover bus ctrl line diagnostic
#define DIGHS_WFMC_DCM		DSPHS_WFMC_DCM		// WFMC Digital Clock Manager control

// two channels' worth of Waveform Memory Controller registers are represented below
#define DIGHS_WFMC_CH2_OFFSET	DSPHS_WFMC_CH2_OFFSET	// ch 2 is offset from ch 1 by fixed amount

#define DIGHS_1_DMA_CTRL	DSPHS_DMA_CTRL		// Waveform Memory DMA ctrl ch1
#define DIGHS_1_DMA_ADDR_L	DSPHS_DMA_ADDR_L		// WM DMA address, 16 LSb
#define DIGHS_1_DMA_ADDR_H	DSPHS_DMA_ADDR_H		// WM DMA address, 5 MSb
#define DIGHS_1_DMA_DATA_L	DSPHS_DMA_DATA_L		// WM DMA data port 16 LSb
#define DIGHS_1_DMA_DATA_H	DSPHS_DMA_DATA_H		// WM DMA data port 5 MSb
#define DIGHS_1_WF_CTRL		DSPHS_WF_CTRL			// WaveForm measure control
#define DIGHS_1_ADDR_L		DSPHS_ADDR_L			// WF measure start address 16 LSb
#define DIGHS_1_ADDR_H		DSPHS_ADDR_H			// WF measure start address 5 MSb
#define DIGHS_1_LEN_L		DSPHS_LEN_L			// WF measure length 16 LSb
#define DIGHS_1_LEN_H		DSPHS_LEN_H			// WF measure length 5 MSb
#define DIGHS_1_LIST_CTRL	DSPHS_LIST_CTRL		// WF measure list control
#define DIGHS_1_LIST_ADDR_L	DSPHS_LIST_ADDR_L		// WF list start address 16 LSb
#define DIGHS_1_LIST_ADDR_H	DSPHS_LIST_ADDR_H		// WF list start address 5 MSb
#define DIGHS_1_LIST_LEN_L	DSPHS_LIST_LEN_L		// WF list length 16 LSb
#define DIGHS_1_LIST_LEN_H	DSPHS_LIST_LEN_H		// WF list length 5 MSb
#define DIGHS_1_STATUS		DSPHS_STATUS			// Waveform Measure status

#define DIGHS_2_DMA_CTRL	(DSPHS_DMA_CTRL	| DSPHS_WFMC_CH2_OFFSET)	// Waveform Memory DMA ctrl ch1
#define DIGHS_2_DMA_ADDR_L	(DSPHS_DMA_ADDR_L | DSPHS_WFMC_CH2_OFFSET)	// WM DMA address, 16 LSb
#define DIGHS_2_DMA_ADDR_H	(DSPHS_DMA_ADDR_H	| DSPHS_WFMC_CH2_OFFSET)	// WM DMA address, 5 MSb
#define DIGHS_2_DMA_DATA_L	(DSPHS_DMA_DATA_L	| DSPHS_WFMC_CH2_OFFSET)	// WM DMA data port 16 LSb
#define DIGHS_2_DMA_DATA_H	(DSPHS_DMA_DATA_H	| DSPHS_WFMC_CH2_OFFSET)	// WM DMA data port 5 MSb
#define DIGHS_2_WF_CTRL		(DSPHS_WF_CTRL	| DSPHS_WFMC_CH2_OFFSET)	// WaveForm measure control
#define DIGHS_2_ADDR_L		(DSPHS_ADDR_L		| DSPHS_WFMC_CH2_OFFSET)	// WF measure start address 16 LSb
#define DIGHS_2_ADDR_H		(DSPHS_ADDR_H		| DSPHS_WFMC_CH2_OFFSET)	// WF measure start address 5 MSb
#define DIGHS_2_LEN_L		(DSPHS_LEN_L		| DSPHS_WFMC_CH2_OFFSET)	// WF measure length 16 LSb
#define DIGHS_2_LEN_H		(DSPHS_LEN_H		| DSPHS_WFMC_CH2_OFFSET)	// WF measure length 5 MSb
#define DIGHS_2_LIST_CTRL	(DSPHS_LIST_CTRL	 | DSPHS_WFMC_CH2_OFFSET)	// WF measure list control
#define DIGHS_2_LIST_ADDR_L	(DSPHS_LIST_ADDR_L | DSPHS_WFMC_CH2_OFFSET)	// WF list start address 16 LSb
#define DIGHS_2_LIST_ADDR_H	(DSPHS_LIST_ADDR_H | DSPHS_WFMC_CH2_OFFSET)	// WF list start address 5 MSb
#define DIGHS_2_LIST_LEN_L	(DSPHS_LIST_LEN_L	| DSPHS_WFMC_CH2_OFFSET)	// WF list length 16 LSb
#define DIGHS_2_LIST_LEN_H	(DSPHS_LIST_LEN_H	| DSPHS_WFMC_CH2_OFFSET)	// WF list length 5 MSb
#define DIGHS_2_STATUS		(DSPHS_STATUS		| DSPHS_WFMC_CH2_OFFSET)		// Waveform Measure status



////////////////////////////////////////////
// DIGHS Register Bits Definition
////////////////////////////////////////////


#define DIGHS_RUNNING					0x0001
#define DIGHS_ADC_OVERRANGE				0x0002

// WFMC Channel Control Register Bits, bit support
#define DIGHS_CPU_TRIGGER				0x0001
#define DIGHS_STOP_TRIGGER_MODE			0x0002
#define DIGHS_IMMED_TRIGGER_MODE		0x0004
#define DIGHS_PHASE_COHERENT_MODE		0x0008
#define DIGHS_EXT_SYNC_ENABLE			0x0010
#define DIGHS_SYNCBUS_TRIGGER_ENABLE	0x0020
#define DIGHS_SYNCBUS_TRIGGER_MASK		7
#define DIGHS_SYNCBUS_TRIGGER_SHIFT		6
#define DIGHS_MARKER_ENABLE				0x0400
#define DIGHS_CLR_OVERRANGE_FLAG		0x0800

// WFMC Channel Status Register Bits, bit support
#define	DIGHS_DIGITIZER_RUNNING			0x0001
#define	DIGHS_ADC_OVERRANGE				0x0002
#define	DIGHS_LIST_STACK_EMPTY			0x0004
#define	DIGHS_LIST_STACK_FULL			0x0008
 

////////////////////////////////////////////////////////////
// High Speed Digitizer DIGHS Driver Functions
////////////////////////////////////////////////////////////

// Initialize board and pins to pre-operation conditions.
// CONNECTION==NONE, RANGE==NONE, FILTER==NONE, CLOCK==NONE
C_DRIVER_API IDRIVERS_API STISTATUS DigHsBoardInit(UINT slot, BOOL initMemory);

// Set clock selection and frequency
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetClock (
												   UINT slot, 
												   DIGHS_CLKSEL clockSelect, 
												   double frequency
												  );

// Select a sample clock source, reference.
// Uses current frequency setting in shadow
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSelectClock (UINT slot, DIGHS_CLKSEL clockSelect);

// Connect statement for selected "pin" on board at "slot"
C_DRIVER_API IDRIVERS_API STISTATUS DigHsConnect (
												  UINT slot, 
												  UINT pin, 
												  DIGHS_CONN_TYPE connect,
												  DIGHS_RANGE range,
												  DIGHS_FILTER filter
												 );

// Select filter for current or future pin connection
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetFilter (
													UINT slot, 
													UINT pin, 
													DIGHS_FILTER filter
												   );

// Select range for current pin connection
// Pin range can change only within context of valid connection...
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetRange(
												  UINT slot, 
												  UINT pin, 
												  DIGHS_RANGE range
												 );

// Disconnect pin from external connections.
// Disconnect un-energizes all DUT,Analog,Cal and Range relays for the addressed pin
// filter setting(s) are unaffected
C_DRIVER_API IDRIVERS_API STISTATUS DigHsDisconnect (UINT slot, UINT pin);


// Connect buffered analog channel to TMU output
C_DRIVER_API IDRIVERS_API STISTATUS DigHsTmuConnect (UINT slot, UINT pin);


// Disconnect buffered analog channel to TMU output
C_DRIVER_API IDRIVERS_API STISTATUS DigHsTmuDisconnect (UINT slot);

// Enable syncbus master mode for a syncbus line
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSyncBusMasterEnable (
															  UINT   slot,
															  UINT   pin,
															  SYNCBUS_LINE line,
															  DIGHS_SBUS_MSTR_MODE mode
															 );

// Disable syncbus master mode for a syncbus line
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSyncBusMasterDisable (
															   UINT   slot,
															   SYNCBUS_LINE line,
															   DIGHS_SBUS_MSTR_MODE mode
															  );

// Select External System Clock exclusively.
// Note:	Both channels use same sample clock source.
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetExternalClock (UINT slot);



// Select Fixed 125MHz High Purity clock
// Note:	Both channels use same sample clock source.
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSet125MHzClock (UINT slot);


// Start a digitizer sample
C_DRIVER_API IDRIVERS_API STISTATUS DigHsStart (
												UINT   slot,
												UINT   pin,
												ULONG  startAddress,
												ULONG  numPoints,
												DIGHS_TRIGGER trigger,
												BOOL chanBUseChanAStart
											   );


// Read out an acquired waveform
C_DRIVER_API IDRIVERS_API STISTATUS DigHsReadWaveform (
													   UINT	  slot,
													   UINT   pin,
													   ULONG  startAddress,
													   ULONG  numPoints,
													   float  *waveChan1,
													   float  *waveChan2,
													   BOOL   calFlag
													  );													  

// Read binary data from memory
C_DRIVER_API IDRIVERS_API STISTATUS DigHsReadBinaryData (
														 UINT slot,
														 UINT pin,
														 ULONG startAddress,
														 ULONG numPoints,
														 USHORT *chan1Data,
														 USHORT *chan2Data
														);

// Combined set measure type and bin
C_DRIVER_API IDRIVERS_API STISTATUS DigHsMeasureSetup (
													   UINT slot,
													   UINT pin,
													   DIGHS_MEASURE_TYPE measureType,
													   UINT bin,
													   double clockFreq
													  );


// Get currently selected measurement type
C_DRIVER_API IDRIVERS_API DIGHS_MEASURE_TYPE DigHsGetMeasureType (UINT slot, UINT pin);


// Set current measurement type
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetMeasureType (
														 UINT slot, 
														 UINT pin, 
														 DIGHS_MEASURE_TYPE measureType
														);

// Set measure bin for ReadWaveform() data return
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetMeasureBin (UINT slot, UINT pin, UINT measureBin);

// Get current measure bin
C_DRIVER_API IDRIVERS_API UINT DigHsGetMeasureBin (UINT slot, UINT pin);

// Get current Time out setting
C_DRIVER_API IDRIVERS_API float DigHsGetTimeout (UINT slot, UINT pin);

// Set digitizer time out value
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetTimeout (UINT slot, UINT pin, float timeout);

// Wait until "time" exceeded or measurement complete flag is set
C_DRIVER_API IDRIVERS_API STISTATUS DigHsWait(UINT slot, UINT pin, float time);

// Stop a digitizer acquisition
C_DRIVER_API IDRIVERS_API STISTATUS DigHsStop(UINT slot, UINT pin);

// Set Trigger 
STISTATUS DigHsSetTrigger ( UINT slot, UINT pin, DSPHS_TRIGGER trigger );

// Trigger an acquisition
C_DRIVER_API IDRIVERS_API STISTATUS DigHsTrigger (UINT slot,UINT pin);

// Enable marker on channel(n)
C_DRIVER_API IDRIVERS_API STISTATUS DigHsEnableMarker(UINT slot, UINT pin);

// Disable marker on channel(n)
C_DRIVER_API IDRIVERS_API STISTATUS DigHsDisableMarker(UINT slot, UINT pin);

// Read marker bits on channel(n), Dual channel acquisition not allowed
C_DRIVER_API IDRIVERS_API STISTATUS DigHsReadMarker (
													 UINT slot,
													 UINT pin,
													 ULONG startAddress,
													 ULONG numPoints,
													 USHORT *markerData
													);

// Clear marker bit(s) to markerValue {0,1} for numPoints starting from startAddress
C_DRIVER_API IDRIVERS_API STISTATUS DigHsClearMarker  (
													   UINT slot,
													   UINT pin,
													   ULONG startAddress,
													   ULONG numPoints
													  );
// open or not open (close) a relay on DIGHS
C_DRIVER_API IDRIVERS_API STISTATUS DigHsRelay(UINT slot, BOOL open, UINT relay);

// connect or disconnect Cal Force Low to GND relay
C_DRIVER_API IDRIVERS_API STISTATUS DigHsCalForceLowToGnd(UINT slot, BOOL connect);

// select DUT offset reference
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetOffsetReference(UINT slot, UINT pin, DIGHS_OFFSET_TYPE offset);

// allow user to enable overrange warning message from Start()
C_DRIVER_API IDRIVERS_API void DigHsEnableOverRangeWarning(UINT slot, UINT pin);

// allow user to disable overrange warning message from Start()
C_DRIVER_API IDRIVERS_API void DigHsDisableOverRangeWarning(UINT slot, UINT pin);

// allow user to manually set Fixed clock (400MHz SAW) divider value
C_DRIVER_API IDRIVERS_API STISTATUS DigHsSetFixedClkDivider(UINT slot, UINT divisor);

// allow user to write a waveform to digitizer memory
// initialize a block of memory to prevent ambiguous results
C_DRIVER_API IDRIVERS_API STISTATUS DigHsLoadWaveform (
													   UINT		slot,
													   UINT		pin,
													   ULONG	startAddress,
													   ULONG	numPoints,
													   float	*waveChan1,
													   float	*waveChan2
													  );

/* -------

C_DRIVER_API IDRIVERS_API STISTATUS DigSelectTrigger (	UINT   slot,
									UINT   pin,
									DIG_TRIGGERSRC);




C_DRIVER_API IDRIVERS_API STISTATUS DigClearMarker (  UINT   slot,
								   UINT   pin,
								   ULONG  startAddress,
								   ULONG  numPoints);


C_DRIVER_API IDRIVERS_API STISTATUS DigSetMeasureGain   (UINT slot, UINT pin, UINT pole, UINT range, UINT filter, float gain);
C_DRIVER_API IDRIVERS_API STISTATUS DigSetMeasureOffset (UINT slot, UINT pin, UINT pole, UINT range, UINT filter, float offset);


 ------------- */
 
STISTATUS DigHsSetStartAddress (UINT slot, UINT pin, ULONG startAddress); 
 
STISTATUS DigHsSetPoints (UINT slot, UINT pin, ULONG points);
 
STISTATUS DigHsGotoStoredState (UINT slot, UINT pin, DspHsChannelState& storedState);

STISTATUS DigHsTestAndUpdateState (UINT slot, UINT pin, DspHsChannelState& testState);

BOOL ValidDigHsSlot (UINT slot);
BOOL ValidDigHsPin (UINT pin);
DSPHS_OFFSET_REF SelectOffsetReference( DSPHS_CONN_TYPE connection );

#ifdef __cplusplus
extern DspHsHardwareStatus* DigHsGetHs (UINT slot);
StiDigHsBoard* DigHsGetTestHeadBoard(UINT slot);
#endif

#endif		// DIG_IDriver_H
