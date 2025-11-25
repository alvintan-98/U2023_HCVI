/*
 * Copyright (c) 2001 StepTech Inc.
 * All Rights Reserved
 */
#ifndef PpviIDriver_H
#define PpviIDriver_H

#include "PpviBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Ppvi primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Ppvi board register map.

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001
#define PPVI_SYNCBUS_CONTROL    0x0008
#define PPVI_CONTROL_STATUS     0x0009
#define CLAMP_ALARM_REGISTER    0x000A
#define AVERAGE_DELAY           0x000B
#define AVERAGE_NUMBER          0x000C
#define SAMPLE_COUNT            0x000D
#define MUX_CONTROL_REGISTER1   0x000E
#define MUX_CONTROL_REGISTER2   0x000F
#define RANGE_BASE              0x0010
#define POWER_CONFIG_BASE       0x0012
#define BANDWIDTH_BASE          0x0016
#define CLAMP_DAC               0x0020
#define GATEOFF_MODE_BASE       0x0030
#define POWER_TEMP_FLAG         0x0032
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
#define RELAY_CAL_MOD           0x0061
#define PP_FORCE_DAC_BASE       0x0080
#define PP_FORCE_GATE_DAC_BASE  0x0081
#define CMR_DAC_BASE            0x0090
#define ANALOG_CMR_DAC          0x0098
#define ANALOG_SPARE_DAC        0x0099

