/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "HcoviChecker.h"
#include "UilbDutSiteChecker.h" // For trumped_result
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static	CCV_STATE	g_ccvStatus			= CCV_ABORTED;
static  CCV_STATE	g_calState			= CCV_ABORTED;
static	UINT		g_firstBoardSlot	= 0;
static	UINT		g_slot				= 0;
static	bool		g_initialized		= false;
unsigned int		* abortFlag			= NULL;

bool                g_passFlag;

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
            if (hcovi->IsHcovi(i))
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
    return g_ccvStatus;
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
        sprintf (message, "Slot not specified, using first HCOVI board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }

	if (hcovi->IsHcovi(slot))
       return slot;
    sprintf (message, "Slot %d is not an HCOVI board.", slot);
    TraceMessage(message);
    return 0;
}

// =========================================================================
// HCOVI TestProgram Start Here
// =========================================================================

extern "C" TESTAPP_API CCV_STATE Initialize() 
{   
	UINT slot = GetSlotNumber();
    if (slot) {
        g_initialized = InitializeHcoviChecker(slot);

		// load nominal calibration factors
		StiHcoviBoard* viBoard = (StiHcoviBoard*) hcovi->GetBoard(slot);
		if (viBoard)
		{
			g_calState = viBoard->GetCalibrated();

			if (tester->GetModeVarBool ("NominalCalFactors"))
				viBoard->SetCalibrated(CCV_NOT_RUN);
			else
				viBoard->SetCalibrated(g_calState);
		}

		// force Gate Off default mode to be Low Z
		hcovi->GateOff (slot);
		return g_initialized ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EEProm() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = TestEEProm (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Thermometer() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = TestThermometer (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE FPGA() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = TestFPGA (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Diagnostic_Registers() 
{    
	UINT slot = GetSlotNumber();
	if (slot) {
		if (Get_FactoryTestMode()) {
			bool testPassed = TestDiagRegisters (slot);
			return testPassed ? CCV_PASSED : CCV_FAILED;
		}
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Fifo() 
{    
	UINT slot = GetSlotNumber();
	if (slot) {
		if (Get_FactoryTestMode()) {
			bool testPassed = TestFIFO (slot);
			return testPassed ? CCV_PASSED : CCV_FAILED;
		}
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ADC_Reference() 
{    
	UINT slot = GetSlotNumber();
	if (slot) {
		if (Get_FactoryTestMode()) {
			bool testPassed = TestADCRef (slot);
			return testPassed ? CCV_PASSED : CCV_FAILED;
		}
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Gate_On_Off() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_GateOnOff (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceV_MeasureV() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
		bool testPassed = true;
		if (Get_FactoryTestMode()) {
			testPassed &= Test_ForceV_MeasV_DVM (slot);
		}
		testPassed &= Test_ForceV_MeasV (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceV_MeasureV_Iranges() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_ForceV_MeasV_Irange (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Measure_Average_Voltage() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_MeasAverageVoltage (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureV_Channel_To_Channel() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_MeasV_Chan_to_Chan (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Measure_Average_Differential() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_MeasAverageDiff (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE MeasureV_Ranges() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_MeasV_Ranges (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceV_Measure_ZeroI() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_ForceV_MeasZeroI (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE ForceI_MeasureI() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
		bool testPassed = true;
		if (Get_FactoryTestMode()) {
			testPassed &= Test_ForceI_MeasI_DVM (slot);
		}
		testPassed &= Test_ForceI_MeasI (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Measure_Average_Current() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_MeasAverageCurrent (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE VClamp() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_VClamps (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE IClamp() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_IClamps (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Sync_Bus() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_SyncBus (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Cal_Relay() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_CalRelay (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Analog_Bus_Relay() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_AnalogBusRelay (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Clamp_Alarm() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
        bool testPassed = Test_ClampAlarm (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Compensation() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
		if (Get_FactoryTestMode()) {
			bool testPassed = Test_Compensation (slot);
			return testPassed ? CCV_PASSED : CCV_FAILED;
		}
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Parallel_Ishare() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
		if (Get_FactoryTestMode()) {
	        bool testPassed = Test_ParallelBus (slot);
			return testPassed ? CCV_PASSED : CCV_FAILED;
		}
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Dut_IO() 
{    
    UINT slot = GetSlotNumber();
    if (slot) {
		trumped_result rslt = UilbHcoviTest(slot);
		bool testPassed = (rslt != Fail_result);
		g_passFlag &= testPassed;
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Imon() 
{    
    UINT slot = GetSlotNumber();
 	if (slot) {
		if (Get_FactoryTestMode()) {
			bool testPassed = Test_Imon (slot);
			return testPassed ? CCV_PASSED : CCV_FAILED;
		}
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE Cleanup() 
{   
	UINT slot = GetSlotNumber();
	if (slot) {
		CleanupChecker(slot);

		// load calibration factors
		if (g_calState != CCV_ABORTED)
		{
			StiHcoviBoard* viBoard = (StiHcoviBoard*) hcovi->GetBoard(slot);
			if (viBoard)
			{
				viBoard->SetCalibrated(g_calState);
			}
		}

        if ( !g_initialized) {
			g_ccvStatus = CCV_ABORTED;
		} else {
			g_ccvStatus = g_passFlag ? CCV_PASSED : CCV_FAILED;
		}
		return g_ccvStatus;
    }
	return CCV_NOT_RUN;
}
