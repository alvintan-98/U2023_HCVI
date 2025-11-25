/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "FanChecker.h"

#ifndef WIN32
#include <time.h>
#endif

#define TRACE_ON "traceOn"

// GLOBALs
  BoardTemperature	temperatureDPC[OEM_TOTAL_SLOTS];
  BoardTemperature	temperatureSBA[OEM_TOTAL_SLOTS];
  BoardTemperature	SbaSlot1Temperature;
	
// Main Test


bool isInstrCompatible( int InstSlot){

	StiInstrumentConfig* testerConfig = StiIDriver::GetInstrumentConfig();
	TESTHEAD_SLOT_TYPE instType = tester->GetBoardType(InstSlot);
	const char *typeStr = testerConfig->GetBoardTypeString(instType);
	if (( strcmp( typeStr, "PecFx" ) == 0 ) ||
		( strcmp( typeStr, "PecHd" ) == 0 ) ||
		( strcmp( typeStr, "PecHs" ) == 0 ) ||
		( strcmp( typeStr, "PecHv" ) == 0 )) {
		return true;
	}

	return false;		
}

CCV_STATE CheckTempScan (int slot)
{
//	char		buff[128];
	int		l_slot;
//	int		i;
	BOOL		testPassed = TRUE;
	int		testId =0;
	
	double	DPCMinusSBATemperatureMAX = tester->GetModeVarFloat("DPCMinusSBATemperatureMAX");
	double	DPCMinusSBATemperatureMIN = tester->GetModeVarFloat("DPCMinusSBATemperatureMIN");	
	
	double	DPCAbsoluteMAX = tester->GetModeVarFloat("DPCAbsoluteMAX");	
	double	DPCAbsoluteMIN = tester->GetModeVarFloat("DPCAbsoluteMIN");	
	
	double  SBAAbsoluteMAX = tester->GetModeVarFloat("SBAAbsoluteMAX");
	double  SBAAbsoluteMIN = tester->GetModeVarFloat("SBAAbsoluteMIN");
	
        if((tester->GetSysType()== SYS_MX))
        {
                SBAAbsoluteMAX = tester->GetModeVarFloat("MXSBAAbsoluteMAX");

        }

	double  thisDiff, clogFactor, clogPercent, ambient;
	BoardTemperature  maxDiff;
	int digitalCardsFound =0;
	maxDiff.temperature = 0; maxDiff.slot = 0;

	ambient = sba->ReadTemperature(1);
	// Find the hottest pin card in reference to SBA (ambient)
	for (l_slot = 0; l_slot < OEM_TOTAL_SLOTS; l_slot++) 
	{	
		if (isInstrCompatible(l_slot))
		{	
			temperatureDPC[l_slot].temperature = pecfx->ReadTemperature(l_slot);
			temperatureDPC[l_slot].slot = l_slot;
			thisDiff = 	(temperatureDPC[l_slot].temperature - ambient);
			maxDiff.slot = l_slot;
			digitalCardsFound++;
			if (thisDiff > maxDiff.temperature)
			{	maxDiff.temperature = thisDiff;
				maxDiff.slot = l_slot;
			}
		}
	}
	
	// Percentage Clogged, This is based on the hottest DPC with respect to the SBA
	// Consider the Max temperature difference spec as 100% clogged
	// Peg the lower end at 0% clogged and it is based on MIN temperature difference spec
	clogFactor = 100 / fabs(DPCMinusSBATemperatureMAX - DPCMinusSBATemperatureMIN);
	clogPercent = (clogFactor * (maxDiff.temperature - DPCMinusSBATemperatureMIN)); 
	if (clogPercent <0) clogPercent =0;

    // now check for Diff from Ambient
    testPassed = TRUE;
    tester->DLogTestTitle("Digital Pin Card (DPC) Diff from Ambient");
    
    if (isInstrCompatible(slot))
    {                            
        testPassed &= tester->DLog (
            (testId+slot), "PECFX Diff from Ambient", 
            (temperatureDPC[slot].temperature - ambient), 
            DPCMinusSBATemperatureMIN, 
            DPCMinusSBATemperatureMAX,
            U_deg_C, "", slot, 0);
    }      
                  
    // now check for Filter Clogged
    tester->DLogTestTitle("Filter Clogged");
    testId=0;
	
    if (digitalCardsFound) {
        if (isInstrCompatible(slot))
            testPassed &= tester->DLog(testId,"Filter Clogged", clogPercent, 0.0, 100.0, U_PERCENT, "", slot, 0);                                                                                                 
    } else {
	tester->DLogTestMessage(1, "No Digital Cards Found, therefore Filter Clogged Test Skipped");
    }
	
    // now check for absolute DPC temperature
    tester->DLogTestTitle("Digital Pin Card (DPC) Absolute"); 
    
    if (isInstrCompatible(slot))
    {                             
        testPassed &= tester->DLog ((testId+slot), "PECFX Absolute",
            temperatureDPC[slot].temperature, 
            DPCAbsoluteMIN, DPCAbsoluteMAX, 
            U_deg_C, "", slot, 0);   
    }  
    
	// Datalog ambient
        tester->DLogTestTitle("SSBA Ambient Temperature");
	testId=0;
	testPassed &= tester->DLog(testId, "Ambient temperature", ambient, SBAAbsoluteMIN, SBAAbsoluteMAX, U_deg_C, "", 1, 0);

	return testPassed ? CCV_PASSED : CCV_FAILED;
}

// Utilities

