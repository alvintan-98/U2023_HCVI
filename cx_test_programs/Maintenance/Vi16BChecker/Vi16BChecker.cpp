
// Copyright (c) 2005 LTX Inc.
// All Rights Reserved

#include "UilbDutSiteChecker.h" // For trumped_result
#include "CheckVi16B.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static UINT g_firstBoardSlot = 0;
static UINT g_slot = 0;
static bool g_initialized;
unsigned int * abortFlag = NULL;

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

	g_initialized = false;
	g_ccvStatus = CCV_ABORTED;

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
    return g_ccvStatus;
}

static UINT GetSlotNumber ()
{
    if (g_slot)
        return g_slot;
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
    }
    if (ovi->IsVi16B(slot))
        return slot;

    return 0;
}

extern "C" TESTAPP_API CCV_STATE InitializeChecker()
{
	UINT slot = GetSlotNumber();
    if (slot) {
		InitializeChecker(slot);
		g_initialized = g_passFlag;
		return g_initialized ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EEProm() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBEEProm (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Thermometer() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBThermometer (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE FPGA() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBFPGA (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DiagnosticRegisters() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = true; 
		if (tester->GetGParmBool ("FactoryTestMode"))
			testPassed &= TestBReadbackRegs (slot);

		testPassed &= TestBDiagRegisters (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasureV() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBForceVMeasV (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ADCSampling() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBADCSampling (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TenVoltReference() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestB10VRef (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceIClampV() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBForceIMeasClampV (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceVMeasureZeroI() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBForceVMeasZeroI (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ChannelToChannel() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBChanneltoChannel (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE SyncBus() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBSyncBus (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Alarms() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBAlarms (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DifferentialMeasure() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBDifferentialMeasure (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE AnalogRelayCheck() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		bool testPassed = TestBAnalogRelays (slot);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE DutIOCheck() 
{
    UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		trumped_result rslt = UilbVi16BTest(slot);
		bool testPassed = (rslt != Fail_result);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE CleanupChecker() 
{
	UINT slot = GetSlotNumber();
    if (slot && g_initialized) {
		CleanupCheckerB(slot);
        g_ccvStatus = (g_passFlag) ? CCV_PASSED : CCV_FAILED;
		return g_ccvStatus;
	}
	return CCV_NOT_RUN;
}

