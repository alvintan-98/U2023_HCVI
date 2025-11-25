/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Fcs api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Fcs_H
#define Fcs_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "FcsBoard.h"

class IDRIVERS_API StiFcs : public StiIDriver
{
    public:
#ifdef PINMAP_IAPI
    STISTATUS BoardInit					(const char* pinMap);
    UINT      ChannelCount				(const char* pinMap);
	BOOL      UnderCurrentAlarms        (const char* pinMap);
	FCS_OVER_DRIVE_ALARM_STATE OverDriveAlarms (const char* pinMap);
    STISTATUS ClearOverDriveAlarms      (const char* pinMap);
    STISTATUS ClearGateAlarms           (const char* pinMap);
    STISTATUS Connect                   (const char* pinMap, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE gate = FCS_GATE_SWITCH);
	STISTATUS ConnectMeasureSense       (const char* pinMap);
    STISTATUS Disconnect                (const char* pinMap);
	STISTATUS DisconnectMeasureSense    (const char* pinMap);
    FCS_GATE_ALARM_STATE GateAlarms     (const char* pinMap);
    STISTATUS GateOff                   (const char* pinMap, FCS_GATEOFF_MODE mode = FCS_GATEOFF_DEFAULT);
    STISTATUS GateOn                    (const char* pinMap);
    int       GetProgramedSamples		(const char* pinMap);
    BOOL      IsGatedOn                 (const char* pinMap);
    STISTATUS IsGatedOn                 (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsGatedOff                (const char* pinMap);
    STISTATUS IsGatedOff                (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsHighPowerOn             (const char* pinMap);
    BOOL	  IsFcs                     (const char* pinMap);
    BOOL      IsRangeValid				(const char* pinMap, FCS_RANGES in);
    BOOL      IsIRangeValid				(const char* pinMap, FCS_RANGES in);
    BOOL      IsVRangeValid				(const char* pinMap, FCS_RANGES in);
    BOOL      IsMVRangeValid			(const char* pinMap, FCS_RANGES in);
	STISTATUS MeasureAverageVoltage     (const char* pinMap, MultiSiteDouble results, FCS_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageVoltage     (const char* pinMap, FCS_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureIntoFifo           (const char* pinMap);
    double    MeasureRail               (const char* pinMap, FCS_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureRail               (const char* pinMap, MultiSiteDouble results, FCS_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureRailPercentage     (const char* pinMap, FCS_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureRailPercentage     (const char* pinMap, MultiSiteDouble results, FCS_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureSetup              (const char* pinMap, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup              (const char* pinMapHi, const char* pinMapLo, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteArray<double>& results, FCS_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureVoltage            (const char* pinMap, double * results, FCS_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteDouble results, FCS_RANGES measureRange );
	double    MeasureVoltage            (const char* pinMap, FCS_RANGES measureRange );
    STISTATUS PulseSetup                (const char* pinMap, double gateOnTime,
                                         FCS_GATE_SOURCE source = FCS_CPU, FCS_GATE_TRIG_MODE mode = FCS_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS PulseSetup                (const char* pinMap, MultiSiteDouble gateOnTime,
                                         FCS_GATE_SOURCE source = FCS_CPU, FCS_GATE_TRIG_MODE mode = FCS_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS ReadMeasured              (const char* pinMap, MultiSiteArray<double>& results, int samples = 0);
    STISTATUS ReadMeasured              (const char* pinMap, double * results, int samples = 0);
    STISTATUS ReadMeasuredAverage       (const char* pinMap, MultiSiteDouble& results, int samples = 0);
    double    ReadMeasuredAverage       (const char* pinMap, int samples = 0);
	STISTATUS ResetWatchdog             (const char* pinMap);
	STISTATUS SetCurrent                (const char* pinMap, MultiSiteDouble forceCurrent, FCS_RANGES iRange = FCS_RANGE_AUTO);
	STISTATUS SetCurrent                (const char* pinMap, double forceCurrent,          FCS_RANGES iRange = FCS_RANGE_AUTO);
    STISTATUS SetMeasure                (const char* pinMap, FCS_CHANNEL_MODE measureMode, FCS_RANGES measureRange);
//    STISTATUS SetPowerRails             (const char* pinMap, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail);
    STISTATUS SetRelays                 (const char* pinMap, FCS_RELAY_COMMAND command, FCS_RELAY_SET set);
    STISTATUS SetCalRelays              (const char* pinMap, FCS_RELAY_COMMAND command, FCS_CAL_RELAY_SET set);
	STISTATUS WaitForPulseReady         (const char* pinMap);
    STISTATUS ShutdownEnable            (const char* pinMap, BOOL eanble);
#endif                                                                                               
#ifndef NO_STRAIGHT_IAPI
    BOOL      UnderCurrentAlarms        (void); 
    BOOL      UnderCurrentAlarms        (UINT slot);
	BOOL      UnderCurrentAlarms        (UINT slot, UINT pin);
    BOOL      OverDriveAlarms           (void); 
    BOOL      OverDriveAlarms           (UINT slot);
	FCS_OVER_DRIVE_ALARM_STATE OverDriveAlarms (UINT slot, UINT pin);
    STISTATUS ClearOverDriveAlarms      (void);
    STISTATUS ClearOverDriveAlarms      (UINT slot);
    STISTATUS ClearGateAlarms           (void);
    STISTATUS ClearGateAlarms           (UINT slot);
    STISTATUS Connect                   (UINT slot, UINT pin, FCS_CONNECTION_MODE mode = FCS_CONNECTED, FCS_SWITCH_MODE gate = FCS_GATE_SWITCH);
    STISTATUS Connect                   (UINT* slot, UINT* pin, UINT pinCount, FCS_CONNECTION_MODE mode = FCS_CONNECTED, FCS_SWITCH_MODE gate = FCS_GATE_SWITCH);
    STISTATUS ConnectMeasureSense       (UINT slot, UINT pin);
    STISTATUS Disconnect                (UINT slot, UINT pin);
    STISTATUS Disconnect                (UINT* slot, UINT* pin, UINT pinCount);
    STISTATUS DisconnectMeasureSense    (UINT slot, UINT pin);
    BOOL      GateAlarms                (void);
    BOOL      GateAlarms                (UINT slot);
    FCS_GATE_ALARM_STATE GateAlarms     (UINT slot, UINT pin);
    STISTATUS GateOff                   (FCS_GATEOFF_MODE mode = FCS_GATEOFF_DEFAULT);
	STISTATUS GateOff                   (UINT slot, FCS_GATEOFF_MODE mode = FCS_GATEOFF_DEFAULT);
    STISTATUS GateOff                   (UINT slot, UINT pin, FCS_GATEOFF_MODE mode = FCS_GATEOFF_DEFAULT);
    STISTATUS GateOn                    (void);
	STISTATUS GateOn                    (UINT slot);
    STISTATUS GateOn                    (UINT slot, UINT pin);
    BOOL      IsGatedOff                (UINT slot, UINT pin);
    BOOL      IsGatedOn                 (UINT slot, UINT pin);
    BOOL      IsHighPowerOn             (void);
    BOOL      IsHighPowerOn             (UINT slot);
    double    MeasureAverageVoltage     (UINT slot, UINT pin, FCS_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureIntoFifo           (UINT slot);
    double    MeasureRail               (UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureRailPercentage     (UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureSetup              (UINT slot, UINT pin, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup              (UINT slot, UINT pinHi, UINT pinLo, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureVoltage            (UINT slot, UINT pin, double* results, FCS_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureVoltage            (UINT slot, UINT pin, FCS_RANGES measureRange);
    STISTATUS PulseSetup                (UINT slot, UINT pin, double gateOnTime,
                                         FCS_GATE_SOURCE source = FCS_CPU, FCS_GATE_TRIG_MODE mode = FCS_EDGE,
                                         SYNCBUS_LINE line = SYNCBUS_LINE_1);
    STISTATUS ReadMeasured              (UINT slot, double* results, int samples = 0);
    double    ReadMeasuredAverage       (UINT slot, int samples = 0);
    STISTATUS ResetWatchdog             (UINT slot, UINT pin);
	STISTATUS SetCurrent                (UINT slot, UINT pin, double forceCurrent, FCS_RANGES iRange = FCS_RANGE_AUTO);
    STISTATUS SetMeasure                (UINT slot, UINT pin, FCS_CHANNEL_MODE measureMode, FCS_RANGES measureRange);
//    STISTATUS SetPowerRails             (UINT slot, UINT pin, FCS_POWER_RAIL posRail,    FCS_POWER_RAIL negRail);
    STISTATUS SetRelays                 (UINT slot, UINT pin, FCS_RELAY_COMMAND command, FCS_RELAY_SET set);
    STISTATUS SetCalRelays              (UINT slot,           FCS_RELAY_COMMAND command, FCS_CAL_RELAY_SET set);
    STISTATUS WaitForPulseReady         (UINT slot, UINT pin);
    STISTATUS ShutdownEnable            (UINT slot, UINT pin, BOOL eanble);
#endif

	STISTATUS SetForceGain     (UINT slot, UINT pin, FCS_RANGES range, double gain)  ;
    STISTATUS SetForceOffset   (UINT slot, UINT pin, FCS_RANGES range, double offset);
    STISTATUS SetMeasureGain   (UINT slot, UINT pin, FCS_RANGES range, double gain)  ;
    STISTATUS SetMeasureOffset (UINT slot, UINT pin, FCS_RANGES range, double offset);
    STISTATUS SetAnalogCMR     (UINT slot, UINT pin, STEPREG value);
    STISTATUS SetAnalogSpare   (UINT slot, STEPREG value);

    static BOOL      IsFcs          (UINT slot);
    static BOOL      IsRangeValid   (UINT slot, FCS_RANGES in);
    static BOOL      IsIRangeValid  (UINT slot, FCS_RANGES in);
    static BOOL      IsVRangeValid  (UINT slot, FCS_RANGES in);
    static BOOL      IsMVRangeValid (UINT slot, FCS_RANGES in);
    static double    RangeMaximum   (FCS_RANGES in);
    static double    MVRangeMaximum (FCS_RANGES in);
    static FCS_RANGES GetCurrentRange        (double value);
    static FCS_RANGES GetVoltageRange        (double value);
    static FCS_RANGES GetMeasureVoltageRange (double value);
    static FCS_RANGES GetRangeFromString     (const char* rangeString);
    static UINT      ChannelCount   (UINT slot);
    static int       GetProgramedSamples (UINT slot, UINT pin);

    StiFcs() {};
    ~StiFcs() {};
    // Required overrides.
    STISTATUS BoardInit     (UINT slot);
    BOOL SyncShadow         (UINT slot);
    STISTATUS BoardReset	(UINT slot);
    BOOL IsThis             (UINT slot);
    StiFcsBoard* GetBoard   (UINT slot);
    const char* GetTraceModule (void) {return "Fcs Driver API";}
    const char* GetTraceId     (void) {return "Fcs Driver";}
    FcsHardwareStatus* GetHs (UINT slot);
private:
};
 
 
#endif
