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

#include "StdAfx.h"
#include "Ppvi.h"
#include "../IDriversRes.h"
#include "PpviIDriver.h"

#include "TraceMessage.h"

// ========================================================================= 
// Channel Init
STISTATUS StiPpvi::ChannelInit (UINT* slot, UINT* pin, UINT pinCount)
{
	STISTATUS status = PpviChannelInit (slot, pin, pinCount);
	return status;
}

// ========================================================================= 
// SetVoltage
STISTATUS StiPpvi::SetVoltage (UINT slot, UINT pin, double forceVoltage,
                               PPVI_RANGES range, double bandWidth, BOOL ampMeterCompensation)
{	//slot/chan version
	STISTATUS status = PpviSetVoltage(slot, pin, forceVoltage, range, bandWidth, ampMeterCompensation);
	return status;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetVoltage (const char* name, double forceVoltage,
                               PPVI_RANGES range, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage, range, bandWidth, ampMeterCompensation));
	return status;
}
STISTATUS StiPpvi::SetVoltage (const char* name,MultiSiteDouble forceVoltage,
                               PPVI_RANGES range, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetVoltage(pinMap.GetAddress(site), pinMap.GetPin(site),forceVoltage[site], range, bandWidth, ampMeterCompensation));
	return status;
}
#endif

// ========================================================================= 
// SetCurrent
STISTATUS StiPpvi::SetCurrent (UINT slot, UINT pin, double forceCurrent,
                               PPVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{	//slot/chan version
	STISTATUS status = PpviSetCurrent(slot, pin, forceCurrent, iRange, bandWidth, ampMeterCompensation);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetCurrent (const char* name, double forceCurrent,
                               PPVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent, iRange, bandWidth, ampMeterCompensation));
	return status;
}
STISTATUS StiPpvi::SetCurrent (const char* name, MultiSiteDouble forceCurrent,
                               PPVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent[site], iRange, bandWidth, ampMeterCompensation));
	return status;
}
#endif

// ========================================================================= 
// SetVClamps 
STISTATUS StiPpvi::SetVClamps  (UINT slot,UINT pin,
                                double vClampHi, double vClampLo,
                                PPVI_RANGES clampRange)
{	//slot/chan version
	STISTATUS status = PpviSetVClamps (slot, pin, vClampHi, vClampLo, clampRange);
	return status;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetVClamps  (const char* name,
                                double vClampHi, double vClampLo,
                                PPVI_RANGES clampRange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetVClamps (pinMap.GetAddress(site), pinMap.GetPin(site), vClampHi, vClampLo, clampRange));
	return status;
}
STISTATUS StiPpvi::SetVClamps  (const char* name,
                                MultiSiteDouble vClampHi, MultiSiteDouble vClampLo,
                                PPVI_RANGES clampRange)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetVClamps (pinMap.GetAddress(site), pinMap.GetPin(site), vClampHi[site], vClampLo[site], clampRange));
	return status;
}
#endif

// ========================================================================= 
// SetIClamps 
STISTATUS StiPpvi::SetIClamps  (UINT slot,UINT pin,
                                double iClampHi, double iClampLo,
                                PPVI_RANGES clampRange)
{	//slot/chan version
	STISTATUS status = PpviSetIClamps (slot, pin, iClampHi, iClampLo, clampRange);
	return status;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetIClamps  (const char* name,
                                double iClampHi, double iClampLo,
                                PPVI_RANGES clampRange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetIClamps (pinMap.GetAddress(site), pinMap.GetPin(site), iClampHi, iClampLo, clampRange));
	return status;
}
STISTATUS StiPpvi::SetIClamps  (const char* name,
                                MultiSiteDouble iClampHi, MultiSiteDouble iClampLo,
                                PPVI_RANGES clampRange)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetIClamps (pinMap.GetAddress(site), pinMap.GetPin(site), iClampHi[site], iClampLo[site], clampRange));
	return status;
}
#endif

