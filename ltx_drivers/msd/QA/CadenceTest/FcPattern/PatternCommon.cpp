#include "StdAfx.h"

#include "PatternCommon.h"


void PatternTestProgramClocks()
{
	TraceMessage("Program clocks", MESSAGE_TYPE_TRACE_IN);
    fx1->SetMasterClock(MSD_MCLK0, 50.00000e6, MSD_MCLK_INTERNAL);

	fx1->SetClock("Time1", 100e-9, 100e-9);
	fx1->Format(allSelectedPins, FMT_RZ, "Time1");

	fx1->Delays(allSelectedPins, "Time1", MSD_DRIVE_EDGE, 10e-9, 90e-9);
	fx1->Delays(allSelectedPins, "Time1", MSD_HIZ_EDGE, 1e-9, 99e-9);
	fx1->Delays(allSelectedPins, "Time1", MSD_COMPARE_EDGE, 25e-9, 35e-9);
	fx1->SelectPinClock(allSelectedPins, MSD_T0_CLK);

	TraceMessage("Program clocks end", MESSAGE_TYPE_TRACE_OUT);
}

char* LoadSinglePattern(const char* pattern, char* patternPath)
{
	char buff[512];
    GetFilePath(pattern, patternPath);

    MSD_STATUS sts;
	sts = fx1->msd_patterns_clear();

	sts = fx1->PatternLoad(patternPath);
	sprintf(buff, "Pattern \"%s\" load.", patternPath);
	TestResult(buff, sts != MSD_OK);

	sts = fx1->PatternCurrent(patternPath);
	sprintf(buff, "Pattern \"%s\" set current", patternPath);
	TestResult(buff, sts != MSD_OK);
	return patternPath;
}

void PatternTestSetupDCL()
{
    BOOL CLOSE = TRUE, OPEN  = FALSE;

    //---INITIALIZE PEC_FX BOARD to known state ------------------------------------
	// Initialize all channels DCL Levels to ZERO first
    fx1->SetLevels (allSelectedPins, MSD_VOH, (float)0.00);	
    fx1->SetLevels (allSelectedPins, MSD_VOL, (float)0.00);
	fx1->SetLevels (allSelectedPins, MSD_VIH, (float)0.00);	 
	fx1->SetLevels (allSelectedPins, MSD_VIL, (float)0.00);	 
    fx1->SetLevels (allSelectedPins, MSD_VREF,(float)0.00);	
    fx1->SetLevels (allSelectedPins, MSD_IOH, (float)0.00);	
	fx1->SetLevels (allSelectedPins, MSD_IOL, (float)0.00);	 
	fx1->SetLevels (allSelectedPins, MSD_VT,  (float)0.00);	 
    fx1->SetLevels (allSelectedPins, MSD_TCH, (float)0.00);
    fx1->SetLevels (allSelectedPins, MSD_TCL, (float)0.00);


	// Open all relays
	fx1->SetPinRelay (allSelectedPins, FX1_CALBUSHI, OPEN, -1); 
    fx1->SetPinRelay (allSelectedPins, FX1_CALBUSLO, OPEN, -1); 
	fx1->SetPinRelay (allSelectedPins, FX1_PE, OPEN, -1);	
	fx1->SetPinRelay (allSelectedPins, FX1_MEAS, OPEN, -1);
	fx1->SetPinRelay (allSelectedPins, FX1_BUS, OPEN, -1);

	// Initialize all channels DCL Levels
    fx1->SetLevels (allSelectedPins, MSD_VOH, (float)4.50);	
    fx1->SetLevels (allSelectedPins, MSD_VOL, (float)2.50);
	fx1->SetLevels (allSelectedPins, MSD_VIH, (float)5.00);	 
	fx1->SetLevels (allSelectedPins, MSD_VIL, (float)0.00);	 
    fx1->SetLevels (allSelectedPins, MSD_VREF,(float)3.50);	
    fx1->SetLevels (allSelectedPins, MSD_IOH, (float)10.00);	
	fx1->SetLevels (allSelectedPins, MSD_IOL, (float)10.00);	 
	fx1->SetLevels (allSelectedPins, MSD_VT,  (float)3.00);	 
    fx1->SetLevels (allSelectedPins, MSD_TCH, (float)6.50);
    fx1->SetLevels (allSelectedPins, MSD_TCL, (float)-2.00);

    // RESET DCLs
	// Clear DCLs
    fx1->WriteInt32Register(DCLCR ,allSelectedPins,0x54A);
	// Disable load on DCLs
	fx1->WriteInt32Register(DCLCR,allSelectedPins,0xC);
	
	// Set up DCLs to drive at 50% slew rate
	fx1->WriteInt32Register(DCLCR,allSelectedPins,0x60);
	
    //--------------------------------------------------------------------------
}

