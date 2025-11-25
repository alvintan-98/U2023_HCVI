/*
 * Copyright (c) 2005 LTX Corp.
 * All Rights Reserved
 */

#ifndef DIGHSB_IDriver_H
#define DIGHSB_IDriver_H

#include "DigHsbBoard.h"
#include "DigHsbRegisterMap.h"
#include "GIDrivers.h"
#include "TraceMessage.h"

//-----------------------------------------------------------------------------
// High Speed Digitizer primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// High Speed Digitizer DIGHSB Driver Functions
//-----------------------------------------------------------------------------

// Initialize board and pins to pre-operation conditions.
// CONNECTION==NONE, RANGE==NONE, FILTER==NONE, CLOCK==NONE
C_DRIVER_API IDRIVERS_API void DdsConfig(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbBoardInit(UINT slot, BOOL initMemory);
C_DRIVER_API IDRIVERS_API BOOL      DigHsbSyncShadow(UINT slot);

C_DRIVER_API IDRIVERS_API BOOL      DigHsbIsBusy(UINT slot, UINT pin);

// Set clock selection and frequency
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetClock (
                                                   UINT slot, 
                                                   DIGHSB_CLKSEL clockSelect, 
                                                   double frequency
                                                  );
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetSampleRate (UINT slot, DIGHSB_CLKSEL clockSelect, double frequency);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetLoFrequency(UINT slot, UINT pin, double lo_freq, double adc_rate);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetLoTuningWord(UINT slot, UINT pin, unsigned64 tuningWord);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEnableDDC (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisableDDC (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEnableSynchronizeDDC_LO (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbResetDDC_LO (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbClockPerUTPSync (UINT slot, UINT channel, unsigned int delayCount);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisableUTPSync (UINT slot, UINT channel);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEnableBurstRead (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisableBurstRead (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEnableTestMode (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisableTestMode (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEnableUTPTestMode (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisableUTPTestMode (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetDecimationRatio(UINT slot, UINT pin, ULONG k);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetDividerVal(UINT slot, UINT pin, USHORT k);

// Select a sample clock source, reference.
// Uses current frequency setting in shadow
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSelectClock (UINT slot, DIGHSB_CLKSEL clockSelect);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisablePointClockDivider(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEnablePointClockDivider(UINT slot, UINT pin);

// Connect statement for selected "pin" on board at "slot"
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnect           (UINT slot,UINT pin,DIGHSB_CONN_TYPE connect,DIGHSB_RANGE range,DIGHSB_FILTER filter, BOOL external_connect, BOOL keepOffsetMode = FALSE);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnectFloatRange (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect, float range, DIGHSB_FILTER filter, BOOL external_connect);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnectABus   (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnectCalBus (UINT slot, UINT pin, DIGHSB_CALBUS_CONN_TYPE connect, BOOL keepABusConnected = TRUE, BOOL keepOffsetMode = FALSE );
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnectDUTToGnd (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnectOffsetDacABus (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisconnectOffsetDacABus (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnectSyncTrigger(UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisconnectSyncTrigger(UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbConnectInternalTrigger(UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisconnectInternalTrigger(UINT slot, UINT pin);

// Generate Internal Trigger
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbGenerateTrigger(UINT slot, UINT pin);

// Select filter for current or future pin connection
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetFilter (UINT slot,UINT pin, DIGHSB_FILTER filter);

// Select range for current pin connection
// Pin range can change only within context of valid connection...
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetRange(UINT slot, UINT pin, DIGHSB_RANGE range);

// Disconnect pin from external connections.
// Disconnect un-energizes all DUT,Analog,Cal and Range relays for the addressed pin
// filter setting(s) are unaffected
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisconnect (UINT slot, UINT pin, BOOL keepOffsetMode = FALSE);

// Disable syncbus master mode for a syncbus line
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSyncBusMasterDisable (
                                                               UINT   slot,
                                                               SYNCBUS_LINE line,
                                                               DIGHSB_SBUS_MSTR_MODE mode
                                                              );

// Select Fixed 125MHz High Purity clock
// Note:    Both channels use same sample clock source.
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSet125MHzClock (UINT slot);

// Define a waveform to capture
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDefineWaveform(UINT slot, UINT pin, const char *waveName, ULONG startAddress, ULONG numPoints, USHORT loops/*, USHORT utpAverage*/,BOOL sixteenBits);

// Start a digitizer sample
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbStart (UINT slot, UINT pin, const char *waveName, BOOL triggered, BOOL singlestep, USHORT utpAverage, BOOL dualSync = FALSE );
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDualStart (UINT slot, UINT pin, const char *waveName1, USHORT utpAverage1, const char *waveName2, USHORT utpAverage2, BOOL triggered, BOOL singlestep, BOOL dualSync = FALSE );

C_DRIVER_API IDRIVERS_API STISTATUS DigHsbStartByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT utpAverage, USHORT loops, BOOL triggered, BOOL singlestep,BOOL sixteenBits);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbCaptureSetup (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT utpAverage, USHORT loops,BOOL sixteenBits, BOOL dualChan );
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetTrigger(UINT slot, UINT pin, BOOL triggered, BOOL singlestep, BOOL syncArmed);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbCpuTrigger(UINT slot, UINT pin);

// Read out an acquired waveform
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadWaveform        (UINT slot, UINT pin, const char *waveName, float  *waveChan1, float  *waveChan2, ULONG pointCount,ULONG offset, BOOL sixteenBits);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadUncalData       (UINT slot, UINT pin, ULONG  startAddress, ULONG  numPoints, float  *waveChan1, float  *waveChan2,BOOL complex, BOOL sixteenBits, USHORT utpAverage);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadWaveformDouble  (UINT slot, UINT pin, const char *waveName, double *waveChan1, double *waveChan2, ULONG pointCount,ULONG offset, BOOL sixteenBits);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadBinary16BitData (UINT slot, UINT pin, const char *waveName, USHORT *chan1Data, USHORT *chan2Data, ULONG pointCount, ULONG offset);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadBinary32BitData (UINT slot, UINT pin, const char *waveName, ULONG *chan1Data, ULONG *chan2Data, ULONG pointCount, ULONG offset);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadBinary16BitDataByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadBinary32BitDataByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *wavearray, BOOL complex);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadLoopCount (UINT slot, UINT pin, USHORT *loopCount);
C_DRIVER_API IDRIVERS_API int DigHsbGetVerNum (UINT slot);
// Combined set measure type and bin
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbMeasureSetup (
                                                       UINT slot,
                                                       UINT pin,
                                                       DIGHSB_MEASURE_TYPE measureType,
                                                       UINT bin,
                                                       double clockFreq
                                                      );


// Get currently selected measurement type
C_DRIVER_API IDRIVERS_API DIGHSB_MEASURE_TYPE DigHsbGetMeasureType (UINT slot, UINT pin);


// Set current measurement type
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetMeasureType (
                                                         UINT slot, 
                                                         UINT pin, 
                                                         DIGHSB_MEASURE_TYPE measureType
                                                        );

// Set measure bin for ReadWaveform() data return
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetMeasureBin (UINT slot, UINT pin, UINT measureBin);

// Get current measure bin
C_DRIVER_API IDRIVERS_API UINT DigHsbGetMeasureBin (UINT slot, UINT pin);

// Wait until "time" exceeded or measurement complete flag is set
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbWait(UINT slot, UINT pin, float timeOut);

// Stop a digitizer acquisition
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbStop(UINT slot, UINT pin, BOOL triggered);

// Enable marker on channel(n)
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEnableMarker(UINT slot, UINT pin);

// Disable marker on channel(n)
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDisableMarker(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadMarkerCount(UINT slot, UINT pin, USHORT *markerCount);

// Read marker bits on channel(n), Dual channel acquisition not allowed
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadMarkers(UINT slot, UINT pin, ULONG *markerData);

// Clear marker bit(s) to markerValue {0,1} for numPoints starting from startAddress
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbClearMarker  (
                                                       UINT slot,
                                                       UINT pin,
                                                       ULONG startAddress,
                                                       ULONG numPoints
                                                      );
// open or not open (close) a relay on DIGHSB
// no need ??C_DRIVER_API IDRIVERS_API STISTATUS DigHsbRelay(UINT slot, BOOL open, UINT relay);


// select DUT offset reference
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetOffsetReference(UINT slot, UINT pin, DIGHSB_OFFSET_TYPE offset, float dacValue);

// allow user to enable overrange warning message from Start()
C_DRIVER_API IDRIVERS_API void DigHsbEnableOverRangeWarning(UINT slot, UINT pin);

// allow user to disable overrange warning message from Start()
C_DRIVER_API IDRIVERS_API void DigHsbDisableOverRangeWarning(UINT slot, UINT pin);
// allow user to write a waveform to digitizer memory
// initialize a block of memory to prevent ambiguous results
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbZeroMemory (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbLoadWaveform (
                                                       UINT     slot,
                                                       UINT     pin,
                                                       ULONG    startAddress,
                                                       ULONG    numPoints,
                                                       BOOL     complex,
                                                       float    *waveChan1,
                                                       float    *waveChan2
                                                      );

C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetAttenuation (UINT slot, UINT pin, DIGHSB_ATTEN_TYPE atten);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetGain (UINT slot, UINT pin, DIGHSB_GAIN_TYPE gain);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetInputConnect (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect, BOOL external_offset, BOOL keepOffsetMode = FALSE );
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetOffsetDac (UINT slot, UINT pin, float value);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetOffsetDacBits (UINT slot, UINT pin, STEPREG bits);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetFilterInputConnect (UINT slot, UINT pin, DIGHSB_CONN_TYPE connect);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetCompensationDacBits(UINT slot, UINT pin, DIGHSB_COMPDAC_TYPE dac,STEPREG bits);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSetClkDividers(UINT slot,UINT vcoDivider,UINT clkDivider);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbSet10MHzClock(UINT slot,DIGHSB_10MHZ_CLK clk);


// Write Binary Data To Memory:  Slot and Pin arguments are not tested; pin=={1 or 2}
// "UINT inc" argument indicates to WriteBlock() if *waveArray is a single point reference
// inc==0 implies *waveArray is single point; inc!=0 implies *waveArray has multiple points
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbLoad16BitData (  
                            UINT   slot,
                            UINT   pin,
                            ULONG  startAddress,
                            ULONG  numPoints,
                            BOOL   complex,
                            USHORT *waveArray,
                            UINT   inc
                            );

C_DRIVER_API IDRIVERS_API STISTATUS DigHsbLoad32BitData (  
                            UINT     slot,
                            UINT     pin,
                            ULONG    startAddress,
                            ULONG    numPoints,
                            BOOL     complex,
                            ULONG   *waveArray,
                            UINT     inc
                            );

// set up backplane and WFMC and syncbus connection
C_DRIVER_API              void DigHsbSyncBusDirectionControl (UINT slot,SYNCBUS_LINE line,UINT direction);
C_DRIVER_API IDRIVERS_API void DigHsbDdsSetFrequency(UINT slot,DIGHSB_DDS dds, double frequency);
C_DRIVER_API IDRIVERS_API STISTATUS  DigHsbSetDDS(UINT slot,DIGHSB_DDS dds,unsigned64 tuningWord);
C_DRIVER_API IDRIVERS_API float DigHsbReadADC(UINT slot,UINT chan);
C_DRIVER_API IDRIVERS_API USHORT DigHsbReadADCBits(UINT slot,UINT chan);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadADCFifo(UINT slot,UINT chan, float * dataArray );
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbReadADCFifoBits(UINT slot,UINT chan, unsigned short * dataArray );
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbEmptyFifo(UINT slot,UINT chan);

// Load marker data to memory for playback (WSS application)
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbLoadMarker (
                           UINT slot, 
                           UINT pin, 
                           ULONG startAddress, 
                           ULONG numPoints, 
                           USHORT *markerArray
                          );
C_DRIVER_API IDRIVERS_API BOOL      DigHsbSyncShadow(UINT slot);
// Function to determine if DIGHSB can operate in burst mode
C_DRIVER_API                   BOOL DigHsbGoodForBurst (UINT slot,UINT pin);

C_DRIVER_API              STISTATUS DigHsbGotoStoredState (UINT slots, UINT channels, const DigHsbChannelState& storedState);

C_DRIVER_API IDRIVERS_API STISTATUS DigHsbDumpAllRelaysInfo(UINT slot,UINT chan);

C_DRIVER_API IDRIVERS_API STISTATUS DigHsbCloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
C_DRIVER_API IDRIVERS_API STISTATUS DigHsbOpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits);
// ------------- 
#ifdef __cplusplus
StiDigHsbBoard* DigHsbGetTestHeadBoard(UINT slot);
void DigHsbGdtStart (UINT slot, UINT pin, const DigHsbChannelState& editState);
#endif

#endif        // DIG_IDriver_H
