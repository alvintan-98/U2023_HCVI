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

extern "C" TESTAPP_API void PLL_charge_pump_match() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

     int i;
    
    short data[4];
    float current_setting[4];
     
    float TCXO_power = -10 dBm;
    CString dlog_comment2[4];
	CString testName;

    double cp_current1[2], cp_current2[2], cp_current3[2];
    float rx_cur1[4], rx_cur2[4], rx_cur3[4];
    float tx_cur1[4], tx_cur2[4], tx_cur3[4];
    
    short num_of_ave = 20;
    


    data[0] = 0x0C;
    data[1] = 0x3C;
    data[2] = 0xFC;
    data[3] = 0xFE;


    current_setting[0] =  250 uA; 
    current_setting[1] =  1 mA;
    current_setting[2] =  4 mA; 
    current_setting[3] =  32 mA;
    
    dlog_comment2[0] = "250 uA";
    dlog_comment2[1] = "1 mA";
    dlog_comment2[2] = "4 mA";
    dlog_comment2[3] = "4X8mA";
    
    
        
// 4.5.1 Minimal Set UP
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    Set_registers("pll_match1");  
    vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
    vi->SetCBits("CBIT3",VI_RELAY_CLOSE);

     for (i = 0; i < 4; i++)
	{
        Write_register(0x07, data[i]);   
        Write_register(0x17, data[i]); 

        if( i == 3)
		{
            Set_registers("pll_match3");   
       		vi->SetVoltage("CP_PINS",vdd/2,current_setting[i]*0.5,-current_setting[i]*0.5);
			tester->WaitmSec(5);
			ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,cp_current2);
	        rx_cur2[i] = cp_current2[0];
            tx_cur2[i] = cp_current2[1];
        }            
        else
        {
           	vi->SetVoltage("CP_PINS",0.4,current_setting[i]*0.5,-current_setting[i]*0.5);
		    tester->WaitmSec(5);
			ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,cp_current1);

			rx_cur1[i] = cp_current1[0];
            tx_cur1[i] = cp_current1[1];
  
           	vi->SetVoltage("CP_PINS",vdd/2.0,current_setting[i]*0.5,-current_setting[i]*0.5);
		    tester->WaitmSec(5);
			ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,cp_current2);
			rx_cur2[i] = cp_current2[0];
            tx_cur2[i] = cp_current2[1];

			vi->SetVoltage("CP_PINS",2.45,current_setting[i]*0.5,-current_setting[i]*0.5);
		    tester->WaitmSec(5);
			ViMeasureAverageCurrent("CP_PINS",num_of_ave,5.05e-6,cp_current3);
		    rx_cur3[i] = cp_current3[0];
            tx_cur3[i] = cp_current3[0];
        
        }
	 }
                      
     for (i = 0; i < 4; i++)
	 {
        
        if( i == 3)
		{

            testName = "PLL1 CP Cur Match, " + dlog_comment2[i] + " 1.425V";
			tester->DLog(AUTONUM,testName,tx_cur2[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);
   		}

        else
		{
            testName = "PLL1 CP Cur Match, " + dlog_comment2[i] + " .4V";
          	tester->DLog(AUTONUM,testName,tx_cur1[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);
            
            testName = "PLL1 CP Cur Match, " + dlog_comment2[i] + " 1.425V";
           	tester->DLog(AUTONUM,testName,tx_cur2[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);

            testName = "PLL1 CP Cur Match, " + dlog_comment2[i] + " 2.45V";
           	tester->DLog(AUTONUM,testName,tx_cur3[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);
        
		}
	 }



    for (i = 0; i < 4; i++)
	 {
        
        if( i == 3)
		{

            testName = "PLL2 CP Cur Match, " + dlog_comment2[i] + " 1.425V";
           	tester->DLog(AUTONUM,testName,rx_cur2[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);
		}
        else
		{
            testName = "PLL2 CP Cur Match, " + dlog_comment2[i] + " .4V";
            tester->DLog(AUTONUM,testName,rx_cur1[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);
             
            testName = "PLL2 CP Cur Match, " + dlog_comment2[i] + " 1.425V";
           	tester->DLog(AUTONUM,testName,rx_cur2[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);
      
            testName = "PLL2 CP Cur Match, " + dlog_comment2[i] + " 2.45V";
           	tester->DLog(AUTONUM,testName,rx_cur3[i],-current_setting[i]*0.3,current_setting[i]*0.3,U_uA);
              
		}
	}

    Set_registers("pll_match2");       
     
   vi->SetCBits("CBIT1",VI_RELAY_OPEN);
   vi->SetCBits("CBIT3",VI_RELAY_OPEN);
   vi->SetVoltage("CP_PINS",0.0,2 mA,-2 mA);
              



}