void ClearWavesetMemories()
{
	// Clear waveset memories
	for (int waveset = 0; waveset < 128; waveset++) {
		fx1->WriteInt32Register(FATSPTR, allSelectedPins, 0x80 | waveset);

		// Clear drive events
		fx1->WriteInt32Register(TGD12EV, allSelectedPins, 0x00A000A0);
		fx1->WriteInt32Register(TGD34EV, allSelectedPins, 0x00A000A0);

		// Clear response events
		fx1->WriteInt32Register(TGR12EV, allSelectedPins, 0x00A000A0);
		fx1->WriteInt32Register(TGR34EV, allSelectedPins, 0x00A000A0);

		fx1->WriteInt32Register(TGD1, allSelectedPins, 0x00);
		fx1->WriteInt32Register(TGD2, allSelectedPins, 0x00);
		fx1->WriteInt32Register(TGD3, allSelectedPins, 0x00);
		fx1->WriteInt32Register(TGD4, allSelectedPins, 0x00);

		fx1->WriteInt32Register(TGR1, allSelectedPins, 0x00);
		fx1->WriteInt32Register(TGR2, allSelectedPins, 0x00);
		fx1->WriteInt32Register(TGR3, allSelectedPins, 0x00);
		fx1->WriteInt32Register(TGR4, allSelectedPins, 0x00);
	}
}

void PatternTestConnectPins()
{
	TraceOn();
	TraceMessage("Close PE relay", MESSAGE_TYPE_INFO);
	fx1->SetPinRelay(allSelectedPins, FX1_PE, true, -1);
//	fx1->SetPinPaths(allSelectedPins, MSD_CONN_DUT, MSD_CONNECT, 0);
}


void DebugWaitForPatternBurst()
{
	char buff[512];
	int32 val;
	int ii = 0;
	do {
		WaitmSec(1);
		val = fx1->ReadInt32Register(_TSSMODE4, 0)[1];
		ii++;
	} while ((val & 0x01) && (ii < 1000));

	sprintf(buff, "Burst done in %d msec.", ii);
	TraceMessage(buff, MESSAGE_TYPE_INFO);
}


BOOL TestCPMPatternBurstHWDebugMode(int32 startAddr, int32 vectorCount, int32 cycleCount, bool useTimeout)
{
	char buff[512];
	BOOL result = false;
	sprintf(buff, "Prepare CPM pattern burst in debug mode from addr 0x%x, 0x%x vectors", startAddr, vectorCount); 
	TraceMessage(buff, MESSAGE_TYPE_INFO);

	// Enable short circuit mode
	fx1->WriteInt32Register(PSTT, 0x18000000);

	// Bit-push the pattern sequence 
	fx1->WriteInt32Register(DPASTR, 0);
	fx1->WriteInt32Register(SQSA, 0x80000000); // this is th one and only pattern, set EndBit
	fx1->WriteInt32Register(SQSO, 0x00); // no DPM patterns to execute

	// Write CPM stopAddr , startAddr to SQCN
	int32 sqcnVal = ((startAddr + vectorCount - 1) << 16) | startAddr;
	fx1->WriteInt32Register(SQCN, sqcnVal); 
	
	// set pattern sequence start address
	fx1->WriteInt32Register(SQST, 0x00);

	// set Run bit in PatGen mode, asserts DOIT
	fx1->WriteInt32Register(TSSMODE, 0x03);

	if (useTimeout) {
		WaitmSec(3000);
		sprintf(buff, "Timeout 3000 msec.");
		TraceMessage(buff, MESSAGE_TYPE_INFO);
	}
	else
		DebugWaitForPatternBurst();
	MSD_STATUS sts = fx1->ForceIdle();
	WaitmSec(1);

	result = TestCycleCountsDebug("AFTER ForceIdle", cycleCount, 0); // expect non-zero cycle counts after burst
	return result;
}

BOOL TestDPMOPatternBurstHWDebugMode(int32 startAddr, int32 vectorCount, int32 cycleCount, bool useTimeout)
{
	char buff[512];
	BOOL result = false;
	sprintf(buff, "Prepare DPMO pattern burst in debug mode from addr 0x%x, 0x%x vectors", startAddr, vectorCount); 
	TraceMessage(buff, MESSAGE_TYPE_INFO);

	TraceOn();
	// Bit-push the pattern sequence 
	int32 seqStart = 0x10000;
	int32 sqsaVal = 0x80000000 | startAddr; // this is the one and only pattern, set EndBit and start Addr
	int32 sqsoVal = 0x40000000 | (startAddr + vectorCount - 1); // set DPM pattern type and end Addr
	int32 sqcnVal = cycleCount;  // write cycle counter to SQCN

	fx1->WriteInt32Register(DPASTR, seqStart);
	fx1->WriteInt32Register(SQSA, sqsaVal); 
	fx1->WriteInt32Register(SQSO, sqsoVal); 
	fx1->WriteInt32Register(SQCN, sqcnVal); 
	
	// set pattern sequence start address
	fx1->WriteInt32Register(SQST, seqStart);

	// set Run bit in PatGen mode, asserts DOIT
	fx1->WriteInt32Register(TSSMODE, 0x03);

	TraceOff();
	if (useTimeout) {
		WaitmSec(3000);
		sprintf(buff, "Timeout 3000 msec.");
		TraceMessage(buff, MESSAGE_TYPE_INFO);
	}
	else
		DebugWaitForPatternBurst();
	MSD_STATUS sts = fx1->ForceIdle();
	WaitmSec(1);

	result = TestCycleCountsDebug("AFTER ForceIdle", cycleCount, 0); // expect non-zero cycle counts after burst
	return result;
}


