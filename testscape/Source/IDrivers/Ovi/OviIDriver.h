/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#ifndef ViIDriver_H
#define ViIDriver_H

#include "ViBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Vi primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Vi board register map.

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001
#define VI_SYNCBUS_CONTROL      0x0008
#define VI_CONTROL_STATUS       0x0009
#define ALARM_REGISTER          0x000A
#define AVERAGE_DELAY           0x000B
#define AVERAGE_NUMBER          0x000C
#define SAMPLE_COUNT            0x000D
#define MUX_CONTROL_REGISTER    0x000E
#define TEMPERATURE_REGISTER    0x000F
#define ALARM_REGISTER2         0x0010
#define DATAFIFO                0x0020
#define ADC_DIAGNOSTICS         0x0021

#define FORCE_RELAYS            0x0048
#define SENSE_RELAYS            0x0049
#define CALIBRATION_RELAYS      0x004A
#define CBITS                   0x004B
#define TMUX_DIAG               0x004F
#define ANALOG_BUS_RELAYS       0x004C

#define CHANNEL_REGISTER_BASE    0x0050


#define CHANNEL_CONTROL_BASE    0x0050
#define CHANNEL_CONTROL_INC     1
#define FORCE_DAC_BASE          0x0058
#define FORCE_DAC_INC           1
#define CLAMPA_DAC_BASE         0x0060
#define CLAMPB_DAC_BASE         0x0061
#define CLAMP_DAC_INC           2

#define CLAMP_DAC_BASE          0x0070  // VI 16
#define VI_CMR_DAC_BASE         0x0080  // VI 16B

C_DRIVER_API IDRIVERS_API STISTATUS ViSetVoltage (UINT   slot, 
								    UINT   pin, 
								    double forceVoltage,
								    double iClampHi,
								    double iClampLo,
                                    VI_RANGES vRange,
                                    VI_RANGES clampRange,
                                    VI_CONTROL_MODE mode);

C_DRIVER_API IDRIVERS_API STISTATUS ViSetCurrent (UINT   slot, 
								    UINT   pin, 
							    	double forceCurrent,
								    double iClampHi,
								    double iClampLo,
                                    VI_RANGES iRange,
                                    VI_RANGES measureRange,
                                    VI_CONTROL_MODE mode);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetCurrentRange(UINT slot, UINT pin, VI_RANGES iRange,
                                    VI_RANGES measureRange, VI_CONTROL_MODE mode);
