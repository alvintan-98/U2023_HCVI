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
#include "VerifyVi16.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "DcvMeter.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static bool g_initState = false;
static UINT g_firstBoardSlot = 0;
unsigned int * abortFlag = NULL;
UINT g_slot = 0;
bool        g_loadboard_and_power_ok = false;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(LB_NONE);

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

static UINT GetSlotNumber ();

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
    UINT slot = GetSlotNumber();
    if (slot)
    {
        g_dcv_meter->DisconnectDVM(slot);
    }

	return g_ccvStatus;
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
        sprintf (message, "Slot not specified, using first VI16 board found in slot %d.", slot);
        tester->DLogTestMessage(0, message);
    }
    if (ovi->IsVi16(slot) && ! ovi->IsVi16B(slot))
        return slot;
    sprintf (message, "Slot %d is not an VI16 board.", slot);
    tester->DLogTestMessage(1,message);
    return 0;
}

//------------------------------------------------------------------------------------------------
// Test Sequence entry points.
//------------------------------------------------------------------------------------------------

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyForceVoltage (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyMeasureVoltage (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyForceCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifySmallForceCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyMeasureCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifySmallMeasureCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DifferentialMeasurement() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyDifferentialMeasure (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE VoltageClamps() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyVoltageClamps (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CurrentClamps() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyCurrentClamps (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TemperatureCheck() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState)
		return VerifyCalTemperature (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE InitializeVerify() 
{
    g_ccvStatus = CCV_ABORTED;
    UINT slot = GetSlotNumber();
    if (slot)
        g_initState = InitializeCalVerify(slot);
    return g_initState ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE CleanupVerify() 
{
    UINT slot = GetSlotNumber();
    if (slot)
    {
        CleanupCalVerify(slot);
		if (g_initState) {
			g_ccvStatus = (g_passFlag) ? CCV_PASSED : CCV_FAILED;
		}
	}
	return g_ccvStatus;
}
