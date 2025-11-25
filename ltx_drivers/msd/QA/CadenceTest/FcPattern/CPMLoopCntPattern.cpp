// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "PatternCommon.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void CPMLoopCntPattern() 
{   // Load pattern using loop counters
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	char buff[512];
	BOOL pass = TRUE, oneTestPass = TRUE;
	bool patternStopped;
	int cycleCount;
	MSD_STATUS sts;
//	MsdChannelIterator i(allSelectedPins);  // needed for pin lists

	char patternPath[512];
	LoadSinglePattern("CPM_TestLoops.do", patternPath);
	ClearWavesetMemories();

	PatternTestProgramClocks();
	PatternTestSetupDCL();
    PatternTestConnectPins();
    
	fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
	WaitmSec(5);

	char startLabel[32];
	for (int loopCounterNo = 1; loopCounterNo <= 4; loopCounterNo++) {			
		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(5);

		sprintf(startLabel, "Loop%d", loopCounterNo);
		fx1->BurstEnableAt(startLabel);	
		fx1->BurstWait(1.0, &patternStopped);
		if (!patternStopped) {
			fx1->ForceIdle();
			sprintf (buff, "CPM Loop Counter %d Test FAILED", loopCounterNo);
			tester->DLog(AUTONUM, buff, 0, U_INT);
			pass = FALSE;
		}
		else {
			sprintf(buff, "CPM Loop Counter %d Test", loopCounterNo);

			cycleCount = loopCounterNo + 6;
			oneTestPass = TestCycleCount(buff, cycleCount); 
			sprintf (buff, "CPM Loop Counter %d Test %s ", loopCounterNo, oneTestPass? "passed" : "FAILED");
			tester->DLog(AUTONUM, buff, oneTestPass ? 1 : 0, U_INT);
			pass = pass && oneTestPass;
		}
	}

	// Load loop counters and read them back
	int lcntValue = 0;
	for (int loopCounterNo = 1; loopCounterNo <= 4; loopCounterNo++) {			
		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(5);

		sprintf(startLabel, "Load%d", loopCounterNo);
		fx1->BurstEnableAt(startLabel);	
		fx1->BurstWait(1.0, &patternStopped);
		if (!patternStopped) {
			fx1->ForceIdle();
			sprintf (buff, "CPM Load Loop Counter %d Test FAILED", loopCounterNo);
			tester->DLog(AUTONUM, buff, 0, U_INT);
			pass = FALSE;
		}
		else {
			fx1->ReadLoopCounter(loopCounterNo, &lcntValue);
			oneTestPass = (lcntValue == loopCounterNo * 7);

			sprintf(buff, "Loop counter %d value is %d", loopCounterNo, lcntValue);
			TestResult(buff, !oneTestPass);

			sprintf (buff, "CPM Load Loop Counter %d Test %s ", loopCounterNo, oneTestPass? "passed" : "FAILED");
			tester->DLog(AUTONUM, buff, oneTestPass ? 1 : 0, U_INT);
			pass = pass && oneTestPass;
		}
	}

	sts = fx1->PatternUnload(patternPath);
	sprintf(buff, "Pattern \"%s\" unload.", patternPath);
	TestResult(buff, MSD_OK != sts);

	if (!pass) 
        tester->SetFailed();

	sprintf (buff, "CPM Loop Counter Test %s ", pass? "PASSED" : "FAILED");
	tester->DLog(AUTONUM, buff, pass ? 1 : 0, U_INT);
}
