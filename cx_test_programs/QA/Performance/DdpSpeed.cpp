/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// DDP API performance tests.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Performance.h"
#include "StepDll.h"

#ifdef WIN32
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#endif 


#define ITERATIONS 100

void MeasureDdp ()
{
    UINT firstDsqSlot = 0;
    UINT firstDpcSlot = 0;
    for (int i = 1 ; i < OEM_TOTAL_SLOTS ; i++)
    {   if (! firstDsqSlot)
            if (dsq->IsDsq(i))
                firstDsqSlot = i;
        if (! firstDpcSlot)
            if (dpc->IsDpc(i))
                firstDpcSlot = i;
    }

    if (! firstDsqSlot || ! firstDpcSlot)
        tester->SetFailed();
    tester->DLog(700, "Ddp API Measurements", NOLIMIT, U_NULL, "Subsystem Detect");

    if (firstDsqSlot && firstDpcSlot)
    {
    }
}

