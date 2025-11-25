/*
 * Copyright (c) 2000-2002 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Hvvi api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (const char *).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "Hvvi.h"
#include "HvviIDriver.h"


// ========================================================================= 
// Clear Channel FIFO
STISTATUS StiHvvi::ClearChannelFIFO( UINT slot, UINT pin )
{
	return	HvviClearChannelFIFO( slot, pin );
}

// ========================================================================= 
// SetVoltage
STISTATUS StiHvvi::SetVoltage (UINT slot, UINT pin, double forceVoltage,
                            HVVI_RANGES range, double bandWidth, BOOL ampMeterCompensation)
{	//slot/chan version
	STISTATUS status = HvviSetVoltage(slot, pin, forceVoltage, range, bandWidth, ampMeterCompensation);
	return status;
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetVoltage (const char* name, double forceVoltage,
                            HVVI_RANGES range, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage, range, bandWidth, ampMeterCompensation));
	return status;
}
STISTATUS StiHvvi::SetVoltage (const char* name,MultiSiteDouble forceVoltage,
                            HVVI_RANGES range, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage[site], range, bandWidth, ampMeterCompensation));
	return status;
}
#endif

// ========================================================================= 
// SetCurrent
STISTATUS StiHvvi::SetCurrent (UINT slot, UINT pin, double forceCurrent,
                            HVVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{	//slot/chan version
	STISTATUS status = HvviSetCurrent(slot, pin, forceCurrent, iRange, bandWidth, ampMeterCompensation);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetCurrent (const char* name, double forceCurrent,
                            HVVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent, iRange, bandWidth, ampMeterCompensation));
	return status;
}
STISTATUS StiHvvi::SetCurrent (const char* name, MultiSiteDouble forceCurrent,
                            HVVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent[site], iRange, bandWidth, ampMeterCompensation));
	return status;
}
#endif

// ========================================================================= 
// SetVClamps 
STISTATUS StiHvvi::SetVClamps  (UINT slot,UINT pin,
                            double vClampHi, double vClampLo,
                            HVVI_RANGES clampRange)
{	//slot/chan version
	STISTATUS status = HvviSetVClamps (slot, pin, vClampHi, vClampLo, clampRange);
	return status;
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetVClamps  (const char* name,
                            double vClampHi, double vClampLo,
                            HVVI_RANGES clampRange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetVClamps (pinMap.GetAddress(site), pinMap.GetPin(site), vClampHi, vClampLo, clampRange));
	return status;
}
STISTATUS StiHvvi::SetVClamps  (const char* name,
                            MultiSiteDouble vClampHi, MultiSiteDouble vClampLo,
                            HVVI_RANGES clampRange)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetVClamps (pinMap.GetAddress(site), pinMap.GetPin(site), vClampHi[site], vClampLo[site], clampRange));
	return status;
}
#endif

// ========================================================================= 
// SetIClamps 
STISTATUS StiHvvi::SetIClamps  (UINT slot,UINT pin,
                            double iClampHi, double iClampLo,
                            HVVI_RANGES clampRange)
{	//slot/chan version
	STISTATUS status = HvviSetIClamps (slot, pin, iClampHi, iClampLo, clampRange);
	return status;
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetIClamps  (const char* name,
                            double iClampHi, double iClampLo,
                            HVVI_RANGES clampRange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetIClamps (pinMap.GetAddress(site), pinMap.GetPin(site), iClampHi, iClampLo, clampRange));
	return status;
}
STISTATUS StiHvvi::SetIClamps  (const char* name,
                            MultiSiteDouble iClampHi, MultiSiteDouble iClampLo,
                            HVVI_RANGES clampRange)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetIClamps (pinMap.GetAddress(site), pinMap.GetPin(site), iClampHi[site], iClampLo[site], clampRange));
	return status;
}
#endif

// ========================================================================= 
// SetBandWidth
STISTATUS StiHvvi::SetBandWidth (UINT   slot, UINT   pin, double bandWidth)
{	//slot/chan version
	STISTATUS status = HvviSetBandWidth (slot, pin, bandWidth);
	return status;
}

STISTATUS StiHvvi::GetBandWidth (UINT slot, UINT pin, double & bandWidth)
{	//slot/chan version
	return HvviGetBandWidth (slot, pin, bandWidth);
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetBandWidth (const char* name, double bandWidth)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetBandWidth (pinMap.GetAddress(site), pinMap.GetPin(site), bandWidth));
	return status;
}
#endif

// ========================================================================= 
// SetMeasure
STISTATUS StiHvvi::SetMeasure (UINT   slot, UINT   pin, HVVI_CHANNEL_MODE measureMode, HVVI_RANGES measureRange)
{	//slot/chan version
	STISTATUS status = HvviSetMeasure (slot, pin, measureMode, measureRange);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetMeasure (const char* name, HVVI_CHANNEL_MODE measureMode, HVVI_RANGES measureRange)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetMeasure (pinMap.GetAddress(site), pinMap.GetPin(site), measureMode, measureRange));
	return status;
}
#endif

// ========================================================================= 
// MeasureStart
STISTATUS StiHvvi::MeasureStart( UINT slot, HVVI_CHANNEL_MODE measureMode )
{
    return HvviMeasureStart( slot, measureMode );
}

// ========================================================================= 
// MeasureClear
STISTATUS StiHvvi::ClearSampleMemory(UINT slot, UINT pin)
{	//slot/chan version
    return HvviClearSampleMemory (slot, pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::ClearSampleMemory (const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviClearSampleMemory (pinMap.GetAddress(site), pinMap.GetPin(site)));
	return status;
}
#endif

// ========================================================================= 
// MeasureSetup
STISTATUS StiHvvi::MeasureSetup(UINT slot, UINT pin, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo, bool waitEnable)
{	//slot/chan version
    return HvviMeasureSetup (slot, pin, 0, measureMode, samples, period, line, resetFifo, waitEnable);
}

#if 0
STISTATUS StiHvvi::MeasureSetup(UINT slot, UINT pin, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line)
{	//slot/chan version
    return HvviPinMeasureSetup (slot, pin, measureMode, samples, period, line );
}
#endif

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::MeasureSetup(const char* name, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site), 0, measureMode, samples, period, line, resetFifo));
	return status;
}
#endif
STISTATUS StiHvvi::MeasureSetup(UINT slot, UINT pinHi, UINT pinLo, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return HvviMeasureSetup (slot, pinHi, pinLo, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::MeasureSetup(const char* name1, const char* name2, HVVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP_2PIN (HvviMeasureSetup (pinMap1.GetAddress(site), pinMap1.GetPin(site), pinMap2.GetPin(site), measureMode, samples, period, line, resetFifo));
	return status;
}
#endif

// ========================================================================= 
// Measure Wailt for Fifo Acquire
STISTATUS StiHvvi::WaitForMeasure(UINT slot, double timeout)
{	//slot/chan version
    return HvviWaitForMeasure (slot, timeout);
}
STISTATUS StiHvvi::WaitForMeasure(UINT slot, UINT pin, double timeout)
{	//slot/chan version
    return HvviWaitForPinMeasure (slot, pin, timeout);
}
STISTATUS StiHvvi::WaitForFifoCount(UINT slot, int unreadCount, double timeout)
{	//slot/chan version
    return HvviWaitForFifoCount (slot, unreadCount, timeout);
}
STISTATUS StiHvvi::WaitForFifoCount(UINT slot, UINT pin, int unreadCount, double timeout)
{	//slot/chan version
    return HvviWaitForPinFifoCount (slot, pin, unreadCount, timeout);
}
// ========================================================================= 
// MeasureSetup Acquire
STISTATUS StiHvvi::MeasureIntoFifo(UINT slot)
{	//slot/chan version
    return HvviMeasureIntoFifo (slot);
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::MeasureIntoFifo(const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviMeasureIntoFifo (pinMap.GetAddress(site)));
	return status;
}
#endif

// ========================================================================= 
// MeasureSetup Acquire	(parallel ADCs)
STISTATUS StiHvvi::PinMeasureIntoFifo(UINT slot)
{	//slot/chan version
    return HvviPinMeasureIntoFifo (slot);
}

// ========================================================================= 
// ReadMeasured geting data type from setup.

STISTATUS StiHvvi::ReadMeasured(UINT slot, double* results, int samples)
{	//slot/chan version
    return HvviReadMeasured (slot, results, samples);
}
STISTATUS StiHvvi::ReadMeasured(UINT slot, UINT pin, double* results, int &samples)
{	//slot/chan version
    return HvviReadPinMeasured (slot, pin, results, samples);
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::ReadMeasured(const char* name, double *results, int samples)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviReadMeasured (pinMap.GetAddress(site), results, samples));
	return status;
}
STISTATUS StiHvvi::ReadMeasured(const char* name, MultiSiteArray<double>& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviReadMeasured (pinMap.GetAddress(site), results.GetValueArray(site), results.GetSize()));
	return status;
}
#endif

// ========================================================================= 
// ReadMeasuredAverage getting data type from setup.

double StiHvvi::ReadMeasuredAverage(UINT slot, int samples)
{	//slot/chan version
    return HvviReadMeasuredAverage (slot, samples);
}
double StiHvvi::ReadMeasuredAverage(UINT slot, UINT pin, int &samples)
{	//slot/chan version
    return HvviReadPinMeasuredAverage (slot, pin, samples);
}
#ifdef PINMAP_IAPI
double StiHvvi::ReadMeasuredAverage(const char* name, int samples)
{	//pinmap single-site version
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return ReadMeasuredAverage (pinMap.GetAddress(), samples);
}
STISTATUS StiHvvi::ReadMeasuredAverage(const char* name, MultiSiteDouble& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HvviReadMeasuredAverage (pinMap.GetAddress(site), samples));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage Array
STISTATUS StiHvvi::MeasureVoltage(UINT slot, UINT pin, double* result, HVVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    STISTATUS status = HvviMeasureVoltage (slot, pin, result, measureRange, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::MeasureVoltage(const char* name, double * results, HVVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results, measureRange, samples, period));
    return status;
}
STISTATUS StiHvvi::MeasureVoltage(const char* name, MultiSiteArray<double>& results, HVVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (HvviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), measureRange, results.GetSize(), period));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage single point
double StiHvvi::MeasureVoltage(UINT slot, UINT pin, HVVI_RANGES measureRange)
{	//slot/chan version
    double value;
    HvviMeasureVoltage (slot, pin, &value, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
    return value;
}
#ifdef PINMAP_IAPI
double StiHvvi::MeasureVoltage(const char* name, HVVI_RANGES measureRange)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (HvviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiHvvi::MeasureVoltage(const char* name, MultiSiteDouble results, HVVI_RANGES measureRange)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (HvviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Rail
double StiHvvi::MeasureRail(UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode, int samples, double period)
{	//slot/chan version
    return HvviMeasureRail (slot, pin, meterMode, samples, period);
}
#ifdef PINMAP_IAPI
double StiHvvi::MeasureRail(const char* name, HVVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = HvviMeasureRail (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return result;
}
STISTATUS StiHvvi::MeasureRail(const char* name, MultiSiteDouble results, HVVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HvviMeasureRail (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return status;
}
#endif
#ifdef PINMAP_IAPI
double StiHvvi::MeasureRailPercentage(const char* name, HVVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = HvviMeasureRailPercentage (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return result;
}
STISTATUS StiHvvi::MeasureRailPercentage(const char* name, MultiSiteDouble results, HVVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HvviMeasureRailPercentage (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return status;
}
#endif
// ========================================================================= 
// Measure Average Voltage
double StiHvvi::MeasureAverageVoltage(UINT slot, UINT pin, HVVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    double value = HvviMeasureAverageVoltage (slot, pin, measureRange, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiHvvi::MeasureAverageVoltage(const char* name, HVVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = HvviMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return result;
}
STISTATUS StiHvvi::MeasureAverageVoltage(const char* name, MultiSiteDouble results, HVVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HvviMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureCurrent Array
STISTATUS StiHvvi::MeasureCurrent(UINT slot, UINT pin, double* result, int samples, double period)
{	//slot/chan version
    STISTATUS status = HvviMeasureCurrent (slot, pin, result, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::MeasureCurrent(const char* name, double * results, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results, samples, period));
    return status;
}
STISTATUS StiHvvi::MeasureCurrent(const char* name, MultiSiteArray<double>& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (HvviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), results.GetSize(), period));
    return status;
}
#endif
// ========================================================================= 
// MeasureCurrent Single Point
#ifdef PINMAP_IAPI
double StiHvvi::MeasureCurrent(const char* name)
{	//pinmap single-site version
  
    double result;
    MULTISITE_LOOP (HvviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), &result, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiHvvi::MeasureCurrent(const char* name, MultiSiteDouble results)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (HvviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif
// ========================================================================= 
// Measure Average Current
double StiHvvi::MeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{	//slot/chan version
    double value = HvviMeasureAverageCurrent (slot, pin, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiHvvi::MeasureAverageCurrent(const char* name, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = HvviMeasureAverageCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return result;
}
STISTATUS StiHvvi::MeasureAverageCurrent(const char* name, MultiSiteDouble results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HvviMeasureAverageCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Array
STISTATUS StiHvvi::MeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* result, HVVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    HvviMeasureDifferential (slot, pinHi, pinLo, result, measureRange, samples, period);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::MeasureDifferential(const char* nameHi, const char* nameLo, double * results, HVVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    HvviMeasureDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), results, measureRange, samples, period);
    return status;
}
STISTATUS StiHvvi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteArray<double>& results, HVVI_RANGES measureRange, int samples, double period)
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
		    HvviMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValueArray(site), measureRange, samples, period);
	}
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Single Point
#ifdef PINMAP_IAPI
double StiHvvi::MeasureDifferential(const char* nameHi, const char* nameLo, HVVI_RANGES measureRange)
{	//pinmap single-site version
    double result;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
   	HvviMeasureDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
	return result;
}
STISTATUS StiHvvi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteDouble results, HVVI_RANGES measureRange)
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
    		HvviMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValuePtr(site), measureRange, 1, SAMPLE_PERIOD_MINIMUM);
	}
    return status;
}
#endif

// ========================================================================= 
// Measure Average Differental Voltage
double StiHvvi::MeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HVVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    double value = HvviMeasureAverageDifferential (slot, pinHi, pinLo, measureRange, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiHvvi::MeasureAverageDifferential(const char* nameHi, const char* nameLo, HVVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    double result;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    result = HvviMeasureAverageDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), measureRange, samples, period);
    return result;
}
STISTATUS StiHvvi::MeasureAverageDifferential(const char* name, const char* nameLo, MultiSiteDouble results, HVVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = HvviMeasureAverageDifferential (pinMap.GetAddress(site), pinMap.GetPin(site), pinMapLo.GetPin(site), measureRange, samples, period));
    return status;
}
#endif

// ========================================================================= 
// ClearClampAlarms
STISTATUS StiHvvi::ClearClampAlarms(UINT slot)
{	//slot version
    return HvviClearClampAlarms (slot);
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::ClearClampAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviClearClampAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClearGateAlarms

STISTATUS StiHvvi::ClearGateAlarms(UINT slot)
{	//slot version
    return HvviClearGateAlarms (slot);
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::ClearGateAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviClearGateAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClampAlarms
HVVI_CLAMP_ALARM_STATE StiHvvi::ClampAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return HvviClampAlarms (slot, pin);
}
BOOL StiHvvi::ClampAlarms(UINT slot)
{	//slot version
    return HvviAnyClampAlarms (slot);
}
#ifdef PINMAP_IAPI
HVVI_CLAMP_ALARM_STATE StiHvvi::ClampAlarms (const char* name)
{
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return HvviClampAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// GateAlarms

HVVI_GATE_ALARM_STATE StiHvvi::GateAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return HvviGateAlarms (slot, pin);
}

#ifdef PINMAP_IAPI
HVVI_GATE_ALARM_STATE StiHvvi::GateAlarms (const char* name)
{   // Not multisite ready
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return HvviGateAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif


// =========================================================================
// Read Transient Detect alarm flags from instrument
HVVI_TRANSIENT_ALARM_STATE StiHvvi::TransientDetectAlarms (UINT slot, UINT pin)
{
	return HvviTransientDetectAlarms(slot, pin);
}

// Clear Transient Detect alarm flags in instrument by mask
STISTATUS StiHvvi::ClearTransientDetectAlarms (UINT slot, UINT pin, HVVI_TRANSIENT_ALARM_STATE mask)
{
	return HvviClearTransientDetectAlarms(slot, pin, mask);
}

// ========================================================================= 
// IsHighPowerOn

BOOL StiHvvi::IsHighPowerOn(UINT slot)
{	//slot version
    return HvviIsHighPowerOn (slot);
}

#ifdef PINMAP_IAPI
BOOL StiHvvi::IsHighPowerOn (const char* name)
{   // Not MultiSite ready
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return HvviIsHighPowerOn (pinMap.GetAddress());
}
#endif

// ========================================================================= 
// GateOn

STISTATUS StiHvvi::GateOn(UINT slot)
{	//slot version
    for (int i = 1 ; i <= HVVI_PINS ; i++)
        HvviGateOn(slot, i, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiHvvi::GateOn(UINT slot, UINT pin)
{	//slot/chan version
    HvviGateOn(slot, pin, FALSE);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::GateOn(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviGateOn (pinMap.GetAddress(site), pinMap.GetPin(site), FALSE));
    return status;
}
#endif

// ========================================================================= 
// GateOff
STISTATUS StiHvvi::GateOff(UINT slot, HVVI_GATEOFF_MODE mode)
{	//slot version
    for (int i = 1 ; i <= HVVI_PINS ; i++)
        HvviGateOff(slot, i, mode, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiHvvi::GateOff(UINT slot, UINT pin, HVVI_GATEOFF_MODE mode)
{	//slot/chan version
    HvviGateOff(slot, pin, mode, FALSE);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::GateOff(const char* name, HVVI_GATEOFF_MODE mode)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviGateOff (pinMap.GetAddress(site), pinMap.GetPin(site), mode, FALSE));
    return status;
}
#endif

// ========================================================================= 
// IsGated

#ifdef PINMAP_IAPI
BOOL StiHvvi::IsGatedOff(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOff (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
 
}

STISTATUS StiHvvi::IsGatedOff(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = HvviIsGatedOff (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

BOOL StiHvvi::IsGatedOn(UINT slot, UINT pin)
{	//slot/chan version
    return HvviIsGatedOn(slot, pin);
}
#ifdef PINMAP_IAPI
BOOL StiHvvi::IsGatedOn(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOn (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
}

STISTATUS StiHvvi::IsGatedOn(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = HvviIsGatedOn (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

// ========================================================================= 
// Connect
STISTATUS StiHvvi::Connect(UINT slot, UINT pin, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate)
{	//slot/chan version
    return HvviConnect(slot, pin, mode, gate);
}
STISTATUS StiHvvi::Connect(UINT* slot, UINT* pin, UINT pinCount, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate)
{	//slot/chan version
    return HvviConnectP(slot, pin, pinCount, mode, gate);
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::Connect (const char* name, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE gate)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Connect (pinMap.GetAddress(site), pinMap.GetPin(site), mode, gate));
    return status;
}
#endif

// ========================================================================= 
// Disconnect
STISTATUS StiHvvi::Disconnect(UINT slot, UINT pin)
{	//slot/chan version
    return HvviDisconnect(slot, pin);
}
STISTATUS StiHvvi::Disconnect(UINT* slot, UINT* pin, UINT pinCount)
{	//slot/chan version
    return HvviDisconnectP(slot, pin, pinCount);
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::Disconnect (const char* name)
{	
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Disconnect (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// ConnectModulation
STISTATUS StiHvvi::ConnectModulationIncomplete(UINT slot, UINT pin, HVVI_MODULATION_SOURCE_INCOMPLETE source, HVVI_MODULATION mode)
{	//slot/chan version
    HvviConnectModulationIncomplete (slot, pin, source, mode);
    return STISTATUS_OK;
}
STISTATUS StiHvvi::ConnectModulation(UINT slot, UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode)
{	//slot/chan version
    HvviConnectModulation (slot, pin, source, mode);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::ConnectModulation (const char* name, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviConnectModulation (pinMap.GetAddress(site), pinMap.GetPin(site), source, mode));
    return status;
}
#endif
STISTATUS StiHvvi::DisconnectModulation(UINT slot, UINT pin)
{	//slot/chan version
    HvviDisconnectModulation (slot, pin);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::DisconnectModulation (const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviDisconnectModulation (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// SetRelays
STISTATUS StiHvvi::SetRelays(UINT slot, UINT pin, HVVI_RELAY_COMMAND command, HVVI_RELAY_SET set)
{	//slot/chan version
    return HvviSetRelays (slot, pin, command, set);
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetRelays(const char* name, HVVI_RELAY_COMMAND command, HVVI_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetRelays (pinMap.GetAddress(site), pinMap.GetPin(site), command, set));
    return status;
}
#endif

// ========================================================================= 
// SetModRelays
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::SetModulationRelay(const char* name, HVVI_RELAY_COMMAND command, HVVI_MOD_RELAY relay)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (HvviSetModulationRelay (pinMap.GetAddress(site), command, relay));
    return status;
}
#endif

// ========================================================================= 
// Connect Ground sense for diagnostics.
STISTATUS StiHvvi::ConnectLocalGroundSense (UINT slot, HVVI_RELAY_COMMAND command)
{
    return HvviConnectLocalGroundSense(slot, command);
}

// ========================================================================= 
// Setup the gate controls.
STISTATUS StiHvvi::PulseSetup(UINT slot, UINT pin, double gateOnTime, 
                          HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{	//slot/chan version
    HvviPulseSetup (slot, pin, gateOnTime, source, mode, line);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::PulseSetup(const char* name, double gateOnTime, 
                          HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PulseSetup (pinMap.GetAddress(site), pinMap.GetPin(site), gateOnTime, source, mode));
    return status;
}

STISTATUS StiHvvi::PulseSetup(const char* name, MultiSiteDouble gateOnTime, 
                          HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PulseSetup (pinMap.GetAddress(site), pinMap.GetPin(site), gateOnTime.GetValue(site), source, mode,line));
    return status;
}
#endif

// ========================================================================= 
// Watch dog reset
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::ResetWatchdog(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (ResetWatchdog (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// Wait for pulse ready
STISTATUS StiHvvi::WaitForPulseReady(UINT slot, UINT pin)
{	//slot/chan version
    HvviWaitForPulseReady (slot, pin);
    return STISTATUS_OK;
}

// Wait for pulse ready
STISTATUS StiHvvi::IsPulseReady(UINT slot, UINT pin, bool & isReady)
{	//slot/chan version
    HvviIsPulseReady (slot, pin, isReady);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiHvvi::WaitForPulseReady(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (WaitForPulseReady (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif


// Transient Detect section
// Set Transient Detect and enable
STISTATUS StiHvvi::SetTransientDetect (UINT slot, UINT pin, HVVI_CHANNEL_MODE VImode, HVVI_TRANSIENT_STATUS limMode,
									   double highlimit, double lowlimit)
{
	HvviSetTransientDetect(slot, pin, VImode, limMode, highlimit, lowlimit);
    return STISTATUS_OK;
}

// Disable Transient Detect
STISTATUS StiHvvi::DisableTransientDetect (UINT slot, UINT pin)
{
	HvviDisableTransientDetect(slot, pin);
    return STISTATUS_OK;
}

// End of Transient Detect section


// ========================================================================= 
// Set power rails (HVVIx)
STISTATUS StiHvvi::SetPowerRails (UINT slot, UINT pin, HVVI_POWER_RAIL rail)
{
	return HvviSetPowerRails (slot, pin, rail);
}

// Get reals maximum and minimum voltages (HVVIx/HVVI)
void StiHvvi::RailsMaxMin (HVVI_POWER_RAIL in, double &max, double &min)
{
	HvviGetRailsMaxMinValue (in, max, min);
}

// ========================================================================= 
// Calibration support.
STISTATUS StiHvvi::SetForceGain     (UINT slot, UINT pin, HVVI_RANGES range, double gain, HVVI_POWER_RAIL rail)
{
    return HvviSetForceGain    (slot, pin, range, gain, rail);
}

STISTATUS StiHvvi::SetForceOffset   (UINT slot, UINT pin, HVVI_RANGES range, double offset, HVVI_POWER_RAIL rail)
{
    return HvviSetForceOffset  (slot, pin, range, offset, rail);
}

STISTATUS StiHvvi::SetMeasureGain   (UINT slot, UINT pin, HVVI_RANGES range, double gain)   
{
    return HvviSetMeasureGain  (slot, pin, range, gain);
}

STISTATUS StiHvvi::SetMeasureOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset) 
{
    return HvviSetMeasureOffset(slot, pin, range, offset);
}

STISTATUS StiHvvi::SetLowZOffset   (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset) 
{
    return HvviSetLowZOffset  (slot, pin, range, offset);
}

STISTATUS StiHvvi::SetHighZOffset   (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset) 
{
    return HvviSetHighZOffset  (slot, pin, range, offset);
}

STISTATUS StiHvvi::SetCMR (UINT slot, UINT pin, STEPREG value) 
{
    return HvviSetCMR (slot, pin, value);
}

STISTATUS StiHvvi::SetAnalogCMR (UINT slot, UINT pinHi, UINT pinLo, STEPREG value) 
{
    return HvviSetAnalogCMR (slot, pinHi, pinLo, value);
}

// TransientDetect Gain and Offset
STISTATUS StiHvvi::SetTransientDetectHighGain (UINT slot, UINT pin, HVVI_RANGES range, double gain)
{
	return HvviSetTransientDetectHighGain     (slot, pin, range, gain);
}

STISTATUS StiHvvi::SetTransientDetectHighOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset)
{
	return HvviSetTransientDetectHighOffset (slot, pin, range, offset);
}

STISTATUS StiHvvi::SetTransientDetectLowGain (UINT slot, UINT pin, HVVI_RANGES range, double gain)
{
	return HvviSetTransientDetectLowGain     (slot, pin, range, gain);
}

STISTATUS StiHvvi::SetTransientDetectLowOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset)
{
	return HvviSetTransientDetectLowOffset (slot, pin, range, offset);
}

// ========================================================================= 
// Utilities
BOOL StiHvvi::IsRangeValid (UINT slot, HVVI_RANGES range)
{
    return HvviIsRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHvvi::IsRangeValid (const char* name, HVVI_RANGES range)
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HvviIsRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiHvvi::IsIRangeValid (UINT slot, HVVI_RANGES range)
{
	return HvviIsIRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHvvi::IsIRangeValid (const char* name, HVVI_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HvviIsIRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiHvvi::IsVRangeValid (UINT slot, HVVI_RANGES range)
{
    return HvviIsVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHvvi::IsVRangeValid (const char* name, HVVI_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HvviIsVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiHvvi::IsMVRangeValid (UINT slot, HVVI_RANGES range)
{
    return HvviIsMVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiHvvi::IsMVRangeValid (const char* name, HVVI_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return HvviIsMVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
UINT StiHvvi::ChannelCount (UINT slot)
{
    return HvviChannelCount(slot);
}
#ifdef PINMAP_IAPI
UINT StiHvvi::ChannelCount (const char* name)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return HvviChannelCount(pinMap.GetAddress(SITE1));
}
#endif
int       StiHvvi::GetProgramedSamples (UINT slot, UINT pin)
{
    return HvviGetProgramedSamples (slot, pin);
}
#ifdef PINMAP_IAPI
int       StiHvvi::GetProgramedSamples (const char* name)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return HvviGetProgramedSamples (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1));
}
#endif

int    StiHvvi::GetFIFOCount (UINT slot, UINT pin )
{
    return ::HvviFIFOCount(slot);
}

int    StiHvvi::GetPinFIFOCount (UINT slot, UINT pin )
{
    return ::HvviPinFIFOCount(slot, pin);
}

double    StiHvvi::RangeMaximum (HVVI_RANGES in) 
{
    return ::HvviGetRangeValue(in);
}

double    StiHvvi::MVRangeMaximum (HVVI_RANGES in) 
{
    return ::HvviGetMVRangeValue(in);
}

HVVI_RANGES StiHvvi::GetCurrentRange (double in) 
{
    return ::HvviFindIRangeEnum(in);
}

HVVI_RANGES StiHvvi::GetVoltageRange (double in) 
{
    return ::HvviFindVRangeEnum(in);
}

HVVI_RANGES StiHvvi::GetMeasureVoltageRange (double in) 
{
    return ::HvviFindMVRangeEnum(in);
}

HVVI_RANGES StiHvvi::GetRangeFromString (const char* rangeString) 
{
    return StiHvviBoard::RangeFromString(rangeString);
}

// Required base class overrides.
STISTATUS StiHvvi::BoardInit (UINT slot)
{
    STISTATUS status = HvviBoardInit(slot);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiHvvi::BoardInit (const char* name)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	STISTATUS status = HvviBoardInit(pinMap.GetAddress(SITE1));
    return status;
}
#endif
BOOL StiHvvi::SyncShadow (UINT slot)
{
    return HvviSyncShadow (slot);
}

BOOL StiHvvi::IsHvvi (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (HvviGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}
#ifdef PINMAP_IAPI
BOOL StiHvvi::IsHvvi (const char* name)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return IsHvvi(pinMap.GetAddress(SITE1)); 

}
#endif

BOOL StiHvvi::IsThis (UINT slot)
{
    return IsHvvi(slot);
}

StiHvviBoard* StiHvvi::GetBoard (UINT slot)
{
    return HvviGetTestHeadBoard (slot);
}

UINT StiHvvi::GetSwitchDelay (UINT slot, UINT pin) // get the delay in microseconds
{
    return HvviGetSwitchDelay (slot, pin);
}
