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
#include "HvviCalibration.h"
#include "libdiags/DcvPmu/DcvPmu.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static bool g_initState      = false;
static UINT g_firstBoardSlot = 0;
static UINT g_slot = 0;
static bool g_loadboard_and_power_ok = false;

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
	tester->DLogSetChansPerSlot(8+1);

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
        snprintf (message, sizeof(message), "Slot not specified, using first hvvi board found in slot %d.", slot);
		tester->DLogTestMessage(0,message);
    }
    if (hvvi->IsThis(slot))
        return slot;
    snprintf (message, sizeof(message), "Slot %d is not an hvvi board.", slot);
    tester->DLogTestMessage(1,message);
    return 0;
}

extern "C" TESTAPP_API CCV_STATE Initialize() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_pmu != NULL && !is_set_sysPhx)
    {
        if (g_pmu->init(slot) == false)
        {
            tester->DLogTestMessage(0,"HVVI Calibration: Failure to Initalize PMU");
            return CCV_FAILED;
        }
        const DcvPmu::PmuInfo *pmu_info;
        pmu_info = g_pmu->get_pmu_info();
        g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
        is_set_sysPhx = true;
    }
    if (slot && g_loadboard_and_power_ok) {
        g_initState = InitializeCal(slot);
		return g_initState ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Cleanup() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot) {
		g_ccvStatus = CleanupCal (slot);
		if ( !g_initState) {
			g_ccvStatus = CCV_ABORTED;
		}
		return g_ccvStatus;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CMR() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalCMR (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalForceVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureVoltage() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalMeasureVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureSmallCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalSmallMeasureCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceSmallCurrent() 
{   //Test Program Start 
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalSmallForceCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ZCurrentOffset() 
{                        
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
        bool testPassed = CalZCurrentOffset (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TransientDetect()
{   //Test Program Start
    UINT slot = GetSlotNumber();
    if (slot && g_initState) {
		if (!g_sysPhx) //x-series
			return CCV_PASSED;
        bool testPassed = CalTransientDetect (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
