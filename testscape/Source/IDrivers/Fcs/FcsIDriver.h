/*
 * Copyright (c) 2001 StepTech Inc.
 * All Rights Reserved
 */
#ifndef FcsIDriver_H
#define FcsIDriver_H

#include "FcsBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Fcs primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Fcs board register map.

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001
#define FCS_SYNCBUS_CONTROL     0x0008
#define FCS_CONTROL_STATUS      0x0009
#define CLAMP_ALARM_REGISTER    0x000A
#define AVERAGE_DELAY           0x000B
#define AVERAGE_NUMBER          0x000C
#define SAMPLE_COUNT            0x000D
#define MUX_CONTROL_REGISTER1   0x000E
#define MUX_CONTROL_REGISTER2   0x000F
#define RANGE_BASE              0x0010
#define POWER_CONFIG_BASE       0x0012  // Unused
#define VM_RANGE_BASE           0x0014
#define SHUTDOWN_ENABLE         0x0016
#define FCS_FORCE_DAC_BASE      0x0018
#define GATEOFF_MODE_BASE       0x0030
#define POWER_TEMP_FLAG         0x0032  // Unused
#define VICOR_CONTROL			0x0033
#define SYNCBUS_DIRECTION       0x0034
#define SYNCBUS_SELECTION       0x0035
#define GATE_CONTROL            0x0038
#define GATE_TIME               0x003A
#define CPU_GATE_ON             0x003C
#define CPU_GATE_OFF            0x003D
#define GATE_ALARM_REGISTER     0x0040
#define WATCHDOG_RESET          0x0040
#define WATCHDOG_STATE_BASE     0x0048
#define PP_DATAFIFO             0x0050
#define PP_ADC_DIAGNOSTICS      0x0051
#define RELAY_FORCE_SENSE       0x0060
#define RELAY_CAL               0x0061
#define ANALOG_CMR_DAC          0x0098
#define ANALOG_SPARE_DAC        0x0099

C_DRIVER_API IDRIVERS_API STISTATUS FcsBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      FcsSyncShadow(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS FcsBoardReset(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetCurrent(UINT slot, UINT pin, double forceCurrent, FCS_RANGES iRange);
C_DRIVER_API IDRIVERS_API STISTATUS FcsShutdownEnable(UINT slot, UINT pin, BOOL enable);

C_DRIVER_API IDRIVERS_API STISTATUS FcsSetMeasure(UINT slot, UINT pin, FCS_CHANNEL_MODE measureMode, FCS_RANGES measureRange);
C_DRIVER_API IDRIVERS_API STISTATUS FcsMeasureSetup(UINT slot, UINT pin, UINT pinDiff, FCS_MEASURE_MODE measureMode, 
                                                    int samples, double period, SYNCBUS_LINE line, BOOL resetFifo);
C_DRIVER_API IDRIVERS_API STISTATUS FcsMeasureIntoFifo(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS FcsReadMeasured        (UINT slot, double* results, int samples);
C_DRIVER_API IDRIVERS_API double    FcsReadMeasuredAverage (UINT slot, int samples);

C_DRIVER_API IDRIVERS_API STISTATUS FcsMeasureVoltage       (UINT slot, UINT pin, double* results, FCS_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    FcsMeasureAverageVoltage(UINT slot, UINT pin, FCS_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    FcsMeasureRail          (UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples, double period);
C_DRIVER_API IDRIVERS_API double    FcsMeasureRailPercentage(UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples, double period);

C_DRIVER_API IDRIVERS_API STISTATUS FcsGateOn    (UINT slot, UINT pin, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS FcsGateOff   (UINT slot, UINT pin, FCS_GATEOFF_MODE, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS FcsGateAllChannelsOn  (void); 
C_DRIVER_API IDRIVERS_API STISTATUS FcsGateAllChannelsOff (FCS_GATEOFF_MODE mode); 
C_DRIVER_API IDRIVERS_API BOOL      FcsIsGatedOff(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      FcsIsGatedOn (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS FcsConnect         (UINT slot, UINT pin, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS FcsDisconnect      (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS FcsConnectP        (UINT* slot, UINT* pin, UINT pinCount, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS FcsDisconnectP     (UINT* slot, UINT* pin, UINT pinCount);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetCalRelays    (UINT slot, FCS_RELAY_COMMAND command, FCS_CAL_RELAY_SET set);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetRelays       (UINT slot, UINT pin, FCS_RELAY_COMMAND command, FCS_RELAY_SET set);
C_DRIVER_API IDRIVERS_API STISTATUS FcsConnectMeasureSense    (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS FcsDisconnectMeasureSense (UINT slot, UINT pin);

//C_DRIVER_API IDRIVERS_API STISTATUS FcsSetPowerRails (UINT slot, UINT pin, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail);
C_DRIVER_API IDRIVERS_API STISTATUS FcsPulseSetup(UINT slot, UINT pin, double gateOnTime, 
                                                   FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS FcsResetWatchdog     (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS FcsWaitForPulseReady (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API BOOL      FcsUnderCurrentAlarms   (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      FcsAnyUnderCurrentAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      FcsAnyTesterUnderCurrentAlarms(void);
C_DRIVER_API IDRIVERS_API FCS_OVER_DRIVE_ALARM_STATE FcsOverDriveAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      FcsAnyOverDriveAlarms   (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      FcsAnyTesterOverDriveAlarms(void);
C_DRIVER_API IDRIVERS_API FCS_GATE_ALARM_STATE FcsGateAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      FcsAnyGateAlarms        (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      FcsAnyTesterGateAlarms  (void);
C_DRIVER_API IDRIVERS_API STISTATUS FcsClearOverDriveAlarms (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS FcsClearTesterOverDriveAlarms(void);
C_DRIVER_API IDRIVERS_API STISTATUS FcsClearGateAlarms      (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS FcsClearTesterGateAlarms(void);

C_DRIVER_API IDRIVERS_API BOOL      FcsIsHighPowerOn    (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      FcsIsAllHighPowerOn (void);

C_DRIVER_API IDRIVERS_API STISTATUS FcsSetForceGain     (UINT slot, UINT pin, FCS_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetForceOffset   (UINT slot, UINT pin, FCS_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetMeasureGain   (UINT slot, UINT pin, FCS_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetMeasureOffset (UINT slot, UINT pin, FCS_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetAnalogCMR     (UINT slot, UINT pin, STEPREG value);
C_DRIVER_API IDRIVERS_API STISTATUS FcsSetAnalogSpare   (UINT slot, STEPREG value);

C_DRIVER_API IDRIVERS_API BOOL      FcsIsRangeValid  (UINT slot, FCS_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      FcsIsIRangeValid (UINT slot, FCS_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      FcsIsVRangeValid (UINT slot, FCS_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      FcsIsMVRangeValid(UINT slot, FCS_RANGES range);
C_DRIVER_API IDRIVERS_API UINT      FcsChannelCount  (UINT slot);
C_DRIVER_API IDRIVERS_API int       FcsGetProgramedSamples (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API FCS_RANGES FcsFindIRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API FCS_RANGES FcsFindVRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API FCS_RANGES FcsFindMVRangeEnum   (double range);
C_DRIVER_API IDRIVERS_API double    FcsGetRangeValue   (FCS_RANGES range);
C_DRIVER_API IDRIVERS_API double    FcsGetMVRangeValue (FCS_RANGES range);

#ifdef __cplusplus
extern StiFcsBoard* FcsGetTestHeadBoard (UINT slot);
extern FcsHardwareStatus* FcsGetHs (UINT slot);
#endif
#endif
