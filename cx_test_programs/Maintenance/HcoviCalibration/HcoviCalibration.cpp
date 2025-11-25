/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "HcoviCalibration.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static bool g_initPassed = false;
static bool	g_loadboard_and_power_ok;
static UINT g_firstBoardSlot = 0;
static UINT g_slot = 0;

       bool g_passFlag;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(8+1);

	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(LB_NONE);
	g_initPassed = FALSE;

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (hcovi->IsHcovi(i))
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

static UINT GetSlotNumber ()
{   // logic required to determine wheather slot number has been set by system or mode variable.
    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first hcovi board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }
    if (hcovi->IsThis(slot))
        return slot;
    sprintf (message, "Slot %d is not an hcovi board.", slot);
    TraceMessage(message, MESSAGE_TYPE_INFO);
    return 0;
}

extern "C" TESTAPP_API CCV_STATE Initialize() 
{   //Test Program Start 
	if ( !g_loadboard_and_power_ok) {
		return CCV_NOT_RUN;
	}
    UINT slot = GetSlotNumber();
    if (slot) {
        g_initPassed = InitializeCal (slot);
	}
	return g_initPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE Cleanup() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot) {
		g_ccvStatus = CleanupCal (slot);
	    if (!g_initPassed) {
			g_ccvStatus = CCV_ABORTED;
		}
	}
	return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        return CalForceVoltage (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        return CalMeasureVoltage (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        return CalMeasureCurrent (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureParallelCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        return CalMeasureParallelCurrent (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureSmallCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        return CalSmallMeasureCurrent (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        return CalForceCurrent (slot);
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceSmallCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        return CalSmallForceCurrent (slot);
	}
	return CCV_NOT_RUN;
}

