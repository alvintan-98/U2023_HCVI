/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "AwgHsbCalibration.h"
#include "DcvPmu.h"//for g_pmu()

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


CCV_STATE g_ccvStatus = CCV_ABORTED;

UINT g_firstBoardSlot = 0;
UINT g_slot = 0;
UINT g_sbaSlot,g_pmuSlot;
BOOL g_factoryTestMode;

bool g_passFlag;
bool g_initialized;
bool g_loadboard_and_power_ok;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
  //and before every task.
    // WatchDog Thread.

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (awghsb->IsAwgHsb(i))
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

extern "C" TESTAPP_API CCV_STATE RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	return CCV_NOT_RUN;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{   // Executed when RunTest ends
 //Open all the relays on the pmu
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  g_pmu->init(g_slot);

	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

UINT GetSlotNumber (void)
{  
	return g_slot; 
}

