/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// OVI api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
// ========================================================================= 

#ifndef Ovi_H
#define Ovi_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "ViBoard.h"

class IDRIVERS_API StiVi : public StiIDriver
{
    public:

#ifndef NO_STRAIGHT_IAPI
    BOOL      ClampAlarms			(void); 
 	VI_ALARM_STATE ClampAlarms		(UINT slot, UINT pin);
    STISTATUS ClearClampAlarms		(void);
    STISTATUS ClearClampAlarms		(UINT slot);
    STISTATUS ClearTemperatureAlarms(void);
    STISTATUS ClearTemperatureAlarms(UINT slot);    
	STISTATUS Connect				(UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate = VI_GATE_SWITCH, double hotSwitchRelayDelay = 0.0);
	STISTATUS Connect				(UINT* slot, UINT* pin, UINT pinCount, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate = VI_GATE_SWITCH);
    STISTATUS ConnectAnalog			(UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate = VI_GATE_SWITCH);
    STISTATUS ConnectAnalogBus		(UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set);
    STISTATUS ConnectModulation		(UINT slot, UINT pin, OVI_MODULATION mode);
    STISTATUS Disconnect			(UINT slot, UINT pin);
    STISTATUS Disconnect			(UINT* slot, UINT* pin, UINT pinCount);
    STISTATUS DisconnectModulation	(UINT slot, UINT pin);
    STISTATUS GateOff				(void);
	STISTATUS GateOff				(UINT slot);
    STISTATUS GateOff				(UINT slot, UINT pin);
	STISTATUS GateOn				(UINT slot);
    STISTATUS GateOn				(UINT slot, UINT pin);
    double    MeasureAverageCurrent	(UINT slot, UINT pin, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureAverageVoltage	(UINT slot, UINT pin, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent		(UINT slot, UINT pin, double* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureCurrent		(UINT slot, UINT pin);
    STISTATUS MeasureDifferential	(UINT slot, UINT pinHi, UINT pinLo, double* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureDifferential	(UINT slot, UINT pinHi, UINT pinLo);
    STISTATUS WaitForFifoCount      (UINT slot, int  unreadCount, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS WaitForMeasure        (UINT slot, double timeout = VI_READ_TIMEOUT_TIME);
    STISTATUS MeasureVoltage		(UINT slot, UINT pin, double* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    double    MeasureVoltage		(UINT slot, UINT pin);
    STISTATUS MeasureSetup			(UINT slot, UINT pin, VI_CHANNEL_MODE mode, VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup			(UINT slot, UINT pinHi, UINT pinLo,         VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS ReadMeasured			(UINT slot, double* results, int samples = 0);
    double    ReadMeasuredAverage	(UINT slot, int samples = 0);
    STISTATUS SetMeasure			(UINT slot, UINT pin, VI_CHANNEL_MODE measureMode, VI_RANGES measureRange, BOOL adjustCurrentClamps = FALSE);
    STISTATUS SetCBits				(UINT slot, UINT pin, VI_RELAY_COMMAND command);
	STISTATUS SetCurrent			(UINT slot, UINT pin, double forceCurrent,double vClampHi,double vClampLo,VI_RANGES iRange = VI_RANGE_AUTO, VI_RANGES measureRange = VI_RANGE_16V,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
	STISTATUS SetCurrentRange		(UINT slot, UINT pin, VI_RANGES iRange, VI_RANGES measureRange, VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
    STISTATUS SetRelays				(UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set);
	STISTATUS SetVoltage			(UINT slot, UINT pin, double forceVoltage,double iClampHi,double iClampLo,VI_RANGES clampRange = VI_RANGE_AUTO, VI_RANGES range = VI_RANGE_AUTO,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
    BOOL      TemperatureAlarms		(void);
    BOOL      TemperatureAlarms		(UINT slot, UINT pin);
    STISTATUS SetVi16BExtended      (UINT slot, BOOL extended);
	int    	  GetSetupSampleCount	(UINT slot);

#endif

#ifdef PINMAP_IAPI
    STISTATUS BoardInit				(const char* pinMap);
    VI_ALARM_STATE ClampAlarms		(const char* pinMap);
    STISTATUS ClearClampAlarms		(const char* pinMap);
    STISTATUS ClearTemperatureAlarms(const char* pinMap);
	STISTATUS Connect				(const char* pinMap, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate = VI_GATE_SWITCH, double hotSwitchRelayDelay = 0.0);
    STISTATUS ConnectAnalog			(const char* pinMap, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate = VI_GATE_SWITCH);
	STISTATUS ConnectAnalogBus		(const char* pinMap, VI_RELAY_COMMAND command, VI_RELAY_SET set);
	STISTATUS ConnectLocalGroundSense (const char* name, VI_RELAY_COMMAND command);
	STISTATUS ConnectModulation		(const char* pinMap, OVI_MODULATION mode);
    STISTATUS Disconnect			(const char* pinMap);
	STISTATUS DisconnectModulation  (const char* pinMap);
    STISTATUS IsGatedOff			(const char* pinMap,MultiSiteBool *msResult);
    BOOL      IsGatedOff			(const char* pinMap);
    STISTATUS IsGatedOn				(const char* pinMap,MultiSiteBool *msResult);
    BOOL      IsGatedOn				(const char* pinMap);
    BOOL	  IsOvi					(const char* pinMap);
    BOOL      IsVi16				(const char* pinMap);
    BOOL      IsVi16B				(const char* pinMap);
    BOOL	  IsRangeValid			(const char* pinMap, VI_RANGES in);
    BOOL	  IsIRangeValid			(const char* pinMap, VI_RANGES in);
    BOOL	  IsVRangeValid			(const char* pinMap, VI_RANGES in);
    BOOL      IsMVRangeValid		(const char* pinMap, VI_RANGES in);
    STISTATUS GateOff				(const char* pinMap);
    STISTATUS GateOn				(const char* pinMap);
    VI_RANGES GetCurrentRange       (const char* pinMap, double value);
    VI_RANGES GetVoltageRange       (const char* pinMap, double value);
	STISTATUS MeasureAverageCurrent	(const char* pinMap, MultiSiteDouble& results, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageCurrent	(const char* pinMap, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, MultiSiteDouble& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageDifferential(const char* pinMapHi, const char* pinMapLo, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureAverageVoltage	(const char* pinMap, MultiSiteDouble& results, int samples, double period = SAMPLE_PERIOD_MINIMUM);
	double    MeasureAverageVoltage	(const char* pinMap, int samples, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureIntoFifo		(const char* pinMap);
	STISTATUS MeasureDifferential	(const char* pinMapHi, const char* pinMapLo, MultiSiteArray<double>& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential	(const char* pinMapHi, const char* pinMapLo, double * results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureDifferential	(const char* pinMapHi, const char* pinMapLo,	MultiSiteDouble& results);
	double	  MeasureDifferential	(const char* pinMapHi, const char* pinMapLo);
    STISTATUS MeasureSetup			(const char* pinMap, VI_CHANNEL_MODE mode,        VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureSetup			(const char* pinMapHi, const char* pinMapLo, VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo = TRUE);
    STISTATUS MeasureCurrent		(const char* pinMap, MultiSiteArray<double>& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent		(const char* pinMap, double * results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureCurrent		(const char* pinMap, MultiSiteDouble& result);  
	double    MeasureCurrent		(const char* pinMap);
    STISTATUS MeasureVoltage		(const char* pinMap, MultiSiteArray<double>& results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS MeasureVoltage		(const char* pinMap, double * results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS MeasureVoltage		(const char* pinMap, MultiSiteDouble& results );
	double    MeasureVoltage		(const char* pinMap);
	STISTATUS ReadData				(const char* pinMap, STEPREG* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
    STISTATUS ReadMeasured			(const char* pinMap, MultiSiteArray<double>& results, int samples = 0);
    STISTATUS ReadMeasured			(const char* pinMap, double * results, int samples = 0);
    STISTATUS ReadMeasuredAverage	(const char* pinMap, MultiSiteDouble& results, int samples = 0);
    double    ReadMeasuredAverage	(const char* pinMap, int samples = 0);
    STISTATUS SetMeasure			(const char* pinMap, VI_CHANNEL_MODE measureMode, VI_RANGES measureRange, BOOL adjustCurrentClamps = FALSE);
    STISTATUS SetCBits				(const char* pinMap, VI_RELAY_COMMAND command);
	STISTATUS SetCurrent			(const char* pinMap, MultiSiteDouble forceCurrent,MultiSiteDouble vClampHi,MultiSiteDouble vClampLo,VI_RANGES iRange = VI_RANGE_AUTO, VI_RANGES measureRange = VI_RANGE_16V,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
	STISTATUS SetCurrent			(const char* pinMap, MultiSiteDouble forceCurrent,double		  vClampHi,double		   vClampLo,VI_RANGES iRange = VI_RANGE_AUTO, VI_RANGES measureRange = VI_RANGE_16V,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
	STISTATUS SetCurrent			(const char* pinMap, double          forceCurrent,double          vClampHi,double          vClampLo,VI_RANGES iRange = VI_RANGE_AUTO, VI_RANGES measureRange = VI_RANGE_16V,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
	STISTATUS SetCurrentRange		(const char* pinMap, VI_RANGES iRange, VI_RANGES measureRange, VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
    STISTATUS SetRelays				(const char* pinMap, VI_RELAY_COMMAND command, VI_RELAY_SET set);
	STISTATUS SetVoltage			(const char* pinMap, MultiSiteDouble forceVoltage,MultiSiteDouble iClampHi,MultiSiteDouble iClampLo,VI_RANGES clampRange = VI_RANGE_AUTO, VI_RANGES range = VI_RANGE_AUTO,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
	STISTATUS SetVoltage			(const char* pinMap, MultiSiteDouble forceVoltage,double		  iClampHi,double		   iClampLo,VI_RANGES clampRange = VI_RANGE_AUTO, VI_RANGES range = VI_RANGE_AUTO,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
	STISTATUS SetVoltage			(const char* pinMap, double          forceVoltage,double          iClampHi,double          iClampLo,VI_RANGES clampRange = VI_RANGE_AUTO, VI_RANGES range = VI_RANGE_AUTO,VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
	STISTATUS SetVoltageRange		(const char* pinMap, VI_RANGES vRange, VI_RANGES clampRange, VI_CONTROL_MODE mode = VI_BAND_DEFAULT);
    BOOL      TemperatureAlarms		(const char* pinMap);
#endif

	STISTATUS ReadData				(UINT slot, STEPREG* results, int samples = 1, double period = SAMPLE_PERIOD_MINIMUM);
	STISTATUS ClearFifo				(UINT slot);
    STISTATUS ConnectLocalGroundSense (UINT slot, VI_RELAY_COMMAND command);

	STISTATUS AssignUForceCalPoints	(UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts );
	STISTATUS AssignUMeasureCalPoints(UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts );
    
	STISTATUS SetVCalMode			(UINT slot, VI_CAL_MODE mode );
	STISTATUS GetVCalMode			(UINT slot, VI_CAL_MODE &mode ) const;
    
	STISTATUS SetVCalPnts			( UINT slot, const DoubleArr &p );
	STISTATUS GetVCalPnts			( UINT slot, DoubleArr &p ) const;

    STISTATUS SetCMR                (UINT slot, UINT pin, STEPREG value);
	STISTATUS SetForceGain			(UINT slot, UINT pin, VI_RANGES range, double gain)  ;
    STISTATUS SetForceOffset		(UINT slot, UINT pin, VI_RANGES range, double offset);
    STISTATUS SetMeasureGain		(UINT slot, UINT pin, VI_RANGES range, double gain)  ;
    STISTATUS SetMeasureOffset		(UINT slot, UINT pin, VI_RANGES range, double offset);
    STISTATUS SetDifferentialGain   (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double value);
    STISTATUS SetDifferentialOffset (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double value);
	VI_RANGES GetRange              (UINT slot, UINT pin);

    static BOOL IsOvi				(UINT slot);
    static BOOL IsVi16				(UINT slot);
    static BOOL IsVi16B				(UINT slot);
    static BOOL IsRangeValid		(UINT slot, VI_RANGES in);
    static BOOL IsIRangeValid		(UINT slot, VI_RANGES in);
    static BOOL IsVRangeValid		(UINT slot, VI_RANGES in);
    static BOOL IsMVRangeValid		(UINT slot, VI_RANGES in);
    static double RangeMaximum		(VI_RANGES in);
    static int GetFIFOCount		(UINT slot, UINT chan);  // SPR114552_DROTH
    static double MVRangeMaximum	(VI_RANGES in);
    static VI_RANGES GetCurrentRange        (UINT slot, double value);
    static VI_RANGES GetVoltageRange        (UINT slot, double value);
    static VI_RANGES GetMeasureVoltageRange (UINT slot, double value);
    static VI_RANGES GetRangeFromString     (const char* rangeString);
    static UINT      ChannelCount			(UINT slot);
    
    int     GetChanFromPin      (USHORT chan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);
    int     GetSlotFromPin      (USHORT chan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);
    void    StoreChannelMap     (CHANNEL_MAP *cMap, ULONG maxChan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);
    void    SetupChannelMap     (CHANNEL_MAP *cMap, int * maxChan, TESTHEAD_SLOT_TYPE sType = TH_SLOT_EMPTY);

    StiVi(); 
    ~StiVi();
    STISTATUS BoardInit		(UINT slot);
    STISTATUS AllBoardInit	(void);
    BOOL      SyncShadow	(UINT slot);
    BOOL IsThis				(UINT slot);

    const char* GetTraceModule	(void) {return "Ovi/Vi16 Driver API";}
    const char* GetTraceId		(void) {return "Ovi/Vi16 Driver";}
    StiViBoard* GetBoard		(UINT slot);

private:
    static CHANNEL_MAP *oviChanMap;
    static int*       oviMapMaxChan;
    static CHANNEL_MAP *localOviChanMap;
    static int       localOviMapMaxChan;
};

#endif
