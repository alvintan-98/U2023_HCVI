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
#include "HcoviVerify.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static CCV_STATE g_initState = CCV_ABORTED;
static UINT g_firstBoardSlot = 0;
static UINT g_slot = 0;
static bool g_loadboard_and_power_ok;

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
    TraceMessage(message);
    return 0;
}

//------------------------------------------------------------------------------------------------
// Test Sequence entry points.
//------------------------------------------------------------------------------------------------

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyForceVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyMeasureVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifySmallForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureParallelCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyMeasureParallelCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifySmallMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DifferentialMeasurement() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyDifferentialMeasure (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE VoltageClamps() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyVoltageClamps (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CurrentClamps() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyCurrentClamps (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TemperatureCheck() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = VerifyCalTemperature (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE InitializeVerify() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_loadboard_and_power_ok) {
        g_initState = InitializeVerify(slot);
	} else {
        g_initState = CCV_ABORTED;
	}
	return g_initState;
}

extern "C" TESTAPP_API CCV_STATE CleanupVerify() 
{
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = CleanupVerify(slot);
	    if (g_initState != CCV_PASSED) {
	        g_ccvStatus = CCV_ABORTED;
		} else if (g_passFlag) {
	        g_ccvStatus = CCV_PASSED;
	    } else {
	        g_ccvStatus = CCV_FAILED;
		}
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
extern "C" TESTAPP_API CCV_STATE Parallel_IShare() 
{   // 
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
        bool testPassed = Test_ParallelBus (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

