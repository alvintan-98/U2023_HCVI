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

extern "C" TESTAPP_API void Kphi_Comp() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

    float TCXO_power = -10 dBm;
    float cp_current;
 	short num_of_ave = 10;
   
// 4.5.1 Minimal Set UP

    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    Set_registers("kphi_setup");       
 
  	vi->SetVoltage("TX_CP",vdd/2.0,500 uA,-500 uA);
    vi->SetCBits("CBIT1",VI_RELAY_CLOSE);

    Set_registers("kphi_1");    
    tester->WaitmSec(2);
    cp_current = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
    tester->DLog("Kphi_1",cp_current);   

    Set_registers("kphi_2");    
   	vi->SetVoltage("TX_CP",vdd/2.0,5 mA,-5 mA);
    tester->WaitmSec(2);
    cp_current = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
     tester->DLog("Kphi_2",cp_current);   
                
    Set_registers("kphi_3");    
   	vi->SetVoltage("TX_CP",vdd/2.0,500 uA,-500 uA);
    tester->WaitmSec(2);
    tester->DLog("Kphi_3",cp_current);   
    cp_current = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);

    Set_registers("kphi_4");    
   	vi->SetVoltage("TX_CP",vdd/2.0,5 mA,-5 mA);
    tester->WaitmSec(2);
    cp_current = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
    tester->DLog("Kphi_4",cp_current);   
     
    Set_registers("kphi_end");    
      
    vi->SetCBits("CBIT1",VI_RELAY_OPEN);
	vi->SetVoltage("TX_CP",0.0,2 mA,-2 mA);

}

