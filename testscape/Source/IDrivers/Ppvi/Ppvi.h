/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Ppvi api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Ppvi_H
#define Ppvi_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "PpviBoard.h"

class IDRIVERS_API StiPpvi : public StiIDriver
{
    public:
#ifdef PINMAP_IAPI
    STISTATUS BoardInit					(const char* pinMap);
    UINT      ChannelCount				(const char* pinMap);
	PPVI_CLAMP_ALARM_STATE ClampAlarms  (const char* pinMap);
    STISTATUS ClearClampAlarms          (const char* pinMap);
    STISTATUS ClearGateAlarms           (const char* pinMap);
    STISTATUS Connect                   (const char* pinMap, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate = PPVI_GATE_SWITCH);
	STISTATUS ConnectMeasureSense       (const char* pinMap);
	STISTATUS ConnectModulation         (const char* pinMap, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode);
    STISTATUS Disconnect                (const char* pinMap);
	STISTATUS DisconnectMeasureSense    (const char* pinMap);
	STISTATUS DisconnectModulation      (const char* pinMap);
    PPVI_GATE_ALARM_STATE GateAlarms    (const char* pinMap);
    STISTATUS GateOff                   (const char* pinMap, PPVI_GATEOFF_MODE mode = PPVI_GATEOFF_DEFAULT);
    STISTATUS GateOn                    (const char* pinMap);
    int       GetProgramedSamples		(const char* pinMap);
    BOOL      IsGatedOn                 (const char* pinMap);
    STISTATUS IsGatedOn                 (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsGatedOff                (const char* pinMap);
    STISTATUS IsGatedOff                (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsHighPowerOn             (const char* pinMap);
    BOOL	  IsPpvi					(const char* pinMap);
    BOOL      IsRangeValid				(const char* pinMap, PPVI_RANGES in);
    BOOL      IsIRangeValid				(const char* pinMap, PPVI_RANGES in);
    BOOL      IsVRangeValid				(const char* pinMap, PPVI_RANGES in);
    BOOL      IsMVRangeValid			(const char* pinMap, PPVI_RANGES in);
	STISTATUS MeasureAverageCurrent     (const char* pinMap, MultiSiteDouble results, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageCurrent     (const char* pinMap, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, MultiSiteDouble results, PPVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, PPVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageVMeter      (const char* pinMap, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageVMeter      (const char* pinMap, PPVI_CHANNEL_MODE meterMode, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageVoltage     (const char* pinMap, MultiSiteDouble results, PPVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageVoltage     (const char* pinMap, PPVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, MultiSiteArray<double>& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, double * results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, MultiSiteDouble result);  
	double    MeasureCurrent            (const char* pinMap);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, MultiSiteArray<double>& results, PPVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, double * results, PPVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, MultiSiteDouble results, PPVI_RANGES measureRange);
	double	  MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, PPVI_RANGES measureRange);
    STISTATUS MeasureIntoFifo           (const char* pinMap);
    double    MeasureRail               (const char* pinMap, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureRail               (const char* pinMap, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureRailPercentage     (const char* pinMap, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureRailPercentage     (const char* pinMap, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureSetup              (const char* pinMap, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup              (const char* pinMapHi, const char* pinMapLo, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureVMeter             (const char* pinMap, MultiSiteArray<double>& results, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureVMeter             (const char* pinMap, double * results, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureVMeter             (const char* pinMap, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode );
	double    MeasureVMeter             (const char* pinMap, PPVI_CHANNEL_MODE meterMode );
    STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteArray<double>& results, PPVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureVoltage            (const char* pinMap, double * results, PPVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteDouble results, PPVI_RANGES measureRange );
	double    MeasureVoltage            (const char* pinMap, PPVI_RANGES measureRange );
    STISTATUS PulseSetup                (const char* pinMap, double gateOnTime,
                                         PPVI_GATE_SOURCE source = PPVI_CPU, PPVI_GATE_TRIG_MODE mode = PPVI_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS PulseSetup                (const char* pinMap, MultiSiteDouble gateOnTime,
                                         PPVI_GATE_SOURCE source = PPVI_CPU, PPVI_GATE_TRIG_MODE mode = PPVI_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS ReadMeasured              (const char* pinMap, MultiSiteArray<double>& results, int samples = 0);
    STISTATUS ReadMeasured              (const char* pinMap, double * results, int samples = 0);
    STISTATUS ReadMeasuredAverage       (const char* pinMap, MultiSiteDouble& results, int samples = 0);
    double    ReadMeasuredAverage       (const char* pinMap, int samples = 0);
	STISTATUS ResetWatchdog             (const char* pinMap);
    STISTATUS SetBandWidth              (const char* pinMap, double bandWidth);
	STISTATUS SetCurrent                (const char* pinMap, MultiSiteDouble forceVoltage,
                                         PPVI_RANGES iRange = PPVI_RANGE_AUTO,
                                         double bandWidth = PPVI_BAND_DEFAULT, 
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetCurrent                (const char* pinMap,double forceVoltage,
                                         PPVI_RANGES iRange = PPVI_RANGE_AUTO,
                                         double bandWidth = PPVI_BAND_DEFAULT,
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetIClamps                (const char* pinMap,
                                         MultiSiteDouble iClampHi, MultiSiteDouble iClampLo,
                                         PPVI_RANGES clampRange = PPVI_RANGE_NO_CHANGE);
	STISTATUS SetIClamps                (const char* pinMap,
                                         double iClampHi, double iClampLo,
                                         PPVI_RANGES clampRange = PPVI_RANGE_NO_CHANGE);
    STISTATUS SetMeasure                (const char* pinMap, PPVI_CHANNEL_MODE measureMode, PPVI_RANGES measureRange);
    STISTATUS SetPowerRails             (const char* pinMap, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail);
    STISTATUS SetModulationRelay        (const char* pinMap, PPVI_RELAY_COMMAND command, PPVI_MOD_RELAY relay);
    STISTATUS SetRelays                 (const char* pinMap, PPVI_RELAY_COMMAND command, PPVI_RELAY_SET set);
	STISTATUS SetVClamps                (const char* pinMap,
                                         MultiSiteDouble vClampHi, MultiSiteDouble vClampLo,
                                         PPVI_RANGES clampRange = PPVI_RANGE_NO_CHANGE);
	STISTATUS SetVClamps                (const char* pinMap,
                                        double vClampHi, double vClampLo,
                                         PPVI_RANGES clampRange = PPVI_RANGE_NO_CHANGE);
	STISTATUS SetVoltage                (const char* pinMap, MultiSiteDouble forceVoltage,
                                         PPVI_RANGES range = PPVI_RANGE_AUTO,
                                         double bandWidth = PPVI_BAND_DEFAULT,
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetVoltage                (const char* pinMap, double forceVoltage,
                                         PPVI_RANGES range = PPVI_RANGE_AUTO,
                                         double bandWidth = PPVI_BAND_DEFAULT,
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS WaitForPulseReady         (const char* pinMap);
#endif                                                                                               
#ifndef NO_STRAIGHT_IAPI
    STISTATUS ChannelInit               (UINT* slot, UINT* pin, UINT pinCount);
    BOOL      ClampAlarms               (void); 
    BOOL      ClampAlarms               (UINT slot);
	PPVI_CLAMP_ALARM_STATE ClampAlarms  (UINT slot, UINT pin);
    STISTATUS ClearClampAlarms          (void);
    STISTATUS ClearClampAlarms          (UINT slot);
    STISTATUS ClearGateAlarms           (void);
    STISTATUS ClearGateAlarms           (UINT slot);
    STISTATUS Connect                   (UINT slot, UINT pin, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate = PPVI_GATE_SWITCH);
    STISTATUS Connect                   (UINT* slot, UINT* pin, UINT pinCount, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate = PPVI_GATE_SWITCH);
    STISTATUS ConnectMeasureSense       (UINT slot, UINT pin);
    STISTATUS ConnectModulationIncomplete(UINT slot, UINT pin, PPVI_MODULATION_SOURCE_INCOMPLETE source, PPVI_MODULATION mode);
    STISTATUS ConnectModulation         (UINT slot, UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode);
    STISTATUS Disconnect                (UINT slot, UINT pin);
    STISTATUS Disconnect                (UINT* slot, UINT* pin, UINT pinCount);
    STISTATUS DisconnectMeasureSense    (UINT slot, UINT pin);
    STISTATUS DisconnectModulation      (UINT slot, UINT pin);
    BOOL      GateAlarms                (void);
    BOOL      GateAlarms                (UINT slot);
    PPVI_GATE_ALARM_STATE GateAlarms    (UINT slot, UINT pin);
    STISTATUS GateOff                   (PPVI_GATEOFF_MODE mode = PPVI_GATEOFF_DEFAULT);
	STISTATUS GateOff                   (UINT slot, PPVI_GATEOFF_MODE mode = PPVI_GATEOFF_DEFAULT);
    STISTATUS GateOff                   (UINT slot, UINT pin, PPVI_GATEOFF_MODE mode = PPVI_GATEOFF_DEFAULT);
    STISTATUS GateOn                    (void);
	STISTATUS GateOn                    (UINT slot);
    STISTATUS GateOn                    (UINT slot, UINT pin);
    BOOL      IsGatedOff                (UINT slot, UINT pin);
    BOOL      IsGatedOn                 (UINT slot, UINT pin);
    BOOL      IsHighPowerOn             (void);
    BOOL      IsHighPowerOn             (UINT slot);
    static int GetFIFOCount		(UINT slot, UINT chan);  // SPR114552_DROTH    
    double    MeasureAverageCurrent     (UINT slot, UINT pin, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, PPVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageVMeter      (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageVoltage     (UINT slot, UINT pin, PPVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (UINT slot, UINT pin, double* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureCurrent            (UINT slot, UINT pin);
    STISTATUS MeasureDifferential       (UINT slot, UINT pinHi, UINT pinLo, double* results, PPVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureDifferential       (UINT slot, UINT pinHi, UINT pinLo, PPVI_RANGES measureRange);
    STISTATUS WaitForFifoCount          (UINT slot, int  unreadCount, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS WaitForMeasure            (UINT slot, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS MeasureIntoFifo           (UINT slot);
    double    MeasureRail               (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureRailPercentage     (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS ClearFifo              (UINT slot);
    STISTATUS MeasureSetup              (UINT slot, UINT pin, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup              (UINT slot, UINT pinHi, UINT pinLo, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureVMeter             (UINT slot, UINT pin, double* results, PPVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureVMeter             (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode);
    STISTATUS MeasureVoltage            (UINT slot, UINT pin, double* results, PPVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureVoltage            (UINT slot, UINT pin, PPVI_RANGES measureRange);
    STISTATUS PulseSetup                (UINT slot, UINT pin, double gateOnTime,
                                         PPVI_GATE_SOURCE source = PPVI_CPU, PPVI_GATE_TRIG_MODE mode = PPVI_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS ReadMeasured              (UINT slot, double* results, int samples = 0);
    double    ReadMeasuredAverage       (UINT slot, int samples = 0);
    STISTATUS ResetWatchdog             (UINT slot, UINT pin);
    STISTATUS SetBandWidth              (UINT slot, UINT pin, double bandWidth);
	STISTATUS SetCurrent                (UINT slot, UINT pin, double forceCurrent,
                                         PPVI_RANGES iRange = PPVI_RANGE_AUTO,
                                         double bandWidth = PPVI_BAND_DEFAULT,
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetIClamps                (UINT slot, UINT pin,
                                         double iClampHi, double iClampLo,
                                         PPVI_RANGES clampRange = PPVI_RANGE_NO_CHANGE);
    STISTATUS SetMeasure                (UINT slot, UINT pin, PPVI_CHANNEL_MODE measureMode, PPVI_RANGES measureRange);
    STISTATUS SetPowerRails             (UINT slot, UINT pin, PPVI_POWER_RAIL posRail,    PPVI_POWER_RAIL negRail);
    STISTATUS SetModulationRelay        (UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_MOD_RELAY relay);
    STISTATUS SetRelays                 (UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_RELAY_SET set);
	STISTATUS SetVClamps                (UINT slot, UINT pin,
                                         double vClampHi, double vClampLo,
                                         PPVI_RANGES clampRange = PPVI_RANGE_NO_CHANGE);
	STISTATUS SetVoltage                (UINT slot, UINT pin, double forceVoltage,
                                         PPVI_RANGES range = PPVI_RANGE_AUTO,
                                         double bandWidth = PPVI_BAND_DEFAULT,
                                         BOOL ampMeterCompensation = FALSE);
    STISTATUS WaitForPulseReady         (UINT slot, UINT pin);
#endif

    STISTATUS ConnectLocalGroundSense (UINT slot, PPVI_RELAY_COMMAND command);

	STISTATUS SetForceGain     (UINT slot, UINT pin, PPVI_RANGES range, double gain)  ;
    STISTATUS SetForceOffset   (UINT slot, UINT pin, PPVI_RANGES range, double offset);
    STISTATUS SetMeasureGain   (UINT slot, UINT pin, PPVI_RANGES range, double gain)  ;
    STISTATUS SetMeasureOffset (UINT slot, UINT pin, PPVI_RANGES range, double offset);
    STISTATUS SetVMeterGain    (UINT slot, UINT pin, PPVI_RANGES range, double gain)  ;
    STISTATUS SetVMeterOffset  (UINT slot, UINT pin, PPVI_RANGES range, double offset);
    STISTATUS SetLowZOffset    (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset);
    STISTATUS SetHighZOffset   (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset);
    STISTATUS SetCMR           (UINT slot, UINT pin, STEPREG value);
    STISTATUS SetAnalogCMR     (UINT slot, UINT pinHi, UINT pinLo, STEPREG value);
    STISTATUS SetVMeterCMR     (UINT slot, UINT pinHi, UINT pinLo, STEPREG value);
    STISTATUS SetAnalogSpare   (UINT slot, STEPREG value);

    static BOOL      IsPpvi         (UINT slot);
    static BOOL      IsRangeValid   (UINT slot, PPVI_RANGES in);
    static BOOL      IsIRangeValid  (UINT slot, PPVI_RANGES in);
    static BOOL      IsVRangeValid  (UINT slot, PPVI_RANGES in);
    static BOOL      IsMVRangeValid (UINT slot, PPVI_RANGES in);
    static double    RangeMaximum   (PPVI_RANGES in);
    static double    MVRangeMaximum (PPVI_RANGES in);
    static PPVI_RANGES GetCurrentRange        (double value);
    static PPVI_RANGES GetVoltageRange        (double value);
    static PPVI_RANGES GetMeasureVoltageRange (double value);
    static PPVI_RANGES GetRangeFromString     (const char* rangeString);
    static UINT      ChannelCount   (UINT slot);
    static int       GetProgramedSamples (UINT slot, UINT pin);

    StiPpvi() {};
    ~StiPpvi() {};
    // Required overrides.
    STISTATUS BoardInit     (UINT slot);
    BOOL SyncShadow         (UINT slot);
    STISTATUS BoardReset	(UINT slot);
    BOOL IsThis             (UINT slot);
    StiPpviBoard* GetBoard  (UINT slot);
    const char* GetTraceModule (void) {return "Ppvi Driver API";}
    const char* GetTraceId     (void) {return "Ppvi Driver";}
    PpviHardwareStatus* GetHs (UINT slot);
private:
};
 
 
#endif
