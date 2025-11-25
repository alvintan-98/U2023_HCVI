/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "DPCCalibration.h"
#include "DpcCalExtern.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry
#include "DcvMeter.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static bool         g_loadboard_and_power_ok = false;
static CCV_STATE    g_ccvStatus = CCV_ABORTED;
UINT			g_firstBoardSlot = 0;
UINT			g_firstOviBoard  = 0;
UINT			g_sbaSlot;
unsigned long * abortFlag = NULL;
static UINT           g_slot           = 0;
static VERIFY_TYPE    g_verifyType     = CCV_CALIBRATION;


extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
	ddp->Init();
    delete tester;
}


extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

	// AskForLoadboard() filters the list for system compatibility
	DcvLoadboardList lbList;
	lbList.push_back(LB_DX_AC_CAL);
	lbList.push_back(LB_DPC_AC_CAL);
	lbList.push_back(LB_EX_AC_CAL);
	g_loadboard_and_power_ok = DcvLoadboardInterface::AskForLoadboard(lbList);
	g_ccvStatus = CCV_ABORTED;

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (dpc->IsDpc(i))
                g_firstBoardSlot = i;
	g_slot = g_firstBoardSlot;
	ddp->Init();
}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
    g_slot       = slot;
	g_verifyType = type;
}

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start

	if ( !g_slot) {
		g_ccvStatus = CCV_NOT_RUN;
		return g_ccvStatus;
	}

	if ( !g_loadboard_and_power_ok) {
		g_ccvStatus = CCV_ABORTED;
		return g_ccvStatus;
	}

	g_sbaSlot = SbaSlotForCageSlot(g_slot);
	g_firstOviBoard = OviSlotForCageSlot(g_slot);

	g_ccvStatus = DPCDCCalibrate (g_slot, g_verifyType);

	return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
	ddp->Init();
	if (g_dcv_meter) {
		g_dcv_meter->meter_reset();
	}
	return g_ccvStatus;
}

