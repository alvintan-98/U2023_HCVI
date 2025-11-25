#ifndef PATTERNCOMMON_H
#define PATTERNCOMMON_H

#include "StdAfx.h"
#include "TestExecApi.h"

extern EV_Pgid allSelectedPins;

void TestTraceMessage(char* msg);
void TestTraceErrorMessage(char* msg);
void TraceOn();
void TraceOff();
void TestResult(const char* msg, bool fail);

void PatternTestProgramClocks();
void PatternTestSetupDCL();
char* LoadSinglePattern(const char* pattern, char* patternPath);
void DebugWaitForPatternBurst();
void PatternTestConnectPins();
void ClearWavesetMemories();

BOOL TestCycleCount (const char* msg, int32 expected);
BOOL TestCycleCountsDebug (const char* msg, int32 expected, UINT waitmSec = 1000);
BOOL TestCPMPatternBurstHWDebugMode(int32 startAddr, int32 vectorCount, int32 cycleCount, bool useTimeout = false);
BOOL TestDPMOPatternBurstHWDebugMode(int32 startAddr, int32 vectorCount, int32 cycleCount, bool useTimeout = false);


#endif //PATTERNCOMMON_H