C_DRIVER_API IDRIVERS_API STISTATUS PpviBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS PpviChannelInit (UINT* slots, UINT* pins, UINT pinCount);
C_DRIVER_API IDRIVERS_API int       PpviFIFOCount (UINT slot, UINT chan);  // SPR114552_DROTH
C_DRIVER_API IDRIVERS_API BOOL      PpviSyncShadow(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS PpviBoardReset(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetVoltage (UINT   slot, 
								    UINT   pin, 
								    double forceVoltage,
                                    PPVI_RANGES vRange,
                                    double bandWidth,
                                    BOOL ampMeterCompensation);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetCurrent (UINT   slot, 
								    UINT   pin, 
							    	double forceCurrent,
                                    PPVI_RANGES iRange,
                                    double bandWidth,
                                    BOOL ampMeterCompensation);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetVClamps (UINT   slot, 
								    UINT   pin, 
								    double vClampHi,
								    double vClampLo,
                                    PPVI_RANGES clampRange);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetIClamps (UINT   slot, 
								    UINT   pin, 
								    double vClampHi,
								    double vClampLo,
                                    PPVI_RANGES clampRange);

C_DRIVER_API IDRIVERS_API STISTATUS PpviSetBandWidth (UINT slot, UINT pin, double bandWidth);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetMeasure(UINT slot, UINT pin, PPVI_CHANNEL_MODE measureMode, PPVI_RANGES measureRange);
C_DRIVER_API IDRIVERS_API STISTATUS PpviClearFifo(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS PpviMeasureSetup(UINT slot, UINT pin, UINT pinDiff, PPVI_MEASURE_MODE measureMode, 
                                                     int samples, double period, SYNCBUS_LINE line, BOOL resetFifo);
C_DRIVER_API IDRIVERS_API STISTATUS PpviMeasureIntoFifo     (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS PpviWaitForFifoCount    (UINT slot, int unreadCount, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS PpviWaitForMeasure      (UINT slot, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS PpviReadMeasured        (UINT slot, double* results, int samples);
C_DRIVER_API IDRIVERS_API double    PpviReadMeasuredAverage (UINT slot, int samples);

C_DRIVER_API IDRIVERS_API STISTATUS PpviMeasureVoltage(UINT slot, UINT pin, double* results, PPVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS PpviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS PpviMeasureVMeter (UINT slot, UINT pin, double* results, PPVI_CHANNEL_MODE meterMode, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS PpviMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, PPVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    PpviMeasureAverageVoltage(UINT slot, UINT pin, PPVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    PpviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period);
C_DRIVER_API IDRIVERS_API double    PpviMeasureAverageVMeter (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period);
C_DRIVER_API IDRIVERS_API double    PpviMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, PPVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    PpviMeasureRail          (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period);
C_DRIVER_API IDRIVERS_API double    PpviMeasureRailPercentage(UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period);

C_DRIVER_API IDRIVERS_API STISTATUS PpviGateOn    (UINT slot, UINT pin, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS PpviGateOff   (UINT slot, UINT pin, PPVI_GATEOFF_MODE, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS PpviGateAllChannelsOn  (void); 
C_DRIVER_API IDRIVERS_API STISTATUS PpviGateAllChannelsOff (PPVI_GATEOFF_MODE mode); 
C_DRIVER_API IDRIVERS_API BOOL      PpviIsGatedOff(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsGatedOn (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS PpviConnect         (UINT slot, UINT pin, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS PpviDisconnect      (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS PpviConnectP        (UINT* slot, UINT* pin, UINT pinCount, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS PpviDisconnectP     (UINT* slot, UINT* pin, UINT pinCount);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetRelays       (UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_RELAY_SET set);
C_DRIVER_API IDRIVERS_API STISTATUS PpviConnectModulationIncomplete(UINT slot, UINT pin, PPVI_MODULATION_SOURCE_INCOMPLETE source, PPVI_MODULATION mode);
C_DRIVER_API IDRIVERS_API STISTATUS PpviConnectModulation(UINT slot, UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode);
C_DRIVER_API IDRIVERS_API STISTATUS PpviDisconnectModulation(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetModulationRelay  (UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_MOD_RELAY relay);
C_DRIVER_API IDRIVERS_API STISTATUS PpviConnectMeasureSense    (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS PpviDisconnectMeasureSense (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS PpviSetPowerRails (UINT slot, UINT pin, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail);
C_DRIVER_API IDRIVERS_API STISTATUS PpviPulseSetup(UINT slot, UINT pin, double gateOnTime, 
                                                   PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS PpviResetWatchdog     (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS PpviWaitForPulseReady (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS PpviCreatePulse       (UINT* slot, UINT* pin, UINT pinCount, PpviChannelState& pulseState);

C_DRIVER_API IDRIVERS_API STISTATUS PpviConnectLocalGroundSense (UINT slot, PPVI_RELAY_COMMAND command);
C_DRIVER_API IDRIVERS_API PPVI_CLAMP_ALARM_STATE PpviClampAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      PpviAnyClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      PpviAnyTesterClampAlarms(void);
C_DRIVER_API IDRIVERS_API PPVI_GATE_ALARM_STATE PpviGateAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      PpviAnyGateAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      PpviAnyTesterGateAlarms(void);
C_DRIVER_API IDRIVERS_API STISTATUS PpviClearClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS PpviClearTesterClampAlarms(void);
C_DRIVER_API IDRIVERS_API STISTATUS PpviClearGateAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS PpviClearTesterGateAlarms(void);

C_DRIVER_API IDRIVERS_API BOOL      PpviIsHighPowerOn(UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsAllHighPowerOn(void);

C_DRIVER_API IDRIVERS_API STISTATUS PpviSetForceGain     (UINT slot, UINT pin, PPVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetForceOffset   (UINT slot, UINT pin, PPVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetMeasureGain   (UINT slot, UINT pin, PPVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetMeasureOffset (UINT slot, UINT pin, PPVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetVMeterGain    (UINT slot, UINT pin, PPVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetVMeterOffset  (UINT slot, UINT pin, PPVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetLowZOffset    (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetHighZOffset   (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetCMR           (UINT slot, UINT pin, STEPREG value);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetAnalogCMR     (UINT slot, UINT pinHi, UINT pinLo, STEPREG value);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetVMeterCMR     (UINT slot, UINT pinHi, UINT pinLo, STEPREG value);
C_DRIVER_API IDRIVERS_API STISTATUS PpviSetAnalogSpare   (UINT slot, STEPREG value);

C_DRIVER_API              STISTATUS PpviGotoStoredState  (UINT slots, UINT channels, const PpviChannelState& storedState);
C_DRIVER_API              STISTATUS PpviTestAndUpdateState (UINT slots, UINT channels, PpviChannelState& storedState);

C_DRIVER_API IDRIVERS_API BOOL      PpviIsRangeValid  (UINT slot, PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsIRangeValid (UINT slot, PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsVRangeValid (UINT slot, PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsVRangeValidNoMod (UINT slot, PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsCIRangeValid(UINT slot, PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsCVRangeValid(UINT slot, PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      PpviIsMVRangeValid(UINT slot, PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API UINT      PpviChannelCount  (UINT slot);
C_DRIVER_API IDRIVERS_API int       PpviGetProgramedSamples (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API PPVI_RANGES PpviFindIRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API PPVI_RANGES PpviFindVRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API PPVI_RANGES PpviFindMVRangeEnum   (double range);
C_DRIVER_API IDRIVERS_API double    PpviGetRangeValue   (PPVI_RANGES range);
C_DRIVER_API IDRIVERS_API double    PpviGetMVRangeValue (PPVI_RANGES range);

#ifdef __cplusplus
extern StiPpviBoard* PpviGetTestHeadBoard (UINT slot);
extern PpviHardwareStatus* PpviGetHs (UINT slot);
#endif
#endif
