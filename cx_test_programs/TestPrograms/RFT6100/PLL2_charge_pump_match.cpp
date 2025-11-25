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

extern "C" TESTAPP_API void PLL2_charge_pump_match() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

    int i;
    
    short data[4];
    float current_setting[4];
    
    float TCXO_power = -10 dBm;
	short num_of_ave = 10;
    float cp_current1, cp_current2, cp_current3;
    CString dlog_comment2[4];
	CString testName;
    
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
    
    Set_registers("pll2_match1");       

    vi->SetCBits("CBIT3",VI_RELAY_CLOSE);
	
    for (i = 0; i < 4; i++)
	{
        Write_register(0x17, data[i]);

	
		if( i == 3)
		{
			Write_register(0x18, 0x38);
			vi->SetVoltage("RX_CP",vdd/2,current_setting[i]*0.5,-current_setting[i]*0.5);
			tester->WaitmSec(5);
			cp_current2 = vi->MeasureAverageCurrent("TX_CP",num_of_ave,5.05e-6);
		    testName.Format("PLL2 CP Cur Match, %s  1.425V",dlog_comment2[i]);
            tester->DLog(testName,cp_current2);   
  		}
        else
		{
			vi->SetVoltage("RX_CP",0.4,current_setting[i]*0.5,-current_setting[i]*0.5);
		    tester->WaitmSec(5);
		    cp_current1 = vi->MeasureAverageCurrent("RX_CP",50,5.05e-6);
	        testName.Format("PLL2 CP Cur Match, %s  0.4V",dlog_comment2[i]);
		    tester->DLog(testName,cp_current1);   
  
  			vi->SetVoltage("RX_CP",vdd/2.0,current_setting[i]*0.5,-current_setting[i]*0.5);
		    tester->WaitmSec(5);
	        cp_current2 = vi->MeasureAverageCurrent("RX_CP",50,5.05e-6);
	        testName.Format("PLL2 CP Cur Match, %s  1.425V",dlog_comment2[i]);
	        tester->DLog(testName,cp_current2);   

  			vi->SetVoltage("RX_CP",2.45,current_setting[i]*0.5,-current_setting[i]*0.5);
			tester->WaitmSec(5);
			cp_current3 = vi->MeasureAverageCurrent("RX_CP",50,5.05e-6);
			testName.Format("PLL2 CP Cur Match, %s  2.45V",dlog_comment2[i]);
			tester->DLog(testName,cp_current3);   
        }        
	}
        

	ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
    Set_registers("pll2_match2");       
 	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
     
    vi->SetCBits("CBIT3",VI_RELAY_OPEN);
	vi->SetVoltage("RX_CP",0.0,2 mA, -2 mA);
     
  
}

