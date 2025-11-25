/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef HvviIDriver_H
#define HvviIDriver_H

#include "HvviBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Hvvi primitive level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Hvvi board register map.

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001
#define HVVI_SYNCBUS_CONTROL    0x0008
#define HVVI_CONTROL_STATUS     0x0009
#define CLAMP_ALARM_REGISTER    0x000A
#define AVERAGE_DELAY           0x000B
#define AVERAGE_NUMBER          0x000C
#define SAMPLE_COUNT            0x000D
#define MUX_CONTROL_REGISTER1   0x000E
#define MUX_CONTROL_REGISTER2   0x000F
#define RANGE_BASE              0x0010
#define BANDWIDTH_BASE          0x0018
#define CLAMP_DAC_BASE          0x0020
#define GATEOFF_MODE_BASE       0x0030
#define GATE_CONTROL            0x0038
#define RAILS_CONTROL           0x0039 // HVVIx
#define GATE_TIME               0x003A
#define CPU_GATE_ON             0x003C
#define CPU_GATE_OFF            0x003D
#define GATE_ALARM_REGISTER     0x0040
#define WATCHDOG_RESET          0x0040
#define WATCHDOG_STATE_BASE     0x0048
#define HV_DATAFIFO             0x0050
#define HV_ADC_DIAGNOSTICS      0x0051
#define RELAY_FORCE_SENSE       0x0060
#define RELAY_CAL_MOD           0x0061
#define PP_FORCE_DAC_BASE       0x0080
#define PP_FORCE_GATE_DAC_BASE  0x0081
#define CMR_DAC_BASE            0x0090
#define ANALOG_CMR_DAC          0x0098
#define ANALOG_SPARE_DAC        0x0099
#define TD_CONTROL_BASE         0x00A0 // HVVIx Transient Detect (TD)
#define TD_DAC_DATA             0x00A8 // HVVIx
#define TD_DAC_CONTROL          0x00A9 // HVVIx
#define IPM_ADC_CONTROL_DATA    0x00AA // HVVIx Intelligent Power Metering (IPM)
#define IPM_MODE_TIME           0x00AB // HVVIx
#define IPM_FIFO_CONTROL_DATA   0x00AC // HVVIx
#define IPM_POWER_THRESHOLD     0x00AD // HVVIx
#define IPM_VOLTAGE_ZERO_CODE   0x00AE // HVVIx
#define IPM_CURRENT_ZERO_CODE   0x00AF // HVVIx
#define IPM_COOLING_CONSTANT    0x00B0 // HVVIx

#define	PAR_MEAS_SAMPLE_RATE	0x00B1	//	HVVIx	Parallel Measure
#define	PAR_MEAS_ADC_CONTROL	0x00B2	//	HVVIx
#define	PAR_EXT_CPLD_RDBACK		0x00B7	//	HVVIx	Extended CPLD readback from MRANGEs
#define	PAR_EXT_CPLD_VERSION	0x00B6	//	HVVIx	Extended CPLD version number

