/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Hvvi api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Hvvi_H
#define Hvvi_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "HvviBoard.h"

class IDRIVERS_API StiHvvi : public StiIDriver
{
    public:
#ifdef PINMAP_IAPI
    STISTATUS BoardInit					(const char* pinMap);
    UINT      ChannelCount				(const char* pinMap);
    HVVI_CLAMP_ALARM_STATE ClampAlarms  (const char* pinMap);
    STISTATUS ClearClampAlarms          (const char* pinMap);
    STISTATUS ClearGateAlarms           (const char* pinMap);
    STISTATUS Connect                   (const char* pinMap, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate = HVVI_GATE_SWITCH);
	STISTATUS ConnectModulation         (const char* pinMap, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode);
    STISTATUS Disconnect                (const char* pinMap);
	STISTATUS DisconnectModulation      (const char* pinMap);
    HVVI_GATE_ALARM_STATE GateAlarms    (const char* pinMap);
    STISTATUS GateOff                   (const char* pinMap, HVVI_GATEOFF_MODE mode = HVVI_GATEOFF_DEFAULT);
    STISTATUS GateOn                    (const char* pinMap);
    int       GetProgramedSamples		(const char* pinMap);
    BOOL      IsGatedOn                 (const char* pinMap);
    STISTATUS IsGatedOn                 (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsGatedOff                (const char* pinMap);
    STISTATUS IsGatedOff                (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsHighPowerOn             (const char* pinMap);
    BOOL      IsHvvi					(const char* pinMap);
    BOOL      IsRangeValid				(const char* pinMap, HVVI_RANGES in);
    BOOL      IsIRangeValid				(const char* pinMap, HVVI_RANGES in);
    BOOL      IsVRangeValid				(const char* pinMap, HVVI_RANGES in);
    BOOL      IsMVRangeValid			(const char* pinMap, HVVI_RANGES in);
	STISTATUS MeasureAverageCurrent     (const char* pinMap, MultiSiteDouble results, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageCurrent     (const char* pinMap, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, MultiSiteDouble results, HVVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, HVVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageVMeter      (const char* pinMap, MultiSiteDouble results, HVVI_CHANNEL_MODE meterMode, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageVMeter      (const char* pinMap, HVVI_CHANNEL_MODE meterMode, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageVoltage     (const char* pinMap, MultiSiteDouble results, HVVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageVoltage     (const char* pinMap, HVVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, MultiSiteArray<double>& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, double * results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, MultiSiteDouble result);  
	double    MeasureCurrent            (const char* pinMap);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, MultiSiteArray<double>& results, HVVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, double * results, HVVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, MultiSiteDouble results, HVVI_RANGES measureRange);
	double	  MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, HVVI_RANGES measureRange);
    STISTATUS MeasureIntoFifo           (const char* pinMap);
    double    MeasureRail               (const char* pinMap, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureRail               (const char* pinMap, MultiSiteDouble results, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureRailPercentage     (const char* pinMap, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureRailPercentage     (const char* pinMap, MultiSiteDouble results, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureSetup              (const char* pinMap, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup              (const char* pinMapHi, const char* pinMapLo, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureVMeter             (const char* pinMap, MultiSiteArray<double>& results, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureVMeter             (const char* pinMap, double * results, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureVMeter             (const char* pinMap, MultiSiteDouble results, HVVI_CHANNEL_MODE meterMode );
	double    MeasureVMeter             (const char* pinMap, HVVI_CHANNEL_MODE meterMode );
    STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteArray<double>& results, HVVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureVoltage            (const char* pinMap, double * results, HVVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteDouble results, HVVI_RANGES measureRange );
	double    MeasureVoltage            (const char* pinMap, HVVI_RANGES measureRange );
    STISTATUS PulseSetup                (const char* pinMap, double gateOnTime,
                                         HVVI_GATE_SOURCE source = HVVI_CPU, HVVI_GATE_TRIG_MODE mode = HVVI_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS PulseSetup                (const char* pinMap, MultiSiteDouble gateOnTime,
                                         HVVI_GATE_SOURCE source = HVVI_CPU, HVVI_GATE_TRIG_MODE mode = HVVI_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS ReadMeasured              (const char* pinMap, MultiSiteArray<double>& results, int samples = 0);
    STISTATUS ReadMeasured              (const char* pinMap, double * results, int samples = 0);
    STISTATUS ReadMeasuredAverage       (const char* pinMap, MultiSiteDouble& results, int samples = 0);
    double    ReadMeasuredAverage       (const char* pinMap, int samples = 0);
	STISTATUS ResetWatchdog             (const char* pinMap);
    STISTATUS SetBandWidth              (const char* pinMap, double bandWidth);
	STISTATUS SetCurrent                (const char* pinMap, MultiSiteDouble forceVoltage,
                                         HVVI_RANGES iRange = HVVI_RANGE_AUTO,
                                         double bandWidth = HVVI_BAND_DEFAULT,
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetCurrent                (const char* pinMap,double forceVoltage,
                                         HVVI_RANGES iRange = HVVI_RANGE_AUTO,
                                         double bandWidth = HVVI_BAND_DEFAULT,
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetIClamps                (const char* pinMap,
                                         MultiSiteDouble iClampHi, MultiSiteDouble iClampLo,
                                         HVVI_RANGES clampRange = HVVI_RANGE_NO_CHANGE);
	STISTATUS SetIClamps                (const char* pinMap,
                                         double iClampHi, double iClampLo,
                                         HVVI_RANGES clampRange = HVVI_RANGE_NO_CHANGE);
    STISTATUS SetMeasure                (const char* pinMap, HVVI_CHANNEL_MODE measureMode, HVVI_RANGES measureRange);
    
    STISTATUS SetModulationRelay        (const char* pinMap, HVVI_RELAY_COMMAND command, HVVI_MOD_RELAY relay);
    STISTATUS SetRelays                 (const char* pinMap, HVVI_RELAY_COMMAND command, HVVI_RELAY_SET set);
	STISTATUS SetVClamps                (const char* pinMap,
                                         MultiSiteDouble vClampHi, MultiSiteDouble vClampLo,
                                         HVVI_RANGES clampRange = HVVI_RANGE_NO_CHANGE);
	STISTATUS SetVClamps                (const char* pinMap,
                                        double vClampHi, double vClampLo,
                                         HVVI_RANGES clampRange = HVVI_RANGE_NO_CHANGE);
	STISTATUS SetVoltage                (const char* pinMap, MultiSiteDouble forceVoltage,
                                         HVVI_RANGES range = HVVI_RANGE_AUTO,
                                         double bandWidth = HVVI_BAND_DEFAULT, 
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetVoltage                (const char* pinMap, double forceVoltage,
                                         HVVI_RANGES range = HVVI_RANGE_AUTO,
                                         double bandWidth = HVVI_BAND_DEFAULT, 
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS WaitForPulseReady         (const char* pinMap);
#endif                                                                                               
#ifndef NO_STRAIGHT_IAPI
    STISTATUS ClearChannelFIFO          (UINT  slot, UINT  pin);
    BOOL      ClampAlarms               (UINT slot);
	HVVI_CLAMP_ALARM_STATE ClampAlarms  (UINT slot, UINT pin);
    STISTATUS ClearClampAlarms          (UINT slot);
    STISTATUS ClearGateAlarms           (UINT slot);
    STISTATUS ClearSampleMemory         (UINT slot, UINT pin);
    STISTATUS Connect                   (UINT slot, UINT pin, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate = HVVI_GATE_SWITCH);
    STISTATUS Connect                   (UINT* slot, UINT* pin, UINT pinCount, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate = HVVI_GATE_SWITCH);
    
    STISTATUS ConnectModulationIncomplete(UINT slot, UINT pin, HVVI_MODULATION_SOURCE_INCOMPLETE source, HVVI_MODULATION mode);
    STISTATUS ConnectModulation         (UINT slot, UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode);
    STISTATUS Disconnect                (UINT slot, UINT pin);
    STISTATUS Disconnect                (UINT* slot, UINT* pin, UINT pinCount);    
    STISTATUS DisconnectModulation      (UINT slot, UINT pin);
    HVVI_GATE_ALARM_STATE GateAlarms    (UINT slot, UINT pin);
    HVVI_TRANSIENT_ALARM_STATE TransientDetectAlarms (UINT slot, UINT pin);
    STISTATUS ClearTransientDetectAlarms (UINT slot, UINT pin, HVVI_TRANSIENT_ALARM_STATE mask = HVVI_TRANSIENT_ALARM_BOTH);
	STISTATUS GateOff                   (UINT slot, HVVI_GATEOFF_MODE mode = HVVI_GATEOFF_DEFAULT);
    STISTATUS GateOff                   (UINT slot, UINT pin, HVVI_GATEOFF_MODE mode = HVVI_GATEOFF_DEFAULT);
    STISTATUS GateOn                    (void);
	STISTATUS GateOn                    (UINT slot);
    STISTATUS GateOn                    (UINT slot, UINT pin);
    BOOL      IsGatedOn                 (UINT slot, UINT pin);
    BOOL      IsHighPowerOn             (UINT slot);
    static int GetFIFOCount				(UINT slot, UINT pin = 0 );
    static int GetPinFIFOCount			(UINT slot, UINT pin );
    double    MeasureAverageCurrent     (UINT slot, UINT pin, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HVVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageVMeter      (UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageVoltage     (UINT slot, UINT pin, HVVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (UINT slot, UINT pin, double* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureDifferential       (UINT slot, UINT pinHi, UINT pinLo, double* results, HVVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS WaitForFifoCount          (UINT slot,           int  unreadCount, double timeout );
    STISTATUS WaitForFifoCount          (UINT slot, UINT pin, int  unreadCount, double timeout );
    STISTATUS WaitForMeasure            (UINT slot, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS WaitForMeasure            (UINT slot, UINT pin, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS MeasureIntoFifo           (UINT slot);
    STISTATUS PinMeasureIntoFifo        (UINT slot);
    double    MeasureRail               (UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureSetup              (UINT slot, UINT pin, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = 0, bool waitEnable = TRUE ); // The "waitEnable" has default value also in HvviMeasureSetup function
    STISTATUS MeasureSetup              (UINT slot, UINT pinHi, UINT pinLo, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = 0 );
#if 0
    STISTATUS MeasureSetup              (UINT slot, UINT pin, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line );
#endif
    STISTATUS MeasureStart              (UINT slot, HVVI_CHANNEL_MODE measureMode );
    STISTATUS MeasureVMeter             (UINT slot, UINT pin, double* results, HVVI_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureVMeter             (UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode);
    STISTATUS MeasureVoltage            (UINT slot, UINT pin, double* results, HVVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureVoltage            (UINT slot, UINT pin, HVVI_RANGES measureRange);
    STISTATUS PulseSetup                (UINT slot, UINT pin, double gateOnTime,
                                         HVVI_GATE_SOURCE source = HVVI_CPU, HVVI_GATE_TRIG_MODE mode = HVVI_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS ReadMeasured              (UINT slot, double* results, int samples = 0);
    STISTATUS ReadMeasured              (UINT slot, UINT pin, double* results, int &samples);
    double    ReadMeasuredAverage       (UINT slot, int samples = 0);
    double    ReadMeasuredAverage       (UINT slot, UINT pin, int &samples);
    STISTATUS SetBandWidth              (UINT slot, UINT pin, double bandWidth);
    STISTATUS GetBandWidth              (UINT slot, UINT pin, double & bandWidth);
	STISTATUS SetCurrent                (UINT slot, UINT pin, double forceCurrent,
                                         HVVI_RANGES iRange = HVVI_RANGE_AUTO,
                                         double bandWidth = HVVI_BAND_DEFAULT, 
                                         BOOL ampMeterCompensation = FALSE);
	STISTATUS SetIClamps                (UINT slot, UINT pin,
                                         double iClampHi, double iClampLo,
                                         HVVI_RANGES clampRange = HVVI_RANGE_NO_CHANGE);
    STISTATUS SetMeasure                (UINT slot, UINT pin, HVVI_CHANNEL_MODE measureMode, HVVI_RANGES measureRange);
    
    STISTATUS SetRelays                 (UINT slot, UINT pin, HVVI_RELAY_COMMAND command, HVVI_RELAY_SET set);
	STISTATUS SetVClamps                (UINT slot, UINT pin,
                                         double vClampHi, double vClampLo,
                                         HVVI_RANGES clampRange = HVVI_RANGE_NO_CHANGE);
	STISTATUS SetVoltage                (UINT slot, UINT pin, double forceVoltage,
                                         HVVI_RANGES range = HVVI_RANGE_AUTO,
                                         double bandWidth = HVVI_BAND_DEFAULT, 
                                         BOOL ampMeterCompensation = FALSE);
    STISTATUS WaitForPulseReady         (UINT slot, UINT pin);
    STISTATUS IsPulseReady              (UINT slot, UINT pin, bool & isReady);
#endif

    /// Transient Detect
	STISTATUS SetTransientDetect		(UINT slot, UINT pin,
										 HVVI_CHANNEL_MODE VImode, HVVI_TRANSIENT_STATUS limMode,
										 double highlimit, double lowlimit);
	STISTATUS DisableTransientDetect 	(UINT slot, UINT pin);

    STISTATUS ConnectLocalGroundSense (UINT slot, HVVI_RELAY_COMMAND command);
    STISTATUS SetPowerRails (UINT slot, UINT pin, HVVI_POWER_RAIL rail); // HVVIx
    void      RailsMaxMin (HVVI_POWER_RAIL in, double &max, double &min); // HVVIx/HVVI

    STISTATUS SetForceGain     (UINT slot, UINT pin, HVVI_RANGES range, double gain, HVVI_POWER_RAIL rail = HVVI_RAIL_POSITIVE);
    STISTATUS SetForceOffset   (UINT slot, UINT pin, HVVI_RANGES range, double offset, HVVI_POWER_RAIL rail = HVVI_RAIL_POSITIVE);
    STISTATUS SetMeasureGain   (UINT slot, UINT pin, HVVI_RANGES range, double gain)  ;
    STISTATUS SetMeasureOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset);
    STISTATUS SetLowZOffset    (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset);
    STISTATUS SetHighZOffset   (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset);
    STISTATUS SetCMR           (UINT slot, UINT pin, STEPREG value);
    STISTATUS SetAnalogCMR     (UINT slot, UINT pinHi, UINT pinLo, STEPREG value);
    STISTATUS SetTransientDetectHighGain  (UINT slot, UINT pin, HVVI_RANGES range, double gain);
    STISTATUS SetTransientDetectHighOffset(UINT slot, UINT pin, HVVI_RANGES range, double offset);
    STISTATUS SetTransientDetectLowGain  (UINT slot, UINT pin, HVVI_RANGES range, double gain);
    STISTATUS SetTransientDetectLowOffset(UINT slot, UINT pin, HVVI_RANGES range, double offset);

    static BOOL      IsHvvi         (UINT slot);
    static BOOL      IsRangeValid   (UINT slot, HVVI_RANGES in);
    static BOOL      IsIRangeValid  (UINT slot, HVVI_RANGES in);
    static BOOL      IsVRangeValid  (UINT slot, HVVI_RANGES in);
    static BOOL      IsMVRangeValid (UINT slot, HVVI_RANGES in);
    static double    RangeMaximum   (HVVI_RANGES in);
    static double    MVRangeMaximum (HVVI_RANGES in);
    static HVVI_RANGES GetCurrentRange        (double value);
    static HVVI_RANGES GetVoltageRange        (double value);
    static HVVI_RANGES GetMeasureVoltageRange (double value);
    static HVVI_RANGES GetRangeFromString     (const char* rangeString);
    static UINT      ChannelCount   (UINT slot);
    static int       GetProgramedSamples (UINT slot, UINT pin);
    static UINT      GetSwitchDelay (UINT slot, UINT pin);

    StiHvvi() {};
    ~StiHvvi() {};
    // Required overrides.
    STISTATUS BoardInit     (UINT slot);
    BOOL SyncShadow         (UINT slot);
    BOOL IsThis             (UINT slot);
    StiHvviBoard* GetBoard  (UINT slot);
    const char* GetTraceModule (void) {return "Hvvi Driver API";}
    const char* GetTraceId     (void) {return "Hvvi Driver";}
private:
};
 
 
#endif
