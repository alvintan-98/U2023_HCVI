/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// =========================================================================
// Qtmu Calibration Test Program file
// ========================================================================= 
// 20110523 - SPR 135014 vkurkchi
//    File created
////////////////////////////////////////////////////////////

#ifdef WIN32
	#undef TRACE
#endif
#include "QtmuCk.h"
#include "UilbDutSiteChecker.h"
#include "DcvPmu.h"
#include "DcvMeter.h"



#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;
static bool      g_passFlag = true;
static bool      g_initialized = false;

int              g_slot = -1;
bool             g_sysPhx = false;

#ifdef WIN32
UINT g_pmuChan1 = 0;
UINT g_pmuChan2 = 1;
#else
UINT g_pmuChan1 = VI_CHAN1;
UINT g_pmuChan2 = VI_CHAN2;
#endif

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
	QTMU_Init();
	g_ccvStatus = CCV_ABORTED;
	g_passFlag = false;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
    g_slot = slot;
}


extern "C" TESTAPP_API CCV_STATE EndTest() 
{
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{
    delete tester;
}

static int GetSlotNumber()
{
    if (g_slot == -1)
		g_initialized = false;
    return g_slot;
}

BOOL InitializeMeter (void)
{
	BOOL		testPassed = FALSE;
	STISTATUS	status = STISTATUS_ERROR;
	int			prompt = PBR_YES;
   
	while (status == STISTATUS_ERROR && prompt == PBR_YES)
	{
      if ( g_dcv_meter->meter_reset()) 
         status = STISTATUS_OK;
		else
      {
         status = STISTATUS_ERROR;
			prompt = tester->PromptBox("HP34401A DMM Not Found On GPIB.\nTurn unit on or connect cable to continue.");
      }
	} 

	if (prompt == PBR_YES && status == STISTATUS_OK)
	{
		while (testPassed == FALSE && prompt == PBR_YES)	
		{
         if (g_dcv_meter->rear_terminals_connected())
            testPassed =  TRUE;
         else
         {   
            testPassed = FALSE;
			   prompt = tester->PromptBox("HP34401A DMM Terminals Are FRONT Connected.\nConnect REAR Terminals To Continue.");
         }
		}
	}
   return testPassed;
}

//------------------------------------
// QTMU Initialization
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuDcvInitialization() 
{
	g_initialized = false;
	int slot = GetSlotNumber();
	if (slot < 0)
		return CCV_ABORTED;

	const DcvPmu::PmuInfo *pmu_info;

	if (g_pmu != NULL)
	{
		if (g_pmu->init(slot) == false)
		{
			tester->DLogTestMessage(0,"QTMU Calibration: Failure to Initalize PMU");
			return CCV_FAILED;
		}
		pmu_info = g_pmu->get_pmu_info();
		g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		g_pmuChan1 = pmu_info->first_channel_num;
		g_pmuChan2 = g_pmuChan1+1;
		if (g_sysPhx) {
			g_pmuChan2 = g_pmuChan1; // for Phoenix system there is only one Channel.
		}
	}
	else
	{
		tester->DLogTestMessage(0,"QTMU Calibration: PMU not Detected");
		return CCV_FAILED;
	}

	CCV_STATE testState = QtmuDcvInitialization(slot);

	g_initialized = g_passFlag = (testState == CCV_PASSED);
	if (!g_passFlag) {
		return CCV_ABORTED;
	}

	return CCV_PASSED;
}

//------------------------------------
// QTMU Board Level Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuBoardLevelTests() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	CCV_STATE testState = QtmuBoardLevelTests(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	return testState;
}

//------------------------------------
// QTMU DC Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuDCTests() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	CCV_STATE testState = QtmuDCTests(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	return testState;
}

//------------------------------------
// QTMU Path Function Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuPathFunctionalTests() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	CCV_STATE testState = QtmuPathFunctionalTests(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	return testState;
}

//------------------------------------
// QTMU Measurement Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuMeasurementTests() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	CCV_STATE testState = QtmuMeasurementTests(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	return testState;
}

//------------------------------------
// QTMP Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmpTests() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	CCV_STATE testState = QtmpTests(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	return testState;
}

//------------------------------------
// QTMU Dut IO Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuDutIOTest() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	trumped_result rslt = Qtmu_connect_ck(slot);
	if (rslt == Skipped_result) {
		return CCV_FAILED;
	}
	if (rslt != Pass_result) {
		g_passFlag = false;
		return CCV_FAILED;
	}
	return CCV_PASSED;
}

//------------------------------------
// QTMU Factory Pre Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuFactoryPreTests() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	CCV_STATE testState = QtmuFactoryPreTests(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	return testState;
}

//------------------------------------
// QTMU Factory Post Tests
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuFactoryPostTests() 
{
	int slot = GetSlotNumber();
	if (!g_initialized)
		return CCV_NOT_RUN;
	CCV_STATE testState = QtmuFactoryPostTests(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	return testState;    
}

//------------------------------------
// QTMU CleanUp must be called, and must be last
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QtmuCleanup() 
{
	int slot = GetSlotNumber();
	CCV_STATE testState = QtmuCleanup(slot);
	if(testState == CCV_FAILED)
		g_passFlag = false;
	g_ccvStatus = g_passFlag ? CCV_PASSED : CCV_FAILED;
	return testState;    
}
