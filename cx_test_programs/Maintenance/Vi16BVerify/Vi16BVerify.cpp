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
#include "VerifyVi16B.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "DcvMeter.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static bool g_initialized = false;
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
	g_ccvStatus = CCV_ABORTED;
	g_initialized = false;

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (ovi->IsVi16B(i))
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
    g_dcv_meter->meter_reset();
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
        sprintf (message, "Slot not specified, using first VI16B board found in slot %d.", slot);
        tester->DLogTestMessage(0,message);
    }
    if (ovi->IsVi16B(slot))
        return slot;
    sprintf (message, "Slot %d is not an VI16B board.", slot);
    tester->DLogTestMessage(1,message);
    return 0;
}

//------------------------------------------------------------------------------------------------
// Test Sequence entry points.
//------------------------------------------------------------------------------------------------

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBForceVoltage (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBMeasureVoltage (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBForceCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBSmallForceCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBMeasureCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBSmallMeasureCurrent (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DifferentialMeasurement() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBDifferentialMeasure (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE VoltageClamps() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBVoltageClamps (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CurrentClamps() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBCurrentClamps (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TemperatureCheck() 
{
    UINT slot = GetSlotNumber();
	if (slot && g_initialized)
        return VerifyBCalTemperature (slot);
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE InitializeVerify() 
{
	g_ccvStatus = CCV_ABORTED;
    UINT slot = GetSlotNumber();
    if (slot)
		g_initialized = InitializeCalVerifyB(slot);
    return g_initialized ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE CleanupVerify() 
{
    UINT slot = GetSlotNumber();
    if (slot)
    {
        CleanupCalVerifyB(slot);
		if (g_initialized) {
			g_ccvStatus = (g_passFlag) ? CCV_PASSED : CCV_FAILED;
		}
	}
	return g_ccvStatus;
}
