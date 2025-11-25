/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
#ifndef AwgHsIDriver_H
#define AwgHsIDriver_H

#include "AwgHsBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// AwgHs primitive level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// 
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsBoardInit (UINT slot, BOOL initHardware, BOOL initMemory);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsLoadWaveform (UINT slot, UINT pin, ULONG address, ULONG numPoints, float *waveChan1, float *waveChan2, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsLoadWaveformBinary(UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *wave1, USHORT *wave2, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsLoadWaveName(UINT slot, UINT pin, const char *waveName, ULONG numPoints, float *waveData1, float *waveData2);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsLoadWaveNameBinary (UINT slot, UINT pin, const char *waveName, ULONG numPoints, USHORT *binaryData);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsUnloadWaveName(UINT slot, UINT pin, const char *waveName);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsUnloadAllWaveNames (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsLoadMarkerByName (UINT slot, UINT pin, const char *waveName, USHORT *mrkrArray, ULONG numPoints);
	
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsLoadMarker (UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *mrkrArray1, USHORT *mrkrArray2, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetMarkerByName (UINT slot, UINT pin, const char *waveName, USHORT data);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetMarker (UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT data, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsConnect (
												  UINT slot, 
												  UINT pin, 
												  AWGHS_CONN_TYPE connection, 
												  AWGHS_RANGE range,
												  AWGHS_FILTER filter
												 );

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetTimeout (UINT slot, UINT pin, double timeout);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetRange (UINT slot, UINT pin, AWGHS_RANGE range, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetFilter (UINT slot, UINT pin, AWGHS_FILTER filter, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetGain (UINT slot, UINT pin, float factor);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetOffsetReference (UINT slot, UINT pin, AWGHS_OFFSET_REF offset, BOOL argsChecked);
	
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetOffset (UINT slot, UINT pin, float voltage);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetDcOutput (UINT slot, UINT pin, float voltage, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsDisconnect (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSetClock (UINT slot, AWGHS_CLKSEL clockSelect, double frequency);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSelectClock (UINT slot, AWGHS_CLKSEL clockSelect);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsStartByName (UINT slot, UINT pin, const char *waveName, ULONG numPoints, ULONG offset, USHORT loopCount, AWGHS_TRIGGER trigger);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsStart	(
													UINT slot, 
													UINT pin, 
													ULONG startAddress, 
													ULONG numPoints, 
													USHORT loopCount, 
													AWGHS_TRIGGER trigger,
													BOOL argsChecked
												);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsTrigger (UINT slot, UINT pin, AWGHS_TRIGGER trigger, USHORT listLoopCount, AWGHS_TRIGGER replayTrigger, BOOL dualTrigger);
	
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsWait (UINT slot, UINT pin, double timeOut);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsStop (UINT slot, UINT pin, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSyncBusMasterEnable (UINT slot, UINT pin, SYNCBUS_LINE line, AWGHS_SBUS_MSTR mode);
	
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsSyncBusMasterDisable (UINT slot, UINT pin, SYNCBUS_LINE line);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsEnableMarker (UINT slot, UINT pin, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsDisableMarker (UINT slot, UINT pin, BOOL argsChecked);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsAddToList (UINT slot, UINT pin, const char *waveName, USHORT loopCount, AWGHS_TRIGGER trigger, AWGHS_LIST function);

C_DRIVER_API IDRIVERS_API void      AwgHsResetListStack (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS AwgHsCalAdjustWaveform (UINT slot, UINT pin, float *src, float *dest, signed int  size, float gain, AWGHS_RANGE range, AWGHS_FILTER filter);

// Calibration data handling and support routines
C_DRIVER_API IDRIVERS_API void		AwgHsSetGainDacVoltage (UINT slot, UINT pin, float volt);

C_DRIVER_API IDRIVERS_API void		AwgHsSetForceDacVoltage (UINT slot, UINT pin, float volt);

C_DRIVER_API IDRIVERS_API void		AwgHsSetOffsetDacVoltage (UINT slot, UINT pin, float volt);

//C_DRIVER_API IDRIVERS_API float AwgHsGetTimeout (UINT slot, UINT pin);


C_DRIVER_API IDRIVERS_API STISTATUS AwgHsGotoStoredState 	  (UINT slots, UINT channels, const AwgHsChannelState& storedState);
C_DRIVER_API IDRIVERS_API STISTATUS AwgHsTestAndUpdateState   (UINT slots, UINT channels, AwgHsChannelState& storedState);


//---------------------------------------------------------------------------------------------------------------------
// ERROR HANDLING CALLS
//---------------------------------------------------------------------------------------------------------------------
STISTATUS                           AwgHsError                (const char *function_name, const char *format, ...);
bool                                ValidAwgHsPin             (UINT pin, bool dual = true);
bool                                ValidAwgHsSlot            (UINT slot);

void                                LTX_DEBUG                 (char *format, ...);


#ifdef __cplusplus
extern StiAwgHsBoard* AwgHsGetTestHeadBoard (UINT slot);
extern AwgHsHardwareStatus* AwgHsGetHs (UINT slot);
#endif
#endif
