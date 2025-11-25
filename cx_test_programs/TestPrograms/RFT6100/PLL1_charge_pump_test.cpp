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

extern "C" TESTAPP_API void PLL1_charge_pump_test() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

    float TCXO_power = -10 dBm;
    float RFLO_power = -30 dBm;

    float neg_cp_current;
    float pos_cp_current;
    float current_setting[9];
    CString dlog_string[9];
  
    short i;
    short data[9];

    float result, i1, i2, i3, i4;
    float isave2max8_1, isave2max8_2;
	short num_of_ave = 10;
    
    i1 = 0.0;
    i2 = 0.0;
    i3 = 0.0;
    i4 = 0.0;
    
  
// 4.5.1 Minimal Set UP

	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);
 
   
// 4.5.13 PLL1 Charge Pump test

    current_setting[0] = 100 uA;
    current_setting[1] = 1 mA;
    current_setting[2] = 1 mA;
    current_setting[3] = 2 mA;
    current_setting[4] = 4 mA;
    current_setting[5] = 8 mA;
    current_setting[6] = 8 mA;
    current_setting[7] = 10 mA;
    current_setting[8] = 40 mA;

    dlog_string[0] = "62.5ua";    
    dlog_string[1] = "250ua";   
    dlog_string[2] = "500ua";    
    dlog_string[3] = "1ma";
    dlog_string[4] = "2ma";    
    dlog_string[5] = "4ma";    
    dlog_string[6] = "1ma 4X";    
    dlog_string[7] = "1ma 8X";    
    dlog_string[8] = "2ma 16X";    
    
    data[0] = 0x00;
    data[1] = 0x0C;
    data[2] = 0x1C;
    data[3] = 0x3C;
    data[4] = 0x7C;
    data[5] = 0xFC;
    data[6] = 0x3D;
    data[7] = 0x3E;
    data[8] = 0x7F;
 
           
// Test Negative Charge Pump Currents

    Set_registers("pll1_cpup");       
       
    vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
    
    for(i = 0; i < 9;i++)
	{
        vi->SetVoltage("TX_CP",vdd,current_setting[i],-current_setting[i]);
        Write_register(0x07, data[i]);
        tester->WaitmSec(5);
        neg_cp_current = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
	
       	CString testName = "PLL1 CPup " + dlog_string[i];    
        tester->DLog(testName,neg_cp_current);   
	
	}
  
// Test Positive Charge Pump Currents

    current_setting[0] = 500 uA;
    current_setting[1] = 1 mA;
    current_setting[2] = 1 mA;
    current_setting[3] = 2 mA;
    current_setting[4] = 4 mA;
    current_setting[5] = 8 mA;
    current_setting[6] = 8 mA;
    current_setting[7] = 10 mA;
    current_setting[8] = 40 mA;
   
    data[0] = 0x00;
    data[1] = 0x0C;
    data[2] = 0x1C;
    data[3] = 0x3C;
    data[4] = 0x7C;
    data[5] = 0xFC;
    data[6] = 0x3D;
    data[7] = 0x3E;
    data[8] = 0x7F;
  
   
    Set_registers("pll1_cpdn");       
    for(i = 0; i < 9;i++)
	{
		vi->SetVoltage("TX_CP",vdd/2.0,current_setting[i],-current_setting[i]);
        Write_register(0x07, data[i]);
        tester->WaitmSec(5);
        pos_cp_current = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
	
       	CString testName = "PLL1 CPdn " + dlog_string[i];    
        tester->DLog(testName,pos_cp_current);   
	}
         
    vi->SetCurrent("TX_CP",0 mA,4.0 V,-1.0 V);
 
// 5.4.28 PLL1 Charge Pump Power Save                
   //	open ovi chan 11 cbit
	vi->SetCBits(SLOT20,3,VI_RELAY_OPEN);
    vi->SetCBits("CBIT1",VI_RELAY_OPEN);
    Set_registers("pll1_pwrsv1");       
    tester->WaitmSec(5);
    i1 = vi->MeasureAverageCurrent("VDD_TX_PLL",num_of_ave,5.05e-6);

    Set_registers("pll1_pwrsv2");       
    tester->WaitmSec(5);
    i2 = vi->MeasureAverageCurrent("VDD_TX_PLL",num_of_ave,5.05e-6);
 
    Set_registers("pll1_pwrsv3");       
    tester->WaitmSec(5);
    i3 = vi->MeasureAverageCurrent("VDD_TX_PLL",num_of_ave,5.05e-6);

    Set_registers("pll1_pwrsv4");       
    tester->WaitmSec(5);
    i4 = vi->MeasureAverageCurrent("VDD_TX_PLL",num_of_ave,5.05e-6);
     
    isave2max8_1 = i2 - i1;
    isave2max8_2 = i4 - i3;
    tester->DLog("PLL1 CP save1ma",isave2max8_1);
    tester->DLog("PLL1 CP save2ma",isave2max8_2);

if( false )
{

// 5.4.28.1 PLL2 Phase Detector Charge Pump Test
   // close ovi chan 11 cbit
 	vi->SetCBits(SLOT20,3,VI_RELAY_CLOSE);
    vi->SetCBits("CBIT1",VI_RELAY_CLOSE);

   	ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
   	rf16->Source("RFLO",RFLO_power ,1320 MHz);
    Set_registers("pll1_phsdet1");       
 	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

  	vi->SetVoltage("TX_CP",vdd/2.0,2 mA,-2 mA);
    tester->WaitmSec(2);
    result = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
    tester->DLog("PLL1 Phase Detector Current1",result);

 	ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
    Set_registers("pll1_phsdet2");       
 	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

  	vi->SetVoltage("RX_CP",vdd/2.0,2 mA,-2 mA);
    tester->WaitmSec(2);
    result = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
    tester->DLog("PLL1 Phase Detector Current2",result);

}

   vi->SetCBits("CBIT1",VI_RELAY_OPEN);
   vi->SetVoltage("TX_CP",0.0,2 mA,-2 mA);

}

