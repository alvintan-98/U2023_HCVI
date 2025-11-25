/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// Sme api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#ifndef Sme_H
#define Sme_H

#include "../GIDrivers.h"
#include "../IDriver.h"
#include "ISmeGpib.h"	
#include "SmeBox.h"
#include "GSme.h"

class StiBox;
class StiMessageList;
class IDRIVERS_API StiSme : public StiIDriver, public ISmeGpib
{
    public:
    // Example API functions
	static int GetGpibAddress(UINT box);

	static BOOL IsSme( UINT box );
    StiSme() {};
    ~StiSme() {};
    // Required overrides.
    STISTATUS BoxInit (UINT box);
    BOOL IsThis (UINT box);
    const char* GetTraceModule (void) {return "Sme Driver API";}
    const char* GetTraceId     (void) {return "Sme Driver";}
private:
};
 
 
#endif
