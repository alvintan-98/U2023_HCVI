/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Hvdp api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Hvdp_H
#define Hvdp_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "HvdpBoard.h"

class StiTestHeadBoard;
class StiMessageList;
class IDRIVERS_API StiHvdp : public StiIDriver
{
    public:
    // Example API functions


    static BOOL      IsHvdp (UINT slot);
    StiHvdp() {};
    ~StiHvdp() {};
    // Required overrides.
    STISTATUS BoardInit (UINT slot);
    BOOL IsThis (UINT slot);
	void SetupBoards ();
	void SetBoard (UINT slot, BOOL in);
    const char* GetTraceModule (void) {return "Hvdp Driver API";}
    const char* GetTraceId     (void) {return "Hvdp Driver";}
private:
};
 
 
#endif
