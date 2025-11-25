// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "PatternCommon.h"
#include "EVm_Iterator.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void DPMO_BurstTest() 
{   // Burst pattern from DPM
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	char buff[512];
	BOOL pass = TRUE;
	MsdChannelIterator i(allSelectedPins);  // needed for pin lists
	TraceOff();

	char cpmPath[512];
	char dpmPath[512];
	TraceOn();
	LoadSinglePattern("DPMO_BurstTest.do", dpmPath);
//	LoadSinglePattern("DPMO_RepTest.do", dpmPath);
//    GetFilePath("CPM_BurstTest.do", cpmPath);

	fx1->PatternLoad(cpmPath);

	TraceOff();
	ClearWavesetMemories();

	TraceMessage("Program clocks", MESSAGE_TYPE_TRACE_IN);
	{
	    fx1->SetMasterClock(MSD_MCLK0, 50.00000e6, MSD_MCLK_EXTERNAL);

	    fx1->SetClock("Time1", 100e-9, 100e-9);
	    fx1->Format(allSelectedPins, FMT_RZ, "Time1");

	    fx1->Delays(allSelectedPins, "Time1", MSD_DRIVE_EDGE, 10e-9, 90e-9);
	    fx1->Delays(allSelectedPins, "Time1", MSD_HIZ_EDGE, 1e-9, 99e-9);
	    fx1->Delays(allSelectedPins, "Time1", MSD_COMPARE_EDGE, 25e-9, 35e-9);
	    fx1->SelectPinClock(allSelectedPins, MSD_T0_CLK);
	}
	TraceMessage("Program clocks end", MESSAGE_TYPE_TRACE_OUT);

	PatternTestSetupDCL();
    PatternTestConnectPins();

//	fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
//	WaitmSec(5);
//	fx1->SetPinState(allSelectedPins, MSD_ONE, false);
//	WaitmSec(5);

//	fx1->PatternCurrent(dpmPath);
	fx1->BurstEnable(false);	
	fx1->BurstWait(3, NULL);
//	DebugWaitForPatternBurst();
	fx1->ForceIdle();

	for (int ii = 64; ii < 256; ii+=16) {
		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(5);
		TraceOn();		
		TestDPMOPatternBurstHWDebugMode(0, 64, 512, true);
		TraceOff();
	}

	MSD_STATUS sts = fx1->PatternUnload(cpmPath);
	sprintf(buff, "Pattern \"%s\" unload.", cpmPath);
	TestResult(buff, MSD_OK != sts);
	sts = fx1->PatternUnload(dpmPath);
	sprintf(buff, "Pattern \"%s\" unload.", dpmPath);
	TestResult(buff, MSD_OK != sts);

    if (pass) {
        sprintf (buff, "DPMO_BurstTest PASSED");
        tester->DLog(AUTONUM, buff, 1, U_INT);
    }
    else {
        tester->SetFailed();
	    sprintf (buff, "DPMO_BurstTest FAILED");
        tester->DLog(AUTONUM, buff, 0, U_INT);
    }
}

