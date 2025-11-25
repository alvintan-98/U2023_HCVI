/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef HcoviIDriver_H
#define HcoviIDriver_H

#include "HcoviBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Hcovi primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Hcovi board register map.

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001
#define HCOVI_SYNCBUS_CONTROL   0x0008
#define HCOVI_CONTROL_STATUS    0x0009
#define CLAMP_ALARM_REGISTER    0x000A
#define AVERAGE_DELAY           0x000B
#define AVERAGE_NUMBER          0x000C
#define SAMPLE_COUNT            0x000D
#define MUX_CONTROL_REGISTER    0x000E
#define TEMPERATURE_ALARMS      0x000F
#define HV_DATAFIFO             0x0020
#define HV_ADC_DIAGNOSTICS      0x0021
#define RELAY_FORCE             0x0048
#define RELAY_SENSE             0x0049
#define RELAY_ANALOG            0x004A
#define RELAY_CALIBRATION       0x004B
#define RELAY_DIFF              0x004C
#define RELAY_CBITS             0x004D
#define RELAY_ISENSE_ANALOG     0x004E
#define RELAY_ISHARE_SLAVE      0x0050
#define RELAY_ISHARE_EXT        0x0051
#define CPU_GATE_ON             0x0052
#define CPU_GATE_OFF            0x0053
#define RANGE_BASE              0x0060
#define FORCE_DAC_BASE          0x0068
#define COMPENSATION_BASE       0x0070
#define CLAMP_DAC_BASE          0x0080

