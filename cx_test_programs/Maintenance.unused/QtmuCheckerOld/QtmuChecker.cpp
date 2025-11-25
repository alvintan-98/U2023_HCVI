/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "LbSupport.h"
#include "QtmuChecker.h"
#include "QtmuCk.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#ifndef   WIN32
#include "TestIDRegistry.hxx"   // For localRegistry
#endif /* WIN32 */


#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CCV_STATE g_ccvStatus = CCV_ABORTED;
CCV_STATE g_ccvInitialize = CCV_PASSED;
bool      g_passFlag = false;

UINT g_firstBoardSlot = 0;
UINT g_slot = 0;
UINT g_sbaSlot,g_oviSlot;
BOOL g_factoryTestMode;

static UINT GetSlotNumber();

extern "C" TESTAPP_API CCV_STATE InitializeCCV() 
{   // 
 
	BOOL			testPassed = TRUE, oviInSlot;
	CCV_STATE		oviCalState = CCV_NOT_RUN;
	StiFlashHeader  boardEepromHeader;
    char			outStr[128];
    // update <XXX> to your instrument name
    // and select checker,cal,or verify
    const char *CAL_STATUS_STR  = "<XXX> <Checker | Calibration | Verify>%s";
    const char *STATUS_STR[2] = {"FAILED","PASSED"};


// Start writing your test function here.
    UINT slot = GetSlotNumber();
	g_sbaSlot = SbaSlotForCageSlot(slot);
	g_oviSlot = OviSlotForCageSlot(slot);

    // check to see if an OVI exists AND is calibrated
	oviInSlot = ovi->IsOvi(g_oviSlot);
    if (oviInSlot)
	{
		oviCalState = ovi->GetCalibrationState(g_oviSlot);
	}

	tester->DLogTestTitle("Qtmu Checker");

	testPassed &= tester->DLog(AUTONUM,"OVI Presence Test",oviInSlot,TRUE,TRUE,U_INT,"",slot,0);
	testPassed &= tester->DLog(AUTONUM,"OVI Calibration State Test",oviCalState,CCV_PASSED,CCV_PASSED,U_INT,"",slot,0);

    testPassed &= InitializeMeter();

	if (testPassed == FALSE)
	{
		sprintf(outStr,CAL_STATUS_STR,STATUS_STR[testPassed]);
		tester->DLog(AUTONUM,outStr,testPassed,TRUE,TRUE,U_INT,"",slot,0);
        g_ccvInitialize = CCV_ABORTED;
		return CCV_ABORTED;
	}
	
	g_factoryTestMode = FALSE;
	if (tester->ModeVarExists("FactoryTestMode"))
		g_factoryTestMode = tester->GetModeVarBool("FactoryTestMode");

	tester->DLog(AUTONUM,"Board Slot Test",slot,3,117,U_INT,"",slot,0);

	//<xxx>->ReadEEPromHeader(slot,boardEepromHeader); // update <xxx> to your instrument name
	//LbLogHeader(slot, "QTMU", eeprom);
	if (g_factoryTestMode == TRUE)
	{
		tester->DLogTestMessage(1, " *** FACTORY TEST MODE SELECTED *** ");
	}
	ovi->BoardInit(g_oviSlot);
	//<xxx>->BoardInit(slot,FALSE); // update <xxx> to your instrument name
    g_ccvInitialize = CCV_PASSED;
	return CCV_PASSED;

}

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

 

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

#ifndef   WIN32
	setDcvDlogPntrs(localRegistry);
#endif /* WIN32 */
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(4+1);

	g_ccvStatus = CCV_ABORTED;
	g_passFlag = true;

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
			if (qtmu->IsQtmu(i))   // update <xxx> to your instrument name
                g_firstBoardSlot = i;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
}


extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	g_ccvStatus = g_passFlag ? CCV_PASSED : CCV_FAILED;
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

static UINT GetSlotNumber()
{   // logic required to determine wheather slot number has been set by system or mode variable.
    // update <xxx> to your instrument name

    if (g_slot)
        return g_slot;
   
    char message[128];
    UINT slot = 0;
    slot = tester->GetModeVarInt("Slot");
 if (slot%32 < 2)
//	if (slot < 8)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first <xxx> board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }
    if (qtmu->IsThis(slot))  // update <xxx> to your instrument name
        return slot;

    sprintf (message, "Slot %d is not an <xxx> board.", slot);
    TraceMessage(message);
    return 0;
}

