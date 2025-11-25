/*
n * Copyright (c) 2005 LTX Corp.
 * All Rights Reserved
 */
#include "DigHsb.h"
#include "DigHsbIDriver.h"


STISTATUS StiDigHsb::BoardInit (UINT slot, BOOL initFirmware)
{
    return DigHsbBoardInit(slot,initFirmware);
}


STISTATUS StiDigHsb::BoardInit (UINT slot)
{
    return DigHsbBoardInit(slot,TRUE);
}


BOOL StiDigHsb::IsBusy (UINT slot, UINT pin)
{
    return DigHsbIsBusy(slot, pin);
}

STISTATUS StiDigHsb::FPGARev (UINT slot, UINT FPGA, char* name, int* rev)
{
    STISTATUS status = STISTATUS_ERROR;
    *name = '\0';
    *rev = -1;
    STEPREG reg;
    USHORT offset = 0;
    if(FPGA == 0)
        status = StiIDriver::FPGARev(slot, 0, name, rev);
    else if(FPGA == 1 || FPGA == 2)
    {
        status = StiIDriver::FPGARev(slot, 0, name, rev);
        if(status == STISTATUS_OK)
        {        
            if(*rev >= 40)
                offset = DIGHSB_CPLD_NEW_FW_OFFSET; 
            if (FPGA == 1)
            {
                strcpy (name, "CPLD1");
                ReadRegister (slot, DIGHSB_CPLD1_FW_VER + offset, &reg);
            }
            else if (FPGA == 2)
            {
                strcpy (name, "CPLD2");
                ReadRegister (slot, DIGHSB_CPLD2_FW_VER + offset, &reg);
            }
            *rev = reg;
        }
    }
    return status;
}


