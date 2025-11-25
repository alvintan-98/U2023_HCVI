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

extern "C" TESTAPP_API void PLL_charge_pump_tests() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.


    float TCXO_power = -10 dBm;
    float RFLO_power = -30 dBm;

    double neg_cp_current[2];
    double neg_rx_cp[9];
    double neg_tx_cp[9];
    double pos_cp_current[2];
    double pos_rx_cp[9];
    double pos_tx_cp[9];
    double current_setting[9];
    double ul[9], ll[9];
    CString dlog_string[9];
    CString testName; 
    short i;
    short data[9];
    short num_of_ave = 20;

    double result[2], i1[2], i2[2], i3[2], i4[2];
    double isave2max8_1[2], isave2max8_2[2];
    STI_UNITS units[9];
       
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

   
    data[0] = 0x00;
    data[1] = 0x0C;
    data[2] = 0x1C;
    data[3] = 0x3C;
    data[4] = 0x7C;
    data[5] = 0xFC;
    data[6] = 0x3D;
    data[7] = 0x3E;
    data[8] = 0x7F;

    ul[0] = -40 uA;
    ul[1] = -150 uA;
    ul[2] = -350 uA;
    ul[3] = -750 uA;
    ul[4] = -1.5 mA;
    ul[5] = -3.0 mA;
    ul[6] = -3.0 mA;
    ul[7] = -6 mA;
    ul[8] = -23 mA;

    ll[0] = -84 uA;
    ll[1] = -350 uA;
    ll[2] = -600 uA;
    ll[3] = -1250 uA;
    ll[4] = -2.5 mA;
    ll[5] = -5.0 mA;
    ll[6] = -5.0 mA;
    ll[7] = -10 mA;
    ll[8] = -43 mA;
        

	units[0] = U_uA;
	units[1] = U_uA;
	units[2] = U_uA;
	units[3] = U_uA;
	units[4] = U_mA;
	units[5] = U_mA;
	units[6] = U_mA;
	units[7] = U_mA;
	units[8] = U_mA;

// Test Negative Charge Pump Currents

    Set_registers("pll_cpup");    
           
    vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
    vi->SetCBits("CBIT3",VI_RELAY_CLOSE);
    
    for(i = 0; i < 9;i++)
	{
        vi->SetVoltage("CP_PINS",vdd/2.0,current_setting[i],-current_setting[i]);
        Write_register(0x07, data[i]);
        Write_register(0x17, data[i]);
		tester->WaitmSec(5);
		ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,neg_cp_current);
		neg_rx_cp[i] = neg_cp_current[0];
        neg_tx_cp[i] = neg_cp_current[1]; 
	}
	
    
	for(i = 0; i < 9;i++)
	{
		
		testName = "PLL1 CPup " + dlog_string[i];
        tester->DLog(AUTONUM,testName,neg_tx_cp[i],ll[i],ul[i],units[i]);   
	}
	
	for(i = 0; i < 9;i++)
	{
		testName = "PLL2 CPup " + dlog_string[i];
        tester->DLog(AUTONUM,testName,neg_rx_cp[i],ll[i],ul[i],units[i]);   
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

    ll[1] = 40 uA;
    ll[2] = 150 uA;
    ll[3] = 350 uA;
    ll[4] = 750 uA;
    ll[5] = 1.5 mA;
    ll[6] = 3.0 mA;
    ll[7] = 3.0 mA;
    ll[8] = 6 mA;
    ll[9] = 23 mA;

    ul[1] = 84 uA;
    ul[2] = 350 uA;
    ul[3] = 600 uA;
    ul[4] = 1250 uA;
    ul[5] = 2.5 mA;
    ul[6] = 5.0 mA;
    ul[7] = 5.0 mA;
    ul[8] = 10 mA;
    ul[9] = 43 mA;
    
    Set_registers("pll_cpdn");       
   
    for(i = 0; i < 9;i++)
	{
        vi->SetVoltage("CP_PINS",vdd/2.0,current_setting[i],-current_setting[i]);
        Write_register(0x07, data[i]);
        Write_register(0x17, data[i]);
		tester->WaitmSec(5);
		ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,pos_cp_current);
        pos_rx_cp[i] = pos_cp_current[0];
        pos_tx_cp[i] = pos_cp_current[1];
	}
	
    for(i = 0; i < 9;i++)
	{
		testName = "PLL1 CPdn " + dlog_string[i];
        tester->DLog(AUTONUM,testName,pos_rx_cp[i],ll[i],ul[i],units[i]);   
	}
	
	for(i = 0; i < 9;i++)
	{
		testName = "PLL2 CPdn " + dlog_string[i];
        tester->DLog(AUTONUM,testName,pos_tx_cp[i],ll[i],ul[i],units[i]);   
	}
   
	vi->SetCurrent("CP_PINS",0 mA,4.0 V,-1.0 V);
	
