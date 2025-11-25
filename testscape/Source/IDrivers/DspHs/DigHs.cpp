/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */


#include "StdAfx.h"
#include "DigHs.h"
#include "DigHsIDriver.h"
#include "DspHsIDriver.h"
#include "../GIDrivers.h"
#include "../Sba/SbaIDriver.h"
#include "TraceMessage.h"


STISTATUS StiDigHS::BoardInit (UINT slot, BOOL initMemory)
{
    return DigHsBoardInit(slot,initMemory);
}


STISTATUS StiDigHS::BoardInit (UINT slot)
{
	return DigHsBoardInit(slot,FALSE);
}

STISTATUS StiDigHS::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    if (FPGA == 0)
        status = StiIDriver::FPGARev(slot, FPGA, name, rev);
    else if (FPGA == 1)
    {
        strcpy (name, "Waveform Memory Controller");
        ReadRegister (slot, 0x0100, &reg);
        *rev = reg;
        status = STISTATUS_OK;
    }
    return status;
}


BOOL      StiDigHS::IsDigHs (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
		if (DigHsGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}


StiTestHeadBoard* StiDigHS::GetBoard (UINT slot)
{
    return DigHsGetTestHeadBoard (slot);
}


BOOL StiDigHS::IsThis (UINT slot)
{
    return IsDigHs(slot);
}


// Connect() 
STISTATUS StiDigHS::Connect(UINT slot, UINT pin, DIGHS_CONN_TYPE connect, DIGHS_RANGE range, DIGHS_FILTER filter)
{
	return DigHsConnect(slot,pin,connect,range,filter);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::Connect(const char* name, DIGHS_CONN_TYPE connect, DIGHS_RANGE range, DIGHS_FILTER filter)
{
	// pinmap to site/chan version
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (DigHsConnect(pinMap.GetAddress(site),pinMap.GetPin(site),connect,range,filter));
	return status;
}
#endif

// SetClock()
STISTATUS StiDigHS::SetClock(UINT slot, DIGHS_CLKSEL clockSelect,double frequency)
{
	return DigHsSetClock(slot,clockSelect,frequency);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SetClock(const char* name, DIGHS_CLKSEL clockSelect,double frequency)
{
	// pinmap to site/chan version
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (DigHsSetClock(pinMap.GetAddress(site),clockSelect,frequency));
	return status;
}
#endif

// SelectClock()
STISTATUS StiDigHS::SelectClock(UINT slot, DIGHS_CLKSEL clockSelect)
{
	return DigHsSelectClock(slot,clockSelect);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SelectClock(const char* name, DIGHS_CLKSEL clockSelect)
{
	// pinmap to site/chan version
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (DigHsSelectClock(pinMap.GetAddress(site),clockSelect));
	return status;
}
#endif

// SetFilter()
STISTATUS StiDigHS::SetFilter (UINT slot, UINT pin, DIGHS_FILTER filter)
{
	return DigHsSetFilter(slot,pin,filter);
}
// SetFilter()
STISTATUS StiDigHS::SetFilter (UINT slot, UINT pin, double filter)
{
	DIGHS_FILTER filterLiteral = DIGHS_FILTER_NONE;
	if (filter <= 32.0e+006)
		filterLiteral = DIGHS_FILTER_32MHZ;
	else if (filter <= 65.0e+006)
		filterLiteral = DIGHS_FILTER_65MHZ;

	return DigHsSetFilter(slot,pin,filterLiteral);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SetFilter(const char *name,DIGHS_FILTER filter)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (DigHsSetFilter(pinMap.GetAddress(site),pinMap.GetPin(site),filter));
	return status;
}
#endif

// SetRange()
STISTATUS StiDigHS::SetRange(UINT slot, UINT pin, DIGHS_RANGE range)
{
	return DigHsSetRange(slot,pin,range);
}

STISTATUS StiDigHS::SetRange(UINT slot, UINT pin, double voltRange)
{
	DIGHS_RANGE range;

	// don't allow negative values
	if (voltRange < 0.0)
		voltRange *= -1.0;

	if (voltRange <= 62.5E-003)
		range = DIGHS_RANGE_MIN_V;
	else if (voltRange <= 250.0E-003)
		range = DIGHS_RANGE_MID_V;
	else if (voltRange <= 1.0)
		range = DIGHS_RANGE_MAX_V;
	else
		return STISTATUS_ERROR;

	return DigHsSetRange(slot,pin,range);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SetRange(const char *name,DIGHS_RANGE range)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP(DigHsSetRange(pinMap.GetAddress(site),pinMap.GetPin(site),range));
	return status;
}
STISTATUS StiDigHS::SetRange(const char *name,double voltRange)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP(SetRange(pinMap.GetAddress(site),pinMap.GetPin(site),voltRange));
	return status;
}
STISTATUS StiDigHS::SetRange(const char *name,MultiSiteDouble voltRange)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP(SetRange(pinMap.GetAddress(site),pinMap.GetPin(site),voltRange[site]));
	return status;
}

#endif


// Disconnect()
STISTATUS StiDigHS::Disconnect (UINT slot, UINT pin)
{
	return DigHsDisconnect(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::Disconnect(const char *name)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP(DigHsDisconnect(pinMap.GetAddress(site),pinMap.GetPin(site)));
	return status;
}
#endif



// TmuConnect()
STISTATUS StiDigHS::TmuConnect (UINT slot, UINT pin)
{
	return DigHsTmuConnect(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::TmuConnect(const char *name)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (DigHsTmuConnect(pinMap.GetAddress(site),pinMap.GetPin(site)));
	return status;
}
#endif

// TmuDisconnect()
STISTATUS StiDigHS::TmuDisconnect (UINT slot)
{
	return DigHsTmuDisconnect(slot);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::TmuDisconnect (const char *name)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status =DigHsTmuDisconnect(pinMap.GetAddress(site)));
	return status;
}
#endif



// SyncBusMasterEnable()
STISTATUS StiDigHS::SyncBusMasterEnable (UINT slot, UINT pin, SYNCBUS_LINE line, DIGHS_SBUS_MSTR_MODE mode)
{
	SyncBusDisconnectAllDrivers(slot, line);
	return DigHsSyncBusMasterEnable(slot,pin,line,mode);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SyncBusMasterEnable (const char *name, SYNCBUS_LINE line, DIGHS_SBUS_MSTR_MODE mode)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status =SyncBusMasterEnable(pinMap.GetAddress(site),pinMap.GetPin(site),line,mode));
	return status;
}
#endif
STISTATUS StiDigHS::SyncBusDisconnectDrive (UINT slot, unsigned short line)
{
	return DigHsSyncBusMasterDisable(slot, (SYNCBUS_LINE)line, DIGHS_MEAS_COMPLETE);
}
// SyncBusMasterDisable()
STISTATUS StiDigHS::SyncBusMasterDisable (UINT slot, SYNCBUS_LINE line,DIGHS_SBUS_MSTR_MODE mode)
{
	STISTATUS	status;
	status = DigHsSyncBusMasterDisable(slot,line,mode);
	SbaSyncBusMasterEnable(SbaSlotForCageSlot(slot),line, SBA_SS_CPU);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SyncBusMasterDisable (const char *name, SYNCBUS_LINE line, DIGHS_SBUS_MSTR_MODE mode)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status =SyncBusMasterDisable(pinMap.GetAddress(site),line,mode));
	return status;
}
#endif

STISTATUS StiDigHS::SetExternalClock(UINT slot)
{
	return (DigHsSetExternalClock(slot));
}

// Read binary data from channel(s)
STISTATUS StiDigHS::ReadBinaryData (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *chan1Data, USHORT *chan2Data)
{
	return DigHsReadBinaryData(slot,pin,startAddress,numPoints,chan1Data,chan2Data);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::ReadBinaryData (const char *name, ULONG startAddress, ULONG numPoints, USHORT *chan1Data, USHORT *chan2Data)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status =DigHsReadBinaryData(pinMap.GetAddress(site),pinMap.GetPin(site),startAddress,numPoints,chan1Data,chan2Data));
	return status;
}

