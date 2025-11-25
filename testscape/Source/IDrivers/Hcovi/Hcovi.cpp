/*
 * Copyright (c) 2000-2002 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Hcovi api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (const char *).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "Hcovi.h"
#include "HcoviIDriver.h"



// ========================================================================= 
// SetVoltage
STISTATUS StiHcovi::SetVoltage (UINT slot, UINT pin, double forceVoltage,
                                double iClampHi, double iClampLo, 
                                HCOVI_RANGES iMeasureRange, HCOVI_RANGES vrange)
{	//slot/chan version
	STISTATUS status = HcoviSetVoltage(slot, pin, forceVoltage, iClampHi, iClampLo, iMeasureRange, vrange);
	return status;
}

#ifdef PINMAP_IAPI
STISTATUS StiHcovi::SetVoltage (const char* name, double forceVoltage,
                                double iClampHi, double iClampLo, 
                                HCOVI_RANGES iMeasureRange, HCOVI_RANGES vrange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage, iClampHi, iClampLo, iMeasureRange, vrange));
	return status;
}
STISTATUS StiHcovi::SetVoltage (const char* name,MultiSiteDouble forceVoltage,
                                double iClampHi, double iClampLo, 
                                HCOVI_RANGES iMeasureRange, HCOVI_RANGES vrange)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage[site], iClampHi, iClampLo, iMeasureRange, vrange));
	return status;
}
#endif

// ========================================================================= 
// SetCurrent
STISTATUS StiHcovi::SetCurrent (UINT slot, UINT pin, double forceCurrent,
                                double vClampHi, double vClampLo, HCOVI_RANGES iRange)
{	//slot/chan version
	STISTATUS status = HcoviSetCurrent(slot, pin, forceCurrent, vClampHi, vClampLo, iRange);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::SetCurrent (const char* name, double forceCurrent,
                                double vClampHi, double vClampLo, HCOVI_RANGES iRange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent, vClampHi, vClampLo, iRange));
	return status;
}
STISTATUS StiHcovi::SetCurrent (const char* name, MultiSiteDouble forceCurrent,
                                double vClampHi, double vClampLo, HCOVI_RANGES iRange)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent[site], vClampHi, vClampLo, iRange));
	return status;
}
#endif

// ========================================================================= 
// SetCurrentRange
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::SetCurrentRange (const char* name, HCOVI_RANGES iRange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetCurrentRange(pinMap.GetAddress(site), pinMap.GetPin(site), iRange));
	return status;
}

#endif

// ========================================================================= 
// SetCompesation
STISTATUS StiHcovi::SetCompensation (UINT slot, UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest)
{	//slot/chan version
	STISTATUS status = HcoviSetCompensation(slot, pin, gain1, gain2, time, dcTest);
	return status;
}
STISTATUS StiHcovi::SetCompensation (UINT slot, UINT pin, double gain, double time)
{	//slot/chan version
	STISTATUS status = HcoviSetCompensationUser (slot, pin, gain, time);
	return status;
}
STISTATUS StiHcovi::SetCompensation (UINT slot, UINT pin, double capacitance, double iRange, double gain, double time)
{	//slot/chan version
	STISTATUS status = HcoviSetCompensationByCap (slot, pin, capacitance, iRange, gain, time);
	return status;
}
STISTATUS StiHcovi::SetCompensation (UINT slot, UINT pin, double capacitance)
{	//slot/chan version
	STISTATUS status = HcoviSetCompensationByCapOnly (slot, pin, capacitance);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::SetCompensation (const char* name, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetCompensation(pinMap.GetAddress(site), pinMap.GetPin(site), gain1, gain2, time, HCOVI_COMP_DCTEST_OFF));
	return status;
}
#endif
void StiHcovi::GetCompensationUser (UINT slot, UINT pin, double& gain, double& time)
{
	HcoviGetCompensationUser (slot, pin, gain, time);

}
// ========================================================================= 
// SetMeasure
STISTATUS StiHcovi::SetMeasure (UINT   slot, UINT   pin, HCOVI_CHANNEL_MODE measureMode, HCOVI_RANGES measureRange, BOOL adjustCurrentClamps)
{	//slot/chan version
	STISTATUS status = HcoviSetMeasure (slot, pin, measureMode, measureRange, adjustCurrentClamps);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::SetMeasure (const char* name, HCOVI_CHANNEL_MODE measureMode, HCOVI_RANGES measureRange, BOOL adjustCurrentClamps)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetMeasure (pinMap.GetAddress(site), pinMap.GetPin(site), measureMode, measureRange, adjustCurrentClamps));
	return status;
}
#endif

// ========================================================================= 
// MeasureSetup
STISTATUS StiHcovi::MeasureSetup(UINT slot, UINT pin, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return HcoviMeasureSetup (slot, pin, 0, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::MeasureSetup(const char* name, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site), 0, measureMode, samples, period, line, resetFifo));
	return status;
}
#endif
STISTATUS StiHcovi::MeasureSetup(UINT slot, UINT pinHi, UINT pinLo, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return HcoviMeasureSetup (slot, pinHi, pinLo, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::MeasureSetup(const char* name1, const char* name2, HCOVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP_2PIN (HcoviMeasureSetup (pinMap1.GetAddress(site), pinMap1.GetPin(site), pinMap2.GetPin(site), measureMode, samples, period, line, resetFifo));
	return status;
}
#endif

// ========================================================================= 
// Measure Wailt for Fifo Acquire
STISTATUS StiHcovi::WaitForMeasure(UINT slot, double timeout)
{	//slot/chan version
    return HcoviWaitForMeasure (slot, timeout);
}
STISTATUS StiHcovi::WaitForFifoCount(UINT slot, int unreadCount, double timeout)
{	//slot/chan version
    return HcoviWaitForFifoCount (slot, unreadCount, timeout);
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::MeasureIntoFifo(const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureIntoFifo (pinMap.GetAddress(site)));
	return status;
}
#endif

// ========================================================================= 
// ReadMeasured geting data type from setup.

STISTATUS StiHcovi::ReadMeasured(UINT slot, double* results, int samples)
{	//slot/chan version
    return HcoviReadMeasured (slot, results, samples);
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::ReadMeasured(const char* name, double *results, int samples)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviReadMeasured (pinMap.GetAddress(site), results, samples));
	return status;
}
STISTATUS StiHcovi::ReadMeasured(const char* name, MultiSiteArray<double>& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviReadMeasured (pinMap.GetAddress(site), results.GetValueArray(site), results.GetSize()));
	return status;
}
#endif

// ========================================================================= 
// ReadMeasuredAverage getting data type from setup.

double StiHcovi::ReadMeasuredAverage(UINT slot, int samples)
{	//slot/chan version
    return HcoviReadMeasuredAverage (slot, samples);
}
#ifdef PINMAP_IAPI
double StiHcovi::ReadMeasuredAverage(const char* name, int samples)
{	//pinmap single-site version
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return ReadMeasuredAverage (pinMap.GetAddress(), samples);
}
STISTATUS StiHcovi::ReadMeasuredAverage(const char* name, MultiSiteDouble& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HcoviReadMeasuredAverage (pinMap.GetAddress(site), samples));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage Array
STISTATUS StiHcovi::MeasureVoltage(UINT slot, UINT pin, double* result, HCOVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    STISTATUS status = HcoviMeasureVoltage (slot, pin, result, measureRange, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::MeasureVoltage(const char* name, double * results, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results, measureRange, samples, period));
    return status;
}
STISTATUS StiHcovi::MeasureVoltage(const char* name, MultiSiteArray<double>& results, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (HcoviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), measureRange, results.GetSize(), period));
    return status;
}
#endif

#ifdef PINMAP_IAPI
double StiHcovi::MeasureVoltage(const char* name, HCOVI_RANGES measureRange)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (HcoviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiHcovi::MeasureVoltage(const char* name, MultiSiteDouble results, HCOVI_RANGES measureRange)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Voltage
double StiHcovi::MeasureAverageVoltage(UINT slot, UINT pin, HCOVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    double value = HcoviMeasureAverageVoltage (slot, pin, measureRange, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiHcovi::MeasureAverageVoltage(const char* name, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = HcoviMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return result;
}
STISTATUS StiHcovi::MeasureAverageVoltage(const char* name, MultiSiteDouble results, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HcoviMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureCurrent Array
STISTATUS StiHcovi::MeasureCurrent(UINT slot, UINT pin, double* result, int samples, double period)
{	//slot/chan version
    STISTATUS status = HcoviMeasureCurrent (slot, pin, result, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::MeasureCurrent(const char* name, double * results, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results, samples, period));
    return status;
}
STISTATUS StiHcovi::MeasureCurrent(const char* name, MultiSiteArray<double>& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (HcoviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), results.GetSize(), period));
    return status;
}
#endif
#ifdef PINMAP_IAPI
double StiHcovi::MeasureCurrent(const char* name)
{	//pinmap single-site version
  
    double result;
    MULTISITE_LOOP (HcoviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), &result, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiHcovi::MeasureCurrent(const char* name, MultiSiteDouble results)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif
// ========================================================================= 
// Measure Average Current
double StiHcovi::MeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{	//slot/chan version
    double value = HcoviMeasureAverageCurrent (slot, pin, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiHcovi::MeasureAverageCurrent(const char* name, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = HcoviMeasureAverageCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return result;
}
STISTATUS StiHcovi::MeasureAverageCurrent(const char* name, MultiSiteDouble results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HcoviMeasureAverageCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureCurrent Array
STISTATUS StiHcovi::MeasureParallelCurrent(UINT slot, UINT pin, double* result, int samples, double period)
{	//slot/chan version
    STISTATUS status = HcoviMeasureParallelCurrent (slot, pin, result, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::MeasureParallelCurrent(const char* name, double * results, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureParallelCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results, samples, period));
    return status;
}
STISTATUS StiHcovi::MeasureParallelCurrent(const char* name, MultiSiteArray<double>& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (HcoviMeasureParallelCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), results.GetSize(), period));
    return status;
}
#endif
#ifdef PINMAP_IAPI
double StiHcovi::MeasureParallelCurrent(const char* name)
{	//pinmap single-site version
  
    double result;
    MULTISITE_LOOP (HcoviMeasureParallelCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), &result, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiHcovi::MeasureParallelCurrent(const char* name, MultiSiteDouble results)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviMeasureParallelCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif
// ========================================================================= 
// Measure Average Current
double StiHcovi::MeasureAverageParallelCurrent(UINT slot, UINT pin, int samples, double period)
{	//slot/chan version
    double value = HcoviMeasureAverageParallelCurrent (slot, pin, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiHcovi::MeasureAverageParallelCurrent(const char* name, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = HcoviMeasureAverageParallelCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return result;
}
STISTATUS StiHcovi::MeasureAverageParallelCurrent(const char* name, MultiSiteDouble results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HcoviMeasureAverageParallelCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Array
STISTATUS StiHcovi::MeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* result, HCOVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    HcoviMeasureDifferential (slot, pinHi, pinLo, result, measureRange, samples, period);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::MeasureDifferential(const char* nameHi, const char* nameLo, double * results, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    HcoviMeasureDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), results, measureRange, samples, period);
    return status;
}
STISTATUS StiHcovi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteArray<double>& results, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap Multi-site version
    STISTATUS status = STISTATUS_OK;
    StiPinMapList& pinMapList = GetPinMapList();
    const StiPinMap& pinMapHi = pinMapList.GetPinMap (nameHi);
    const StiPinMap& pinMapLo = pinMapList.GetPinMap (nameLo);
    results.SetSize(samples);
	int numberOfSites = pinMapList.GetNumberOfSites(); 
    for (int i = 0; i < numberOfSites; i++)
	{
		SITES site = (SITES)i;
	    if (pinMapList.DoSite(site))                   
		    HcoviMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValueArray(site), measureRange, samples, period);
	}
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Single Point
double StiHcovi::MeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, HCOVI_RANGES measureRange)
{	//slot/chan version
    double result;
    HcoviMeasureDifferential (slot, pinHi, pinLo, &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
    return result;
}
#ifdef PINMAP_IAPI
double StiHcovi::MeasureDifferential(const char* nameHi, const char* nameLo, HCOVI_RANGES measureRange)
{	//pinmap single-site version
    double result;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
   	HcoviMeasureDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
	return result;
}
STISTATUS StiHcovi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteDouble results, HCOVI_RANGES measureRange)
{	//pinmap Multi-site version
    STISTATUS status = STISTATUS_OK;
    StiPinMapList& pinMapList = GetPinMapList();
    const StiPinMap& pinMapHi = pinMapList.GetPinMap (nameHi);
    const StiPinMap& pinMapLo = pinMapList.GetPinMap (nameLo);
    int numberOfSites = pinMapList.GetNumberOfSites(); 
    for (int i = 0; i < numberOfSites; i++)
	{
		SITES site = (SITES)i;
	    if (pinMapList.DoSite(site))                   
    		HcoviMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValuePtr(site), measureRange, 1, SAMPLE_PERIOD_MINIMUM);
	}
    return status;
}
#endif

// ========================================================================= 
// Measure Average Differental Voltage
double StiHcovi::MeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HCOVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    double value = HcoviMeasureAverageDifferential (slot, pinHi, pinLo, measureRange, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiHcovi::MeasureAverageDifferential(const char* nameHi, const char* nameLo, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    double result;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    result = HcoviMeasureAverageDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), measureRange, samples, period);
    return result;
}
STISTATUS StiHcovi::MeasureAverageDifferential(const char* name, const char* nameLo, MultiSiteDouble results, HCOVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HcoviMeasureAverageDifferential (pinMap.GetAddress(site), pinMap.GetPin(site), pinMapLo.GetPin(site), measureRange, samples, period));
    return status;
}
#endif

// ========================================================================= 
// ClearClampAlarms
STISTATUS StiHcovi::ClearClampAlarms(UINT slot)
{	//slot version
    return HcoviClearClampAlarms (slot);
}

#ifdef PINMAP_IAPI
STISTATUS StiHcovi::ClearClampAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviClearClampAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClampAlarms
HCOVI_CLAMP_ALARM_STATE StiHcovi::ClampAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return HcoviClampAlarms (slot, pin);
}
BOOL StiHcovi::ClampAlarms(UINT slot)
{	//slot version
    return HcoviAnyClampAlarms (slot);
}
#ifdef PINMAP_IAPI
HCOVI_CLAMP_ALARM_STATE StiHcovi::ClampAlarms (const char* name)
{
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return HcoviClampAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// ClearTemperatureAlarms
STISTATUS StiHcovi::ClearTemperatureAlarms(UINT slot)
{	//slot version
    return HcoviClearTemperatureAlarms (slot);
}

#ifdef PINMAP_IAPI
STISTATUS StiHcovi::ClearTemperatureAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviClearTemperatureAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClampAlarms
BOOL StiHcovi::TemperatureAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return HcoviTemperatureAlarms (slot, pin);
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::TemperatureAlarms (const char* name)
{
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return HcoviTemperatureAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// GateOn


STISTATUS StiHcovi::GateOn(UINT slot)
{	//slot version
    for (int i = 1 ; i <= HCOVI_PINS ; i++)
        HcoviGateOn(slot, i, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiHcovi::GateOn(UINT slot, UINT pin)
{	//slot/chan version
    HcoviGateOn(slot, pin, FALSE);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::GateOn(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviGateOn (pinMap.GetAddress(site), pinMap.GetPin(site), FALSE));
    return status;
}
#endif

// ========================================================================= 
// GateOff
STISTATUS StiHcovi::GateOff()
{	//ALL OVIs version
    HcoviGateAllChannelsOff();
    return STISTATUS_OK;
}

STISTATUS StiHcovi::GateOff(UINT slot)
{	//slot version
    for (int i = 1 ; i <= HCOVI_PINS ; i++)
        HcoviGateOff(slot, i, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiHcovi::GateOff(UINT slot, UINT pin)
{	//slot/chan version
    HcoviGateOff(slot, pin, FALSE);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::GateOff(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviGateOff (pinMap.GetAddress(site), pinMap.GetPin(site), FALSE));
    return status;
}
#endif

// ========================================================================= 
// IsGated

BOOL StiHcovi::IsGatedOff(UINT slot, UINT pin)
{	//slot/chan version
    return HcoviIsGatedOff(slot, pin);
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::IsGatedOff(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOff (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
 
}

STISTATUS StiHcovi::IsGatedOff(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = HcoviIsGatedOff (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

BOOL StiHcovi::IsGatedOn(UINT slot, UINT pin)
{	//slot/chan version
    return HcoviIsGatedOn(slot, pin);
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::IsGatedOn(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOn (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
}

STISTATUS StiHcovi::IsGatedOn(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = HcoviIsGatedOn (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

// ========================================================================= 
// Connect
STISTATUS StiHcovi::Connect(UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate)
{	//slot/chan version
    return HcoviConnect(slot, pin, mode, gate);
}
STISTATUS StiHcovi::Connect(UINT* slot, UINT* pin, UINT pinCount, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate)
{	//slot/chan version
    return HcoviConnectP(slot, pin, pinCount, mode, gate);
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::Connect (const char* name, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Connect (pinMap.GetAddress(site), pinMap.GetPin(site), mode, gate));
    return status;
}
#endif

// ========================================================================= 
// ConnectAnalog
STISTATUS StiHcovi::ConnectAnalog(UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate)
{	//slot/chan version
    return HcoviConnectAnalog(slot, pin, mode, gate);
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::ConnectAnalog (const char* name, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE gate)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (ConnectAnalog (pinMap.GetAddress(site), pinMap.GetPin(site), mode, gate));
    return status;
}
#endif

// ========================================================================= 
// Disconnect
STISTATUS StiHcovi::Disconnect(UINT slot, UINT pin)
{	//slot/chan version
    return HcoviDisconnect(slot, pin);
}
STISTATUS StiHcovi::Disconnect(UINT* slot, UINT* pin, UINT pinCount)
{	//slot/chan version
    return HcoviDisconnectP(slot, pin, pinCount);
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::Disconnect (const char* name)
{	
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Disconnect (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif


// ========================================================================= 
// SetRelays
STISTATUS StiHcovi::SetRelays(UINT slot, UINT pin, HCOVI_RELAY_COMMAND command, HCOVI_RELAY_SET set)
{	//slot/chan version
    return HcoviSetRelays (slot, pin, command, set);
}

#ifdef PINMAP_IAPI
STISTATUS StiHcovi::SetRelays(const char* name, HCOVI_RELAY_COMMAND command, HCOVI_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetRelays (pinMap.GetAddress(site), pinMap.GetPin(site), command, set));
    return status;
}
#endif

// ========================================================================= 
// SetCBits

STISTATUS StiHcovi::SetCBits(UINT slot, UINT pin, HCOVI_RELAY_COMMAND command)
{	//slot/chan version
    STISTATUS status = HcoviSetCBits (slot, pin, command);
    return status;
}
#ifdef PINMAP_IAPI

STISTATUS StiHcovi::SetCBits (const char* name, HCOVI_RELAY_COMMAND command)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (HcoviSetCBits (pinMap.GetAddress(site), pinMap.GetPin(site), command));
    return status;
}
#endif

// ========================================================================= 
// SetParallel
STISTATUS StiHcovi::SetParallel(UINT slot, UINT masterPin, UINT* slavePins, UINT pinCount, BOOL parallel)
{	//slot/chan version
    return HcoviSetIParallel (slot, masterPin, slavePins, pinCount, parallel);
}


BOOL StiHcovi::PossibleSlave (UINT slot, UINT masterPin, UINT slavePin)
{
    return HcoviPossibleSlave (slot, masterPin, slavePin);
}

BOOL StiHcovi::PossibleMaster (UINT slot, UINT masterPin)
{
    return HcoviPossibleMaster (slot, masterPin);
}

UINT StiHcovi::ParallelChannels (UINT slot, UINT masterPin)
{
    return HcoviParallelChannels (slot, masterPin);
}

STISTATUS StiHcovi::ParallelReset(UINT slot, UINT masterPin)
{
    return HcoviParallelResetByMasterPin (slot, masterPin);
}
void StiHcovi::ParallelReset ()
{
    HcoviTesterParallelReset ();
}

//#ifdef PINMAP_IAPI
//STISTATUS StiHcovi::SetParallel(const char* name, HCOVI_RELAY_COMMAND command, HCOVI_RELAY_SET set)
//{
//    STISTATUS status = STISTATUS_OK;
//    MULTISITE_LOOP (HcoviSetRelays (pinMap.GetAddress(site), pinMap.GetPin(site), command, set));
//    return status;
//}
//#endif

// ========================================================================= 
// Connect Ground sense for diagnostics.
STISTATUS StiHcovi::ConnectLocalGroundSense (UINT slot, HCOVI_RELAY_COMMAND command)
{
    return HcoviConnectLocalGroundSense(slot, command);
}

// ========================================================================= 
// Calibration support.
STISTATUS StiHcovi::SetForceGain     (UINT slot, UINT pin, HCOVI_RANGES range, double gain)   
{
    return HcoviSetForceGain    (slot, pin, range, gain);
}

STISTATUS StiHcovi::SetForceOffset   (UINT slot, UINT pin, HCOVI_RANGES range, double offset) 
{
    return HcoviSetForceOffset  (slot, pin, range, offset);
}

STISTATUS StiHcovi::SetMeasureGain   (UINT slot, UINT pin, HCOVI_RANGES range, double gain)   
{
    return HcoviSetMeasureGain  (slot, pin, range, gain);
}

STISTATUS StiHcovi::SetMeasureOffset (UINT slot, UINT pin, HCOVI_RANGES range, double offset) 
{
    return HcoviSetMeasureOffset(slot, pin, range, offset);
}

STISTATUS StiHcovi::SetParallelMeasureGain (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double gain) 
{
    return HcoviSetParallelMeasureGain  (slot, pin, slaves, range, gain);
}

STISTATUS StiHcovi::SetParallelMeasureOffset (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double offset) 
{
    return HcoviSetParallelMeasureOffset  (slot, pin, slaves, range, offset);
}

// ========================================================================= 
// Utilities
BOOL StiHcovi::IsRangeValid (UINT slot, HCOVI_RANGES range)
{
    return HcoviIsRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::IsRangeValid (const char* name, HCOVI_RANGES range)
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HcoviIsRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiHcovi::IsIRangeValid (UINT slot, HCOVI_RANGES range)
{
	return HcoviIsIRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::IsIRangeValid (const char* name, HCOVI_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HcoviIsIRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiHcovi::IsVRangeValid (UINT slot, HCOVI_RANGES range)
{
    return HcoviIsVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::IsVRangeValid (const char* name, HCOVI_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HcoviIsVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiHcovi::IsMVRangeValid (UINT slot, HCOVI_RANGES range)
{
    return HcoviIsMVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::IsMVRangeValid (const char* name, HCOVI_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HcoviIsMVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
UINT StiHcovi::ChannelCount (UINT slot)
{
    return HcoviChannelCount(slot);
}
#ifdef PINMAP_IAPI
UINT StiHcovi::ChannelCount (const char* name)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return HcoviChannelCount(pinMap.GetAddress(SITE1));
}
#endif
#ifdef PINMAP_IAPI
int       StiHcovi::GetProgramedSamples (const char* name)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return HcoviGetProgramedSamples (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1));
}
#endif

HCOVI_COMP_TIME  StiHcovi::GetCompensationTime (UINT slot, UINT pin)
{
    return HcoviGetCompensationTime (slot, pin);
}

int    StiHcovi::GetFIFOCount (UINT slot, UINT chan )  // SPR114552_DROTH
{
    return ::HcoviFIFOCount(slot, chan);
}

void StiHcovi::ResetFIFO (UINT slot) 
{
    ::HcoviResetFIFO (slot);
    return;
}

double    StiHcovi::RangeMaximum (HCOVI_RANGES in) 
{
    return ::HcoviGetRangeValue(in);
}

double    StiHcovi::MVRangeMaximum (HCOVI_RANGES in) 
{
    return ::HcoviGetMVRangeValue(in);
}

HCOVI_RANGES StiHcovi::GetCurrentRange (double in) 
{
    return ::HcoviFindIRangeEnum(in);
}

HCOVI_RANGES StiHcovi::GetCurrentRange (UINT slot, UINT pin, double in) 
{
    return ::HcoviFindIRangeEnum(in / HcoviParallelChannels (slot, pin));
}

HCOVI_RANGES StiHcovi::GetVoltageRange (double in) 
{
    return ::HcoviFindVRangeEnum(in);
}

HCOVI_RANGES StiHcovi::GetMeasureVoltageRange (double in) 
{
    return ::HcoviFindMVRangeEnum(in);
}

HCOVI_RANGES StiHcovi::GetRangeFromString (const char* rangeString) 
{
    return StiHcoviBoard::RangeFromString(rangeString);
}

// Required base class overrides.
STISTATUS StiHcovi::BoardInit (UINT slot)
{
    STISTATUS status = HcoviBoardInit(slot);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHcovi::BoardInit (const char* name)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	STISTATUS status = HcoviBoardInit(pinMap.GetAddress(SITE1));
    return status;
}
#endif
BOOL StiHcovi::SyncShadow (UINT slot)
{
    return HcoviSyncShadow (slot);
}


BOOL StiHcovi::IsHcovi (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (HcoviGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}
#ifdef PINMAP_IAPI
BOOL StiHcovi::IsHcovi (const char* name)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return IsHcovi(pinMap.GetAddress(SITE1)); 

}
#endif

BOOL StiHcovi::IsThis (UINT slot)
{
    return IsHcovi(slot);
}

StiHcoviBoard* StiHcovi::GetBoard (UINT slot)
{
    return HcoviGetTestHeadBoard (slot);
}


