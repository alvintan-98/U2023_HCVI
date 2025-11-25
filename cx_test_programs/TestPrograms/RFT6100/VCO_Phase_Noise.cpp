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

extern "C" TESTAPP_API void VCO_Phase_Noise() 
{   // 
//{ TestScape Parameters Auto Generated
		double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

    float TCXO_power = -10 dBm;
    float carrier, phase_noise;
    float time_array[4096];
    float diff;
       
// 4.5.1 Minimal Set UP

    ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);

	Set_registers("vco_noise_1"); 
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

	vi->SetVoltage("VCNTL",2.2 V,200 mA, -200 mA);

// Phase Noise at 1320MHz

 	rf16->MeasureQBoxSetup(PCSA_PORT, QBOX_THRU ,0 dBm,1320 MHz,RF16_3KHZ_BW);
	tester->WaitmSec(5);
	carrier = rf16->MeasureQBox(time_array);
        
 	rf16->MeasureQBoxSetup(PCSA_PORT, QBOX_THRU ,0 dBm,1320 MHz + 100 KHz,RF16_3KHZ_BW);
 	tester->WaitmSec(5);
	phase_noise = rf16->MeasureQBox(time_array);
    phase_noise = phase_noise - 30.0;

    diff = carrier - phase_noise;

	tester->DLog("VCO Power(P0) (1320MHz)",carrier);
	tester->DLog("Phase Noise(P1) (1320MHz)",phase_noise);
	tester->DLog("P0-P1 (1320MHz)",diff);
    

// Phase Noise at 1520MHz

    ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
	Set_registers("vco_noise_2"); 
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

	rf16->MeasureQBoxSetup(PCSA_PORT, QBOX_THRU ,0 dBm,1520 MHz,RF16_3KHZ_BW);
	tester->WaitmSec(5);
	carrier = rf16->MeasureQBox(time_array);
        
 	rf16->MeasureQBoxSetup(PCSA_PORT, QBOX_THRU ,0 dBm,1520 MHz + 100 KHz,RF16_3KHZ_BW);
 	tester->WaitmSec(5);
	phase_noise = rf16->MeasureQBox(time_array);
    phase_noise = phase_noise - 30.0;

    diff = carrier - phase_noise;
 	tester->DLog("VCO Power(P0) (1520MHz)",carrier);
	tester->DLog("Phase Noise(P1) (1520MHz)",phase_noise);
	tester->DLog("P0-P1 (1520MHz)",diff);
   
// Phase Noise at 1620MHz
    ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
	Set_registers("vco_noise_3"); 
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);

	rf16->MeasureQBoxSetup(PCSA_PORT, QBOX_THRU ,0 dBm,1620 MHz,RF16_3KHZ_BW);
	tester->WaitmSec(5);
	carrier = rf16->MeasureQBox(time_array);
        
 	rf16->MeasureQBoxSetup(PCSA_PORT, QBOX_THRU ,0 dBm,1620 MHz + 100 KHz,RF16_3KHZ_BW);
 	tester->WaitmSec(5);
	phase_noise = rf16->MeasureQBox(time_array);
    phase_noise = phase_noise - 30.0;

    diff = carrier - phase_noise;

	tester->DLog("VCO Power(P0) (1620MHz)",carrier);
	tester->DLog("Phase Noise(P1) (1620MHz)",phase_noise);
	tester->DLog("P0-P1 (1620MHz)",diff);
  
    
}

