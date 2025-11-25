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

#include "Hvdp.h"
#include "HvdpIDriver.h"



// Required base class overrides.
STISTATUS StiHvdp::BoardInit (UINT slot)
{
	return HvdpBoardInit(slot);
}

BOOL StiHvdp::IsHvdp (UINT slot)
{
	BOOL rtnValue = FALSE;
	if (slot < OEM_TOTAL_SLOTS)
		if (HvdpGetTestHeadBoard(slot))
			rtnValue = TRUE;
	return rtnValue;
}

BOOL StiHvdp::IsThis (UINT slot)
{
    return IsHvdp(slot);
}

