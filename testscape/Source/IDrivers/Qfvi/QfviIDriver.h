/*
 * Copyright (c) 2001 StepTech Inc.
 * All Rights Reserved
 */
#ifndef QfviIDriver_H
#define QfviIDriver_H

#include "QfviBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Qfvi primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Qfvi board register map.

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001
#define QFVI_BRD_CSR			0x0009
#define QFVI_GATE_ON			0x000B
#define QFVI_RLY_BASE			0x005A
#define QFVI_RLY_CAL_I			0x005E
#define QFVI_RLY_I_SHARE_ERR	0x0058
#define QFVI_RLY_I_SHARE_L		0x005E
#define QFVI_RLY_I_SHARE_H		0x015E
#define QFVI_RLY_FORCE_CAL_L_DLY	0x005F
#define QFVI_REV_BASE			0x0010
#define QFVI_CSR1_BASE			0x0011
#define QFVI_CSR2_BASE			0x0012

#define QFVI_FDAC_BASE			0x0014
#define QFVI_GATE_OFF_BASE		0x001B
#define QFVI_MONITOR_BASE		0x001D
#define QFVI_MISC_BASE			0x001E
#define QFVI_CDAC_BASE			0x0016
#define QFVI_GDAC_BASE			0x0015
#define	QFVI_FMODE_BASE			0x0013
#define	QFVI_RAIL_MISC_BASE		0x0050
#define	QFVI_RDAC_DATA_BASE		0x0054
#define	QFVI_GATE_TIME_LO_BASE	0x0078
#define	QFVI_GATE_TIME_HI_BASE	0x007C
#define	QFVI_MEAS_GATE_BASE		0x0074
#define	QFVI_SYNC_RCV			0x000D
#define	QFVI_SYNC_DRV			0x000C
#define	QFVI_MMODE_BASE			0x0017
#define	QFVI_MSMPL_BASE			0x0018
#define	QFVI_MDLY_BASE			0x0019
#define	QFVI_CH_CSR				0x000A
#define	QFVI_FIFO_BASE			0x0068
#define	QFVI_FIFO_STAT			0x0070
#define	QFVI_MSMPL_SHADOW_BASE	0x0060
#define	QFVI_FIFO_SMPL_CNT_BASE	0x0064
#define	QFVI_BST_CNT_BASE		0x006C
#define	QFVI_SYNC_READ			0x000F
#define	QFVI_TDAC_DATA_BASE		0x01A0
#define	QFVI_THR_CTRL_BASE		0x01A1

#define QFVI_SAMPLE_PERIOD_RESOLUTION 0.00000003  // 30 nSec
#define QFVI_SAMPLE_PERIOD_MINIMUM   (QFVI_SAMPLE_PERIOD_RESOLUTION * 42)       // 1.26 uSec
#define QFVI_SAMPLE_PERIOD_MAXIMUM   (QFVI_SAMPLE_PERIOD_RESOLUTION * 65565)    // 1.96695 mSec


C_DRIVER_API IDRIVERS_API STISTATUS QfviBoardInit (UINT slot);
C_DRIVER_API IDRIVERS_API BOOL      QfviSyncShadow(UINT slot);
QFVI_CLAMP_ALARM_STATE QfviClampAlarms(UINT slot, UINT pin);
STISTATUS QfviClearClampAlarms(UINT slot, UINT pin);
QFVI_GATE_ALARM_STATE QfviGateAlarms(UINT slot, UINT pin);
STISTATUS QfviClearGateAlarms(UINT slot, UINT pin);
QFVI_TRANSIENT_ALARM_STATE QfviTransientDetectAlarms(UINT slot, UINT pin);
STISTATUS QfviClearTransientDetectAlarms(UINT slot, UINT pin, QFVI_TRANSIENT_ALARM_STATE mask = QFVI_TRANSIENT_ALARM_BOTH);
double    QfviReadDutyCycleCredit       	(UINT slot, UINT pin);

 C_DRIVER_API IDRIVERS_API STISTATUS QfviSetVoltage (UINT   slot,
 								    UINT   pin,
 								    double forceVoltage,
                                     QFVI_RANGES vRange,
                                     double bandWidth,
                                     BOOL ampMeterCompensation,
				     BOOL voltageSupplyMode = FALSE);
