/*
 * Copyright (c) 2000-2002 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// AwgHs api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (const char *).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "AwgHs.h"
#include "../IDriversRes.h"
#include "AwgHsIDriver.h"
#include "AwgHsSupport.h"
#include "../Sba/SbaIDriver.h"

#include "TraceMessage.h"

//
// macros and constants
//



// API functions
// ========================================================================= 
// 
STISTATUS StiAwgHs::LoadWaveName (UINT   slot, UINT   pin, const char *waveName, ULONG numPoints, float *waveData1, float *waveData2)
{
	return AwgHsLoadWaveName(slot, pin, waveName, numPoints, waveData1, waveData2);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::LoadWaveName (const char* name, const char *waveName, ULONG numPoints, float *waveData1, float *waveData2)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsLoadWaveName(pinMap.GetAddress(),pinMap.GetPin(),waveName,numPoints,waveData1,waveData2);
	return status;
}
STISTATUS StiAwgHs::LoadWaveName (const char* name, const char *waveName, ULONG numPoints, MultiSiteArray<float>& waveData1, MultiSiteArray<float>& waveData2)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = AwgHsLoadWaveName(pinMap.GetAddress(site),pinMap.GetPin(site),waveName,numPoints,waveData1[site],waveData2[site]));
	return status;
}

#endif



STISTATUS StiAwgHs::LoadWaveNameBinary (UINT slot, UINT pin, const char *waveName, ULONG numPoints, USHORT *binaryData)
{
	return AwgHsLoadWaveNameBinary(slot,pin,waveName,numPoints,binaryData);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::LoadWaveNameBinary (const char* name, const char *waveName, ULONG numPoints, USHORT *binaryData)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsLoadWaveNameBinary(pinMap.GetAddress(), pinMap.GetPin(),waveName,numPoints,binaryData);
	return status;
}
STISTATUS StiAwgHs::LoadWaveNameBinary (const char* name, const char *waveName, ULONG numPoints, MultiSiteArray<USHORT>& binaryData)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = AwgHsLoadWaveNameBinary(pinMap.GetAddress(site),pinMap.GetPin(site),waveName,numPoints,binaryData[site]));
	return status;
}
#endif


STISTATUS StiAwgHs::UnloadWaveName (UINT slot, UINT pin, const char *waveName)
{
	return  AwgHsUnloadWaveName(slot,pin,waveName);
}

#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::UnloadWaveName (const char* name, const char *waveName)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsUnloadWaveName(pinMap.GetAddress(),pinMap.GetPin(),waveName);
	return status;
}

#endif

// Required base class overrides.
STISTATUS StiAwgHs::BoardInit (UINT slot)
{
    STISTATUS status = AwgHsBoardInit(slot,TRUE,FALSE);
    return status;
}

BOOL StiAwgHs::IsAwgHs (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (AwgHsGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL StiAwgHs::IsThis (UINT slot)
{
    return IsAwgHs(slot);
}

StiAwgHsBoard* StiAwgHs::GetBoard (UINT slot)
{
    return AwgHsGetTestHeadBoard (slot);
}

AwgHsHardwareStatus* StiAwgHs::GetHs (UINT slot)
{
    return ::AwgHsGetHs(slot);
}


STISTATUS StiAwgHs::BoardInit (UINT slot, BOOL initHardware, BOOL initMemory)
{
	return AwgHsBoardInit(slot,initHardware,initMemory);
}


STISTATUS StiAwgHs::LoadWaveform (UINT slot, UINT pin, ULONG address, ULONG numPoints, float *waveChan1, float *waveChan2)
{
	return AwgHsLoadWaveform(slot,pin,address,numPoints,waveChan1,waveChan2,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::LoadWaveform (const char* name, ULONG address, ULONG numPoints, float *waveChan1, float *waveChan2)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsLoadWaveform(pinMap.GetAddress(),pinMap.GetPin(),address,numPoints,waveChan1,waveChan2,FALSE);
	return status;
}

STISTATUS StiAwgHs::LoadWaveform (const char* name, ULONG address, ULONG numPoints, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = AwgHsLoadWaveform(pinMap.GetAddress(site),pinMap.GetPin(site),address, numPoints, waveChan1[site], waveChan2[site], FALSE));
	return status;
}
#endif


STISTATUS StiAwgHs::LoadWaveformBinary(UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *wave1, USHORT *wave2)
{
	return AwgHsLoadWaveformBinary(slot,pin,address,numPoints,wave1,wave2,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::LoadWaveformBinary (const char* name, ULONG address, ULONG numPoints, USHORT *waveBinary1, USHORT *waveBinary2)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsLoadWaveformBinary(pinMap.GetAddress(),pinMap.GetPin(),address,numPoints,waveBinary1,waveBinary2,FALSE);
	return status;
}
STISTATUS StiAwgHs::LoadWaveformBinary (const char* name, ULONG address, ULONG numPoints, MultiSiteArray<USHORT>& waveBinary1, MultiSiteArray<USHORT>& waveBinary2)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = AwgHsLoadWaveformBinary(pinMap.GetAddress(site),pinMap.GetPin(site),address,numPoints,waveBinary1[site],waveBinary2[site],FALSE));
	return status;
}
#endif


STISTATUS StiAwgHs::UnloadAllWaveNames (UINT slot, UINT pin)
{
	return AwgHsUnloadAllWaveNames(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::UnloadAllWaveNames	(const char* name)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsUnloadAllWaveNames(pinMap.GetAddress(),pinMap.GetPin());
	return status;
}
#endif


STISTATUS StiAwgHs::LoadMarker (UINT slot, UINT pin, const char *waveName, USHORT *mrkrArray, ULONG numPoints)
{
	return AwgHsLoadMarkerByName(slot,pin,waveName,mrkrArray,numPoints);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::LoadMarker (const char* name, const char *waveName, USHORT *mrkrArray, ULONG numPoints)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsLoadMarkerByName(pinMap.GetAddress(),pinMap.GetPin(),waveName,mrkrArray,numPoints);
	return status;
}
STISTATUS StiAwgHs::LoadMarker (const char* name, const char *waveName, MultiSiteArray<USHORT>& mrkrArray, ULONG numPoints)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = AwgHsLoadMarkerByName(pinMap.GetAddress(site),pinMap.GetPin(site),waveName,mrkrArray[site],numPoints));
	return status;
}
#endif


STISTATUS StiAwgHs::LoadMarker (UINT slot, UINT pin, ULONG address, ULONG numPoints, USHORT *mrkrArray1, USHORT *mrkrArray2)
{
	return AwgHsLoadMarker(slot,pin,address,numPoints,mrkrArray1,mrkrArray2,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::LoadMarker (const char* name, ULONG address, ULONG numPoints, USHORT *mrkrArray1, USHORT *mrkrArray2)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsLoadMarker(pinMap.GetAddress(),pinMap.GetPin(),address,numPoints,mrkrArray1,mrkrArray2,FALSE);
	return status;
}
STISTATUS StiAwgHs::LoadMarker (const char* name, ULONG address, ULONG numPoints, MultiSiteArray<USHORT>& mrkrArray1, MultiSiteArray<USHORT>& mrkrArray2)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = AwgHsLoadMarker(pinMap.GetAddress(site),pinMap.GetPin(site),address,numPoints,mrkrArray1[site],mrkrArray2[site],FALSE));
	return status;
}
#endif

STISTATUS StiAwgHs::SetMarker (UINT slot, UINT pin, const char *waveName)
{
	return AwgHsSetMarkerByName(slot,pin,waveName,1);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetMarker (const char* name, const char *waveName)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetMarkerByName(pinMap.GetAddress(),pinMap.GetPin(),waveName,1);
	return status;
}
#endif

STISTATUS StiAwgHs::SetMarker (UINT slot, UINT pin, ULONG address, ULONG numPoints)
{
	return AwgHsSetMarker(slot,pin,address,numPoints,1,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetMarker (const char* name, ULONG address, ULONG numPoints)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetMarker(pinMap.GetAddress(),pinMap.GetPin(),address,numPoints,1,FALSE);
	return status;
}
#endif

STISTATUS StiAwgHs::ClearMarker	(UINT slot, UINT pin, const char *waveName)
{
	return AwgHsSetMarkerByName(slot,pin,waveName,0);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::ClearMarker	(const char* name, const char *waveName)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetMarkerByName(pinMap.GetAddress(),pinMap.GetPin(),waveName,0);
	return status;

}
#endif

STISTATUS StiAwgHs::ClearMarker	(UINT slot, UINT pin, ULONG address, ULONG numPoints)
{
	return AwgHsSetMarker(slot,pin,address,numPoints,0,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::ClearMarker (const char* name, ULONG address, ULONG numPoints)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetMarker(pinMap.GetAddress(),pinMap.GetPin(),address,numPoints,0,FALSE);
	return status;

}
#endif

STISTATUS StiAwgHs::Connect (UINT slot, UINT pin, AWGHS_CONN_TYPE connection, AWGHS_RANGE range, AWGHS_FILTER filter)
{
	return AwgHsConnect(slot,pin,connection,range,filter);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::Connect (const char* name, AWGHS_CONN_TYPE connection, AWGHS_RANGE range, AWGHS_FILTER filter)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsConnect(pinMap.GetAddress(),pinMap.GetPin(),connection,range,filter);
	return status;
}
#endif

STISTATUS StiAwgHs::Connect (UINT slot, UINT pin, AWGHS_CONN_TYPE connection)//Set analog connection for current range, filter and offset settings
{
	return AwgHsConnect(slot,pin,connection,AWGHS_RANGE_NO_CHANGE,AWGHS_FILTER_NO_CHANGE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::Connect (const char* name, AWGHS_CONN_TYPE connection)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsConnect(pinMap.GetAddress(),pinMap.GetPin(),connection,AWGHS_RANGE_NO_CHANGE,AWGHS_FILTER_NO_CHANGE);
	return status;
}
#endif

STISTATUS StiAwgHs::SetRange (UINT slot, UINT pin, AWGHS_RANGE range)
{
	return AwgHsSetRange(slot,pin,range,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetRange (const char* name, AWGHS_RANGE range)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetRange(pinMap.GetAddress(),pinMap.GetPin(),range,FALSE);
	return status;
}
#endif


STISTATUS StiAwgHs::SetRange (UINT slot, UINT pin, double range)
{
	if (range < 0.0)
		range *= -1.0;

	if (range > 0.250)
		return AwgHsSetRange(slot,pin,AWGHS_RANGE_1V,FALSE);
	else
		return AwgHsSetRange(slot,pin,AWGHS_RANGE_250MV,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetRange (const char* name, double range)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = SetRange(pinMap.GetAddress(),pinMap.GetPin(),range);
	return status;
}
#endif


STISTATUS StiAwgHs::SetFilter (UINT slot, UINT pin, AWGHS_FILTER filter)
{
	return AwgHsSetFilter(slot,pin,filter,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetFilter (const char* name, AWGHS_FILTER filter)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetFilter(pinMap.GetAddress(),pinMap.GetPin(),filter,FALSE);
	return status;
}
#endif


STISTATUS StiAwgHs::SetFilter (UINT slot, UINT pin, double filter)
{
	if (filter < 0.0)
		filter *= -1.0;

	if (filter > 22.0e+6)
		return AwgHsSetFilter(slot,pin,AWGHS_FILTER_WIDEBAND,FALSE);
	else if (filter > 10.0e+6)
		return AwgHsSetFilter(slot,pin,AWGHS_FILTER_22MHZ,FALSE);
	else
		return AwgHsSetFilter(slot,pin,AWGHS_FILTER_10MHZ,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetFilter (const char* name, double filter)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = SetFilter(pinMap.GetAddress(),pinMap.GetPin(),filter);
	return status;
}
#endif


STISTATUS StiAwgHs::SetGain (UINT slot, UINT pin, float factor)
{
	return AwgHsSetGain(slot,pin,factor);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetGain (const char* name, float factor)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetGain(pinMap.GetAddress(),pinMap.GetPin(),factor);
	return status;
}
#endif

STISTATUS StiAwgHs::SetOffsetReference (UINT slot, UINT pin, AWGHS_OFFSET_REF offset)
{
	return AwgHsSetOffsetReference(slot,pin,offset,FALSE);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetOffsetReference (const char* name, AWGHS_OFFSET_REF offset)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetOffsetReference(pinMap.GetAddress(),pinMap.GetPin(),offset,FALSE);
	return status;
}
#endif

STISTATUS StiAwgHs::SetOffset (UINT slot, UINT pin, float voltage)
{
	return AwgHsSetOffset(slot,pin,voltage);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SetOffset (const char* name, float voltage)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsSetOffset(pinMap.GetAddress(),pinMap.GetPin(),voltage);
	return status;
}
#endif

STISTATUS StiAwgHs::SetDcOutput (UINT slot, UINT pin, float voltage)
{
	return AwgHsSetDcOutput(slot,pin,voltage,FALSE);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::Disconnect (UINT slot, UINT pin)
{
	return AwgHsDisconnect(slot,pin);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::SetClock (UINT slot, AWGHS_CLKSEL clockSelect, double frequency)
{
	return AwgHsSetClock(slot,clockSelect,frequency);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::SelectClock (UINT slot, AWGHS_CLKSEL clockSelect)
{
	return AwgHsSelectClock(slot,clockSelect);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::StartWaveName (UINT slot, UINT pin, const char *waveName, USHORT loopCount, AWGHS_TRIGGER trigger)
{
	// start waveform by name, offset and numPoints == 0 to indicate default conditions
	return AwgHsStartByName(slot,pin,waveName,0,0,loopCount,trigger);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::StartWaveName (UINT slot, UINT pin, const char *waveName, ULONG offset, ULONG numPoints, USHORT loopCount, AWGHS_TRIGGER trigger)
{
	// allow user specific control over waveform playback
	return AwgHsStartByName(slot,pin,waveName,numPoints,offset,loopCount,trigger);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::Start (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT loopCount, AWGHS_TRIGGER trigger)
{
	return AwgHsStart(slot,pin,startAddress,numPoints,loopCount,trigger,FALSE);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::Trigger (UINT slot, UINT pin, AWGHS_TRIGGER trigger, USHORT listLoopCount, AWGHS_TRIGGER replayTrigger, BOOL dualTrigger)
{
	return AwgHsTrigger(slot,pin,trigger,listLoopCount, replayTrigger, dualTrigger);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::Wait (UINT slot, UINT pin, double timeOut)
{
	return AwgHsWait(slot,pin,timeOut);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::Stop (UINT slot, UINT pin)
{
	return AwgHsStop(slot,pin,FALSE);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::SyncBusMasterEnable (UINT slot,UINT pin, SYNCBUS_LINE line, AWGHS_SBUS_MSTR mode)
{
	STISTATUS	sbaStatus,
				awgHsStatus;

	sbaStatus = SyncBusDisconnectAllDrivers (slot, line);
	//sbaStatus = SbaSyncBusMasterDisable(SbaSlotForCageSlot(slot),line);
	//spr 117709
	sbaStatus = SbaSyncBusSlaveEnable(SbaSlotForCageSlot(slot),line);
	awgHsStatus = AwgHsSyncBusMasterEnable(slot,pin,line,mode);
	
	if (sbaStatus != STISTATUS_OK)
		return sbaStatus;

	return awgHsStatus;
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SyncBusMasterEnable	(const char* name, SYNCBUS_LINE line, AWGHS_SBUS_MSTR mode)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = SyncBusMasterEnable(pinMap.GetAddress(site),pinMap.GetPin(site),line,mode));
	return status;
}
#endif


STISTATUS StiAwgHs::SyncBusMasterDisable (UINT slot,UINT pin, SYNCBUS_LINE line)
{
	STISTATUS	sbaStatus,
				awgHsStatus;

	awgHsStatus = AwgHsSyncBusMasterDisable(slot,pin,line);
	sbaStatus = SbaSyncBusMasterEnable(SbaSlotForCageSlot(slot), line, SBA_SS_CPU);

	if (sbaStatus != STISTATUS_OK)
		return sbaStatus;

	return awgHsStatus;
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::SyncBusMasterDisable	(const char* name, SYNCBUS_LINE line)
{
	STISTATUS status = STISTATUS_OK;
	MULTISITE_LOOP (status = SyncBusMasterDisable(pinMap.GetAddress(site),pinMap.GetPin(site),line));
	return status;
}
#endif

STISTATUS StiAwgHs::SyncBusDrive (UINT slot, unsigned short line)
{
	SyncBusDisconnectAllDrivers (slot, line);
	AhsSyncBusDirectionControl(slot, line, DRIVE, ENABLE);
	return STISTATUS_OK;
}
STISTATUS StiAwgHs::SyncBusDisconnectDrive (UINT slot, unsigned short line)
{
	AhsSyncBusDirectionControl(slot, line, DRIVE, DISABLE);
	return STISTATUS_OK;	
}

STISTATUS StiAwgHs::SyncBusDisconnectReceive (UINT slot, unsigned short line)
{
	AhsSyncBusDirectionControl(slot, line, RECEIVE, DISABLE);
	return STISTATUS_OK;	
}

STISTATUS StiAwgHs::SyncBusReceive (UINT slot, unsigned short line)
{
	AhsSyncBusDirectionControl(slot, line, RECEIVE, ENABLE);
	return STISTATUS_OK;	
}

STISTATUS StiAwgHs::EnableMarker (UINT slot, UINT pin)
{
	return AwgHsEnableMarker(slot,pin,FALSE);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::DisableMarker (UINT slot, UINT pin)
{
	return AwgHsDisableMarker(slot,pin,FALSE);
}
#ifdef PINMAP_IAPI
#endif

STISTATUS StiAwgHs::AddToList (UINT slot, UINT pin, const char *waveName, USHORT loopCount, AWGHS_TRIGGER trigger, AWGHS_LIST function)
{
	// This function will load necessary operational parameters to the FPGA stack list 
	// associated with the waveName as it resides in memory.
	return AwgHsAddToList(slot,pin,waveName,loopCount,trigger,function);
}
#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::AddToList (const char* name, const char *waveName, USHORT loopCount, AWGHS_TRIGGER trigger, AWGHS_LIST function)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsAddToList(pinMap.GetAddress(),pinMap.GetPin(),waveName,loopCount,trigger,function);
	return status;
}
#endif

STISTATUS StiAwgHs::ResetList (UINT slot, UINT pin)
{
	// This function will reset the Waveform List Stack 
	 AwgHsResetListStack(slot,pin);
     return STISTATUS_OK;
}

#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::ResetList (const char* name)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	ResetList(pinMap.GetAddress(),pinMap.GetPin());
	return status;
}
#endif

STISTATUS StiAwgHs::CalAdjustWaveform (UINT slot, UINT pin, float *src, float *dest, signed int  size, float gain, AWGHS_RANGE range, AWGHS_FILTER filter)
{
	return AwgHsCalAdjustWaveform(slot,pin,src,dest,size,gain,range,filter);
}

STISTATUS StiAwgHs::CalAdjustWaveform (UINT slot, UINT pin, float *src, float *dest, signed int  size, float gain, float range, float filter)
{
	AWGHS_FILTER filterLiteral;
	AWGHS_RANGE  rangeLiteral;

	if (filter < 0.0f)
		filter *= -1.0f;
	if (range < 0.0f)
		range *= -1.0f;

	if (filter > 22.0e+6)
		filterLiteral = AWGHS_FILTER_WIDEBAND;
	else if (filter > 10.0e+6)
		filterLiteral = AWGHS_FILTER_22MHZ;
	else
		filterLiteral = AWGHS_FILTER_10MHZ;

	if (range > 250.0E-003)
		rangeLiteral = AWGHS_RANGE_1V;
	else
		rangeLiteral = AWGHS_RANGE_250MV;
		
	return AwgHsCalAdjustWaveform(slot,pin,src,dest,size,gain,rangeLiteral,filterLiteral);
}

#ifdef PINMAP_IAPI
STISTATUS StiAwgHs::CalAdjustWaveform (const char* name, float *src, float *dest, signed int  size, float gain, AWGHS_RANGE range, AWGHS_FILTER filter)
{
	// pinmap single-site version
	STISTATUS status = STISTATUS_OK;
	const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
	status = AwgHsCalAdjustWaveform(pinMap.GetAddress(),pinMap.GetPin(),src,dest,size,gain,range,filter);
	return status;
}
#endif

STISTATUS StiAwgHs::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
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
