// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "FcPattern.h"
#include "FX1/EVm_Iterator.h"
#include "PecFx_Common.h"
#include "PatternCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void CPM_TestFails() 
{   // Test fail processing
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
//	int32 val;
	ev_multi_int32 mval;
	char buff[512];
	MsdChannelIterator i(allSelectedPins);  // needed for pin lists

	char patternPath[512];
	LoadSinglePattern("CPM_FailTest.do", patternPath);
	ClearWavesetMemories();

	TraceMessage("Program clocks", MESSAGE_TYPE_TRACE_IN);
	TraceOff();
	MSD_STATUS sts;

	const char TDrive[] = "TDrive";
	const char TComp[] = "TComp";

	fx1->SetMasterClock(MSD_MCLK0, 50.00000e6, MSD_MCLK_EXTERNAL);
/*
      DrvStart1                  Cmp2 Cmp2  DrvStop1  HIZ2 HIZ2
        |                          |~~~|       |       |    |    
	|----------------------------|----------------------------|----
    0                         T0=200                        T0=400
	 N=     1                                     2                  3 

	Cycles 1, 3, 5 drive, cycles 2, 4, 6 - compare
	Drive Stop edge from drive cycles is placed after the compare window in the next cycle
*/
	sts = fx1->SetClock(TDrive, 200e-9, 200e-9);
	sprintf(buff, "Period Time1 200ns");
	TestResult(buff, MSD_OK != sts);

	fx1->Format(allSelectedPins, FMT_RZ, TDrive);
	sprintf(buff, "Format Time1 RZ");
	TestResult(buff, MSD_OK != sts);

	fx1->Delays(allSelectedPins, TDrive, MSD_DRIVE_EDGE, 10e-9, 300e-9);
	sprintf(buff, "Drive delays Time1");
	TestResult(buff, MSD_OK != sts);

	fx1->Delays(allSelectedPins, TDrive, MSD_HIZ_EDGE, 1e-9, 320e-9);
	sprintf(buff, "HIZ delays Time1");
	TestResult(buff, MSD_OK != sts);

	fx1->Delays(allSelectedPins, TDrive, MSD_COMPARE_EDGE, 25e-9, 35e-9);
	sprintf(buff, "Compare delays Time1");
	TestResult(buff, MSD_OK != sts);

	fx1->SetClock(TComp, 200e-9, 200e-9);
	sprintf(buff, "Period Time2 200ns");
	TestResult(buff, MSD_OK != sts);

	// Work around Andy's bug in SetDelays
	fx1->WriteInt32Register(FATSPTR, allSelectedPins, 0x82);
	fx1->Format(allSelectedPins, FMT_RZ, TComp);
	sprintf(buff, "Format TComp RZ");
	TestResult(buff, MSD_OK != sts);

	fx1->Delays(allSelectedPins, TComp, MSD_DRIVE_EDGE, 150e-9, 160e-9);
	sprintf(buff, "Drive delays TComp");
	TestResult(buff, MSD_OK != sts);

	fx1->Delays(allSelectedPins, TComp, MSD_COMPARE_EDGE, 25e-9, 50e-9);
	sprintf(buff, "Compare delays TComp");
	TestResult(buff, MSD_OK != sts);

	fx1->Delays(allSelectedPins, TComp, MSD_HIZ_EDGE, 140e-9, 180e-9);
	sprintf(buff, "HIZ delays TComp");
	TestResult(buff, MSD_OK != sts);

	fx1->SelectPinClock(allSelectedPins, MSD_T0_CLK);

	TraceMessage("Program clocks end", MESSAGE_TYPE_TRACE_OUT);
	TraceOff();

	PatternTestSetupDCL();
	PatternTestConnectPins();

	fx1->UnMaskPins(allSelectedPins);
	fx1->FirstFail(MSD_FIRST_FAIL_CONTINUE);
//	fx1->MaskPins(0);

	bool globalFail = false;
	ev_multi_boolean* pinFail = new  ev_multi_boolean[allSelectedPins.NumPins()];
	ev_multi_int32* pinFailCount = new  ev_multi_int32[allSelectedPins.NumPins()];

	for (int ii=0; ii<100; ii++) {
		TraceMessage("BurstEnable()", MESSAGE_TYPE_TRACE_IN);	
		fx1->BurstEnable(false);
		fx1->BurstWait(1, NULL);
		fx1->ForceIdle();
		TraceMessage("BurstEnable() done", MESSAGE_TYPE_TRACE_OUT);
	
		fx1->ReadGlobalFail(&globalFail);
		fx1->ReadFails(allSelectedPins, pinFail);
		fx1->ReadFailCount(allSelectedPins, pinFailCount);

		sprintf(buff, "Global fail is %s", globalFail? "TRUE" : "FALSE");
		TraceMessage(buff, MESSAGE_TYPE_INFO);

		for (i.Start(); !i.Done(); i.Next()) {
			sprintf(buff, "Chan %d  Failed = %s FailCount = %d", i.Channel(), 
				pinFail[i.PinIndex()][i.Site()]? "TRUE" : "FALSE", pinFailCount[i.PinIndex()][i.Site()]);
			TraceMessage(buff, MESSAGE_TYPE_INFO);
		}

		TestCycleCountsDebug("AFTER BurstEnable()", -1, 1); // expect 0 cycle counts before burst
		
	}

	delete[] pinFail;
	delete[] pinFailCount;
	// Short circuit pattern burst
	for (int32 cycleCount = 16; cycleCount <= 128; cycleCount += 16) {
		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(1);
		TestCPMPatternBurstHWDebugMode(0, cycleCount, cycleCount);
		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(1);
	}

	sts = fx1->PatternUnload(patternPath);
	sprintf(buff, "Pattern \"%s\" unload.", patternPath);
	TestResult(buff, MSD_OK != sts);
}

