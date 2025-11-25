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

extern "C" TESTAPP_API void CPM_TSetTest() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
//	int32 val;
	ev_multi_int32 mval;
	char buff[512];
    BOOL				    CLOSE = 1, OPEN  = 0;
	MsdChannelIterator i(allSelectedPins);  // needed for pin lists

	MSD_STATUS sts;
	sts = fx1->msd_patterns_clear();
//	sts = fx1->PatternUnload(patternPath);

	TraceOff();
	char patternPath[512];
    GetFilePath("CPM_TSetTest.do", patternPath);
	sts = fx1->PatternLoad(patternPath);
    TraceOff();
	sprintf(buff, "Pattern \"%s\" load.", patternPath);
	TestResult(buff, sts != MSD_OK);

	sts = fx1->PatternCurrent(patternPath);
	sprintf(buff, "Pattern \"%s\" set current", patternPath);
	TestResult(buff, sts != MSD_OK);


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

	TraceMessage("Program clocks", MESSAGE_TYPE_TRACE_IN);
	{
	    fx1->SetMasterClock(MSD_MCLK0, 50.00000e6, MSD_MCLK_EXTERNAL);

	    fx1->SetClock("Time1RZ", 100e-9, 100e-9);
	    fx1->Format(allSelectedPins, FMT_RZ, "Time1RZ");

	    fx1->Delays(allSelectedPins, "Time1RZ", MSD_DRIVE_EDGE, 10e-9, 90e-9);
	    fx1->Delays(allSelectedPins, "Time1RZ", MSD_HIZ_EDGE, 1e-9, 99e-9);
	    fx1->Delays(allSelectedPins, "Time1RZ", MSD_COMPARE_EDGE, 25e-9, 35e-9);

	    fx1->SetClock("Time2RZ", 200e-9, 200e-9);
	    fx1->Format(allSelectedPins, FMT_RZ, "Time2RZ");

	    fx1->Delays(allSelectedPins, "Time1RZ", MSD_DRIVE_EDGE, 10e-9, 190e-9);
	    fx1->Delays(allSelectedPins, "Time1RZ", MSD_HIZ_EDGE, 1e-9, 199e-9);
	    fx1->Delays(allSelectedPins, "Time1RZ", MSD_COMPARE_EDGE, 25e-9, 135e-9);

	    fx1->SetClock("Time1NRZ", 100e-9, 100e-9);
	    fx1->Format(allSelectedPins, FMT_NRZ, "Time1NRZ");

	    fx1->Delays(allSelectedPins, "Time1NRZ", MSD_DRIVE_EDGE, 10e-9, 90e-9);
	    fx1->Delays(allSelectedPins, "Time1NRZ", MSD_HIZ_EDGE, 1e-9, 99e-9);
	    fx1->Delays(allSelectedPins, "Time1NRZ", MSD_COMPARE_EDGE, 25e-9, 35e-9);

	    fx1->SetClock("Time2NRZ", 200e-9, 200e-9);
	    fx1->Format(allSelectedPins, FMT_NRZ, "Time2NRZ");

	    fx1->Delays(allSelectedPins, "Time2NRZ", MSD_DRIVE_EDGE, 10e-9, 190e-9);
	    fx1->Delays(allSelectedPins, "Time2NRZ", MSD_HIZ_EDGE, 1e-9, 199e-9);
	    fx1->Delays(allSelectedPins, "Time2NRZ", MSD_COMPARE_EDGE, 25e-9, 135e-9);

	    fx1->SelectPinClock(allSelectedPins, MSD_T0_CLK);
	}
	TraceMessage("Program clocks end", MESSAGE_TYPE_TRACE_OUT);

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
	
	// CLOSE PE RELAY
	fx1->SetPinRelay (allSelectedPins, FX1_PE, CLOSE, -1);	

    //--------------------------------------------------------------------------

    
//    TraceOn();

		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
		WaitmSec(5);
		fx1->SetPinState(allSelectedPins, MSD_ONE, false);
		WaitmSec(5);

////// put test signal on pin
////	for (int ii=0; ii<10; ii++) {
////		fx1->SetPinState(allSelectedPins, MSD_ZERO, false);
////		WaitmSec(5);
////		fx1->SetPinState(allSelectedPins, MSD_ONE, false);
////		WaitmSec(5);
////	}


//	TestCPMPatternBurstHWDebugMode(0, 16, 16, true);
	TraceMessage("BurstEnable()", MESSAGE_TYPE_TRACE_IN);
	TraceOff();
	fx1->BurstEnable(false);

	TestCycleCountsDebug("AFTER BurstEnable", -1, 1); // expect 0 cycle counts before burst

	fx1->ForceIdle();
	TraceMessage("BurstEnable() done", MESSAGE_TYPE_TRACE_OUT);
	TraceOff();

		// Short circuit pattern burst
	for (int32 cycleCount = 16; cycleCount <= 128; /*cycleCount += 16*/) {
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

