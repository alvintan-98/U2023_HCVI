/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "FcPattern.h"
#include "FX1/EVm_Iterator.h"
#include "PecFx_Common.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter
UINT g_ccvStatus = CCV_ABORTED;
UINT g_firstBoardSlot = 0;
UINT g_slot = 0;

#include "Pgid.hxx"
#include "PatternCommon.h"

EV_Pgid allSelectedPins;
extern "C" TESTAPP_API void InitHardware();
extern void PecFx_Initialize();

void tr_system_reset_stub();

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}

extern "C" TESTAPP_API void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.
	if (!fx1)
		return;

	TraceOff();
	fx1->Init();

#ifdef WIN32
	//map all 512 pins
	SetDefaultMap();
	g_firstBoardSlot = 0;

	for (int i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
    {
            if (pecfx->IsPecfx(i))
				if (g_firstBoardSlot==0)
				{
					allSelectedPins=fx1->GetPinsForSlot(i);
					g_firstBoardSlot=i;
				}
			else
	               allSelectedPins+=fx1->GetPinsForSlot(i);
    }

	int chan1;
	{
		MsdChannelIterator ch(allSelectedPins);
		chan1 = ch.Start();
	}

	fx1->UnMap();

	ev_SiteInfo sites(1);
	fx1->SetLoadedSites(sites);
	fx1->SetEnabledSites(sites);

	// map pins 0..15 to the first available pin card
	char buff[512];
	for (int i = 0; i < 16; i++) {
		fx1->MapDUTPin(i, 1, chan1 + i);
		sprintf(buff, "Using pin %d mapped to channel %d", i, chan1 + i);
		TraceMessage(buff, MESSAGE_TYPE_INFO);
	}
#else
    char buff[512];
    allSelectedPins = fx1->CreatePgid("0..512");
    MsdPinIterator pins(allSelectedPins);
    for (pins.Start(); !pins.Done(); pins.Next()) {
        sprintf(buff, "Using pin %d mapped to channel %d", (int)pins.Pin(), pins.Pin().GetTCNum(1));
        TraceMessage(buff, MESSAGE_TYPE_INFO);
    }
#endif

	InitHardware();
}

extern "C" TESTAPP_API BOOL SetupCheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Setup for when slot is specified, and mode variable can be ignored.
    // Ignor or delete if this is not a check / cal program.
    g_slot = slot;
	return FALSE;
}

extern "C" TESTAPP_API BOOL CheckCalVerify(int slot, VERIFY_TYPE type) 
{   // Test Head board check/calibration/verify code goes here.
    // Ignor or delete if this is not a check / cal program.
	if (!fx1)
	{
		TraceMessage("FX Digital subsystem is not present.",MESSAGE_TYPE_ERROR);
		return FALSE;
	}
  
	return g_ccvStatus;
}

