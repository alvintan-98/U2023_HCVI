//---------------------------------------------------------------------------------------------------------------------
// AwgHr.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2004-10-25 jvf   SPR 94011      - fixed offset DAC offset calfactor
// 2003-09-18 jvf   SPR 70935      - updated for checker
// 2003-09-12 jvf   SPR 77890      - change status display handling
// 2003-01-08 jvf   SPR LTXun24890 - add connect marker syntax
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "AwgHr.h"
#include "AwgHrIDriver.h"

//---------------------------------------------------------------------------------------------------------------------
// DRIVER CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// BoardInit
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::BoardInit (UINT slot)
{
  return AwgHrBoardInit(slot, FALSE);
}

STISTATUS AwgHR::BoardInit (UINT slot, BOOL initMemory)
{
  return AwgHrBoardInit(slot,initMemory);
}


//---------------------------------------------------------------------------------------------------------------------
// Connect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::Connect (UINT slot, UINT pin, AWGHR_CONNECTIONTYPE connect)
{
  return AwgHrConnect (slot, pin, connect); 
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::Connect (const char* name, AWGHR_CONNECTIONTYPE connect)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrConnect (pinMap.GetAddress(site), pinMap.GetPin(site), connect));
  return status;
} 
#endif

STISTATUS AwgHR::SyncBusDisconnectDrive (UINT slot, unsigned short line)
{
	DspHrSyncBusMasterDisable( slot, 0 , (SYNCBUS_LINE)line);
	return STISTATUS_OK;
}

//---------------------------------------------------------------------------------------------------------------------
// ConnectMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::ConnectMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line)
{
  SyncBusDisconnectAllDrivers(slot, line);
  return AwgHrConnectMarker(slot, pin, marker, line);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::ConnectMarker(const char* name, DSPHR_MARKERTYPE marker, SYNCBUS_LINE line)
{
  STISTATUS status;
  MULTISITE_LOOP(status = AwgHrConnectMarker(pinMap.GetAddress(site), pinMap.GetPin(site), marker, line));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// DisableMarker
//---------------------------------------------------------------------------------------------------------------------
#ifdef PINMAP_IAPI
STISTATUS AwgHR::DisableMarker (const char* name, DSPHR_MARKERTYPE marker)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrDisableMarker (pinMap.GetAddress(site), pinMap.GetPin(site), marker));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// Disconnect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::Disconnect (UINT slot, UINT pin)
{
  return AwgHrDisconnect (slot, pin);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::Disconnect (const char* name)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrDisconnect (pinMap.GetAddress(site), pinMap.GetPin(site)));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// EnableMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::EnableMarker (UINT slot, UINT pin, DSPHR_MARKERTYPE marker)
{
  return AwgHrEnableMarker (slot, pin, marker);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::EnableMarker (const char* name, DSPHR_MARKERTYPE marker)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrEnableMarker (pinMap.GetAddress(site), pinMap.GetPin(site), marker));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// LoadData
//---------------------------------------------------------------------------------------------------------------------
#ifdef PINMAP_IAPI
STISTATUS AwgHR::LoadData (const char* name, char *waveform, ULONG points, ULONG *data)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrLoadData (pinMap.GetAddress(site), pinMap.GetPin(site), waveform, points, data));
  return status;
}

STISTATUS AwgHR::LoadData (const char* name, char *waveform, ULONG points, MultiSiteArray<ULONG>& data)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrLoadData (pinMap.GetAddress(site), pinMap.GetPin(site), waveform, points, data[site]));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// LoadMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::LoadMarker(UINT slot, UINT pin, DSPHR_MARKERTYPE marker, char *pattern, ULONG points, USHORT *data)
{
  return AwgHrLoadMarker(slot, pin, marker, pattern, points, data);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::LoadMarker(const char* name, DSPHR_MARKERTYPE marker, char *pattern, ULONG points, USHORT *data)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrLoadMarker(pinMap.GetAddress(site), pinMap.GetPin(site), marker, pattern, points,
                                           data));
  return status;
}

STISTATUS AwgHR::LoadMarker(const char* name, DSPHR_MARKERTYPE marker, char *pattern, ULONG points, 
                            MultiSiteArray<unsigned short>& data)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrLoadMarker(pinMap.GetAddress(site), pinMap.GetPin(site), marker, pattern, points,
                                           data[site]));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// LoadWaveform
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::LoadWaveform(UINT slot, UINT pin, const char *waveform, ULONG points, double *data, float maxvolt)
{
  return AwgHrLoadWaveform (slot, pin, waveform, points, data, maxvolt);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::LoadWaveform(const char* name, char *waveform, ULONG points, double *data, float maxvolt)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrLoadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), waveform, points, data,
                                              maxvolt));
  return status;
}

