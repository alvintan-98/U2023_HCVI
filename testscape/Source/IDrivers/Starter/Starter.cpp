/*
 * Copyright (c) 2000-2002 StepTech Inc.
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

#include "StdAfx.h"
#include "Starter.h"
#include "../IDriversRes.h"
#include "StarterIDriver.h"

#include "TraceMessage.h"

// Example API functions
// ========================================================================= 
// SetYourStuff
STISTATUS PreFixStarter::SetYourStuff (UINT   slot, UINT   pin, double forceYourStuff)
{
	STISTATUS status = SetYourStuff(slot, pin, forceYourStuff);
	return status;
}
#ifdef PINMAP_IAPI
STISTATUS PreFixStarter::SetYourStuff (const char* name, double forceYourStuff)
{
    return SetYourStuff (GetPinMapList().GetPinMap (name), forceYourStuff);
}

STISTATUS PreFixStarter::SetYourStuff (const  StiPinMap& pinMap, double forceYourStuff)
{
    STISTATUS       status = STISTATUS_OK;
    MULTISITE_LOOP (SetYourStuff(pinMap.GetAddress(site), pinMap.GetPin(site), forceYourStuff));
    return status;
}
#endif

// Required base class overrides.
STISTATUS PreFixStarter::BoardInit (UINT slot)
{
    STISTATUS status = StarterBoardInit(slot);
    return status;
}

BOOL PreFixStarter::IsStarter (UINT slot)
{
    if (slot < OEM_TOTAL_SLOTS)
        if (StarterGetTestHeadBoard(slot))
            return TRUE; 
    return FALSE;
}

BOOL PreFixStarter::IsThis (UINT slot)
{
    return IsStarter(slot);
}

StiStarterBoard* PreFixStarter::GetBoard (UINT slot)
{
    return StarterGetTestHeadBoard (slot);
}

StarterHardwareStatus* PreFixStarter::GetHs (UINT slot)
{
    return ::StarterGetHs(slot);
}