C_DRIVER_API IDRIVERS_API STISTATUS OviConnectModulation(UINT slot, UINT pin, OVI_MODULATION mode);
C_DRIVER_API IDRIVERS_API STISTATUS OviDisconnectModulation(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetMeasure  (UINT slot, UINT pin, VI_CHANNEL_MODE measureMode, VI_RANGES measureRange, BOOL adjustCurrentClamps = FALSE);
C_DRIVER_API IDRIVERS_API STISTATUS ViMeasureSetup(UINT slot, UINT pin, UINT pinDiff, VI_CHANNEL_MODE mode, VI_MEASURE_MODE measureMode, 
                                                   int samples, double period, SYNCBUS_LINE line, BOOL resetFifo);
C_DRIVER_API IDRIVERS_API STISTATUS ViWaitForFifoCount   (UINT slot, int unreadCount, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS ViWaitForMeasure     (UINT slot, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS ViReadMeasured       (UINT slot, double* results, int samples);
C_DRIVER_API IDRIVERS_API double    ViReadMeasuredAverage(UINT slot, int samples);

C_DRIVER_API IDRIVERS_API STISTATUS ViMeasureVoltage(UINT slot, UINT pin, double* results, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS ViMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS ViMeasureDifferential(UINT slotHi, UINT pinHi, UINT pinLo, double* results, int samples, double period);
C_DRIVER_API IDRIVERS_API double    ViMeasureAverageVoltage(UINT slot, UINT pin, int samples, double period);
C_DRIVER_API IDRIVERS_API double    ViMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period);
C_DRIVER_API IDRIVERS_API double    ViMeasureAverageDifferential(UINT slotHi, UINT pinHi, UINT pinLo, int samples, double period);
C_DRIVER_API IDRIVERS_API int    	ViGetSetupSampleCount(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS ViConnectLocalGroundSense (UINT slot, VI_RELAY_COMMAND command);
C_DRIVER_API IDRIVERS_API STISTATUS ViReadData (UINT slot, STEPREG* results, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetRelays(UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set);
C_DRIVER_API IDRIVERS_API STISTATUS OviSetCBits(UINT slot, UINT pin, VI_RELAY_COMMAND command);
C_DRIVER_API IDRIVERS_API VI_ALARM_STATE ViClampAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      ViAnyClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      ViAnyTesterClampAlarms(void);
C_DRIVER_API IDRIVERS_API BOOL      ViTemperatureAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      ViAnyTemperatureAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      ViAnyTesterTemperatureAlarms(void);
C_DRIVER_API IDRIVERS_API STISTATUS ViClearClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS ViClearTesterClampAlarms(void);
C_DRIVER_API IDRIVERS_API STISTATUS ViClearTemperatureAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS ViClearTesterTemperatureAlarms(void);
C_DRIVER_API IDRIVERS_API STISTATUS ViBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS ViAllBoardInit (void);
C_DRIVER_API IDRIVERS_API STISTATUS ViChannelInit (UINT* slot, UINT* pin, UINT pinCount);
C_DRIVER_API IDRIVERS_API BOOL      ViSyncShadow(UINT slot);
C_DRIVER_API IDRIVERS_API double    ViGetRangeValue   (VI_RANGES range);
C_DRIVER_API IDRIVERS_API double    ViGetMVRangeValue (VI_RANGES range);
C_DRIVER_API IDRIVERS_API int       ViFIFOCount (UINT slot, UINT chan);  // SPR114552_DROTH
C_DRIVER_API IDRIVERS_API VI_RANGES ViFindIRangeEnum (UINT slot, double value);
C_DRIVER_API IDRIVERS_API VI_RANGES ViFindVRangeEnum (UINT slot, double value);
C_DRIVER_API IDRIVERS_API VI_RANGES ViFindMVRangeEnum(UINT slot, double value);
C_DRIVER_API IDRIVERS_API STISTATUS ViGetRange (UINT slot, UINT pin, VI_RANGES* range);
C_DRIVER_API              STISTATUS ViGotoStoredState (UINT slots, UINT channels, const ViChannelState& storedState);
C_DRIVER_API              STISTATUS ViTestAndUpdateState (UINT slots, UINT channels, ViChannelState& storedState);
#ifdef __cplusplus
C_DRIVER_API IDRIVERS_API STISTATUS ViAssignUForceCalPoints( UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts );
C_DRIVER_API IDRIVERS_API STISTATUS ViAssignUMeasureCalPoints( UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts );
C_DRIVER_API IDRIVERS_API STISTATUS ViSetVCalMode( UINT slot, VI_CAL_MODE mode );
C_DRIVER_API IDRIVERS_API STISTATUS ViGetVCalMode( UINT slot, VI_CAL_MODE &mode );
C_DRIVER_API IDRIVERS_API STISTATUS ViSetVCalPnts( UINT slot, const DoubleArr &p );
C_DRIVER_API IDRIVERS_API STISTATUS ViGetVCalPnts( UINT slot, DoubleArr &p );
#endif
C_DRIVER_API IDRIVERS_API STISTATUS ViSetCMR           (UINT slot, UINT pin, STEPREG   cmr);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetForceGain     (UINT slot, UINT pin, VI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetForceOffset   (UINT slot, UINT pin, VI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetMeasureGain   (UINT slot, UINT pin, VI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetMeasureOffset (UINT slot, UINT pin, VI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetDifferentialGain   (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double value);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetDifferentialOffset (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double value);
C_DRIVER_API IDRIVERS_API STISTATUS ViConnectAnalogBus (UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set); 
C_DRIVER_API IDRIVERS_API STISTATUS ViGateOn           (UINT slot, UINT pin, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS ViGateOff          (UINT slot, UINT pin, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS ViGateAllChannelsOff (void); 
C_DRIVER_API IDRIVERS_API STISTATUS ViConnect         (UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate, double hotSwitchRelayDelay);
C_DRIVER_API IDRIVERS_API STISTATUS ViConnectP        (UINT* slot, UINT* pin, UINT pinCount, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS ViConnectAnalog   (UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS ViDisconnect      (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS ViDisconnectP     (UINT* slot, UINT* pin, UINT pinCount);
C_DRIVER_API IDRIVERS_API STISTATUS ViSetVi16BExtended(UINT slot, BOOL extended);

C_DRIVER_API IDRIVERS_API BOOL      ViIsGatedOff(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      ViIsGatedOn (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      ViIsOvi     (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      ViIsVi16    (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      ViIsVi16B   (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      ViIsRangeValid  (UINT slot, VI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      ViIsIRangeValid (UINT slot, VI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      ViIsVRangeValid (UINT slot, VI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      ViIsMVRangeValid(UINT slot, VI_RANGES range);
C_DRIVER_API IDRIVERS_API UINT      ViChannelCount  (UINT slot);

C_DRIVER_API IDRIVERS_API BOOL      ViCheckClamps   (double clampHi, double clampLo, double clampRange, double clampMax);
C_DRIVER_API IDRIVERS_API BOOL      ViCheckMagnitude(double magnitude, double range);
C_DRIVER_API IDRIVERS_API BOOL      ViCheckVi16BVoltageMagnitude (UINT slot, UINT pin, double magnitude);
C_DRIVER_API IDRIVERS_API BOOL      ViCheckVi16BCurrentMagnitude (UINT slot ,UINT pin, double magnitude);
C_DRIVER_API IDRIVERS_API BOOL      ViCheckVi16BClamps           (UINT slot, UINT pin, double clampHi, double clampLo);

C_DRIVER_API IDRIVERS_API STISTATUS ViClearFifo(UINT slot);

#ifdef __cplusplus
extern StiViBoard* ViGetTestHeadBoard (UINT slot);
#endif
#endif
