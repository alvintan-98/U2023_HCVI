/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "TestExecApi.h"
#include "CheckMeter.h"
#include "libdiags/DcvPmu/DcvPmu.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "genericDlog.h"
#include "UnisonDiag.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CCV_STATE g_ccvStatus = CCV_ABORTED;
UINT g_firstBoardSlot = 0;
unsigned int * abortFlag = NULL;
///////////////////////////////////////
UINT  g_slot			= 0;

bool  g_initialized		= false;

UINT  g_pmuChan1 = VI_CHAN1;
UINT  g_pmuChan2 = VI_CHAN2;
bool  g_sysPhx= false;
bool  g_sysXseries= false;
UTL::PinM     hpPin = PinML("ALL_DMM34401A")[0];

UINT GetSlotNumber ()
{
  return g_slot;
}
////////////////////////////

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
  tester->DLogSetChansPerSlot(1+1);
	const DcvPmu::PmuInfo *pmu_info;
	if (g_pmu != NULL)
	{
	  if (g_pmu->init(g_slot) == true)
		{
		  pmu_info = g_pmu->get_pmu_info();
		  g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		  g_sysXseries = (pmu_info->pmu_type == DcvPmu::X_OVI) ? true : false;
		  g_pmuChan1= VI_CHAN1;
		  g_pmuChan2 = VI_CHAN2;
		  if (g_sysPhx)
			g_pmuChan2 = VI_CHAN1; // for Phoenix system there is only one Channel.
		}
	}
  if (g_sysXseries){
    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (sba->IsSba(i))
                g_firstBoardSlot = i;
	}
}

extern "C" TESTAPP_API CCV_STATE CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
	SYS_TYPE	thisSystemType = tester->GetSysType();
	UINT		sbaSlot=1;

	if (g_sysPhx || (!g_sysXseries))
		// run this version of the checker for PHX or DMD.  The THCTL slot number
		// is not used by PhxCheckMeter, so it is okay for DMD.
		g_ccvStatus = PhxCheckMeter(THCTL_SLOT_NUM);
	else
	{
		g_ccvStatus = CheckMeter(sbaSlot);
		for (sbaSlot=33;(sbaSlot<98 && thisSystemType==SYS_COBRA);sbaSlot+=32)
		{
			// only test those cages that have SBAs in them
			if (sba->IsSba(sbaSlot)) {
				CCV_STATE slotStatus = CheckMeter(sbaSlot);
				if (slotStatus != CCV_PASSED) {
					g_ccvStatus = CheckMeter(sbaSlot);
				}
			}
		}
	}
	// MeterCheck (for Xseries) dlogs most results against the SSBA slot,
	// so here we log the overall result against the meter slot, to make
	// sure the SMC+ GUI summary is consistent with the dataviewer
	// summary.
	if (g_ccvStatus == CCV_PASSED) {
		DCV::GenericDlog::DLogPassMessage(g_slot, 0, 0, "", "");
	}
	else {
		DCV::GenericDlog::DLogFailMessage(g_slot, 0, 0, "", "");
	}
	return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	return CheckCalVerify(0,CCV_CHECKER);
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends

	return g_ccvStatus;
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
	g_slot = slot;
}

extern "C" TESTAPP_API void Cleanup()
{
	DCV::GenericDlog::DLogTestTitle("Cleanup");
	if (g_sysPhx || (!g_sysXseries))
	{
		DMMDIAG.setTimeout(hpPin, GetTimeout());
	}
	DCV::GenericDlog::DLogPassMessage(g_slot, 0, 100, "Cleanup", "");
}
