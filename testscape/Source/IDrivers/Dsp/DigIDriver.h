/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#ifndef DIG_IDriver_H
#define DIG_IDriver_H

#include "DspIDriver.h"

//-----------------------------------------------------------------------------
// Dig primitive level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------



// Dig channels register map.

#define	DSP_DIG_VER_A					0x0100
#define DSP_DIG_CTRL_A					0x0101
#define DSP_DIG_ADDR_L_A				0x0102
#define DSP_DIG_ADDR_H_A				0x0103
#define DSP_DIG_LEN_L_A					0x0104
#define DSP_DIG_LEN_H_A					0x0105
#define DSP_DIG_STATUS_A				0x0106
#define DSP_DIG_RLY_CTRL_A				0x0140
#define	DSP_DIG_RLY2_CTRL_A				0x0141	// version 1 variant

#define	DSP_DIG_CHANNEL_REG_INC			0x0080


#define	DSP_DIG_VER_B					0x0180
#define DSP_DIG_CTRL_B					0x0181
#define DSP_DIG_ADDR_L_B				0x0182
#define DSP_DIG_ADDR_H_B				0x0183
#define DSP_DIG_LEN_L_B					0x0184
#define DSP_DIG_LEN_H_B					0x0185
#define DSP_DIG_STATUS_B				0x0186
#define DSP_DIG_RLY_CTRL_B				0x01c0
#define DSP_DIG_RLY2_CTRL_B				0x01c1	// version 1 variant



#define DIG_NUM_CHANNELS	2


////////////////////////////////////////////
// DIG Register Bits Definition
////////////////////////////////////////////

#define	DSP_DIG_CHAN_BASE					0x0100
#define	DSP_DIG_CHAN_INC					0x0080

// Addr: 0x0100 / 0x0180,	DSP_DIG_VER_A/B	

// TBD
				
// Addr: 0x0101 / 0x0181,	DSP_DIG_CTRL_A/B					

#define DSP_DIG_CPU_TRIGGER					0x0001
#define DSP_DIG_START_TRIGGER_MODE			0x0000
#define DSP_DIG_STOP_TRIGGER_MODE			0x0002
#define DSP_DIG_END_TRIGGER_MODE			0x0000
#define DSP_DIG_IMMED_TRIGGER_MODE			0x0004
#define	DSP_DIG_EXT_SYNC_ENABLE				0x0008
#define	DSP_DIG_SYNCBUS_TRIGGER_ENABLE		0x0010	 
#define DSP_DIG_SYNCBUS_TRIGGER_MASK		0x00e0
#define DSP_DIG_SYNCBUS_TRIGGER_SHIFT		5
#define DSP_DIG_CLOCK_DISABLE				0x0100
#define	DSP_DIG_MARKER_1_ENABLE				0x0200
#define	DSP_DIG_MARKER_2_ENABLE				0x0400
#define	DSP_DIG_CLEAR_FLAGS					0x0800


#define DSP_DIG_CTRL_INIT		0

// Addr: 0x0102 / 0x0182,	DSP_DIG_ADDR_L_A/B				
// Addr: 0x0103 / 0x0183,	DSP_DIG_ADDR_H_A/B				
// Addr: 0x0104 / 0x0184,	DSP_DIG_LEN_L_A/B					
// Addr: 0x0105 / 0x0185,	DSP_DIG_LEN_H_A/B					
// Addr: 0x0106 / 0x0186,	DSP_DIG_STATUS_A/B

// DSP_DIG_STATUS_A		0x106/0x186

#define DSP_DIG_RUNNING						0x0001
#define DSP_DIG_ADC_OVERRANGE				0x0002
				
// Addr: 0x0107 / 0x0187,	DSP_DIG_RLY_CTRL_A/B				

#define DSP_DIG_SELECT_NO_FILTER			0x0001
#define DSP_DIG_SELECT_FILTER				0x0002
#define DSP_DIG_SELECT_1V_RANGE				0x0004
#define DSP_DIG_SELECT_J1_INPUT				0x0008
#define DSP_DIG_SELECT_J2_INPUT				0x0010
#define DSP_DIG_SELECT_DUT_CH_P				0x0020
#define DSP_DIG_SELECT_DUT_CH_M				0x0040
#define DSP_DIG_SELECT_COAX_INP				0x0080
#define DSP_DIG_SELECT_DIFF_INP				0x0100
#define DSP_DIG_SELECT_DC_COUPLER			0x0200
#define DSP_DIG_SELECT_50_OHM				0x0400

// Version 1 RLY1 Register Bits
#define DIG_RLY1_BYPASS_FILTER				0x0003
#define DIG_RLY1_2_5MHZ_FILTER				0x000C
#define DIG_RLY1_7MHZ_FILTER				0x0030
#define DIG_RLY1_COAX_TO_FILTER				0x0040
#define DIG_RLY1_X4_GAIN_COAX				0x0080
#define DIG_RLY1_J1_COAX					0x0100
#define DIG_RLY1_J2_COAX					0x0200 