BOOL      StiDigHsb::IsDigHsb (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (DigHsbGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}


StiDigHsbBoard* StiDigHsb::GetBoard (UINT slot)
{
    return DigHsbGetTestHeadBoard (slot);
}


BOOL StiDigHsb::IsThis (UINT slot)
{
    return IsDigHsb(slot);
}


// Connect() 
STISTATUS StiDigHsb::Connect(UINT slot, UINT pin, DIGHSB_CONN_TYPE connect, DIGHSB_RANGE range, DIGHSB_FILTER filter, BOOL external_offset)
{
    return DigHsbConnect(slot,pin,connect,range,filter, external_offset);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::Connect(const char* name, DIGHSB_CONN_TYPE connect, DIGHSB_RANGE range, DIGHSB_FILTER filter, BOOL external_offset)
{
    // pinmap to site/chan version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Connect(pinMap.GetAddress(site),pinMap.GetPin(site),connect,range,filter, external_offset));
    return status;
}
#endif

#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::Connect(const char* name, DIGHSB_CONN_TYPE connect, float range, DIGHSB_FILTER filter, BOOL external_offset)
{
    // pinmap to site/chan version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (Connect(pinMap.GetAddress(site),pinMap.GetPin(site),connect,range,filter, external_offset));
    return status;
}
#endif

// ConnectSyncTrigger() 
STISTATUS StiDigHsb::ConnectSyncTrigger(UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon, SYNCBUS_LINE syncLine)
{
    return DigHsbConnectSyncTrigger(slot,pin, syncCon,syncLine);
}
// ConnectSyncTrigger() 
STISTATUS StiDigHsb::DisconnectSyncTrigger(UINT slot, UINT pin, DIGHSB_SYNC_CONNECT syncCon)
{
    return DigHsbDisconnectSyncTrigger(slot,pin,syncCon);
}

STISTATUS StiDigHsb::ConnectOffsetDacABus (UINT slot, UINT pin)
{
    return DigHsbConnectOffsetDacABus(slot,pin);
}
STISTATUS StiDigHsb::DisconnectOffsetDacABus (UINT slot, UINT pin)
{
    return DigHsbDisconnectOffsetDacABus(slot,pin);
}

STISTATUS StiDigHsb::DefineWaveform(UINT slot, UINT pin, const char *waveName, ULONG startAddress, ULONG numPoints, USHORT loops/*, USHORT utpAverage*/,BOOL sixteenBits)
{
    return DigHsbDefineWaveform(slot, pin, waveName, startAddress, numPoints, loops/*, utpAverage*/,sixteenBits);
}

// SetClock()
STISTATUS StiDigHsb::SetClock(UINT slot, DIGHSB_CLKSEL clockSelect,double frequency)
{
    return DigHsbSetClock(slot,clockSelect,frequency);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SetClock(const char* name, DIGHSB_CLKSEL clockSelect,double frequency)
{
    // pinmap to site/chan version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (DigHsbSetClock(pinMap.GetAddress(site),clockSelect,frequency));
    return status;
}
#endif
STISTATUS StiDigHsb::SetSampleRate (UINT slot, DIGHSB_CLKSEL clockSelect, double frequency)
{
	return DigHsbSetSampleRate(slot,clockSelect,frequency);
}
STISTATUS StiDigHsb::SetLoFrequency (UINT slot, UINT pin, double lo_freq, double adc_rate)
{
	return DigHsbSetLoFrequency(slot,pin,lo_freq, adc_rate);
}
STISTATUS StiDigHsb::EnableDDC (UINT slot, UINT pin)
{
        return DigHsbEnableDDC (slot, pin);
}
STISTATUS StiDigHsb::DisableDDC (UINT slot, UINT pin)
{
        return DigHsbDisableDDC (slot, pin);
}
STISTATUS StiDigHsb::EnableBurstRead (UINT slot, UINT pin)
{
        return DigHsbEnableBurstRead (slot, pin);
}
STISTATUS StiDigHsb::DisableBurstRead (UINT slot, UINT pin)
{
        return DigHsbDisableBurstRead (slot, pin);
}
STISTATUS StiDigHsb::EnableUTPTestMode (UINT slot, UINT pin)
{
        return DigHsbEnableUTPTestMode (slot, pin);
}
STISTATUS StiDigHsb::DisableUTPTestMode (UINT slot, UINT pin)
{
        return DigHsbDisableUTPTestMode (slot, pin);
}
STISTATUS StiDigHsb::SetDecimationRatio(UINT slot, UINT pin, ULONG k)
{
        return DigHsbSetDecimationRatio(slot, pin, k);
}
STISTATUS StiDigHsb::EnablePointClockDivider(UINT slot, UINT pin)
{
        return DigHsbEnablePointClockDivider(slot, pin);
}
STISTATUS StiDigHsb::DisablePointClockDivider(UINT slot, UINT pin)
{
        return DigHsbDisablePointClockDivider(slot, pin);
}
// SelectClock()
STISTATUS StiDigHsb::SelectClock(UINT slot, DIGHSB_CLKSEL clockSelect)
{
    return DigHsbSelectClock(slot,clockSelect);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SelectClock(const char* name, DIGHSB_CLKSEL clockSelect)
{
    // pinmap to site/chan version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (DigHsbSelectClock(pinMap.GetAddress(site),clockSelect));
    return status;
}
#endif

// SetFilter()
STISTATUS StiDigHsb::SetFilter (UINT slot, UINT pin, DIGHSB_FILTER filter)
{
    return DigHsbSetFilter(slot,pin,filter);
}
// SetFilter()
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SetFilter(const char *name,DIGHSB_FILTER filter)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (DigHsbSetFilter(pinMap.GetAddress(site),pinMap.GetPin(site),filter));
    return status;
}
#endif

// SetRange()
STISTATUS StiDigHsb::SetRange(UINT slot, UINT pin, DIGHSB_RANGE range)
{
    return DigHsbSetRange(slot,pin,range);
}

STISTATUS StiDigHsb::SetRange(UINT slot, UINT pin, double voltRange)
{
    DIGHSB_RANGE range;

    // don't allow negative values
    if (voltRange < 0.0)
        voltRange *= -1.0;

    if (voltRange <= 75e-3)
        range = DIGHSB_RANGE_75MV;  // 0dB atten X16 gain
    else if (voltRange <= 100e-3)
        range = DIGHSB_RANGE_100MV; // 3dB  X16
    else if (voltRange <= 150e-3)
        range = DIGHSB_RANGE_150MV; // 6dB  X16
    else if (voltRange <= 200e-3)
        range = DIGHSB_RANGE_200MV; // 9dB  X16
    else if (voltRange <= 310e-3)
        range = DIGHSB_RANGE_310MV; // 0dB  X4
    else if (voltRange <= 400e-3)
        range = DIGHSB_RANGE_400MV; // 3dB  X4
    else if (voltRange <= 625e-3)
        range = DIGHSB_RANGE_625MV; // 6dB  X4
    else if (voltRange <= 875e-3)
        range = DIGHSB_RANGE_875MV; // 9dB  X4
    else if (voltRange <= 1.25)
        range = DIGHSB_RANGE_1_25V; // 0dB  X1
    else if (voltRange <= 1.75)
        range = DIGHSB_RANGE_1_75V; // 3dB  X1
    else if (voltRange <= 2.5)
        range = DIGHSB_RANGE_2_5V;  // 6dB  X1
    else if (voltRange <= 3.5)
        range = DIGHSB_RANGE_3_5V;  // 9dB  X1
    else if (voltRange <= 5.0)
        range = DIGHSB_RANGE_5V;    // 12dB atten X1 Gain
    else
        return STISTATUS_ERROR;

    return DigHsbSetRange(slot,pin,range);
   
}

double StiDigHsb::GetActualRange(double voltRange)
{
    // don't allow negative values
    if (voltRange < 0.0)
        voltRange *= -1.0;

    if (voltRange <= 75e-3)
        return 75e-3;  // 0dB atten X16 gain
    else if (voltRange <= 100e-3)
        return 100e-3; // 3dB  X16
    else if (voltRange <= 150e-3)
        return 150e-3; // 6dB  X16
    else if (voltRange <= 200e-3)
        return 200e-3; // 9dB  X16
    else if (voltRange <= 310e-3)
        return 310e-3; // 0dB  X4
    else if (voltRange <= 400e-3)
        return 400e-3; // 3dB  X4
    else if (voltRange <= 625e-3)
        return 625e-3; // 6dB  X4
    else if (voltRange <= 875e-3)
        return 875e-3; // 9dB  X4
    else if (voltRange <= 1.25)
        return 1.25; // 0dB  X1
    else if (voltRange <= 1.75)
        return 1.75; // 3dB  X1
    else if (voltRange <= 2.5)
        return 2.5;  // 6dB  X1
    else if (voltRange <= 3.5)
        return 3.5;  // 9dB  X1
    else 
        return 5.0;    // 12dB atten X1 Gain
}

#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SetRange(const char *name,DIGHSB_RANGE range)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP(DigHsbSetRange(pinMap.GetAddress(site),pinMap.GetPin(site),range));
    return status;
}
STISTATUS StiDigHsb::SetRange(const char *name,double voltRange)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP(SetRange(pinMap.GetAddress(site),pinMap.GetPin(site),voltRange));
    return status;
}
STISTATUS StiDigHsb::SetRange(const char *name,MultiSiteDouble voltRange)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP(SetRange(pinMap.GetAddress(site),pinMap.GetPin(site),voltRange[site]));
    return status;
}

