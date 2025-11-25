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

extern "C" TESTAPP_API void CP_Leakage_Test_2() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.
	float TCXO_power = -10 dBm;
    double results[2];

    double leak_ul[2], leak_ll[2];
    CString cp_leakage_comments[2];
    STI_UNITS units[2];

    leak_ul[0] = 60 nA;
    leak_ul[1] = 60 nA;
    leak_ll[0] = -60 nA;
    leak_ll[1] = -60 nA;
	units[0] = U_nA;
	units[1] = U_nA;
    cp_leakage_comments[0] = "RXPLLCP Leakage Current";
    cp_leakage_comments[1] = "TXPLLCP Leakage Current";
    
    
// Basic PLL Setup
	vi->SetVoltage("CP_PINS",vdd/2.0,1 mA,-1 mA);
    
    ddp->SetUserPinControl("TEST",DDP_DATA_LOW);
	rf16->Source("TCXO",TCXO_power ,19.2 MHz);

// TXCP Leakage

	vi->SetCBits("TX_RX_LOOP_CBITS",VI_RELAY_CLOSE);
    Set_registers("cp_leak");   

 	vi->SetVoltage("CP_PINS",vdd/2.0,1 mA,-1 mA);
    tester->WaituSec(10);
	ViMeasureAverageCurrent("CP_PINS",5,5.05e-6,results);
  
	PinGroupDLogLimits("Leakage Current","CP_PINS", results,leak_ll,leak_ul, units);

   
    vi->SetCBits("TX_RX_LOOP_CBITS",VI_RELAY_OPEN);
    vi->SetVoltage("CP_PINS",0 V,1 mA,-1 mA);
 
}