// ========================================================================= 
// SetBandWidth
STISTATUS StiPpvi::SetBandWidth (UINT   slot, UINT   pin, double bandWidth)
{	//slot/chan version
	STISTATUS status = PpviSetBandWidth (slot, pin, bandWidth);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetBandWidth (const char* name, double bandWidth)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetBandWidth (pinMap.GetAddress(site), pinMap.GetPin(site), bandWidth));
	return status;
}
#endif

// ========================================================================= 
// SetMeasure
STISTATUS StiPpvi::SetMeasure (UINT   slot, UINT   pin, PPVI_CHANNEL_MODE measureMode, PPVI_RANGES measureRange)
{	//slot/chan version
	STISTATUS status = PpviSetMeasure (slot, pin, measureMode, measureRange);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetMeasure (const char* name, PPVI_CHANNEL_MODE measureMode, PPVI_RANGES measureRange)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetMeasure (pinMap.GetAddress(site), pinMap.GetPin(site), measureMode, measureRange));
	return status;
}
#endif

// ========================================================================= 
// ClearFifo
STISTATUS StiPpvi::ClearFifo(UINT slot)
{	//slot/chan version
    return PpviClearFifo (slot);
}

// ========================================================================= 
// MeasureSetup
STISTATUS StiPpvi::MeasureSetup(UINT slot, UINT pin, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return PpviMeasureSetup (slot, pin, 0, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::MeasureSetup(const char* name, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site), 0, measureMode, samples, period, line, resetFifo));
	return status;
}
#endif
STISTATUS StiPpvi::MeasureSetup(UINT slot, UINT pinHi, UINT pinLo, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return PpviMeasureSetup (slot, pinHi, pinLo, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::MeasureSetup(const char* name1, const char* name2, PPVI_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP_2PIN (PpviMeasureSetup (pinMap1.GetAddress(site), pinMap1.GetPin(site), pinMap2.GetPin(site), measureMode, samples, period, line, resetFifo));
	return status;
}
#endif

// ========================================================================= 
// Measure Wailt for Fifo Acquire
STISTATUS StiPpvi::WaitForMeasure(UINT slot, double timeout)
{	//slot/chan version
    return PpviWaitForMeasure (slot, timeout);
}
STISTATUS StiPpvi::WaitForFifoCount(UINT slot, int unreadCount, double timeout)
{	//slot/chan version
    return PpviWaitForFifoCount (slot, unreadCount, timeout);
}
// ========================================================================= 
// MeasureSetup Acquire
STISTATUS StiPpvi::MeasureIntoFifo(UINT slot)
{	//slot/chan version
    return PpviMeasureIntoFifo (slot);
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::MeasureIntoFifo(const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureIntoFifo (pinMap.GetAddress(site)));
	return status;
}
#endif

// ========================================================================= 
// ReadMeasured geting data type from setup.

STISTATUS StiPpvi::ReadMeasured(UINT slot, double* results, int samples)
{	//slot/chan version
    return PpviReadMeasured (slot, results, samples);
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::ReadMeasured(const char* name, double *results, int samples)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviReadMeasured (pinMap.GetAddress(site), results, samples));
	return status;
}
STISTATUS StiPpvi::ReadMeasured(const char* name, MultiSiteArray<double>& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviReadMeasured (pinMap.GetAddress(site), results.GetValueArray(site), results.GetSize()));
	return status;
}
#endif

// ========================================================================= 
// ReadMeasuredAverage getting data type from setup.

