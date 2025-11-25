/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "TestExecApi.h"
#include "AwgHsbChecker.h"
#include "LbSupport.h"
#include "DcvPmu.h" //for g_pmu()


#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

static CCV_STATE g_ccvStatus = CCV_ABORTED;

UINT g_firstBoardSlot = 0;
UINT g_slot = 0;
UINT g_sbaSlot = 0;
UINT g_pmuSlot = 2;
BOOL g_factoryTestMode = false;

bool g_testPassed = true;
bool g_testChan1 = false;
bool g_testChan2 = false;        
bool g_verbosemode = false;       
bool g_stopOnError = false;
int g_maxErrors = 0;
int g_dlogTestNum = 0;
char* g_awgSlot = NULL;
bool g_initialized = false;

StiAwgHsbBoard *g_board = NULL;

CCV_STATE g_calibrationState;

UINT g_pmuChan1 = VI_CHAN1;
UINT g_pmuChan2 = VI_CHAN2;
bool g_sysPhx = false;

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject *testExecutive)
{
    testExec = testExecutive;
    tester = new StiTesterApi(*testExec, *sba);
}

extern "C" TESTAPP_API void InitializeTest() 
{
  // Executed before RunTest and before every task
  // WatchDog Thread.
	if (!g_firstBoardSlot)
	{
		int i = 1;

		do
    {
      if (awghsb->IsAwgHsb(i))   
			  g_firstBoardSlot = i;

			i++;
		} while (!g_firstBoardSlot && i < OEM_TOTAL_SLOTS);
	}

	// This function is not called "per-slot",
	// moved per-slot initialization to AWGHSB_Init() 

}

extern "C" TESTAPP_API void SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{
  // Setup for when slot is specified, and mode variable can be ignored.
  // Ignore or delete if this is not a check / cal program.

  g_slot = slot;
}

extern "C" TESTAPP_API CCV_STATE EndTest() 
{
  // Executed automatically when RunTest ends
 //Open all the relays on the pmu
  g_pmu->disconnect_channel(g_slot, g_pmuChan1);
  g_pmu->disconnect_channel(g_slot, g_pmuChan2);
  g_pmu->init(g_slot);

  return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{
  // Executed when this Program is unloaded.

  delete tester;
}

extern "C" TESTAPP_API CCV_STATE AWGHSB_CleanUpChecker() 
{   
  // Prepare to send the final test status off to Envision. 
  int  slot = GetSlotNumber();
  awghsb->BoardInit(slot, FALSE, FALSE); // Initialize bits and relays on the current slot before exiting the test. This is also done similar to the DigHsb. 
  WaitWithSlotWrite(20000, slot);
 
  g_board->SetCalibrated(g_calibrationState);
  g_ccvStatus = (g_testPassed) ? CCV_PASSED : CCV_FAILED;

  return g_ccvStatus;
}

UINT GetSlotNumber(void)
{
  return g_slot;
}

