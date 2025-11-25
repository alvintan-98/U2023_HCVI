/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"
#include "TestExecApi.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "FanChecker.h"
#include "CheckFanChecker.h"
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
	tester->DLogSetChansPerSlot(32+1);

    for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (sba->IsSba(i))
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
	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

extern "C" TESTAPP_API CCV_STATE FanChecker() 
{   //Test Program Start 
    g_ccvStatus = CheckTempScan (0);
    return g_ccvStatus;
}

extern "C" TESTAPP_API CCV_STATE FanChecker_Initialize() 
{   //Test Program Start 
  int	i;
  int unit,pin;		

  if (tester->GetModeVarBool("BenchMode"))
  {
	int DieTemperatureSlot = tester->GetModeVarInt("DieTemperatureSlot");	
	ddp->GetUnitMap(1, DieTemperatureSlot, &unit);
	if ( unit > 0 )
		ddp->UnMapPinCard(1, unit);

 	if (ddp->MapPinCard(1, DieTemperatureSlot)) {
		TraceMessage ("DPC MapPinCard FAILED", MESSAGE_TYPE_FATAL);
	}
	//*****************************************************
	//*****************  map pins *************************
	//*****************************************************
	// map pins
	for (i = 0; i < 16;i++)
	{
		ddp->DutPin(1,DieTemperatureSlot,i+1, &pin);
		if ( pin > 0 )
			ddp->UnMapDutPin(1, pin);
			ddp->MapDUTPin (i+1, DieTemperatureSlot, i+1);
	}
  }

	ddp->Init();

	
	const char *patPath = tester->GetFilePath(PATTERNNAME_FANCHECKER);
	ddp->PatternLoad(patPath, DDP_PATTERN_LOAD_SVM);
	ddp->PatternCurrent(patPath);

	SbaSlot1Temperature.slot = 0;
	SbaSlot1Temperature.temperature = 0.0;
	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++) {
		temperatureDPC[i].slot = 0;
		temperatureSBA[i].slot = 0;
		temperatureDPC[i].temperature = 0.0;
		temperatureSBA[i].temperature = 0.0;
	}
	g_testStatus = CCV_PASSED;
	return g_testStatus;
}

extern "C" TESTAPP_API CCV_STATE FanChecker_Finish() 
{   
	const char *patPath = tester->GetFilePath(PATTERNNAME_FANCHECKER);
	ddp->PatternUnLoad(patPath);
	return g_testStatus;
}

