//---------------------------------------------------------------------------------------------------------------------
// DigHr.cpp
//---------------------------------------------------------------------------------------------------------------------
//
// 2004-10-19 slm   SPR 93833      - Added API for ReadMarker
// 2003-09-12 jvf   SPR 77890      - change status display handling
// 2003-02-17 jvf   SPR LTXun25723 - fix generic code
//---------------------------------------------------------------------------------------------------------------------



//---------------------------------------------------------------------------------------------------------------------
// INCLUDES
//---------------------------------------------------------------------------------------------------------------------
#include "DigHr.h"
#include "DigHrIDriver.h"

//---------------------------------------------------------------------------------------------------------------------
// DRIVER CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// BoardInit
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::BoardInit (UINT slot)
{
  return DigHrBoardInit(slot, FALSE);
}


STISTATUS DigHR::BoardInit (UINT slot, BOOL memory) 
{
  return DigHrBoardInit(slot, memory);
}


//---------------------------------------------------------------------------------------------------------------------
// Connect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::Connect (UINT slot, UINT pin, DIGHR_CONNECTIONTYPE connection)
{
  return DigHrConnect (slot, pin, connection); 
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::Connect (const char* name, DIGHR_CONNECTIONTYPE connection)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrConnect (pinMap.GetAddress(site), pinMap.GetPin(site),connection));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// DisableMarker 
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::DisableMarker (UINT slot, UINT pin, DSPHR_MARKERTYPE marker)
{ 
  return DigHrDisableMarker (slot, pin, marker);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::DisableMarker (const char* name, DSPHR_MARKERTYPE marker)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrDisableMarker (pinMap.GetAddress(site), pinMap.GetPin(site), marker));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// Disconnect
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::Disconnect (UINT slot, UINT pin)
{ 
  return DigHrDisconnect (slot, pin);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::Disconnect (const char* name)
{
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrDisconnect (pinMap.GetAddress(site), pinMap.GetPin(site) ));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// EnableMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::EnableMarker (UINT slot, UINT pin, DSPHR_MARKERTYPE marker)
{ 
  return DigHrEnableMarker (slot, pin, marker);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::EnableMarker (const char* name,DSPHR_MARKERTYPE  marker)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrEnableMarker (pinMap.GetAddress(site), pinMap.GetPin(site), marker));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// ReadData
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::ReadData (UINT slot, UINT pin, ULONG points, SHORT *data, float timeout)
{
  return DigHrReadData (slot, pin, points, data, timeout);
}

STISTATUS DigHR::ReadData (UINT slot, UINT pin, ULONG startAddress, ULONG points, SHORT *data, float timeout)
{
  return DigHrReadBinaryData (slot, pin, startAddress, points, data, timeout);
}


//---------------------------------------------------------------------------------------------------------------------
// ReadMarker
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::ReadMarker (UINT slot, UINT pin, ULONG points, SHORT *data, DSPHR_MARKERTYPE marker, float timeout)
{
  return DigHrReadMarker (slot, pin, points, data, marker, timeout);
}



//---------------------------------------------------------------------------------------------------------------------
// ReadWaveform
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::ReadWaveform (UINT slot, UINT pin, ULONG points, float *data, float timeout)
{
  return DigHrReadWaveform (slot, pin, points, data, timeout);
}

STISTATUS DigHR::ReadWaveform (UINT slot, UINT pin, ULONG points, double *data, float timeout)
{
  return DigHrReadWaveformDouble (slot, pin, points, data, timeout);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::ReadWaveform (const char* name, ULONG points, float *data, float timeout)
{
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrReadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), points, data, timeout));
  return status;
}

STISTATUS DigHR::ReadWaveform (const char* name, ULONG points, MultiSiteArray<float>& data, float timeout)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrReadWaveform (pinMap.GetAddress(site), pinMap.GetPin(site), points, data[site], timeout));
  return status;
}
#endif


//---------------------------------------------------------------------------------------------------------------------
// SelectClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SelectClock(UINT slot, UINT pin, DSPHR_CLOCKSELECT clock)
{
  return DigHrSelectClock (slot, pin ,clock);
}


#ifdef PINMAP_IAPI
STISTATUS DigHR::SelectClock (const char* name, DSPHR_CLOCKSELECT clock)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrSelectClock (pinMap.GetAddress(site), pinMap.GetPin(site), clock));
  return status;
}
#endif


//---------------------------------------------------------------------------------------------------------------------
// SetClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetClock(UINT slot, DSPHR_DDSTYPE dds, double frequency)
{
  return DigHrSetClock (slot, dds, frequency);
}


