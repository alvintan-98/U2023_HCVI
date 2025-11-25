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

#include "Ovi.h"
#include "OviIDriver.h"


CHANNEL_MAP *StiVi::oviChanMap = NULL;
int * StiVi::oviMapMaxChan = NULL;

CHANNEL_MAP *StiVi::localOviChanMap = NULL;
int       StiVi::localOviMapMaxChan = 0;



StiVi::StiVi():StiIDriver()
{};

StiVi::~StiVi()
{};

StiViBoard* StiVi::GetBoard (UINT slot)
{
    return ViGetTestHeadBoard (slot);
}

// ========================================================================= 
// SetVoltage
STISTATUS StiVi::SetVoltage (UINT slot,UINT pin,double forceVoltage,double iClampHi,double iClampLo,
                           VI_RANGES clampRange, VI_RANGES range, VI_CONTROL_MODE mode)
{	//slot/chan version
	STISTATUS status = ViSetVoltage(slot, pin, forceVoltage, iClampHi, iClampLo, range, clampRange, mode);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::SetVoltage (const char* name,double forceVoltage,double iClampHi,double iClampLo,
                           VI_RANGES clampRange, VI_RANGES range, VI_CONTROL_MODE mode)
{	// pinmap single-site version
	STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage, iClampHi, iClampLo, clampRange, range, mode));
    return status;
}
STISTATUS StiVi::SetVoltage (const char* name,MultiSiteDouble forceVoltage,MultiSiteDouble iClampHi,MultiSiteDouble iClampLo,
                           VI_RANGES clampRange, VI_RANGES range, VI_CONTROL_MODE mode)
{	// pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage[site], iClampHi[site], iClampLo[site], clampRange, range, mode));
    return status;
}
STISTATUS StiVi::SetVoltage (const char* name,MultiSiteDouble forceVoltage,double iClampHi,double iClampLo,
                           VI_RANGES clampRange, VI_RANGES range, VI_CONTROL_MODE mode)
{	// pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage[site], iClampHi, iClampLo, clampRange, range, mode));
    return status;
}
#endif

