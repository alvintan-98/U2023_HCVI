/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// =========================================================================
// Qfvi Calibration and Verification Tests Program file
// ========================================================================= 
// 20110526 - SPR 135355 vkurkchi
//    File created
////////////////////////////////////////////////////////////

#include "LbSupport.h"
#include "QfviCalVrf.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.h"
#include "DcvMeter.h"
#include "DcvPmu.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#endif

bool g_sysPhx = false;

static UINT g_slot = 0;

static UINT GetSlotNumber()
{
	return g_slot;
}

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
	testExec = testExecutive;
	tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
	const DcvPmu::PmuInfo *pmu_info;

	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
		if (qfvi->IsQfvi(i))
		{
		      g_slot=i; // initialize g_slot to the first available slot.
		      break;
		}
	}

	if (g_pmu != NULL)
	{
		if (g_pmu->init(g_slot) == true)
		{
			pmu_info = g_pmu->get_pmu_info();
			g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		}
	}
	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE /*type*/) 
{
	g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{
	UINT slot = GetSlotNumber();
	return QfviCalVrfFinalize(slot);
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
	delete tester;
}

BOOL InitializeMeter (void)
{
	BOOL		testPassed = FALSE;
	STISTATUS	status = STISTATUS_ERROR;
	int			prompt = PBR_YES;

	while (status == STISTATUS_ERROR && prompt == PBR_YES)
	{
      if ( g_dcv_meter->meter_reset())
      {
         g_dcv_meter->displayOff(true,"Display Off");
         status = STISTATUS_OK;
      }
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
// QFVI Calibration and Verify
//------------------------------------

extern "C" TESTAPP_API CCV_STATE QfviCalVrf() 
{
	UINT slot = GetSlotNumber();
	loadQfviCalTestsParameters();
	return QfviCalTests(slot);
}

//extern "C" TESTAPP_API CCV_STATE SmartMatrixTest()
//{
//	UINT slot = GetSlotNumber();
//    if (slot && g_sysPhx) {
//		bool testPassed = VerifySmartMatrixRelays (slot);
//		return testPassed ? CCV_PASSED : CCV_FAILED;
//	}
//	return CCV_NOT_RUN;
//}

extern "C" TESTAPP_API CCV_STATE ForceRelaysResistance()
{
	UINT slot = GetSlotNumber();
    if (slot && g_sysPhx) {
		bool testPassed = VerifyForceRelaysResistance (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TransientDetectAC()
{
	UINT slot = GetSlotNumber();
    if (slot && g_sysPhx) {
		bool testPassed = VerifyTransientDetectAC (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TransientDetectVoltageOverrange()
{
	UINT slot = GetSlotNumber();
    if (slot && g_sysPhx) {
		bool testPassed = VerifyTransientDetectVoltageOverrange (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE TransientDetectCurrentOverrange()
{
	UINT slot = GetSlotNumber();
    if (slot && g_sysPhx) {
		bool testPassed = VerifyTransientDetectCurrentOverrange (slot);
		return testPassed ? CCV_PASSED : CCV_FAILED;
	}
	return CCV_NOT_RUN;
}