//BOOL TestDLog (int testINumber, const char* testName, double value, double min, double max, STI_UNITS units, const char* comment, BOOL display)
//{
//	BOOL status = TRUE;
//	if ((value > max) || (value < min)) {
//		status = FALSE;
//	} 
//	// Always call DLog to ensure consistant testNumbers!
//	status = tester->DLog (testINumber, testName, value, min, max, units, comment, l_slot, 0);
//	return status;
//}


//*********************************************************************************************************
//***	Common Utilities / Function Definitions
//*********************************************************************************************************
//*

void TraceMessagePecFx (const char* buff)
{
    // Global function to enable trace messages based on the traceOn mode variable

    BOOL traceOn = FALSE;

    // Get Mode Variable TRACE_ON (traceOn in testscape)
    if (tester->ModeVarExists(TRACE_ON))
    {    
        traceOn = tester->GetModeVarInt (TRACE_ON);
    }
    
    // Print trace log if variable is true
    if (traceOn)
    {
        TraceMessage(buff);
    }
        
}


void SetDacOffsetGain(int32 offset, int32 gain)
{
// This function sets gains and offsets for all cal-DACs on board

    char buff[1024];
    MsdChannelIterator i(allSelectedPins);  // needed for pin lists

    sprintf(buff,"Setting GAIN=0x%x and OFFSET=0x%x for all DACs (per level)",gain,offset);
    TraceMessagePecFx(buff);
    
    i.Start();
    // Set ALLPIN Mode 
    fx1->WriteInt32Register(CBALL,0x3);

    // Set all offsets to 0.5V
    fx1->WriteInt32Register(PEDVHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEDVLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEVTRMOF,i.Pin(),offset);
    fx1->WriteInt32Register(PECVHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PECVLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PETCHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PETCLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEISRCOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEISNKOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEVREFOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFVOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOA,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOB,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOC,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOD,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOE,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPCHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPCLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PMUMAXOV,i.Pin(),offset);
    fx1->WriteInt32Register(PMUMINOV,i.Pin(),offset);
  

    // Set all Gains to 0.90
    fx1->WriteInt32Register(PEDVHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEDVLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEVTRMGN,i.Pin(),gain);
    fx1->WriteInt32Register(PECVHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PECVLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PETCHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PETCLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEISRCGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEISNKGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEVREFGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFVGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGA,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGB,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGC,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGD,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGE,i.Pin(),gain); 
    fx1->WriteInt32Register(PEPPCHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPCLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PMUMAXGV,i.Pin(),gain);
    fx1->WriteInt32Register(PMUMINGV,i.Pin(),gain);

    // Reset ALLPIN Mode 
    i.Start();	
    fx1->WriteInt32Register(CBALL ,i.Pin(),0x2);
}


void PecFx_Initialize() 
{
////----------------------------INITIALIZATION START------------------------------
    char buff[1024];
    MsdChannelIterator		i(allSelectedPins);

    // ------------------BOJAN MODIFIED ON 2/28/2005 for rev 01 FAB support. 
    // All Power and Clocks ON
    fx1->WriteInt32Register(PEPWRCNTL,allSelectedPins,0xfff);
	
    //  Wait 1000ms after power on to continue
    WaitmSec(1000);

    // SCLR reset
    fx1->WriteInt32Register(RESET,0x2);
    
    // PU reset
    //fx1->WriteInt32Register(RESET,0x4);

    //  Wait 100ms after power on to continue
    WaitmSec(100);
    
    // Power LED on (GREEN left top edge of board), turn off ERR, STA LEDs and debug LEDs on BI FPGA
    fx1->WriteInt32Register(TESTLED,allSelectedPins,0x2BA);
    sprintf(buff,"PEC_FX Init - All Switched Power ON");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
        
    // Configure BI FPGA to use the new CAL-DAC and enable DOUT - must be done before any DAC access
    // Writing 0x36000 is for old DAC as of 03-04-2005 BI build
    fx1->WriteInt32Register(_PELVCONF,allSelectedPins,0x26000);

    
    // --------------------------------------Set up REFCLK 50Mhz------------------------------
    
    // Set up for REFCLK to provide 50MHz clock - 10MHz reference clock from Backplane (default)
    fx1->InitClocks();
    sprintf(buff,"PEC_FX Init - Set up REFCLK board to provide 50MHz to PEC - 10MHz reference from Backplane");
    TraceMessage(buff,MESSAGE_TYPE_INFO);

    // Use external 50MHz clock reference on TMBD (not REFCLK)
    //fx1->WriteInt32Register(TMMUXSEL,allSelectedPins,0xFFFFFEEC);

    // --------------------------------- BOJAN SET DAC OFFSET, CLEAR DCLs, Set PLL Band
    i.Start();
    // Set ALLPIN Mode 
    fx1->WriteInt32Register(CBALL,0x3);
    //Set DAC Offsets
    fx1->WriteInt32Register(_PELVOFF  ,i.Pin(),0x4000);
    sprintf(buff,"PEC_FX Init - Set Levels DACs Offsets");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
    // Clear DCLs
    fx1->WriteInt32Register(DCLCR ,i.Pin(),0x54A);
    sprintf(buff,"PEC_FX Init - DCLs Cleared");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
    // Set Patgen PLL Band to 10
    fx1->WriteInt32Register(VXAMSU, i.Pin(), 0xC001000A); // sub reg 64
    sprintf(buff,"PEC_FX Init - Patgen PLL Band Set");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
    // Reset ALLPIN Mode 
    i.Start();	
    fx1->WriteInt32Register(CBALL ,i.Pin(),0x2);
  
    // Set cal-DAC Offset=0.5V and Gain=0.9 for all pins (per level)
    // Syntax: SetDacOffsetGain(int32 offset, int32 gain)
    SetDacOffsetGain(0xCCC, 0xE665);

    ////----------------------------INITIALIZATION END---------------------------
}

