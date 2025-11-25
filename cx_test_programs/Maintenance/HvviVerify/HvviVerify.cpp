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
#include "HvviVerify.h"
#include "libdiags/DcvPmu/DcvPmu.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry





                               

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static BOOL g_initPassed     = FALSE;
static UINT g_firstBoardSlot = 0;
static bool g_loadboard_and_power_ok;
static UINT g_slot = 0;

       bool g_passFlag;
       bool g_sysPhx = false;
static bool is_set_sysPhx = false;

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
	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(LB_NONE);

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (hvvi->IsHvvi(i))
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
        sprintf (message, "Slot not specified, using first hvvi board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }
    if (hvvi->IsThis(slot))
        return slot;
    sprintf (message, "Slot %d is not an hvvi board.", slot);
    TraceMessage(message);
    return 0;
}

//------------------------------------------------------------------------------------------------
// Test Sequence entry points.
//------------------------------------------------------------------------------------------------

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifyForceVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifyMeasureVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifyForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifySmallForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifyMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureSmallCurrentRanges() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifySmallMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DifferentialMeasurement() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifyDifferentialMeasure (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE GateOff() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifyGateOff (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TemperatureCheck() 
{
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = VerifyCalTemperature (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE InitializeVerify() 
{
	g_ccvStatus = CCV_ABORTED;
    UINT slot = GetSlotNumber();
    if (slot && g_pmu != NULL && !is_set_sysPhx)
    {
        if (g_pmu->init(slot) == false)
        {
            tester->DLogTestMessage(0,"HVVI Verify: Failure to Initalize PMU");
            return CCV_FAILED;
        }
        const DcvPmu::PmuInfo *pmu_info;
        pmu_info = g_pmu->get_pmu_info();
        g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
        is_set_sysPhx = true;
    }
    if (slot) {
        g_initPassed = InitializeVerify(slot);
		return g_initPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CleanupVerify() 
{
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = CleanupVerify(slot);
		g_passFlag &= testPassed;
	    if ( !g_initPassed) {
			g_ccvStatus = CCV_ABORTED;
		} else if (g_passFlag) {
	        g_ccvStatus = CCV_PASSED;
		} else {
	        g_ccvStatus = CCV_FAILED;
		}
		return g_ccvStatus;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TransientDetect()
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
		if (!g_sysPhx) //x-series
			return CCV_PASSED;
		bool testPassed = VerifyTransientDetect (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TransientDetectAC()
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
		if (!g_sysPhx) //x-series
			return CCV_PASSED;
		bool testPassed = VerifyTransientDetectAC (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceRelaysResistance()
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
		if (!g_sysPhx) //x-series
			return CCV_PASSED;
		bool testPassed = VerifyForceRelaysResistance (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ClampVerify()
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
		bool testPassed = VerifyClamp (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureAdcDeviation()
{
    UINT slot = GetSlotNumber();
    if (slot && g_initPassed) {
        bool testPassed = VerifyAdcDeviation (slot);
        return testPassed ? CCV_PASSED : CCV_FAILED;
    }
    return CCV_NOT_RUN;
}