BOOL TestCycleCount (const char* msg, int32 expected)
{
	char buff[512] = "";
	BOOL result = FALSE;

	TraceOff();
	// Read PatGen cycle counter again
	int32 countA4;
	fx1->ReadCycleCount(&countA4);
	// all cycle counters are the same
	if (expected > 0)
		sprintf(buff, "Cycle count %s = 0x%x, expected 0x%x", msg, countA4, expected);
	else
		sprintf(buff, "Cycle count %s = 0x%x", msg, countA4);
	result = (countA4 == expected) || (expected < 0);
	TestResult(buff, !result);
	return result;
}


BOOL TestCycleCountsDebug (const char* msg, int32 expected, UINT waitmSec)
{
	char buff[512] = "";
	BOOL result = FALSE;
	if (waitmSec)
		WaitmSec(waitmSec);

	TraceOff();

	// Read PatGen cycle counter again
	int32 countA4 = fx1->ReadInt32Register(_TSTCA4, 0)[1];
	int32 countB4 = fx1->ReadInt32Register(_TSTCB4, 0)[1];
	int32 countA16 = fx1->ReadInt32Register(_TSTCA16, 0)[1];
	int32 countB16 = fx1->ReadInt32Register(_TSTCB16, 0)[1];

	if (countA4 == countB4 && countA4 == countA16 && countA4 == countB16) {
		// all cycle counters are the same
		if (expected > 0)
			sprintf(buff, "Cycle count %s = 0x%x, expected 0x%x", msg, countA4, expected);
		else
			sprintf(buff, "Cycle count %s = 0x%x", msg, countA4);
		result = (countA4 == expected) || (expected < 0);
		TestResult(buff, !result);
	}
	else {
		// got different cycle counts
		result = (expected < 0);
		if (expected > 0)
			sprintf(buff, "Cycle count A Channel PatGen %s = 0x%x, expected 0x%x", msg, countA4, expected);
		else
			sprintf(buff, "Cycle count A Channel PatGen %s = 0x%x", msg, countA4);
		TestResult(buff, (countA4 != expected) && (expected >= 0));

		if (expected > 0)
			sprintf(buff, "Cycle count B Channel PatGen %s = 0x%x, expected 0x%x", msg, countB4, expected);
		else
			sprintf(buff, "Cycle count B Channel PatGen %s = 0x%x", msg, countB4);
		TestResult(buff, (countB4 != expected) && (expected >= 0));

		if (expected > 0)
			sprintf(buff, "Cycle count A Control PatGen %s = 0x%x, expected 0x%x", msg, countA16, expected);
		else
			sprintf(buff, "Cycle count A Control PatGen %s = 0x%x", msg, countA16);
		TestResult(buff, (countA16 != expected) && (expected >= 0));

		if (expected > 0)
			sprintf(buff, "Cycle count B Control PatGen %s = 0x%x, expected 0x%x", msg, countB16, expected);
		else
			sprintf(buff, "Cycle count B Control PatGen %s = 0x%x", msg, countB16);
		TestResult(buff, (countB16 != expected) && (expected >= 0));
	}
	return result;
}

void TestTraceMessage(char* msg)
{
	TraceMessage(msg, MESSAGE_TYPE_INFO);
}

void TestTraceErrorMessage(char* msg)
{
	TraceMessage(msg, MESSAGE_TYPE_ERROR);
}

void TestResult(const char* msg, bool fail)
{
	string s(msg);	
	if (fail){
		s += " FAILED";
		TraceMessage(s.c_str(),MESSAGE_TYPE_ERROR);
	}
	else {
		s += " ok";
		TraceMessage(s.c_str(),MESSAGE_TYPE_INFO);
	}
}

void TraceOn()
{
	fx1->SetTraceFunc(TestTraceMessage);
	fx1->SetTraceErrorFunc(TestTraceErrorMessage);
}

void TraceOff()
{
	fx1->SetTraceFunc(NULL);
	fx1->SetTraceErrorFunc(NULL);
}
