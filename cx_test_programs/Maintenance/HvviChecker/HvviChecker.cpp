/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "HvviChecker.h"
#include "UilbDutSiteChecker.h" // For trumped_result
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE     g_ccvStatus      = CCV_ABORTED;
static CCV_STATE     g_initState      = CCV_ABORTED;
static UINT          g_firstBoardSlot = 0;
static UINT          g_slot           = 0;
static SYS_TYPE      g_thisSystem = SYS_UNKNOWN;
       bool          g_sysPhx         = false;
static bool          is_set_sysPhx    = false;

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
        tester->DLogTestMessage(0,message);
    }
    if (hvvi->IsThis(slot))
        return slot;
    sprintf (message, "Slot %d is not an hvvi board.", slot);
	tester->DLogTestMessage(1, message);
    return 0;
}

extern "C" TESTAPP_API CCV_STATE EEProm() 
{
	UINT slot = GetSlotNumber();
    if (slot) {
		bool testPassed = true;
		testPassed &= TestEEProm ( slot);
		testPassed &= TestFPGA ( slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Thermometer() 
{
	UINT slot = GetSlotNumber();
    if (slot) {
		bool testPassed = TestThermometer ( slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ADC_Bus() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = TestDiagRegisters (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceVoltage() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = Test_ForceV_MeasV (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceV_Meas_Zero_Current() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = Test_ForceV_Meas_ZeroI (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Force_Current_Meas_Clamp() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = Test_ForceI_MeasClampV (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Modulation() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = Test_Modulation (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Channel_to_Channel() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = Test_Chan_to_Chan (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Clamp_Alarms() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = TestClampAlarms (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Gate_Alarms() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = TestGateAlarms (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE RelayStatusChk()
{
	UINT slot = GetSlotNumber();
	if (slot && g_initState == CCV_PASSED) {
		bool testPassed = RelayStatus(slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CleanupChecker() 
{   //Test Program Start 
	UINT slot = GetSlotNumber();
	if (slot) {
		bool testPassed = CleanupHvviChecker (slot); // Relay test
		g_passFlag &= testPassed;
		if (g_initState == CCV_ABORTED) {
			g_ccvStatus = CCV_ABORTED;
		} else if (g_passFlag) {
			g_ccvStatus = CCV_PASSED;
		} else {
			g_ccvStatus = CCV_FAILED;
		}
		return g_ccvStatus;
//		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE InitializeChecker() 
{   //Test Program Start 
	UINT slot = GetSlotNumber();
	g_thisSystem = tester->GetSysType();
    if (slot && g_pmu != NULL && !is_set_sysPhx)
    {
        if (g_pmu->init(slot) == false)
        {
            tester->DLogTestMessage(0,"HVVI Checker: Failure to Initalize PMU");
            return CCV_FAILED;
        }
        const DcvPmu::PmuInfo *pmu_info;
        pmu_info = g_pmu->get_pmu_info();
        g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
        is_set_sysPhx = true;
    }
    if (slot)
        g_initState = InitializeHvviChecker(slot,g_thisSystem);
	else
		g_initState = CCV_ABORTED;
	return g_initState;
}

extern "C" TESTAPP_API CCV_STATE Diff_MeasVoltage() 
{   //Test Program Start 
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = Test_Differential_MeasV( slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE SyncBus() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed = TestSyncBus(slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DutIoCheck() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		bool testPassed;
		if (!g_sysPhx) //x-series
		{
			trumped_result rslt = UilbHvviTest(slot);
			testPassed = (rslt != Fail_result);
		}
	    else //phx system
	    {
	    	trumped_result rslt = HvvixDutIoTest(slot);
	    	if (rslt == Skipped_result)
	    	{
	    		return CCV_FAILED;
	    	}
			testPassed = (rslt != Fail_result);
	    }
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE PowerRails()
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		if (!g_sysPhx) //x-series
			return CCV_PASSED;
		bool testPassed = TestPowerRails(slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE PowerMetering()
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		if (!g_sysPhx) //x-series
			return CCV_PASSED;
		bool testPassed = TestPowerMetering(slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TransientDetect()
{
	UINT slot = GetSlotNumber();
    if (slot && g_initState == CCV_PASSED) {
		if (!g_sysPhx) //x-series
			return CCV_PASSED;
		bool testPassed = TestTransientDetect(slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
