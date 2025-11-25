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

extern "C" TESTAPP_API void CP_Leakage_Test() 
{   // 
//{ TestScape Parameters Auto Generated
		double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.
    float TCXO_power = -10 dBm;
    float result;
    
// Basic PLL Setup
	vi->SetVoltage("CP_PINS",vdd/2.0,1 mA,-1 mA);
     
    ddp->SetUserPinControl("TEST",DDP_DATA_LOW);
	rf16->Source("TCXO",TCXO_power ,19.2 MHz);

// TXCP Leakage

    vi->SetCBits("TX_RX_LOOP_CBITS",VI_RELAY_CLOSE);
    Set_registers("txcp_leak");   
    
 	vi->SetVoltage("TX_CP",vdd/2.0,1 uA,-1 uA);
   	tester->WaitmSec(10);
	result = vi->MeasureAverageCurrent("TX_CP",200,5.05e-6);
   	tester->DLog("TXPLLCP Leakage Current",result);
   
// RXCP Leakage

    Set_registers("rxcp_leak");   
    
 	vi->SetVoltage("RX_CP",vdd/2.0,1 uA,-1 uA);
   	tester->WaitmSec(10);
	result = vi->MeasureAverageCurrent("RX_CP",200,5.05e-6);
   	tester->DLog("RXPLLCP Leakage Current",result);

    vi->SetCBits("TX_RX_LOOP_CBITS",VI_RELAY_OPEN);
    vi->SetVoltage("CP_PINS",0 V,1 mA,-1 mA);

}