/*
 C_DRIVER_API IDRIVERS_API STISTATUS QfviSetVoltageM (UINT*   slots,
									UINT*   pins,
									UINT cnt,
									double* forceVoltage,
									 QFVI_RANGES* vRange,
									 double* bandWidth,
									 BOOL* ampMeterCompensation,
									BOOL applyToHardware = TRUE);
*/
 C_DRIVER_API IDRIVERS_API STISTATUS QfviSetCurrent (UINT   slot,
 								    UINT   pin,
 							    	double forceCurrent,
                                     QFVI_RANGES iRange,
                                     double bandWidth,
                                     BOOL ampMeterCompensation);
/*
 C_DRIVER_API IDRIVERS_API STISTATUS QfviSetCurrentM (UINT*   slots,
													  UINT*   pins,
													  UINT cnt,
													  double* forceCurrent,
													  QFVI_RANGES* iRange,
													  double* bandWidth,
													  BOOL* ampMeterCompensation,
													  BOOL applyToHardware = TRUE);
*/
 C_DRIVER_API IDRIVERS_API STISTATUS QfviForceM	  (UINT*   slots,
												   UINT*   pins,
												   UINT cnt,
												   QFVI_CHANNEL_MODE* mode,
													double* force,
													QFVI_RANGES* range,
													double* bandWidth,
													BOOL* ampMeterCompensation,
												    BOOL* voltageSupplyMode,
													BOOL applyToHardware = TRUE);


 C_DRIVER_API IDRIVERS_API STISTATUS QfviSetVClamps (UINT   slot,
 								    UINT   pin,
 								    double vClampHi,
 								    double vClampLo,
                                    QFVI_RANGES clampRange);

 C_DRIVER_API IDRIVERS_API STISTATUS QfviSetIClamps (UINT   slot,
 								    UINT   pin,
 								    double vClampHi,
 								    double vClampLo,
                                    QFVI_RANGES clampRange);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetMeasure(UINT slot, UINT pin, QFVI_CHANNEL_MODE measureMode, QFVI_RANGES measureRange=QFVI_RANGE_AUTO, BOOL measureFilter=TRUE);

C_DRIVER_API IDRIVERS_API STISTATUS QfviMeasureSetup(UINT slot, UINT pin,  QFVI_MEASURE_MODE measureMode,
                                                     int samples, double period, SYNCBUS_LINE line, BOOL resetFifo);
// 
// C_DRIVER_API IDRIVERS_API STISTATUS QfviMeasureIntoFifo(UINT slot);
C_DRIVER_API IDRIVERS_API STISTATUS QfviReadMeasured        (UINT slot, UINT pin, double* results, int& samples, BOOL faultOnEmpty = TRUE);
C_DRIVER_API IDRIVERS_API STISTATUS QfviReadMeasuredM        (UINT* slots, UINT* pins, UINT cnt, double** results, int* samples, BOOL faultOnEmpty = TRUE);