#endif


// Disconnect()
STISTATUS StiDigHsb::Disconnect (UINT slot, UINT pin, BOOL keepOffsetMode )
{
    return DigHsbDisconnect(slot,pin, keepOffsetMode );
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::Disconnect(const char *name)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP(DigHsbDisconnect(pinMap.GetAddress(site),pinMap.GetPin(site)));
    return status;
}
#endif


STISTATUS StiDigHsb::SyncBusDisconnectDrive (UINT slot, unsigned short line) 
{
    return  DigHsbSyncBusMasterDisable(slot,(SYNCBUS_LINE)line,DIGHSB_MEAS_COMPLETE);
}

// SyncBusMasterEnable()
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SyncBusMasterEnable (const char *name, SYNCBUS_LINE line, DIGHSB_SBUS_MSTR_MODE mode)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (status =SyncBusMasterEnable(pinMap.GetAddress(site),pinMap.GetPin(site),line,mode));
    return status;
}
#endif

#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SyncBusMasterDisable (const char *name, SYNCBUS_LINE line, DIGHSB_SBUS_MSTR_MODE mode)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (status =SyncBusMasterDisable(pinMap.GetAddress(site),line,mode));
    return status;
}
#endif

// ReadWaveform()
STISTATUS StiDigHsb::ReadWaveform(UINT slot, UINT pin, const char *waveName, float  *waveChan1, float  *waveChan2, ULONG pointCount, ULONG offset, BOOL sixteenBits)
{
    return DigHsbReadWaveform      (slot,pin,waveName,waveChan1,waveChan2,pointCount,offset, sixteenBits);
}
STISTATUS StiDigHsb::ReadWaveform(UINT slot, UINT pin, const char *waveName, double *waveChan1, double *waveChan2, ULONG pointCount, ULONG offset, BOOL sixteenBits)
{
    return DigHsbReadWaveformDouble (slot,pin,waveName,waveChan1,waveChan2,pointCount,offset, sixteenBits);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::ReadWaveform(const char *name, const char *waveName, float *waveChan1, float *waveChan2, ULONG count, ULONG offset, BOOL sixteenBits)
{
    // pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    status = DigHsbReadWaveform(pinMap.GetAddress(), pinMap.GetPin(), waveName, waveChan1, waveChan2, count, offset, sixteenBits);
    return status;
}

STISTATUS StiDigHsb::ReadWaveform(const char *name, const char *waveName, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2, ULONG count, ULONG offset, BOOL sixteenBits)
{
    // pinmap multi-site version
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbReadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), waveName, waveChan1[site], waveChan2[site], count, offset, sixteenBits));
    return status;
}
#endif