// ========================================================================= 
// SetCurrent
STISTATUS StiVi::SetCurrent (UINT slot,UINT pin,double forceCurrent,double vClampHi,double vClampLo,
                           VI_RANGES iRange,VI_RANGES measureRange,VI_CONTROL_MODE mode)
{	//slot/chan version
	STISTATUS status = ViSetCurrent(slot, pin, forceCurrent, vClampHi, vClampLo, iRange, measureRange, mode);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::SetCurrent (const char* name,double forceCurrent,double vClampHi,double vClampLo,
                           VI_RANGES iRange,VI_RANGES measureRange,VI_CONTROL_MODE mode)
{	// pinmap single-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent, vClampHi, vClampLo, iRange, measureRange, mode));
    return status;
}
STISTATUS StiVi::SetCurrent (const char* name,MultiSiteDouble forceCurrent,MultiSiteDouble vClampHi,MultiSiteDouble vClampLo,
                           VI_RANGES iRange,VI_RANGES measureRange,VI_CONTROL_MODE mode)
{	// pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent[site], vClampHi[site], vClampLo[site], iRange, measureRange, mode));
    return status;
}
STISTATUS StiVi::SetCurrent (const char* name,MultiSiteDouble forceCurrent,double vClampHi,double vClampLo,
                           VI_RANGES iRange,VI_RANGES measureRange,VI_CONTROL_MODE mode)
{	// pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent[site], vClampHi, vClampLo, iRange, measureRange, mode));
    return status;
}
#endif

#ifdef PINMAP_IAPI
STISTATUS StiVi::SetVoltageRange (const char* name, VI_RANGES vRange, VI_RANGES clampRange, VI_CONTROL_MODE mode)
{	//pinmap all sites version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetVoltageRange (pinMap.GetAddress(site), pinMap.GetPin(site), vRange, clampRange, mode));
    return status;
}
#endif

// ========================================================================= 
// SetCurrentRange
STISTATUS StiVi::SetCurrentRange (UINT slot, UINT pin, VI_RANGES iRange, VI_RANGES measureRange, VI_CONTROL_MODE mode)
{	//slot/chan version
	STISTATUS status = ViSetCurrentRange(slot, pin, iRange, measureRange, mode);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::SetCurrentRange (const char* name, VI_RANGES iRange, VI_RANGES measureRange, VI_CONTROL_MODE mode)
{	//pinmap all sites version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetCurrentRange (pinMap.GetAddress(site), pinMap.GetPin(site), iRange, measureRange, mode));
    return status;
}
#endif

// ========================================================================= 
// ConnectModulation
STISTATUS StiVi::ConnectModulation(UINT slot, UINT pin, OVI_MODULATION mode)
{	//slot/chan version
    STISTATUS status = OviConnectModulation (slot, pin, mode);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::ConnectModulation (const char* name, OVI_MODULATION modulation)
{	//pinmap all sites version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ConnectModulation (pinMap.GetAddress(site), pinMap.GetPin(site), modulation));
    return status;
}
#endif
STISTATUS StiVi::DisconnectModulation(UINT slot, UINT pin)
{	//slot/chan version
    STISTATUS status = OviDisconnectModulation (slot, pin);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::DisconnectModulation (const char* name)
{	//pinmap all sites version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (DisconnectModulation (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// SetMeasure
STISTATUS StiVi::SetMeasure (UINT   slot, UINT   pin, VI_CHANNEL_MODE measureMode, VI_RANGES measureRange, BOOL adjustCurrentClamps)
{	//slot/chan version
	STISTATUS status = ViSetMeasure (slot, pin, measureMode, measureRange, adjustCurrentClamps);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::SetMeasure (const char* name, VI_CHANNEL_MODE measureMode, VI_RANGES measureRange, BOOL adjustCurrentClamps)
{	//pinmap all sites version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetMeasure (pinMap.GetAddress(site), pinMap.GetPin(site), measureMode, measureRange, adjustCurrentClamps));
    return status;
}
#endif

// ========================================================================= 
// MeasureSetup
STISTATUS StiVi::MeasureSetup(UINT slot, UINT pin, VI_CHANNEL_MODE mode, VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return ViMeasureSetup (slot, pin, 0, mode, measureMode, samples, period, line, resetFifo);
}
STISTATUS StiVi::MeasureSetup(UINT slot, UINT pinHi, UINT pinLo, VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version for differential voltage
    return ViMeasureSetup (slot, pinHi, pinLo, VI_MODE_DIFFERENTIAL, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::MeasureSetup(const char* name, VI_CHANNEL_MODE mode, VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site), 0, mode, measureMode, samples, period, line, resetFifo));
    return status;
}

STISTATUS StiVi::MeasureSetup(const char* name, const char* nameLo, VI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version for differential voltage
   STISTATUS       status = STISTATUS_OK;
	const StiPinMap& pinMapLo = GetPinMapList().GetPinMap(nameLo);
    MULTISITE_LOOP (ViMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site), pinMapLo.GetPin(site), VI_MODE_DIFFERENTIAL, measureMode, samples, period, line, resetFifo));
    return status;
}
#endif

// ========================================================================= 
// Measure Wait for Fifo Acquire
STISTATUS StiVi::WaitForMeasure(UINT slot, double timeout)
{	//slot/chan version
    return ViWaitForMeasure (slot, timeout);
}
STISTATUS StiVi::WaitForFifoCount(UINT slot, int unreadCount, double timeout)
{	//slot/chan version
    return ViWaitForFifoCount (slot, unreadCount, timeout);
}
// ========================================================================= 
// MeasureSetup Acquire
#ifdef PINMAP_IAPI
STISTATUS StiVi::MeasureIntoFifo(const char* name)
{	//pinmap all sites version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (MeasureIntoFifo (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ReadMeasured getting data type from setup.

STISTATUS StiVi::ReadMeasured(UINT slot, double* results, int samples)
{	//slot/chan version
    return ViReadMeasured (slot, results, samples);
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::ReadMeasured(const char* name, double *results, int samples)
{	//pinmap single-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViReadMeasured (pinMap.GetAddress(site), results, samples));
    return status;
}
STISTATUS StiVi::ReadMeasured(const char* name, MultiSiteArray<double>& results, int samples)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (ViReadMeasured (pinMap.GetAddress(site), results.GetValueArray(site), results.GetSize()));
    return status;
}
#endif

// ========================================================================= 
// ReadMeasuredAverage geting data type from setup.

double StiVi::ReadMeasuredAverage(UINT slot, int samples)
{	//slot/chan version
    return ViReadMeasuredAverage (slot, samples);
}
#ifdef PINMAP_IAPI
double StiVi::ReadMeasuredAverage(const char* name, int samples)
{	//pinmap single-site version
 	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return ReadMeasuredAverage (pinMap.GetAddress(), samples);
}
STISTATUS StiVi::ReadMeasuredAverage(const char* name, MultiSiteDouble& results, int samples)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = ViReadMeasuredAverage (pinMap.GetAddress(site), samples));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage Array
STISTATUS StiVi::MeasureVoltage(UINT slot, UINT pin, double* result, int samples, double period)
{	//slot/chan version
    STISTATUS status = ViMeasureVoltage (slot, pin, result, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::MeasureVoltage(const char* name, double * results, int samples, double period)
{	//pinmap single-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results, samples, period));
    return status;
}
STISTATUS StiVi::MeasureVoltage(const char* name, MultiSiteArray<double>& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (ViMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), results.GetSize(), period));
    return status;
}

#endif

// ========================================================================= 
// MeasureVoltage single point
double StiVi::MeasureVoltage(UINT slot, UINT pin)
{	//slot/chan version
    double value;
    ViMeasureVoltage (slot, pin, &value, 1, SAMPLE_PERIOD_MINIMUM);
    return value;
}
#ifdef PINMAP_IAPI
double StiVi::MeasureVoltage(const char* name)
{	//pinmap single-site version
 	double result;
 	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    MeasureVoltage (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1), &result, 1, SAMPLE_PERIOD_MINIMUM);
    return result;
}
STISTATUS StiVi::MeasureVoltage(const char* name, MultiSiteDouble& results)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Voltage
double StiVi::MeasureAverageVoltage(UINT slot, UINT pin, int samples, double period)
{	//slot/chan version
    double value = ViMeasureAverageVoltage (slot, pin, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiVi::MeasureAverageVoltage(const char* name, int samples, double period)
{	//pinmap single-site version
	double result;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    result = MeasureAverageVoltage (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1), samples, period);
    return result;
}
STISTATUS StiVi::MeasureAverageVoltage(const char* name, MultiSiteDouble& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = ViMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureCurrent Array
STISTATUS StiVi::MeasureCurrent(UINT slot, UINT pin, double* result, int samples, double period)
{	//slot/chan version
    STISTATUS status = ViMeasureCurrent (slot, pin, result, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::MeasureCurrent(const char* name, double * results, int samples, double period)
{	//pinmap single-site version
    STISTATUS       status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    ViMeasureCurrent (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1), results, samples, period);
    return status;
}
STISTATUS StiVi::MeasureCurrent(const char* name, MultiSiteArray<double>& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (ViMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), results.GetSize(), period));
    return status;
}
#endif
// ========================================================================= 
// MeasureCurrent Single Point
double StiVi::MeasureCurrent(UINT slot, UINT pin)
{	//slot/chan version
    double value;
    ViMeasureCurrent (slot, pin, &value, 1, SAMPLE_PERIOD_MINIMUM);
    return value;
}
#ifdef PINMAP_IAPI
double StiVi::MeasureCurrent(const char* name)
{	//pinmap single-site version
  
    double result;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    result = MeasureCurrent (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1));
    return result;
}
STISTATUS StiVi::MeasureCurrent(const char* name,MultiSiteDouble& results)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif
// ========================================================================= 
// Measure Average Current
double StiVi::MeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{	//slot/chan version
    double value = ViMeasureAverageCurrent (slot, pin, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiVi::MeasureAverageCurrent(const char* name, int samples, double period)
{	//pinmap single-site version
    double result;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    result = MeasureAverageCurrent (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1), samples, period);
    return result;
}
STISTATUS StiVi::MeasureAverageCurrent(const char* name, MultiSiteDouble& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = ViMeasureAverageCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Array
STISTATUS StiVi::MeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* result, int samples, double period)
{	//slot/chan version
	STISTATUS status = ViMeasureDifferential (slot, pinHi, pinLo, result, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::MeasureDifferential(const char* nameHi, const char* nameLo, double * results, int samples, double period)
{	//pinmap single-site version
    STISTATUS       status = STISTATUS_OK;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap(nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap(nameLo);
    if (pinMapHi.GetAddress() == pinMapLo.GetAddress())
        ViMeasureDifferential (pinMapHi.GetAddress(SITE1), pinMapHi.GetPin(SITE1), pinMapLo.GetPin(SITE1), results, samples, period);
    return status;
}
STISTATUS StiVi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteArray<double>& results, int samples, double period)
{	//pinmap Multi-site version
    int i;
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    StiPinMapList& pinMapList = GetPinMapList();
    const StiPinMap& pinMapHi = pinMapList.GetPinMap(nameHi);
    const StiPinMap& pinMapLo = pinMapList.GetPinMap(nameLo);
	int numberOfSites = pinMapList.GetNumberOfSites(); 
    for (i = 0; i < numberOfSites; i++)
	{
      	SITES site = (SITES)i;
		if (pinMapHi.GetAddress(site) == pinMapLo.GetAddress(site))
	    	if (pinMapList.DoSite(site))                   
			    ViMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValueArray(site), samples, period);
	}
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Single Point
double StiVi::MeasureDifferential(UINT slotHi, UINT pinHi, UINT pinLo)
{	//slot/chan version
    double result;
    ViMeasureDifferential (slotHi, pinHi, pinLo, &result, 1, SAMPLE_PERIOD_MINIMUM);
    return result;
}
#ifdef PINMAP_IAPI
double StiVi::MeasureDifferential(const char* nameHi, const char* nameLo)
{	//pinmap single-site version
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap(nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap(nameLo);
    STISTATUS status = STISTATUS_OK;
    double result;
    if (pinMapHi.GetAddress() == pinMapLo.GetAddress())
    	ViMeasureDifferential (pinMapHi.GetAddress(SITE1), pinMapHi.GetPin(SITE1), pinMapLo.GetPin(SITE1),&result, 1, SAMPLE_PERIOD_MINIMUM);
    return result;
}
STISTATUS StiVi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteDouble& results)
{	//pinmap Multi-site version
    int i;
	STISTATUS status = STISTATUS_OK;
    StiPinMapList& pinMapList = GetPinMapList();
    const StiPinMap& pinMapHi = pinMapList.GetPinMap(nameHi);
    const StiPinMap& pinMapLo = pinMapList.GetPinMap(nameLo);
    int numberOfSites = pinMapList.GetNumberOfSites(); 
    for (i = 0; i < numberOfSites; i++)
	{
		SITES site = (SITES)i;
        if (pinMapHi.GetAddress(site) == pinMapLo.GetAddress(site))
	    	if (pinMapList.DoSite(site))                   
    			ViMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValuePtr(site), 1, SAMPLE_PERIOD_MINIMUM);
	}
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Single Point
double StiVi::MeasureAverageDifferential(UINT slotHi, UINT pinHi, UINT pinLo, int samples, double period)
{	//slot/chan version
    return ViMeasureAverageDifferential (slotHi, pinHi, pinLo, samples, period);
}
#ifdef PINMAP_IAPI
double StiVi::MeasureAverageDifferential(const char* nameHi, const char* nameLo, int samples, double period)
{	//pinmap single-site version
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap(nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap(nameLo);
   if (pinMapHi.GetAddress() == pinMapLo.GetAddress())
    	return ViMeasureAverageDifferential (pinMapHi.GetAddress(SITE1), pinMapHi.GetPin(SITE1), pinMapLo.GetPin(SITE1), samples, period);
    return 0.0;
}
STISTATUS StiVi::MeasureAverageDifferential(const char* nameHi, const char* nameLo, MultiSiteDouble& results, int samples, double period)
{	//pinmap Multi-site version
    int i;
	STISTATUS       status = STISTATUS_OK;
    StiPinMapList& pinMapList = GetPinMapList();
    const StiPinMap& pinMapHi = pinMapList.GetPinMap(nameHi);
    const StiPinMap& pinMapLo = pinMapList.GetPinMap(nameLo);
    int numberOfSites = pinMapList.GetNumberOfSites(); 
    for (i = 0; i < numberOfSites; i++)
	{
		SITES site = (SITES)i;
        if (pinMapHi.GetAddress(site) == pinMapLo.GetAddress(site))
	    	if (pinMapList.DoSite(site))                   
    			results.SetValue(site, ViMeasureAverageDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), samples, period));
	}
    return status;
}
#endif

// ========================================================================= 
// SetRelays
STISTATUS StiVi::SetRelays(UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set)
{	//slot/chan version
    STISTATUS status = ViSetRelays (slot, pin, command, set);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::SetRelays (const char* name, VI_RELAY_COMMAND command, VI_RELAY_SET set)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetRelays (pinMap.GetAddress(site), pinMap.GetPin(site), command, set));
    return status;
}
#endif

// ========================================================================= 
// Connect Ground sense for diagnostics.
STISTATUS StiVi::ConnectLocalGroundSense (UINT slot, VI_RELAY_COMMAND command)
{
    return ViConnectLocalGroundSense(slot, command);
}

#ifdef PINMAP_IAPI
STISTATUS StiVi::ConnectLocalGroundSense (const char* name, VI_RELAY_COMMAND command)
{
	STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (ViConnectLocalGroundSense (pinMap.GetAddress(site), command));
    return status;
}
#endif

// ========================================================================= 
// GateOn


STISTATUS StiVi::GateOn(UINT slot)
{	//slot version
    int i;
    int pins = OVI_PINS;
    if (ViIsVi16(slot))
        pins = VI16_PINS;
    for (i = 1 ; i <= pins ; i++)
		ViGateOn(slot, i, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiVi::GateOn(UINT slot, UINT pin)
{	//slot/chan version
    STISTATUS status = ViGateOn(slot, pin, FALSE);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::GateOn(const char* name)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViGateOn (pinMap.GetAddress(site), pinMap.GetPin(site), FALSE));
    return status;
}
#endif

// ========================================================================= 
// GateOff
STISTATUS StiVi::GateOff()
{	//ALL OVIs version
    ViGateAllChannelsOff();
    return STISTATUS_OK;
}

STISTATUS StiVi::GateOff(UINT slot)
{	//slot version
    int i;
    int pins = OVI_PINS;
    if (ViIsVi16(slot))
        pins = VI16_PINS;
    for (i = 1 ; i <= pins ; i++)
        ViGateOff(slot, i, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiVi::GateOff(UINT slot, UINT pin)
{	//slot/chan version
    STISTATUS status = ViGateOff(slot, pin, FALSE);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::GateOff(const char* name)
{
    STISTATUS  status = STISTATUS_OK;
    MULTISITE_LOOP (ViGateOff (pinMap.GetAddress(site), pinMap.GetPin(site), FALSE));
    return status;
}
#endif

// ========================================================================= 
// IsGated

#ifdef PINMAP_IAPI
BOOL StiVi::IsGatedOff(const char* name)  
{
    BOOL result;
	STISTATUS       status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);

	result = ViIsGatedOff (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1));
    return result;
}

STISTATUS StiVi::IsGatedOff(const char* name,MultiSiteBool *msResults)  // MultSiteBool
{
    BOOL result;
	STISTATUS       status = STISTATUS_OK;

    MULTISITE_LOOP ({result = ViIsGatedOff (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
    return status;
}
#endif

#ifdef PINMAP_IAPI
BOOL StiVi::IsGatedOn(const char* name)  
{
    BOOL result;
	STISTATUS       status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);

	result = ViIsGatedOn (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1));
					
    return result;
}
STISTATUS StiVi::IsGatedOn(const char* name,MultiSiteBool *msResults)  // MultSiteBool
{
    BOOL result;
	STISTATUS       status = STISTATUS_OK;

    MULTISITE_LOOP ({result = ViIsGatedOn (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
    return status;
}
#endif

// ========================================================================= 
// Connect
STISTATUS StiVi::Connect(UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate, double hotSwitchRelayDelay)
{	//slot/chan version
    return ViConnect(slot, pin, mode, gate, hotSwitchRelayDelay);
}
STISTATUS StiVi::Connect(UINT* slot, UINT* pin, UINT pinCount, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate)
{	//slot/chan version
    return ViConnectP(slot, pin, pinCount, mode, gate);
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::Connect (const char* name, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate, double hotSwitchRelayDelay)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (Connect (pinMap.GetAddress(site), pinMap.GetPin(site), mode, gate, hotSwitchRelayDelay));
    return status;
}
#endif

// ========================================================================= 
// Disconnect
STISTATUS StiVi::Disconnect(UINT slot, UINT pin)
{	//slot/chan version
    return ViDisconnect(slot, pin);
}
STISTATUS StiVi::Disconnect(UINT* slot, UINT* pin, UINT pinCount)
{	//slot/chan version
    return ViDisconnectP(slot, pin, pinCount);
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::Disconnect (const char* name)
{	
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (Disconnect (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// ConnectAnalog
STISTATUS StiVi::ConnectAnalog(UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate)
{	//slot/chan version
    return ViConnectAnalog(slot, pin, mode, gate);
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::ConnectAnalog (const char* name, VI_CONNECTION_MODE mode, VI_SWITCH_MODE gate)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ConnectAnalog (pinMap.GetAddress(site), pinMap.GetPin(site), mode, gate));
    return status;
}
#endif

// ========================================================================= 
// ConnectAnalogBus
STISTATUS StiVi::ConnectAnalogBus(UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set)
{	//slot/chan version
    STISTATUS status = ViConnectAnalogBus (slot, pin, command, set);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::ConnectAnalogBus (const char* name, VI_RELAY_COMMAND command, VI_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (ConnectAnalogBus (pinMap.GetAddress(site), pinMap.GetPin(site), command, set));
    return status;
}
#endif

// ========================================================================= 
// SetCBits

STISTATUS StiVi::SetCBits(UINT slot, UINT pin, VI_RELAY_COMMAND command)
{	//slot/chan version
    STISTATUS status = OviSetCBits (slot, pin, command);
    return status;
}
#ifdef PINMAP_IAPI

STISTATUS StiVi::SetCBits (const char* name, VI_RELAY_COMMAND command)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (OviSetCBits (pinMap.GetAddress(site), pinMap.GetPin(site), command));
    return status;
}
#endif

// ========================================================================= 
// ClearClampAlarms
STISTATUS StiVi::ClearClampAlarms(UINT slot)
{	//slot version
    return ViClearClampAlarms (slot);
}

STISTATUS StiVi::ClearClampAlarms()
{	//All OVIs version
    return ViClearTesterClampAlarms ();
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::ClearClampAlarms(const char* name)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViClearClampAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClearTemperatureAlarms

STISTATUS StiVi::ClearTemperatureAlarms(UINT slot)
{	//slot version
    return ViClearTemperatureAlarms (slot);
}
STISTATUS StiVi::ClearTemperatureAlarms()
{	//All OVIs version
    return ViClearTesterTemperatureAlarms ();
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::ClearTemperatureAlarms(const char* name)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (ViClearTemperatureAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClampAlarms
VI_ALARM_STATE StiVi::ClampAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return ViClampAlarms (slot, pin);
}
BOOL StiVi::ClampAlarms()
{	//All OVIs version
    return ViAnyTesterClampAlarms ();
}
#ifdef PINMAP_IAPI
VI_ALARM_STATE StiVi::ClampAlarms (const char* name)
{
    // Not MultiSite ready
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViClampAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// TemperatureAlarms

BOOL StiVi::TemperatureAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return ViTemperatureAlarms (slot, pin);
}
BOOL StiVi::TemperatureAlarms()
{	//All OVIs version
    return ViAnyTesterTemperatureAlarms ();
}
#ifdef PINMAP_IAPI
BOOL StiVi::TemperatureAlarms (const char* name)
{
   // Not MultiSite ready
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViTemperatureAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

STISTATUS StiVi::SetVi16BExtended(UINT slot, BOOL extended)
{	//slot version
    return ViSetVi16BExtended (slot, extended);
}

// ========================================================================= 
// ReadData
STISTATUS StiVi::ReadData(UINT slot, STEPREG* results, int samples, double period)
{	//slot version
    return ViReadData(slot, results, samples, period);
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::ReadData(const char* name, STEPREG* results, int samples, double period)
{	//slot version
   const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
   return ViReadData(pinMap.GetAddress(SITE1), results, samples, period);
}
#endif

STISTATUS StiVi::ClearFifo(UINT slot)
{
	return ViClearFifo(slot);
}

int StiVi::GetSetupSampleCount(UINT slot)
{	
    return ViGetSetupSampleCount(slot);
}

// ========================================================================= 
// BoardInit
STISTATUS StiVi::AllBoardInit()
{
    return ViAllBoardInit();
//    STISTATUS status = STISTATUS_ERROR;
////    BOOL record = ! IsSequenceRecording();
//    BOOL record = TRUE;
//    if (record)
//        StartSequenceRecording(NULL);
//    int i;
//    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
//        if (IsThis(i))
//        {
//            ViBoardInitLevel1(i);
//            status = STISTATUS_OK;
//        }
//    StiVi::WaituSec(500);
//    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
//        if (IsThis(i))
//            ViBoardInitLevel2(i);
//    StiVi::WaituSec(500);
//    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
//        if (IsThis(i))
//            ViBoardInitLevel3(i);
//    if (record)
//    {
//        StartSequence(EndSequenceRecording());
//        WaitForSequencer();
//    }
//    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
//        if (IsThis(i))
//            ViBoardInitLevel4(i);
//    return status;
}

STISTATUS StiVi::BoardInit (UINT slot)
{
    return ViBoardInit(slot);
}
#ifdef PINMAP_IAPI
STISTATUS StiVi::BoardInit (const char* name)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return ViBoardInit(pinMap.GetAddress(SITE1));
}
#endif


BOOL StiVi::SyncShadow (UINT slot)
{
    return ViSyncShadow (slot);
}


BOOL StiVi::IsRangeValid (UINT slot, VI_RANGES range)
{
    return ViIsRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiVi::IsRangeValid (const char* name, VI_RANGES range)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViIsRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiVi::IsIRangeValid (UINT slot, VI_RANGES range)
{
    return ViIsIRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiVi::IsIRangeValid (const char* name, VI_RANGES range)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViIsIRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiVi::IsVRangeValid (UINT slot, VI_RANGES range)
{
    return ViIsVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiVi::IsVRangeValid (const char* name, VI_RANGES range)
{
 	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViIsVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiVi::IsMVRangeValid (UINT slot, VI_RANGES range)
{
    return ViIsMVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiVi::IsMVRangeValid (const char* name, VI_RANGES range)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViIsMVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
UINT StiVi::ChannelCount (UINT slot)
{
    return ViChannelCount(slot);
}


BOOL StiVi::IsOvi (UINT slot)
{
    return ViIsOvi(slot);
}

#ifdef PINMAP_IAPI
BOOL StiVi::IsOvi (const char* name)
{ 
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViIsOvi(pinMap.GetAddress(SITE1));
}
#endif

BOOL StiVi::IsVi16 (UINT slot)
{
    return ViIsVi16(slot);
}
#ifdef PINMAP_IAPI
BOOL StiVi::IsVi16 (const char* name)
{
 	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViIsVi16(pinMap.GetAddress(SITE1));
}
#endif

BOOL StiVi::IsVi16B (UINT slot)
{
    return ViIsVi16B(slot);
}
#ifdef PINMAP_IAPI
BOOL StiVi::IsVi16B (const char* name)
{
 	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ViIsVi16B(pinMap.GetAddress(SITE1));
}
#endif

BOOL StiVi::IsThis (UINT slot)
{
    return IsOvi(slot) || IsVi16(slot);
}

STISTATUS StiVi::AssignUForceCalPoints( UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts )
{
	return ViAssignUForceCalPoints( slot, pin, range, pnts );
}

STISTATUS StiVi::AssignUMeasureCalPoints( UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts )
{
	return ViAssignUMeasureCalPoints( slot, pin, range, pnts );
}

STISTATUS StiVi::SetVCalMode( UINT slot, VI_CAL_MODE mode )
{
	return ViSetVCalMode( slot, mode );
}

STISTATUS StiVi::GetVCalMode( UINT slot, VI_CAL_MODE &mode ) const
{
	return ViGetVCalMode( slot, mode );
}

STISTATUS StiVi::SetVCalPnts( UINT slot, const DoubleArr &p )
{
	return ViSetVCalPnts( slot, p );
}

STISTATUS StiVi::GetVCalPnts( UINT slot, DoubleArr &p ) const
{
	return ViGetVCalPnts( slot, p );
}

STISTATUS StiVi::SetCMR (UINT slot, UINT pin, STEPREG value) 
{
    return ViSetCMR (slot, pin, value);
}

STISTATUS StiVi::SetForceGain     (UINT slot, UINT pin, VI_RANGES range, double gain)   
{
    return ViSetForceGain    (slot, pin, range, gain);
}

STISTATUS StiVi::SetForceOffset   (UINT slot, UINT pin, VI_RANGES range, double offset) 
{
    return ViSetForceOffset  (slot, pin, range, offset);
}

STISTATUS StiVi::SetMeasureGain   (UINT slot, UINT pin, VI_RANGES range, double gain)   
{
    return ViSetMeasureGain  (slot, pin, range, gain);
}

STISTATUS StiVi::SetMeasureOffset (UINT slot, UINT pin, VI_RANGES range, double offset) 
{
    return ViSetMeasureOffset(slot, pin, range, offset);
}

STISTATUS StiVi::SetDifferentialGain   (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double gain)   
{
    return ViSetDifferentialGain  (slot, pin1, pin2, range, gain);
}

STISTATUS StiVi::SetDifferentialOffset (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double offset) 
{
    return ViSetDifferentialOffset(slot, pin1, pin2, range, offset);
}

double    StiVi::RangeMaximum (VI_RANGES in) 
{
    return ::ViGetRangeValue(in);
}

int    StiVi::GetFIFOCount (UINT slot, UINT chan )  // SPR114552_DROTH
{
    return ::ViFIFOCount(slot, chan);
}

VI_RANGES StiVi::GetRange (UINT slot, UINT pin)
{	
    VI_RANGES range = VI_RANGE_0V;
	::ViGetRange(slot, pin, &range);
	return range;
}

double    StiVi::MVRangeMaximum (VI_RANGES in) 
{
    return ::ViGetMVRangeValue(in);
}

VI_RANGES StiVi::GetCurrentRange (UINT slot, double in) 
{
    return ::ViFindIRangeEnum(slot, in);
}
#ifdef PINMAP_IAPI
VI_RANGES StiVi::GetCurrentRange (const char* name, double in) 
{
  	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ::ViFindIRangeEnum(pinMap.GetAddress(SITE1), in);
}
#endif
VI_RANGES StiVi::GetVoltageRange (UINT slot, double in) 
{
    return ::ViFindVRangeEnum(slot, in);
}
#ifdef PINMAP_IAPI
VI_RANGES StiVi::GetVoltageRange (const char* name, double in) 
{
 	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return ::ViFindVRangeEnum(pinMap.GetAddress(SITE1), in);
}
#endif
VI_RANGES StiVi::GetMeasureVoltageRange (UINT slot, double in) 
{
    return ::ViFindMVRangeEnum(slot, in);
}

VI_RANGES StiVi::GetRangeFromString (const char* rangeString) 
{
    return StiViBoard::RangeFromString(rangeString);
}

int StiVi::GetChanFromPin(USHORT chan, TESTHEAD_SLOT_TYPE stype)
{   
    if(stype == TH_SLOT_OVI)
    {
		if (oviMapMaxChan)
	        if(chan > 0 && chan <= (*oviMapMaxChan) && oviChanMap)
				return  (int)oviChanMap[chan - 1].pin;
    }
    else if(stype == TH_SLOT_VI16)
        return StiIDriver::GetChanFromPin(chan);

    return -1;
}

int StiVi::GetSlotFromPin(USHORT chan, TESTHEAD_SLOT_TYPE stype)
{   
    if(stype == TH_SLOT_OVI)
    {
		if (oviMapMaxChan)
			if(chan > 0 && chan <= (*oviMapMaxChan) && oviChanMap)
	            return  (int)oviChanMap[chan - 1].slot;
    }
    else if(stype == TH_SLOT_VI16)
        return StiIDriver::GetSlotFromPin(chan);

    return -1;
}

void StiVi::SetupChannelMap(CHANNEL_MAP *cm, int * maxChan, TESTHEAD_SLOT_TYPE stype )
{
    if(stype == TH_SLOT_OVI)
    {
        int i;
        oviChanMap = cm;
        oviMapMaxChan = maxChan;
		if (localOviChanMap!=NULL)
		{
			(*oviMapMaxChan) = localOviMapMaxChan;
			for (i=0;i<localOviMapMaxChan;i++)
			{
				oviChanMap[i].pin=localOviChanMap[i].pin;
				oviChanMap[i].slot=localOviChanMap[i].slot;
			}
			localOviChanMap=NULL;
			localOviMapMaxChan=0;
		}
    }
    else if(stype == TH_SLOT_VI16)
        StiIDriver::SetupChannelMap(cm, maxChan);
}

void StiVi::StoreChannelMap (CHANNEL_MAP *cm, ULONG maxChan, TESTHEAD_SLOT_TYPE stype) 
{   
    if(stype == TH_SLOT_OVI)
    {
        UINT i;
	    if (oviMapMaxChan == NULL || oviChanMap==NULL)
		{
			localOviChanMap=cm;
			localOviMapMaxChan = maxChan;	
			return;	
		}
		(*oviMapMaxChan) = maxChan;
		for (i=0;i<maxChan;i++)
		{
			oviChanMap[i].pin=cm[i].pin;
			oviChanMap[i].slot=cm[i].slot;
			if (GetBoardType(oviChanMap[i].slot)==stype)
				SetPinNumber (oviChanMap[i].slot, oviChanMap[i].pin - 1, i + 1);
		}
	}
	else  if(stype == TH_SLOT_VI16)
       StiIDriver::StoreChannelMap(cm, maxChan, stype);
}
