/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "LbSupport.h"          // For DcvLoadboardInterface::
#include "FanChecker.h"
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
EV_Pgid allSelectedPins;

void PecFx_Initialize();
MSD_ETIC_API MSD_STATUS SetPPMUMeasureType (int p1, int p2, int p3);

namespace FanCheckerWrapper
{
	// This function is declared in TestExecApi.h and implemented in
	// /vobs/cx_test_programs/Maintenance/DutSiteCommon/dcv_loadboard/TestExecApi.cpp
	// which does not linked to any library according to build log
	// That's why local version of this function is added.
	void SetDefaultMap()
	{
		if (!fx1) {
			TraceMessage("FX Digital subsystem is not present.",MESSAGE_TYPE_ERROR);
			return;
		}

		//map all pins
		int numPins = 512;
		for (int pin = 0; pin < numPins; pin++) 
			fx1->MapDUTPin(pin, 1, pin);

		ev_SiteInfo sites(1);
		fx1->SetLoadedSites(sites);
		fx1->SetEnabledSites(sites);
	}
};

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
    g_ccvStatus = CheckTempScan (g_slot);
    return g_ccvStatus;
}


extern "C" TESTAPP_API CCV_STATE FanChecker_Initialize() 
{   //Test Program Start 
  int	i;
  
	if(fx1 && fx1->IsLtxFx ())
	{
		//map all pins
		FanCheckerWrapper::SetDefaultMap();

		g_firstBoardSlot = 0;
		for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
		{
				if (isInstrCompatible(i))
				{
					if (g_firstBoardSlot==0)
					{
						allSelectedPins=fx1->GetPinsForSlot(i);
						g_firstBoardSlot=i;
					}
					else
					{
						allSelectedPins+=fx1->GetPinsForSlot(i);
					}
				}
		}
		//Initialize PEC
		PecFx_Initialize();
		SetPPMUMeasureType (1,1,1);
	} else {
		SbaSlot1Temperature.slot = 0;
	}

	SbaSlot1Temperature.temperature = 0.0;
	for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++) 
	{
		temperatureDPC[i].slot = 0;
		temperatureSBA[i].slot = 0;
		temperatureDPC[i].temperature = 0.0;
		temperatureSBA[i].temperature = 0.0;
	}
	return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE FanChecker_Finish() 
{   //Test Program Finish 
    return g_ccvStatus;
}