// 5.4.28 PLL1 Charge Pump Power Save                
    
   	vi->SetCBits(SLOT20,3,VI_RELAY_OPEN);
    vi->SetCBits("CBIT1",VI_RELAY_OPEN);
    vi->SetCBits("CBIT3",VI_RELAY_OPEN);
    Set_registers("pll_pwrsv1");        
    tester->WaitmSec(5);
   	ViMeasureAverageCurrent("CP_VDDS",num_of_ave,5.05e-6,i1);
    Set_registers("pll_pwrsv2");         
    tester->WaitmSec(5);
   	ViMeasureAverageCurrent("CP_VDDS",num_of_ave,5.05e-6,i2);
    Set_registers("pll_pwrsv3");        
    tester->WaitmSec(5);
   	ViMeasureAverageCurrent("CP_VDDS",num_of_ave,5.05e-6,i3);
    Set_registers("pll_pwrsv4");        
    tester->WaitmSec(5);
   	ViMeasureAverageCurrent("CP_VDDS",num_of_ave,5.05e-6,i4);
    
    isave2max8_1[0] = i2[0] - i1[0];
    isave2max8_1[1] = i2[1] - i1[1];
    isave2max8_2[0] = i4[0] - i3[0];
    isave2max8_2[1] = i4[1] - i3[1];
    ul[0] = 15 mA;
    ul[1] = 15 mA;
    ll[0] = 1 mA;
    ll[1] = 1 mA;
	PinGroupDLogLimits("CP save1ma","CP_PINS",isave2max8_1,ll,ul,units);

if( false )
{
// 5.4.28.1 PLL1 Phase Detector Charge Pump Test

	vi->SetCBits(SLOT20,3,VI_RELAY_CLOSE);
    vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
    vi->SetCBits("CBIT3",VI_RELAY_CLOSE);
   	ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
   	rf16->Source("RFLO",RFLO_power ,1320 MHz);
    Set_registers("pll1_phsdet1"); 
  	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    
   	vi->SetVoltage("CP_PINS",vdd/2.0,2 mA,-2 mA);
    tester->WaitmSec(2);
    ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,result);

    ul[0] = -0.2 mA;
    ul[1] = -0.2 mA;
    ll[0] = -1.1 mA;
    ll[1] = -1.1 mA;
	units[0] = U_mA;
	units[1] = U_mA;
	PinGroupDLogLimits("PLL1 Phase Detector Current2","CP_PINS",result,ll,ul, units);
            
    ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
    Set_registers("pll1_phsdet2"); 
	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    tester->WaitmSec(2);
    ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,result);

    ul[0] = 1.1 mA;
    ul[1] = 1.1 mA;
    ll[0] = 0.2 mA;
    ll[1] = 0.2 mA;
	PinGroupDLogLimits("PLL1 Phase Detector Current1","CP_PINS",result,ll,ul,units);

}

   vi->SetCBits("CBIT1",VI_RELAY_OPEN);
   vi->SetCBits("CBIT3",VI_RELAY_OPEN);
   vi->SetVoltage("CP_PINS",0.0,2 mA,-2 mA);
 
}

