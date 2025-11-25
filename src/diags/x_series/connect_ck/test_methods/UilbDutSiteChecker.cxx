/*
 * Copyright (c) 2008 LTX Corporation.
 * All Rights Reserved
 */

#include "StdAfx.h"
#include "TestExecApi.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "UilbDutSiteChecker.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(32+1);

#ifdef    FX1
	if (!fx1)
		return;

	fx1->Init();

	//map all 512 pins
	SetDefaultMap();
#endif /* FX1 */
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