STISTATUS StiDigHsb::ReadBinary16BitData (UINT slot, UINT pin, const char *waveName, USHORT *chan1Data, USHORT *chan2Data, ULONG pointCount, ULONG offset)
{
    return DigHsbReadBinary16BitData(slot,pin,waveName,chan1Data,chan2Data, pointCount, offset);
}
STISTATUS StiDigHsb::ReadBinary16BitDataByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, USHORT *waveArray, BOOL complex)
{
    return DigHsbReadBinary16BitDataByAddress(slot, pin, startAddress, numPoints, waveArray, complex);
}

STISTATUS StiDigHsb::ReadBinary32BitDataByAddress (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, ULONG *waveArray, BOOL complex)
{
    return DigHsbReadBinary32BitDataByAddress(slot, pin, startAddress, numPoints, waveArray, complex);
}

// LoadWaveform()
STISTATUS StiDigHsb::LoadWaveform(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, float *waveChan1, float *waveChan2)
{
    return (DigHsbLoadWaveform(slot,pin,startAddress,numPoints,complex,waveChan1,waveChan2));
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::LoadWaveform(const char *name, ULONG startAddress, ULONG numPoints, BOOL complex, float *waveChan1, float *waveChan2)
{
    // pinmap single-site version
    STISTATUS status = STISTATUS_OK;
    const StiPinMap& pinMap = GetPinMapList().GetPinMap(name);
    status = DigHsbLoadWaveform(pinMap.GetAddress(), pinMap.GetPin(), startAddress, numPoints, complex, waveChan1, waveChan2);
    return status;
}

STISTATUS StiDigHsb::LoadWaveform(const char *name, ULONG startAddress, ULONG numPoints, BOOL complex, MultiSiteArray<float>& waveChan1, MultiSiteArray<float>& waveChan2)
{
    // pinmap multi-site version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbLoadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), startAddress, numPoints, complex, waveChan1[site], waveChan2[site]));
    return status;
}
#endif

STISTATUS StiDigHsb::Start(UINT slot, UINT pin, const char *waveName, BOOL triggered, BOOL singlestep, USHORT utpAverage, BOOL dualSync )
{
    return DigHsbStart(slot, pin, waveName, triggered, singlestep, utpAverage, dualSync );
}

STISTATUS StiDigHsb::Start(UINT slot, UINT pin, const char *waveName1, USHORT utpAverage1, const char *waveName2, USHORT utpAverage2, BOOL triggered, BOOL singlestep,  BOOL dualSync )
{
    return DigHsbDualStart(slot, pin, waveName1, utpAverage1, waveName2, utpAverage2, triggered, singlestep, dualSync );
}


#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::Start(const char *name, const char *waveName, BOOL triggered, BOOL singlestep, USHORT utpAverage, BOOL dualSync )
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbStart (pinMap.GetAddress(site), pinMap.GetPin(site), waveName, triggered, singlestep, utpAverage, dualSync ));
    return status;
}
#endif


// Wait for a waveform acquisition (also incorporated in ReadWaveform())
STISTATUS StiDigHsb::Wait(UINT slot, UINT pin, float timeOut)
{
    return DigHsbWait(slot,pin, timeOut);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::Wait(const char *name, float timeOut)
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbWait (pinMap.GetAddress(site), pinMap.GetPin(site), timeOut));
    return status;
}
#endif