// Version 1 RLY2 Register Bits
#define DIG_RLY2_POS_X1						0x0002
#define DIG_RLY2_NEG_X1						0x0001
#define DIG_RLY2_POS_50OHM					0x0008
#define DIG_RLY2_NEG_50OHM					0x0004
#define DIG_RLY2_POS_12DB_BYPASS			0x0020
#define DIG_RLY2_NEG_12DB_BYPASS			0x0010
#define DIG_RLY2_POS_X4_GAIN				0x0040
#define DIG_RLY2_NEG_X4_GAIN				0x0080
#define DIG_RLY2_DIFF_TO_FILTER				0x0100



////////////////////////////////////////////////////////////
// DIG Driver Functions
////////////////////////////////////////////////////////////
C_DRIVER_API IDRIVERS_API STISTATUS DigReadData (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 USHORT	*waveArray1,
                                 USHORT	*waveArray2);


C_DRIVER_API IDRIVERS_API STISTATUS DigStart (  UINT   slot,
                                UINT   pin,
								ULONG	startAddress,
								ULONG	numPoints,
								DIG_TRIGGERSRC	trigger,
								BOOL chanBUseChanAStart);

C_DRIVER_API IDRIVERS_API STISTATUS DigStop (	UINT   slot,
                            UINT   pin);

C_DRIVER_API IDRIVERS_API STISTATUS DigWait (	UINT   slot,
                            UINT   pin,
							float	timeOut);

C_DRIVER_API IDRIVERS_API STISTATUS DigSetTimeout (	UINT   slot,
                            UINT   pin,
							float	timeOut);

C_DRIVER_API IDRIVERS_API float DigGetTimeout (	UINT   slot,
                            UINT   pin);

C_DRIVER_API IDRIVERS_API STISTATUS DigSetMeasureType (UINT   slot,UINT pin, DIG_MEASURE_TYPE	measureType);
C_DRIVER_API IDRIVERS_API DIG_MEASURE_TYPE DigGetMeasureType (	UINT   slot, UINT   pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigSetMeasureBin (UINT   slot,UINT pin, UINT bin);

C_DRIVER_API IDRIVERS_API STISTATUS DigMeasureSetup (	 UINT   slot,
                             UINT   pin,
							 DIG_MEASURE_TYPE measureType,
							 UINT	bin,
							 double clockFreq);

C_DRIVER_API IDRIVERS_API STISTATUS DigTrigger (	UINT   slot,
                                UINT   pin);

C_DRIVER_API IDRIVERS_API STISTATUS DigConnect (	UINT   slot,
                                UINT   pin,
								DIG_CONNECTIONTYPE	connect,
								DIG_FILTERTYPE		filter,
                                DIG_RANGETYPE		range,
								DIG_COUPLERTYPE		coupler,
								DIG_IMPEDTYPE		imped);

C_DRIVER_API IDRIVERS_API STISTATUS DigDisconnect (	UINT   slot,
									UINT   pin);


C_DRIVER_API IDRIVERS_API STISTATUS DigSelectTrigger (	UINT   slot,
									UINT   pin,
									DIG_TRIGGERSRC);

C_DRIVER_API IDRIVERS_API STISTATUS DigSetClock (  UINT   slot,
							  	UINT   pin,
								DIG_CLOCKSELECT clock,
								double freq);

C_DRIVER_API IDRIVERS_API STISTATUS DigSelectClock  (  UINT   slot,
								    UINT   pin,
									DIG_CLOCKSELECT clock);

C_DRIVER_API IDRIVERS_API STISTATUS DigEnableMarker (  UINT   slot,
									UINT   pin,
									DIG_MARKERTYPE	marker);
C_DRIVER_API IDRIVERS_API STISTATUS DigDisableMarker ( UINT   slot,
									UINT   pin,
									DIG_MARKERTYPE	marker);

C_DRIVER_API IDRIVERS_API STISTATUS DigReadMarker (  UINT   slot,
								  UINT   pin,
								  ULONG	startAddress,
								  ULONG	numPoints,
								  USHORT *markerData);

C_DRIVER_API IDRIVERS_API STISTATUS DigClearMarker (  UINT   slot,
								   UINT   pin,
								   ULONG  startAddress,
								   ULONG  numPoints);


C_DRIVER_API IDRIVERS_API STISTATUS DigReadWaveform (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 float	*waveChan1,
								 float  *waveChan2,
								 BOOL	calFlag);

C_DRIVER_API IDRIVERS_API STISTATUS DigReadArray (	 UINT   slot,
                                 UINT   pin,
								 ULONG	startAddress,
								 ULONG	numPoints,
                                 float	*waveChan1,
								 float  *waveChan2,
								 BOOL	calFlag);

C_DRIVER_API IDRIVERS_API STISTATUS DigLoadWaveform (  
													 UINT   slot,
													 UINT   pin,
													 ULONG	startAddress,
													 ULONG	numPoints,
													 float	*waveChan1,
													 float	*waveChan2
													);

C_DRIVER_API IDRIVERS_API STISTATUS DigSetRunningState( UINT slot, UINT pin, BOOL runningState );
C_DRIVER_API IDRIVERS_API STISTATUS DigBoardInit (UINT slot,BOOL initMemory);
C_DRIVER_API IDRIVERS_API void DigEnableOverRangeWarning(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API void DigDisableOverRangeWarning(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API UINT DigGetHardwareVersion(UINT slot);

#ifdef __cplusplus
extern StiDigBoard* DigGetTestHeadBoard (UINT slot);
#endif

#endif		// DIG_IDriver_H