#endif

// ReadWaveform()
STISTATUS StiDigHS::ReadWaveform(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, float *waveChan1, float *waveChan2)
{
	return (DigHsReadWaveform(slot,pin,startAddress,numPoints,waveChan1,waveChan2,TRUE));
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::ReadWaveform(const char *name, ULONG startAddress, ULONG numPoints,	float *waveChan1, float *waveChan2)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = DigHsReadWaveform(pinMap.GetAddress(), pinMap.GetPin(), startAddress, numPoints, waveChan1, waveChan2, TRUE);
	return status;
}

STISTATUS StiDigHS::ReadWaveform(const char *name, ULONG startAddress, ULONG numPoints, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2)
{
	// pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsReadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), startAddress, numPoints, waveChan1[site], waveChan2[site], TRUE));
    return status;
}
#endif


// LoadWaveform()
STISTATUS StiDigHS::LoadWaveform(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, float *waveChan1, float *waveChan2)
{
	return (DigHsLoadWaveform(slot,pin,startAddress,numPoints,waveChan1,waveChan2));
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::LoadWaveform(const char *name, ULONG startAddress, ULONG numPoints, float *waveChan1, float *waveChan2)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = DigHsLoadWaveform(pinMap.GetAddress(), pinMap.GetPin(), startAddress, numPoints, waveChan1, waveChan2);
	return status;
}

