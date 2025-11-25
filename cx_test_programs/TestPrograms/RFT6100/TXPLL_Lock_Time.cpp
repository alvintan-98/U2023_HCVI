// ////////////////////////////////////////////////////////////////////////-
// TestScape test function file.
// ////////////////////////////////////////////////////////////////////////- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "RFT6100.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void TXPLL_Lock_Time() 
{   // 
//{ TestScape Parameters Auto Generated
		double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

    float TCXO_power = -10 dBm;
    double lock_time;
    
// 4.5.1 Minimal Set UP

     ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);

	ddp->TMUPulse(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,DDP_TMU_RISING,DDP_TMU_COMP_HIGH,DDP_TMU_COMP_HIGH,0.0,2 ms);    
    Set_registers("txpll_lt_1");        
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
	ddp->TMUArm();
    Write_register(0x04, 0xEC);
    ddp->TMUMeasure(&lock_time,10 ms);
  
 	tester->DLog("TX PLL Lock Time, Reg 0x05 = 0x00",lock_time);
  
 	ddp->TMUPulse(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,DDP_TMU_RISING,DDP_TMU_COMP_HIGH,DDP_TMU_COMP_HIGH,0.0,2 ms);    
    Write_register(0x05, 0xF0); 
 	tester->WaitmSec(2);
	ddp->TMUArm();
    Write_register(0x04, 0xEC);
    ddp->TMUMeasure(&lock_time,10 ms);
 	tester->DLog("TX PLL Lock Time, Reg 0x05 = 0x0xF0",lock_time);


}

