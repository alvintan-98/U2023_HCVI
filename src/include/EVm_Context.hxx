//
// Copyright (C) LTX Corporation, Westwood, NA 2005
//               ALL RIGHTS RESERVED
//
// Module: EVm_Context.hxx
// Author: Ben Isherwood
// Created: Feb 14, 2005
// Description: MSD context resource usage container class
//
// History:
//    02-14-2005  bji   Initial version
//
#ifndef EVM_CONTEXT_HXX
#define EVM_CONTEXT_HXX

#include <stdio.h>
#include <Pgid.hxx>
#include <EV_Attr.hxx> // EVP_ExecutionMode

#define MAX_CPM_OVERLAYS 100
// The following is a kludge - 32 is good for FX1, but this code is no tester 
// specific. We are not expecting in reality this to be more than the number 
// of sync bus lines, which is 8.
#define MAX_SYNC_BUS_RESOURCES 32

enum CpmAction
{
  CPM_CREATE,
  CPM_DELETE
};

struct EVm_CPMOverlay
{
  int32 Id;                     

  int32 StartAddr;
  int32 EndAddr;
  
  EVP_ExecutionMode ExecMode;

  CpmAction Action;

};

//
// EVm_Context Class - Serves as a container for digital resource usage in the current
//                     context (ie. during the execution of an MSD flow node). 
//
//                     The MSD object-in-charge is responsible for clearing this container
//                     upon Enter, obtaining the digital resource usage upon Exit, and
//                     updating it's attributes to reflect the newly used resources.
//                     
//                     The MSD Pattern Manager should update the CPMOverlay list
//                     upon loading/unloading a CPM pattern.
//
//                     The MSD drivers are responsible for updating the resource usage
//                     in this container 
class EVm_Context
{
 private:
  
  EV_Pgid Pgid;                          // Contains the pins used in the current MSD context
  
  int32 StartMarkerWS;                   // Marker and period wavesets usage boundaries
  int32 EndMarkerWS;                     // in the current context
  int32 StartPeriodWS;
  int32 EndPeriodWS;

  boolean LowSpeedModeChanged;           // Low speed mode change flag

  int32 SyncBusChannels[MAX_SYNC_BUS_RESOURCES]; // Sync bus channels used
  int32 NumSyncBusChannels;              // Number of sync bus channels used

  boolean Enabled;                       // Context update enable flag

  void* MSDObject;
  void Init();                           // Initializes member data
  void SaveDigitalStates();

 public:

  EVm_Context();                         // Initializes all resource usage.
  ~EVm_Context();                        // Frees all allocated memory

  // Used by the MSD Controller-in-charge upon Enter to clear resource usage in current context
  void Clear();  
  void SetMSDController(void* msdObject) {MSDObject = msdObject;}


  // Invoked by the MSD drivers upon a waveset format, period, or timing change.
  // Updates marker/period waveset usage context boundaries to include the 
  // specified waveset area.
  void MarkerWSUsage(EV_Pgid pgid, int32 startmarkerWS, int32 endmarkerWS);
  void PeriodWSUsage(EV_Pgid pgid, int32 startperiodWS, int32 endperiodWS);

  // Invoked by the MSD drivers upon a low speed mode change
  void LowSpeedModeUsage(EV_Pgid pgid);
  
  // Invoked by the MSD drivers to indicate which PEC is used to drive sync bus
  void SyncBusUsage(int32 channel);

  void SetEnable(boolean enable);
  boolean GetEnabled() const {return Enabled;}
};

// Grabs the static context object...
extern EVm_Context* evm_GetContext();


#endif // EVM_CONTEXT_HXX