STISTATUS StiDigHS::LoadWaveform(const char *name, ULONG startAddress, ULONG numPoints, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2)
{
	// pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsLoadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), startAddress, numPoints, waveChan1[site], waveChan2[site]));
    return status;
}
#endif

STISTATUS StiDigHS::Trigger (UINT slot, UINT pin)
{
	return DigHsTrigger(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::Trigger(const char *name)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsTrigger (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif


STISTATUS StiDigHS::Start(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, DIGHS_TRIGGER trigger, BOOL chanBUseChanAStart)
{
	return DigHsStart(slot,pin,startAddress,numPoints,trigger,chanBUseChanAStart);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::Start(const char *name, ULONG startAddress, ULONG numPoints, DIGHS_TRIGGER trigger, BOOL chanBUseChanAStart)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsStart (pinMap.GetAddress(site), pinMap.GetPin(site),startAddress,numPoints,trigger,chanBUseChanAStart));
    return status;
}
#endif

// Set timeout value for a channel
STISTATUS StiDigHS::SetTimeout(UINT slot, UINT pin, float timeout)
{
	return DigHsSetTimeout(slot, pin, timeout);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SetTimeout(const char *name, float timeout)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsSetTimeout (pinMap.GetAddress(site), pinMap.GetPin(site), timeout));
    return status;
}
#endif

// Wait for a waveform acquisition (also incorporated in ReadWaveform())
STISTATUS StiDigHS::Wait(UINT slot, UINT pin, float time)
{
	return DigHsWait(slot,pin,time);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::Wait(const char *name, float time)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsWait (pinMap.GetAddress(site), pinMap.GetPin(site), time));
    return status;
}
#endif

// Stop a digitizer acquisition in progress
STISTATUS StiDigHS::Stop(UINT slot, UINT pin)
{
	return DigHsStop(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::Stop(const char *name)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsStop (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// Set up measurement parameters for ReadWaveform() 
STISTATUS StiDigHS::MeasureSetup (UINT slot, UINT pin, DIGHS_MEASURE_TYPE measureType, UINT bin, double clockFreq)
{
	return DigHsMeasureSetup(slot,pin,measureType,bin,clockFreq);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::MeasureSetup(const char *name, DIGHS_MEASURE_TYPE measureType, UINT bin, double clockFreq)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site),measureType,bin,clockFreq));
    return status;
}
STISTATUS StiDigHS::MeasureSetup(const char *name, DIGHS_MEASURE_TYPE measureType, MultiSiteInt bin, MultiSiteDouble clockFreq)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsMeasureSetup (pinMap.GetAddress(site), pinMap.GetPin(site),measureType,bin[site],clockFreq[site]));
    return status;
}
#endif

