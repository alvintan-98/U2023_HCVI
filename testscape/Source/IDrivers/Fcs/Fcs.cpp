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

#include "StdAfx.h"
#include "Fcs.h"
#include "../IDriversRes.h"
#include "FcsIDriver.h"

#include "TraceMessage.h"

// ========================================================================= 
// SetCurrent
STISTATUS StiFcs::SetCurrent (UINT slot, UINT pin, double forceCurrent, FCS_RANGES iRange)
{	//slot/chan version
	STISTATUS status = FcsSetCurrent(slot, pin, forceCurrent, iRange);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::SetCurrent (const char* name, double forceCurrent, FCS_RANGES iRange)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent, iRange));
	return status;
}
STISTATUS StiFcs::SetCurrent (const char* name, MultiSiteDouble forceCurrent, FCS_RANGES iRange)
{	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsSetCurrent(pinMap.GetAddress(site), pinMap.GetPin(site),forceCurrent[site], iRange));
	return status;
}
#endif

// ========================================================================= 
// Shutdown Enable
STISTATUS StiFcs::ShutdownEnable (UINT slot, UINT pin, BOOL enable)
{	//slot/chan version
	STISTATUS status = FcsShutdownEnable(slot, pin, enable);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::ShutdownEnable (const char* name, BOOL enable)
{	// pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsShutdownEnable(pinMap.GetAddress(site), pinMap.GetPin(site), enable));
	return status;
}
#endif

// ========================================================================= 
// SetMeasure
STISTATUS StiFcs::SetMeasure (UINT   slot, UINT   pin, FCS_CHANNEL_MODE measureMode, FCS_RANGES measureRange)
{	//slot/chan version
	STISTATUS status = FcsSetMeasure (slot, pin, measureMode, measureRange);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::SetMeasure (const char* name, FCS_CHANNEL_MODE measureMode, FCS_RANGES measureRange)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsSetMeasure (pinMap.GetAddress(site), pinMap.GetPin(site), measureMode, measureRange));
	return status;
}
#endif

// ========================================================================= 
// MeasureSetup
STISTATUS StiFcs::MeasureSetup(UINT slot, UINT pin, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return FcsMeasureSetup (slot, pin, 0, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::MeasureSetup(const char* name, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site), 0, measureMode, samples, period, line, resetFifo));
	return status;
}
#endif
STISTATUS StiFcs::MeasureSetup(UINT slot, UINT pinHi, UINT pinLo, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//slot/chan version
    return FcsMeasureSetup (slot, pinHi, pinLo, measureMode, samples, period, line, resetFifo);
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::MeasureSetup(const char* name1, const char* name2, FCS_MEASURE_MODE measureMode, int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP_2PIN (FcsMeasureSetup (pinMap1.GetAddress(site), pinMap1.GetPin(site), pinMap2.GetPin(site), measureMode, samples, period, line, resetFifo));
	return status;
}
#endif

// ========================================================================= 
// MeasureSetup Acquire
STISTATUS StiFcs::MeasureIntoFifo(UINT slot)
{	//slot/chan version
    return FcsMeasureIntoFifo (slot);
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::MeasureIntoFifo(const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsMeasureIntoFifo (pinMap.GetAddress(site)));
	return status;
}
#endif

// ========================================================================= 
// ReadMeasured geting data type from setup.

STISTATUS StiFcs::ReadMeasured(UINT slot, double* results, int samples)
{	//slot/chan version
    return FcsReadMeasured (slot, results, samples);
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::ReadMeasured(const char* name, double *results, int samples)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsReadMeasured (pinMap.GetAddress(site), results, samples));
	return status;
}
STISTATUS StiFcs::ReadMeasured(const char* name, MultiSiteArray<double>& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsReadMeasured (pinMap.GetAddress(site), results.GetValueArray(site), results.GetSize()));
	return status;
}
#endif

// ========================================================================= 
// ReadMeasuredAverage getting data type from setup.

