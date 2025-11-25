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
#include "VerifyOvi.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "DcvMeter.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// These are set once, before the first slot.
static bool      g_loadboard_and_power_OK = false;
static UINT      g_firstBoardSlot = 0;

// These variables contain "per slot" information.
static UINT      g_slot = 0;   // Slot being tested
static CCV_STATE g_ccvStatus;  // Slot aborted?
static bool      g_initialized; // Slot Initialization
bool             g_passFlag;   // Slot accumulated pass/fail

unsigned int   *abortFlag = NULL;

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
{   // Executed outside the slot loop, before the first slot.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(8+1);

    g_loadboard_and_power_OK = DcvLoadboardInterface::AskForLoadboard(LB_NONE);
	g_initialized = false;
	g_ccvStatus = CCV_ABORTED;

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (ovi->IsOvi(i) || ovi->IsVi16(i))
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Returns slot result, at the end of each slot.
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
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first OVI board found in slot %d.", slot);
        tester->DLogTestMessage(0, message);
    }
    if (ovi->IsOvi(slot) || ovi->IsVi16(slot))
        return slot;
    sprintf (message, "Slot %d is not an OVI or VI16 board.", slot);
    tester->DLogTestMessage(1, message);
    return 0;
}

//------------------------------------------------------------------------------------------------
// Test Sequence entry points.
//------------------------------------------------------------------------------------------------

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifyForceVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifyMeasureVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifyForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifySmallForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifyMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifySmallMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DifferentialMeasurement() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifyDifferentialMeasure (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE VoltageClamps() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifyVoltageClamps (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CurrentClamps() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
        bool testPassed = VerifyCurrentClamps (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TemperatureCheck() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = VerifyCalTemperature (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE InitializeVerify() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_loadboard_and_power_OK) {
		g_initialized = InitializeCalVerify(slot);
	}
	g_passFlag = g_initialized;
	return g_initialized ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE CleanupVerify() 
{
    UINT slot = GetSlotNumber();
    if (slot)
	{
        CleanupCalVerify(slot);
	    if (g_initialized) {
	        g_ccvStatus = (g_passFlag) ? CCV_PASSED : CCV_FAILED;
		}
	}
	return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE ForceVoltage2() 
{
    UINT slot = GetSlotNumber();

    if (slot) {
		for ( unsigned int port = 1;  port <= 8;  port++ )
			VerifyForceVoltage2( slot, port );
		return CCV_PASSED;
	}
	return CCV_NOT_RUN;
}