#define	PAR_MEAS_NUM_SAMPLES	0x0100	//	HVVIx	Number of samples
#define	PAR_MEAS_NUM_SAMPLES_1	0x0100	//	HVVIx
#define	PAR_MEAS_NUM_SAMPLES_2	0x0101	//	HVVIx
#define	PAR_MEAS_NUM_SAMPLES_3	0x0102	//	HVVIx
#define	PAR_MEAS_NUM_SAMPLES_4	0x0103	//	HVVIx
#define	PAR_MEAS_NUM_SAMPLES_5	0x0104	//	HVVIx
#define	PAR_MEAS_NUM_SAMPLES_6	0x0105	//	HVVIx
#define	PAR_MEAS_NUM_SAMPLES_7	0x0106	//	HVVIx
#define	PAR_MEAS_NUM_SAMPLES_8	0x0107	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT		0x0108	//	HVVIx	Sampling skip count
#define	PAR_MEAS_SKIP_COUNT_1	0x0108	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT_2	0x0109	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT_3	0x010A	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT_4	0x010B	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT_5	0x010C	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT_6	0x010D	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT_7	0x010E	//	HVVIx
#define	PAR_MEAS_SKIP_COUNT_8	0x010F	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL  		0x0110	//	HVVIx	Acquisition control register
#define	PAR_MEAS_ACQ_CTRL_1		0x0110	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL_2		0x0111	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL_3		0x0112	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL_4		0x0113	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL_5		0x0114	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL_6		0x0115	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL_7		0x0116	//	HVVIx
#define	PAR_MEAS_ACQ_CTRL_8		0x0117	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES  	0x0118	//	HVVIx	samples in FIFO
#define	PAR_MEAS_FIFO_SAMPLES_1	0x0118	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES_2	0x0119	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES_3	0x011A	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES_4	0x011B	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES_5	0x011C	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES_6	0x011D	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES_7	0x011E	//	HVVIx
#define	PAR_MEAS_FIFO_SAMPLES_8	0x011F	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG  	0x0120	//	HVVIx	FIFO measure tag
#define	PAR_MEAS_FIFO_MTAG_1	0x0120	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG_2	0x0121	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG_3	0x0122	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG_4	0x0123	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG_5	0x0124	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG_6	0x0125	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG_7	0x0126	//	HVVIx
#define	PAR_MEAS_FIFO_MTAG_8	0x0127	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT  	0x0128	//	HVVIx	FIFO results (4kS deep)
#define	PAR_MEAS_FIFO_RESULT_1	0x0128	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT_2	0x0129	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT_3	0x012A	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT_4	0x012B	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT_5	0x012C	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT_6	0x012D	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT_7	0x012E	//	HVVIx
#define	PAR_MEAS_FIFO_RESULT_8	0x012F	//	HVVIx