double StiPpvi::ReadMeasuredAverage(UINT slot, int samples)
{	//slot/chan version
    return PpviReadMeasuredAverage (slot, samples);
}
#ifdef PINMAP_IAPI
double StiPpvi::ReadMeasuredAverage(const char* name, int samples)
{	//pinmap single-site version
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return ReadMeasuredAverage (pinMap.GetAddress(), samples);
}
STISTATUS StiPpvi::ReadMeasuredAverage(const char* name, MultiSiteDouble& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = PpviReadMeasuredAverage (pinMap.GetAddress(site), samples));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage Array
STISTATUS StiPpvi::MeasureVoltage(UINT slot, UINT pin, double* result, PPVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    STISTATUS status = PpviMeasureVoltage (slot, pin, result, measureRange, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::MeasureVoltage(const char* name, double * results, PPVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results, measureRange, samples, period));
    return status;
}
STISTATUS StiPpvi::MeasureVoltage(const char* name, MultiSiteArray<double>& results, PPVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (PpviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), measureRange, results.GetSize(), period));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage single point
double StiPpvi::MeasureVoltage(UINT slot, UINT pin, PPVI_RANGES measureRange)
{	//slot/chan version
    double value;
    PpviMeasureVoltage (slot, pin, &value, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
    return value;
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureVoltage(const char* name, PPVI_RANGES measureRange)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (PpviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiPpvi::MeasureVoltage(const char* name, MultiSiteDouble results, PPVI_RANGES measureRange)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif

// ========================================================================= 
// MeasureVMeter Array
STISTATUS StiPpvi::MeasureVMeter(UINT slot, UINT pin, double* result, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//slot/chan version
    STISTATUS status = PpviMeasureVMeter (slot, pin, result, meterMode, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::MeasureVMeter(const char* name, double * results, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureVMeter (pinMap.GetAddress(site), pinMap.GetPin(site), results, meterMode, samples, period));
    return status;
}
STISTATUS StiPpvi::MeasureVMeter(const char* name, MultiSiteArray<double>& results, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (PpviMeasureVMeter (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), meterMode, results.GetSize(), period));
    return status;
}
#endif

// ========================================================================= 
// MeasureVMeter single point
double StiPpvi::MeasureVMeter(UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode)
{	//slot/chan version
    double value;
    PpviMeasureVMeter (slot, pin, &value, meterMode, 1, SAMPLE_PERIOD_MINIMUM);
    return value;
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureVMeter(const char* name, PPVI_CHANNEL_MODE meterMode)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (PpviMeasureVMeter (pinMap.GetAddress(site), pinMap.GetPin(site), &result, meterMode, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiPpvi::MeasureVMeter(const char* name, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureVMeter (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), meterMode, 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Voltage
double StiPpvi::MeasureAverageVMeter(UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//slot/chan version
    double value = PpviMeasureAverageVMeter (slot, pin, meterMode, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureAverageVMeter(const char* name, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = PpviMeasureAverageVMeter (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return result;
}
STISTATUS StiPpvi::MeasureAverageVMeter(const char* name, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = PpviMeasureAverageVMeter (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Rail
double StiPpvi::MeasureRail(UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//slot/chan version
    return PpviMeasureRail (slot, pin, meterMode, samples, period);
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureRail(const char* name, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = PpviMeasureRail (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return result;
}
STISTATUS StiPpvi::MeasureRail(const char* name, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = PpviMeasureRail (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return status;
}
#endif

double StiPpvi::MeasureRailPercentage(UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//slot/chan version
    return PpviMeasureRailPercentage (slot, pin, meterMode, samples, period);
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureRailPercentage(const char* name, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = PpviMeasureRailPercentage (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return result;
}
STISTATUS StiPpvi::MeasureRailPercentage(const char* name, MultiSiteDouble results, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = PpviMeasureRailPercentage (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Voltage
double StiPpvi::MeasureAverageVoltage(UINT slot, UINT pin, PPVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    double value = PpviMeasureAverageVoltage (slot, pin, measureRange, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureAverageVoltage(const char* name, PPVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = PpviMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return result;
}
STISTATUS StiPpvi::MeasureAverageVoltage(const char* name, MultiSiteDouble results, PPVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = PpviMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureCurrent Array
STISTATUS StiPpvi::MeasureCurrent(UINT slot, UINT pin, double* result, int samples, double period)
{	//slot/chan version
    STISTATUS status = PpviMeasureCurrent (slot, pin, result, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::MeasureCurrent(const char* name, double * results, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results, samples, period));
    return status;
}
STISTATUS StiPpvi::MeasureCurrent(const char* name, MultiSiteArray<double>& results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (PpviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), results.GetSize(), period));
    return status;
}
#endif
// ========================================================================= 
// MeasureCurrent Single Point
double StiPpvi::MeasureCurrent(UINT slot, UINT pin)
{	//slot/chan version
    double value;
    PpviMeasureCurrent (slot, pin, &value, 1, SAMPLE_PERIOD_MINIMUM);
    return value;
}

#ifdef PINMAP_IAPI
double StiPpvi::MeasureCurrent(const char* name)
{	//pinmap single-site version
  
    double result;
    MULTISITE_LOOP (PpviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), &result, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiPpvi::MeasureCurrent(const char* name, MultiSiteDouble results)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (PpviMeasureCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif
// ========================================================================= 
// Measure Average Current
double StiPpvi::MeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{	//slot/chan version
    double value = PpviMeasureAverageCurrent (slot, pin, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureAverageCurrent(const char* name, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = PpviMeasureAverageCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return result;
}
STISTATUS StiPpvi::MeasureAverageCurrent(const char* name, MultiSiteDouble results, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = PpviMeasureAverageCurrent (pinMap.GetAddress(site), pinMap.GetPin(site), samples, period));
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Array
STISTATUS StiPpvi::MeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* result, PPVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    PpviMeasureDifferential (slot, pinHi, pinLo, result, measureRange, samples, period);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::MeasureDifferential(const char* nameHi, const char* nameLo, double * results, PPVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    PpviMeasureDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), results, measureRange, samples, period);
    return status;
}
STISTATUS StiPpvi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteArray<double>& results, PPVI_RANGES measureRange, int samples, double period)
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
		    PpviMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValueArray(site), measureRange, samples, period);
	}
    return status;
}
#endif

// ========================================================================= 
// MeasureDifferential Single Point
double StiPpvi::MeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, PPVI_RANGES measureRange)
{	//slot/chan version
    double result;
    PpviMeasureDifferential (slot, pinHi, pinLo, &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
    return result;
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureDifferential(const char* nameHi, const char* nameLo, PPVI_RANGES measureRange)
{	//pinmap single-site version
    double result;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
   	PpviMeasureDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
	return result;
}
STISTATUS StiPpvi::MeasureDifferential(const char* nameHi, const char* nameLo, MultiSiteDouble results, PPVI_RANGES measureRange)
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
    		PpviMeasureDifferential (pinMapHi.GetAddress(site), pinMapHi.GetPin(site), pinMapLo.GetPin(site), results.GetValuePtr(site), measureRange, 1, SAMPLE_PERIOD_MINIMUM);
	}
    return status;
}
#endif

// ========================================================================= 
// Measure Average Differental Voltage
double StiPpvi::MeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, PPVI_RANGES measureRange, int samples, double period)
{	//slot/chan version
    double value = PpviMeasureAverageDifferential (slot, pinHi, pinLo, measureRange, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiPpvi::MeasureAverageDifferential(const char* nameHi, const char* nameLo, PPVI_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    double result;
    const StiPinMap& pinMapHi = GetPinMapList().GetPinMap (nameHi);
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    result = PpviMeasureAverageDifferential (pinMapHi.GetAddress(), pinMapHi.GetPin(), pinMapLo.GetPin(), measureRange, samples, period);
    return result;
}
STISTATUS StiPpvi::MeasureAverageDifferential(const char* name, const char* nameLo, MultiSiteDouble results, PPVI_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMapLo = GetPinMapList().GetPinMap (nameLo);
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = PpviMeasureAverageDifferential (pinMap.GetAddress(site), pinMap.GetPin(site), pinMapLo.GetPin(site), measureRange, samples, period));
    return status;
}
#endif

// ========================================================================= 
// ClearClampAlarms
STISTATUS StiPpvi::ClearClampAlarms(UINT slot)
{	//slot version
    return PpviClearClampAlarms (slot);
}

STISTATUS StiPpvi::ClearClampAlarms()
{	//All PPVIs version
    return PpviClearTesterClampAlarms ();
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::ClearClampAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviClearClampAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClearGateAlarms

STISTATUS StiPpvi::ClearGateAlarms(UINT slot)
{	//slot version
    return PpviClearGateAlarms (slot);
}

STISTATUS StiPpvi::ClearGateAlarms()
{	//All OVIs version
    return PpviClearTesterGateAlarms ();
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::ClearGateAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviClearGateAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClampAlarms
PPVI_CLAMP_ALARM_STATE StiPpvi::ClampAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return PpviClampAlarms (slot, pin);
}
BOOL StiPpvi::ClampAlarms(UINT slot)
{	//slot version
    return PpviAnyClampAlarms (slot);
}
BOOL StiPpvi::ClampAlarms()
{	//All PPVIs version
    return PpviAnyTesterClampAlarms ();
}
#ifdef PINMAP_IAPI
PPVI_CLAMP_ALARM_STATE StiPpvi::ClampAlarms (const char* name)
{
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return PpviClampAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// GateAlarms

PPVI_GATE_ALARM_STATE StiPpvi::GateAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return PpviGateAlarms (slot, pin);
}

BOOL StiPpvi::GateAlarms(UINT slot)
{	//slot version
    return PpviAnyGateAlarms (slot);
}

BOOL StiPpvi::GateAlarms()
{	//All OVIs version
    return PpviAnyTesterGateAlarms ();
}
#ifdef PINMAP_IAPI
PPVI_GATE_ALARM_STATE StiPpvi::GateAlarms (const char* name)
{   // Not multisite ready
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return PpviGateAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// IsHighPowerOn

BOOL StiPpvi::IsHighPowerOn(UINT slot)
{	//slot version
    return PpviIsHighPowerOn (slot);
}

BOOL StiPpvi::IsHighPowerOn()
{	//All OVIs version
    return PpviIsAllHighPowerOn ();
}
#ifdef PINMAP_IAPI
BOOL StiPpvi::IsHighPowerOn (const char* name)
{   // Not MultiSite ready
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return PpviIsHighPowerOn (pinMap.GetAddress());
}
#endif

// ========================================================================= 
// GateOn

STISTATUS StiPpvi::GateOn()
{	//All OVIs version
    PpviGateAllChannelsOn();
    return STISTATUS_OK;
}

STISTATUS StiPpvi::GateOn(UINT slot)
{	//slot version
    for (int i = 1 ; i <= PPVI_PINS ; i++)
        PpviGateOn(slot, i, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiPpvi::GateOn(UINT slot, UINT pin)
{	//slot/chan version
    PpviGateOn(slot, pin, FALSE);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::GateOn(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviGateOn (pinMap.GetAddress(site), pinMap.GetPin(site), FALSE));
    return status;
}
#endif

// ========================================================================= 
// GateOff
STISTATUS StiPpvi::GateOff(PPVI_GATEOFF_MODE mode)
{	//ALL OVIs version
    PpviGateAllChannelsOff(mode);
    return STISTATUS_OK;
}

STISTATUS StiPpvi::GateOff(UINT slot, PPVI_GATEOFF_MODE mode)
{	//slot version
    for (int i = 1 ; i <= PPVI_PINS ; i++)
        PpviGateOff(slot, i, mode, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiPpvi::GateOff(UINT slot, UINT pin, PPVI_GATEOFF_MODE mode)
{	//slot/chan version
    PpviGateOff(slot, pin, mode, FALSE);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::GateOff(const char* name, PPVI_GATEOFF_MODE mode)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviGateOff (pinMap.GetAddress(site), pinMap.GetPin(site), mode, FALSE));
    return status;
}
#endif

// ========================================================================= 
// IsGated

BOOL StiPpvi::IsGatedOff(UINT slot, UINT pin)
{	//slot/chan version
    return PpviIsGatedOff(slot, pin);
}
#ifdef PINMAP_IAPI

BOOL StiPpvi::IsGatedOff(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOff (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
 
}

STISTATUS StiPpvi::IsGatedOff(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = PpviIsGatedOff (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

BOOL StiPpvi::IsGatedOn(UINT slot, UINT pin)
{	//slot/chan version
    return PpviIsGatedOn(slot, pin);
}
#ifdef PINMAP_IAPI
BOOL StiPpvi::IsGatedOn(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOn (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
 
}

STISTATUS StiPpvi::IsGatedOn(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = PpviIsGatedOn (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

// ========================================================================= 
// Connect
STISTATUS StiPpvi::Connect(UINT slot, UINT pin, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate)
{	//slot/chan version
    return PpviConnect(slot, pin, mode, gate);
}
STISTATUS StiPpvi::Connect(UINT* slot, UINT* pin, UINT pinCount, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate)
{	//slot/chan version
    return PpviConnectP(slot, pin, pinCount, mode, gate);
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::Connect (const char* name, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE gate)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Connect (pinMap.GetAddress(site), pinMap.GetPin(site), mode, gate));
    return status;
}
#endif

// ========================================================================= 
// Disconnect
STISTATUS StiPpvi::Disconnect(UINT slot, UINT pin)
{	//slot/chan version
    return PpviDisconnect(slot, pin);
}
STISTATUS StiPpvi::Disconnect(UINT* slot, UINT* pin, UINT pinCount)
{	//slot/chan version
    return PpviDisconnectP(slot, pin, pinCount);
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::Disconnect (const char* name)
{	
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Disconnect (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// ConnectModulation
STISTATUS StiPpvi::ConnectModulationIncomplete(UINT slot, UINT pin, PPVI_MODULATION_SOURCE_INCOMPLETE source, PPVI_MODULATION mode)
{	//slot/chan version
    PpviConnectModulationIncomplete (slot, pin, source, mode);
    return STISTATUS_OK;
}
STISTATUS StiPpvi::ConnectModulation(UINT slot, UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode)
{	//slot/chan version
    PpviConnectModulation (slot, pin, source, mode);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::ConnectModulation (const char* name, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviConnectModulation (pinMap.GetAddress(site), pinMap.GetPin(site), source, mode));
    return status;
}
#endif
STISTATUS StiPpvi::DisconnectModulation(UINT slot, UINT pin)
{	//slot/chan version
    PpviDisconnectModulation (slot, pin);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::DisconnectModulation (const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviDisconnectModulation (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// Connect Measure Sense
STISTATUS StiPpvi::ConnectMeasureSense(UINT slot, UINT pin)
{	//slot/chan version
    PpviConnectMeasureSense (slot, pin);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::ConnectMeasureSense (const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviConnectMeasureSense (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif
STISTATUS StiPpvi::DisconnectMeasureSense(UINT slot, UINT pin)
{	//slot/chan version
    PpviDisconnectMeasureSense (slot, pin);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::DisconnectMeasureSense (const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviDisconnectMeasureSense (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// SetRelays
STISTATUS StiPpvi::SetRelays(UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_RELAY_SET set)
{	//slot/chan version
    PpviSetRelays (slot, pin, command, set);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetRelays(const char* name, PPVI_RELAY_COMMAND command, PPVI_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (SetRelays (pinMap.GetAddress(site), pinMap.GetPin(site), command, set));
    return status;
}
#endif

// ========================================================================= 
// Set Power rails.
STISTATUS StiPpvi::SetPowerRails(UINT slot, UINT pin, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail)
{	//slot/chan version
    PpviSetPowerRails (slot, pin, posRail, negRail);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetPowerRails(const char* name, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (SetPowerRails (pinMap.GetAddress(site), pinMap.GetPin(site), posRail, negRail));
    return status;
}
#endif

// ========================================================================= 
// SetModRelays
STISTATUS StiPpvi::SetModulationRelay(UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_MOD_RELAY relay)
{	//slot/chan version
    return PpviSetModulationRelay (slot, pin, command, relay);
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::SetModulationRelay(const char* name, PPVI_RELAY_COMMAND command, PPVI_MOD_RELAY relay)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PpviSetModulationRelay (pinMap.GetAddress(site), pinMap.GetPin(site), command, relay));
    return status;
}
#endif

// ========================================================================= 
// Connect Ground sense for diagnostics.
STISTATUS StiPpvi::ConnectLocalGroundSense (UINT slot, PPVI_RELAY_COMMAND command)
{
    return PpviConnectLocalGroundSense(slot, command);
}

// ========================================================================= 
// Setup the gate controls.Configure Power rails.
STISTATUS StiPpvi::PulseSetup(UINT slot, UINT pin, double gateOnTime, 
                          PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{	//slot/chan version
    PpviPulseSetup (slot, pin, gateOnTime, source, mode, line);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::PulseSetup(const char* name, double gateOnTime, 
                          PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PulseSetup (pinMap.GetAddress(site), pinMap.GetPin(site), gateOnTime, source, mode,line));
    return status;
}
STISTATUS StiPpvi::PulseSetup(const char* name, MultiSiteDouble gateOnTime, 
                          PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PulseSetup (pinMap.GetAddress(site), pinMap.GetPin(site), gateOnTime.GetValue(site), source, mode,line));
    return status;
}
#endif

// ========================================================================= 
// Watch dog reset
STISTATUS StiPpvi::ResetWatchdog(UINT slot, UINT pin)
{	//slot/chan version
    PpviResetWatchdog (slot, pin);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::ResetWatchdog(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (ResetWatchdog (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// Wait for pulse ready
STISTATUS StiPpvi::WaitForPulseReady(UINT slot, UINT pin)
{	//slot/chan version
    PpviWaitForPulseReady (slot, pin);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiPpvi::WaitForPulseReady(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (WaitForPulseReady (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// Calibration support.
STISTATUS StiPpvi::SetForceGain     (UINT slot, UINT pin, PPVI_RANGES range, double gain)   
{
    return PpviSetForceGain    (slot, pin, range, gain);
}

STISTATUS StiPpvi::SetForceOffset   (UINT slot, UINT pin, PPVI_RANGES range, double offset) 
{
    return PpviSetForceOffset  (slot, pin, range, offset);
}

STISTATUS StiPpvi::SetMeasureGain   (UINT slot, UINT pin, PPVI_RANGES range, double gain)   
{
    return PpviSetMeasureGain  (slot, pin, range, gain);
}

STISTATUS StiPpvi::SetVMeterOffset (UINT slot, UINT pin, PPVI_RANGES range, double offset) 
{
    return PpviSetVMeterOffset(slot, pin, range, offset);
}

STISTATUS StiPpvi::SetVMeterGain   (UINT slot, UINT pin, PPVI_RANGES range, double gain)   
{
    return PpviSetVMeterGain  (slot, pin, range, gain);
}

STISTATUS StiPpvi::SetMeasureOffset (UINT slot, UINT pin, PPVI_RANGES range, double offset) 
{
    return PpviSetMeasureOffset(slot, pin, range, offset);
}

STISTATUS StiPpvi::SetLowZOffset   (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset) 
{
    return PpviSetLowZOffset  (slot, pin, range, offset);
}

STISTATUS StiPpvi::SetHighZOffset   (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset) 
{
    return PpviSetHighZOffset  (slot, pin, range, offset);
}

STISTATUS StiPpvi::SetCMR (UINT slot, UINT pin, STEPREG value) 
{
    return PpviSetCMR (slot, pin, value);
}

STISTATUS StiPpvi::SetAnalogCMR (UINT slot, UINT pinHi, UINT pinLo, STEPREG value) 
{
    return PpviSetAnalogCMR (slot, pinHi, pinLo, value);
}

STISTATUS StiPpvi::SetVMeterCMR (UINT slot, UINT pinHi, UINT pinLo, STEPREG value) 
{
    return PpviSetVMeterCMR (slot, pinHi, pinLo, value);
}

STISTATUS StiPpvi::SetAnalogSpare (UINT slot, STEPREG value) 
{
    return PpviSetAnalogSpare (slot, value);
}
// ========================================================================= 
// Utilities
BOOL StiPpvi::IsRangeValid (UINT slot, PPVI_RANGES range)
{
    return PpviIsRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiPpvi::IsRangeValid (const char* name, PPVI_RANGES range)
{
   const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
   return PpviIsRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiPpvi::IsIRangeValid (UINT slot, PPVI_RANGES range)
{
    return PpviIsIRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiPpvi::IsIRangeValid (const char* name, PPVI_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return PpviIsIRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif

BOOL StiPpvi::IsVRangeValid (UINT slot, PPVI_RANGES range)
{
    return PpviIsVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiPpvi::IsVRangeValid (const char* name, PPVI_RANGES range)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return PpviIsVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif

BOOL StiPpvi::IsMVRangeValid (UINT slot, PPVI_RANGES range)
{
    return PpviIsMVRangeValid(slot, range);
}

#ifdef PINMAP_IAPI
BOOL StiPpvi::IsMVRangeValid (const char* name, PPVI_RANGES range)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return PpviIsMVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif

UINT StiPpvi::ChannelCount (UINT slot)
{
    return PpviChannelCount(slot);
}

#ifdef PINMAP_IAPI
UINT StiPpvi::ChannelCount (const char* name)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return PpviChannelCount(pinMap.GetAddress(SITE1));
}
#endif

int       StiPpvi::GetProgramedSamples (UINT slot, UINT pin)
{
    return PpviGetProgramedSamples (slot, pin);
}

#ifdef PINMAP_IAPI
int StiPpvi::GetProgramedSamples (const char* name)
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return PpviGetProgramedSamples (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1));
}
#endif

int    StiPpvi::GetFIFOCount (UINT slot, UINT chan )  // SPR114552_DROTH
{
    return ::PpviFIFOCount(slot, chan);
}

double    StiPpvi::RangeMaximum (PPVI_RANGES in) 
{
    return ::PpviGetRangeValue(in);
}

double    StiPpvi::MVRangeMaximum (PPVI_RANGES in) 
{
    return ::PpviGetMVRangeValue(in);
}

PPVI_RANGES StiPpvi::GetCurrentRange (double in) 
{
    return ::PpviFindIRangeEnum(in);
}

PPVI_RANGES StiPpvi::GetVoltageRange (double in) 
{
    return ::PpviFindVRangeEnum(in);
}

PPVI_RANGES StiPpvi::GetMeasureVoltageRange (double in) 
{
    return ::PpviFindMVRangeEnum(in);
}

PPVI_RANGES StiPpvi::GetRangeFromString (const char* rangeString) 
{
    return StiPpviBoard::RangeFromString(rangeString);
}

// Required base class overrides.
STISTATUS StiPpvi::BoardInit (UINT slot)
{
    STISTATUS status = PpviBoardInit(slot);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiPpvi::BoardInit (const char* name)
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	 STISTATUS status = PpviBoardInit(pinMap.GetAddress(SITE1));
    return status;
}
#endif
BOOL StiPpvi::SyncShadow (UINT slot)
{
    return PpviSyncShadow (slot);
}

STISTATUS StiPpvi::BoardReset (UINT slot)
{
    return PpviBoardReset(slot);
}

BOOL StiPpvi::IsPpvi (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (PpviGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}
#ifdef PINMAP_IAPI
BOOL StiPpvi::IsPpvi (const char* name)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return IsPpvi(pinMap.GetAddress(SITE1)); 
}
#endif
BOOL StiPpvi::IsThis (UINT slot)
{
    return IsPpvi(slot);
}

StiPpviBoard* StiPpvi::GetBoard (UINT slot)
{
    return PpviGetTestHeadBoard (slot);
}

PpviHardwareStatus* StiPpvi::GetHs (UINT slot)
{
    return ::PpviGetHs(slot);
}

