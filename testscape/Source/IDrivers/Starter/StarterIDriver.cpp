/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"

#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "../Sequencer.h"
#include "StarterIDriver.h"

#include "TraceMessage.h"
#include "MSVSDefs.h"

//-----------------------------------------------------------------------------
// Starter primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_STARTER);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

StiStarterBoard* StarterGetTestHeadBoard (UINT slot)
{
    return (StiStarterBoard*) GetTestHeadBoard (slot, TH_SLOT_STARTER);
}
	
static int ValidStarterSlot (int slot)
{
    if (! StarterGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "Starter");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static StiStarterCalibration* GetCalibration (UINT slot)
{
    StiStarterCalibration* calibration = NULL;
    StiStarterBoard* testHeadBoard = StarterGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

STISTATUS StarterBoardInit (UINT slot)
{
  	STISTATUS status = STISTATUS_OK;

    return status;
}

StarterHardwareStatus* StarterGetHs (UINT slot)
{
    StarterHardwareStatus* hs = NULL;
    slot = ValidStarterSlot (slot);

    if (slot != INVALIDSLOT)
    {
        StiStarterBoard* board = StarterGetTestHeadBoard (slot);
        if (board)
            hs = board->GetHs();
    }
    return hs;
}

