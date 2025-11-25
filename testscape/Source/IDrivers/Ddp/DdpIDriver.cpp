/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"
#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "DdpIDriver.h"

//-----------------------------------------------------------------------------
// Ddp primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver (const char* messageText)
{
    TraceIDriver(messageText, TH_SLOT_DDP);
}