// Stop a digitizer acquisition in progress
STISTATUS StiDigHsb::Stop(UINT slot, UINT pin, BOOL triggered)
{
    return DigHsbStop(slot,pin,triggered);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::Stop(const char *name, BOOL triggered)
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbStop (pinMap.GetAddress(site), pinMap.GetPin(site),triggered));
    return status;
}
#endif

// Enable marker bit on channel
STISTATUS StiDigHsb::EnableMarker (UINT slot, UINT pin)
{
    return DigHsbEnableMarker(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::EnableMarker(const char *name)
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbEnableMarker (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

// Disable marker bit on channel
STISTATUS StiDigHsb::DisableMarker (UINT slot, UINT pin)
{
    return DigHsbDisableMarker(slot,pin);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::DisableMarker(const char *name)
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbDisableMarker (pinMap.GetAddress(site), pinMap.GetPin(site)));
    return status;
}
#endif

STISTATUS StiDigHsb::ReadMarkerCount(UINT slot, UINT pin, USHORT *markerCount)
{
    return DigHsbReadMarkerCount(slot, pin, markerCount);
}
// Read marker bits from channel; pin=={1 or 2}, pin==dual not supported
STISTATUS StiDigHsb::ReadMarkers (UINT slot, UINT pin, ULONG *markerArray)
{
    return DigHsbReadMarkers(slot,pin,markerArray);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::ReadMarkers(const char *name, ULONG *markerArray)
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbReadMarkers (pinMap.GetAddress(site), pinMap.GetPin(site),markerArray));
    return status;
}
#endif


// Clear marker bit(s) on channel(n)
STISTATUS StiDigHsb::ClearMarker (UINT slot, UINT pin, ULONG startAddress, ULONG numPoints)
{
    return DigHsbClearMarker(slot,pin,startAddress,numPoints);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::ClearMarker(const char *name, ULONG startAddress, ULONG numPoints)
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbClearMarker (pinMap.GetAddress(site), pinMap.GetPin(site),startAddress,numPoints));
    return status;
}

STISTATUS StiDigHsb::ClearMarker(const char *name, MultiSiteInt startAddress, MultiSiteInt numPoints)
{
    // pinmap version
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (status = DigHsbClearMarker (pinMap.GetAddress(site), pinMap.GetPin(site),startAddress[site],numPoints[site]));
    return status;
}
#endif


/* no need ???
STISTATUS StiDigHsb::Relay(UINT slot, BOOL open, UINT relay)
{
    return DigHsbRelay(slot,open,relay);
}
*/



STISTATUS StiDigHsb::SetOffsetReference (UINT slot, UINT pin, DIGHSB_OFFSET_TYPE offset, float dacValue)
{

    return DigHsbSetOffsetReference(slot,pin,offset, dacValue);
}

#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SetOffsetReference(const char *name,DIGHSB_OFFSET_TYPE offset, float dacValue)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (DigHsbSetOffsetReference(pinMap.GetAddress(site),pinMap.GetPin(site),offset,dacValue));
    return status;
}
#endif

STISTATUS StiDigHsb::SetOffsetVoltage (UINT slot, UINT pin, float offsetValue)
{
    return DigHsbSetOffsetDac(slot,pin,offsetValue);
}
#ifdef PINMAP_IAPI
STISTATUS StiDigHsb::SetOffsetVoltage(const char *name, float offsetValue)
{
    STISTATUS status = STISTATUS_OK;
    MULTISITE_LOOP (DigHsbSetOffsetDac(pinMap.GetAddress(site),pinMap.GetPin(site),offsetValue));
    return status;
}
#endif


// Enable Overrange Warning message from data acquistion, StiDigHsb::Start()
void StiDigHsb::EnableOverRangeWarning(UINT slot, UINT pin)
{
    DigHsbEnableOverRangeWarning(slot, pin);
}
#ifdef PINMAP_IAPI
void StiDigHsb::EnableOverRangeWarning(const char *name)
{
    MULTISITE_LOOP (DigHsbEnableOverRangeWarning(pinMap.GetAddress(site),pinMap.GetPin(site)));
}
#endif

