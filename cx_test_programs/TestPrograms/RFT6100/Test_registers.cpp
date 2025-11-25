// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Test_registers() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.

  
    BOOL pattern_running;

    unsigned short digital_failures;
	float result;
    char buf[256];    
      
//	ddp->Init(DDP_DSQ_BOARD);      
	ddp->HRAMSetup( DDP_HRAM_FIRST,		//start saving from pattern start
					DDP_HRAM_STORE_CYCLES,	//pattern has 1 vector per cycle
					DDP_HRAM_STORE_ALL );	//hey, it's a demo!

	ddp->HRAMTriggerCycle( 0 );			//start at start of burst

	ddp->PatternCurrent(tester->GetFilePath("Patterns\\ziftic_reg.do",buf));
  
	ddp->ClearFails();
	ddp->ClearAFR("ALL_DIGITAL_PINS");
	ddp->MaskChannels("ALL_DIGITAL_PINS");
 	ddp->UnMaskChannels("SBI_DATA");
   
	ddp->SetUserPinControl("TEST",DDP_DRIVER_ON);
	ddp->SetUserPinControl("TEST",DDP_DATA_LOW);
	ddp->SetPatternPinControl("SBI_PINS",DDP_DRIVER_ON);
	ddp->SetPatternPinControl("SBI_PINS",DDP_DATA_HIGH);
	ddp->SetPatternPinControl("SBI_PINS",DDP_DATA_HIGH);
	tester->WaitmSec(1);
	ddp->BurstEnableAt("test_default");

	pattern_running = ddp->BurstInProgress();
    while (pattern_running )
	{
  		pattern_running = ddp->BurstInProgress();
    }


//	ddp->PrintVCDWaveforms(3000, 1,NULL,1,NULL);


	ddp->ReadAFR("SBI_DATA",&digital_failures);
   
	if (digital_failures)
	{
        result = 0.0;  
	}
	else
	{
		result = 1.0;  
    }
 
	tester->DLog("Test Register",result);
}

