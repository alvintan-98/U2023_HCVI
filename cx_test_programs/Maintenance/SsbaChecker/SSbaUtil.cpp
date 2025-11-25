#include "StdAfx.h"             // Ssba Checker includes
#include "DcvMeter.h"

int InitializeMeter (void)
{
    BOOL meterInitialized = 0;

	if (g_dcv_meter && g_dcv_meter->meter_reset())
	{
		//  1: OK, initialized and rear terminals connected
		// -1; Error, rear terminals not connected
		meterInitialized = (g_dcv_meter->rear_terminals_connected()) ? 1 : -1;
	}

    return meterInitialized;
}

UINT FindOviBoardInCage (UINT sbaSlot)
{
    UINT i;
    UINT firstSlot = OviSlotForCageSlot(sbaSlot);
    UINT oviSlot = 0;
    for (i = firstSlot ; i < firstSlot + 20 ; i++)
    {
        if (oviSlot == 0)
            if (ovi->IsOvi(i))
                oviSlot = i;
    }
    return oviSlot;
}
