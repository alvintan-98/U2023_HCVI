//
// Copyright (C) LTX Corporation, Westwood, NA 2005
//               ALL RIGHTS RESERVED
//
// Author: Ben Isherwood
// Module: EVm_Context.cpp
// Created: Feb 14, 2005
// Description: MSD context resource usage container class implementation
//
// History:
//    02-14-2005  bji   Initial version
//


#include <EVm_Context.hxx>
#include <FXConst.h>
#include <EVm_ChanMapImp.h> // For pgid related MSD wrappers

// This is a static object for now...
static EVm_Context MSD_Context;

//------------------------------------------------------------------------------

EVm_Context* evm_GetContext()
{
  return(&MSD_Context);
}

//------------------------------------------------------------------------------

EVm_Context::EVm_Context()
{
  Pgid = EV_Pgid::NIL;
  Init();

  // Enable it:
  Enabled = TRUE;
}

//------------------------------------------------------------------------------

EVm_Context::~EVm_Context()
{
  if(Pgid != EV_Pgid::NIL)
    MSDDeallocatePgid(Pgid);
}

//------------------------------------------------------------------------------

void EVm_Context::Init()
{
  // Init timing sets
  StartMarkerWS = Num_MSD_WaveSets;
  EndMarkerWS   = 0; 
  StartPeriodWS = Num_MSD_TimeSets;
  EndPeriodWS   = 0;

  // Low Speed Mode
  LowSpeedModeChanged = FALSE;

  // Used sync bus channels (PECs)
  NumSyncBusChannels = 0;
  
  // Clear/dealloc the pgid as needed
  if(Pgid != EV_Pgid::NIL)
    {
      MSDDeallocatePgid(Pgid);
      Pgid = EV_Pgid::NIL; // force to NIL
    }

  // Enable it:
  Enabled = TRUE;
}

//------------------------------------------------------------------------------

void EVm_Context::Clear()
{
  if(Pgid != EV_Pgid::NIL)
    Pgid.Clear();

  Init(); // Reset all context data
}

   // Enable/disable the context recording:
void EVm_Context::SetEnable(boolean enable)
{
	Enabled = enable;
	if (!enable)
		SaveDigitalStates();
 	Enabled = enable;
}

//------------------------------------------------------------------------------

void EVm_Context::LowSpeedModeUsage(EV_Pgid pgid)
{
  if (!Enabled) return;

  // Only allocate/update the pgid if we have something valid.
  if(pgid != EV_Pgid::NIL)
    {
      if(Pgid == EV_Pgid::NIL)
        Pgid = MSDCreatePgid(); // Allocates a pgid
      
      MSDUnlockPgid(Pgid);
      Pgid += pgid;
      MSDLockPgid(Pgid);
    }
  
  LowSpeedModeChanged = TRUE;
}

//------------------------------------------------------------------------------

void EVm_Context::MarkerWSUsage(EV_Pgid pgid, int32 startmarkerWS, int32 endmarkerWS)
{
  if (!Enabled) return;

  // Only allocate/update the pgid if we have something valid.
  if(pgid != EV_Pgid::NIL)
    {
      if(Pgid == EV_Pgid::NIL)
        Pgid = MSDCreatePgid(); // Allocates a pgid
     
      MSDUnlockPgid(Pgid);
      Pgid += pgid;
      MSDLockPgid(Pgid);
    }

  if(startmarkerWS < StartMarkerWS)
    StartMarkerWS = startmarkerWS;
  
  if(endmarkerWS > EndMarkerWS)
    EndMarkerWS = endmarkerWS;
}

//------------------------------------------------------------------------------

void EVm_Context::PeriodWSUsage(EV_Pgid pgid, int32 startperiodWS, int32 endperiodWS)
{
  if (!Enabled) return;

  // Only allocate/update the pgid if we have something valid.
  if(pgid != EV_Pgid::NIL)
    {
      if(Pgid == EV_Pgid::NIL)
        Pgid = MSDCreatePgid();  //Allocates a pgid
      
      MSDUnlockPgid(Pgid);
      Pgid += pgid;
      MSDLockPgid(Pgid);
    }

  if(startperiodWS < StartPeriodWS)
    StartPeriodWS = startperiodWS;
  
  if(endperiodWS > EndPeriodWS)
    EndPeriodWS = endperiodWS;
}

//------------------------------------------------------------------------------

void EVm_Context::SyncBusUsage(int32 channel)
{
  if (!Enabled) return;
  
  // Get the first channel of the board:
  channel = channel / Num_MSD_Pins_per_PEC * Num_MSD_Pins_per_PEC;
  
  // Bail out if usage of that channel has been registered already:
  for (int32 ch = 0; ch < NumSyncBusChannels; ch++)
      if (channel == SyncBusChannels[ch])
          return;
  // Record this channel in the array:
  SyncBusChannels[NumSyncBusChannels++] = channel;
}


//------------------------------------------------------------------------------