//---------------------------------------------------------------------------------------------------------------------
// SetFilter
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetFilter (UINT slot, UINT pin, DIGHR_FILTERTYPE filter)
{ 
  return DigHrSetFilter (slot, pin, filter);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::SetFilter (const char* name, DIGHR_FILTERTYPE filter)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrSetFilter (pinMap.GetAddress(site), pinMap.GetPin(site), filter));
  return status;
}
#endif


//---------------------------------------------------------------------------------------------------------------------
// SetOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetOffset (UINT slot, UINT pin, float offset)
{ 
  return DigHrSetOffset (slot, pin, offset);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::SetOffset (const char* name, float offset)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrSetOffset (pinMap.GetAddress(site), pinMap.GetPin(site), offset));
  return status;
}
#endif


//---------------------------------------------------------------------------------------------------------------------
// SetPClock
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetPClock(UINT slot, DSPHR_PCLOCKMODE mode, double frequency)
{
  return DigHrSetDutClock (slot, mode, frequency);
}


//---------------------------------------------------------------------------------------------------------------------
// SetRange
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetRange (UINT slot, UINT pin, float range)
{ 
  return DigHrSetRange (slot, pin, range);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::SetRange (const char* name, float range)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrSetRange (pinMap.GetAddress(site), pinMap.GetPin(site), range));
  return status;
}
#endif

//---------------------------------------------------------------------------------------------------------------------
// SetPoints
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetPoints (UINT slot, UINT pin, ULONG points)
{ 
  return DigHrSetPoints(slot, pin, points);
}

//---------------------------------------------------------------------------------------------------------------------
// Start
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::Start (UINT slot, UINT pin, ULONG points, DSPHR_TRIGGERSRC trigger, bool sync)
{
  return DigHrStart (slot, pin, points, trigger, sync);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::Start (const char* name, ULONG points, DSPHR_TRIGGERSRC  trigger, bool sync)
{ 
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrStart (pinMap.GetAddress(site), pinMap.GetPin(site), points, trigger, sync));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// Stop 
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::Stop (UINT slot, UINT pin)
{
  return DigHrStop (slot, pin );
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::Stop (const char* name)
{
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrStop (pinMap.GetAddress(site), pinMap.GetPin(site)));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// Trigger 
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::Trigger (UINT slot,UINT pin)
{
  return DigHrTrigger (slot, pin);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::Trigger (const char* name)
{
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrTrigger (pinMap.GetAddress(site), pinMap.GetPin(site)));
  return status;
} 
#endif


//---------------------------------------------------------------------------------------------------------------------
// Wait
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::Wait (UINT slot,UINT pin, float timeout)
{
  return DigHrWait (slot, pin, timeout);
}

#ifdef PINMAP_IAPI
STISTATUS DigHR::Wait (const char* name, float timeout)
{
  STISTATUS status = STISTATUS_OK;
  MULTISITE_LOOP (status = DigHrWait (pinMap.GetAddress(site), pinMap.GetPin(site), timeout));
  return status;
} 
#endif




//---------------------------------------------------------------------------------------------------------------------
// CALIBRATION CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// SetOffsetGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetOffsetGain (UINT slot, UINT pin, double gain)   
{
  return DigHrSetOffsetGain  (slot, pin, gain);
}


//---------------------------------------------------------------------------------------------------------------------
// SetOffsetOffset
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetMeasureOffset (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double offset) 
{
  return DigHrSetMeasureOffset (slot, pin, range, filter, connection, offset);
}


//---------------------------------------------------------------------------------------------------------------------
// SetMeasureGain
//---------------------------------------------------------------------------------------------------------------------
STISTATUS DigHR::SetMeasureGain (UINT slot, UINT pin, UINT range, UINT filter, UINT connection, double gain)   
{
  return DigHrSetMeasureGain  (slot, pin, range, filter, connection, gain);
}




//---------------------------------------------------------------------------------------------------------------------
// GENERIC CALLS
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// GetBoard
//---------------------------------------------------------------------------------------------------------------------
StiDigHRBoard* DigHR::GetBoard (UINT slot)
{
  return DigHrBoard (slot);
}


//---------------------------------------------------------------------------------------------------------------------
// IsDig
//---------------------------------------------------------------------------------------------------------------------
BOOL DigHR::IsDigHR (UINT slot)
{
  if (slot < OEM_TOTAL_SLOTS)
    if (DigHrBoard(slot))
      return TRUE;
  return FALSE;
}


//---------------------------------------------------------------------------------------------------------------------
// IsThis
//---------------------------------------------------------------------------------------------------------------------
BOOL DigHR::IsThis (UINT slot)
{
  return IsDigHR(slot);
}
