/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Starter api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (const char *).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Starter_H
#define Starter_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "StarterBoard.h"

class IDRIVERS_API PreFixStarter : public StiIDriver
{
    public:
    // Example API functions
#ifdef PINMAP_IAPI
	STISTATUS SetYourStuff (const char* name,
                            double forceYourStuff);
	STISTATUS SetYourStuff (const StiPinMap& pinMap,
                            double forceYourStuff);
#endif
#ifndef NO_STRAIGHT_IAPI
	STISTATUS SetYourStuff (UINT   slot,
                            UINT   pin,
                            double forceYourStuff);
#endif
    static BOOL      IsStarter (UINT slot);
    PreFixStarter() {};
    ~PreFixStarter() {};
    // Required overrides.
    STISTATUS BoardInit (UINT slot);
    BOOL IsThis (UINT slot);
    StiStarterBoard* GetBoard (UINT slot);
    const char* GetTraceModule (void) {return "Starter Driver API";}
    const char* GetTraceId     (void) {return "Starter Driver";}
    StarterHardwareStatus* GetHs (UINT slot);
private:
};
 
 
#endif