C_DRIVER_API IDRIVERS_API double    QfviReadMeasuredAverage (UINT slot, UINT pin, int& samples, BOOL faultOnEmpty = TRUE);
C_DRIVER_API IDRIVERS_API int 		QfviReadSampleCount(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS	QfviClearSampleMemory(UINT slot, UINT pin);

// C_DRIVER_API IDRIVERS_API STISTATUS QfviMeasureVoltage(UINT slot, UINT pin, double* results, QFVI_RANGES measureRange, int samples, double period);
// C_DRIVER_API IDRIVERS_API STISTATUS QfviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period);

// C_DRIVER_API IDRIVERS_API double    QfviMeasureAverageVoltage(UINT slot, UINT pin, QFVI_RANGES measureRange, int samples, double period);
// C_DRIVER_API IDRIVERS_API double    QfviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period);

//C_DRIVER_API IDRIVERS_API double    QfviMeasureRail          (UINT slot, UINT pin, QFVI_CHANNEL_MODE meterMode, int samples, double period);
// C_DRIVER_API IDRIVERS_API double    QfviMeasureRailPercentage(UINT slot, UINT pin, QFVI_CHANNEL_MODE meterMode, int samples, double period);

C_DRIVER_API IDRIVERS_API STISTATUS QfviGateOn    (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS QfviGateOff   (UINT slot, UINT pin, QFVI_GATEOFF_MODE mode);
C_DRIVER_API IDRIVERS_API BOOL      QfviIsGatedOff(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      QfviIsGatedOn (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS QfviConnect         (UINT slot, UINT pin, QFVI_CONNECTION_MODE mode, QFVI_SWITCH_MODE gate);
C_DRIVER_API IDRIVERS_API STISTATUS QfviDisconnect      (UINT slot, UINT pin);

C_DRIVER_API IDRIVERS_API STISTATUS QfviConnectM	  (UINT*   slots, UINT*   pins, UINT cnt, QFVI_CONNECTION_MODE mode, QFVI_SWITCH_MODE switchMode);
C_DRIVER_API IDRIVERS_API STISTATUS QfviDisconnectM      (UINT* slots, UINT* pins, UINT cnt);

C_DRIVER_API IDRIVERS_API STISTATUS QfviSetRelays       (UINT slot, UINT pin, QFVI_RELAY_COMMAND command, QFVI_RELAY_SET set);
C_DRIVER_API IDRIVERS_API STISTATUS QfviConnectModulation(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS QfviDisconnectModulation(UINT slot, UINT pin);

/*
C_DRIVER_API IDRIVERS_API STISTATUS QfviConnectCalibrationBus (UINT slot, UINT pin); 
C_DRIVER_API IDRIVERS_API STISTATUS QfviDisconnectCalibrationBus (UINT slot, UINT pin); 
C_DRIVER_API IDRIVERS_API STISTATUS QfviConnectCalibrationResistor (UINT slot); 
C_DRIVER_API IDRIVERS_API STISTATUS QfviConnectHighCurrentCalibration (UINT slot, UINT pin); 
*/
C_DRIVER_API IDRIVERS_API STISTATUS QfviUseCalibrationBus (UINT slot); 

C_DRIVER_API IDRIVERS_API STISTATUS QfviSetPowerRails 		(UINT slot, UINT pin, double minRail, double maxRail, QFVI_POWER_RAIL switch_mode = QFVI_RAIL_AUTO);
C_DRIVER_API IDRIVERS_API void 		QfviSetPowerRailsMode 	(UINT slot, UINT pin, BOOL automatic);
 C_DRIVER_API IDRIVERS_API STISTATUS QfviPulseSetup			(UINT slot, UINT pin, double gateOnTime,
                                                    				QFVI_GATE_SOURCE source, QFVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line);
C_DRIVER_API IDRIVERS_API STISTATUS QfviWaitForPulseReady 	(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS QfviWaitForRailsReady 	(UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API STISTATUS QfviWaitForFifoCount (UINT slot, UINT pin, double timeout); //SPR160038
C_DRIVER_API IDRIVERS_API BOOL QfviIsWaitForFifo (UINT slot, UINT pin); //SPR160038
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetBandWidth 		(UINT slot, UINT   pin, double bandWidth, double gain = 0);

// C_DRIVER_API IDRIVERS_API QFVI_CLAMP_ALARM_STATE QfviClampAlarms(UINT slot, UINT pin);
// C_DRIVER_API IDRIVERS_API QFVI_GATE_ALARM_STATE QfviGateAlarms(UINT slot, UINT pin);
// C_DRIVER_API IDRIVERS_API STISTATUS QfviClearClampAlarms(UINT slot);
// C_DRIVER_API IDRIVERS_API STISTATUS QfviClearGateAlarms(UINT slot);

// C_DRIVER_API IDRIVERS_API BOOL      QfviIsHighPowerOn(UINT slot);
// C_DRIVER_API IDRIVERS_API BOOL      QfviIsAllHighPowerOn(void);

C_DRIVER_API IDRIVERS_API STISTATUS QfviSetForceGain     (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetForceOffset   (UINT slot, UINT pin, QFVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetMeasureGain   (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetMeasureOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientDetectHighGain  (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientDetectHighOffset(UINT slot, UINT pin, QFVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientDetectLowGain   (UINT slot, UINT pin, QFVI_RANGES range, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetTransientDetectLowOffset (UINT slot, UINT pin, QFVI_RANGES range, double offset);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetPowerSupplyGain (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double gain);
C_DRIVER_API IDRIVERS_API STISTATUS QfviSetPowerSupplyOffset (UINT slot, UINT pin, QFVI_POWER_RAIL rail, double offset);
C_DRIVER_API IDRIVERS_API double QfviGetPowerSupplyProgrammedVoltage (UINT slot, UINT pin, QFVI_POWER_RAIL rail);
C_DRIVER_API IDRIVERS_API QFVI_POWER_RAIL QfviGetPowerSupplyProgrammedMode (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL      QfviIsRangeValid  (UINT slot, QFVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      QfviIsIRangeValid (UINT slot, QFVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      QfviIsVRangeValid (UINT slot, QFVI_RANGES range);
C_DRIVER_API IDRIVERS_API BOOL      QfviIsMVRangeValid (UINT slot, QFVI_RANGES range);

C_DRIVER_API IDRIVERS_API BOOL QfviCheckMagnitude (double magnitude, double range);
// C_DRIVER_API IDRIVERS_API UINT      QfviChannelCount  (UINT slot);
// C_DRIVER_API IDRIVERS_API int       QfviGetProgramedSamples (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API QFVI_RANGES QfviFindIRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API QFVI_RANGES QfviFindVRangeEnum    (double range);
C_DRIVER_API IDRIVERS_API QFVI_RANGES QfviFindMVRangeEnum (double range);
C_DRIVER_API IDRIVERS_API double    QfviGetRangeValue   (QFVI_RANGES range);
C_DRIVER_API IDRIVERS_API double QfviGetMVRangeValue (QFVI_RANGES range);

// GDT functions
C_DRIVER_API IDRIVERS_API STISTATUS QfviChannelInit (UINT slot, UINT pin);
C_DRIVER_API IDRIVERS_API BOOL QfviCheckClamps (double clampHi, double clampLo, double clampRange);
C_DRIVER_API IDRIVERS_API STISTATUS QfviTestAndUpdateState (UINT slot, UINT pin, QfviChannelState& testState);

//////////////////////////////////////
//	NOTE : for DCV use only
//////////////////////////////////////

#ifdef __cplusplus
extern StiQfviBoard* QfviGetTestHeadBoard (UINT slot);
// These 3 are exposed for use by cal/verify test methods:
extern double        QfviGetFullScaleRangeValue  (QFVI_RANGES rng);
extern double        QfviGetMVRangeValue         (QFVI_RANGES measRng);
extern double        QfviGetFullScaleMVRangeValue(QFVI_RANGES measRng);
#endif
UINT QfviChannelCount(UINT slot);
BOOL QfviIsQfvi (UINT slot);
STISTATUS QfviReadChannelRegister (UINT slot, UINT reg, STEPREG* data);

// Transient Detect
STISTATUS QfviSetTransientDetect (UINT slot, UINT pin, QFVI_CHANNEL_MODE VImode, QFVI_TRANSIENT_STATUS limMode,
								  double highlimit, double lowlimit, int channels, UINT mask);
STISTATUS QfviDisableTransientDetect (UINT slot, UINT pin, int channels, UINT mask);
STISTATUS QfviDisableTD  (UINT* slots, UINT* pins, UINT cnt, QFVI_CHANNEL_MODE* mode,
                          double* force, QFVI_RANGES* range, BOOL* tdena);
STISTATUS QfviEnableTD  (UINT* slots, UINT* pins, UINT cnt, QFVI_CHANNEL_MODE* mode, BOOL* tdena);
#endif