BOOL InitializeMeter (void)
{
	BOOL		testPassed = FALSE;
	STISTATUS	status = STISTATUS_ERROR;
	int			prompt = PBR_YES;

	while (status == STISTATUS_ERROR && prompt == PBR_YES)
	{
		status = meterMan->BoxInit(HP34401_ADDR);
		if (status == STISTATUS_ERROR)
			prompt = tester->PromptBox("HP34401A DMM Not Found On GPIB.\nTurn unit on or connect cable to continue.");
	} 

	if (prompt == PBR_YES && status == STISTATUS_OK)
	{
		while (FALSE == (testPassed = meterMan->RearTerminalsConnected34401A(HP34401_ADDR)) && prompt == PBR_YES)	
		{			
			prompt = tester->PromptBox("HP34401A DMM Terminals Are FRONT Connected.\nConnect REAR Terminals To Continue.");
		}
	}
    return testPassed;
}
extern "C" TESTAPP_API CCV_STATE QtmuEEPROMTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuEEPROMTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuCk() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuCk (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuIDTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuIDTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDataBusTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDataBusTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuTemperatureTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuTemperatureTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
//---------------------------------------------------------------------------------------------------------------------
// Memory Test
//---------------------------------------------------------------------------------------------------------------------
extern "C" TESTAPP_API CCV_STATE QtmuMemoryTest() 
{   // 
	UINT	slot = GetSlotNumber(); 
	bool testPassed = QtmuMemoryTest(slot);  
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
 
}
extern "C" TESTAPP_API CCV_STATE QtmuMemoryDebugTest() 
{   // 
	UINT	slot = GetSlotNumber(); 
	bool testPassed = QtmuMemoryDebugTest(slot);  
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
 
}
extern "C" TESTAPP_API CCV_STATE QtmuBurstMemoryTest() 
{   // 
	UINT	slot = GetSlotNumber(); 
	bool testPassed = QtmuBurstMemoryTest(slot);  
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuDirectPathInputImpedanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDirectPathInputImpedanceTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuIndirectPathInputImpedanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuIndirectPathInputImpedanceTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath25VInputImpedanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath25VInputImpedanceTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath100VInputImpedanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath100VInputImpedanceTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDirectPathOpenCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDirectPathOpenCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuIndirectPathOpenCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuIndirectPathOpenCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath25VOpenCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath25VOpenCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath100VOpenCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath100VOpenCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDirectPathProtectionClampTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDirectPathProtectionClampTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuIndirectPathProtectionClampTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuIndirectPathProtectionClampTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuDirectPathConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDirectPathConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuIndirectPathConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuIndirectPathConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath25VConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath25VConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath100VConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath100VConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDirectTriggerConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDirectTriggerConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuIndirectTriggerConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuIndirectTriggerConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBuffered25VTriggerConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBuffered25VTriggerConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBuffered100VTriggerConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBuffered100VTriggerConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath25VConnectivityLowVoltTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath25VConnectivityLowVoltTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuBuffered25VTriggerConnectivityLowVoltTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBuffered25VTriggerConnectivityLowVoltTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuDUTANALOGIndirectPathConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDUTANALOGIndirectPathConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}



extern "C" TESTAPP_API CCV_STATE QtmuFilterPerformanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuFilterPerformanceTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuRiseTimeTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuRiseTimeTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuFallTimeTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuFallTimeTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuPulseWidthTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuPulseWidthTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDelayTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDelayTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuFrequencyTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuFrequencyTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuPeriodTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuPeriodTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDutyCycleTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDutyCycleTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuFrequencyMuxedModeTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuFrequencyMuxedModeTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuPeriodMuxedModeTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuPeriodMuxedModeTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDutyCycleMuxedModeTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDutyCycleMuxedModeTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuStreamingTEDMuxedModeTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuStreamingTEDMuxedModeTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuStartECLDelayTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuStartECLDelayTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuStopECLDelayTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuStopECLDelayTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuDUTANALOGDirectTriggerConnectivityTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDUTANALOGDirectTriggerConnectivityTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath25VOpenCircuitWiperTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath25VOpenCircuitWiperTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuBufferedPath100VOpenCircuitWiperTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBufferedPath100VOpenCircuitWiperTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}


extern "C" TESTAPP_API CCV_STATE QtmuBusFrequencyTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBusFrequencyTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
//
extern "C" TESTAPP_API CCV_STATE QtmuBusPeriodTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBusPeriodTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
//
extern "C" TESTAPP_API CCV_STATE QtmuBusDutyCycleTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBusDutyCycleTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuBusRiseTimeTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuBusRiseTimeTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}


extern "C" TESTAPP_API CCV_STATE QtmuSyncBusTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuSyncBusTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuStreamingTEDTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuStreamingTEDTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuEventSkipTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuEventSkipTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuFrequencyCoarseTriggerDelayInFPGATest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuFrequencyCoarseTriggerDelayInFPGATest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

 extern "C" TESTAPP_API CCV_STATE QtmuLEDTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuLEDTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuPLLTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuPLLTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDutDirectPathOpenCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDutDirectPathOpenCircuitTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuDUTDirectPathInputImpedanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDUTDirectPathInputImpedanceTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuDutImpedanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDutImpedanceTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuDutPathOpenCircuitTest()
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDutPathOpenCircuitTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuDelayArmTest()
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuDelayArmTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuAutoReTriggerTest()
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuAutoReTriggerTest(slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuVerifyFilterPerformanceTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuVerifyFilterPerformanceTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuHysteresisTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuHysteresisTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuTriggerHysteresisTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuTriggerHysteresisTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuLevelShiftingTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuLevelShiftingTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuComparatorTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuComparatorTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
extern "C" TESTAPP_API CCV_STATE QtmuTriggerComparatorTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuTriggerComparatorTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE Qtmu25VACCompensationTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = Qtmu25VACCompensationTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE Qtmu100VACCompensationTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = Qtmu100VACCompensationTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

/*
extern "C" TESTAPP_API CCV_STATE Qtmu25VTriggerACCompensationTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = Qtmu25VTriggerACCompensationTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
*/


extern "C" TESTAPP_API CCV_STATE QtmuSelfTestHighVoltCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuSelfTestHighVoltCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuSelfTestHighCurrentCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuSelfTestHighCurrentCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuSelfTestHighVoltLeakageCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuSelfTestHighVoltLeakageCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}

extern "C" TESTAPP_API CCV_STATE QtmuSelfTestHighCurrentLeakageCircuitTest() 
{   // 
	UINT slot = GetSlotNumber();
	bool testPassed = QtmuSelfTestHighCurrentLeakageCircuitTest (slot);
	g_passFlag &= testPassed;
	return testPassed ? CCV_PASSED : CCV_FAILED;
}