double StiFcs::ReadMeasuredAverage(UINT slot, int samples)
{	//slot/chan version
    return FcsReadMeasuredAverage (slot, samples);
}
#ifdef PINMAP_IAPI
double StiFcs::ReadMeasuredAverage(const char* name, int samples)
{	//pinmap single-site version
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return ReadMeasuredAverage (pinMap.GetAddress(), samples);
}
STISTATUS StiFcs::ReadMeasuredAverage(const char* name, MultiSiteDouble& results, int samples)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = FcsReadMeasuredAverage (pinMap.GetAddress(site), samples));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage Array
STISTATUS StiFcs::MeasureVoltage(UINT slot, UINT pin, double* result, FCS_RANGES measureRange, int samples, double period)
{	//slot/chan version
    STISTATUS status = FcsMeasureVoltage (slot, pin, result, measureRange, samples, period);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::MeasureVoltage(const char* name, double * results, FCS_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results, measureRange, samples, period));
    return status;
}
STISTATUS StiFcs::MeasureVoltage(const char* name, MultiSiteArray<double>& results, FCS_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    results.SetSize(samples);
    MULTISITE_LOOP (FcsMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValueArray(site), measureRange, results.GetSize(), period));
    return status;
}
#endif

// ========================================================================= 
// MeasureVoltage single point
double StiFcs::MeasureVoltage(UINT slot, UINT pin, FCS_RANGES measureRange)
{	//slot/chan version
    double value;
    FcsMeasureVoltage (slot, pin, &value, measureRange, 1, SAMPLE_PERIOD_MINIMUM);
    return value;
}
#ifdef PINMAP_IAPI
double StiFcs::MeasureVoltage(const char* name, FCS_RANGES measureRange)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (FcsMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), &result, measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return result;
}
STISTATUS StiFcs::MeasureVoltage(const char* name, MultiSiteDouble results, FCS_RANGES measureRange)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (FcsMeasureVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), results.GetValuePtr(site), measureRange, 1, SAMPLE_PERIOD_MINIMUM));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Rail
double StiFcs::MeasureRail(UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples, double period)
{	//slot/chan version
    return FcsMeasureRail (slot, pin, meterMode, samples, period);
}
#ifdef PINMAP_IAPI
double StiFcs::MeasureRail(const char* name, FCS_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = FcsMeasureRail (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return result;
}
STISTATUS StiFcs::MeasureRail(const char* name, MultiSiteDouble results, FCS_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = FcsMeasureRail (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return status;
}
#endif

double StiFcs::MeasureRailPercentage(UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples, double period)
{	//slot/chan version
    return FcsMeasureRailPercentage (slot, pin, meterMode, samples, period);
}
#ifdef PINMAP_IAPI
double StiFcs::MeasureRailPercentage(const char* name, FCS_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = FcsMeasureRailPercentage (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return result;
}
STISTATUS StiFcs::MeasureRailPercentage(const char* name, MultiSiteDouble results, FCS_CHANNEL_MODE meterMode, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = FcsMeasureRailPercentage (pinMap.GetAddress(site), pinMap.GetPin(site), meterMode, samples, period));
    return status;
}
#endif

// ========================================================================= 
// Measure Average Voltage
double StiFcs::MeasureAverageVoltage(UINT slot, UINT pin, FCS_RANGES measureRange, int samples, double period)
{	//slot/chan version
    double value = FcsMeasureAverageVoltage (slot, pin, measureRange, samples, period);
    return value;
}
#ifdef PINMAP_IAPI
double StiFcs::MeasureAverageVoltage(const char* name, FCS_RANGES measureRange, int samples, double period)
{	//pinmap single-site version
    double result;
    MULTISITE_LOOP (result = FcsMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return result;
}
STISTATUS StiFcs::MeasureAverageVoltage(const char* name, MultiSiteDouble results, FCS_RANGES measureRange, int samples, double period)
{	//pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (*(results.GetValuePtr(site)) = FcsMeasureAverageVoltage (pinMap.GetAddress(site), pinMap.GetPin(site), measureRange, samples, period));
    return status;
}
#endif

// ========================================================================= 
// ClearOverCurrentAlarms
STISTATUS StiFcs::ClearOverDriveAlarms(UINT slot)
{	//slot version
    return FcsClearOverDriveAlarms (slot);
}

STISTATUS StiFcs::ClearOverDriveAlarms()
{	//All FCSs version
    return FcsClearTesterOverDriveAlarms ();
}

#ifdef PINMAP_IAPI
STISTATUS StiFcs::ClearOverDriveAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsClearOverDriveAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// ClearGateAlarms

STISTATUS StiFcs::ClearGateAlarms(UINT slot)
{	//slot version
    return FcsClearGateAlarms (slot);
}

STISTATUS StiFcs::ClearGateAlarms()
{	//All OVIs version
    return FcsClearTesterGateAlarms ();
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::ClearGateAlarms(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsClearGateAlarms (pinMap.GetAddress(site)));
    return status;
}
#endif

// ========================================================================= 
// UnderCurrentAlarms
BOOL StiFcs::UnderCurrentAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return FcsUnderCurrentAlarms (slot, pin);
}
BOOL StiFcs::UnderCurrentAlarms(UINT slot)
{	//slot version
    return FcsAnyUnderCurrentAlarms (slot);
}
BOOL StiFcs::UnderCurrentAlarms()
{	//All FCSs version
    return FcsAnyTesterUnderCurrentAlarms ();
}
#ifdef PINMAP_IAPI
BOOL StiFcs::UnderCurrentAlarms (const char* name)
{
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return FcsUnderCurrentAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// OverCurrentAlarms
FCS_OVER_DRIVE_ALARM_STATE StiFcs::OverDriveAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return FcsOverDriveAlarms (slot, pin);
}
BOOL StiFcs::OverDriveAlarms(UINT slot)
{	//slot version
    return FcsAnyOverDriveAlarms (slot);
}
BOOL StiFcs::OverDriveAlarms()
{	//All FCSs version
    return FcsAnyTesterOverDriveAlarms ();
}
#ifdef PINMAP_IAPI
FCS_OVER_DRIVE_ALARM_STATE StiFcs::OverDriveAlarms (const char* name)
{
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return FcsOverDriveAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// GateAlarms

FCS_GATE_ALARM_STATE StiFcs::GateAlarms(UINT slot, UINT pin)
{	//slot/chan version
    return FcsGateAlarms (slot, pin);
}

BOOL StiFcs::GateAlarms(UINT slot)
{	//slot version
    return FcsAnyGateAlarms (slot);
}

BOOL StiFcs::GateAlarms()
{	//All OVIs version
    return FcsAnyTesterGateAlarms ();
}
#ifdef PINMAP_IAPI
FCS_GATE_ALARM_STATE StiFcs::GateAlarms (const char* name)
{   // Not multisite ready
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return FcsGateAlarms (pinMap.GetAddress(), pinMap.GetPin());
}
#endif

// ========================================================================= 
// IsHighPowerOn

BOOL StiFcs::IsHighPowerOn(UINT slot)
{	//slot version
    return FcsIsHighPowerOn (slot);
}

BOOL StiFcs::IsHighPowerOn()
{	//All OVIs version
    return FcsIsAllHighPowerOn ();
}
#ifdef PINMAP_IAPI
BOOL StiFcs::IsHighPowerOn (const char* name)
{   // Not MultiSite ready
    const StiPinMap& pinMap = GetPinMapList().GetPinMap (name);
    return FcsIsHighPowerOn (pinMap.GetAddress());
}
#endif

// ========================================================================= 
// GateOn

STISTATUS StiFcs::GateOn()
{	//All OVIs version
    FcsGateAllChannelsOn();
    return STISTATUS_OK;
}

STISTATUS StiFcs::GateOn(UINT slot)
{	//slot version
    for (int i = 1 ; i <= FCS_PINS ; i++)
        FcsGateOn(slot, i, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiFcs::GateOn(UINT slot, UINT pin)
{	//slot/chan version
    FcsGateOn(slot, pin, FALSE);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::GateOn(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsGateOn (pinMap.GetAddress(site), pinMap.GetPin(site), FALSE));
    return status;
}
#endif

// ========================================================================= 
// GateOff
STISTATUS StiFcs::GateOff(FCS_GATEOFF_MODE mode)
{	//ALL OVIs version
    FcsGateAllChannelsOff(mode);
    return STISTATUS_OK;
}

STISTATUS StiFcs::GateOff(UINT slot, FCS_GATEOFF_MODE mode)
{	//slot version
    for (int i = 1 ; i <= FCS_PINS ; i++)
        FcsGateOff(slot, i, mode, FALSE);
    return STISTATUS_OK;
}

STISTATUS StiFcs::GateOff(UINT slot, UINT pin, FCS_GATEOFF_MODE mode)
{	//slot/chan version
    FcsGateOff(slot, pin, mode, FALSE);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::GateOff(const char* name, FCS_GATEOFF_MODE mode)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsGateOff (pinMap.GetAddress(site), pinMap.GetPin(site), mode, FALSE));
    return status;
}
#endif

// ========================================================================= 
// IsGated

BOOL StiFcs::IsGatedOff(UINT slot, UINT pin)
{	//slot/chan version
    return FcsIsGatedOff(slot, pin);
}
#ifdef PINMAP_IAPI

BOOL StiFcs::IsGatedOff(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOff (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
 
}

STISTATUS StiFcs::IsGatedOff(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = FcsIsGatedOff (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

BOOL StiFcs::IsGatedOn(UINT slot, UINT pin)
{	//slot/chan version
    return FcsIsGatedOn(slot, pin);
}
#ifdef PINMAP_IAPI
BOOL StiFcs::IsGatedOn(const char* name)  
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
  	return (IsGatedOn (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1)));
 
}

STISTATUS StiFcs::IsGatedOn(const char* name, MultiSiteBool *msResults)
{   // One measure, multiple sites.
    STISTATUS       status = STISTATUS_OK;
    BOOL result;
	
	MULTISITE_LOOP ({result = FcsIsGatedOn (pinMap.GetAddress(site), pinMap.GetPin(site));
							msResults->SetValue(site,result);});
   return status;
}
#endif

// ========================================================================= 
// Connect
STISTATUS StiFcs::Connect(UINT slot, UINT pin, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE gate)
{	//slot/chan version
    return FcsConnect(slot, pin, mode, gate);
}
STISTATUS StiFcs::Connect(UINT* slot, UINT* pin, UINT pinCount, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE gate)
{	//slot/chan version
    return FcsConnectP(slot, pin, pinCount, mode, gate);
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::Connect (const char* name, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE gate)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Connect (pinMap.GetAddress(site), pinMap.GetPin(site), mode, gate));
    return status;
}
#endif

// ========================================================================= 
// Disconnect
STISTATUS StiFcs::Disconnect(UINT slot, UINT pin)
{	//slot/chan version
    return FcsDisconnect(slot, pin);
}
STISTATUS StiFcs::Disconnect(UINT* slot, UINT* pin, UINT pinCount)
{	//slot/chan version
    return FcsDisconnectP(slot, pin, pinCount);
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::Disconnect (const char* name)
{	
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Disconnect (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// Connect Measure Sense
STISTATUS StiFcs::ConnectMeasureSense(UINT slot, UINT pin)
{	//slot/chan version
    FcsConnectMeasureSense (slot, pin);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::ConnectMeasureSense (const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsConnectMeasureSense (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif
STISTATUS StiFcs::DisconnectMeasureSense(UINT slot, UINT pin)
{	//slot/chan version
    FcsDisconnectMeasureSense (slot, pin);
    return STISTATUS_OK;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::DisconnectMeasureSense (const char* name)
{	//pinmap all sites version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (FcsDisconnectMeasureSense (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// SetRelays
STISTATUS StiFcs::SetRelays(UINT slot, UINT pin, FCS_RELAY_COMMAND command, FCS_RELAY_SET set)
{	//slot/chan version
    FcsSetRelays (slot, pin, command, set);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiFcs::SetRelays(const char* name, FCS_RELAY_COMMAND command, FCS_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (SetRelays (pinMap.GetAddress(site), pinMap.GetPin(site), command, set));
    return status;
}
#endif

// ========================================================================= 
// SetCalRelays
STISTATUS StiFcs::SetCalRelays(UINT slot, FCS_RELAY_COMMAND command, FCS_CAL_RELAY_SET set)
{	//slot/chan version
    FcsSetCalRelays (slot, command, set);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiFcs::SetCalRelays(const char* name, FCS_RELAY_COMMAND command, FCS_CAL_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (SetCalRelays (pinMap.GetAddress(site), command, set));
    return status;
}
#endif

// ========================================================================= 
// Set Power rails.
//STISTATUS StiFcs::SetPowerRails(UINT slot, UINT pin, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail)
//{	//slot/chan version
//    FcsSetPowerRails (slot, pin, posRail, negRail);
//    return STISTATUS_OK;
//}
//
//#ifdef PINMAP_IAPI
//STISTATUS StiFcs::SetPowerRails(const char* name, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail)
//{
//    STISTATUS status = STISTATUS_OK;
//    MULTISITE_LOOP (SetPowerRails (pinMap.GetAddress(site), pinMap.GetPin(site), posRail, negRail));
//    return status;
//}
//#endif

// ========================================================================= 
// Setup the gate controls.Configure Power rails.
STISTATUS StiFcs::PulseSetup(UINT slot, UINT pin, double gateOnTime, 
                          FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{	//slot/chan version
    FcsPulseSetup (slot, pin, gateOnTime, source, mode, line);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiFcs::PulseSetup(const char* name, double gateOnTime, 
                          FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PulseSetup (pinMap.GetAddress(site), pinMap.GetPin(site), gateOnTime, source, mode,line));
    return status;
}
STISTATUS StiFcs::PulseSetup(const char* name, MultiSiteDouble gateOnTime, 
                          FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (PulseSetup (pinMap.GetAddress(site), pinMap.GetPin(site), gateOnTime.GetValue(site), source, mode,line));
    return status;
}
#endif

// ========================================================================= 
// Watch dog reset
STISTATUS StiFcs::ResetWatchdog(UINT slot, UINT pin)
{	//slot/chan version
    FcsResetWatchdog (slot, pin);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiFcs::ResetWatchdog(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (ResetWatchdog (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// Wait for pulse ready
STISTATUS StiFcs::WaitForPulseReady(UINT slot, UINT pin)
{	//slot/chan version
    FcsWaitForPulseReady (slot, pin);
    return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiFcs::WaitForPulseReady(const char* name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (WaitForPulseReady (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// ========================================================================= 
// Calibration support.
STISTATUS StiFcs::SetForceGain     (UINT slot, UINT pin, FCS_RANGES range, double gain)   
{
    return FcsSetForceGain    (slot, pin, range, gain);
}

STISTATUS StiFcs::SetForceOffset   (UINT slot, UINT pin, FCS_RANGES range, double offset) 
{
    return FcsSetForceOffset  (slot, pin, range, offset);
}

STISTATUS StiFcs::SetMeasureGain   (UINT slot, UINT pin, FCS_RANGES range, double gain)   
{
    return FcsSetMeasureGain  (slot, pin, range, gain);
}

STISTATUS StiFcs::SetMeasureOffset (UINT slot, UINT pin, FCS_RANGES range, double offset) 
{
    return FcsSetMeasureOffset(slot, pin, range, offset);
}

STISTATUS StiFcs::SetAnalogCMR (UINT slot, UINT pin, STEPREG value) 
{
    return FcsSetAnalogCMR (slot, pin, value);
}

STISTATUS StiFcs::SetAnalogSpare (UINT slot, STEPREG value) 
{
    return FcsSetAnalogSpare (slot, value);
}
// ========================================================================= 
// Utilities
BOOL StiFcs::IsRangeValid (UINT slot, FCS_RANGES range)
{
    return FcsIsRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiFcs::IsRangeValid (const char* name, FCS_RANGES range)
{
   const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
   return FcsIsRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif
BOOL StiFcs::IsIRangeValid (UINT slot, FCS_RANGES range)
{
    return FcsIsIRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiFcs::IsIRangeValid (const char* name, FCS_RANGES range)
{
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return FcsIsIRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif

BOOL StiFcs::IsVRangeValid (UINT slot, FCS_RANGES range)
{
    return FcsIsVRangeValid(slot, range);
}
#ifdef PINMAP_IAPI
BOOL StiFcs::IsVRangeValid (const char* name, FCS_RANGES range)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return FcsIsVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif

BOOL StiFcs::IsMVRangeValid (UINT slot, FCS_RANGES range)
{
    return FcsIsMVRangeValid(slot, range);
}

#ifdef PINMAP_IAPI
BOOL StiFcs::IsMVRangeValid (const char* name, FCS_RANGES range)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return FcsIsMVRangeValid(pinMap.GetAddress(SITE1), range);
}
#endif

UINT StiFcs::ChannelCount (UINT slot)
{
    return FcsChannelCount(slot);
}

#ifdef PINMAP_IAPI
UINT StiFcs::ChannelCount (const char* name)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return FcsChannelCount(pinMap.GetAddress(SITE1));
}
#endif

int       StiFcs::GetProgramedSamples (UINT slot, UINT pin)
{
    return FcsGetProgramedSamples (slot, pin);
}

#ifdef PINMAP_IAPI
int StiFcs::GetProgramedSamples (const char* name)
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	return FcsGetProgramedSamples (pinMap.GetAddress(SITE1), pinMap.GetPin(SITE1));
}
#endif

double    StiFcs::RangeMaximum (FCS_RANGES in) 
{
    return ::FcsGetRangeValue(in);
}

double    StiFcs::MVRangeMaximum (FCS_RANGES in) 
{
    return ::FcsGetMVRangeValue(in);
}

FCS_RANGES StiFcs::GetCurrentRange (double in) 
{
    return ::FcsFindIRangeEnum(in);
}

FCS_RANGES StiFcs::GetVoltageRange (double in) 
{
    return ::FcsFindVRangeEnum(in);
}

FCS_RANGES StiFcs::GetMeasureVoltageRange (double in) 
{
    return ::FcsFindMVRangeEnum(in);
}

FCS_RANGES StiFcs::GetRangeFromString (const char* rangeString) 
{
    return StiFcsBoard::RangeFromString(rangeString);
}

// Required base class overrides.
STISTATUS StiFcs::BoardInit (UINT slot)
{
    STISTATUS status = FcsBoardInit(slot);
    return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiFcs::BoardInit (const char* name)
{
   	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	 STISTATUS status = FcsBoardInit(pinMap.GetAddress(SITE1));
    return status;
}
#endif
BOOL StiFcs::SyncShadow (UINT slot)
{
    return FcsSyncShadow (slot);
}

STISTATUS StiFcs::BoardReset (UINT slot)
{
    return FcsBoardReset(slot);
}

BOOL StiFcs::IsFcs (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (FcsGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}
#ifdef PINMAP_IAPI
BOOL StiFcs::IsFcs (const char* name)
{
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    return IsFcs(pinMap.GetAddress(SITE1)); 
}
#endif
BOOL StiFcs::IsThis (UINT slot)
{
    return IsFcs(slot);
}

StiFcsBoard* StiFcs::GetBoard (UINT slot)
{
    return FcsGetTestHeadBoard (slot);
}

FcsHardwareStatus* StiFcs::GetHs (UINT slot)
{
    return ::FcsGetHs(slot);
}

