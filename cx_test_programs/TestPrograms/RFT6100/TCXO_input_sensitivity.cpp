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

extern "C" TESTAPP_API void TCXO_input_sensitivity() 
{   // 
//{ TestScape Parameters Auto Generated
	double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.
    
    short counter;   
    float TCXO_power = -10 dBm;
    double freq, freq_target;
    float result;
 
    counter = 0;
        
// 4.5.1 Minimal Set UP

 //  close ovi chan 11 cbit
    vi->SetCBits(SLOT20,3,VI_RELAY_CLOSE);
 	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    Set_registers("tcxo_pll_sen");    


    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING, 5 ms,DDP_TMU_COMP_HIGH,100 KHz);    
    freq_target = 100 KHz;
	rf16->Source("TCXO",-3.98 dBm ,19.2 MHz);
   	tester->WaitmSec(10);
	ddp->TMUArm();
	ddp->TMUMeasure(&freq,10 ms);
    if( abs(freq - freq_target) > 5.0)
	{
	    result = 999 mV;
    }
	else
    {
		result = 400 mV;
    }
    tester->DLog("TCXO Input Sensitivity",result);   
 	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
    
}

