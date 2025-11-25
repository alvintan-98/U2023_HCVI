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

extern "C" TESTAPP_API void CPMBurstTest() 
{   // Burst 4 patterns of increasing length
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
    BOOL useDPM = TRUE;
	char buff[512];
	BOOL pass = TRUE, oneTestPass = TRUE;
	bool patternStopped;

	char patternPath[512];
	LoadSinglePattern("CPM_BurstTest.do", patternPath);
	ClearWavesetMemories();

	PatternTestProgramClocks();
	PatternTestSetupDCL();
    PatternTestConnectPins();
    
	fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
	WaitmSec(5);

    fx1->SetPinState(allSelectedPins, MSD_ONE, false);
    WaitmSec(5);

    fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
    WaitmSec(5);

    fx1->BurstEnable(false);	
	fx1->BurstWait(1.0, &patternStopped);
	if (!patternStopped) {
		fx1->ForceIdle();
		sprintf (buff, "CPM BurstEnable() test FAILED");
		tester->DLog(AUTONUM, buff, 0, U_INT);
		pass = FALSE;
	}
	else {
		if (useDPM) {
			oneTestPass = TestCycleCount("BurstEnable()", 0x10); // expect 16 cycles in regular burst
			sprintf (buff, "CPM BurstEnable() test %s ", oneTestPass? "passed" : "FAILED");
			tester->DLog(AUTONUM, buff, oneTestPass ? 1 : 0, U_INT);
			pass = pass && oneTestPass;
		}
	}
	if (useDPM) {
		char startLabel[32];
		for (int cycleCount = 16; cycleCount <= 64; cycleCount += 16) {			
			fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
			WaitmSec(5);

			sprintf(startLabel, "Start%d", cycleCount);
			fx1->BurstEnableAt(startLabel);	
			fx1->BurstWait(1.0, &patternStopped);
			if (!patternStopped) {
				fx1->ForceIdle();
				sprintf (buff, "CPM BurstEnableAt(\"%s\") test FAILED", startLabel);
				tester->DLog(AUTONUM, buff, 0, U_INT);
				pass = FALSE;
			}
			else {
				sprintf(buff, "BurstEnableAt(\"%s\")", startLabel);
				oneTestPass = TestCycleCount(buff, cycleCount); 
				sprintf (buff, "CPM BurstEnableAt(\"%s\") test %s ", startLabel, oneTestPass? "passed" : "FAILED");
				tester->DLog(AUTONUM, buff, oneTestPass ? 1 : 0, U_INT);
				pass = pass && oneTestPass;
			}
		}
	}
	else {
		pass = pass && TestCPMPatternBurstHWDebugMode(0, 256, 16, false);
		pass = pass && TestCPMPatternBurstHWDebugMode(0 + 16, 256, 32, false);
		pass = pass && TestCPMPatternBurstHWDebugMode(0 + 16 + 32, 256, 48, false);
		pass = pass && TestCPMPatternBurstHWDebugMode(0 + 16 + 32 + 48, 256, 64, false);
	}
	MSD_STATUS sts = fx1->PatternUnload(patternPath);
	sprintf(buff, "Pattern \"%s\" unload.", patternPath);
	TestResult(buff, MSD_OK != sts);

    if (!pass) 
        tester->SetFailed();

	sprintf (buff, "CPM_BurstTest %s ", pass? "PASSED" : "FAILED");
	tester->DLog(AUTONUM, buff, pass ? 1 : 0, U_INT);
}

