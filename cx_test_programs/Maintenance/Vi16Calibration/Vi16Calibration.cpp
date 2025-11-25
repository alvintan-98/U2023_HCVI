/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test application file.
// 
// Use this file as the starting point for creating Device Test, Calibration,
// and Checker applications.
// ========================================================================= 

#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "Vi16Calibration.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "DcvMeter.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static bool      g_initPassed = false;	// Meter initialized.
static CCV_STATE g_ccvStatus = CCV_ABORTED;
bool             g_loadboard_and_power_ok;
static UINT g_firstBoardSlot = 0;
static UINT g_slot = 0;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this DLL is unloaded.
    // Main Thread.
    delete tester;
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(LB_NONE);
	g_initPassed = false;
	g_ccvStatus = CCV_ABORTED;

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (ovi->IsVi16(i) && ! ovi->IsVi16B(i))
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}

static UINT GetSlotNumber ()
{
    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (!slot)
    {
        slot = g_firstBoardSlot;
		snprintf (message, sizeof(message), "Slot not specified, using first VI16 board found in slot %d.", slot);
        tester->DLogTestMessage(0, message);
    }
    if (ovi->IsVi16(slot) && ! ovi->IsVi16B(slot))
        return slot;
    snprintf (message, sizeof(message), "Slot %d is not VI16 board.", slot);
    tester->DLogTestMessage(1,message);
    return 0;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed as soon as test Execution Thread terminates.
    // Main Thread.
    UINT slot = GetSlotNumber();
    if (slot)
    {
        g_dcv_meter->DisconnectDVM(slot);
    }

    return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE Initialize() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot)
        g_initPassed = InitializeCal (slot);
    return g_initPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE Cleanup() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed)
    {
        g_ccvStatus = CleanupCal (slot);
    }
    return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed)
        return CalForceVoltage (slot);
    return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed)
        return CalMeasureVoltage (slot);
    return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed)
        return CalMeasureCurrent (slot);
    return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed)
        return CalForceCurrent (slot);
    return CCV_NOT_RUN;
}

