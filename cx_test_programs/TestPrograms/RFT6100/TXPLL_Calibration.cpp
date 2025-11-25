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

extern "C" TESTAPP_API void TXPLL_Calibration() 
{   // 
//{ TestScape Parameters Auto Generated
	double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.


    float TCXO_power = -10 dBm;
    double lock_detect_voltage;
  
    double result;    
    double freq;
    float ctout, acout;
// 4.5.1 Minimal Set UP

	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);
	vi->SetVoltage("VCNTL",2.5 V,200 mA, -200 mA);
    ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
	vi->SetCurrent("TX_CP",0 mA ,vdd ,0 V);
    Set_registers("txpll_1280");  
     
	
   	ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,0 mA);
	tester->WaitmSec(1);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay("LOCK_DET",DDP_DUT_CONNECT,DDP_RELAY_OPEN);
 
	tester->DLog("LOCK MODE Voltage",lock_detect_voltage);

// Measure Freq at PCSA (1600MHz)    
 	tester->WaitmSec(5);
    freq = Measure_RF_Freq(1600 MHz, "Dgtzr", PCSA_PORT);
	tester->DLog("TX PLL Calibration (1600MHz)",freq);
   
	Read_register_2(0x1C, &acout, &ctout);  
    
	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);
    
	tester->DLog("TXCP Voltage @ 1280MHz",result);
	tester->DLog("ACOUT @ 1280MHz",result);
	tester->DLog("TXCP Voltage @ 1280MHz",acout);
      
// Measure Freq at PCSA (1650MHz)  
    Set_registers("txpll_1650");       

    freq = Measure_RF_Freq(1650 MHz, "Dgtzr", PCSA_PORT);

	tester->DLog("TX PLL Calibration (1650MHz)",freq);
    Read_register_2(0x1C, &acout, &ctout);  

 	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);
    
 	tester->DLog("TXCP Voltage @ 1320MHz",result);
	tester->DLog("ACOUT @ 1320MHz",result);
	tester->DLog("TXCP Voltage @ 1320MHz",acout);
          
// Measure Freq at PCSA (1700MHz)
    Set_registers("txpll_1700");       

    freq = Measure_RF_Freq(1700 MHz, "Dgtzr", PCSA_PORT);
	
	tester->DLog("TX PLL Calibration (1700MHz)",freq);

    Read_register_2(0x1C, &acout, &ctout);  

   	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);
 	tester->DLog("TXCP Voltage @ 1360MHz",result);
	tester->DLog("ACOUT @ 1360MHz",result);
	tester->DLog("TXCP Voltage @ 1360MHz",acout);
   
// Measure Freq at PCSA (1750MHz)
    Set_registers("txpll_1750");       

    freq = Measure_RF_Freq(1750 MHz, "Dgtzr", PCSA_PORT);

 	tester->DLog("TX PLL Calibration (1750MHz)",freq);
    Read_register_2(0x1C, &acout, &ctout);  

   	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);

 	tester->DLog("TXCP Voltage @ 1400MHz",result);
	tester->DLog("ACOUT @ 1400MHz",result);
	tester->DLog("TXCP Voltage @ 1400MHz",acout);
 
// Measure Freq at PCSA (1800MHz)
    Set_registers("txpll_1800");       

    freq = Measure_RF_Freq(1800 MHz, "Dgtzr", PCSA_PORT);
 	tester->DLog("TX PLL Calibration (1800MHz)",freq);

    Read_register_2(0x1C, &acout, &ctout);  

   	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);

	tester->DLog("TXCP Voltage @ 1440MHz",result);
	tester->DLog("ACOUT @ 1440MHz",result);
	tester->DLog("TXCP Voltage @ 1440MHz",acout);
	
// Measure Freq at PCSA (1850MHz)
    Set_registers("txpll_1850");       

    freq = Measure_RF_Freq(1850 MHz, "Dgtzr", PCSA_PORT);
	tester->DLog("TX PLL Calibration (1850MHz)",freq);

    Read_register_2(0x1C, &acout, &ctout);  

	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);

  	tester->DLog("TXCP Voltage @ 1480MHz",result);
	tester->DLog("ACOUT @ 1480MHz",result);
	tester->DLog("TXCP Voltage @ 1480MHz",acout);
  
// Measure Freq at PCSA (1900MHz)
    Set_registers("txpll_1900");       

    freq = Measure_RF_Freq(1900 MHz, "Dgtzr", PCSA_PORT);
	tester->DLog("TX PLL Calibration (1900MHz)",freq);

    Read_register_2(0x1C, &acout, &ctout);  

   	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);

    
 	tester->DLog("TXCP Voltage @ 1520MHz",result);
	tester->DLog("ACOUT @ 1520MHz",result);
	tester->DLog("TXCP Voltage @ 1520MHz",acout);

// Measure Freq at PCSA (1950MHz)
    Set_registers("txpll_1950");       

    freq = Measure_RF_Freq(1950 MHz, "Dgtzr", PCSA_PORT);
	tester->DLog("TX PLL Calibration (1950MHz)",freq);

    Read_register_2(0x1C, &acout, &ctout);  

   	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);
 	tester->DLog("TXCP Voltage @ 1560MHz",result);
	tester->DLog("ACOUT @ 1560MHz",result);
	tester->DLog("TXCP Voltage @ 1560MHz",acout);


// Measure Freq at PCSA (2000MHz)
    Set_registers("txpll_2000");       

    freq = Measure_RF_Freq(2000 MHz, "Dgtzr", PCSA_PORT);
	tester->DLog("TX PLL Calibration (2000MHz)",freq);

    Read_register_2(0x1C, &acout, &ctout);  

   	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);

	tester->DLog("TXCP Voltage @ 1600MHz",result);
	tester->DLog("ACOUT @ 1600MHz",result);
	tester->DLog("TXCP Voltage @ 1600MHz",acout);


// Measure Freq at PCSA (2025MHz)
    Set_registers("txpll_2025");       

    freq = Measure_RF_Freq(2025 MHz, "Dgtzr", PCSA_PORT);
	tester->DLog("TX PLL Calibration (2025MHz)",freq);

    Read_register_2(0x1C, &acout, &ctout);  

   	vi->SetCBits("CBIT1",VI_RELAY_CLOSE);
	tester->WaitmSec(5);
	result = vi->MeasureAverageVoltage("TX_CP",100,5.05e-6);
	vi->SetCBits("CBIT1",VI_RELAY_OPEN);

	tester->DLog("TXCP Voltage @ 1620MHz",result);
	tester->DLog("ACOUT @ 1620MHz",result);
	tester->DLog("TXCP Voltage @ 1620MHz",acout);

     

}

