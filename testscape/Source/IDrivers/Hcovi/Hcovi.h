/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Hcovi api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Hcovi_H
#define Hcovi_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "HcoviBoard.h"

class IDRIVERS_API StiHcovi : public StiIDriver
{
    public:
#ifdef PINMAP_IAPI
    STISTATUS BoardInit					(const char* pinMap);
    UINT      ChannelCount				(const char* pinMap);
    HCOVI_CLAMP_ALARM_STATE ClampAlarms (const char* pinMap);
    STISTATUS ClearClampAlarms          (const char* pinMap);
    STISTATUS ClearTemperatureAlarms    (const char* pinMap);
    STISTATUS Connect                   (const char* pinMap, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate = HCOVI_GATE_SWITCH);
    STISTATUS ConnectAnalog             (const char* pinMap, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate = HCOVI_GATE_SWITCH);
    STISTATUS Disconnect                (const char* pinMap);
    STISTATUS GateOff                   (const char* pinMap);
    STISTATUS GateOn                    (const char* pinMap);
    int       GetProgramedSamples		(const char* pinMap);
    BOOL      IsGatedOn                 (const char* pinMap);
    STISTATUS IsGatedOn                 (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsGatedOff                (const char* pinMap);
    STISTATUS IsGatedOff                (const char* pinMap, MultiSiteBool *msResults);
    BOOL      IsHcovi					(const char* pinMap);
    BOOL      IsRangeValid				(const char* pinMap, HCOVI_RANGES in);
    BOOL      IsIRangeValid				(const char* pinMap, HCOVI_RANGES in);
    BOOL      IsVRangeValid				(const char* pinMap, HCOVI_RANGES in);
    BOOL      IsMVRangeValid			(const char* pinMap, HCOVI_RANGES in);
	STISTATUS MeasureAverageCurrent     (const char* pinMap, MultiSiteDouble results, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageCurrent     (const char* pinMap, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageParallelCurrent (const char* pinMap, MultiSiteDouble results, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageParallelCurrent (const char* pinMap, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, MultiSiteDouble results, HCOVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, HCOVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageVoltage     (const char* pinMap, MultiSiteDouble results, HCOVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageVoltage     (const char* pinMap, HCOVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, MultiSiteArray<double>& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, double * results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (const char* pinMap, MultiSiteDouble result);  
	double    MeasureCurrent            (const char* pinMap);
    STISTATUS MeasureParallelCurrent    (const char* pinMap, MultiSiteArray<double>& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureParallelCurrent    (const char* pinMap, double * results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureParallelCurrent    (const char* pinMap, MultiSiteDouble result);  
	double    MeasureParallelCurrent    (const char* pinMap);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, MultiSiteArray<double>& results, HCOVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, double * results, HCOVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, MultiSiteDouble results, HCOVI_RANGES measureRange);
	double	  MeasureDifferential       (const char* pinMapHi, const char* pinMapLo, HCOVI_RANGES measureRange);
    STISTATUS MeasureSetup              (const char* pinMap, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup              (const char* pinMapHi, const char* pinMapLo, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteArray<double>& results, HCOVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureVoltage            (const char* pinMap, double * results, HCOVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureVoltage            (const char* pinMap, MultiSiteDouble results, HCOVI_RANGES measureRange );
	double    MeasureVoltage            (const char* pinMap, HCOVI_RANGES measureRange );
    STISTATUS ReadMeasured              (const char* pinMap, MultiSiteArray<double>& results, int samples = 0);
    STISTATUS ReadMeasured              (const char* pinMap, double * results, int samples = 0);
    STISTATUS ReadMeasuredAverage       (const char* pinMap, MultiSiteDouble& results, int samples = 0);
    double    ReadMeasuredAverage       (const char* pinMap, int samples = 0);
	STISTATUS SetCurrent                (const char* pinMap, MultiSiteDouble forceVoltage,
                                         double iClampHi, double iClampLo,
                                         HCOVI_RANGES iRange = HCOVI_RANGE_AUTO);
	STISTATUS SetCurrent                (const char* pinMap,double forceVoltage,
                                         double iClampHi, double iClampLo,
                                         HCOVI_RANGES iRange = HCOVI_RANGE_AUTO);
	STISTATUS SetCurrentRange           (const char* pinMap, HCOVI_RANGES iRange);
    STISTATUS SetMeasure                (const char* pinMap, HCOVI_CHANNEL_MODE measureMode, HCOVI_RANGES measureRange, BOOL adjustCurrentClamps = FALSE);
    
    STISTATUS SetRelays                 (const char* pinMap, HCOVI_RELAY_COMMAND command, HCOVI_RELAY_SET set);
    STISTATUS SetCBits                  (const char* pinMap, HCOVI_RELAY_COMMAND command);
	STISTATUS SetVoltage                (const char* pinMap, MultiSiteDouble forceVoltage,
                                         double iClampHi, double iClampLo,
                                         HCOVI_RANGES iMeasureRange = HCOVI_RANGE_NO_CHANGE,
                                         HCOVI_RANGES vrange = HCOVI_RANGE_AUTO);
	STISTATUS SetVoltage                (const char* pinMap, double forceVoltage,
                                         double iClampHi, double iClampLo,
                                         HCOVI_RANGES iMeasureRange = HCOVI_RANGE_NO_CHANGE,
                                         HCOVI_RANGES vrange = HCOVI_RANGE_AUTO);
    STISTATUS SetCompensation           (const char* pinMap, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time);
    BOOL      TemperatureAlarms         (const char* pinMap);
#endif                                                                                               
#ifndef NO_STRAIGHT_IAPI
    BOOL      ClampAlarms               (UINT slot);
	HCOVI_CLAMP_ALARM_STATE ClampAlarms (UINT slot, UINT pin);
    STISTATUS ClearClampAlarms          (UINT slot);
    STISTATUS ClearTemperatureAlarms    (UINT slot);    
    STISTATUS Connect                   (UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate = HCOVI_GATE_SWITCH);
    STISTATUS Connect                   (UINT* slot, UINT* pin, UINT pinCount, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate = HCOVI_GATE_SWITCH);
    STISTATUS ConnectAnalog             (UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate = HCOVI_GATE_SWITCH);
    
    STISTATUS Disconnect                (UINT slot, UINT pin);
    STISTATUS Disconnect                (UINT* slot, UINT* pin, UINT pinCount);    
    STISTATUS GateOff                   (void);
    STISTATUS GateOff                   (UINT slot);
    STISTATUS GateOff                   (UINT slot, UINT pin);
	STISTATUS GateOn                    (UINT slot);
    STISTATUS GateOn                    (UINT slot, UINT pin);
    BOOL      IsGatedOff                (UINT slot, UINT pin);
    BOOL      IsGatedOn                 (UINT slot, UINT pin);
    static int GetFIFOCount		        (UINT slot, UINT chan);  // SPR114552_DROTH  
    void      ResetFIFO		        (UINT slot); 
    double    MeasureAverageCurrent     (UINT slot, UINT pin, /*HCOVI_RANGES measureRange, */int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageParallelCurrent(UINT slot, UINT pin, /*HCOVI_RANGES measureRange, */int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HCOVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageVoltage     (UINT slot, UINT pin, HCOVI_RANGES measureRange, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent            (UINT slot, UINT pin, double* results, /*HCOVI_RANGES measureRange, */int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureParallelCurrent    (UINT slot, UINT pin, double* results, /*HCOVI_RANGES measureRange, */int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureDifferential       (UINT slot, UINT pinHi, UINT pinLo, double* results, HCOVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureDifferential       (UINT slot, UINT pinHi, UINT pinLo, HCOVI_RANGES measureRange);
    STISTATUS WaitForFifoCount          (UINT slot, int  unreadCount, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS WaitForMeasure            (UINT slot, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS MeasureIntoFifo           (UINT slot);
    STISTATUS MeasureSetup              (UINT slot, UINT pin, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup              (UINT slot, UINT pinHi, UINT pinLo, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureVoltage            (UINT slot, UINT pin, double* results, HCOVI_RANGES measureRange, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS ReadMeasured              (UINT slot, double* results, int samples = 0);
    double    ReadMeasuredAverage       (UINT slot, int samples = 0);
	STISTATUS SetCurrent                (UINT slot, UINT pin, double forceCurrent,
                                         double iClampHi, double iClampLo,
                                         HCOVI_RANGES iRange = HCOVI_RANGE_AUTO);
    STISTATUS SetMeasure                (UINT slot, UINT pin, HCOVI_CHANNEL_MODE measureMode, HCOVI_RANGES measureRange, BOOL adjustCurrentClamps = FALSE);
    
    STISTATUS SetRelays                 (UINT slot, UINT pin, HCOVI_RELAY_COMMAND command, HCOVI_RELAY_SET set);
    STISTATUS SetCBits                  (UINT slot, UINT pin, HCOVI_RELAY_COMMAND command);
    STISTATUS SetParallel               (UINT slot, UINT masterPin, UINT* slavePins, UINT pinCount, BOOL parallel);
    BOOL      PossibleSlave             (UINT slot, UINT masterPin, UINT slavePin);
    BOOL      PossibleMaster            (UINT slot, UINT masterPin);
    UINT      ParallelChannels          (UINT slot, UINT masterPin);
    STISTATUS ParallelReset             (UINT slot, UINT masterPin);
    void      ParallelReset             (void);
	STISTATUS SetVoltage                (UINT slot, UINT pin, double forceVoltage,
                                         double iClampHi, double iClampLo,
                                         HCOVI_RANGES iMeasureRange = HCOVI_RANGE_NO_CHANGE,
                                         HCOVI_RANGES vrange = HCOVI_RANGE_AUTO);
    STISTATUS SetCompensation           (UINT slot, UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest = HCOVI_COMP_DCTEST_OFF);
    STISTATUS SetCompensation           (UINT slot, UINT pin, double gain, double time);
    STISTATUS SetCompensation           (UINT slot, UINT pin, double capacitance, double iRange, double gain, double time);
    STISTATUS SetCompensation           (UINT slot, UINT pin, double capacitance);
    void      GetCompensationUser       (UINT slot, UINT pin, double& gain, double& time);
    BOOL      TemperatureAlarms		    (UINT slot, UINT pin);
#endif

    STISTATUS ConnectLocalGroundSense (UINT slot, HCOVI_RELAY_COMMAND command);

	STISTATUS SetForceGain     (UINT slot, UINT pin, HCOVI_RANGES range, double gain)  ;
    STISTATUS SetForceOffset   (UINT slot, UINT pin, HCOVI_RANGES range, double offset);
    STISTATUS SetMeasureGain   (UINT slot, UINT pin, HCOVI_RANGES range, double gain)  ;
    STISTATUS SetMeasureOffset (UINT slot, UINT pin, HCOVI_RANGES range, double offset);
    STISTATUS SetParallelMeasureGain    (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double gain);
    STISTATUS SetParallelMeasureOffset  (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double offset);
    STISTATUS SetCMR           (UINT slot, UINT pin, STEPREG value);
    STISTATUS SetAnalogCMR     (UINT slot, UINT pinHi, UINT pinLo, STEPREG value);
    STISTATUS SetAnalogSpare   (UINT slot, STEPREG value);

    static BOOL     IsHcovi         (UINT slot);
    static BOOL     IsRangeValid    (UINT slot, HCOVI_RANGES in);
    static BOOL     IsIRangeValid   (UINT slot, HCOVI_RANGES in);
    static BOOL     IsVRangeValid   (UINT slot, HCOVI_RANGES in);
    static BOOL     IsMVRangeValid  (UINT slot, HCOVI_RANGES in);
    static double   RangeMaximum    (HCOVI_RANGES in);
    static double   MVRangeMaximum  (HCOVI_RANGES in);
    static HCOVI_RANGES GetCurrentRange        (UINT slot, UINT pin, double value);
    static HCOVI_RANGES GetCurrentRange        (double value);
    static HCOVI_RANGES GetVoltageRange        (double value);
    static HCOVI_RANGES GetMeasureVoltageRange (double value);
    static HCOVI_RANGES GetRangeFromString     (const char* rangeString);
    static UINT      ChannelCount   (UINT slot);
    static HCOVI_COMP_TIME GetCompensationTime (UINT slot, UINT pin);

    StiHcovi() {};
    ~StiHcovi() {};
    // Required overrides.
    STISTATUS BoardInit     (UINT slot);
    BOOL SyncShadow         (UINT slot);
    BOOL IsThis             (UINT slot);
    StiHcoviBoard* GetBoard  (UINT slot);
    const char* GetTraceModule (void) {return "Hcovi Driver API";}
    const char* GetTraceId     (void) {return "Hcovi Driver";}
private:
};
 
 
#endif