// Enable marker bit on channel
STISTATUS StiDigHS::EnableMarker (UINT slot, UINT pin)
{
	return DigHsEnableMarker(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::EnableMarker(const char *name)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsEnableMarker (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// Disable marker bit on channel
STISTATUS StiDigHS::DisableMarker (UINT slot, UINT pin)
{
	return DigHsDisableMarker(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::DisableMarker(const char *name)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsDisableMarker (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif


// Read marker bits from channel; pin=={1 or 2}, pin==dual not supported
STISTATUS StiDigHS::ReadMarker (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *markerArray)
{
	return DigHsReadMarker(slot,pin,startAddress,numPoints,markerArray);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::ReadMarker(const char *name, ULONG startAddress, ULONG numPoints, USHORT *markerArray)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsReadMarker (pinMap.GetAddress(site), pinMap.GetPin(site),startAddress,numPoints,markerArray));
    return status;
}
#endif


// Clear marker bit(s) on channel(n)
STISTATUS StiDigHS::ClearMarker (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints)
{
	return DigHsClearMarker(slot,pin,startAddress,numPoints);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::ClearMarker(const char *name, ULONG startAddress, ULONG numPoints)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsClearMarker (pinMap.GetAddress(site), pinMap.GetPin(site),startAddress,numPoints));
    return status;
}

STISTATUS StiDigHS::ClearMarker(const char *name, MultiSiteInt startAddress, MultiSiteInt numPoints)
{
	// pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsClearMarker (pinMap.GetAddress(site), pinMap.GetPin(site),startAddress[site],numPoints[site]));
    return status;
}
#endif


STISTATUS StiDigHS::Relay(UINT slot, BOOL open, UINT relay)
{
	return DigHsRelay(slot,open,relay);
}

STISTATUS StiDigHS::CalForceLowToGnd(UINT slot, BOOL connect)
{
	return DigHsCalForceLowToGnd(slot,connect);
}


STISTATUS StiDigHS::SetOffsetReference (UINT slot, UINT pin, DIGHS_OFFSET_TYPE offset)
{
	return DigHsSetOffsetReference(slot,pin,offset);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHS::SetOffsetReference(const char *name,DIGHS_OFFSET_TYPE offset)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (DigHsSetOffsetReference(pinMap.GetAddress(site),pinMap.GetPin(site),offset));
	return status;
}
#endif


// Enable Overrange Warning message from data acquistion, StiDigHS::Start()
void StiDigHS::EnableOverRangeWarning(UINT slot, UINT pin)
{
	DigHsEnableOverRangeWarning(slot, pin);
}
#ifdef PINMAP_IAPI
void StiDigHS::EnableOverRangeWarning(const char *name)
{
	MULTISITE_LOOP (DigHsEnableOverRangeWarning(pinMap.GetAddress(site),pinMap.GetPin(site)));
}
#endif
// Disable Overrange Warning message from data acquisition, StiDigHS::Start()
void StiDigHS::DisableOverRangeWarning(UINT slot, UINT pin)
{
	DigHsDisableOverRangeWarning(slot,pin);
}
#ifdef PINMAP_IAPI
void StiDigHS::DisableOverRangeWarning(const char *name)
{
	MULTISITE_LOOP (DigHsDisableOverRangeWarning(pinMap.GetAddress(site),pinMap.GetPin(site)));
}
#endif

// Set Fixed ADC clock source divider for 400MHz SAW Oscillator
// Valid range of values for divisor = {4 .. 32}
STISTATUS StiDigHS::SetFixedClkDivider(UINT slot, UINT divisor)
{
	return DigHsSetFixedClkDivider(slot,divisor);
}

// Get Timeout flag state
BOOL StiDigHS::GetTimeOutFlag(UINT slot, UINT pin)
{
  StiDigHsBoard *board;
  board = (StiDigHsBoard *) DigHsGetTestHeadBoard(slot);

  if (board && (pin > 0 && pin < 3))
    return board->GetTimeOutFlag(pin-1);
  return FALSE;
}

// Get Overrange flag state
BOOL StiDigHS::GetOverRangeFlag(UINT slot, UINT pin)
{
  StiDigHsBoard *board;
  board = (StiDigHsBoard *) DigHsGetTestHeadBoard(slot);

  if (board && (pin > 0 && pin < 3))
    return board->GetOverRangeFlag(pin-1);
  return FALSE;
}