extern "C" TESTAPP_API void RunTest() 
{
	if (!fx1)
	{
		TraceMessage("FX Digital subsystem is not present.",MESSAGE_TYPE_ERROR);
	}
	// Main Test Program Start 
    // Start writing your test program here.
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends

	if (fx1) 
		TraceOff();

	return g_ccvStatus;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

static UINT GetSlotNumber ()
{   // logic required to determine wheather slot number has been set by system or mode variable.
	if (!fx1)
		return 0;

    if (g_slot)
        return g_slot;
    char message[128];
    UINT slot = 0;
    slot = tester->GetGParmInt("Slot");
    if (slot < 2)
    {
        slot = g_firstBoardSlot;
        sprintf (message, "Slot not specified, using first xxx board found in slot %d.", slot);
        TraceMessage(message, MESSAGE_TYPE_INFO);
    }

    return slot;
    sprintf (message, "Slot %d is not an xxx board.", slot);
    TraceMessage(message);
    return 0;
}

extern "C" TESTAPP_API void InitHardware() 
{ 
    // Initialize PEC
    PecFx_Initialize();
    

	// Program FAC
	fx1->WriteInt32Register(SEGID, 0, 0x00);
	fx1->WriteInt32Register(CLKSEL, 0, 0x10); // Use Ref Clock 0

	// Clear PLL reference clocks
	fx1->WriteInt32Register(RESET, 0xC0000000);

	//Enable PEC signals in Quadrant 0 (PEC0-7) on FAC
	fx1->WriteInt32Register(FCMASKA   ,0xffffffdf);  


	// Program "PatGen numbers" for pipeline setup
    MsdChannelIterator i(allSelectedPins);
    for (i.Start(); !i.Done(); i.Next()) {
        int pecChan = i.Channel() & 0xFFFFFFF0;

        EV_Pgid patgen0 = fx1->ChannelToPgid(pecChan);
        EV_Pgid patgen1 = fx1->ChannelToPgid(pecChan + 4);
        EV_Pgid patgen2 = fx1->ChannelToPgid(pecChan + 8);
        EV_Pgid patgen3 = fx1->ChannelToPgid(pecChan + 12);

        fx1->WriteInt32Register(_PSTT4, patgen0,  0x04000000); // taken from  src/rtts/primitives/FX1/FX1_tr_system_reset.cxx
        fx1->WriteInt32Register(_PSTT4, patgen1,  0x04400000); // taken from  src/rtts/primitives/FX1/FX1_tr_system_reset.cxx
        fx1->WriteInt32Register(_PSTT4, patgen2,  0x04800000); // taken from  src/rtts/primitives/FX1/FX1_tr_system_reset.cxx
        fx1->WriteInt32Register(_PSTT4, patgen3, 0x04C00000); // taken from  src/rtts/primitives/FX1/FX1_tr_system_reset.cxx

        fx1->WriteInt32Register(_PSTREV4,  patgen0, 0x10000000);
        fx1->WriteInt32Register(_PSTREV4,  patgen1, 0x11000000);
        fx1->WriteInt32Register(_PSTREV4,  patgen2, 0x12000000);
        fx1->WriteInt32Register(_PSTREV4,  patgen3, 0x13000000);
    }

	fx1->WriteInt32Register(CBALL, 3);  //  -jnn-  Turn All Pin back on for the rest of this init code

	//fx1->WriteInt32Register(FAFMTMD, 0x00200080);  // reset the 'Force Pass' & 'Response=State' bits
		// initialize LFSR and VCO tables
	//fx1->WriteInt32Register(FAFMTMD, 0xC00);       // force initialization of LFSR circuitry
	WaitmSec(1);  // wait for download to complete.

	fx1->WriteInt32Register(FAPFM, 0, 0xFFFFFFFF);    // set fails masked for all pins

	// initialize Local Time Set Memory for LTSA address 0
	fx1->WriteInt32Register(FATSPTR, 0x80);
	fx1->WriteInt32Register(FATG1, 0x0);             // 0nS
	fx1->WriteInt32Register(FATG2, 0x0);             // 0nS
	fx1->WriteInt32Register(FATG3, 0x0);             // 0nS
	fx1->WriteInt32Register(FATG4, 0x0);             // 0nS
	fx1->WriteInt32Register(TGD12EV, 0x00A000A0);   // no action, clear marker range, no Extended marker      
	fx1->WriteInt32Register(TGD34EV, 0x00A000A0);   // no action, clear marker range, no Extended marker      
	fx1->WriteInt32Register(TGR12EV, 0x00A000A0);   // no action, clear marker range, no Extended marker
	fx1->WriteInt32Register(TGR34EV, 0x00A000A0);   // no action, clear marker range, no Extended marker

	fx1->WriteInt32Register(SETUP, 0x00011200);  //set RTD delay to default of 3.2nS.

	fx1->WriteInt32Register(CBALL, 2);

	fx1->WriteInt32Register(TSDLY, 0x000341A0);  //  Values supplied by Mike Davis - jnn 040916

	// Put pin timing generators into MSD mode
	fx1->WriteInt32Register(TGMODE, allSelectedPins, 0x00018000);

	// Setup MSD format mask
	fx1->WriteInt32Register(MSFMM, allSelectedPins, 0x37C7F8F7);


    //----------------------------INITIALIZATION END---------------------------		
}

extern "C" TESTAPP_API void TestRegisters() 
{   // 
	char buff[512];
	int pin1 = 0;
	int32 val;
	ev_multi_int32 mval;

	sprintf(buff, "Using pin %d for CPM register test", pin1);
	TraceMessage(buff,MESSAGE_TYPE_INFO);

	int32 IGSTARTValue = 7;
	int32 IGDATValue = 15;
	fx1->WriteInt32Register(IGSTART, IGSTARTValue);
	fx1->WriteInt32Register(IGDAT, IGDATValue);

	val = fx1->ReadInt32Register(_IGSTART4, pin1)[1];
	sprintf(buff, "pin %d _IGSTART4 = %d", pin1, val);
	TestResult(buff, val != IGSTARTValue);

	val = fx1->ReadInt32Register(_IGSTART16, pin1)[1];
	sprintf(buff, "pin %d _IGSTART16 = %d", pin1, val);
	TestResult(buff, val != IGSTARTValue);

	val = fx1->ReadInt32Register(_IGDAT4, pin1)[1];
	sprintf(buff, "pin %d _IGDAT4 = %d", pin1, val);
	TestResult(buff, val != IGDATValue);

	val = fx1->ReadInt32Register(_IGDAT16, pin1)[1];
	sprintf(buff, "pin %d _IGDAT16 = %d", pin1, val);
	TestResult(buff, val != IGDATValue);

	int chan1;
	{
		MsdChannelIterator ch(allSelectedPins);
		chan1 = ch.Start();
	}
	EV_Pgid pgid = fx1->ChannelToPgid(chan1);
	sprintf(buff, "Using chan %d for CPM register test", chan1);
	TraceMessage(buff,MESSAGE_TYPE_INFO);

	val = fx1->ReadInt32Register(_IGSTART4, pgid)[1];
	sprintf(buff, "chan %d _IGSTART4 = %d", chan1, val);
	TestResult(buff, val != IGSTARTValue);

	val = fx1->ReadInt32Register(_IGSTART16, pgid)[1];
	sprintf(buff, "chan %d _IGSTART16 = %d", chan1, val);
	TestResult(buff, val != IGSTARTValue);

	val = fx1->ReadInt32Register(_IGDAT4, pgid)[1];
	sprintf(buff, "chan %d _IGDAT4 = %d", chan1, val);
	TestResult(buff, val != IGDATValue);

	val = fx1->ReadInt32Register(_IGDAT16, pgid)[1];
	sprintf(buff, "chan %d _IGDAT16 = %d", chan1, val);
	TestResult(buff, val != IGDATValue);
}

extern "C" TESTAPP_API void LoadOnePin() 
{   // Load cpm pattern to 1 pin
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	int32 val;
	ev_multi_int32 mval;
	char buff[512];
    BOOL				    CLOSE = 1, OPEN  = 0;
	MsdChannelIterator i(allSelectedPins);  // needed for pin lists

	val = fx1->ReadInt32Register(_FCDCM);
	sprintf(buff, "DCM Lock status is 0x%x", val);
	TestResult(buff, 0 == val);

	val = fx1->ReadInt32Register(TMMUXSEL, 0)[1];
	sprintf(buff, "TMMUXSEL status is 0x%x", val);
	TestResult(buff, 0x1444 != val);

	//char patternPath[] = "C:\\CXTester\\TestPrograms\\FcPattern\\CPM_one_pin.do";
	char patternPath[512];
    GetFilePath("CPM_one_pin.do", patternPath);
    //GetFilePath("CPM_TSetTest.do", patternPath);
    //GetFilePath("CPM_TestLoops.do", patternPath);
//    GetFilePath("CPM_TestJmp.do", patternPath);
//    GetFilePath("CPM_TestFlag.do", patternPath);

    MSD_STATUS sts;
	sts = fx1->msd_patterns_clear();
//	sts = fx1->PatternUnload(patternPath);

	TraceOff();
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
	TraceOff();
	if (true) 
    {
		const char Time1[] = "Time1";
/*
		const char Time1[] = "Time1RZ";
		const char Time2[] = "Time2RZ";
		const char Time1NRZ[] = "Time1NRZ";
		const char Time2NRZ[] = "Time2NRZ";
*/
	    fx1->SetMasterClock(MSD_MCLK0, 50.00000e6, MSD_MCLK_EXTERNAL);

TraceOff();
	    sts = fx1->SetClock(Time1, 100e-9, 100e-9);
		sprintf(buff, "Period Time1 100ns");
		TestResult(buff, MSD_OK != sts);

	    fx1->Format(0, FMT_RZ, Time1);
		sprintf(buff, "Format Time1 RZ");
		TestResult(buff, MSD_OK != sts);

	    fx1->Delays(0, Time1, MSD_DRIVE_EDGE, 10e-9, 90e-9);
		sprintf(buff, "Drive delays Time1");
		TestResult(buff, MSD_OK != sts);

	    fx1->Delays(0, Time1, MSD_HIZ_EDGE, 1e-9, 99e-9);
		sprintf(buff, "HIZ delays Time1");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(0, Time1, MSD_COMPARE_EDGE, 25e-9, 35e-9);
		sprintf(buff, "Compare delays Time1");
		TestResult(buff, MSD_OK != sts);
/*
	    fx1->SetClock(Time2, 200e-9, 200e-9);
		sprintf(buff, "Period Time2 200ns");
		TestResult(buff, MSD_OK != sts);

		fx1->Format(0, FMT_RZ, Time2);
		sprintf(buff, "Format Time2 RZ");
		TestResult(buff, MSD_OK != sts);

		fx1->Delays(0, Time2, MSD_DRIVE_EDGE, 10e-9, 190e-9);
		sprintf(buff, "Drive delays Time2");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(0, Time2, MSD_HIZ_EDGE, 1e-9, 199e-9);
		sprintf(buff, "HIZ delays Time2");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(0, Time2, MSD_COMPARE_EDGE, 25e-9, 135e-9);
		sprintf(buff, "Compare delays Time2");
		TestResult(buff, MSD_OK != sts);
TraceOff();		


TraceOff();
	    sts = fx1->SetClock(Time1, 100e-9, 100e-9);
		sprintf(buff, "Period Time1 100ns");
		TestResult(buff, MSD_OK != sts);

	    fx1->Format(allSelectedPins, FMT_RZ, Time1);
		sprintf(buff, "Format Time1 RZ");
		TestResult(buff, MSD_OK != sts);

	    fx1->Delays(allSelectedPins, Time1, MSD_DRIVE_EDGE, 10e-9, 90e-9);
		sprintf(buff, "Drive delays Time1");
		TestResult(buff, MSD_OK != sts);

	    fx1->Delays(allSelectedPins, Time1, MSD_HIZ_EDGE, 1e-9, 99e-9);
		sprintf(buff, "HIZ delays Time1");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(allSelectedPins, Time1, MSD_COMPARE_EDGE, 25e-9, 35e-9);
		sprintf(buff, "Compare delays Time1");
		TestResult(buff, MSD_OK != sts);

	    fx1->SetClock(Time2, 200e-9, 200e-9);
		sprintf(buff, "Period Time2 200ns");
		TestResult(buff, MSD_OK != sts);

		fx1->WriteInt32Register(FATSPTR, allSelectedPins, 0x82);
		fx1->Format(allSelectedPins, FMT_RZ, Time2);
		sprintf(buff, "Format Time2 RZ");
		TestResult(buff, MSD_OK != sts);

		fx1->Delays(allSelectedPins, Time2, MSD_DRIVE_EDGE, 10e-9, 190e-9);
		sprintf(buff, "Drive delays Time2");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(allSelectedPins, Time2, MSD_HIZ_EDGE, 1e-9, 199e-9);
		sprintf(buff, "HIZ delays Time2");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(allSelectedPins, Time2, MSD_COMPARE_EDGE, 25e-9, 135e-9);
		sprintf(buff, "Compare delays Time2");
		TestResult(buff, MSD_OK != sts);

		fx1->WriteInt32Register(FATSPTR, allSelectedPins, 0x84);
	    fx1->Format(allSelectedPins, FMT_NRZ, Time1NRZ);
		sprintf(buff, "Format Time1NRZ NRZ");
		TestResult(buff, MSD_OK != sts);

	    fx1->Delays(allSelectedPins, Time1NRZ, MSD_DRIVE_EDGE, 10e-9, 90e-9);
		sprintf(buff, "Drive delays Time1");
		TestResult(buff, MSD_OK != sts);

	    fx1->Delays(allSelectedPins, Time1NRZ, MSD_HIZ_EDGE, 1e-9, 99e-9);
		sprintf(buff, "HIZ delays Time1");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(allSelectedPins, Time1NRZ, MSD_COMPARE_EDGE, 25e-9, 35e-9);
		sprintf(buff, "Compare delays Time1");
		TestResult(buff, MSD_OK != sts);

	    fx1->SetClock(Time2, 200e-9, 200e-9);
		sprintf(buff, "Period Time2 200ns");
		TestResult(buff, MSD_OK != sts);

		fx1->WriteInt32Register(FATSPTR, allSelectedPins, 0x86);
		fx1->Format(allSelectedPins, FMT_NRZ, Time2NRZ);
		sprintf(buff, "Format Time2NRZ NRZ");
		TestResult(buff, MSD_OK != sts);

		fx1->Delays(allSelectedPins, Time2NRZ, MSD_DRIVE_EDGE, 10e-9, 190e-9);
		sprintf(buff, "Drive delays Time2nrz");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(allSelectedPins, Time2NRZ, MSD_HIZ_EDGE, 1e-9, 199e-9);
		sprintf(buff, "HIZ delays Time2NRZ");
		TestResult(buff, MSD_OK != sts);
	    fx1->Delays(allSelectedPins, Time2NRZ, MSD_COMPARE_EDGE, 25e-9, 135e-9);
		sprintf(buff, "Compare delays Time2NRZ");
		TestResult(buff, MSD_OK != sts);

TraceOff();		
*/
		fx1->SelectPinClock(allSelectedPins, MSD_T0_CLK);
	}
	TraceMessage("Program clocks end", MESSAGE_TYPE_TRACE_OUT);
	TraceOff();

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
	// Set ALLPIN Mode 
	//fx1->WriteInt32Register(CBALL,0x3);
	// Clear DCLs
    fx1->WriteInt32Register(DCLCR ,allSelectedPins,0x54A);
	// Disable load on DCLs
	fx1->WriteInt32Register(DCLCR,allSelectedPins,0xC);
    // Reset ALLPIN Mode 
	//fx1->WriteInt32Register(CBALL ,allSelectedPins,0x2);
	
	// Set up DCLs to drive at 75% slew rate
	//fx1->WriteInt32Register(DCLCR,allSelectedPins,0x50);
	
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
	TraceOn();
	fx1->BurstEnable(false);
	TraceOff();
	TestCycleCountsDebug("AFTER BurstEnable", -1, 1); // expect 0 cycle counts before burst

	fx1->ForceIdle();
	TraceMessage("BurstEnable() done", MESSAGE_TYPE_TRACE_OUT);
	TraceOff();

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
extern "C" TESTAPP_API void CPM_JmpTEst() 
{   // 
//{TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.


}

