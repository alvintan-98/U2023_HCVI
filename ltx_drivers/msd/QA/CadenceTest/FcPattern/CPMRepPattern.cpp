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

extern "C" TESTAPP_API void CPMRepPattern() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.

	char buff[512];
    BOOL CLOSE = 1, OPEN  = 0;
	BOOL pass = TRUE, oneTestPass = TRUE;
	MSD_STATUS sts; 
	bool patternStopped;
	MsdChannelIterator i(allSelectedPins);  // needed for pin lists
	TraceOff();

	char patternPath[512];
	LoadSinglePattern("CPMRepeat.do", patternPath);
	ClearWavesetMemories();

	PatternTestProgramClocks();
	PatternTestSetupDCL();
    PatternTestConnectPins();
    
	fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
	WaitmSec(5);

	char startLabel[32];
	int cycleCount;
	int repCount;
	for (repCount = 2; repCount <= 5; repCount++) {
		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(5);

		sprintf(startLabel, "Start%d", repCount);
		fx1->BurstEnableAt(startLabel);	
		fx1->BurstWait(1.0, &patternStopped);
		if (!patternStopped) {
			fx1->ForceIdle();
			sprintf (buff, "CPM repeat %d test FAILED", repCount);
			tester->DLog(AUTONUM, buff, 0, U_INT);
			pass = FALSE;
		}
		else {
			sprintf(buff, "BurstEnableAt(\"%s\")", startLabel);

			cycleCount = repCount * repCount + 1;
			oneTestPass = TestCycleCount(buff, cycleCount); 
			sprintf (buff, "CPM repeat %d test %s ", repCount, oneTestPass? "passed" : "FAILED");
			tester->DLog(AUTONUM, buff, oneTestPass ? 1 : 0, U_INT);
			pass = pass && oneTestPass;
		}
	}

	repCount = 1;
	do {
		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(5);

		sprintf(startLabel, "Start%dk", repCount);
		fx1->BurstEnableAt(startLabel);	
		fx1->BurstWait(1.0, &patternStopped);
		if (!patternStopped) {
			fx1->ForceIdle();
			sprintf (buff, "CPM repeat %d test FAILED", repCount * 1024);
			tester->DLog(AUTONUM, buff, 0, U_INT);
			pass = FALSE;
		}
		else {
			sprintf(buff, "BurstEnableAt(\"%s\")", startLabel);

			cycleCount = ((repCount * 1024) - 1) * 3 + 1;
			oneTestPass = TestCycleCount(buff, cycleCount); 
			sprintf (buff, "CPM repeat %d test %s ", repCount * 1024, oneTestPass? "passed" : "FAILED");
			tester->DLog(AUTONUM, buff, oneTestPass ? 1 : 0, U_INT);
			pass = pass && oneTestPass;
		}
		repCount *= 4;
	} while (repCount <= 64);

	sts = fx1->PatternUnload(patternPath);
	sprintf(buff, "Pattern \"%s\" unload.", patternPath);
	TestResult(buff, MSD_OK != sts);

    if (!pass) 
        tester->SetFailed();

	sprintf (buff, "CPM Repeat Test %s ", pass? "PASSED" : "FAILED");
	tester->DLog(AUTONUM, buff, pass ? 1 : 0, U_INT);
}