C_DRIVER_API IDRIVERS_API STISTATUS HcoviBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviChannelInit (UINT* slots, UINT* pins, UINT pinCount);
C_DRIVER_API IDRIVERS_API int       HcoviFIFOCount (UINT slot, UINT chan);  // SPR114552_DROTH
C_DRIVER_API IDRIVERS_API void      HcoviResetFIFO (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      HcoviSyncShadow(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetVoltage (UINT   slot, 
								    UINT   pin, 
								    double forceVoltage,
                                    double iClampHi,
                                    double iClampLo,
                                    HCOVI_RANGES iMeasureRange,
                                    HCOVI_RANGES vRange);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetCurrent (UINT   slot, 
								    UINT   pin, 
							    	double forceCurrent,
                                    double vClampHi,
                                    double vClampLo,
                                    HCOVI_RANGES iRange);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetCompensation (UINT slot, 
								    UINT              pin, 
                                    HCOVI_COMP_GAIN1  gain1,
                                    HCOVI_COMP_GAIN2  gain2,
                                    HCOVI_COMP_TIME   compTime,
                                    HCOVI_COMP_DCTEST dcTest);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetCompensationUser  (UINT slot, UINT pin, double gain, double time);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetCompensationByCap (UINT slot, UINT pin, double capacitance, double iRange, double gain, double time);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetCompensationByCapOnly (UINT slot, UINT pin, double capacitance);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetCurrentRange(UINT slot, UINT pin, HCOVI_RANGES iRange);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetMeasure(UINT slot, UINT pin, HCOVI_CHANNEL_MODE measureMode, HCOVI_RANGES measureRange, BOOL adjustCurrentClamps);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviMeasureSetup(UINT slot, UINT pin, UINT pinDiff, HCOVI_MEASURE_MODE measureMode, 
                                    int samples, double period, SYNCBUS_LINE line, BOOL resetFifo);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviWaitForFifoCount    (UINT slot, int unreadCount, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviWaitForMeasure      (UINT slot, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviReadMeasured        (UINT slot, double* results, int samples);
C_DRIVER_API IDRIVERS_API double    HcoviReadMeasuredAverage (UINT slot, int samples);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviMeasureVoltage(UINT slot, UINT pin, double* results, HCOVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviMeasureParallelCurrent(UINT slot, UINT pin, double* results, int samples, double period);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, HCOVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    HcoviMeasureAverageVoltage(UINT slot, UINT pin, HCOVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    HcoviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period);
C_DRIVER_API IDRIVERS_API double    HcoviMeasureAverageParallelCurrent(UINT slot, UINT pin, int samples, double period);

C_DRIVER_API IDRIVERS_API double    HcoviMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HCOVI_RANGES measureRange, int samples, double period);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviGateOn    (UINT slot, UINT pin, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS HcoviGateOff   (UINT slot, UINT pin, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS HcoviGateAllChannelsOff (void); 
C_DRIVER_API IDRIVERS_API BOOL      HcoviIsGatedOff(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      HcoviIsGatedOn (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviConnect         (UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviConnectAnalog   (UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviDisconnect      (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviConnectP        (UINT* slot, UINT* pin, UINT pinCount, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviDisconnectP     (UINT* slot, UINT* pin, UINT pinCount);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetRelays       (UINT slot, UINT pin, HCOVI_RELAY_COMMAND command, HCOVI_RELAY_SET set);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetCBits        (UINT slot, UINT pin, HCOVI_RELAY_COMMAND command);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetIParallel    (UINT slot, UINT masterPin, UINT* slavePins, UINT pinCount, BOOL parallel);
C_DRIVER_API IDRIVERS_API BOOL      HcoviPossibleSlave   (UINT slot, UINT masterPin, UINT slavePin);
C_DRIVER_API IDRIVERS_API BOOL      HcoviPossibleMaster  (UINT slot, UINT masterPin);
C_DRIVER_API IDRIVERS_API UINT      HcoviParallelChannels(UINT slot, UINT masterPin);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviParallelReset   (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviParallelResetByMasterPin   (UINT slot, UINT masterPin);
C_DRIVER_API IDRIVERS_API void      HcoviTesterParallelReset (void);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviConnectLocalGroundSense (UINT slot, HCOVI_RELAY_COMMAND command);
C_DRIVER_API IDRIVERS_API HCOVI_CLAMP_ALARM_STATE HcoviClampAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      HcoviAnyClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviClearClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      HcoviTemperatureAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviClearTemperatureAlarms(UINT slot);

C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetForceGain     (UINT slot, UINT pin, HCOVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetForceOffset   (UINT slot, UINT pin, HCOVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetMeasureGain   (UINT slot, UINT pin, HCOVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetMeasureOffset (UINT slot, UINT pin, HCOVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetParallelMeasureGain     (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS HcoviSetParallelMeasureOffset   (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double offset);

C_DRIVER_API IDRIVERS_API BOOL      HcoviIsRangeValid  (UINT slot, HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HcoviIsIRangeValid (UINT slot, HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HcoviIsVRangeValid (UINT slot, HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HcoviIsCIRangeValid(UINT slot, HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HcoviIsCVRangeValid(UINT slot, HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HcoviIsMVRangeValid(UINT slot, HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API UINT      HcoviChannelCount  (UINT slot);
C_DRIVER_API IDRIVERS_API HCOVI_RANGES HcoviFindIRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API HCOVI_RANGES HcoviFindVRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API HCOVI_RANGES HcoviFindMVRangeEnum   (double range);
C_DRIVER_API IDRIVERS_API double    HcoviGetRangeValue   (HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API double    HcoviGetMVRangeValue (HCOVI_RANGES range);
C_DRIVER_API IDRIVERS_API HCOVI_COMP_TIME HcoviGetCompensationTime (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API void      HcoviGetCompensationUser (UINT slot, UINT pin, double& gain, double& time);

C_DRIVER_API              STISTATUS HcoviGotoStoredState (UINT slots, UINT channels, const HcoviChannelState& storedState);
C_DRIVER_API              STISTATUS HcoviTestAndUpdateState (UINT slots, UINT channels, HcoviChannelState& storedState);

C_DRIVER_API IDRIVERS_API BOOL      HcoviCheckClamps   (double clampHi, double clampLo, double clampMax);
C_DRIVER_API IDRIVERS_API BOOL      HcoviCheckMagnitude(double magnitude, double range);

#ifdef __cplusplus
extern StiHcoviBoard* HcoviGetTestHeadBoard (UINT slot);
#endif
#endif