C_DRIVER_API IDRIVERS_API STISTATUS HvviBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HvviChannelInit (UINT* slots, UINT* pins, UINT pinCount);
C_DRIVER_API IDRIVERS_API STISTATUS HvviClearChannelFIFO(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API int       HvviFIFOCount 		(UINT slot );
C_DRIVER_API IDRIVERS_API int       HvviPinFIFOCount	(UINT slot, UINT pin );
C_DRIVER_API IDRIVERS_API BOOL      HvviSyncShadow		(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetVoltage (UINT   slot, 
								    UINT   pin, 
								    double forceVoltage,
                                    HVVI_RANGES vRange,
                                    double bandWidth, 
                                    BOOL ampMeterCompensation);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetCurrent (UINT   slot, 
								    UINT   pin, 
							    	double forceCurrent,
                                    HVVI_RANGES iRange,
                                    double bandWidth, 
                                    BOOL ampMeterCompensation);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetVClamps (UINT   slot, 
								    UINT   pin, 
								    double vClampHi,
								    double vClampLo,
                                    HVVI_RANGES clampRange);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetIClamps (UINT   slot, 
								    UINT   pin, 
								    double vClampHi,
								    double vClampLo,
                                    HVVI_RANGES clampRange);

C_DRIVER_API IDRIVERS_API STISTATUS HvviSetBandWidth (UINT slot, UINT pin, double bandWidth);
C_DRIVER_API IDRIVERS_API STISTATUS HvviGetBandWidth (UINT slot, UINT pin, double & bandWidth);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetMeasure			(UINT slot, UINT pin, HVVI_CHANNEL_MODE measureMode, HVVI_RANGES measureRange);
C_DRIVER_API IDRIVERS_API STISTATUS HvviMeasureSetup		(UINT slot, UINT pin, UINT pinDiff, HVVI_MEASURE_MODE measureMode, 
																	 int samples, double period, SYNCBUS_LINE line, BOOL resetFifo, bool waitEnable = TRUE);								//	central ADC
#if 0
C_DRIVER_API IDRIVERS_API STISTATUS HvviPinMeasureSetup		(UINT slot, UINT pin, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line );	//	parallel ADCs
#endif
C_DRIVER_API IDRIVERS_API STISTATUS HvviMeasureStart		(UINT slot, HVVI_CHANNEL_MODE measureMode );
C_DRIVER_API IDRIVERS_API STISTATUS HvviMeasureIntoFifo		(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HvviPinMeasureIntoFifo	(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HvviWaitForFifoCount    (UINT slot, int unreadCount, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS HvviWaitForPinFifoCount (UINT slot, UINT pin, int unreadCount, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS HvviWaitForMeasure      (UINT slot, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS HvviWaitForPinMeasure   (UINT slot, UINT pin, double timeout);
C_DRIVER_API IDRIVERS_API STISTATUS HvviReadMeasured        (UINT slot, double* results, int samples);
C_DRIVER_API IDRIVERS_API STISTATUS HvviReadPinMeasured     (UINT slot, UINT pin, double* results, int &samples);
C_DRIVER_API IDRIVERS_API double    HvviReadMeasuredAverage (UINT slot, int samples);
C_DRIVER_API IDRIVERS_API double    HvviReadPinMeasuredAverage (UINT slot, UINT pin, int &samples);

C_DRIVER_API IDRIVERS_API STISTATUS HvviMeasureVoltage(UINT slot, UINT pin, double* results, HVVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API STISTATUS HvviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period);

C_DRIVER_API IDRIVERS_API STISTATUS HvviMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, HVVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    HvviMeasureAverageVoltage(UINT slot, UINT pin, HVVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    HvviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period);

C_DRIVER_API IDRIVERS_API double    HvviMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HVVI_RANGES measureRange, int samples, double period);
C_DRIVER_API IDRIVERS_API double    HvviMeasureRail          (UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode, int samples, double period);
C_DRIVER_API IDRIVERS_API double    HvviMeasureRailPercentage(UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode, int samples, double period);

C_DRIVER_API IDRIVERS_API STISTATUS HvviGateOn    (UINT slot, UINT pin, BOOL report); 
C_DRIVER_API IDRIVERS_API STISTATUS HvviGateOff   (UINT slot, UINT pin, HVVI_GATEOFF_MODE, BOOL report); 

C_DRIVER_API IDRIVERS_API BOOL      HvviIsGatedOn (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS HvviConnect         (UINT slot, UINT pin, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS HvviDisconnect      (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS HvviConnectP        (UINT* slot, UINT* pin, UINT pinCount, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS HvviDisconnectP     (UINT* slot, UINT* pin, UINT pinCount);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetRelays       (UINT slot, UINT pin, HVVI_RELAY_COMMAND command, HVVI_RELAY_SET set);
C_DRIVER_API IDRIVERS_API STISTATUS HvviConnectModulationIncomplete(UINT slot, UINT pin, HVVI_MODULATION_SOURCE_INCOMPLETE source, HVVI_MODULATION mode);
C_DRIVER_API IDRIVERS_API STISTATUS HvviConnectModulation(UINT slot, UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode);
C_DRIVER_API IDRIVERS_API STISTATUS HvviDisconnectModulation(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetModulationRelay  (UINT slot, HVVI_RELAY_COMMAND command, HVVI_MOD_RELAY relay);

C_DRIVER_API IDRIVERS_API STISTATUS HvviPulseSetup(UINT slot, UINT pin, double gateOnTime, 
                                                   HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS HvviWaitForPulseReady (UINT  slot, UINT  pin);
C_DRIVER_API IDRIVERS_API STISTATUS HvviIsPulseReady (UINT  slot, UINT  pin, bool & isReady);
C_DRIVER_API IDRIVERS_API STISTATUS HvviCreatePulse       (UINT* slot, UINT* pin, UINT pinCount, HvviChannelState& pulseState);

C_DRIVER_API IDRIVERS_API STISTATUS HvviConnectLocalGroundSense (UINT slot, HVVI_RELAY_COMMAND command);
C_DRIVER_API IDRIVERS_API HVVI_CLAMP_ALARM_STATE HvviClampAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      HvviAnyClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API HVVI_GATE_ALARM_STATE HvviGateAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS HvviClearClampAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HvviClearGateAlarms(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS HvviClearSampleMemory (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API BOOL      HvviIsHighPowerOn(UINT slot);

C_DRIVER_API IDRIVERS_API STISTATUS HvviSetForceGain     (UINT slot, UINT pin, HVVI_RANGES range, double gain,
														  HVVI_POWER_RAIL rail = HVVI_RAIL_POSITIVE);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetForceOffset   (UINT slot, UINT pin, HVVI_RANGES range, double offset,
														  HVVI_POWER_RAIL rail = HVVI_RAIL_POSITIVE);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetMeasureGain   (UINT slot, UINT pin, HVVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetMeasureOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetLowZOffset    (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetHighZOffset   (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetCMR           (UINT slot, UINT pin, STEPREG value);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetAnalogCMR     (UINT slot, UINT pinHi, UINT pinLo, STEPREG value);

C_DRIVER_API              STISTATUS HvviGotoStoredState  (UINT slots, UINT channels, const HvviChannelState& storedState);
C_DRIVER_API              STISTATUS HvviTestAndUpdateState (UINT slots, UINT channels, HvviChannelState& storedState);

C_DRIVER_API IDRIVERS_API BOOL      HvviIsRangeValid  (UINT slot, HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HvviIsIRangeValid (UINT slot, HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HvviIsVRangeValid (UINT slot, HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HvviIsVRangeValidNoMod (UINT slot, HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HvviIsCIRangeValid(UINT slot, HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HvviIsCVRangeValid(UINT slot, HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      HvviIsMVRangeValid(UINT slot, HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API UINT      HvviChannelCount  (UINT slot);
C_DRIVER_API IDRIVERS_API int       HvviGetProgramedSamples (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API HVVI_RANGES HvviFindIRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API HVVI_RANGES HvviFindVRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API HVVI_RANGES HvviFindMVRangeEnum   (double range);
C_DRIVER_API IDRIVERS_API double    HvviGetRangeValue   (HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API double    HvviGetMVRangeValue (HVVI_RANGES range);
C_DRIVER_API IDRIVERS_API double    HvviGetRangeFullScale (HVVI_RANGES range, HvviFullScaleType type);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetPowerRails (UINT slot, UINT pin, HVVI_POWER_RAIL rail); // HVVIx

C_DRIVER_API IDRIVERS_API void      HvviGetRailsMaxMinValue (HVVI_POWER_RAIL rail, double &max, double &min); // HVVIx/HVVI
C_DRIVER_API IDRIVERS_API UINT      HvviGetSwitchDelay (UINT slot, UINT pin);

// Transient Detect
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetTransientDetect (UINT slot, UINT pin, HVVI_CHANNEL_MODE VImode, HVVI_TRANSIENT_STATUS limMode,
														    double highlimit, double lowlimit);
C_DRIVER_API IDRIVERS_API STISTATUS HvviDisableTransientDetect (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API HVVI_TRANSIENT_ALARM_STATE HvviTransientDetectAlarms(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS HvviClearTransientDetectAlarms(UINT slot, UINT pin, HVVI_TRANSIENT_ALARM_STATE mask = HVVI_TRANSIENT_ALARM_BOTH);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetTransientDetectHighGain  (UINT slot, UINT pin, HVVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetTransientDetectHighOffset(UINT slot, UINT pin, HVVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetTransientDetectLowGain   (UINT slot, UINT pin, HVVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS HvviSetTransientDetectLowOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STEPREG   TransientDetectDac (UINT slot, UINT pin, double value, HVVI_RANGES range, bool highlimit, bool no_max_check = false);

#ifdef __cplusplus
extern StiHvviBoard* HvviGetTestHeadBoard (UINT slot);
#endif
#endif
