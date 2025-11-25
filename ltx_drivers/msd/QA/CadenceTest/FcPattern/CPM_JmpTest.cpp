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

extern "C" TESTAPP_API void CPM_JmpTest() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	char buff[512];
	BOOL pass = TRUE, oneTestPass = TRUE;
	bool patternStopped;
	int cycleCount;

	char patternPath[512];
	LoadSinglePattern("CPM_TestJmp.do", patternPath);
	ClearWavesetMemories();

	PatternTestProgramClocks();
	PatternTestSetupDCL();
    PatternTestConnectPins();
    
	fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
	WaitmSec(5);

	fx1->BurstEnable(false);	
	fx1->BurstWait(1.0, &patternStopped);
	if (!patternStopped) {
		fx1->ForceIdle();
		sprintf (buff, "CPM Jmp Test FAILED");
		tester->DLog(AUTONUM, buff, 0, U_INT);
		pass = FALSE;
	}
	else {
		cycleCount = 13;
		oneTestPass = TestCycleCount("CPM Jmp Test", cycleCount); 
		sprintf (buff, "CPM Jmp Test ", oneTestPass? "passed" : "FAILED");
		tester->DLog(AUTONUM, buff, oneTestPass ? 1 : 0, U_INT);
		pass = pass && oneTestPass;		
	}
	
	MSD_STATUS sts = fx1->PatternUnload(patternPath);
	sprintf(buff, "Pattern \"%s\" unload.", patternPath);
	TestResult(buff, MSD_OK != sts);

    if (!pass) 
        tester->SetFailed();

	sprintf (buff, "CPM Jmp Test ", pass? "PASSED" : "FAILED");
	tester->DLog(AUTONUM, buff, pass ? 1 : 0, U_INT);
}