STISTATUS StiDigHsb::Load16BitData(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, USHORT *waveArray, UINT inc)
{
    return DigHsbLoad16BitData(slot, pin, startAddress, numPoints, complex, waveArray, inc);
}
STISTATUS StiDigHsb::Load32BitData(UINT slot, UINT pin, ULONG startAddress, ULONG numPoints, BOOL complex, ULONG *waveArray, UINT inc)
{
    return DigHsbLoad32BitData(slot, pin, startAddress, numPoints, complex, waveArray, inc);
}

BOOL StiDigHsb::SyncShadow(UINT slot)
{
    return DigHsbSyncShadow(slot);
}

// Get Timeout flag state
BOOL StiDigHsb::GetTimeOutFlag(UINT slot, UINT pin)
{
  StiDigHsbBoard *board;
  board = (StiDigHsbBoard *) DigHsbGetTestHeadBoard(slot);

  if (board && (pin > 0 && pin < 3))
    return board->GetTimeOutFlag(pin);
  return FALSE;
}

// Get Overrange flag state
BOOL StiDigHsb::GetOverRangeFlag(UINT slot, UINT pin)
{
  StiDigHsbBoard *board;
  board = (StiDigHsbBoard *) DigHsbGetTestHeadBoard(slot);

  if (board && (pin > 0 && pin < 3))
    return board->GetOverRangeFlag(pin);
  return FALSE;
}

// load cal factor
void StiDigHsb::SetCalType(UINT slot, UINT pin, DIGHSB_CAL_TYPE calType)
{
  StiDigHsbBoard *board;
  board = (StiDigHsbBoard *) DigHsbGetTestHeadBoard(slot);

  if (board && (pin > 0 && pin < 3))
  {
      if(calType == DIGHSB_ACTUAL_CAL)
      {
          CCV_STATE calState = board->GetCalibrated();
          if(calState != CCV_PASSED)
          {
              calType = DIGHSB_NOMINAL_CAL;
          }
      }
      board->SetCalType(pin, calType);
  }
}


STISTATUS StiDigHsb::CloseRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    return DigHsbCloseRelay(slot,pin,rlyControlReg,relayBits);
}

STISTATUS StiDigHsb::OpenRelay(UINT slot, UINT pin, STEPREG rlyControlReg, STEPREG relayBits)
{
    return DigHsbOpenRelay(slot,pin,rlyControlReg,relayBits);
}

STISTATUS StiDigHsb::DumpAllRelaysInfo(UINT slot, UINT pin)
{
    return DigHsbDumpAllRelaysInfo(slot,pin);
}

STISTATUS StiDigHsb::DumpCal(UINT slot, const char *fileName, BOOL nominal)
{

#ifndef  WIN32
    StiDigHsbBoard *board;
    StiDigHsbCalibration* calibration;

    board = (StiDigHsbBoard *) DigHsbGetTestHeadBoard(slot);

    if (board)
    {
        if(nominal)
            calibration = board->GetNominalCalibration ();
        else
            calibration = board->GetCalibration ();
        if(calibration)
        {
            CStdioFile textFile;
            textFile.open(fileName, std::ios::out);
            calibration->SerializeTextOut(textFile);
        }
    }
#endif
    return STISTATUS_OK;
}



STISTATUS StiDigHsb::EnableSynchronizeDDC_LO (UINT slot)
{
    return DigHsbEnableSynchronizeDDC_LO(slot);
}

STISTATUS StiDigHsb::ResetDDC_LO (UINT slot)
{
    return DigHsbResetDDC_LO(slot);
}


STISTATUS StiDigHsb::ClockPerUTPSync (UINT slot, UINT channel, unsigned int delayCount)
{
    return DigHsbClockPerUTPSync(slot, channel, delayCount);
}

STISTATUS StiDigHsb::DisableUTPSync (UINT slot, UINT channel)
{
    return DigHsbDisableUTPSync(slot, channel);
}





STISTATUS StiDigHsb::ConnectInternalTrigger (UINT slot, UINT pin, DIGHSB_SYNC_CONNECT triggerType)
{
    return DigHsbConnectInternalTrigger(slot, pin, triggerType);
}

STISTATUS StiDigHsb::DisconnectInternalTrigger (UINT slot, UINT pin)
{
    return DigHsbDisconnectInternalTrigger(slot, pin);
}

STISTATUS StiDigHsb::GenerateTrigger (UINT slot, UINT pin)
{
    return DigHsbGenerateTrigger(slot, pin);
}