STISTATUS AwgHR::LoadWaveform(const char* name, char *waveform, ULONG points, MultiSiteArray<double>& data,
                              float maxvolt)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrLoadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), waveform, points,
                                              data[site], maxvolt));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// SelectClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SelectClock(UINT slot, UINT pin, DSPHR_CLOCKSELECT clock)
{
  return AwgHrSelectClock (slot, pin, clock);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::SelectClock (const char* name, DSPHR_CLOCKSELECT clock)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrSelectClock (pinMap.GetAddress(site), pinMap.GetPin(site), clock));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// SetClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetClock(UINT slot, DSPHR_DDSTYPE dds, double frequency)
{
  return AwgHrSetClock (slot, dds, frequency);
}


//---------------------------------------------------------------------------------------------------------------------
// SetDCOutput
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetDCOutput (UINT slot, UINT pin, double value)
{
  return AwgHrSetDCOutput (slot, pin, value);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::SetDCOutput (const char* name, double value)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrSetDCOutput (pinMap.GetAddress(site), pinMap.GetPin(site), value));
  return status;
} 

STISTATUS AwgHR::SetDCOutput (const char* name, MultiSiteDouble value)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrSetDCOutput (pinMap.GetAddress(site), pinMap.GetPin(site), value[site]));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// SetFilter
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetFilter (UINT slot, UINT pin, AWGHR_FILTERTYPE filter)
{
  return AwgHrSetFilter (slot, pin, filter);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::SetFilter (const char* name, AWGHR_FILTERTYPE filter)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrSetFilter (pinMap.GetAddress(site), pinMap.GetPin(site), filter));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// SetMarker
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// SetOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetOffset (UINT slot, UINT pin, float offset)
{
  return AwgHrSetOffset (slot, pin, offset);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::SetOffset (const char* name, float offset)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrSetOffset (pinMap.GetAddress(site), pinMap.GetPin(site), offset));
  return status;
}

STISTATUS AwgHR::SetOffset (const char* name, MultiSiteFloat offset)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrSetOffset (pinMap.GetAddress(site), pinMap.GetPin(site), offset[site]));
  return status;;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// SetPClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetPClock(UINT slot, DSPHR_PCLOCKMODE mode, double frequency)
{
  return AwgHrSetDutClock (slot, mode, frequency);
}


//---------------------------------------------------------------------------------------------------------------------
// Start
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::Start (UINT slot, UINT pin, const char *waveform, DSPHR_TRIGGERSRC trigger, USHORT loop)
{
  return AwgHrStart (slot, pin, waveform, trigger, loop, false);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::Start (const char* name, char *waveform, DSPHR_TRIGGERSRC  trigger, USHORT loop)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrStart (pinMap.GetAddress(site), pinMap.GetPin(site), waveform, trigger, loop, false));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// Stop
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::Stop(UINT slot, UINT pin)
{
  return AwgHrStop(slot, pin);
}

#ifdef PINMAP_IAPI
STISTATUS AwgHR::Stop(const char* name)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrStop(pinMap.GetAddress(site), pinMap.GetPin(site)));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// Trigger
//---------------------------------------------------------------------------------------------------------------------
#ifdef PINMAP_IAPI
STISTATUS AwgHR::Trigger (const char* name)
{
  STISTATUS status;
  MULTISITE_LOOP (status = AwgHrTrigger (pinMap.GetAddress(site), pinMap.GetPin(site)));
  return status;
} 
#endif




//---------------------------------------------------------------------------------------------------------------------
// CALIBRATION CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// SetOffsetOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetOffsetOffset (UINT slot, UINT pin, UINT connection, double offset) 
{
  return AwgHrSetOffsetOffset (slot, pin, connection, offset);
}


//---------------------------------------------------------------------------------------------------------------------
// SetOffsetGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetOffsetGain (UINT slot, UINT pin, UINT connection, double gain)   
{
  return AwgHrSetOffsetGain (slot, pin, connection, gain);
}


//---------------------------------------------------------------------------------------------------------------------
// SetSourceOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetSourceOffset (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double offset)   
{
  return AwgHrSetSourceOffset (slot, pin, range, filter, connection, offset);
}


//---------------------------------------------------------------------------------------------------------------------
// SetSourceGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS AwgHR::SetSourceGain (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double gain)   
{
  return AwgHrSetSourceGain (slot, pin, range, filter, connection, gain);
}




//---------------------------------------------------------------------------------------------------------------------
// GENERIC CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GetBoard
//---------------------------------------------------------------------------------------------------------------------
StiAwgHRBoard* AwgHR::GetBoard (UINT slot)
{
  return AwgHrBoard(slot);
}


//---------------------------------------------------------------------------------------------------------------------
// IsAwg
//---------------------------------------------------------------------------------------------------------------------
BOOL AwgHR::IsAwgHR (UINT slot)
{
  if (slot < OEM_TOTAL_SLOTS)
    if (AwgHrBoard(slot))
      return TRUE;
  return FALSE;
}


//---------------------------------------------------------------------------------------------------------------------
// IsThis
//---------------------------------------------------------------------------------------------------------------------
BOOL AwgHR::IsThis (UINT slot)
{
  return IsAwgHR(slot);
}
