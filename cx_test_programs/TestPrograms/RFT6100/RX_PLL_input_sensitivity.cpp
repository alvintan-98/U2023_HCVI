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

extern "C" TESTAPP_API void RX_PLL_input_sensitivity() 
{   // 
//{ TestScape Parameters Auto Generated
	double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

    float i, k, m, yint;
    short  counter;
    float TCXO_power = -10 dBm;
    float RFLO_power = -15 dBm;
    double freq, freq_target, dev_store[20], power_store[20];
    float result;
    BOOL passed_once;
 
        
// 4.5.1 Minimal Set UP

	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);
	//close ovi chan 11 cbit
    vi->SetCBits(SLOT20,3,VI_RELAY_CLOSE);
 //	set ddp chan 25 driver to static zero
    ddp->SetUserPinControl("VCO_DB_Enable",DDP_DATA_LOW);
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
	rf16->Source("RF_LO",RFLO_power ,3150 MHz);
    
    Set_registers("rx_pll_sen");    

    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING, 10 ms,DDP_TMU_COMP_HIGH,100 KHz);    
	rf16->Source("RF_LO",-24 dBm ,3150 MHz);
 //   talk to cx gpib adr 12 with "OUTP:AMOD FIX" // Fix RF Source Attenuators
	gpib->Talk(12, "OUTP:AMOD FIX");

    counter = 0;
    freq_target = 100.0 KHz;
    passed_once = FALSE;
    ArraySet(power_store,20,0.0);
    ArraySet(dev_store,20,0.0);
    
    for(i = -20 dBm; i>= -40 dBm; i = i - 6 dB)
	{
 		rf16->Source("RF_LO",i ,3150 MHz);
	  	tester->WaitmSec(10);
		ddp->TMUArm();
		ddp->TMUMeasure(&freq,100 ms);
        counter = counter + 1;
        power_store[counter] = i;
        dev_store[counter] = abs(freq - freq_target);
        
        if( (counter == 1) && (abs(freq - freq_target) > 5.0))
		{
            passed_once = FALSE ;// Failed first try. No use going on
            break;
        }
		else
        {
			passed_once = TRUE;
        }
        
        if (abs(freq - freq_target) > 5.0)
		{
            break;
		}
	}
 
/*    if( passed_once)
	{    
        for(j = i + 4 dBm; j >= -40 dBm; j = j-2 dB)
		{
         	rf16->Source("RF_LO",j ,3150 MHz);
			tester->WaitmSec(10);
			ddp->TMUArm();
			ddp->TMUMeasure(&freq,100 ms);
            counter = counter + 1;     
            power_store[counter] = j;
            dev_store[counter] = abs(freq - freq_target);
            if (abs(freq - freq_target) > 5.0)
			{
                break;
            }
		}
	}
*/    
    if (passed_once)
	{
        m = (dev_store[counter] - dev_store[counter - 1])/((power_store[counter] - power_store[counter - 1])+ 1.e-8);
        yint = dev_store[counter] - m * power_store[counter];
        k = (5.0 - yint)/m;
	}
    else
    {
		k = 99.9;
    }

    result = k;
    tester->DLog("PLL2 Input Sensitivity(3150MHz)",result);   

    //set ddp chan 25 driver to static one
    ddp->SetUserPinControl("VCO_DB_Enable",DDP_DATA_LOW);
//	talk to cx gpib adr 12 with "OUTP:AMOD AUTO" // Set RF Source Attenuators to AUTO (Default)
    gpib->Talk(12, "OUTP:AMOD AUTO");

}

