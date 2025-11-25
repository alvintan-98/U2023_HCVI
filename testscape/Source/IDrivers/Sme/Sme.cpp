/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// SME api level for StepTech OEM system.
// 
// This modules essential function is to lookup and translate PinMap
// entries into a multisite list of slot/pin combinations.
//
// PinMaps are specified by name (CString&), index (int), and class (StiPinMap&).
// A straight pass through call is also provided.
//---------------------------------------------------------------------------

#include "Sme.h"
#include "SmeIDriver.h"



// Required base class overrides.
STISTATUS StiSme::BoxInit (UINT box)
{
    STISTATUS status = SmeBoxInit(box);
    return status;
}


BOOL StiSme::IsSme (UINT box)
{
    if (box < TESTHEAD_BOX)
        if (SmeIsSme(box))
            return TRUE; 
    return FALSE;
}


BOOL StiSme::IsThis (UINT box)
{
    return IsSme(box);
}

int StiSme::GetGpibAddress(UINT box)
{
	return SmeGetGpibAddress(box);
}




