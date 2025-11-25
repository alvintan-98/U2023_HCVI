/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#ifndef AWGHS_SUPPORT_H
#define AWGHS_SUPPORT_H

#include "AwgHsBoard.h"
#include "AwgHsRegisterMap.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Low level I/O code for AWGHS
// Many routines taken from DIGHS design, register(s) changed 
//-----------------------------------------------------------------------------


// control constant declarations
#define		ENABLE		1
#define		DISABLE		0
#define		DRIVE		0
#define		RECEIVE		8

// register bit definitions
#define AWGHS_DMA_CPU_ENABLE		0x0001
#define AWGHS_DMA_AUTOINC_LO		0x0002
#define AWGHS_DMA_AUTOINC_HI		0x0004

#define	AWGHS_DMA_CTRL_INIT			0

typedef enum AWGHS_PLLDEV {AWGHS_PLLDEV_DDS = AWGHS_DDS_REF_PLL,AWGHS_PLLDEV_ADC = AWGHS_ADC_CLK_PLL}AWGHS_PLLDEV;

// Sciteq 1618 configure exported for checker purposes
// Remember:  rdiv must be numerically 1 less than its mathematical value
C_DRIVER_API IDRIVERS_API void AhsConfigSciteq1618 (UINT slot, AWGHS_PLLDEV device, UINT ndiv, UINT rdiv);
void AhsBoardInit (UINT slot);
void AhsConnect(UINT slot, UINT pin, UINT connect);
void AhsSetOffsetReference(UINT slot, UINT pin, UINT reference);

// Read Binary Data From Memory:  Slot and Pin arguments are not tested; pin=={1 or 2}
C_DRIVER_API IDRIVERS_API void AhsReadData (  
											UINT   slot,
											UINT   pin,
											ULONG	startAddress,
											ULONG	numPoints,
											USHORT	*waveArray
											);

// Write Binary Data To Memory:  Slot and Pin arguments are not tested; pin=={1 or 2}
// "UINT inc" argument indicates to WriteBlock() if *waveArray is a single point reference
// inc==0 implies *waveArray is single point; inc!=0 implies *waveArray has multiple points
void AhsLoadData (  
						 UINT   slot,
						 UINT   pin,
						 ULONG	startAddress,
						 ULONG	numPoints,
						 USHORT	*waveArray,
						 UINT	inc
						);

// set up backplane and WFMC and syncbus connection
void AhsSyncBusDirectionControl (UINT slot,UINT line,UINT direction,UINT control);
void AhsDdsSetFrequency(UINT slot, double frequency);

// Load marker data to memory for playback (WSS application)
void AhsLoadMarker (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  );

// Read marker data from channel memory
void AhsReadMarker (
						   UINT slot, 
						   UINT pin, 
						   ULONG startAddress, 
						   ULONG numPoints, 
						   USHORT *markerArray
						  );
// Open or not open (close) a Relay on the Wxs board.
void AhsRelay (UINT slot, BOOL open, UINT relay);

// Connect or not connect Cal Force Low to GND relay
void AhsCalForceLowToGnd (UINT slot, BOOL connect);

#ifdef __cplusplus
extern StiAwgHsBoard* AwgHsGetTestHeadBoard(UINT slot);
#endif
#endif
